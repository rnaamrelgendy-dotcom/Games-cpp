#include "SUS.h"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, '.') {
}

int SUSBoard::count_points(int x, int y) const {
    int points = 0;

    for (int j = 0; j < 3; j++) {
        if (y == j &&
            board[0][j] == 'S' &&
            board[1][j] == 'U' &&
            board[2][j] == 'S') {
            points++;
        }
    }

    for (int i = 0; i < 3; i++) {
        if (x == i &&
            board[i][0] == 'S' &&
            board[i][1] == 'U' &&
            board[i][2] == 'S') {
            points++;
        }
    }

    if (x == y &&
        board[0][0] == 'S' &&
        board[1][1] == 'U' &&
        board[2][2] == 'S') {
        points++;
    }

    if (x + y == 2 &&
        board[0][2] == 'S' &&
        board[1][1] == 'U' &&
        board[2][0] == 'S') {
        points++;
    }

    return points;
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
    n_moves++;

    int points = count_points(x, y);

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

    int points = count_points(x, y);

    if (symbol == 'S')
        player1_score -= points;
    else
        player2_score -= points;

    board[x][y] = '.';
    n_moves--;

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

unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    if (symbol != 'S' && symbol != 'U')
        return moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == '.') {
                moves.emplace_back(i, j, symbol);
            }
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

SUSAIPlayer::SUSAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

// Minimax checks all possible moves until the board is full.
int SUSAIPlayer::minimax(
    const SUSBoard& state,
    char current_symbol
) const {

    // At the end, compare the AI score with the opponent score.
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

    vector<bgf::Move<char>> moves =
        state.get_valid_moves(current_symbol);

    if (moves.empty())
        return 0;

    // The AI tries to maximize its score.
    // The opponent tries to minimize the AI score.
    bool is_maximizing = (current_symbol == symbol);

    int best_score;

    if (is_maximizing)
        best_score = numeric_limits<int>::min();
    else
        best_score = numeric_limits<int>::max();

    char next_symbol = (current_symbol == 'S') ? 'U' : 'S';

    for (const auto& move : moves) {

        // Try the move on a copied board.
        unique_ptr<bgf::Board<char>> copied_board =
            state.clone();

        SUSBoard* next_board =
            dynamic_cast<SUSBoard*>(copied_board.get());

        if (next_board == nullptr || !next_board->update_board(move))
            continue;

        // Check the result of the next possible moves.
        int score = minimax(*next_board, next_symbol);

        if (is_maximizing)
            best_score = max(best_score, score);
        else
            best_score = min(best_score, score);
    }

    return best_score;
}

optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = get_board_ptr();

    if (current_board == nullptr)
        return nullopt;

    const SUSBoard* sus_board =
        dynamic_cast<const SUSBoard*>(current_board);

    if (sus_board == nullptr)
        return nullopt;

    char ai_symbol = get_symbol();

    vector<bgf::Move<char>> moves =
        sus_board->get_valid_moves(ai_symbol);

    if (moves.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();

    optional<bgf::Move<char>> best_move;

    char opponent_symbol = (ai_symbol == 'S') ? 'U' : 'S';

    // Try every available move and choose the best result.
    for (const auto& move : moves) {

        unique_ptr<bgf::Board<char>> copied_board =
            sus_board->clone();

        SUSBoard* test_board =
            dynamic_cast<SUSBoard*>(copied_board.get());

        if (test_board == nullptr || !test_board->update_board(move))
            continue;

        // After the AI move, it is the opponent's turn.
        int score = minimax(*test_board, opponent_symbol);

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

array<shared_ptr<bgf::Player<char>>, 2>
SUSConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    for (int i = 0; i < 2; i++) {
        string label = (i == 0) ? "Player 1" : "Player 2";

        string name;
        int choice;

        cout << "Enter " << label << " name: ";
        getline(cin >> ws, name);

        cout << "Choose " << label << " type:\n"
             << "1. Human\n"
             << "2. Random Computer\n"
             << "3. Smart AI\n> ";

        while (!(cin >> choice) || choice < 1 || choice > 3) {
            cin.clear();
            cin.ignore(
                numeric_limits<streamsize>::max(), '\n'
            );

            cout << "Invalid choice. Enter 1, 2, or 3: ";
        }

        char player_symbol = (i == 0) ? 'S' : 'U';

        if (choice == 1) {
            players[i] = make_shared<bgf::Player<char>>(
                name, player_symbol, bgf::PlayerType::HUMAN
            );
        }
        else if (choice == 2) {
            players[i] = make_shared<bgf::RandomPlayer<char>>(
                name, player_symbol
            );
        }
        else {
            players[i] = make_shared<SUSAIPlayer>(
                name, player_symbol
            );
        }
    }

    return players;
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
    int row;
    int column;

    cout << player.get_name() << " ("
         << player.get_symbol()
         << ") enter row and column: ";

    if (!(cin >> row >> column)) {
        cin.clear();
        cin.ignore(
            numeric_limits<streamsize>::max(), '\n'
        );

        return nullopt;
    }

    return bgf::Move<char>(row, column, player.get_symbol());
}