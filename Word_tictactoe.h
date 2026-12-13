#ifndef UNTITLED2_WORD_TICTACTOE_H
#define UNTITLED2_WORD_TICTACTOE_H

#include"BoardGame_framework.h"
#include<fstream>
using namespace bgf;
using namespace std;

class Wordtictactoe_board : public Board<char>{
public:
    Wordtictactoe_board();

    bool check_file() const;

    bool update_board(const Move<char> &move) override;
    bool is_win(const Player<char> &player) const override;
    bool is_draw(const Player<char> &player) const override;

    bool undo_move(const Move<char> &move) override;
    std::unique_ptr<Board<char>> clone() const override;
    vector<Move<char>> get_valid_moves(char symbol) const override;
};

class Wordtictactoe_player : public Player<char> {
public:
    Wordtictactoe_player(string name, char symbol);

};

class Wordtictactoe_RandomPlayer : public Player<char> {
public:
    Wordtictactoe_RandomPlayer(string name, char symbol);

    optional<Move<char>> choose_move() override;
};

class Wordtictactoe_AIPlayer : public Player<char> {
public:
    Wordtictactoe_AIPlayer(string name, char symbol);

    int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;
    std::optional<Move<char>> choose_move() override;
};

class Wordtictactoe_ConsoelUI : public ConsoleUI<char> {
public:
    Wordtictactoe_ConsoelUI();

    std::array<shared_ptr<Player<char>>, 2> setup_players() override;
    optional<Move<char>> get_human_move(const Player<char>& player) override;
};

#endif