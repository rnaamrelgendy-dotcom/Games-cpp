#pragma once
#include "BoardGame_Framework.h"   
#include <array>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace bgf;

class Four_By_Four_Board : public Board<char> {
private:

    bool is_legal(const Move<char>& move, char player_symbol) const;
    bool check_line(char symbol, int x, int y, int dx, int dy) const;

public:
    Four_By_Four_Board();
    std::unique_ptr<bgf::Board<char>> clone() const override;
    bool undo_move(const bgf::Move<char>& move) override; //smart AI and Random bots can use this to backtrack
    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

class Four_By_Four_UI : public ConsoleUI<char> {
public:
    Four_By_Four_UI() : ConsoleUI<char>(2) {}

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};



class Four_By_Four_MinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    Four_By_Four_MinimaxPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};