#include "SUS.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, '.') {
}

int SUSBoard::count_new_sus(int x, int y) const {
    int dx[] = {0, 1, 1, 1};
    int dy[] = {1, 0, 1, -1};

    int count = 0;

    for (int i = 0; i < 4; ++i) {
        for (int pos = 0; pos < 3; ++pos) {
            int start_x = x - pos * dx[i];
            int start_y = y - pos * dy[i];

            int middle_x = start_x + dx[i];
            int middle_y = start_y + dy[i];

            int end_x = start_x + 2 * dx[i];
            int end_y = start_y + 2 * dy[i];

            if (!in_bounds(start_x, start_y) ||
                !in_bounds(middle_x, middle_y) ||
                !in_bounds(end_x, end_y)) {
                continue;
            }

            if (board[start_x][start_y] == 'S' &&
                board[middle_x][middle_y] == 'U' &&
                board[end_x][end_y] == 'S') {
                ++count;
            }
        }
    }

    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y))
        return false;

    if (symbol != 'S' && symbol != 'U')
        return false;

    if (board[x][y] != '.')
        return false;

    board[x][y] = symbol;
    ++n_moves;

    int points = count_new_sus(x, y);

    if (symbol == 'S')
        player1_score += points;
    else
        player2_score += points;

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != symbol)
        return false;

    int points = count_new_sus(x, y);

    if (symbol == 'S')
        player1_score -= points;
    else
        player2_score -= points;

    board[x][y] = '.';
    --n_moves;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves != rows * columns)
        return false;

    if (player.get_symbol() == 'S')
        return player1_score > player2_score;

    return player2_score > player1_score;
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (n_moves != rows * columns)
        return false;

    if (player.get_symbol() == 'S')
        return player1_score < player2_score;

    return player2_score < player1_score;
}

bool SUSBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns &&
           player1_score == player2_score;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    if (symbol != 'S' && symbol != 'U')
        return moves;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == '.')
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

int SUSBoard::get_player1_score() const {
    return player1_score;
}

int SUSBoard::get_player2_score() const {
    return player2_score;
}

SUSAIPlayer::SUSAIPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

int SUSAIPlayer::minimax(
    const SUSBoard& state,
    char current_symbol
) const {
    if (state.get_n_moves() == 9) {
        int ai_score;
        int opponent_score;

        if (symbol == 'S') {
            ai_score = state.get_player1_score();
            opponent_score = state.get_player2_score();
        }
        else {
            ai_score = state.get_player2_score();
            opponent_score = state.get_player1_score();
        }

        return ai_score - opponent_score;
    }

    std::vector<bgf::Move<char>> moves =
        state.get_valid_moves(current_symbol);

    if (moves.empty())
        return 0;

    bool maximizing = (current_symbol == symbol);

    int best_score = maximizing
        ? std::numeric_limits<int>::min()
        : std::numeric_limits<int>::max();

    char next_symbol = (current_symbol == 'S') ? 'U' : 'S';

    for (const auto& move : moves) {
        auto copied_board = state.clone();

        auto* next_state =
            dynamic_cast<SUSBoard*>(copied_board.get());

        if (!next_state || !next_state->update_board(move))
            continue;

        int score = minimax(*next_state, next_symbol);

        if (maximizing)
            best_score = std::max(best_score, score);
        else
            best_score = std::min(best_score, score);
    }

    return best_score;
}

std::optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = get_board_ptr();

    if (!current_board)
        return std::nullopt;

    const auto* sus_board =
        dynamic_cast<const SUSBoard*>(current_board);

    if (!sus_board)
        return std::nullopt;

    std::vector<bgf::Move<char>> moves =
        sus_board->get_valid_moves(symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move;

    char opponent_symbol = (symbol == 'S') ? 'U' : 'S';

    for (const auto& move : moves) {
        auto copied_board = sus_board->clone();

        auto* next_state =
            dynamic_cast<SUSBoard*>(copied_board.get());

        if (!next_state || !next_state->update_board(move))
            continue;

        int score = minimax(*next_state, opponent_symbol);

        if (!best_move || score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>() {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {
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

        char player_symbol = (i == 0) ? 'S' : 'U';

        if (choice == 1) {
            players[i] = std::make_shared<bgf::Player<char>>(
                name, player_symbol, bgf::PlayerType::HUMAN
            );
        }
        else if (choice == 2) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(
                name, player_symbol
            );
        }
        else {
            players[i] = std::make_shared<SUSAIPlayer>(
                name, player_symbol
            );
        }
    }

    return players;
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
    int row;
    int column;

    std::cout << player.get_name() << " ("
              << player.get_symbol()
              << ") enter row and column: ";

    if (!(std::cin >> row >> column)) {
        std::cin.clear();
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n'
        );
        return std::nullopt;
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}