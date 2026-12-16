#include "5x5_tictactoe.h"
#include "BoardGame_framework.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <limits>
using namespace std;

// Initialize a 5x5 board with empty cells represented by '.'.
tictactoe5x5_board::tictactoe5x5_board(): Board<char>(5 ,5 , '.') {}

// Check whether the move is valid and place the player's symbol.
bool tictactoe5x5_board::update_board(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    // Check board boundaries, empty cell, and valid player symbol.
    if (in_bounds(x, y) && board[x][y] == '.' && (symbol == 'X' || symbol == 'O')) {
        board[x][y] = symbol;
        n_moves++;

        // Calculate and display the current scores.
        auto [xCount, oCount] = count_XO();

        cout << "\nPlayer X Score: " << xCount << endl;
        cout << "Player O Score: " << oCount << endl;

        return true;
    }
    return false;
}

// Count all possible sequences of three X's and three O's on the board.
std::pair<int, int> tictactoe5x5_board::count_XO() const {
    int xCount = 0;
    int oCount = 0;

    // Visit every cell to check possible winning sequences.
    for (int x = 0; x < board.size(); x++) {
        for (int y = 0 ; y < board[x].size() ; y++) {

            // Check three consecutive cells horizontally.
            if (y+2 < board[x].size()) {
                if (board[x][y] == 'X' && board[x][y+1] == 'X' && board[x][y+2] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x][y+1] == 'O' && board[x][y+2] == 'O') {
                    oCount++;
                }
            }

            // Check three consecutive cells vertically.
            if (x+2 < board.size()) {
                if (board[x][y] == 'X' && board[x+1][y] == 'X' && board[x+2][y] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x+1][y] == 'O' && board[x+2][y] == 'O') {
                    oCount++;
                }
            }

            // Check three consecutive cells diagonally from top-left to bottom-right.
            if (x+2 < board.size() && y+2 < board[x].size()) {
                if (board[x][y] == 'X' && board[x+1][y+1] == 'X' && board[x+2][y+2] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x+1][y+1] == 'O' && board[x+2][y+2] == 'O') {
                    oCount++;
                }
            }

            // Check three consecutive cells diagonally from top-right to bottom-left.
            if (x + 2 < board.size() && y - 2 >= 0) {
                if (board[x][y] == 'X' && board[x+1][y-1] == 'X' && board[x+2][y-2] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x+1][y-1] == 'O' && board[x+2][y-2] == 'O') {
                    oCount++;
                }
            }
        }
    }

    // Return the total number of X and O sequences.
    return{xCount, oCount};
}

// Check if the current player has more sequences of three symbols.
bool tictactoe5x5_board::is_win(const Player<char>& player) const {
    // The game result is checked after 24 moves.
    if (n_moves < 24)
        return false;

    auto [xCount, oCount] = count_XO();

    // X wins if its number of sequences is greater than O's.
    if (player.get_symbol() == 'X')
        return xCount > oCount;

    return oCount > xCount;
}

// Check if the opponent has more sequences, meaning the current player loses.
bool tictactoe5x5_board::is_lose(const Player<char>& player) const {
    if (n_moves < 24)
        return false;

    auto [xCount, oCount] = count_XO();

    // Check whether the opponent has a higher score.
    if (player.get_symbol() == 'X')
        return oCount > xCount;

    return xCount > oCount;
}

// Check if both players have the same number of sequences.
bool tictactoe5x5_board::is_draw(const Player<char>& player) const {
    if (n_moves < 24)
        return false;

    auto [xCount, oCount] = count_XO();

    return xCount == oCount;
}

// Undo a move by clearing its cell and decreasing the move count.
bool tictactoe5x5_board::undo_move(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();

    // Check whether the position is inside the board.
    if (!in_bounds(x, y)) {
        return false;
    }

    // Remove the symbol if the cell contains X or O.
    if (board[x][y] == 'X' || board[x][y] == 'O') {
        board[x][y] = '.';
        n_moves--;
        return true;
    }
    return false;
}

