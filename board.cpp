#include <cstdint>
#include "moves.cpp"
#include "board_view.h"


int main() {
    const std::uint64_t b1 = std::uint64_t{1} << 1;
    const std::uint64_t g1 = std::uint64_t{1} << 6;
    const std::uint64_t b8 = std::uint64_t{1} << 57;
    const std::uint64_t white_knights = b1 | g1;
    const std::uint64_t attacks_from_b1 = knight_moves(1, 0);


    const std::uint64_t d2_mask = std::uint64_t{1} << 11;
    const std::uint64_t friendly = white_knights | d2_mask;
    const std::uint64_t destinations = 0;


    Gdiplus::GdiplusStartupInput startup;
    ULONG_PTR token = 0;
    if (Gdiplus::GdiplusStartup(&token, &startup, nullptr) != Gdiplus::Ok) {
        return 1;
    }

    bool shown = false;
    {
        Gdiplus::Image black_knight(L"assets/pieces/Chess_ndt45.png");
        Gdiplus::Image white_knight(L"assets/pieces/Chess_nlt45.png");
        if (black_knight.GetLastStatus() == Gdiplus::Ok) {
            shown = board_view::show({white_knights, b8, destinations, &black_knight, &white_knight});
        } else {
            MessageBoxW(nullptr, L"Could not load Chess_ndt45.png.",
                        L"Chess Engineering", MB_OK | MB_ICONERROR);
        }
    }
    Gdiplus::GdiplusShutdown(token);
    return shown ? 0 : 1;
}
