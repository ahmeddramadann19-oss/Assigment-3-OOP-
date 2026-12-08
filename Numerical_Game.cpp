#include "Numerical_Game.h"
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}

bool NumericalBoard::is_number_available_for_player(int num, int player_num) const {
    if (num < 1 || num > 9) return false;
    if (used_numbers.find(num) != used_numbers.end()) return false;

    bool is_odd = (num % 2 != 0);
    if (player_num == 1) return is_odd;
    if (player_num == 2) return !is_odd;
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    int player_num = move.get_from_x().value_or(0);
    if (!is_number_available_for_player(num, player_num)) {
        return false;
    }

    board[x][y] = num;
    used_numbers.insert(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::has_line_sum_15() const {
    auto line_is_15 = [](int a, int b, int c) {
        return a != BLANK && b != BLANK && c != BLANK && (a + b + c == 15);
    };

    for (int i = 0; i < 3; ++i) {
        if (line_is_15(board[i][0], board[i][1], board[i][2]) ||
            line_is_15(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return line_is_15(board[0][0], board[1][1], board[2][2]) ||
           line_is_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    return has_line_sum_15();
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    int player_num = (symbol == 1) ? 1 : 2;

    for (int num = 1; num <= 9; ++num) {
        if (!is_number_available_for_player(num, player_num)) continue;
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, num, player_num, 0);
                }
            }
        }
    }
    return moves;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(2) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    std::string name1 = prompt_player_name("Player 1 (Odd: 1,3,5,7,9)");
    bgf::PlayerType type1 = prompt_player_type("Player 1");

    std::string name2 = prompt_player_name("Player 2 (Even: 2,4,6,8)");
    bgf::PlayerType type2 = prompt_player_type("Player 2");

    auto make_p = [](const std::string& n, int sym, bgf::PlayerType t) -> std::shared_ptr<bgf::Player<int>> {
        if (t == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<int>>(n, sym);
        }
        return std::make_shared<bgf::Player<int>>(n, sym, bgf::PlayerType::HUMAN);
    };

    return { make_p(name1, 1, type1), make_p(name2, 2, type2) };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    int p_num = player.get_symbol();
    int x, y, num;

    std::cout << "\n" << player.get_name()
              << (p_num == 1 ? " [Odd: 1,3,5,7,9]" : " [Even: 2,4,6,8]")
              << ", enter row col number (e.g. 0 1 5): ";

    while (!(std::cin >> x >> y >> num)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter three integers (row col number): ";
    }

    return bgf::Move<int>(x, y, num, p_num, 0);
}
