
#pragma once
#include "BoardGame_Framework.h"
using namespace bgf;

class Ultimate_Tic_Tac_Toe : public Board<char> {
private:
    char big_board[3][3];
    int forced_x;
    int forced_y;

    bool is_small_board_full(int board_idx) const;
    char check_small_board_winner(int board_idx) const;
    void update_big_board_status();
    char check_big_board_winner() const;
    bool is_legal(int x, int y) const;

public:
    Ultimate_Tic_Tac_Toe();

    bool update_board(const Move<char>& move) override;
    bool is_win(const Player<char>& player) const override;
    bool is_draw(const Player<char>& player) const override;

    std::vector<Move<char>> get_valid_moves(char symbol) const override;

    std::unique_ptr<Board<char>> clone() const override;

    int get_forced_x() const { return forced_x; }
    int get_forced_y() const { return forced_y; }
};

class Ultimate_UI : public ConsoleUI<char> {
public:
    Ultimate_UI() : ConsoleUI<char>(2) {}   

    std::array<std::shared_ptr<Player<char>>, 2> setup_players() override;
    std::optional<Move<char>> get_human_move(const Player<char>& player) override;
};