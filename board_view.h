#pragma once

#include <cstdint>
#include <windows.h>
#include <gdiplus.h>
#include "positions.h"

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "gdiplus.lib")

namespace board_view {

struct PieceImages {
    Gdiplus::Image* black_pawn_image = nullptr;
    Gdiplus::Image* black_knight_image = nullptr;
    Gdiplus::Image* black_bishop_image = nullptr;
    Gdiplus::Image* black_rook_image = nullptr;
    Gdiplus::Image* black_queen_image = nullptr;
    Gdiplus::Image* black_king_image = nullptr;

    Gdiplus::Image* white_pawn_image = nullptr;
    Gdiplus::Image* white_knight_image = nullptr;
    Gdiplus::Image* white_bishop_image = nullptr;
    Gdiplus::Image* white_rook_image = nullptr;
    Gdiplus::Image* white_queen_image = nullptr;
    Gdiplus::Image* white_king_image = nullptr;
};

struct ViewState {
    Position position;
    PieceImages images;
    std::uint64_t targets;
};

inline void draw_board(HDC canvas, const RECT& window, const ViewState& state) {
    constexpr int margin = 16;
    const int available = window.right < window.bottom ? window.right : window.bottom;
    const int tile = (available - 2 * margin) / 8;
    if (tile < 1) {
        return;
    }

    const int left = (window.right - 8 * tile) / 2;
    const int top = (window.bottom - 8 * tile) / 2;
    HBRUSH light = CreateSolidBrush(RGB(240, 217, 181));
    HBRUSH dark = CreateSolidBrush(RGB(149, 107, 78));
    HBRUSH marker = CreateSolidBrush(RGB(51, 99, 78));
    HFONT pieces = CreateFontW(-tile * 4 / 5, 0, 0, 0, FW_NORMAL, FALSE, FALSE,
        FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI Symbol");
    const auto previous_font = SelectObject(canvas, pieces);
    const auto previous_brush = SelectObject(canvas, marker);
    const auto previous_pen = SelectObject(canvas, GetStockObject(NULL_PEN));
    SetBkMode(canvas, TRANSPARENT);

    for (int rank = 7; rank >= 0; --rank) {
        for (int file = 0; file < 8; ++file) {
            const int x = left + file * tile;
            const int y = top + (7 - rank) * tile;
            RECT square{x, y, x + tile, y + tile};
            FillRect(canvas, &square, (file + rank) % 2 == 0 ? dark : light);

            const auto mask = std::uint64_t{1} << (rank * 8 + file);
            const bool white = (state.position.white & mask) != 0;
            const bool black = (state.position.black & mask) != 0;
            Gdiplus::Image* piece_image = nullptr;

            if (black) {
                if ((state.position.black_pawns & mask) != 0) {
                    piece_image = state.images.black_pawn_image;
                } else if ((state.position.black_knights & mask) != 0) {
                    piece_image = state.images.black_knight_image;
                } else if ((state.position.black_bishops & mask) != 0) {
                    piece_image = state.images.black_bishop_image;
                } else if ((state.position.black_rooks & mask) != 0) {
                    piece_image = state.images.black_rook_image;
                } else if ((state.position.black_queen & mask) != 0) {
                    piece_image = state.images.black_queen_image;
                } else if ((state.position.black_king & mask) != 0) {
                    piece_image = state.images.black_king_image;
                }
            } else if (white) {
                if ((state.position.white_pawns & mask) != 0) {
                    piece_image = state.images.white_pawn_image;
                } else if ((state.position.white_knights & mask) != 0) {
                    piece_image = state.images.white_knight_image;
                } else if ((state.position.white_bishops & mask) != 0) {
                    piece_image = state.images.white_bishop_image;
                } else if ((state.position.white_rooks & mask) != 0) {
                    piece_image = state.images.white_rook_image;
                } else if ((state.position.white_queen & mask) != 0) {
                    piece_image = state.images.white_queen_image;
                } else if ((state.position.white_king & mask) != 0) {
                    piece_image = state.images.white_king_image;
                }
            } else if ((state.targets & mask) != 0) {
                const int center_x = x + tile / 2;
                const int center_y = y + tile / 2;
                const int radius = tile / 9 + 1;
                Ellipse(canvas, center_x - radius, center_y - radius,
                    center_x + radius, center_y + radius);
            }

            if (piece_image != nullptr) {
                Gdiplus::Graphics graphics(canvas);
                graphics.DrawImage(piece_image, x, y, tile, tile);
            }
        }
    }

    SelectObject(canvas, previous_pen);
    SelectObject(canvas, previous_brush);
    SelectObject(canvas, previous_font);
    DeleteObject(pieces);
    DeleteObject(marker);
    DeleteObject(dark);
    DeleteObject(light);
}

inline LRESULT CALLBACK window_proc(HWND window, UINT message, WPARAM wparam, LPARAM lparam) {
    switch (message) {
    case WM_NCCREATE: {
        const auto* creation = reinterpret_cast<const CREATESTRUCTW*>(lparam);
        SetWindowLongPtrW(window, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(creation->lpCreateParams));
        return TRUE;
    }
    case WM_PAINT: {
        PAINTSTRUCT paint{};
        RECT bounds{};
        GetClientRect(window, &bounds);
        const auto* state = reinterpret_cast<const ViewState*>(GetWindowLongPtrW(window, GWLP_USERDATA));
        HDC canvas = BeginPaint(window, &paint);
        draw_board(canvas, bounds, *state);
        EndPaint(window, &paint);
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    default:
        return DefWindowProcW(window, message, wparam, lparam);
    }
}

inline bool show(ViewState state) {
    const HINSTANCE instance = GetModuleHandleW(nullptr);
    const wchar_t class_name[] = L"ChessEngineeringBoard";
    WNDCLASSW window_class{};
    window_class.style = CS_HREDRAW | CS_VREDRAW;
    window_class.lpfnWndProc = window_proc;
    window_class.hInstance = instance;
    window_class.hbrBackground = GetSysColorBrush(COLOR_WINDOW);
    window_class.hCursor = LoadCursorW(nullptr, MAKEINTRESOURCEW(32512));
    window_class.lpszClassName = class_name;
    if (!RegisterClassW(&window_class)) {
        return false;
    }

    const HWND window = CreateWindowExW(0, class_name, L"Chess Engineering",
        WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT, 580, 600,
        nullptr, nullptr, instance, &state);
    if (!window) {
        return false;
    }
    ShowWindow(window, SW_SHOW);
    UpdateWindow(window);

    MSG message{};
    int result;
    while ((result = GetMessageW(&message, nullptr, 0, 0)) > 0) {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }
    return result == 0;
}

} // namespace board_view
