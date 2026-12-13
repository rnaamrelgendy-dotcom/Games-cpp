#include "BoardGame_Framework.h"
#include "Ultimate_Tic_Tac_Toe.h"
#include "Numerical_tictactoe.h"
#include "5x5_tictactoe.h"
#include "Word_tictactoe.h"
#include "Obstacals.h"
#include <iostream>
#include <limits>
#include <memory>

using namespace std;

void Word_tictactoe() {
    auto board = make_shared<Wordtictactoe_board>();
    auto ui = make_shared<Wordtictactoe_ConsoelUI>();
    auto players = ui->setup_players();
    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_obstacle() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    auto board = std::make_shared<Obstacals>();
    auto ui = std::make_shared<Obstacals_UI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}
void play_ultimate() {
    auto ui = make_shared<Ultimate_UI>();
    auto board = make_shared<Ultimate_Tic_Tac_Toe>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto board = make_shared<Numerical_tictactoeBoard>();
    auto ui = make_shared<Numerical_tictactoeGameConsoleUI>();
    auto players = ui->setup_players();

    board->set_first_player(ui->get_first_player_symbol());

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_5x5() {
    auto board = make_shared<tictactoe5x5_board>();
    auto ui = make_shared<tictactoe5x5_ConsoleUI>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        cout << "\n==============================\n"
             << "       FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Ultimate Tic-Tac-Toe (9x9)\n"
             << "2. Numerical Tic-Tac-Toe (3x3)\n"
             << "3. 5x5 Tic-Tac-Toe\n"
             << "4. Word Tic-Tac-Toe\n"
             << "5. Obstacals Tic-Tac-Toe\n"
             << "0. Exit\n"
             << "Choose a game: ";

        int choice;

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (choice == 0)
            break;

        switch (choice) {
            case 1:
                play_ultimate();
                break;

            case 2:
                play_numerical();
                break;

            case 3:
                play_5x5();
                break;

            case 4:
                Word_tictactoe();
                break;

            case 5:
                play_obstacle();
                break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
        }
    }

    return 0;
}
