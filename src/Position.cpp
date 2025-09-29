#include "Position.h"
#include <bit>

namespace Chess {
    void Position::append_long_move_mask(uint32_t cell_from, uint32_t cell_to, std::vector<uint16_t>& res, bool do_transformation) const {
        if (!do_transformation) {
            res.push_back(long_move_to_mask(cell_from, cell_to));
        } else {
            for (int i = 0; i < 4; ++i) { res.push_back(long_move_to_mask(cell_from, cell_to, i)); }
        }
    }

    uint64_t Position::pawn_mask_can_move_to_weak(uint32_t cell_from) const {
        Color my_color = get_piece_color(board[cell_from]);
        assert(my_color != Color::UNKNOWN);
        int pawn_dir = my_color == Color::WHITE ? -1 : 1;
        int start_row = get_pawn_starting_row_by_color(my_color);;
        int pre_end_row = get_pawn_prepromotion_row_by_color(my_color);
        auto [row, col] = div(cell_from, 8);
        assert(row != 0 && row != 7);
        uint64_t mask = 0;
        //Forward 1 cell
        if (int cell_to = row_col_to_num(row + pawn_dir, col); board.is_empty(cell_to)) {
            mask |= 1ull << cell_to;
        }

        //Forward 2 cells
        if (int cell1 = row_col_to_num(row + pawn_dir, col), cell_to = row_col_to_num(row + pawn_dir * 2, col);
            row == start_row && board.is_empty(cell1) && board.is_empty(cell_to)) {
            mask |= 1ull << cell_to;
        }

        //Take piece (direct or en passant)
        for (int dy : {-1, 1}) {
            int nx = row + pawn_dir;
            int ny = col + dy;
            if (!is_inside_board(nx, ny)) continue;
            int cell_to = row_col_to_num(nx, ny);
            Color color_of_cell_to = get_piece_color(board[cell_to]);
            if (color_of_cell_to == get_opposite_color(my_color) || (color_of_cell_to == Color::UNKNOWN && en_passant_mask == cell_to)) {
                mask |= 1ull << cell_to;
            }
        }
        return mask;
    }

    void Position::pawn_appender(uint32_t cell_from, std::vector<uint16_t>& res) const {
        auto [row, col] = div(cell_from, 8);
        Color my_color = get_piece_color(board[cell_from]);
        int pre_end_row = get_pawn_prepromotion_row_by_color(my_color);
        for (uint64_t mask = pawn_mask_can_move_to_weak(cell_from); mask; mask &= mask - 1) {
            uint32_t cell_to = std::countr_zero(mask);
            append_long_move_mask(cell_from, cell_to, res, row == pre_end_row);
        }
    }

    void Position::static_appender(uint32_t cell_from, std::vector<uint16_t>& res, const std::vector<std::array<int, 2>>& moves) const {
        Color my_color = get_piece_color(board[cell_from]);
        assert(my_color != Color::UNKNOWN);
        auto [x, y] = div(cell_from, 8);
        for (auto [dx, dy] : moves) {
            int nx = x + dx;
            int ny = y + dy;
            if (!is_inside_board(nx, ny)) continue;
            uint32_t cell_to = row_col_to_num(nx, ny);
            if (get_piece_color(board[cell_to]) == my_color) continue;
            res.push_back(long_move_to_mask(cell_from, cell_to));
        }
    }

    void Position::incremental_appender(uint32_t cell_from, std::vector<uint16_t>& res, const std::vector<std::array<int, 2>>& dirs) const {
        Color my_color = get_piece_color(board[cell_from]);
        assert(my_color != Color::UNKNOWN);
        auto [x, y] = div(cell_from, 8);
        for (auto [dx, dy] : dirs) {
            for (int i = 1;; ++i) {
                int nx = x + dx * i;
                int ny = y + dy * i;
                if (!is_inside_board(nx, ny)) break;
                uint32_t cell_to = row_col_to_num(nx, ny);
                if (get_piece_color(board[cell_to]) == my_color) break;
                res.push_back(long_move_to_mask(cell_from, cell_to));
                if (!board.is_empty(cell_to)) break;
            }
        }
    }

