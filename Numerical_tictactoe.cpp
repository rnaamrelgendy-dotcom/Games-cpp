#include "Numerical_tictactoe.h"
#include <limits>
using namespace std;

// Initialize a 3x3 board with all cells empty (0).
Numerical_tictactoeBoard::Numerical_tictactoeBoard(): Board<int>(3, 3, 0) {}

// Set which type of numbers the first player will use.
// 1 = Odd numbers, 0 = Even numbers.
void Numerical_tictactoeBoard::set_first_player(int val) {
    if (val == 0 || val == 1)
        first_player = val;
}

// Check the move and update the board if it is valid.
bool Numerical_tictactoeBoard::update_board(const Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int val = move.get_symbol();

    // Check if the position is inside the board.
    if (!in_bounds(x, y)) return false;

    // Numbers must be between 1 and 9.
    if (val < 1 || val > 9) return false;

    // Check that the selected cell is empty.
    if (board[x][y] != 0) return false;

    // Determine whether the current player should use odd or even numbers.
    int expected = (n_moves % 2 == 0)
        ? first_player
        : 1 - first_player;

    // Reject the move if the number has the wrong parity.
    if (val % 2 != expected)
        return false;

    // Check that the number has not been used before.
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            if (board[i][j] == val)
                return false;
        }
    }

    // Place the number on the board and increase the move count.
    board[x][y] = val;
    n_moves++;
    return true;
}

// Check whether any row, column, or diagonal adds up to 15.
bool Numerical_tictactoeBoard::is_win(
    const Player<int>& player) const {

    // Check all rows and columns.
    for (int i = 0; i < 3; i++) {
        // Check the current row.
        if (board[i][0] != 0 && board[i][1] != 0 && board[i][2] != 0 &&
            board[i][0] + board[i][1] + board[i][2] == 15)
            return true;

        // Check the current column.
        if (board[0][i] != 0 && board[1][i] != 0 && board[2][i] != 0 &&
            board[0][i] + board[1][i] + board[2][i] == 15)
            return true;
    }

    // Check the main diagonal.
    if (board[0][0] != 0 && board[1][1] != 0 && board[2][2] != 0 &&
        board[0][0] + board[1][1] + board[2][2] == 15)
        return true;

    // Check the opposite diagonal.
    if (board[0][2] != 0 && board[1][1] != 0 && board[2][0] != 0 &&
        board[0][2] + board[1][1] + board[2][0] == 15)
        return true;

    // No winning combination was found.
    return false;
}

// The game is a draw if all cells are filled and nobody has won.
bool Numerical_tictactoeBoard::is_draw(const Player<int>& player) const {
    if (is_win(player) == false && n_moves == 9) return true;
    return false;
}

// Remove a number from the board and decrease the move count.
bool Numerical_tictactoeBoard::undo_move(const Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Check whether the position is valid.
    if (!in_bounds(x, y))
        return false;

    // Remove the number if the cell is not empty.
    if (board[x][y] != 0) {
        board[x][y] = 0;
        n_moves--;
        return true;
    }

    return false;
}

// Create and return a copy of the current board.
unique_ptr<bgf::Board<int>>
Numerical_tictactoeBoard::clone() const {
    return make_unique<Numerical_tictactoeBoard>(*this);
}

// Generate all valid moves for the player with the given symbol.
vector<bgf::Move<int>>
Numerical_tictactoeBoard::get_valid_moves(int symbol) const {
    vector<bgf::Move<int>> moves;

    // Determine which type of number the current player can use.
    int expected = (n_moves % 2 == 0)
        ? first_player
        : 1 - first_player;

    // Return an empty list if it is not this player's turn.
    if (symbol != expected)
        return moves;

    // Check every cell on the board.
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {

            // Only empty cells can receive new numbers.
            if (board[i][j] == 0) {

                // Try all numbers from 1 to 9.
                for (int num = 1; num <= 9; num++) {

                    // Skip numbers that do not match the player's type.
                    if (num % 2 != symbol)
                        continue;

                    bool used = false;

                    // Check whether this number already exists on the board.
                    for (int r = 0; r < rows; r++) {
                        for (int c = 0; c < columns; c++) {

                            if (board[r][c] == num)
                                used = true;
                        }
                    }

                    // Add the move if the number has not been used.
                    if (!used)
                        moves.emplace_back(i, j, num);
                }
            }
        }
    }

    return moves;
}

