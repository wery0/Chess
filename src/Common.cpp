#include "Common.h"

namespace Chess {

    uint32_t piece_to_num(char piece) { return PIECE_TO_NUM.at(piece); }

    bool is_row(char row) { return '1' <= row && row <= '8'; }
    bool is_col(char col) { return 'a' <= col && col <= 'h'; }
    bool is_cell(const std::string& cell) { return cell.size() == 2 && is_col(cell[0]) && is_row(cell[1]); }
    bool is_cell(char col, char row) { return is_col(col) && is_row(row); }

    uint32_t row_col_to_num(uint32_t row, uint32_t col) { return row * 8 + col; }

    uint32_t cell_to_num(const std::string& cell) {
        assert(is_cell(cell));
        int col = cell[0] - 'a';
        int row = '8' - cell[1];
        return row_col_to_num(row, col);
    }

    uint32_t cell_to_num(char col, char row) {
        assert(is_cell(col, row));
        int c = col - 'a';
        int r = '8' - row;
        return row_col_to_num(r, c);
    }

    std::array<uint32_t, 2> cell_to_row_col(const std::string& cell) {
        assert(is_cell(cell));
        return {get_row_of_cell(cell), get_col_of_cell(cell)};
    }

    std::string num_to_cell(uint32_t num) {
        std::string cell(1, 'a' + num % 8);
        cell += '8' - num / 8;
        return cell;
    }

    uint32_t char_to_col(char c) {
        assert(is_col(c));
        return c - 'a';
    }

    uint32_t char_to_row(char c) {
        assert(is_row(c));
        return 8 - (c - '0');
    }

    uint32_t get_row_of_cell(const std::string& cell) {
        assert(is_cell(cell));
        return char_to_row(cell[1]);
    }

    uint32_t get_row_of_cell(uint32_t num) {
        assert(num < 64);
        return num / 8;
    }

    uint32_t get_col_of_cell(const std::string& cell) {
        assert(is_cell(cell));
        return char_to_col(cell[0]);
    }

    uint32_t get_col_of_cell(uint32_t num) {
        assert(num < 64);
        return num % 8;
    }

    char get_char_by_color_and_piece(Color color, Piece piece) {
        char c = piece == Piece::PAWN     ? 'p'
                 : piece == Piece::KNIGHT ? 'k'
                 : piece == Piece::BISHOP ? 'b'
                 : piece == Piece::ROOK   ? 'r'
                 : piece == Piece::QUEEN  ? 'q'
                 : piece == Piece::KING   ? 'k'
                                          : '.';
        if (color == Color::WHITE) c = toupper(c);
        return c;
    }

    bool is_black_piece(char piece) {
        //return 'a' <= piece && piece <= 'z';
        return BLACK_PIECES.find(piece) != std::string::npos;
    }

    bool is_white_piece(char piece) {
        //return 'A' <= piece && piece <= 'Z';
        return WHITE_PIECES.find(piece) != std::string::npos;
    }

    Piece char_to_piece(char c) {
        c = tolower(c);
        switch (c) {
            case 'p':
                return Piece::PAWN;
            case 'n':
                return Piece::KNIGHT;
            case 'b':
                return Piece::BISHOP;
            case 'r':
                return Piece::ROOK;
            case 'q':
                return Piece::QUEEN;
            case 'k':
                return Piece::KING;
        }
        return Piece::UNKNOWN;
    }

    Color get_piece_color(char piece) {
        assert(PIECE_TO_NUM.contains(piece));
        return is_white_piece(piece) ? Color::WHITE : is_black_piece(piece) ? Color::BLACK : Color::UNKNOWN;
    }

    bool is_fen_position_correct(const std::string& fen) {
        int row_count = 1;
        int white_king_count = 0;
        int black_king_count = 0;
        int col_count = 0;
        for (char c : fen) {
            if (c == '/') {
                ++row_count;
                if (col_count != 8) return false;
                col_count = 0;
            } else if (isdigit(c)) {
                col_count += c - '0';
            } else {
                if (!PIECE_TO_NUM.contains(c)) return false;
                if (c == 'K') ++white_king_count;
                else if (c == 'k') { ++black_king_count; }
                ++col_count;
            }
        }
        if (white_king_count != 1 || black_king_count != 1) return false;
        return row_count == 8 && col_count == 8;
    }

    bool is_color_correct(const std::string& color) { return color == "w" || color == "b"; }
    Color char_to_color(char c) { return c == 'w' ? Color::WHITE : c == 'b' ? Color::BLACK : Color::UNKNOWN; }

