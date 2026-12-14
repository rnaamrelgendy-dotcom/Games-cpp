#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;

// Board class for Ultimate Tic Tac Toe (9x9 made of nine small 3x3 boards).
// It inherits from the framework's Board<char> and overrides its functions with the Ultimate rules.
class Ultimate_Tic_Tac_Toe : public Board<char> {
private:
    // Big 3x3 board that stores who won each small board (X, O, or D for draw).
    char big_board[3][3];
    // The small board the next player is forced to play in (-1 means anywhere).
    int forced_x;
    int forced_y;

    // Checks if a small board (index 0 to 8) is full.
    bool is_small_board_full(int board_idx) const;
    // Returns the winner of a small board, or ' ' if nobody won it.
    char check_small_board_winner(int board_idx) const;
    // Updates the big board after a move (marks won or drawn small boards).
    void update_big_board_status();
    // Returns the winner of the whole game, or ' ' if nobody won yet.
    char check_big_board_winner() const;
    // Checks if a move follows all the Ultimate rules (including the forced board).
    bool is_legal(int x, int y) const;

public:
    // Creates an empty 9x9 board with no forced small board.
    Ultimate_Tic_Tac_Toe();

    // Places a move if it is legal, then updates the big board and the next forced board.
    bool update_board(const Move<char>& move) override;
    // The player wins if he wins 3 small boards in a row on the big board.
    bool is_win(const Player<char>& player) const override;
    // The game is a draw if nobody won and no small boards are left undecided.
    bool is_draw(const Player<char>& player) const override;
    // Returns all legal moves for the current position.
    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    // Getters to read the forced small board position.
    int get_forced_x() const { return forced_x; }
    int get_forced_y() const { return forced_y; }
};

// Console interface for Ultimate Tic Tac Toe. It inherits from the framework's ConsoleUI<char>.
class Ultimate_UI : public ConsoleUI<char> {
public:
    // Creates the UI (the framework gets the value 2 in the constructor).
    Ultimate_UI() : ConsoleUI<char>(2) {}

    // Asks for the names and types of the two players and creates them.
    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    // Reads the human player's move from the console.
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};