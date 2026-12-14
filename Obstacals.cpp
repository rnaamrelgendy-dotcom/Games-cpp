#include "Obstacals.h"
#include "BoardGame_Framework.h"
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <string>

// Initialize an empty 6x6 board.
Obstacals::Obstacals() : Board<char>(6, 6, ' ') {

}

// Update the board after a player makes a move.
bool Obstacals::update_board(const Move<char> &move)
{
    // Get the move's row, column, and symbol.
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    // Check if the position is valid and empty.
    if (!in_bounds(x, y) || board[x][y] != ' ') {
        return false;
    }

    // Place the player's symbol on the board.
    board[x][y] = sym;
    ++n_moves;

    // After every two moves, add two random obstacles.
    if (n_moves % 2 == 0) {
        for (int k = 0; k < 2; k++) {
            int ox, oy;

            // Keep generating positions until an empty cell is found.
            do {
                ox = rand() % 6;
                oy = rand() % 6;
            } while (board[ox][oy] != ' ');

            // Place the obstacle and save its position.
            board[ox][oy] = '#';
            obstacals.push_back({ox, oy});
        }
    }

    return true;
}

// Check if the player has four consecutive symbols.
bool Obstacals::is_win(const Player<char> &player) const
{
    char s = player.get_symbol();

    // Check every cell on the board.
    for (int x = 0; x < board.size(); x++) {
        for (int y = 0; y < board[x].size(); y++) {

            // Check four consecutive cells horizontally.
            if (y + 3 < board[x].size()) {
                if (board[x][y] == s && board[x][y+1] == s &&
                    board[x][y+2] == s && board[x][y+3] == s) {
                    return true;
                }
            }

            // Check four consecutive cells vertically.
            if (x + 3 < board.size()) {
                if (board[x][y] == s && board[x+1][y] == s &&
                    board[x+2][y] == s && board[x+3][y] == s) {
                    return true;
                }
            }

            // Check four consecutive cells diagonally down-right.
            if (x + 3 < board.size() && y + 3 < board[x].size()) {
                if (board[x][y] == s && board[x+1][y+1] == s &&
                    board[x+2][y+2] == s && board[x+3][y+3] == s) {
                    return true;
                }
            }

            // Check four consecutive cells diagonally down-left.
            if (x + 3 < board.size() && y - 3 >= 0) {
                if (board[x][y] == s && board[x+1][y-1] == s &&
                    board[x+2][y-2] == s && board[x+3][y-3] == s) {
                    return true;
                }
            }
        }
    }

    return false;
}

// Check if the game is a draw.
bool Obstacals::is_draw(const Player<char> &player) const
{
    // The game is a draw if 18 moves have been made and nobody has won.
    return n_moves == 18 && !is_win(player);
}

// Create a copy of the current board.
std::unique_ptr<Board<char>> Obstacals::clone() const
{
    return std::make_unique<Obstacals>(*this);
}

// Get all currently empty positions where a player can move.
std::vector<Move<char>> Obstacals::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;

    // Go through every cell on the board.
    for (int x = 0; x < board.size(); x++) {
        for (int y = 0; y < board[x].size(); y++) {

            // Add the position if it is empty.
            if (board[x][y] == ' ') {
                moves.push_back(Move<char>(x, y, symbol));
            }
        }
    }

    return moves;
}

// Initialize the console UI with a board size of 6.
Obstacals_UI::Obstacals_UI()
    : bgf::ConsoleUI<char>(6) {
}

// Set up the two players.
std::array<std::shared_ptr<Player<char>>, 2> Obstacals_UI::setup_players() {

    // Create a player based on the selected type.
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<Player<char>> {

        // Ask the player to enter their name.
        std::string name = prompt_player_name(label);

        int choice = 0;

        // Ask whether the player is human or random.
        std::cout << label << " type: 1) Human  2) Random: ";

        // Validate the player's choice.
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Please enter 1 or 2: ";
        }

        // Create a random player if option 2 is selected.
        if (choice == 2) {
            return std::make_shared<RandomPlayer<char>>(name, symbol);
        }

        // Otherwise, create a human player.
        return std::make_shared<Player<char>>(name, symbol, PlayerType::HUMAN);
    };

    // Create Player X and Player O.
    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

// Get and validate the move entered by a human player.
std::optional<bgf::Move<char>> Obstacals_UI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    // Ask the player to enter the row and column.
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 5): ";

    // Make sure both coordinates are between 0 and 5.
    while (!(std::cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    // Return the move with the player's symbol.
    return bgf::Move<char>(x, y, player.get_symbol());
}