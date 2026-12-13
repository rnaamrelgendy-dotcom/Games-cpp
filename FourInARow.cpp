
#include "FourInARow.h"
#include <iostream>
#include <iomanip>
#include <limits>
#include <algorithm>

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

bool FourInARowBoard::check_four(
    int row,
    int column,
    char symbol
) const {

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int i = 0; i < 4; ++i) {
        int count = 1;

        int dx = directions[i][0];
        int dy = directions[i][1];

        int r = row + dx;
        int c = column + dy;

        while (in_bounds(r, c) && board[r][c] == symbol) {
            ++count;
            r += dx;
            c += dy;
        }

        r = row - dx;
        c = column - dy;

        while (in_bounds(r, c) && board[r][c] == symbol) {
            ++count;
            r -= dx;
            c -= dy;
        }

        if (count >= 4) {
            return true;
        }
    }

    return false;
}

bool FourInARowBoard::update_board(
    const bgf::Move<char>& move
) {

    int column = move.get_y();
    char symbol = move.get_symbol();

    if (column < 0 || column >= columns)
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (winning_symbol != BLANK)
        return false;

    int row = -1;

    for (int i = rows - 1; i >= 0; --i) {
        if (board[i][column] == BLANK) {
            row = i;
            break;
        }
    }

    if (row == -1)
        return false;

    board[row][column] = symbol;
    ++n_moves;

    if (check_four(row, column, symbol)) {
        winning_symbol = symbol;
    }

    return true;
}

bool FourInARowBoard::is_win(
    const bgf::Player<char>& player
) const {
    return winning_symbol == player.get_symbol();
}

bool FourInARowBoard::is_lose(
    const bgf::Player<char>& player
) const {
    return winning_symbol != BLANK &&
           winning_symbol != player.get_symbol();
}

bool FourInARowBoard::is_draw(
    const bgf::Player<char>& player
) const {
    return n_moves == rows * columns &&
           winning_symbol == BLANK;
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(
    char symbol
) const {

    std::vector<bgf::Move<char>> moves;

    if ((symbol != 'X' && symbol != 'O') ||
        winning_symbol != BLANK) {
        return moves;
    }

    int column_order[] = {3, 2, 4, 1, 5, 0, 6};

    for (int i = 0; i < columns; ++i) {
        int column = column_order[i];

        if (board[0][column] == BLANK) {
            moves.emplace_back(0, column, symbol);
        }
    }

    return moves;
}

char FourInARowBoard::get_winning_symbol() const {
    return winning_symbol;
}

int FourInARowBoard::evaluate(char ai_symbol) const {

    char opponent = (ai_symbol == 'X') ? 'O' : 'X';

    if (winning_symbol == ai_symbol)
        return 100000;

    if (winning_symbol == opponent)
        return -100000;

    int score = 0;

    int center_column = columns / 2;

    for (int row = 0; row < rows; ++row) {
        if (board[row][center_column] == ai_symbol)
            score += 3;
    }

    int directions[4][2] = {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            for (int d = 0; d < 4; ++d) {

                int end_row = row + 3 * directions[d][0];
                int end_column = column + 3 * directions[d][1];

                if (!in_bounds(end_row, end_column))
                    continue;

                int ai_count = 0;
                int opponent_count = 0;
                int empty_count = 0;

                for (int k = 0; k < 4; ++k) {
                    int r = row + k * directions[d][0];
                    int c = column + k * directions[d][1];

                    if (board[r][c] == ai_symbol)
                        ++ai_count;
                    else if (board[r][c] == opponent)
                        ++opponent_count;
                    else
                        ++empty_count;
                }

                if (ai_count == 3 && empty_count == 1)
                    score += 10;
                else if (ai_count == 2 && empty_count == 2)
                    score += 4;

                if (opponent_count == 3 && empty_count == 1)
                    score -= 12;
                else if (opponent_count == 2 && empty_count == 2)
                    score -= 3;
            }
        }
    }

    return score;
}

FourInARowAI::FourInARowAI(
    std::string name,
    char symbol
) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