    bool is_castling_rules_correct(std::string rules) {
        if (rules == "-") return true;
        std::sort(rules.begin(), rules.end());
        static const std::string full_rules = "KQkq";
        size_t i = 0;
        for (size_t j = 0; i < rules.size() && j < full_rules.size(); ++j) {
            if (rules[i] == full_rules[j]) ++i;
        }
        return i == rules.size();
    }

    bool is_en_passant_correct(const std::string& en_passant, Color who_moves) {
        if (who_moves == Color::UNKNOWN) return false;
        return en_passant == "-" || (is_cell(en_passant) && ((who_moves == Color::WHITE && get_row_of_cell(en_passant) == 2) ||
                                                             (who_moves == Color::BLACK && get_row_of_cell(en_passant) == 5)));
    }

    std::array<std::string, 6> split_fen(const std::string& fen) {
        std::array<std::string, 6> tokens;
        size_t start = 0;
        for (int i = 0; i < 5; ++i) {
            size_t pos = fen.find(' ', start);
            assert(pos != std::string::npos);
            tokens[i] = fen.substr(start, pos - start);
            start = pos + 1;
        }
        tokens[5] = fen.substr(start);
        return tokens;
    }

    bool is_number(const std::string& s) { return !s.empty() && std::all_of(s.begin(), s.end(), isdigit); }

    bool is_fen_correct(const std::string& fen) {
        if (std::count(fen.begin(), fen.end(), ' ') != 5) { return false; }
        auto [position, who_moves, castling, en_passant, half_moves, move_number] = split_fen(fen);
        if (!is_fen_position_correct(position)) return false;
        if (!is_color_correct(who_moves)) return false;
        if (!is_castling_rules_correct(castling)) return false;
        if (!is_en_passant_correct(en_passant, char_to_color(who_moves[0]))) return false;
        if (!is_number(half_moves)) return false;
        if (!is_number(move_number) || std::count(move_number.begin(), move_number.end(), '0') == move_number.size()) return false;
        return true;
    }

    uint8_t castling_rules_to_mask(const std::string& castling) {
        assert(is_castling_rules_correct(castling));
        uint8_t mask = 0;
        for (char c : castling) { mask += 1 << full_castling_rules.find(c); }
        return mask;
    }

    std::string mask_to_castling_rules(uint8_t mask) {
        if (mask == 0) return "-";
        std::string res;
        for (int i = 0; i < 4; ++i) {
            if (mask >> i & 1) res += full_castling_rules[i];
        }
        return res;
    }

    uint8_t en_passant_to_mask(const std::string& en_passant) {
        assert(en_passant == "-" || is_cell(en_passant));
        return en_passant == "-" ? 64 : cell_to_num(en_passant);
    }

    std::string mask_to_en_passant(uint8_t mask) {
        if (mask == 64) return "-";
        return num_to_cell(mask);
    }

    Color get_opposite_color(Color color) {
        return color == Color::WHITE ? Color::BLACK : color == Color::BLACK ? Color::WHITE : Color::UNKNOWN;
    }

    bool is_inside_board(int x, int y) { return 0 <= std::min(x, y) && std::max(x, y) < 8; }

    bool is_long_move(const std::string& move) {
        if (move.size() != 4 && move.size() != 5) return false;
        if (!is_cell(move[0], move[1])) return false;
        if (!is_cell(move[2], move[3])) return false;
        return move.size() == 4 || transformation_to_piece.find(move[4]) != std::string::npos;
    }

    uint16_t long_move_to_mask(int cell_num_from, int cell_num_to, int transformation) {
        assert(transformation < 4);
        return (transformation << 12) | (cell_num_to << 6) | cell_num_from;
    }

    uint16_t long_move_to_mask(const std::string& long_move) {
        assert(is_long_move(long_move));
        return ((long_move.size() == 5 ? transformation_to_piece.find(long_move[4]) + 1 : 0) << 12) |
               (cell_to_num(long_move[2], long_move[3]) << 6) | cell_to_num(long_move[0], long_move[1]);
    }

    std::string mask_to_long_move(uint16_t mask) {
        uint16_t cell_from = mask & 63;
        mask >>= 6;
        uint16_t cell_to = mask & 63;
        mask >>= 6;
        std::string res = num_to_cell(cell_from) + num_to_cell(cell_to);
        if (mask) {
            assert(mask < 5 && "mask should be < 5 * 64 * 64");
            res += transformation_to_piece[mask - 1];
        }
        return res;
    }

    std::array<uint32_t, 3> split_mask_long_move(uint32_t mask) { return {mask & 63, (mask >> 6) & 63, mask >> 12}; }

