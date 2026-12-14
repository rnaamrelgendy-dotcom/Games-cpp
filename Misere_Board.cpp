#include "Misere_Board.h"
#include "XO_Game.h"
#include <algorithm>
#include <limits>
#include <utility>

// Constructor: creates a 3x3 board and fills every cell with a space (empty cell).
Misere_Board::Misere_Board(): Board<char>(3,3) {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            board[i][j] = ' ';
        }
    }
}

// Places a symbol on the board if the move is valid.
// Returns false if the cell is outside the board or already taken.
bool Misere_Board::update_board(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym= move.get_symbol();

    if (!in_bounds(x,y)||board[x][y] != ' ') {
        return false;
    }
    board[x][y] = sym;
    n_moves++;
    return true;
}

// Misere rule: returns true if THIS player has made 3 in a row (rows, columns, or diagonals).
// Making a line means the player loses.
bool Misere_Board::is_lose(const Player<char> &player) const {
    char sym = player.get_symbol();
    for (int i = 0; i < 3; ++i) {
        //rows check
        if (board[i][0]==sym && board[i][1]==sym && board[i][2]==sym) {
            return true;
        }
        // colmns check
        if (board[0][i]==sym && board[1][i]==sym && board[2][i]==sym) {
            return true;
        }
    }
    if (board[0][0]==sym && board[1][1]==sym && board[2][2]==sym) {
        return true;
    }
    if (board[0][2]==sym && board[1][1]==sym && board[2][0]==sym) {
        return true;
    }
    return false;
}

// Returns true if the player wins. In Misere a player wins when the OPPONENT
// made 3 in a row, so we find the opponent's symbol and check for a line of it.
bool Misere_Board::is_win(const Player<char> &player) const {
    char sym = player.get_symbol();
    char opp;
    if (sym =='X') opp='O';
    else  opp='X';
    for (int i = 0; i < 3; ++i) {
        if (board[i][0]==opp && board[i][1]==opp && board[i][2]==opp) {
            return true;
        }
        // colmns check
        if (board[0][i]==opp && board[1][i]==opp && board[2][i]==opp) {
            return true;
        }
    }
    //diagonals
    if (board[0][0]==opp && board[1][1]==opp && board[2][2]==opp) {
        return true;
    }
    if (board[0][2]==opp && board[1][1]==opp && board[2][0]==opp) {
        return true;
    }
    return false;

}

// Draw: the board is full (9 moves) and nobody won or lost.
bool Misere_Board::is_draw(const Player<char>& player) const {
    return n_moves==9&&!is_lose(player)&&!is_win(player);
}

// The game ends when the player wins, loses, or the game is a draw.
bool Misere_Board::game_is_over(const Player<char> &player) const {
    return is_win(player) || is_lose(player) || is_draw(player);
}

// Removes a move from the board (used by minimax to go back after trying a move).
// Returns false if the cell is outside the board or already empty.
bool Misere_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == ' ' ){
        return false;
    }

    board[x][y] =char{};
    --n_moves;
    return true;
}

// Makes a full copy of the board, so the AI can test moves without changing the real game.
std::unique_ptr<Board<char>> Misere_Board::clone() const {
    return std::make_unique<Misere_Board>(*this);
}

// Returns a list of all empty cells as possible moves for the given symbol.
std::vector<bgf::Move<char>> Misere_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==============MiniMaxi=============

// Constructor: creates an AI player with a name and a symbol.
MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol):bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

// Returns the opponent's symbol (X -> O, O -> X).
char MisereMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

// Minimax algorithm: tries every possible future move recursively and gives the board a score.
// is_maximizing = true  -> it is the AI's turn (wants the highest score).
// is_maximizing = false -> it is the opponent's turn (wants the lowest score).
// If the AI made a line it loses (negative score), if the opponent made a line the AI wins
// (positive score). depth makes faster results better.
int MisereMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_lose(self_probe)) return depth - 10;
    if (sim_board.is_lose(opp_probe)) return 10 - depth;
    if (sim_board.is_draw(self_probe)) return 0;

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false));
            sim_board.undo_move(move);
        }
        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

// Chooses the AI's move: copies the board, tries every valid move,
// scores each one with minimax, and returns the move with the best score.
std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol);
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

//=====================UIMisere_console======================

// Constructor: sets up the console UI for a 3x3 board.
MisereConsoleUI::MisereConsoleUI(): bgf::ConsoleUI<char>(3) {
}

// Asks for each player's name and type (human / random / smart AI)
// and creates the matching player object for X and O.
std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                return std::make_shared<MisereMinimaxPlayer>(name, symbol);
            case bgf::PlayerType::HUMAN:
            default:
                return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

// Reads the human's move (x and y from 0 to 2) and keeps asking until the input is valid.
std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}