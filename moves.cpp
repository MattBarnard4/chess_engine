#include <cstdint>

std::uint64_t knight_moves(int file, int rank) {
    struct Offset {
        int file;
        int rank;
    };
    const Offset jumps[] = {
        {1, 2}, {2, 1}, {2, -1}, {1, -2},
        {-1, -2}, {-2, -1}, {-2, 1}, {-1, 2},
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

std::uint64_t pawn_moves(int file, int rank) {
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
        {0, 1}, {-1, 1}, {1, 1} 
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

std::uint64_t bishop_moves(int file, int rank) {
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
        { 1,  1}, {-1,  1}, { 1, -1}, {-1, -1}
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

std::uint64_t rook_moves(int file, int rank) {
    struct Offset {
        int file;
        int rank;
    };

    const Offset jumps[] = {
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

std::uint64_t queen_moves(int file, int rank) {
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

std::uint64_t king_moves(int file, int rank) {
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