    uint64_t Position::castling_mask_weak(uint32_t cell_from) const {
        static const std::array<int, 2> cols_to_check_empty_short = {5, 6};
        static const std::array<int, 3> cols_to_check_empty_long = {1, 2, 3};
        char piece = board[cell_from];
        Color my_color = get_piece_color(piece);
        assert(my_color != Color::UNKNOWN);
        assert(char_to_piece(piece) == Piece::KING);
        uint64_t mask = 0;
        auto [row, col] = div(cell_from, 8);
        int must_row = my_color == Color::WHITE ? 7 : 0;
        if (row != must_row || col != 4) return 0;
        //Short (king-side) castling
        if (castling_rules_mask & (my_color == Color::WHITE ? white_short_castle_mask : black_short_castle_mask)) {
            bool are_empty = true;
            for (int c : cols_to_check_empty_short) { are_empty &= board.is_empty(row_col_to_num(must_row, c)); }
            if (are_empty) { mask |= 1ull << row_col_to_num(must_row, 6); }
        }

        //Long (queen-side) castling
        if (castling_rules_mask & (my_color == Color::WHITE ? white_long_castle_mask : black_long_castle_mask)) {
            bool are_empty = true;
            for (int c : cols_to_check_empty_long) { are_empty &= board.is_empty(row_col_to_num(must_row, c)); }
            if (are_empty) { mask |= 1ull << row_col_to_num(must_row, 2); }
        }
        return mask;
    }

    void Position::castling_appender(uint32_t cell_from, std::vector<uint16_t>& res) const {
        for (uint64_t mask = castling_mask_weak(cell_from); mask; mask &= mask - 1) {
            uint32_t cell_to = std::countr_zero(mask);
            append_long_move_mask(cell_from, cell_to, res);
        }
    }

    uint64_t Position::pawn_mask_of_attacked_squares(uint32_t cell_from) const {
        assert(char_to_piece(board[cell_from]) == Piece::PAWN);
        uint64_t mask = 0;
        Color my_color = get_piece_color(board[cell_from]);
        int pawn_dir = my_color == Color::WHITE ? -1 : 1;
        auto [row, col] = div(cell_from, 8);
        assert(row != 0 && row != 7);
        for (int dy : {-1, 1}) {
            int nx = row + pawn_dir;
            int ny = col + dy;
            if (!is_inside_board(nx, ny)) continue;
            uint32_t cell_to = row_col_to_num(nx, ny);
            Color color_of_cell_to = get_piece_color(board[cell_to]);
            if (color_of_cell_to != my_color) { mask |= 1ull << cell_to; }
        }
        return mask;
    }

    uint64_t Position::static_attacked_squares(uint32_t cell_from, const std::vector<std::array<int, 2>>& moves) const {
        uint64_t mask = 0;
        Color my_color = get_piece_color(board[cell_from]);
        auto [x, y] = div(cell_from, 8);
        for (auto [dx, dy] : moves) {
            int nx = x + dx;
            int ny = y + dy;
            if (!is_inside_board(nx, ny)) continue;
            uint32_t cell_to = row_col_to_num(nx, ny);
            if (get_piece_color(board[cell_to]) == my_color) continue;
            mask |= 1ull << cell_to;
        }
        return mask;
    }

    uint64_t Position::incremental_attacked_squares(uint32_t cell_from, const std::vector<std::array<int, 2>>& dirs) const {
        uint64_t mask = 0;
        Color my_color = get_piece_color(board[cell_from]);
        auto [x, y] = div(cell_from, 8);
        for (auto [dx, dy] : dirs) {
            for (int i = 1;; ++i) {
                int nx = x + dx * i;
                int ny = y + dy * i;
                if (!is_inside_board(nx, ny)) break;
                uint32_t cell_to = row_col_to_num(nx, ny);
                if (get_piece_color(board[cell_to]) == my_color) break;
                mask |= 1ull << cell_to;
                if (!board.is_empty(cell_to)) break;
            }
        }
        return mask;
    }

