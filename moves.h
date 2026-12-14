#pragma once

#include <cstdint>

std::uint64_t knight_moves(int file, int rank);
std::uint64_t black_pawn_moves(int file, int rank, std::uint64_t occupied, std::uint64_t enemy);
std::uint64_t white_pawn_moves(int file, int rank, std::uint64_t occupied, std::uint64_t enemy);
std::uint64_t bishop_moves(int file, int rank, std::uint64_t occupied);
std::uint64_t rook_moves(int file, int rank, std::uint64_t occupied);
std::uint64_t queen_moves(int file, int rank, std::uint64_t occupied);
std::uint64_t king_moves(int file, int rank);
