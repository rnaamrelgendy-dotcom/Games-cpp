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

class Pyramid : public Board<char> {
public:
    Pyramid();

    bool update_board(const Move<char>& move) override;
    bool undo_move(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    std::unique_ptr<Board<char>> clone() const override;
    std::vector<Move<char>> get_valid_moves(char symbol) const override;
};

class Pyramid_MinimaxPlayer : public Player<char> {
private:
    char opponent_symbol() const;
    int minimax(Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    Pyramid_MinimaxPlayer(std::string name, char symbol);

    std::optional<Move<char>> choose_move() override;
};

class Pyramid_UI : public ConsoleUI<char> {
public:
    Pyramid_UI() : ConsoleUI<char>(2) {}

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};