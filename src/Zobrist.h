#pragma ONCE
#include <cstdint>
#include <random>

namespace Chess {
    using HashType = uint64_t;

    static std::mt19937 rnd(1);
    static std::uniform_int_distribution<HashType> generator(0, std::numeric_limits<HashType>::max());

    static HashType cell_piece_hash[64 * 13];
    static HashType color_hash;
    static HashType castling_rules_hash[16];
    static HashType en_passant_hash[65];

    static void init() {
        for (HashType& hash : cell_piece_hash) hash = generator(rnd);
        color_hash = generator(rnd);
        for (HashType& hash : castling_rules_hash) hash = generator(rnd);
        for (HashType& hash : en_passant_hash) hash = generator(rnd);
    }


}// namespace Chess
