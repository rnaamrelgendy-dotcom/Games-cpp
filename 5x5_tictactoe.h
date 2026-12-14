
#ifndef UNTITLED2_5X5_TICTACTOE_H
#define UNTITLED2_5X5_TICTACTOE_H

#include"BoardGame_framework.h"
using namespace bgf;
using namespace std;

class tictactoe5x5_board : public Board<char>{
public:
    tictactoe5x5_board();

    std::pair<int, int> count_XO() const;

    bool update_board(const Move<char> &move) override;
    bool is_win(const Player<char> &player) const override;
    bool is_lose(const Player<char> &player) const override;
    bool is_draw(const Player<char> &player) const override;

    bool undo_move(const Move<char> &move) override;
    std::unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class tictactoe5x5_player : public Player<char> {
    public:
    tictactoe5x5_player(std:: string name , char symbol);

};

class tictactoe5x5_RandomPlayer : public RandomPlayer<char> {
    public:
    tictactoe5x5_RandomPlayer(std:: string name, char symbol);
};

class tictactoe5x5_AIPlayer : public Player<char> {
    public:
    tictactoe5x5_AIPlayer(std:: string name, char symbol);
    char opponent_symbol() const;
    int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;
    std::optional<Move<char>> choose_move() override;
};

class tictactoe5x5_ConsoleUI : public ConsoleUI<char> {
    public:
    tictactoe5x5_ConsoleUI();

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

#endif