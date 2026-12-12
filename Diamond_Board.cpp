#include "Diamond_Board.h"


Diamond_Board::Diamond_Board():Board<char>(7,7) {
    for (int x=0; x<7; x++) {
        for (int y=0; y<7; y++) {
            board[x][y]=' ';
        }
    }
}

bool Diamond_Board::is_valid_cell(int x,int y) const {
    if (in_bounds(x,y)&&abs(x-3)+abs(y-3)<=3) return true;
    else return false;
}

bool Diamond_Board::update_board(const bgf::Move<char> &move) {
    int x=move.get_x();
    int y=move.get_y();
    if (!is_valid_cell(x, y)) return false;
    if (board[x][y]!=' ') return false;

    board[x][y]=move.get_symbol();
    n_moves++;
    return true;
}

bool Diamond_Board::game_is_over(const Player<char>& player) const {
    return is_win(player) || is_draw(player);
}

// directions={row,col,diagonal,inverse diagonal}

static const int dx[4] = {0, 1, 1, 1};
static const int dy[4] = {1, 0, 1, -1};

int Diamond_Board::longest_line(int d, char s) const {
    int best=0;
    for (int x=0; x<7; x++) {
        for (int y=0; y<7; y++) {
            int count=0; int nx=x; int ny=y;
            while (is_valid_cell(nx,ny) && board[nx][ny]==s) {
                count++; // count no of cells respectively in direction d
                nx+=dx[d];
                ny+=dy[d];
            }
            best=std::max(best, count);
        }
    }
    return best;
}

bool Diamond_Board::is_win(const bgf::Player<char>& player) const {
    char symbol = player.get_symbol();
    int line[4]; // preserve longest row,col,diagonal..

    for (int d=0; d<4; d++) {
        line[d]=longest_line(d,symbol);
    }
    // x-> 3   y->4

    for (int x=0; x<4; x++) {
        for (int y=0; y<4; y++) {
            if ( x!=y && line[x] >=3 && line[y] >=4) {
                return true;
            }
        }
    }
    return false;
}

bool Diamond_Board::is_draw(const Player<char>& player) const {
    return  n_moves==25&&!is_win(player);
}

std::vector<bgf::Move<char>> Diamond_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (is_valid_cell(i, j) && board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> Diamond_Board::clone() const {
    return std::make_unique<Diamond_Board>(*this);
}

bool Diamond_Board::undo_move(const bgf::Move<char> &move) {
    int x=move.get_x();
    int y=move.get_y();

    if (!is_valid_cell(x,y)&&board[x][y]==char{}) return false;

    board[x][y]=' ';
    n_moves--;
    return true;
}


//========================MiniMaxi======================

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol): bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char DiamondMinimaxPlayer::opponent_symbol() const {
         return (this->symbol == 'X') ? 'O' : 'X';
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 10 - depth;
    if (sim_board.is_win(opp_probe)) return depth - 10;
    if (sim_board.is_draw(self_probe)) return 0;
    if (depth >= MAX_DEPTH) return 0;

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

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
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
        int score = minimax(*sim_board, 1, false);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
    }
}

    return best_move;

}


//==================UIDiamond_console==============


DiamondConsoleUI::DiamondConsoleUI(): bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
            case bgf::PlayerType::RANDOM:
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
            case bgf::PlayerType::AI:
                display_message("Smart AI is not available for this game. Using Random player.");
                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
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

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()<< "), enter x and y (0 to 6): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 6 || y < 0 || y > 6) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 6: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}




