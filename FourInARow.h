
#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class FourInARowBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.';
    char winning_symbol = BLANK;

    bool check_four(int row, int column, char symbol) const;

public:
    FourInARowBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    char get_winning_symbol() const;
    int evaluate(char ai_symbol) const;
};

class FourInARowAI : public bgf::Player<char> {
private:
    char opponent_symbol() const;

    int minimax(
        FourInARowBoard& sim_board,
        int depth,
        int alpha,
        int beta,
        bool is_maximizing
    ) const;

public:
    FourInARowAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FourInARowUI : public bgf::ConsoleUI<char> {
public:
    FourInARowUI();

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix
    ) const override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};