char FourInARowAI::opponent_symbol() const {
    return (symbol == 'X') ? 'O' : 'X';
}

int FourInARowAI::minimax(
    FourInARowBoard& sim_board,
    int depth,
    int alpha,
    int beta,
    bool is_maximizing
) const {

    if (depth == 0 ||
        sim_board.get_winning_symbol() != '.' ||
        sim_board.get_n_moves() == 42) {
        return sim_board.evaluate(symbol);
    }

    char current_symbol =
        is_maximizing ? symbol : opponent_symbol();

    std::vector<bgf::Move<char>> moves =
        sim_board.get_valid_moves(current_symbol);

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves) {
            auto copied_board = sim_board.clone();

            auto* next_board =
                dynamic_cast<FourInARowBoard*>(copied_board.get());

            if (!next_board || !next_board->update_board(move))
                continue;

            int score = minimax(
                *next_board,
                depth - 1,
                alpha,
                beta,
                false
            );

            best_score = std::max(best_score, score);
            alpha = std::max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }

    int best_score = std::numeric_limits<int>::max();

    for (const auto& move : moves) {
        auto copied_board = sim_board.clone();

        auto* next_board =
            dynamic_cast<FourInARowBoard*>(copied_board.get());

        if (!next_board || !next_board->update_board(move))
            continue;

        int score = minimax(
            *next_board,
            depth - 1,
            alpha,
            beta,
            true
        );

        best_score = std::min(best_score, score);
        beta = std::min(beta, best_score);

        if (beta <= alpha)
            break;
    }

    return best_score;
}

std::optional<bgf::Move<char>> FourInARowAI::choose_move() {

    const bgf::Board<char>* current_board = get_board_ptr();

    if (!current_board)
        return std::nullopt;

    const auto* game_board =
        dynamic_cast<const FourInARowBoard*>(current_board);

    if (!game_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves =
        game_board->get_valid_moves(symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {
        auto copied_board = game_board->clone();

        auto* next_board =
            dynamic_cast<FourInARowBoard*>(copied_board.get());

        if (!next_board || !next_board->update_board(move))
            continue;

        int score = minimax(
            *next_board,
            5,
            std::numeric_limits<int>::min(),
            std::numeric_limits<int>::max(),
            false
        );

        if (!best_move || score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

FourInARowUI::FourInARowUI()
    : bgf::ConsoleUI<char>(3) {
}

void FourInARowUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix
) const {

    if (matrix.empty() || matrix[0].empty())
        return;

    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";

    for (int j = 0; j < cols; ++j)
        std::cout << std::setw(cell_width + 2) << j;

    std::cout << "\n   "
              << std::string((cell_width + 2) * cols, '-')
              << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";

        for (int j = 0; j < cols; ++j)
            std::cout << std::setw(cell_width) << matrix[i][j] << " |";

        std::cout << "\n   "
                  << std::string((cell_width + 2) * cols, '-')
                  << "\n";
    }

    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourInARowUI::setup_players() {

    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; ++i) {
        std::string label = (i == 0) ? "Player 1" : "Player 2";

        std::string name;
        int choice;

        std::cout << "Enter " << label << " name: ";
        std::getline(std::cin >> std::ws, name);

        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n"
                  << "3. Smart AI\n> ";

        while (!(std::cin >> choice) || choice < 1 || choice > 3) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        char symbol = (i == 0) ? 'X' : 'O';

        if (choice == 1) {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, symbol, bgf::PlayerType::HUMAN
            );
        }
        else if (choice == 2) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, symbol
            );
        }
        else {
            players[i] = std::make_shared<FourInARowAI>(
                name, symbol
            );
        }
    }

    return players;
}

std::optional<bgf::Move<char>> FourInARowUI::get_human_move(
    const bgf::Player<char>& player
) {

    int column;

    std::cout << player.get_name() << " ("
              << player.get_symbol()
              << ") choose a column (0-6): ";

    if (!(std::cin >> column)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );

        return std::nullopt;
    }

    return bgf::Move<char>(0, column, player.get_symbol());
}
