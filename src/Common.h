#pragma ONCE
#include <array>
#include <cassert>
#include <map>
#include <string>
#include <vector>

namespace Chess {
    template<typename T>
    auto unsigned_difference(T a, T b) {
        using U = std::make_signed_t<T>;
        return U(a) - U(b);
    }

    //Up to down, left to right order: a8 -> 0, h8 -> 7, a7 -> 8, a1 -> 56, h1 -> 63
    uint32_t cell_to_num(const std::string& cell);
    uint32_t cell_to_num(char col, char row);
    uint32_t row_col_to_num(uint32_t row, uint32_t col);

    std::array<uint32_t, 2> cell_to_row_col(const std::string& cell);

    bool is_row(char row);
    bool is_col(char col);
    bool is_cell(char col, char row);
    bool is_cell(const std::string& cell);

    std::string num_to_cell(uint32_t num);

    uint32_t char_to_col(char c);
    uint32_t char_to_row(char c);

    uint32_t get_row_of_cell(uint32_t num);
    uint32_t get_row_of_cell(const std::string& cell);

    uint32_t get_col_of_cell(uint32_t num);
    uint32_t get_col_of_cell(const std::string& cell);

    enum class Color { WHITE, BLACK, UNKNOWN };
    enum class Piece { PAWN, KNIGHT, BISHOP, ROOK, QUEEN, KING, UNKNOWN };

    const std::string WHITE_PIECES = "RNBQKP";
    const std::string BLACK_PIECES = "rnbqkp";
    const std::string STATES = "." + WHITE_PIECES + BLACK_PIECES;

    static const std::map<char, uint32_t> PIECE_TO_NUM = {
            {'.', STATES.find('.')}, {'R', STATES.find('R')}, {'N', STATES.find('N')}, {'B', STATES.find('B')}, {'Q', STATES.find('Q')},
            {'K', STATES.find('K')}, {'P', STATES.find('P')}, {'r', STATES.find('r')}, {'n', STATES.find('n')}, {'b', STATES.find('b')},
            {'q', STATES.find('q')}, {'k', STATES.find('k')}, {'p', STATES.find('p')}};

    static const std::string transformation_to_piece = "NBRQ";
    static const std::string white_castling_rules = "KQ";
    static const std::string black_castling_rules = "kq";
    static const std::string full_castling_rules = white_castling_rules + black_castling_rules;
    static const std::array<uint32_t, 4> castling_corresponding_rook_nums = {cell_to_num("h1"), cell_to_num("a1"), cell_to_num("h8"),
                                                                             cell_to_num("a8")};
    static const uint8_t white_short_castle_mask = 1 << full_castling_rules.find('K');
    static const uint8_t white_long_castle_mask = 1 << full_castling_rules.find('Q');
    static const uint8_t black_short_castle_mask = 1 << full_castling_rules.find('k');
    static const uint8_t black_long_castle_mask = 1 << full_castling_rules.find('q');

    static const std::vector<std::array<int, 2>> bishop_dirs = {{1, 1}, {-1, 1}, {-1, -1}, {1, -1}};
    static const std::vector<std::array<int, 2>> rook_dirs = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}};
    static const std::vector<std::array<int, 2>> queen_dirs = {{-1, 0}, {0, 1}, {1, 0}, {0, -1}, {1, 1}, {-1, 1}, {-1, -1}, {1, -1}};
    static const std::vector<std::array<int, 2>> knight_moves = {{1, 2}, {1, -2}, {-1, 2}, {-1, -2}, {2, 1}, {2, -1}, {-2, 1}, {-2, -1}};
    static const std::vector<std::array<int, 2>> king_moves = {{-1, 0}, {-1, 1}, {0, 1}, {1, 1}, {1, 0}, {1, -1}, {0, -1}, {-1, -1}};

    uint32_t piece_to_num(char piece);

    char get_char_by_color_and_piece(Color color, Piece piece);

    bool is_black_piece(char piece);
    bool is_white_piece(char piece);

    bool is_number(const std::string& s);
    bool is_inside_board(int x, int y);

    Piece char_to_piece(char c);
    Color char_to_color(char c);
    Color get_piece_color(char piece);
    Color get_opposite_color(Color color);

    /*
    Checks that there are:
      1). 8 rows, each of them having 8 columns.
      2). == 1 king of each color.
      3). each square is empty or having an existing piece type.
    */
    bool is_fen_position_correct(const std::string& fen);

    bool is_color_correct(const std::string& color);
    bool is_castling_rules_correct(std::string rules);
    bool is_en_passant_correct(const std::string& en_passant, Color who_moves);
    std::array<std::string, 6> split_fen(const std::string& fen);
    bool is_fen_correct(const std::string& fen);

    uint8_t castling_rules_to_mask(const std::string& castling);

    std::string mask_to_castling_rules(uint8_t mask);

    uint8_t en_passant_to_mask(const std::string& en_passant);
    std::string mask_to_en_passant(uint8_t mask);

    bool is_long_move(const std::string& move);
    uint16_t long_move_to_mask(int cell_num_from, int cell_num_to, int transformation = 0);
    uint16_t long_move_to_mask(const std::string& long_move);
    std::string mask_to_long_move(uint16_t mask);
    std::array<uint32_t, 3> split_mask_long_move(uint32_t mask);

    bool is_pgn_move(std::string move);
    uint32_t pgn_move_to_mask(const std::string& move);
    std::string mask_to_pgn_move(uint32_t mask);

    uint32_t get_pawn_starting_row_by_color(Color c);
    uint32_t get_pawn_promotion_row_by_color(Color c);
    uint32_t get_pawn_prepromotion_row_by_color(Color c);
}// namespace Chess