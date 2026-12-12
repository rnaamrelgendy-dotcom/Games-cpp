#include "Pyramid.h"
#include "BoardGame_Framework.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <cstdlib>

Pyramid :: Pyramid() : Board<char>(3 , 5 , ' '){
    board[0][0] = board[0][1] = board[0][3] = board[0][4] = '#';
    board[1][0] = board[1][4] = '#';
}

bool Pyramid::update_board(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != ' ' ) { // ' ' == '#' or not empty
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool Pyramid::undo_move(const Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = ' ';
    --n_moves;
    return true;
}

bool Pyramid::is_win(const Player<char> &player) const
{
     char s = player.get_symbol();

    
    if (board[2][0] == s && board[2][1] == s && board[2][2] == s) return true;
    if (board[2][1] == s && board[2][2] == s && board[2][3] == s) return true;
    if (board[2][2] == s && board[2][3] == s && board[2][4] == s) return true;

    
    if (board[1][1] == s && board[1][2] == s && board[1][3] == s) return true;

    
    if (board[0][2] == s && board[1][2] == s && board[2][2] == s) return true;

    
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    if (board[0][2] == s && board[1][3] == s && board[2][4] == s) return true;

    return false;
}


bool Pyramid::is_draw(const Player<char> &player) const
{ 
     return n_moves == 9 && !is_win(player);

}

std::unique_ptr<Board<char>> Pyramid::clone() const
{
   
    return std::make_unique<Pyramid>(*this);
}

std::vector<Move<char>> Pyramid::get_valid_moves(char symbol) const
{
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

char Pyramid_MinimaxPlayer::opponent_symbol() const
{ 
    return (this->symbol == 'X') ? 'O' : 'X';
}

int Pyramid_MinimaxPlayer::minimax(Board<char> &sim_board, int depth, bool is_maximizing) const
{
     bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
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

Pyramid_MinimaxPlayer::Pyramid_MinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

std::optional<Move<char>> Pyramid_MinimaxPlayer::choose_move()
{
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

 // UI
std::array<std::shared_ptr<Player<char>>, 2> Pyramid_UI::setup_players()
{

    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Pyramid_MinimaxPlayer>(name, symbol);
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

std::optional<Move<char>> Pyramid_UI::get_human_move(const Player<char> &player)
{

    int x, y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
          << "), enter row (0-2) and col (0-4): ";

     while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 4) {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Invalid input. Enter row (0-2) and col (0-4): ";
                                                                   }
    return bgf::Move<char>(x, y, player.get_symbol());

}

