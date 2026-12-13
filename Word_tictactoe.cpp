#include"BoardGame_framework.h"
#include"Word_tictactoe.h"
#include<iostream>
#include<fstream>
#include<string>
#include<vector>
#include <algorithm>
#include <random>
#include <limits>
#include <cctype>
#include <unordered_set>
#include <utility>
using namespace std;
using namespace bgf;

Wordtictactoe_board::Wordtictactoe_board(): Board<char>(3,3,'.') {}

bool Wordtictactoe_board::update_board(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));

    if (in_bounds(x,y) && board[x][y] == '.' && (letter >= 'A' && letter <= 'Z')) {
        board[x][y] = letter;
        n_moves++;
        return true;
    }
    return false;
}

bool Wordtictactoe_board::check_file() const{
    static const unordered_set<string> dictionary = [] {
        unordered_set<string> s;
        ifstream dic_file("dic.txt");
        string line;
        while (getline(dic_file, line)) {
            while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) {
                line.pop_back();
            }
            for (char& c : line) {
                c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
            }
            s.insert(line);
        }
        return s;
    }();

    if (dictionary.empty()) {
        return false;
    }
    vector<string> words;

    for (int i = 0; i < 3; i++) {
        string hor_word;
        string ver_word;
        for (int j = 0; j < 3; j++) {
            hor_word.push_back(board[i][j]);
            ver_word.push_back(board[j][i]);
        }
        words.push_back(hor_word);
        words.push_back(ver_word);
    }


    string rightDiagonal_word;
    string leftDiagonal_word;
    for (int i = 0; i < 3; i++) {
        rightDiagonal_word.push_back(board[i][i]);
        leftDiagonal_word.push_back(board[i][2 - i]);
    }
    words.push_back(rightDiagonal_word);
    words.push_back(leftDiagonal_word);


    for (const string& word : words) {
        if (dictionary.count(word) > 0) {
            return true;
        }
    }
    return false;
}

bool Wordtictactoe_board::is_win(const Player<char> &player) const {
    return check_file();
}

bool Wordtictactoe_board::is_draw(const Player<char> &player) const {
    if (n_moves == 9 && !is_win(player)) {
        return true;
    }
    return false;
}

bool Wordtictactoe_board::undo_move(const Move<char> &move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(toupper(static_cast<unsigned char>(move.get_symbol())));
    if (!in_bounds(x,y)) return false;

    if (board[x][y] == letter) {
        board[x][y] = '.';
        n_moves--;
        return true;
    }
    return false;
}

std::unique_ptr<Board<char> > Wordtictactoe_board::clone() const {
    return std::unique_ptr<Board<char> >(new Wordtictactoe_board(*this));
}

vector<Move<char> > Wordtictactoe_board::get_valid_moves(char symbol) const {
    vector<Move<char> > valid_moves;
    for (int x = 0; x < 3; x++) {
        for (int y = 0; y < 3; y++) {
            if (board[x][y] == '.') {
                valid_moves.push_back(Move<char>(x,y,symbol));
            }
        }
    }
    return valid_moves;
}

Wordtictactoe_player::Wordtictactoe_player(string name, char symbol) : Player<char>(name , symbol, PlayerType::HUMAN) {}

Wordtictactoe_RandomPlayer::Wordtictactoe_RandomPlayer(string name, char symbol): Player<char>(name, symbol, PlayerType::RANDOM){}

Wordtictactoe_AIPlayer::Wordtictactoe_AIPlayer(string name, char symbol) : Player<char>(name, symbol, PlayerType::AI) {}

Wordtictactoe_ConsoelUI::Wordtictactoe_ConsoelUI(): ConsoleUI<char>(3) {}

optional<Move<char>>Wordtictactoe_RandomPlayer::choose_move() {
    const Board<char>* current_board = get_board_ptr();
    if (!current_board)
        return nullopt;
    vector<pair<int, int>> empty_cells;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (current_board->get_cell(i, j) == '.') {
                empty_cells.push_back({i, j});
            }
        }
    }
    if (empty_cells.empty())
        return nullopt;

    static mt19937 rng(random_device{}());

    uniform_int_distribution<int> position_dist(
        0, static_cast<int>(empty_cells.size()) - 1
    );

    uniform_int_distribution<int> letter_dist('A', 'Z');

    auto position = empty_cells[position_dist(rng)];

    char letter = static_cast<char>(letter_dist(rng));

    return Move<char>(
        position.first,
        position.second,
        letter
    );
}


