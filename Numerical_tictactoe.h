
#ifndef UNTITLED2_NUMERICAL_TICTACTOE_H
#define UNTITLED2_NUMERICAL_TICTACTOE_H

#include "BoardGame_framework.h"
#include <memory>
#include <string>
#include <iostream>
#include <iomanip>
#include <optional>
#include <array>
#include <vector>

using namespace bgf;
using namespace std;

class Numerical_tictactoeBoard : public Board<int> {
private:
    int first_player = 1;

public:
    Numerical_tictactoeBoard();

    bool update_board(const Move<int>& move) override;
    bool is_win(const Player<int>& player) const override;
    bool is_draw(const Player<int>& player) const override;
    bool undo_move(const Move<int>& move) override;

    unique_ptr<Board<int>> clone() const override;
    vector<Move<int>> get_valid_moves(int symbol) const override;

    void set_first_player(int val);
};

class Numerical_tictactoeGameConsoleUI : public ConsoleUI<int> {
private:
    int first_player_symbol = 1;

public:
    Numerical_tictactoeGameConsoleUI();

    void display_board_matrix(
        const vector<vector<int>>& matrix
    ) const override;

    array<shared_ptr<Player<int>>, 2> setup_players() override;

    optional<Move<int>> get_human_move(
        const Player<int>& player
    ) override;

    int get_first_player_symbol() const {
        return first_player_symbol;
    }
};

namespace numerical {

    using PlayerType = bgf::PlayerType;
    using Player = bgf::Player<int>;
    using RandomPlayer = bgf::RandomPlayer<int>;
    using UI = bgf::UI<int>;

    class HumanPlayer : public Player {

    public:
        HumanPlayer(const string& name, int playerId);

        optional<bgf::Move<int>> choose_move() override;
    };

    shared_ptr<Player> create_human_player(
        const string& name,
        int playerId
    );

    shared_ptr<Player> create_random_player(
        const string& name,
        int playerId
    );

}

#endif
