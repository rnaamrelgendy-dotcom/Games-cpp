#include "BoardGame_framework.h"
#include "Word_tictactoe.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <limits>
#include <cctype>
#include <unordered_set>
#include <utility>

using namespace std;
using namespace bgf;

// Initialize a 3x3 board with empty cells.
Wordtictactoe_board::Wordtictactoe_board() : Board<char>(3, 3, '.') {}

// Check and apply a player's move.
bool Wordtictactoe_board::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Convert the entered letter to uppercase.
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    // Check that the position is valid, empty, and contains a letter.
    if (in_bounds(x, y) && board[x][y] == '.' && (letter >= 'A' && letter <= 'Z')) {
        board[x][y] = letter;
        n_moves++;
        return true;
    }

    return false;
}

// Check whether any row, column, or diagonal forms a valid word.
bool Wordtictactoe_board::check_file() const {

    // Load dictionary words from the file and store them in a set.
    static const unordered_set<string> dictionary = [] {
        unordered_set<string> s;
        ifstream dic_file("dic.txt");
        string line;

        while (getline(dic_file, line)) {

            // Remove extra spaces and line-ending characters.
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
                line.pop_back();
            }

            // Convert dictionary words to uppercase.
            for (char& c : line) {
                c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
            }

            s.insert(line);
        }

        return s;
    }();

    // No words can be checked if the dictionary is empty.
    if (dictionary.empty()) {
        return false;
    }

    vector<string> words;

    // Collect all horizontal and vertical words.
    for (int i = 0; i < 3; i++) {
        string hor_word;
        string ver_word;

        for (int j = 0; j < 3; j++) {
            hor_word.push_back(board[i][j]);
            ver_word.push_back(board[j][i]);
        }

        words.push_back(hor_word);
        words.push_back(ver_word);
    }

    // Collect both diagonal words.
    string rightDiagonal_word;
    string leftDiagonal_word;

    for (int i = 0; i < 3; i++) {
        rightDiagonal_word.push_back(board[i][i]);
        leftDiagonal_word.push_back(board[i][2 - i]);
    }

    words.push_back(rightDiagonal_word);
    words.push_back(leftDiagonal_word);

    // Check whether any collected word exists in the dictionary.
    for (const string& word : words) {
        if (dictionary.count(word) > 0) {
            return true;
        }
    }

    return false;
}

// A player wins when a valid word is formed.
bool Wordtictactoe_board::is_win(const Player<char>& player) const {
    return check_file();
}

// Check whether the board is full without a winning word.
bool Wordtictactoe_board::is_draw(const Player<char>& player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }

    return false;
}

// Remove a move from the board.
bool Wordtictactoe_board::undo_move(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    // Convert the letter to uppercase before comparing it.
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y)) return false;

    // Remove the letter only if it matches the selected cell.
    if (board[x][y] == letter) {
        board[x][y] = '.';
        n_moves--;
        return true;
    }

    return false;
}

// Create a copy of the board for AI simulations.
std::unique_ptr<Board<char>> Wordtictactoe_board::clone() const {
    return std::unique_ptr<Board<char>>(new Wordtictactoe_board(*this));
}

// Return all empty positions as possible moves.
vector<Move<char>> Wordtictactoe_board::get_valid_moves(char symbol) const {
    vector<Move<char>> valid_moves;

    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 3; y++) {

            // Add the cell if it is empty.
            if (board[x][y] == '.') {
                valid_moves.push_back(Move<char>(x, y, symbol));
            }
        }
    }

    return valid_moves;
}

// Initialize a human player.
Wordtictactoe_player::Wordtictactoe_player(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::HUMAN) {}

// Initialize a random player.
Wordtictactoe_RandomPlayer::Wordtictactoe_RandomPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::RANDOM) {}