int Wordtictactoe_AIPlayer::minimax(Board<char>& sim_board, int depth, bool is_maximizing) const {
    Player<char> probe(
        "Probe", '?', PlayerType::AI
    );

    if (sim_board.is_win(probe)) {
        if (is_maximizing)
            return -10 + depth;
        return 10 - depth;
    }

    if (sim_board.is_draw(probe))
        return 0;


    if (depth >= 2)
        return 0;

    if (is_maximizing) {
        int best_score = numeric_limits<int>::min();
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (sim_board.get_cell(i, j) != '.')
                    continue;
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    Move<char> move(i, j, letter);
                    if (!sim_board.update_board(move))
                        continue;
                    int score = minimax(
                        sim_board,
                        depth + 1,
                        false
                    );
                    sim_board.undo_move(move);
                    best_score = max(best_score, score);
                }
            }
        }
        return best_score;
    }

    else {
        int best_score = numeric_limits<int>::max();

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (sim_board.get_cell(i, j) != '.')
                    continue;
                for (char letter = 'A'; letter <= 'Z'; letter++) {
                    Move<char> move(i, j, letter);
                    if (!sim_board.update_board(move))
                        continue;
                    int score = minimax(
                        sim_board,
                        depth + 1,
                        true
                    );
                    sim_board.undo_move(move);
                    best_score = min(best_score, score);
                }
            }
        }
        return best_score;
    }
}


optional<Move<char>>Wordtictactoe_AIPlayer::choose_move() {
    const Board<char>* board = get_board_ptr();
    if (!board)
        return nullopt;
    unique_ptr<Board<char>> sim_board = board->clone();
    if (!sim_board)
        return nullopt;
    vector<Move<char>> candidates;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (sim_board->get_cell(i, j) != '.')
                continue;
            for (char letter = 'A'; letter <= 'Z'; letter++) {
                candidates.push_back(
                    Move<char>(i, j, letter)
                );
            }
        }
    }
    if (candidates.empty())
        return nullopt;

    static mt19937 rng(random_device{}());

    shuffle(candidates.begin(), candidates.end(), rng);

    int best_score = numeric_limits<int>::min();

    optional<Move<char>> best_move = nullopt;

    for (const auto& move : candidates) {
        if (!sim_board->update_board(move))
            continue;

        int score = minimax(
            *sim_board,
            1,
            false
        );

        sim_board->undo_move(move);

        if (score > best_score) {

            best_score = score;
            best_move = move;
        }
    }
    return best_move;
}



std::array<shared_ptr<Player<char> >, 2> Wordtictactoe_ConsoelUI::setup_players() {
    char letter1 = 'X';
    char letter2 = 'O';
    PlayerType player1 = prompt_player_type("Player1");
    PlayerType player2 = prompt_player_type("Player2");

    string name1,name2;
    if (player1 == PlayerType::HUMAN) {
        name1 = prompt_player_name("Player1");
    }
    else {
        name1 = "Computer";
    }

    if (player2 == PlayerType::HUMAN) {
        name2 = prompt_player_name("Player2");
    }
    else {
        name2 = "Computer";
    }
    array<shared_ptr<Player<char>>, 2> players;
    if (player1 == PlayerType::HUMAN)
        players[0] = make_shared<Wordtictactoe_player>(name1, letter1);

    else if (player1 == PlayerType::RANDOM)
        players[0] = make_shared<Wordtictactoe_RandomPlayer>(name1, letter1);

    else
        players[0] = make_shared<Wordtictactoe_AIPlayer>(name1, letter1);

    if (player2 == PlayerType::HUMAN)
        players[1] = make_shared<Wordtictactoe_player>(name2, letter2);

    else if (player2 == PlayerType::RANDOM)
        players[1] = make_shared<Wordtictactoe_RandomPlayer>(name2, letter2);

    else
        players[1] = make_shared<Wordtictactoe_AIPlayer>(name2, letter2);

    return players;
}


optional<Move<char>>
Wordtictactoe_ConsoelUI::get_human_move(const Player<char>& player) {
    int row, col;
    string letter;

    while (true) {
        cout << "\n" << player.get_name() << "'s turn" << endl;

        cout << "Choose row [0-2]: ";
        if (!(cin >> row)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a number." << endl;
            continue;
        }
        if (row < 0 || row > 2) {
            cout << "Invalid row! Choose 0, 1, or 2." << endl;
            continue;
        }


        cout << "Choose column [0-2]: ";
        if (!(cin >> col)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Enter a number." << endl;
            continue;
        }
        if (col < 0 || col > 2) {
            cout << "Invalid column! Choose 0, 1, or 2." << endl;
            continue;
        }


        const Board<char>* current_board =
            player.get_board_ptr();
        if (current_board && current_board->get_cell(row, col) != '.') {
            cout << "This cell is already occupied!" << endl;
            continue;
        }


        cout << "Enter a letter [A-Z]: ";
        if (!(cin >> letter)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input!" << endl;
            continue;
        }
        if (letter.size() != 1) {
            cout << "Please enter exactly one letter." << endl;
            continue;
        }
        char letter_input = static_cast<char>(
            toupper(static_cast<unsigned char>(letter[0]))
        );
        if (letter_input < 'A' || letter_input > 'Z') {

            cout << "Invalid letter! Choose A-Z." << endl;
            continue;
        }
        return Move<char>(row, col, letter_input);
    }
}