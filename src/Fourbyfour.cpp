
#include "Fourbyfour.h"
#include "BoardGame_Framework.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <cstdlib>


Four_By_Four_Board::Four_By_Four_Board() : Board<char>(4, 4, ' ') {
    board[0][0] = 'O'; board[0][1] = 'X'; board[0][2] = 'O'; board[0][3] = 'X';
    board[3][0] = 'X'; board[3][1] = 'O'; board[3][2] = 'X'; board[3][3] = 'O';
}

bool Four_By_Four_Board::is_legal(const Move<char>& move, char player_symbol) const {
    if (!move.has_origin()) return false;

    int x = move.get_x();
    int y = move.get_y();
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();

    if (!in_bounds(x, y) || !in_bounds(fx, fy)) return false;
    if (board[fx][fy] != player_symbol) return false;     
    if (board[x][y] != ' ') return false;                  
    if (abs(fx - x) + abs(fy - y) != 1) return false;      
    return true;
}


bool Four_By_Four_Board::check_line(char symbol, int x, int y, int dx, int dy) const {
    for (int i = 0; i < 3; ++i) {
        if (!in_bounds(x, y) || board[x][y] != symbol) {
            return false;
        }
        x += dx;
        y += dy;
    }
    return true;
}


bool Four_By_Four_Board::update_board(const Move<char>& move) {
    if (!is_legal(move, move.get_symbol())) {
        return false;
    }
    board[*move.get_from_x()][*move.get_from_y()] = ' ';
    board[move.get_x()][move.get_y()] = move.get_symbol();
    n_moves++;
    return true;
}


bool Four_By_Four_Board::is_win(const Player<char>& player) const {
    char symbol = player.get_symbol();
    int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int x = 0; x < 4; ++x)
        for (int y = 0; y < 4; ++y)
            for (auto& d : directions)
                if (check_line(symbol, x, y, d[0], d[1]))
                    return true;
    return false;
}

bool Four_By_Four_Board::is_draw(const Player<char>& player) const {
    return n_moves >= 50 && !is_win(player);
}

std::vector<Move<char>> Four_By_Four_Board::get_valid_moves(char symbol) const {
    std::vector<Move<char>> valid_moves;
    int directions[4][2] = { {-1, 0}, {1, 0}, {0, -1}, {0, 1} };

    for (int x = 0; x < 4; ++x) {
        for (int y = 0; y < 4; ++y) {
            if (board[x][y] == symbol) {
                for (auto& d : directions) {
                    int nx = x + d[0];
                    int ny = y + d[1];
                    if (in_bounds(nx, ny) && board[nx][ny] == ' ') {
                        valid_moves.emplace_back(nx, ny, symbol, x, y);
                    }
                }
            }
        }
    }
    return valid_moves;
}

std::array<std::shared_ptr<Player<char>>, 2> Four_By_Four_UI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };

    for (int i = 0; i < 2; ++i) {
        std::string name;
        std::cout << "Enter name for Player " << (i + 1) << ": ";
        std::getline(std::cin >> std::ws, name);

        int choice;
        std::cout << "Choose type for Player " << (i + 1) << " (1. Human, 2. Random, 3. Smart AI): ";
        while (!(std::cin >> choice) || choice < 1 || choice > 3) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Please enter 1, 2 or 3: ";
        }

        if (choice == 1) {
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
        } else if (choice == 2) {
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<Four_By_Four_MinimaxPlayer>(name, symbols[i]);
        }
    }
    return players;
}

std::optional<Move<char>> Four_By_Four_UI::get_human_move(const Player<char>& player) {
    int x, y, fx, fy;
    std::cout << "Player " << player.get_name() << " (" << player.get_symbol()
              << "), enter your move (from_row from_col to_row to_col, 0-3): ";

    if (!(std::cin >> fx >> fy >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return Move<char>(x, y, player.get_symbol(), fx, fy);
}


std::unique_ptr<bgf::Board<char>> Four_By_Four_Board::clone() const {
    auto new_board = std::make_unique<Four_By_Four_Board>();
    new_board->board = this->board;
    new_board->n_moves = this->n_moves;
    return new_board;
}

std::optional<bgf::Move<char>> Four_By_Four_MinimaxPlayer::choose_move(){
     std::unique_ptr<Board<char>> sim_board = this->get_board_ptr()->clone();
    if (!sim_board) return std::nullopt;

    std::vector<Move<char>> candidates = sim_board->get_valid_moves(this->get_symbol());
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<Move<char>> best_move = std::nullopt;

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

bool Four_By_Four_Board::undo_move(const bgf::Move<char>& move) {
    if (!move.has_origin()) return false;

    int x = move.get_x();
    int y = move.get_y();
    int fx = *move.get_from_x();
    int fy = *move.get_from_y();

    if (!in_bounds(x, y) || !in_bounds(fx, fy)) return false;
    if (board[x][y] != move.get_symbol()) return false; 

    board[x][y] = ' '; 
    board[fx][fy] = move.get_symbol(); 
    n_moves--;
    return true;
}

Four_By_Four_MinimaxPlayer::Four_By_Four_MinimaxPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

char Four_By_Four_MinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Four_By_Four_MinimaxPlayer::minimax(Board<char>& sim_board, int depth, bool is_maximizing) const {
    const int MAX_DEPTH = 4;  

    Player<char> me("me", this->symbol, PlayerType::AI);
    Player<char> opp("opp", opponent_symbol(), PlayerType::AI);

    if (sim_board.is_win(me))  return 10 - depth;   
    if (sim_board.is_win(opp)) return depth - 10;   
    if (depth >= MAX_DEPTH || sim_board.is_draw(me)) return 0;

    char current;
    if (is_maximizing)
    current = this->symbol;
    else current = opponent_symbol();
    std::vector<Move<char>> moves = sim_board.get_valid_moves(current);
    if (moves.empty()) return 0;

    int best;
    if (is_maximizing)
    best = -1000;   
    else
    best = 1000;    

    for (const auto& move : moves) {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, !is_maximizing);
        sim_board.undo_move(move);

        if (is_maximizing) best = std::max(best, score);
        else               best = std::min(best, score);
    }
    return best;
}
