#pragma ONCE
#include "Bitboard.h"
#include "Zobrist.h"

namespace Chess {

    class Position {
        BitBoard board;
        Color who_moves = Color::WHITE;
        uint8_t castling_rules_mask = castling_rules_to_mask("KQkq");    //[0, 15]
        uint8_t en_passant_mask = en_passant_to_mask("-");            //[0, 64]
        uint16_t half_moves_after_action = 0;
        uint16_t move_number = 1;
        HashType hash;

        void append_long_move_mask(uint32_t cell_from, uint32_t cell_to, std::vector<uint16_t>& res, bool do_transformation = false) const;

        uint64_t pawn_mask_can_move_to_weak(uint32_t cell_from) const;

        void pawn_appender(uint32_t cell_from, std::vector<uint16_t>& res) const;
        void static_appender(uint32_t cell_from, std::vector<uint16_t>& res, const std::vector<std::array<int, 2>>& moves) const;
        void incremental_appender(uint32_t cell_from, std::vector<uint16_t>& res, const std::vector<std::array<int, 2>>& dirs) const;

        uint64_t castling_mask_weak(uint32_t cell_from) const;
        void castling_appender(uint32_t cell_from, std::vector<uint16_t>& res) const;

        uint64_t pawn_mask_of_attacked_squares(uint32_t cell_from) const;
        uint64_t static_attacked_squares(uint32_t cell_from, const std::vector<std::array<int, 2>>& moves) const;
        uint64_t incremental_attacked_squares(uint32_t cell_from, const std::vector<std::array<int, 2>>& dirs) const;
        uint64_t get_mask_of_attacked_cells_by_cell(uint32_t cell_from) const;

        uint64_t get_mask_of_cells_cell_can_move_to_weak(uint32_t cell_from) const;

    public:
        Position();
        Position(const std::string& fen);

        char operator[](uint32_t num) const;
        char operator[](const std::string& cell) const;

        bool is_empty(uint32_t num) const;
        bool is_empty(const std::string& cell) const;

        uint64_t get_mask_of_attacked_squares_by_color(Color c) const;

        bool can_make_move(uint16_t mask_long_move) const;
        bool can_make_move(const std::string& long_move) const;

        Position make_move(uint16_t mask_long_move) const;
        Position make_move(const std::string& long_move) const;

        std::vector<uint16_t> get_possible_moves_strong() const;
        std::vector<uint16_t> get_possible_moves_weak() const;

        uint32_t get_king_position(Color king_color) const;

        bool is_king_in_check(Color king_color) const;
        bool is_my_king_in_check() const;
        bool is_opponents_king_in_check() const;

        bool are_mating(Color c) const;
        bool is_mate_for(Color c) const;
        bool is_stalemate() const;

        std::string get_fen() const;

        void print() const;
    };
}// namespace Chess
