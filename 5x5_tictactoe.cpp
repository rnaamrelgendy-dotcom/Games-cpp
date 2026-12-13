#include"5x5_tictactoe.h"
#include"BoardGame_framework.h"
#include <iostream>
#include <algorithm>
#include <vector>
#include <limits>
using namespace std;

tictactoe5x5_board::tictactoe5x5_board(): Board<char>(5 ,5 , '.') {}

bool tictactoe5x5_board::update_board(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char symbol = move.get_symbol();

    if (in_bounds(x , y) && board[x][y] == '.' && (symbol == 'X' || symbol == 'O')) {
        board[x][y] = symbol;
        n_moves++;
        return true;
    }
    return false;
}

std::pair<int, int> tictactoe5x5_board::count_XO() const {
    int xCount = 0;
    int oCount = 0;
    for (int x = 0; x < board.size(); x++) {
        for (int y = 0 ; y < board[x].size() ; y++) {

            if (y+2 < board[x].size()) {
                if (board[x][y] == 'X' && board[x][y+1] == 'X' && board[x][y+2] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x][y+1] == 'O' && board[x][y+2] == 'O') {
                    oCount++;
                }
            }

            if (x+2 < board.size()) {
                if (board[x][y] == 'X' && board[x+1][y] == 'X' && board[x+2][y] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x+1][y] == 'O' && board[x+2][y] == 'O') {
                    oCount++;
                }
            }

            if (x+2 < board.size() && y+2 < board[x].size()) {
                if (board[x][y] == 'X' && board[x+1][y+1] == 'X' && board[x+2][y+2] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x+1][y+1] == 'O' && board[x+2][y+2] == 'O') {
                    oCount++;
                }
            }

            if (x + 2 < board.size() && y - 2 >= 0) {
                if (board[x][y] == 'X' && board[x+1][y-1] == 'X' && board[x+2][y-2] == 'X') {
                    xCount++;
                }
                else if (board[x][y] == 'O' && board[x+1][y-1] == 'O' && board[x+2][y-2] == 'O') {
                    oCount++;
                }
            }
        }
    }
    return{xCount, oCount};
}

bool tictactoe5x5_board::is_win(const Player<char>& player) const {
    if (n_moves < 24)
        return false;

    auto [xCount, oCount] = count_XO();

    if (player.get_symbol() == 'X')
        return xCount > oCount;

    return oCount > xCount;
}

bool tictactoe5x5_board::is_lose(const Player<char>& player) const {
    if (n_moves < 24)
        return false;

    auto [xCount, oCount] = count_XO();

    if (player.get_symbol() == 'X')
        return oCount > xCount;

    return xCount > oCount;
}

bool tictactoe5x5_board::is_draw(const Player<char>& player) const {
    if (n_moves < 24)
        return false;

    auto [xCount, oCount] = count_XO();

    return xCount == oCount;
}

bool tictactoe5x5_board::undo_move(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    if (!in_bounds(x, y)) {
        return false;
    }
    if (board[x][y] == 'X' || board[x][y] == 'O') {
        board[x][y] = '.';
        n_moves--;
        return true;
    }
    return false;
}

std::unique_ptr<Board<char> > tictactoe5x5_board::clone() const {
    return std::make_unique<tictactoe5x5_board>(*this);
}

vector<Move<char> > tictactoe5x5_board::get_valid_moves(char symbol) const {
    vector<Move<char>> moves;
    for (int x = 0; x < board.size(); x++) {
        for (int y = 0; y < board[x].size(); y++) {

            if (board[x][y] == '.') {
                moves.push_back(Move<char>(x, y, symbol));
            }

        }
    }
    return moves;
}

tictactoe5x5_player::tictactoe5x5_player(std::string name, char symbol) : Player<char>(name, symbol, PlayerType::HUMAN){}

tictactoe5x5_RandomPlayer::tictactoe5x5_RandomPlayer(std::string name, char symbol) : RandomPlayer<char>(name, symbol) {}

tictactoe5x5_AIPlayer::tictactoe5x5_AIPlayer(std::string name, char symbol): Player<char>(name, symbol, PlayerType::AI) {}

