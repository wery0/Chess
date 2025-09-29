#include "../src/Position.h"
#include "catch2/catch_test_macros.hpp"

TEST_CASE("Cell <-> num correctness", "[correctness]") {
    REQUIRE(Chess::num_to_cell(0) == "a8");
    REQUIRE(Chess::num_to_cell(7) == "h8");
    REQUIRE(Chess::num_to_cell(8) == "a7");
    REQUIRE(Chess::num_to_cell(15) == "h7");
    REQUIRE(Chess::num_to_cell(56) == "a1");
    REQUIRE(Chess::num_to_cell(63) == "h1");
    for (int num = 0; num < 64; ++num) {
        auto cell = Chess::num_to_cell(num);
        REQUIRE(Chess::cell_to_num(cell) == num);
    }
}

TEST_CASE("Correctness Position", "[correctness]") {
    Chess::Position position;
    REQUIRE(position.get_fen() == "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
    std::string white_pieces = "RNBQKBNR";
    std::string black_pieces = "rnbqkbnr";
    for (int col = 0; col < 8; ++col) {
        REQUIRE(position[0 * 8 + col] == black_pieces[col]);
        REQUIRE(position[1 * 8 + col] == 'p');

        REQUIRE(position[2 * 8 + col] == '.');
        REQUIRE(position[3 * 8 + col] == '.');
        REQUIRE(position[4 * 8 + col] == '.');
        REQUIRE(position[5 * 8 + col] == '.');

        REQUIRE(position[6 * 8 + col] == 'P');
        REQUIRE(position[7 * 8 + col] == white_pieces[col]);
    }
}

TEST_CASE("Fen correctness", "[correctness]") {
    REQUIRE(Chess::is_fen_position_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR"));
    REQUIRE(Chess::is_fen_position_correct("rnbqkbnr/pppppppp/pppppppp/8/8/8/PPPPPPPP/RNBQKBNR"));
    REQUIRE(Chess::is_fen_position_correct("kK6/8/8/8/8/8/8/8"));
    REQUIRE(Chess::is_fen_position_correct("3K4/8/8/8/8/8/8/1k6"));
    REQUIRE(!Chess::is_fen_position_correct(""));
    REQUIRE(!Chess::is_fen_position_correct("///////"));
    REQUIRE(!Chess::is_fen_position_correct("8/8/8/8/8/8/8/8"));
    REQUIRE(!Chess::is_fen_position_correct("rnbkkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR"));
    REQUIRE(!Chess::is_fen_position_correct("rnbqkbn/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR"));
    REQUIRE(!Chess::is_fen_position_correct("rnbqkbn/pppCpppp/8/8/8/8/PPPPPPPP/RNBQKBNR"));
    REQUIRE(!Chess::is_fen_position_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR1"));

    REQUIRE(Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1"));
    REQUIRE(Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w - - 0 1"));
    REQUIRE(Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq e3 0 1"));
    REQUIRE(Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq e6 0 1"));
    REQUIRE(Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b qKkQ e3 00123 1123"));
    REQUIRE(Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b qKkQ e3 00123 112324385723948572340985"));
    REQUIRE(!Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq e3 0 1")); //En passant incorrect
    REQUIRE(!Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq e6 0 1")); //En passant incorrect
    REQUIRE(!Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b qKkQ - 0 0"));  //Move number incorrect
    REQUIRE(!Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b qKkQ - -1 1")); //Half-move number incorrect
    REQUIRE(!Chess::is_fen_correct("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b qKkQ - 0 000"));//Move number incorrect
    REQUIRE(!Chess::is_fen_correct(""));
    REQUIRE(!Chess::is_fen_correct(" "));
}

TEST_CASE("Long move <-> mask correctness", "[correctness]") {
    //    std::vector<std::string> long_moves = {"g7h8", "g7h8N", "g7h8B", "g7h8R", "g7h8Q", "e2e4"};
    //    for (const auto& move : long_moves) {
    //        auto mask = Chess::long_move_to_mask(move);
    //        REQUIRE(Chess::mask_to_long_move(mask) == move);
    //    }
    for (uint16_t mask = 0; mask < uint16_t(5 * 64 * 64); ++mask) {
        auto long_move = Chess::mask_to_long_move(mask);
        REQUIRE(Chess::long_move_to_mask(long_move) == mask);
    }
}

TEST_CASE("get_possible_moves_weak() correctness", "[correctness]") {
    Chess::Position position;
    REQUIRE(position.get_possible_moves_weak().size() == 20);
    position = Chess::Position("rnbqk2r/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1");
//    for (auto move : position.get_possible_moves_weak()) {
//        std::cout << Chess::mask_to_long_move(move) << std::endl;
//    }
    REQUIRE(position.get_possible_moves_weak().size() == 22);
};

TEST_CASE("get_possible_moves_strong() correctness", "[correctness]") {
    Chess::Position position;
    REQUIRE(position.get_possible_moves_strong().size() == 20);
    position = Chess::Position("rnbqk2r/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR b KQkq - 0 1");
    REQUIRE(position.get_possible_moves_strong().size() == 22);
};

TEST_CASE("make_move() correctness", "[correctness]") {
    Chess::Position position;
    std::vector<std::array<std::string, 2>> move_fen = {
            {"e2e4", "rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1"},
            {"d7d5", "rnbqkbnr/ppp1pppp/8/3p4/4P3/8/PPPP1PPP/RNBQKBNR w KQkq d6 0 2"},
            {"e4d5", "rnbqkbnr/ppp1pppp/8/3P4/8/8/PPPP1PPP/RNBQKBNR b KQkq - 0 2"},
            {"d8d5", "rnb1kbnr/ppp1pppp/8/3q4/8/8/PPPP1PPP/RNBQKBNR w KQkq - 0 3"},
    };
    for (auto [long_move, correct_fen] : move_fen) {
        position = position.make_move(long_move);
        REQUIRE(position.get_fen() == correct_fen);
    }
};

TEST_CASE("Castling rules correctness", "[correctness]") {
    Chess::Position position("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    position = position.make_move("h1h8");
    REQUIRE(position.get_fen() == "r3k2R/8/8/8/8/8/8/R3K3 b Qq - 0 1");
    REQUIRE(!position.can_make_move("e8c8"));
//    position = position.make_move("e8c8");
//    std::cout << position.get_fen() << std::endl;
}

TEST_CASE("Test is_pgn_move() correctness", "[correctness]") {
    REQUIRE(Chess::is_pgn_move("c2"));
    REQUIRE(Chess::is_pgn_move("Pc2"));
    REQUIRE(Chess::is_pgn_move("exd4"));
    REQUIRE(Chess::is_pgn_move("Pc1=Q+"));
    REQUIRE(Chess::is_pgn_move("bxc2"));
    REQUIRE(Chess::is_pgn_move("bxc1=Q"));
    REQUIRE(!Chess::is_pgn_move("bxc1"));
    REQUIRE(!Chess::is_pgn_move("bxc8"));
    REQUIRE(!Chess::is_pgn_move("Pc3c2"));
    REQUIRE(!Chess::is_pgn_move("bxd1=Q"));
    REQUIRE(!Chess::is_pgn_move("axh8=Q"));
    REQUIRE(!Chess::is_pgn_move("axb7=Q"));
    REQUIRE(!Chess::is_pgn_move("axb2=Q"));

    REQUIRE(Chess::is_pgn_move("Qa1"));
    REQUIRE(Chess::is_pgn_move("Qa1#"));
    REQUIRE(Chess::is_pgn_move("Qxa1#"));
    REQUIRE(Chess::is_pgn_move("Q4xa1+"));
    REQUIRE(Chess::is_pgn_move("Qdxa1+"));
    REQUIRE(Chess::is_pgn_move("Qd4xa1+"));
    REQUIRE(!Chess::is_pgn_move(""));
    REQUIRE(!Chess::is_pgn_move("Qd9xa1#"));
    REQUIRE(!Chess::is_pgn_move("Qddxa1#"));
}