#include "SUS.h"
#include <iostream>
#include <memory>

int main() {
    auto board = std::make_shared<SUSBoard>();
    auto ui = std::make_shared<SUSConsoleUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();

    std::cout << players[0]->get_name() << " (S) score: "
              << board->get_player1_score() << '\n';

    std::cout << players[1]->get_name() << " (U) score: "
              << board->get_player2_score() << '\n';

    return 0;
}