// Initialize the console interface for a 3x3 game.
Numerical_tictactoeGameConsoleUI::Numerical_tictactoeGameConsoleUI(): ConsoleUI<int>(3) {}

// Display the board and show empty cells as dots.
void Numerical_tictactoeGameConsoleUI::display_board_matrix(const vector<vector<int>>& matrix) const {
    cout << "\nNumerical Tic Tac Toe\n";

    for (int i = 0; i < matrix.size(); i++) {
        for (int j = 0; j < matrix[i].size(); j++) {

            // Display a dot for an empty cell.
            if (matrix[i][j] == 0)
                cout << setw(3) << '.';
            else
                cout << setw(3) << matrix[i][j];

            cout << " ";
        }

        cout << endl;
    }
}

// Create the two players and let the user choose their types.
array<shared_ptr<Player<int>>, 2>
Numerical_tictactoeGameConsoleUI::setup_players() {
    array<shared_ptr<Player<int>>, 2> players;
    int choice;

    // Ask Player 1 to choose odd or even numbers.
    cout << "\nWhich numbers does Player 1 want?\n";
    cout << "1. Odd numbers\n";
    cout << "2. Even numbers\n";
    cout << "Choice: ";

    // Validate the player's choice.
    while (!(cin >> choice) || (choice != 1 && choice != 2)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Enter 1 or 2: ";
    }

    // Store the selected number type.
    first_player_symbol = (choice == 1) ? 1 : 0;

    // Assign opposite number types to the two players.
    int symbols[2] = {
        first_player_symbol,
        1 - first_player_symbol
    };

    // Set up each player.
    for (int i = 0; i < 2   ; i++) {
        string name;
        int type;

        // Get the player's name.
        cout << "\nEnter Player " << i + 1 << " name: ";
        getline(cin >> ws, name);

        // Ask the player to choose human or computer.
        cout << "\nChoose player type:\n";
        cout << "1. Human\n";
        cout << "2. Random Computer\n";
        cout << "Choice: ";

        // Validate the player type.
        while (!(cin >> type) || (type != 1 && type != 2)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter 1 or 2: ";
        }

        // Create the selected player type.
        if (type == 1) {
            players[i] = numerical::create_human_player(name, symbols[i]);
        }
        else {
            players[i] = numerical::create_random_player(name, symbols[i]);
        }
    }

    return players;
}

// Get the row, column, and number entered by the human player.
optional<Move<int>>
Numerical_tictactoeGameConsoleUI::get_human_move(const Player<int>& player) {
    int row, col, number;

    cout << "\n" << player.get_name() << "'s turn\n";

    // Get the row from the user.
    cout << "Enter row (0-2): ";
    if (!(cin >> row)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    // Get the column from the user.
    cout << "Enter column (0-2): ";
    if (!(cin >> col)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    // Get the number the player wants to place.
    cout << "Enter number: ";
    if (!(cin >> number)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return nullopt;
    }

    // Return the move containing the position and number.
    return Move<int>(row, col, number);
}

namespace numerical {

    // Initialize a human player with their name and number type.
    HumanPlayer::HumanPlayer(const string& name,int playerId): Player(name, playerId, PlayerType::HUMAN) {}

    // Human moves are entered through the console interface.
    optional<bgf::Move<int>> HumanPlayer::choose_move() {
        return nullopt;
    }

    // Create and return a human player.
    shared_ptr<Player> create_human_player(const string& name,int playerId) {
        return make_shared<HumanPlayer>(name, playerId);
    }

    // Create and return a random computer player.
    shared_ptr<Player> create_random_player(const string& name,int playerId) {
        return make_shared<RandomPlayer>(name, playerId);
    }
}