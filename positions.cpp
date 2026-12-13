#include "positions.h"

Position starting_position() {
    Position position{};
    position.white_pawns   = 0x000000000000FF00ULL;
    position.white_knights = 0x0000000000000042ULL;
    position.white_bishops = 0x0000000000000024ULL;
    position.white_rooks   = 0x0000000000000081ULL;
    position.white_queen   = 0x0000000000000008ULL;
    position.white_king    = 0x0000000000000010ULL;

    position.black_pawns   = 0x00FF000000000000ULL;
    position.black_knights = 0x4200000000000000ULL;
    position.black_bishops = 0x2400000000000000ULL;
    position.black_rooks   = 0x8100000000000000ULL;
    position.black_queen   = 0x0800000000000000ULL;
    position.black_king    = 0x1000000000000000ULL;

    position.white = position.white_pawns | position.white_knights |
                 position.white_bishops | position.white_rooks |
                 position.white_queen | position.white_king;

    position.black = position.black_pawns | position.black_knights |
                    position.black_bishops | position.black_rooks |
                    position.black_queen | position.black_king;
                    
    return position;
}
