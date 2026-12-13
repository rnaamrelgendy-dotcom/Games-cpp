#include "Numerical_tictactoe.h"
#include <limits>
using namespace std;

Numerical_tictactoeBoard::Numerical_tictactoeBoard(): Board<int>(3, 3, 0) {}

void Numerical_tictactoeBoard::set_first_player(int val) {
    if (val == 0 || val == 1)
        first_player = val;
}

bool Numerical_tictactoeBoard::update_board(const Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    if (!in_bounds(x, y)) return false;
    if (val < 1 || val > 9) return false;
    if (board[x][y] != 0) return false;

    int expected = (n_moves % 2 == 0)
        ? first_player
        : 1 - first_player;

    if (val % 2 != expected)
        return false;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == val)
                return false;
        }
    }
    board[x][y] = val;
    n_moves++;
    return true;
}

bool Numerical_tictactoeBoard::is_win(
    const Player<int>& player) const {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15)
            return true;
        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15)
            return true;
    }

    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15)
        return true;
    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    return false;
}

bool Numerical_tictactoeBoard::is_draw(const Player<int>& player) const {
    if (is_win(player) == false && n_moves == 9) return true;
    return false;
}

bool Numerical_tictactoeBoard::undo_move(const Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y))
        return false;
    if (board[x][y] != 0) {
        board[x][y] = 0;
        n_moves--;
        return true;
    }
    return false;
}

unique_ptr<bgf::Board<int>>
Numerical_tictactoeBoard::clone() const {
    return make_unique<Numerical_tictactoeBoard>(*this);
}

vector<bgf::Move<int>>
Numerical_tictactoeBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;
    int expected = (n_moves % 2 == 0)
        ? first_player
        : 1 - first_player;
    if (symbol != expected)
        return moves;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == 0) {
                for (int num = 1; num <= 9; num++) {
                    if (num % 2 != symbol)
                        continue;
                    bool used = false;
                    for (int r = 0; r < rows; r++) {
                        for (int c = 0; c < columns; c++) {

                            if (board[r][c] == num)
                                used = true;
                        }
                    }
                    if (!used)
                        moves.emplace_back(i, j, num);
                }
            }
        }
    }
    return moves;
}

Numerical_tictactoeGameConsoleUI::Numerical_tictactoeGameConsoleUI(): ConsoleUI<int>(3) {}

void Numerical_tictactoeGameConsoleUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\nNumerical Tic Tac Toe\n";
    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {

            if (matrix[i][j] == 0)
                cout << setw(3) << '.';
            else
                cout << setw(3) << matrix[i][j];

            cout << " ";
        }

        cout << endl;
    }
}

array<shared_ptr<Player<int>>, 2>
Numerical_tictactoeGameConsoleUI::setup_players() {
    array<shared_ptr<Player<int>>, 2> players;
    int choice;
    cout << "\nWhich numbers does Player 1 want?\n";
    cout << "1. Odd numbers\n";
    cout << "2. Even numbers\n";
    cout << "Choice: ";
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter 1 or 2: ";
    }
    first_player_symbol = (choice == 1) ? 1 : 0;
    int symbols[2] = {
        first_player_symbol,
        1 - first_player_symbol
    };
    for (int i = 0; i < 2   ; i++) {
        string name;
        int type;
        cout << "\nEnter Player " << i + 1 << " name: ";
        getline(cin >> ws, name);
        cout << "\nChoose player type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "Choice: ";
        while (!(cin >> type) || (type != 1 && type != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter 1 or 2: ";
        }
        if (type == 1) {
            players[i] = numerical::create_human_player(name, symbols[i]);
        }
        else {
            players[i] = numerical::create_random_player(name, symbols[i]);
        }
    }
    return players;
}

optional<Move<int>>
Numerical_tictactoeGameConsoleUI::get_human_move(const Player<int>& player) {
    int row, col, number;
    cout << "\n" << player.get_name() << "'s turn\n";
    cout << "Enter row (0-2): ";
    if (!(cin >> row)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cout << "Enter column (0-2): ";
    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    cout << "Enter number: ";
    if (!(cin >> number)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }
    return Move<int>(row, col, number);
}

namespace numerical {
    HumanPlayer::HumanPlayer(const string& name,int playerId): Player(name, playerId, PlayerType::HUMAN) {}
    optional<bgf::Move<int>> HumanPlayer::choose_move() {
        return nullopt;
    }
    shared_ptr<Player> create_human_player(const string& name,int playerId) {
        return make_shared<HumanPlayer>(name, playerId);
    }
    shared_ptr<Player> create_random_player(const string& name,int playerId) {
        return make_shared<RandomPlayer>(name, playerId);
    }
}