    uint64_t Position::get_mask_of_attacked_cells_by_cell(uint32_t cell_from) const {
        assert(!is_empty(cell_from));
        char piece_char = board[cell_from];
        Piece piece = char_to_piece(piece_char);
        uint64_t mask = 0;
        switch (piece) {
            case Piece::PAWN:
                mask |= pawn_mask_of_attacked_squares(cell_from);
                break;
            case Piece::KNIGHT:
                mask |= static_attacked_squares(cell_from, knight_moves);
                break;
            case Piece::BISHOP:
                mask |= incremental_attacked_squares(cell_from, bishop_dirs);
                break;
            case Piece::ROOK:
                mask |= incremental_attacked_squares(cell_from, rook_dirs);
                break;
            case Piece::QUEEN:
                mask |= incremental_attacked_squares(cell_from, queen_dirs);
                break;
            case Piece::KING:
                mask |= static_attacked_squares(cell_from, king_moves);
                break;
            case Piece::UNKNOWN:
                assert(0);
                break;
        }
        return mask;
    }

    uint64_t Position::get_mask_of_cells_cell_can_move_to_weak(uint32_t cell_from) const {
        assert(!is_empty(cell_from));
        char piece_char = board[cell_from];
        Piece piece = char_to_piece(piece_char);
        uint64_t mask = 0;
        switch (piece) {
            case Piece::PAWN:
                mask |= pawn_mask_can_move_to_weak(cell_from);
                break;
            case Piece::KNIGHT:
                mask |= static_attacked_squares(cell_from, knight_moves);
                break;
            case Piece::BISHOP:
                mask |= incremental_attacked_squares(cell_from, bishop_dirs);
                break;
            case Piece::ROOK:
                mask |= incremental_attacked_squares(cell_from, rook_dirs);
                break;
            case Piece::QUEEN:
                mask |= incremental_attacked_squares(cell_from, queen_dirs);
                break;
            case Piece::KING:
                mask |= static_attacked_squares(cell_from, king_moves);
                mask |= castling_mask_weak(cell_from);
                break;
            case Piece::UNKNOWN:
                assert(0);
                break;
        }
        return mask;
    }

    Position::Position() = default;

    Position::Position(const std::string& fen) {
        assert(is_fen_correct(fen));
        const auto [position_fen, who_move, castling, en_pass, half_moves, move_num] = split_fen(fen);
        board = BitBoard(position_fen);
        who_moves = who_move == "w" ? Color::WHITE : who_move == "b" ? Color::BLACK : Color::UNKNOWN;
        castling_rules_mask = castling_rules_to_mask(castling);
        en_passant_mask = en_passant_to_mask(en_pass);
        half_moves_after_action = std::stoi(half_moves);
        move_number = std::stoi(move_num);
        assert(who_moves != Color::UNKNOWN);
    }

    char Position::operator[](uint32_t num) const { return board[num]; }
    char Position::operator[](const std::string& cell) const { return board[cell]; }

    bool Position::is_empty(uint32_t num) const { return board.is_empty(num); }
    bool Position::is_empty(const std::string& cell) const { return board.is_empty(cell); }

    uint64_t Position::get_mask_of_attacked_squares_by_color(Color c) const {
        uint64_t mask = 0;
        for (int i = 0; i < 64; ++i) {
            Color piece_color = get_piece_color(board[i]);
            if (piece_color != c) { continue; }
            mask |= get_mask_of_attacked_cells_by_cell(i);
        }
        return mask;
    }

    //TODO
    bool Position::can_make_move(uint16_t mask_long_move) const {
        auto [cell_from, cell_to, pawn_promotion] = split_mask_long_move(mask_long_move);
        if (get_piece_color(board[cell_from]) != who_moves) return false;
        uint64_t mask_can_move_to_weak = get_mask_of_cells_cell_can_move_to_weak(cell_from);
        if (~mask_can_move_to_weak >> cell_to & 1) return false;
        char moving_piece = board[cell_from];
        bool is_pawn_moving = char_to_piece(board[cell_from]) == Piece::PAWN;
        bool is_king_moving = char_to_piece(board[cell_from]) == Piece::KING;
        int row_distance = abs(unsigned_difference(get_row_of_cell(cell_to), get_row_of_cell(cell_from)));
        int col_distance = abs(unsigned_difference(get_col_of_cell(cell_to), get_col_of_cell(cell_from)));
        if (pawn_promotion) {
            if (!is_pawn_moving) return false;
            if (get_row_of_cell(cell_from) != get_pawn_prepromotion_row_by_color(who_moves)) return false;
            if (get_row_of_cell(cell_to) != get_pawn_promotion_row_by_color(who_moves)) return false;
            if (col_distance != 0 && get_piece_color(board[cell_to]) != get_opposite_color(who_moves)) return false;
        }
        bool is_en_passant = is_pawn_moving && cell_to == en_passant_mask;
        bool is_capture = is_en_passant || get_piece_color(board[cell_to]) == get_opposite_color(who_moves);
        bool is_castling = is_king_moving && col_distance == 2;
        if (is_castling) {
            bool is_short_castling = get_col_of_cell(cell_from) < get_col_of_cell(cell_to);

            uint8_t castling_bit = who_moves == Color::WHITE ? is_short_castling ? white_short_castle_mask : white_long_castle_mask
                                   : is_short_castling       ? black_short_castle_mask
                                                             : black_long_castle_mask;
            if (row_distance != 0) return false;
            if (~castling_rules_mask & castling_bit) return false;
            if (is_my_king_in_check()) return false;
        }
        return true;
    }