// Initialize an AI player.
Wordtictactoe_AIPlayer::Wordtictactoe_AIPlayer(string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

// Initialize the console interface for a 3x3 game.
Wordtictactoe_ConsoelUI::Wordtictactoe_ConsoelUI() : ConsoleUI<char>(3) {}

// Let the random player choose an empty cell and a random letter.
optional<Move<char>> Wordtictactoe_RandomPlayer::choose_move() {
    const Board<char>* current_board = get_board_ptr();

    // Stop if no board is connected to the player.
    if (!current_board)
        return nullopt;

    vector<pair<int, int>> empty_cells;

    // Find all empty cells.
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (current_board->get_cell(i, j) == '.') {
                empty_cells.push_back({i, j});
            }
        }
    }

    // Stop if there are no empty cells.
    if (empty_cells.empty())
        return nullopt;

    // Create a random number generator.
    static mt19937 rng(random_device{}());

    // Choose a random empty position.
    uniform_int_distribution<int> position_dist(
        0, static_cast<int>(empty_cells.size()) - 1
    );

    // Choose a random letter from A to Z.
    uniform_int_distribution<int> letter_dist('A', 'Z');

    auto position = empty_cells[position_dist(rng)];
    char letter = static_cast<char>(letter_dist(rng));

    // Return the selected position and letter.
    return Move<char>(
        position.first,
        position.second,
        letter
    );
}

// Use Minimax to evaluate possible moves for the AI.
int Wordtictactoe_AIPlayer::minimax(Board<char>& sim_board, int depth, bool is_maximizing) const {

    // Create a temporary player to check the game status.
    Player<char> probe("Probe", '?', PlayerType::AI);

    // Give a score depending on which player formed a word.
    if (sim_board.is_win(probe)) {
        if (is_maximizing)
            return -10 + depth;

        return 10 - depth;
    }

    // A draw has a score of zero.
    if (sim_board.is_draw(probe))
        return 0;

    // Stop searching when the maximum depth is reached.
    if (depth >= 2)
        return 0;

    // The maximizing player tries to get the highest score.
    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                // Skip occupied cells.
                if (sim_board.get_cell(i, j) != '.')
                    continue;

                // Try every possible letter.
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    Move<char> move(i, j, letter);

                    if (!sim_board.update_board(move))
                        continue;

                    // Evaluate the next possible move.
                    int score = minimax(
                        sim_board,
                        depth + 1,
                        false
                    );

                    // Undo the simulated move.
                    sim_board.undo_move(move);

                    best_score = max(best_score, score);
                }
            }
        }

        return best_score;
    }

    // The minimizing player tries to get the lowest score.
    else {
        int best_score = numeric_limits<int>::max();

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {

                // Skip occupied cells.
                if (sim_board.get_cell(i, j) != '.')
                    continue;

                // Try every possible letter.
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    Move<char> move(i, j, letter);

                    if (!sim_board.update_board(move))
                        continue;

                    // Evaluate the next possible move.
                    int score = minimax(
                        sim_board,
                        depth + 1,
                        true
                    );

                    // Undo the simulated move.
                    sim_board.undo_move(move);

                    best_score = min(best_score, score);
                }
            }
        }

        return best_score;
    }
}

