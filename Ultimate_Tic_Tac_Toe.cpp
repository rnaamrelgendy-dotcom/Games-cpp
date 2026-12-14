#include "Ultimate_Tic_Tac_Toe.h"
#include <iostream>
#include <limits>
#include <string>

// Constructor: creates the 9x9 board, empties the 3x3 big board (which tracks who won each
// small board), and sets forced_x/forced_y to -1 meaning the first player can play anywhere.
Ultimate_Tic_Tac_Toe::Ultimate_Tic_Tac_Toe() : Board<char>(9, 9, ' ') {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            big_board[i][j] = ' ';
        }
    }
    forced_x = -1;
    forced_y = -1;
}

// Checks if a small board (index 0 to 8) is completely full, with no empty cells.
bool Ultimate_Tic_Tac_Toe::is_small_board_full(int board_idx) const {
    int bx = (board_idx / 3) * 3;
    int by = (board_idx % 3) * 3;

    for (int i = bx; i < bx + 3; ++i) {
        for (int j = by; j < by + 3; ++j) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

// Checks one small board for 3 in a row (rows, columns, diagonals).
// Returns the winner's symbol, or ' ' if nobody won it.
char Ultimate_Tic_Tac_Toe::check_small_board_winner(int board_idx) const {
    int bx = (board_idx / 3) * 3;
    int by = (board_idx % 3) * 3;

    for (int i = 0; i < 3; ++i) {
        // rows
        if (board[bx + i][by] != ' ' &&
            board[bx + i][by] == board[bx + i][by + 1] &&
            board[bx + i][by] == board[bx + i][by + 2]) {
            return board[bx + i][by];
        }
        // columns
        if (board[bx][by + i] != ' ' &&
            board[bx][by + i] == board[bx + 1][by + i] &&
            board[bx][by + i] == board[bx + 2][by + i]) {
            return board[bx][by + i];
        }
    }
    // diagonal (left to right)
    if (board[bx][by] != ' ' &&
        board[bx][by] == board[bx + 1][by + 1] &&
        board[bx][by] == board[bx + 2][by + 2]) {
        return board[bx][by];
    }
    // diagonal (right to left)
    if (board[bx][by + 2] != ' ' &&
        board[bx][by + 2] == board[bx + 1][by + 1] &&
        board[bx][by + 2] == board[bx + 2][by]) {
        return board[bx][by + 2];
    }

    return ' ';
}

// Updates the big 3x3 board after a move: if a small board was won, it saves the winner's symbol;
// if a small board is full with no winner, it marks it as 'D' (draw).
void Ultimate_Tic_Tac_Toe::update_big_board_status() {
    for (int i = 0; i < 9; ++i) {
        int bx = i / 3;
        int by = i % 3;
        if (big_board[bx][by] == ' ') {
            char winner = check_small_board_winner(i);
            if (winner != ' ') {
                big_board[bx][by] = winner;
            } else if (is_small_board_full(i)) {
                big_board[bx][by] = 'D';
            }
        }
    }
}

// Checks the big board for 3 small boards in a row (draw boards 'D' don't count).
// Returns the winner's symbol of the whole game, or ' ' if nobody won yet.
char Ultimate_Tic_Tac_Toe::check_big_board_winner() const {
    for (int i = 0; i < 3; ++i) {
        // rows
        if (big_board[i][0] != ' ' && big_board[i][0] != 'D' &&
            big_board[i][0] == big_board[i][1] &&
            big_board[i][0] == big_board[i][2]) {
            return big_board[i][0];
        }
        // columns
        if (big_board[0][i] != ' ' && big_board[0][i] != 'D' &&
            big_board[0][i] == big_board[1][i] &&
            big_board[0][i] == big_board[2][i]) {
            return big_board[0][i];
        }
    }
    if (big_board[0][0] != ' ' && big_board[0][0] != 'D' &&
        big_board[0][0] == big_board[1][1] &&
        big_board[0][0] == big_board[2][2])
        return big_board[0][0];

    if (big_board[0][2] != ' ' && big_board[0][2] != 'D' &&
        big_board[0][2] == big_board[1][1] &&
        big_board[0][2] == big_board[2][0])
        return big_board[0][2];

    return ' ';
}

// The player wins the whole game if the big board winner is their symbol.
bool Ultimate_Tic_Tac_Toe::is_win(const Player<char>& player) const {
    return check_big_board_winner() == player.get_symbol();
}

// Draw: nobody won the big board and there are no undecided small boards left.
bool Ultimate_Tic_Tac_Toe::is_draw(const Player<char>& player) const {
    if (check_big_board_winner() != ' ') return false;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (big_board[i][j] == ' ') return false;
    return true;
}

// Checks if a move is legal: the cell must be inside the board and empty,
// its small board must not be full or already won, and if the player is forced
// to play in a specific small board, the move must be inside that board.
bool Ultimate_Tic_Tac_Toe::is_legal(int x, int y) const {
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    int small_board_idx = (x / 3) * 3 + (y / 3);

    if (is_small_board_full(small_board_idx)) return false;
    if (check_small_board_winner(small_board_idx) != ' ') return false;

    if (forced_x != -1 && forced_y != -1) {
        int forced_small_board_idx = forced_x * 3 + forced_y;
        if (small_board_idx != forced_small_board_idx) return false;
    }
    return true;
}

// Places a move if it is legal, then updates the big board and decides where the next player
// must play: the cell position inside the small board (x % 3, y % 3) points to the next small board.
// If that board is full or already won, the next player can play anywhere (forced = -1).
bool Ultimate_Tic_Tac_Toe::update_board(const Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!is_legal(x, y)) {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;

    update_big_board_status();

    int next_x = x % 3;
    int next_y = y % 3;
    int next_idx = next_x * 3 + next_y;

    if (is_small_board_full(next_idx) || check_small_board_winner(next_idx) != ' ') {
        forced_x = -1;
        forced_y = -1;
    } else {
        forced_x = next_x;
        forced_y = next_y;
    }

    return true;
}

// Returns a list of all legal moves for the given symbol (used by random players).
std::vector<Move<char>> Ultimate_Tic_Tac_Toe::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < 9; ++i)
        for (int j = 0; j < 9; ++j)
            if (is_legal(i, j))
                moves.emplace_back(i, j, symbol);
    return moves;
}

// Reads the human's move (row and column) from the console.
// If the input is not numbers, it clears the error and returns no move.
std::optional<Move<char>> Ultimate_UI::get_human_move(const Player<char>& player) {
    int x, y;
    std::cout << "Player " << player.get_name() << " (" << player.get_symbol()
        << "), enter your move (row and column): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return Move<char>(x, y, player.get_symbol());
}

// Asks for each player's name and type (1. Human or 2. Random),
// then creates the two players with symbols X and O.
std::array<std::shared_ptr<Player<char>>, 2> Ultimate_UI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string name;
        std::cout << "Enter name for Player " << (i + 1) << ": ";
        std::getline(std::cin >> std::ws, name);

        int choice;
        std::cout << "Choose type for Player " << (i + 1) << " (1. Human, 2. Random): ";
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2)
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
        else
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
    }
    return players;
}