    bool Position::can_make_move(const std::string& long_move) const {
        assert(is_long_move(long_move));
        return can_make_move(long_move_to_mask(long_move));
    }

    Position Position::make_move(uint16_t mask_long_move) const {
        Position new_position = *this;
        auto [cell_from, cell_to, pawn_promotion] = split_mask_long_move(mask_long_move);
        assert(!is_empty(cell_from));
        assert(get_piece_color(board[cell_to]) != who_moves);
        char moving_piece = board[cell_from];
        bool is_pawn_moving = char_to_piece(board[cell_from]) == Piece::PAWN;
        bool is_king_moving = char_to_piece(board[cell_from]) == Piece::KING;
        int row_distance = abs(unsigned_difference(get_row_of_cell(cell_to), get_row_of_cell(cell_from)));
        int col_distance = abs(unsigned_difference(get_col_of_cell(cell_to), get_col_of_cell(cell_from)));
        if (pawn_promotion) {
            assert(is_pawn_moving);
            assert(get_row_of_cell(cell_from) == get_pawn_prepromotion_row_by_color(who_moves));
            assert(get_row_of_cell(cell_to) == get_pawn_promotion_row_by_color(who_moves));
        }
        bool is_en_passant = is_pawn_moving && cell_to == en_passant_mask;
        bool is_capture = is_en_passant || get_piece_color(board[cell_to]) == get_opposite_color(who_moves);
        bool is_castling = is_king_moving && col_distance == 2;
        new_position.who_moves = get_opposite_color(who_moves);
        new_position.half_moves_after_action = is_pawn_moving || is_capture ? 0 : half_moves_after_action + 1;
        new_position.move_number = move_number + (new_position.who_moves == Color::WHITE);
        new_position.en_passant_mask = is_pawn_moving && row_distance == 2 ? (cell_to + cell_from) / 2 : 64;

        //Castling might become impossible if the rook moved or was taken, or the king moved (this includes castling)
        new_position.castling_rules_mask = castling_rules_mask;
        for (size_t i = 0; i < 4; ++i) {
            if (~new_position.castling_rules_mask >> i & 1) continue;
            bool to_remove = false;
            if (who_moves == (i < 2 ? Color::WHITE : Color::BLACK)) {         //is the same color
                to_remove |= is_king_moving;                                  //king moved
                to_remove |= cell_from == castling_corresponding_rook_nums[i];//rook moved
            }
            to_remove |= cell_to == castling_corresponding_rook_nums[i];//rook taken
            if (to_remove) new_position.castling_rules_mask &= ~(1 << i);
        }

        if (is_castling) {
            bool is_short_castling = get_col_of_cell(cell_from) < get_col_of_cell(cell_to);

            uint8_t castling_bit = who_moves == Color::WHITE ? is_short_castling ? white_short_castle_mask : white_long_castle_mask
                                   : is_short_castling       ? black_short_castle_mask
                                                             : black_long_castle_mask;
            assert(row_distance == 0);
            assert(castling_rules_mask & castling_bit);
            assert(!is_my_king_in_check());

            new_position.board.set(cell_from, '.');
            new_position.board.set(cell_to, moving_piece);

            //Rook movement
            uint32_t row = who_moves == Color::WHITE ? 7 : 0;
            uint32_t col_from = is_short_castling ? 7 : 0;
            uint32_t col_to = is_short_castling ? 5 : 3;
            new_position.board.set(row_col_to_num(row, col_from), '.');
            new_position.board.set(row_col_to_num(row, col_to), get_char_by_color_and_piece(who_moves, Piece::ROOK));
        } else {
            new_position.board.set(cell_from, '.');
            if (pawn_promotion) {
                char new_piece = transformation_to_piece[pawn_promotion - 1];
                if (who_moves == Color::BLACK) new_piece = tolower(new_piece);
                new_position.board.set(cell_to, new_piece);
            } else {
                new_position.board.set(cell_to, moving_piece);
            }
        }
        return new_position;
    }