// Choose the best move by testing possible moves using Minimax.
optional<Move<char>> Wordtictactoe_AIPlayer::choose_move() {
    const Board<char>* board = get_board_ptr();

    // Check that the player has a board.
    if (!board)
        return nullopt;

    // Create a separate board for testing moves.
    unique_ptr<Board<char>> sim_board = board->clone();

    if (!sim_board)
        return nullopt;

    vector<Move<char>> candidates;

    // Generate all possible positions and letters.
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {

            if (sim_board->get_cell(i, j) != '.')
                continue;

            for (char letter = 'A'; letter <= 'Z'; letter++) {
                candidates.push_back(
                    Move<char>(i, j, letter)
                );
            }
        }
    }

    // Stop if no moves are available.
    if (candidates.empty())
        return nullopt;

    // Shuffle moves to add variety when scores are equal.
    static mt19937 rng(random_device{}());
    shuffle(candidates.begin(), candidates.end(), rng);

    int best_score = numeric_limits<int>::min();
    optional<Move<char>> best_move = nullopt;

    // Test each candidate move.
    for (const auto& move : candidates) {
        if (!sim_board->update_board(move))
            continue;

        // Calculate the move's score.
        int score = minimax(
            *sim_board,
            1,
            false
        );

        // Restore the board after testing the move.
        sim_board->undo_move(move);

        // Keep the move with the highest score.
        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// Create the two players based on the selected player types.
std::array<shared_ptr<Player<char>>, 2> Wordtictactoe_ConsoelUI::setup_players() {
    char letter1 = 'X';
    char letter2 = 'O';

    // Ask the user to choose each player's type.
    PlayerType player1 = prompt_player_type("Player1");
    PlayerType player2 = prompt_player_type("Player2");

    string name1, name2;

    // Get names for human players and use Computer for others.
    if (player1 == PlayerType::HUMAN) {
        name1 = prompt_player_name("Player1");
    }
    else {
        name1 = "Computer";
    }

    if (player2 == PlayerType::HUMAN) {
        name2 = prompt_player_name("Player2");
    }
    else {
        name2 = "Computer";
    }

    array<shared_ptr<Player<char>>, 2> players;

    // Create the first player.
    if (player1 == PlayerType::HUMAN)
        players[0] = make_shared<Wordtictactoe_player>(name1, letter1);
    else if (player1 == PlayerType::RANDOM)
        players[0] = make_shared<Wordtictactoe_RandomPlayer>(name1, letter1);
    else
        players[0] = make_shared<Wordtictactoe_AIPlayer>(name1, letter1);

    // Create the second player.
    if (player2 == PlayerType::HUMAN)
        players[1] = make_shared<Wordtictactoe_player>(name2, letter2);
    else if (player2 == PlayerType::RANDOM)
        players[1] = make_shared<Wordtictactoe_RandomPlayer>(name2, letter2);
    else
        players[1] = make_shared<Wordtictactoe_AIPlayer>(name2, letter2);

    return players;
}

// Get and validate a move entered by a human player.
optional<Move<char>>
Wordtictactoe_ConsoelUI::get_human_move(const Player<char>& player) {
    int row, col;
    string letter;

    while (true) {
        cout << "\n" << player.get_name() << "'s turn" << endl;

        // Get and validate the row.
        cout << "Choose row [0-2]: ";
        if (!(cin >> row)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a number." << endl;
            continue;
        }

        if (row < 0 || row > 2) {
            cout << "Invalid row! Choose 0, 1, or 2." << endl;
            continue;
        }

        // Get and validate the column.
        cout << "Choose column [0-2]: ";
        if (!(cin >> col)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a number." << endl;
            continue;
        }

        if (col < 0 || col > 2) {
            cout << "Invalid column! Choose 0, 1, or 2." << endl;
            continue;
        }

        // Check whether the selected cell is empty.
        const Board<char>* current_board = player.get_board_ptr();

        if (current_board && current_board->get_cell(row, col) != '.') {
            cout << "This cell is already occupied!" << endl;
            continue;
        }

        // Get and validate the letter.
        cout << "Enter a letter [A-Z]: ";
        if (!(cin >> letter)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!" << endl;
            continue;
        }

        // Make sure the input contains exactly one character.
        if (letter.size() != 1) {
            cout << "Please enter exactly one letter." << endl;
            continue;
        }

        // Convert the letter to uppercase.
        char letter_input = static_cast<char>(
            toupper(static_cast<unsigned char>(letter[0]))
        );

        // Accept only letters from A to Z.
        if (letter_input < 'A' || letter_input > 'Z') {
            cout << "Invalid letter! Choose A-Z." << endl;
            continue;
        }

        // Return the valid move.
        return Move<char>(row, col, letter_input);
    }
}