    bool is_pgn_move(std::string move) {
        if (move.empty()) return false;
        if (move.back() == '+' || move.back() == '#') move.pop_back();
        static const std::string pieces = "NBRQK";
        bool is_pawn = pieces.find(move[0]) == std::string::npos;
        if (is_pawn) {
            if (!move.empty() && move[0] == 'P') move.erase(move.begin());
            if (move.size() < 2) return false;
            bool is_promotion = move[move.size() - 2] == '=';
            if (is_promotion) {
                if (transformation_to_piece.find(move.back()) == std::string::npos) return false;
                move.erase(move.end() - 2, move.end());
            }
            //Movement forward
            if (move.size() == 2) {
                if (!is_cell(move)) return false;
                uint32_t row = get_row_of_cell(move);
                if (is_promotion) return row == 0 || row == 7;
                return row != 0 && row != 7;
            }
            //Diagonal movement (== capture)
            if (move.size() != 4) return false;
            if (!is_col(move[0])) return false;
            if (move[1] != 'x') return false;
            if (!is_cell(move[2], move[3])) return false;
            uint32_t col_from = char_to_col(move[0]);
            auto [row_to, col_to] = cell_to_row_col(move.substr(move.size() - 2));
            int col_diff = unsigned_difference(col_to, col_from);
            if (abs(col_diff) != 1) return false;
            if (is_promotion) return row_to == 0 || row_to == 7;
            return row_to != 0 && row_to != 7;
        } else {
            if (move.size() < 3) return false;
            move.erase(move.begin());
            if (!is_cell(move.substr(move.size() - 2))) return false;
            move.erase(move.end() - 2, move.end());
            if (!move.empty() && move.back() == 'x') move.pop_back();
            if (move.empty()) return true;
            if (move.size() == 1) return is_row(move[0]) || is_col(move[0]);
            return move.size() == 2 && is_cell(move);
        }
    }

//    uint32_t pgn_move_to_mask(const std::string& move) {
//        assert(is_pgn_move(move));
//        static const std::string pieces = "NBRQK";
//        bool is_pawn = pieces.find(move[0]) == std::string::npos;
//        if (is_pawn) {
//            uint32_t mask = 0;
//
//        } else {
//
//        }
//    }

    std::string mask_to_pgn_move(uint32_t mask) {
        static constexpr uint32_t NON_PAWN_MASKS = 155520;
        static constexpr uint32_t PAWN_MASKS = 1848;
        static constexpr uint32_t CASTLE_MASKS = 2;
        assert(mask < NON_PAWN_MASKS + PAWN_MASKS + CASTLE_MASKS);
        std::string pgn_move;
        if (mask < NON_PAWN_MASKS) {
            auto mask_to_square_from = [](uint32_t mask) {
                if (mask < 64) return num_to_cell(mask);
                mask -= 64;
                if (mask < 8) return std::string(1, '1' + mask);
                mask -= 8;
                if (mask < 8) return std::string(1, 'a' + mask);
                mask -= 8;
                assert(mask == 0);
                return std::string();
            };
            pgn_move += "NBRQK"[mask % 5]; mask /= 5;
            pgn_move += mask_to_square_from(mask % 81); mask /= 81;
            if (mask % 2) pgn_move += "x"; mask /= 2;
            pgn_move += num_to_cell(mask % 64); mask /= 64;
            pgn_move += " +#"[mask % 3]; mask /= 3;
        } else if (mask < NON_PAWN_MASKS + PAWN_MASKS) {
            mask -= NON_PAWN_MASKS;
            if (mask % 2) pgn_move += "P"; mask /= 2;
            auto mask_to_pawn_move = [](uint32_t mask) {
                if (mask < 48) return num_to_cell(mask + 8);
                mask -= 48;
                if (mask < 84) {
                    mask /= 0; //TODO
                }
                mask -= 84;

            };
            pgn_move += mask_to_pawn_move(mask % 308); mask /= 308;
            pgn_move += " +#"[mask % 3]; mask /= 3;
        } else {
            mask -= NON_PAWN_MASKS - PAWN_MASKS;
            return mask == 0 ? "O-O" : "O-O-O";
        }
        return pgn_move;
    }

    uint32_t get_pawn_prepromotion_row_by_color(Color c) {
        assert(c != Color::UNKNOWN);
        return c == Color::WHITE ? 1 : 6;
    }

    uint32_t get_pawn_promotion_row_by_color(Color c) {
        assert(c != Color::UNKNOWN);
        return c == Color::WHITE ? 0 : 7;
    }

    uint32_t get_pawn_starting_row_by_color(Color c) {
        assert(c != Color::UNKNOWN);
        return c == Color::WHITE ? 6 : 1;
    }
}// namespace Chess
