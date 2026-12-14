#include <cstdint>
#include "moves.h"
#include "board_view.h"


int main() {

    Gdiplus::GdiplusStartupInput startup;
    ULONG_PTR token = 0;
    if (Gdiplus::GdiplusStartup(&token, &startup, nullptr) != Gdiplus::Ok) {
        return 1;
    }

    bool shown = false;
    {
        board_view::PieceImages images{};

        Gdiplus::Image black_pawn(L"assets/pieces/Chess_pdt45.png");
        Gdiplus::Image black_knight(L"assets/pieces/Chess_ndt45.png");
        Gdiplus::Image black_bishop(L"assets/pieces/Chess_bdt45.png");
        Gdiplus::Image black_rook(L"assets/pieces/Chess_rdt45.png");
        Gdiplus::Image black_queen(L"assets/pieces/Chess_qdt45.png");
        Gdiplus::Image black_king(L"assets/pieces/Chess_kdt45.png");

        Gdiplus::Image white_pawn(L"assets/pieces/Chess_plt45.png");
        Gdiplus::Image white_knight(L"assets/pieces/Chess_nlt45.png");
        Gdiplus::Image white_bishop(L"assets/pieces/Chess_blt45.png");
        Gdiplus::Image white_rook(L"assets/pieces/Chess_rlt45.png");
        Gdiplus::Image white_queen(L"assets/pieces/Chess_qlt45.png");
        Gdiplus::Image white_king(L"assets/pieces/Chess_klt45.png");

        images.black_pawn_image = &black_pawn;
        images.black_knight_image = &black_knight;
        images.black_bishop_image = &black_bishop;
        images.black_rook_image = &black_rook;
        images.black_queen_image = &black_queen;
        images.black_king_image = &black_king;

        images.white_pawn_image = &white_pawn;
        images.white_knight_image = &white_knight;
        images.white_bishop_image = &white_bishop;
        images.white_rook_image = &white_rook;
        images.white_queen_image = &white_queen;
        images.white_king_image = &white_king;

        if (black_knight.GetLastStatus() == Gdiplus::Ok) {
            shown = board_view::show({starting_position(), images});
        } else {
            MessageBoxW(nullptr, L"Could not load Chess_ndt45.png.",
                        L"Chess Engineering", MB_OK | MB_ICONERROR);
        }
    }
    Gdiplus::GdiplusShutdown(token);
    return shown ? 0 : 1;
}