char tictactoe5x5_AIPlayer::opponent_symbol() const {
    if (symbol == 'X') {
        return 'O';
    }
    return 'X';
}

tictactoe5x5_ConsoleUI::tictactoe5x5_ConsoleUI() : ConsoleUI(5) {}

std::array<std::shared_ptr<Player<char> >, 2> tictactoe5x5_ConsoleUI::setup_players() {
    PlayerType player1 = prompt_player_type("Player 1");
    PlayerType player2 = prompt_player_type("Player 2");

    string name1 , name2;
    if (player1 == PlayerType::HUMAN) {
        name1 = prompt_player_name("Player 1");
    }
    else {
        name1 = "Computer";
    }

    if (player2 == PlayerType::HUMAN) {
        name2 = prompt_player_name("Player 2");
    }
    else {
        name2 = "Computer";
    }

    char symbol1;
    char symbol2;
    cout << "Player 1 : Choose X or O" << endl;
    cin >> symbol1;
    while (symbol1 != 'X' && symbol1 != 'O') {
        cout << "Invalid Choice, Choose again!" << endl;
        cin >> symbol1;
    }
    if (symbol1 == 'X') {
        symbol2 = 'O';
    }
    else {
        symbol2 = 'X';
    }

    array<shared_ptr<Player<char>>, 2> players;
    if (player1 == PlayerType::HUMAN)
        players[0] = make_shared<tictactoe5x5_player>(name1, symbol1);

    else if (player1 == PlayerType::RANDOM)
        players[0] = make_shared<tictactoe5x5_RandomPlayer>(name1, symbol1);

    else
        players[0] = make_shared<tictactoe5x5_AIPlayer>(name1, symbol1);

    if (player2 == PlayerType::HUMAN)
        players[1] = make_shared<tictactoe5x5_player>(name2, symbol2);

    else if (player2 == PlayerType::RANDOM)
        players[1] = make_shared<tictactoe5x5_RandomPlayer>(name2, symbol2);

    else
        players[1] = make_shared<tictactoe5x5_AIPlayer>(name2, symbol2);

    return players;
}

int tictactoe5x5_AIPlayer::minimax(
    Board<char>& sim_board,
    int depth,
    bool is_maximizing) const {
    const int MAX_DEPTH = 3;

    const tictactoe5x5_board* game_board =
        dynamic_cast<const tictactoe5x5_board*>(&sim_board);
    if (!game_board)
        return 0;

    if (sim_board.get_n_moves() == 24 || depth == MAX_DEPTH) {
        auto [xCount, oCount] = game_board->count_XO();
        int aiScore = (this->symbol == 'X') ? xCount : oCount;
        int opponentScore = (this->symbol == 'X') ? oCount : xCount;
        return aiScore - opponentScore;
    }

    if (is_maximizing) {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move);
            int score = minimax(sim_board, depth + 1, false);
            sim_board.undo_move(move);
            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move :
             sim_board.get_valid_moves(opponent_symbol())) {

            sim_board.update_board(move);

            int score = minimax(sim_board, depth + 1, true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
             }

        return best_score;
    }
}

std::optional<Move<char>>
tictactoe5x5_AIPlayer::choose_move() {

    const Board<char>* board = this->get_board_ptr();

    if (!board)
        return std::nullopt;

    std::unique_ptr<Board<char>> sim_board = board->clone();

    if (!sim_board)
        return std::nullopt;

    vector<Move<char>> candidates =
        sim_board->get_valid_moves(this->symbol);

    if (candidates.empty())
        return std::nullopt;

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

optional<Move<char> > tictactoe5x5_ConsoleUI::get_human_move(const Player<char> &player) {
    int row, col;
    cout <<player.get_symbol() << "turn" << endl;
    cout << "Choose row [0,4]:" << endl;
    cin >> row;
    if (row < 0 || row > 4) {
        cout << "Invalid choice" << endl;
        cin >> row;
    }
    cout << "Choose column [0,4]:" << endl;
    cin >> col;
    if (col < 0 || col > 4) {
        cout << "Invalid choice" << endl;
        cin >> col;
    }
    return Move<char>(row, col, player.get_symbol());
}