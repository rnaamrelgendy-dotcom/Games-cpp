
#include "FourInARow.h"
#include <memory>

int main() {

    auto board = std::make_shared<FourInARowBoard>();
    auto ui = std::make_shared<FourInARowUI>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    game.run();

    return 0;
}
