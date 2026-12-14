#ifndef UNTITLED7_MISERE_BOARD_H
#define UNTITLED7_MISERE_BOARD_H
#include "BoardGame_Framework.h"
using namespace bgf;

// Board class for Misere Tic Tac Toe (3x3). It inherits from the framework's Board<char>
// and overrides its functions with the Misere rules (making 3 in a row means you lose).
class Misere_Board: public Board<char> {
    public:
    // Creates an empty 3x3 board.
    Misere_Board();
    // Places a move on the board if it is valid.
    bool update_board(const Move<char>& move) override;
    // The player wins if the opponent made 3 in a row.
    bool is_win(const Player<char>& player) const override;
    // The game is a draw if the board is full and nobody won or lost.
    bool is_draw(const Player<char>& player) const override;
    // Removes a move from the board (used by the AI when testing moves).
    bool undo_move(const Move<char>& move) override;
    // The game is over if the player wins, loses, or it is a draw.
    bool game_is_over(const Player<char>& player) const override;
    // The player loses if he made 3 in a row.
    bool is_lose(const Player<char>& player) const override;
    // Returns a copy of the board (used by the AI to simulate moves).
    std::unique_ptr<Board<char>> clone() const override;
    // Returns all empty cells as possible moves.
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

//=================MiniMax===================

// Smart AI player for Misere. It uses the minimax algorithm to choose the best move.
class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    // Returns the opponent's symbol (X -> O, O -> X).
    char opponent_symbol() const;
    // Recursive minimax function that gives a score to a board position.
    int minimax(bgf::Board<char>& sim_board,int depth,bool is_maximizing) const;

public:
    // Creates the AI player with a name and a symbol.
    MisereMinimaxPlayer(std::string name, char symbol);

    // Chooses the best move for the AI.
    std::optional<bgf::Move<char>> choose_move() override;
};
// =================UI==================

// Console interface for the Misere game. It inherits from the framework's ConsoleUI<char>.
class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    // Creates the UI for a 3x3 board.
    MisereConsoleUI();
    // Asks for the names and types of the two players and creates them.
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    // Reads the human player's move from the console.
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};




#endif