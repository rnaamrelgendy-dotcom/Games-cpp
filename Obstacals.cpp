#include "Obstacals.h"
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <string>

Obstacals::Obstacals(): Board<char>(6 , 6 , ' '){

}

bool Obstacals::update_board(const Move<char> &move)
{
     int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    

    if (n_moves % 2 == 0) {
        for (int k = 0; k < 2; k++) {
            int ox, oy;
            do {
                ox = rand() % 6;
                oy = rand() % 6;
            } while (board[ox][oy] != ' ');

            board[ox][oy] = '#';
            obstacals.push_back({ox, oy});
        }
    }
    return true;
}

bool Obstacals::is_win(const Player<char> &player) const
{
    char s = player.get_symbol();

    for (int x = 0; x < board.size(); x++) {
        for (int y = 0 ; y < board[x].size() ; y++) {

            if (y+3 < board[x].size()) {
                if (board[x][y] == s && board[x][y+1] == s && board[x][y+2] == s && board[x][y+3] == s) {
                    return true;
                }
            }

            if (x+3 < board.size()) {
                if (board[x][y] == s && board[x+1][y] == s && board[x+2][y] == s && board[x+3][y] == s) {
                    return true;
                }
            }

            if (x+3 < board.size() && y+3 < board[x].size()) {
                if (board[x][y] == s && board[x+1][y+1] == s && board[x+2][y+2] == s && board[x+3][y+3] == s) {
                    return true;
                }
            }

            if (x+3 < board.size() && y-3 >= 0) {
                if (board[x][y] == s && board[x+1][y-1] == s && board[x+2][y-2] == s && board[x+3][y-3] == s) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool Obstacals::is_draw(const Player<char> &player) const
{
    return n_moves == 18 && !is_win(player);
}

std::unique_ptr<Board<char>> Obstacals::clone() const
{
   return std::make_unique<Obstacals>(*this);
}

std::vector<Move<char>> Obstacals::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int x = 0; x < board.size(); x++) {
        for (int y = 0; y < board[x].size(); y++) {

            if (board[x][y] == ' ') {
                moves.push_back(Move<char>(x, y, symbol));
            }

        }
    }
    return moves;
}

Obstacals_UI::Obstacals_UI()
: bgf::ConsoleUI<char>(6) {
}

std::array<std::shared_ptr<Player<char>>, 2> Obstacals_UI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<Player<char>> {
        std::string name = prompt_player_name(label);

        int choice = 0;
        std::cout << label << " type: 1) Human  2) Random: ";
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> Obstacals_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
