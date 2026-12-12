#include "Pyramid.h"
#include <iostream>

int main() {
    auto ui    = std::make_shared<Pyramid_UI>();
    auto board = std::make_shared<Pyramid>();
    GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}



/**#include "Ultimate_Tic_Tac_Toe.h"
#include <iostream>


int main() {

    std::cout << "NEW ULTIMATE VERSION\n";
    auto ui    = std::make_shared<Ultimate_UI>();
    auto board = std::make_shared<Ultimate_Tic_Tac_Toe>();

    GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}
/** */



//#include "Fourbyfour.h"

/**int main() {
    auto ui    = std::make_shared<Four_By_Four_UI>();
    auto board = std::make_shared<Four_By_Four_Board>();
    GameEngine<char> game(board, ui->setup_players(), ui);
    game.run();
}
/** */

