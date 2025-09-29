#pragma ONCE
#include "Common.h"
#include <iostream>

namespace Chess {
    //Each cell can have 13 states (RNBQKPrnbqkp.) => we can store cell state in 4 bits => board state in 256 bits
    class BitBoard {
        std::array<uint64_t, 4> state{};

        uint64_t get(uint32_t i) const;
        void _set(uint32_t i, uint64_t val);

    public:
        BitBoard();

        BitBoard(const std::string& fen);

        void clear();

        char operator[](uint32_t num) const;
        char operator[](const std::string& cell) const;

        bool is_empty(uint32_t num) const;
        bool is_empty(const std::string& cell) const;

        void set(uint32_t num, char piece);
        void set(const std::string& cell, char piece);

        std::string get_position_fen() const;

        void print() const;
    };
}// namespace Chess