// Create and return a copy of the current board.
std::unique_ptr<Board<char> > tictactoe5x5_board::clone() const {
    return std::make_unique<tictactoe5x5_board>(*this);
}

// Generate all possible moves for the given player.
vector<Move<char> > tictactoe5x5_board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;

    // Check every cell on the board.
    for (int x = 0; x < board.size(); x++) {
        for (int y = 0; y < board[x].size(); y++) {

            // Add a move for every empty cell.
            if (board[x][y] == '.') {
                moves.push_back(Move<char>(x, y, symbol));
            }

        }
    }

    return moves;
}

// Initialize a human player with their name and symbol.
tictactoe5x5_player::tictactoe5x5_player(std::string name, char symbol) : Player<char>(name, symbol, PlayerType::HUMAN){}

// Initialize a random computer player.
tictactoe5x5_RandomPlayer::tictactoe5x5_RandomPlayer(std::string name, char symbol) : RandomPlayer<char>(name, symbol) {}

// Initialize an AI player.
tictactoe5x5_AIPlayer::tictactoe5x5_AIPlayer(std::string name, char symbol): Player<char>(name, symbol, PlayerType::AI) {}

// Return the opposite symbol of the AI player.
char tictactoe5x5_AIPlayer::opponent_symbol() const {
    if (symbol == 'X') {
        return 'O';
    }
    return 'X';
}

// Initialize the console interface for a 5x5 game.
tictactoe5x5_ConsoleUI::tictactoe5x5_ConsoleUI() : ConsoleUI(5) {}

// Set up both players by choosing their types, names, and symbols.
std::array<std::shared_ptr<Player<char> >, 2> tictactoe5x5_ConsoleUI::setup_players() {

    // Ask each player to choose their type.
    PlayerType player1 = prompt_player_type("Player 1");
    PlayerType player2 = prompt_player_type("Player 2");

    string name1 , name2;

    // Get Player 1's name or assign Computer if it is not human.
    if (player1 == PlayerType::HUMAN) {
        name1 = prompt_player_name("Player 1");
    }
    else {
        name1 = "Computer";
    }

    // Get Player 2's name or assign Computer if it is not human.
    if (player2 == PlayerType::HUMAN) {
        name2 = prompt_player_name("Player 2");
    }
    else {
        name2 = "Computer";
    }

    char symbol1;
    char symbol2;

    // Ask Player 1 to choose X or O.
    cout << "Player 1 : Choose X or O" << endl;
    cin >> symbol1;

    // Keep asking until a valid symbol is entered.
    while (symbol1 != 'X' && symbol1 != 'O') {
        cout << "Invalid Choice, Choose again!" << endl;
        cin >> symbol1;
    }

    // Assign the opposite symbol to Player 2.
    if (symbol1 == 'X') {
        symbol2 = 'O';
    }
    else {
        symbol2 = 'X';
    }

    array<shared_ptr<Player<char>>, 2> players;

    // Create Player 1 according to the selected player type.
    if (player1 == PlayerType::HUMAN)
        players[0] = make_shared<tictactoe5x5_player>(name1, symbol1);

    else if (player1 == PlayerType::RANDOM)
        players[0] = make_shared<tictactoe5x5_RandomPlayer>(name1, symbol1);

    else
        players[0] = make_shared<tictactoe5x5_AIPlayer>(name1, symbol1);

    // Create Player 2 according to the selected player type.
    if (player2 == PlayerType::HUMAN)
        players[1] = make_shared<tictactoe5x5_player>(name2, symbol2);

    else if (player2 == PlayerType::RANDOM)
        players[1] = make_shared<tictactoe5x5_RandomPlayer>(name2, symbol2);

    else
        players[1] = make_shared<tictactoe5x5_AIPlayer>(name2, symbol2);

    return players;
}

