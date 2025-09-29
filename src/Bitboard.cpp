#include "Bitboard.h"

namespace Chess {
    uint64_t BitBoard::get(uint32_t i) const {
        assert(i < 64);
        return (state[i / 16] >> (i % 16 * 4)) & 15ull;
    }

    void BitBoard::_set(uint32_t i, uint64_t val) {
        assert(val < 16);
        state[i / 16] &= ~(15ull << (i % 16 * 4));
        state[i / 16] |= val << (i % 16 * 4);
    }

    BitBoard::BitBoard() { *this = BitBoard("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR"); }

    BitBoard::BitBoard(const std::string& fen) {
        assert(is_fen_position_correct(fen) || is_fen_correct(fen));
        int num = 0;
        for (char c : fen) {
            if (c == ' ') break;
            if (c == '/') continue;
            if (isdigit(c)) {
                for (int i = '0'; i < c; ++i) { set(num++, '.'); }
            } else {
                set(num++, c);
            }
        }
    }

    void BitBoard::clear() {std::fill(state.begin(), state.end(), 0);}

    char BitBoard::operator[](uint32_t num) const { return STATES[get(num)]; }
    char BitBoard::operator[](const std::string& cell) const { return (*this)[cell_to_num(cell)]; }

    bool BitBoard::is_empty(uint32_t num) const { return (*this)[num] == '.'; }
    bool BitBoard::is_empty(const std::string& cell) const { return (*this)[cell] == '.'; }

    void BitBoard::set(uint32_t num, char piece) { _set(num, piece_to_num(piece)); }
    void BitBoard::set(const std::string& cell, char piece) { _set(cell_to_num(cell), piece_to_num(piece)); }

    std::string BitBoard::get_position_fen() const {
        std::string fen;
        for (int row = 0; row < 8; ++row) {
            int empty_in_a_row = 0;
            for (int col = 0; col < 8; ++col) {
                char piece = (*this)[row_col_to_num(row, col)];
                if (piece != '.') {
                    if (empty_in_a_row) fen += '0' + empty_in_a_row;
                    empty_in_a_row = 0;
                    fen += piece;
                } else {
                    ++empty_in_a_row;
                }
            }
            if (empty_in_a_row) fen += '0' + empty_in_a_row;
            if (row != 7) fen += '/';
        }
        return fen;
    }

    void BitBoard::print() const {
        for (int row = 0; row < 8; ++row) {
            for (int col = 0; col < 8; ++col) { std::cout << (*this)[row_col_to_num(row, col)]; }
            std::cout << '\n';
        }
    }
}// namespace Chess
