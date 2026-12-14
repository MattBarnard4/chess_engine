#pragma once

#include <cstdint>

struct Position {
    std::uint64_t white_pawns;
    std::uint64_t white_knights;
    std::uint64_t white_bishops;
    std::uint64_t white_rooks;
    std::uint64_t white_queen;
    std::uint64_t white_king;

    std::uint64_t black_pawns;
    std::uint64_t black_knights;
    std::uint64_t black_bishops;
    std::uint64_t black_rooks;
    std::uint64_t black_queen;
    std::uint64_t black_king;

    std::uint64_t white;
    std::uint64_t black;

    bool white_to_move = true;
};

Position starting_position();
