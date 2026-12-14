#ifndef UNTITLED7_DIAMOND_BOARD_H
#define UNTITLED7_DIAMOND_BOARD_H
#include "BoardGame_Framework.h"
using namespace bgf;

// Board class for the Diamond game. The board is 7x7 but only the diamond-shaped cells are used.
// It inherits from the framework's Board<char> and overrides its functions with the Diamond rules.
class Diamond_Board : public Board<char>{
public:
    // Creates an empty 7x7 board.
    Diamond_Board();
    // Places a move on the board if the cell is inside the diamond and empty.
    bool update_board(const bgf::Move<char>& move) override;
    // The player wins with a line of 3 and a line of 4 in different directions.
    bool is_win(const bgf::Player<char>& player) const override;
    // The game is a draw if all diamond cells are used and nobody won.
    bool is_draw(const bgf::Player<char>& player) const override;
    // The game is over if the player wins or it is a draw.
    bool game_is_over(const bgf::Player<char>& player) const override;
    // Removes a move from the board (used by the AI when testing moves).
    bool undo_move(const bgf::Move<char>& move) override;
    // Returns a copy of the board (used by the AI to simulate moves).
    std::unique_ptr<bgf::Board<char>> clone() const override;
    // Returns all empty diamond cells as possible moves.
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    // Checks if a cell is inside the board and inside the diamond shape.
    bool is_valid_cell(int x, int y) const;
    // Finds the longest line of symbol s in direction d (row, column, or one of the diagonals).
    int longest_line(int d, char s) const;

};
// =================UI==================


// Console interface for the Diamond game. It inherits from the framework's ConsoleUI<char>.
class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    // Creates the console UI.
    DiamondConsoleUI();

    // Asks for the names and types of the two players and creates them.
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    // Reads the human player's move from the console.
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};

//=================MiniMax===================

// AI player for Diamond. It uses the minimax algorithm with a depth limit.
class DiamondMinimaxPlayer : public bgf::Player<char> {
private:
    // Maximum search depth, so the AI doesn't take too long on the bigger board.
    static constexpr int MAX_DEPTH = 7;

    // Returns the opponent's symbol (X -> O, O -> X).
    char opponent_symbol() const;
    // Recursive minimax function that gives a score to a board position.
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    // Creates the AI player with a name and a symbol.
    DiamondMinimaxPlayer(std::string name, char symbol);

    // Chooses the best move for the AI.
    std::optional<bgf::Move<char>> choose_move() override;
};


#endif