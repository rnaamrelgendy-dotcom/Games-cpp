#ifndef UNTITLED7_MISERE_BOARD_H
#define UNTITLED7_MISERE_BOARD_H
#include "BoardGame_Framework.h"
using namespace bgf;

class Misere_Board: public Board<char> {
    public:
    Misere_Board();
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    bool undo_move(const Move<char>& move) override;
    bool game_is_over(const Player<char>& player) const override;
    bool is_lose(const Player<char>& player) const override;
    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

//=================MiniMax===================

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board,int depth,bool is_maximizing) const;

public:
    MisereMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
// =================UI==================

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};




#endif
