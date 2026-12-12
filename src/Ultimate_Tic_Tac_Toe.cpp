#include "Ultimate_Tic_Tac_Toe.h"


Ultimate_Tic_Tac_Toe::Ultimate_Tic_Tac_Toe() : Board<char>(9, 9, ' ') {
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            big_board[i][j] = ' ';
        }
    }
    forced_x = -1;
    forced_y = -1;
}

bool Ultimate_Tic_Tac_Toe::is_small_board_full(int board_idx) const {
    int bx = (board_idx / 3) * 3;
    int by = (board_idx % 3) * 3;

    for (int i = bx; i < bx + 3; ++i) {
        for (int j = by; j < by + 3; ++j) {
            if (board[i][j] == ' ') return false;
        }
    }
    return true;
}

char Ultimate_Tic_Tac_Toe::check_small_board_winner(int board_idx) const {
    int bx = (board_idx / 3) * 3;
    int by = (board_idx % 3) * 3;

    for (int i = 0; i < 3; ++i) {
        // check_rows
        if (board[bx + i][by] != ' ' &&
            board[bx + i][by] == board[bx + i][by + 1] &&
            board[bx + i][by] == board[bx + i][by + 2]) {
            return board[bx + i][by];
            }
        //check_columns
        if (board[bx][by + i] != ' ' &&
            board[bx][by + i] == board[bx + 1][by + i] &&
            board[bx][by + i] == board[bx + 2][by + i]) {
            return board[bx][by + i];
            }
    }
    // check_diagonal(l->r)
    if (board[bx][by] != ' ' &&
        board[bx][by] == board[bx + 1][by + 1] &&
        board[bx][by] == board[bx + 2][by + 2]) {
        return board[bx][by];
        }
    // check_diagonal(r->l)
    if (board[bx][by + 2] != ' ' &&
        board[bx][by + 2] == board[bx + 1][by + 1] &&
        board[bx][by + 2] == board[bx + 2][by]) {
        return board[bx][by + 2];
        }

    return ' ';
    }

void Ultimate_Tic_Tac_Toe::update_big_board_status() {
    for (int i = 0; i < 9; ++i) {
        int bx = (i / 3);
        int by = (i % 3);
        if (big_board[bx][by] == ' ') {
            char winner = check_small_board_winner(i);
            if (winner != ' ') {
                big_board[bx][by] = winner;
            } else if (is_small_board_full(i)) {
                big_board[bx][by] = 'D';
            }
        }
    }
}

char Ultimate_Tic_Tac_Toe::check_big_board_winner() const {
    for (int i = 0; i < 3; ++i) {
        //rows
        if (big_board[i][0] != ' ' && big_board[i][0] !='D' && big_board[i][0] ==big_board[i][1]&& big_board[i][0] ==big_board[i][2]) {
            return big_board[i][0];
        }
        //colmns
        if (big_board[0][i] != ' ' && big_board[0][i] !='D'&& big_board[0][i] ==big_board[1][i] && big_board[0][i] ==big_board[2][i]) {
            return big_board[0][i];
        }
    }
    if (big_board[0][0] != ' ' && big_board[0][0] != 'D' && big_board[0][0] == big_board[1][1] && big_board[0][0] == big_board[2][2])
        return big_board[0][0];

    if (big_board[0][2] != ' ' && big_board[0][2] != 'D' && big_board[0][2] == big_board[1][1] && big_board[0][2] == big_board[2][0])
        return big_board[0][2];
    return ' ';
}

bool Ultimate_Tic_Tac_Toe::is_win(const Player<char>& player) const {
    return check_big_board_winner() == player.get_symbol();
}

bool Ultimate_Tic_Tac_Toe::is_draw(const Player<char>& player) const {
    if (check_big_board_winner() != ' ') return false;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (big_board[i][j] == ' ') return false;
    return true;
}
 
/////////////////////////////////////////////////////////////

bool Ultimate_Tic_Tac_Toe::is_legal(int x, int y) const {

    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    int small_board_idx = (x / 3) * 3 + (y / 3);

    if (is_small_board_full(small_board_idx)) return false;
    if (check_small_board_winner(small_board_idx) != ' ') return false;

    if (forced_x != -1 && forced_y != -1) {
        int forced_small_board_idx = forced_x * 3 + forced_y;
        if (small_board_idx != forced_small_board_idx) return false;
    }
    return true;
}

bool Ultimate_Tic_Tac_Toe::update_board(const Move<char>& move) {

    int x = move.get_x();
    int y = move.get_y();

    if (!is_legal(x, y)) {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;

    update_big_board_status();
    // Update forced_x and forced_y for the next player
    int next_x = x % 3;
    int next_y = y % 3;
    int next_idx = next_x * 3 + next_y;

    if (is_small_board_full(next_idx) || check_small_board_winner(next_idx) != ' ') {
        forced_x = -1;      // No forced move, player can choose any small board
        forced_y = -1;
    } else {
        forced_x = next_x;
        forced_y = next_y;
    }

    return true;
}


std::vector<Move<char>> Ultimate_Tic_Tac_Toe::get_valid_moves(char symbol) const {
    std::vector<Move<char>> moves;
    for (int i = 0; i < 9; ++i)
    for (int j = 0; j < 9; ++j)
        if (is_legal(i, j))
            moves.emplace_back(i, j, symbol);
    return moves;
} 



std::optional<Move<char>> Ultimate_UI::get_human_move(const Player<char>& player) {
    int x, y;
    std::cout << "Player " << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";

    if (!(std::cin >> x >> y)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }

    return Move<char>(x, y, player.get_symbol());
}




std::array<std::shared_ptr<Player<char>>, 2> Ultimate_UI::setup_players() {
    std::array<std::shared_ptr<Player<char>>, 2> players;
    char symbols[2] = { 'X', 'O' };              

    for (int i = 0; i < 2; ++i) {
        std::string name;
        std::cout << "Enter name for Player " << (i + 1) << ": ";
        std::getline(std::cin >> std::ws, name);  // Read name with whitespace handling

        int choice;
        std::cout << "Choose type for Player " << (i + 1) << " (1. Human, 2. Random): ";
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Clear the error state and ignore invalid input
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) // Random player
            players[i] = std::make_shared<RandomPlayer<char>>(name, symbols[i]);
        else
            players[i] = std::make_shared<Player<char>>(name, symbols[i], PlayerType::HUMAN);
    }
    return players;
}