// Minimax algorithm: evaluate possible moves to choose the best one for the AI.
int tictactoe5x5_AIPlayer::minimax(
    Board<char>& sim_board,
    int depth,
    bool is_maximizing) const {

    // Limit the search to three levels to reduce computation.
    const int MAX_DEPTH = 3;

    // Convert the general board reference into the specific 5x5 board type.
    const tictactoe5x5_board* game_board =
        dynamic_cast<const tictactoe5x5_board*>(&sim_board);

    // Stop if the conversion fails.
    if (!game_board)
        return 0;

    // Evaluate the board when the move limit or maximum depth is reached.
    if (sim_board.get_n_moves() == 24 || depth == MAX_DEPTH) {
        auto [xCount, oCount] = game_board->count_XO();

        // Calculate the AI's score and the opponent's score.
        int aiScore = (this->symbol == 'X') ? xCount : oCount;
        int opponentScore = (this->symbol == 'X') ? oCount : xCount;

        // Return the difference between the two scores.
        return aiScore - opponentScore;
    }

    // Maximizing turn: the AI tries to get the highest possible score.
    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        // Try every valid move available to the AI.
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);

            // Evaluate the result of this move.
            int score = minimax(sim_board, depth + 1, false);

            // Undo the move to try another possibility.
            sim_board.undo_move(move);

            // Keep the highest score found.
            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else {
        // Minimizing turn: the opponent tries to reduce the AI's score.
        int best_score = std::numeric_limits<int>::max();

        // Try every valid move available to the opponent.
        for (const auto& move :
             sim_board.get_valid_moves(opponent_symbol())) {

            sim_board.update_board(move);

            // Evaluate the opponent's move.
            int score = minimax(sim_board, depth + 1, true);

            // Undo the move before checking another possibility.
            sim_board.undo_move(move);

            // Keep the lowest score found.
            best_score = std::min(best_score, score);
            }

        return best_score;
    }
}

// Choose the best move for the AI using the minimax algorithm.
std::optional<Move<char>>
tictactoe5x5_AIPlayer::choose_move() {

    // Get the current game board.
    const Board<char>* board = this->get_board_ptr();

    // Return no move if the board is unavailable.
    if (!board)
        return std::nullopt;

    // Create a copy of the board so the AI can test moves without changing the real board.
    std::unique_ptr<Board<char>> sim_board = board->clone();

    if (!sim_board)
        return std::nullopt;

    // Get all possible moves for the AI.
    vector<Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    // Return no move if there are no available positions.
    if (candidates.empty())
        return std::nullopt;

    // Initialize the best score to the smallest possible integer.
    int best_score = std::numeric_limits<int>::min();

    // Store the best move found.
    std::optional<Move<char>> best_move = std::nullopt;

    // Test every possible move.
    for (const auto& move : candidates) {

        sim_board->update_board(move);

        // Use minimax to evaluate the move and its possible future outcomes.
        int score = minimax(*sim_board, 0, false);

        // Undo the tested move to restore the board.
        sim_board->undo_move(move);

        // Update the best move if a better score is found.
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// Get the row and column entered by the human player.
optional<Move<char> > tictactoe5x5_ConsoleUI::get_human_move(const Player<char> &player) {
    int row, col;

    // Display whose turn it is.
    cout << player.get_symbol() << "turn" << endl;

    // Ask the player to enter a row between 0 and 4.
    cout << "Choose row [0,4]:" << endl;
    cin >> row;

    // Ask again if the row is outside the board.
    if (row < 0 || row > 4) {
        cout << "Invalid choice" << endl;
        cin >> row;
    }

    // Ask the player to enter a column between 0 and 4.
    cout << "Choose column [0,4]:" << endl;
    cin >> col;

    // Ask again if the column is outside the board.
    if (col < 0 || col > 4) {
        cout << "Invalid choice" << endl;
        cin >> col;
    }

    // Return the move with the selected position and player's symbol.
    return Move<char>(row, col, player.get_symbol());
}