    Position Position::make_move(const std::string& long_move) const {
        assert(is_long_move(long_move));
        return make_move(long_move_to_mask(long_move));
    }

    std::vector<uint16_t> Position::get_possible_moves_strong() const {
        std::vector<uint16_t> res_masks;
        std::vector<uint16_t> weak_moves = get_possible_moves_weak();
        for (uint16_t mask_long_move : weak_moves) {
            Position new_position = make_move(mask_long_move);
            if (new_position.is_king_in_check(who_moves)) { continue; }
            res_masks.push_back(mask_long_move);
        }
        return res_masks;
    }

    std::vector<uint16_t> Position::get_possible_moves_weak() const {
        std::vector<uint16_t> res_masks;
        for (int i = 0; i < 64; ++i) {
            char piece_char = board[i];
            Piece piece = char_to_piece(piece_char);
            Color piece_color = get_piece_color(piece_char);
            if (piece_color != who_moves) { continue; }
            switch (piece) {
                case Piece::PAWN:
                    pawn_appender(i, res_masks);
                    break;
                case Piece::KNIGHT:
                    static_appender(i, res_masks, knight_moves);
                    break;
                case Piece::BISHOP:
                    incremental_appender(i, res_masks, bishop_dirs);
                    break;
                case Piece::ROOK:
                    incremental_appender(i, res_masks, rook_dirs);
                    break;
                case Piece::QUEEN:
                    incremental_appender(i, res_masks, queen_dirs);
                    break;
                case Piece::KING:
                    static_appender(i, res_masks, king_moves);
                    castling_appender(i, res_masks);
                    break;
                case Piece::UNKNOWN:
                    assert(0);
                    break;
            }
        }
        return res_masks;
    }

    uint32_t Position::get_king_position(Color king_color) const {
        assert(king_color != Color::UNKNOWN);
        for (int i = 0; i < 64; ++i) {
            char piece = board[i];
            if (get_piece_color(piece) == king_color && char_to_piece(piece) == Piece::KING) { return i; }
        }
        assert(0 && "No king on board");
        return 64;
    }

    bool Position::is_king_in_check(Color king_color) const {
        assert(king_color != Color::UNKNOWN);
        uint64_t cells_attacked_by_opponent_mask = get_mask_of_attacked_squares_by_color(get_opposite_color(king_color));
        uint32_t king_position = get_king_position(king_color);
        return cells_attacked_by_opponent_mask >> king_position & 1;
    }
    bool Position::is_my_king_in_check() const { return is_king_in_check(who_moves); }
    bool Position::is_opponents_king_in_check() const { return is_king_in_check(get_opposite_color(who_moves)); }

    //TODO: improve performance
    bool Position::are_mating(Color c) const {
        assert(c != Color::UNKNOWN);
        assert(who_moves != c);
        return is_king_in_check(get_opposite_color(c)) && get_possible_moves_strong().empty();
    }
    bool Position::is_mate_for(Color c) const {
        return are_mating(get_opposite_color(c));
    }

    //TODO: improve performance
    bool Position::is_stalemate() const {
        return !is_my_king_in_check() && get_possible_moves_strong().empty();
    }

    std::string Position::get_fen() const {
        assert(who_moves != Color::UNKNOWN);
        std::string res;
        res += board.get_position_fen() + " ";
        res += who_moves == Color::WHITE ? "w " : "b ";
        res += mask_to_castling_rules(castling_rules_mask) + " ";
        res += mask_to_en_passant(en_passant_mask) + " ";
        res += std::to_string(half_moves_after_action) + " ";
        res += std::to_string(move_number);
        return res;
    }

    void Position::print() const { board.print(); }
}// namespace Chess
