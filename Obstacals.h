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

class Obstacals : public Board<char> {
public:
std::vector<std::pair<int,int>> obstacals;
    Obstacals();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};



class Obstacals_UI : public ConsoleUI<char> {
public:
    Obstacals_UI();

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};