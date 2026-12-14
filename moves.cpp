#include "moves.h"

std::uint64_t knight_moves(int file, int rank) {
    if (file < 0 || file >= 8 || rank < 0 || rank >= 8) {
        return 0;
    }
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
        { 1,  2}, { 2,  1}, { 2, -1}, { 1, -2},
        {-1, -2}, {-2, -1}, {-2,  1}, {-1,  2},
    };

    std::uint64_t moves = 0;
    for (const Offset& jump : jumps) {
        const int target_file = file + jump.file;
        const int target_rank = rank + jump.rank;
        if (target_file >= 0 && target_file < 8 &&
            target_rank >= 0 && target_rank < 8) {
            const int target_square = target_rank * 8 + target_file;
            moves |= std::uint64_t{1} << target_square;
        }
    }
    return moves;
}

std::uint64_t black_pawn_moves(int file, int rank,
                              std::uint64_t occupied, std::uint64_t enemy) {
    if (file < 0 || file >= 8 || rank <= 0 || rank >= 8) {
        return 0;
    }

    std::uint64_t moves = 0;
    const int next_rank = rank - 1;
    const auto forward = std::uint64_t{1} << (next_rank * 8 + file);

    if ((occupied & forward) == 0) {
        moves |= forward;

        if (rank == 6) {
            const auto double_push = std::uint64_t{1} << ((rank - 2) * 8 + file);
            if ((occupied & double_push) == 0) {
                moves |= double_push;
            }
        }
    }

    for (int target_file = file - 1; target_file <= file + 1; target_file += 2) {
        if (target_file >= 0 && target_file < 8) {
            const auto diagonal = std::uint64_t{1} << (next_rank * 8 + target_file);
            moves |= diagonal & enemy;
        }
    }

    return moves;
}

std::uint64_t white_pawn_moves(int file, int rank,
                              std::uint64_t occupied, std::uint64_t enemy) {
    if (file < 0 || file >= 7 || rank <= 0 || rank >= 8) {
        return 0;
    }

    std::uint64_t moves = 0;
    const int next_rank = rank + 1;
    const auto forward = std::uint64_t{1} << (next_rank * 8 + file);

    if ((occupied & forward) == 0) {
        moves |= forward;

        if (rank == 1) {
            const auto double_push = std::uint64_t{1} << ((rank + 2) * 8 + file);
            if ((occupied & double_push) == 0) {
                moves |= double_push;
            }
        }
    }

    for (int target_file = file + 1; target_file >= file - 1; target_file -= 2) {
        if (target_file >= 0 && target_file < 8) {
            const auto diagonal = std::uint64_t{1} << (next_rank * 8 + target_file);
            moves |= diagonal & enemy;
        }
    }

    return moves;
}

std::uint64_t bishop_moves(int file, int rank, std::uint64_t occupied) {
    if (file < 0 || file >=8 || rank < 0 || rank >= 8) {
        return 0;
    }
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
        { 1,  1}, {-1,  1}, { 1, -1}, {-1, -1}
    };

    std::uint64_t moves = 0;
    for (const Offset& jump : jumps) {
        int target_file = file + jump.file;
        int target_rank = rank + jump.rank;

        while (target_file >= 0 && target_file < 8 &&
            target_rank >= 0 && target_rank < 8) {
            const int target_square = target_rank * 8 + target_file;
            const auto target_mask = std::uint64_t{1} << target_square;
            moves |= target_mask;

            if ((occupied & target_mask) != 0) {
                break;
            }

            target_file += jump.file;
            target_rank += jump.rank;
        }
    }
    return moves;
}

std::uint64_t rook_moves(int file, int rank, std::uint64_t occupied) {
    if (file < 0 || file >=8 || rank < 0 || rank >= 8) {
        return 0;
    }
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
        { 1,  0}, {-1,  0}, { 0,  1}, { 0, -1}
    };

    std::uint64_t moves = 0;
    for (const Offset& jump : jumps){
        int target_file = file + jump.file;
        int target_rank = rank + jump.rank;

    
        while (target_file >= 0 && target_file < 8 && target_rank >= 0 && target_rank < 8){
            const int target_square = target_rank * 8 + target_file;
            const auto target_mask = std::uint64_t{1} << target_square; 
            moves |= target_mask;

            if ((occupied & target_mask) != 0) {
                break;
            }
            target_file += jump.file;
            target_rank += jump.rank;
        }
    }
    return moves;
}

std::uint64_t queen_moves(int file, int rank, std::uint64_t occupied) {
    if (file < 0 || file >=8 || rank < 0 || rank >= 8) {
        return 0;
    }
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
        { 1,  1}, {-1,  1}, { 1, -1}, {-1, -1},
        { 1,  0}, {-1,  0}, { 0,  1}, { 0, -1}
    };

    std::uint64_t moves = 0;
    for (const Offset& jump : jumps){
        int target_file = file + jump.file;
        int target_rank = rank + jump.rank;

        while (target_file >= 0 && target_file < 8 && target_rank >= 0 && target_rank < 8){
            const int target_square = target_rank * 8 + target_file;
            const auto target_mask = std::uint64_t{1} << target_square;
            moves |= target_mask;

            if ((occupied & target_mask) != 0) {
                break;
            }

            target_file += jump.file;
            target_rank += jump.rank;
        }
    }
    return moves;
}

std::uint64_t king_moves(int file, int rank) {
    if (file < 0 || file >=8 || rank < 0 || rank >= 8) {
        return 0;
    }
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
        { 1,  1}, {-1,  1}, { 1, -1}, {-1, -1},
        { 1,  0}, {-1,  0}, { 0,  1}, { 0, -1}
    };

    std::uint64_t moves = 0;
    for (const Offset& jump : jumps){
        const int target_file = file + jump.file;
        const int target_rank = rank + jump.rank;
        if (target_file >= 0 && target_file < 8 && target_rank >= 0 && target_rank < 8){
            const int target_square = target_rank * 8 + target_file;
            moves |= std::uint64_t{1} << target_square;
        }
    }
    return moves;
}
