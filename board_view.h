#pragma once

#include <cstdint>
#include <windows.h>
#include <gdiplus.h>
#include "positions.h"
#include <windowsx.h>
#include "moves.h"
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
    std::uint64_t targets = 0;
    std::uint64_t source_square = 0;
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
    HFONT pieces = CreateFontW(-tile * 4 / 5, 0, 0, 0, FW_NORMAL, FALSE, FALSE,
        FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI Symbol");
    const auto previous_font = SelectObject(canvas, pieces);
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
            }

            if (piece_image != nullptr) {
                Gdiplus::Graphics graphics(canvas);
                graphics.DrawImage(piece_image, x, y, tile, tile);
            }

            if ((state.targets & mask) != 0) {
            Gdiplus::Graphics graphics(canvas);
            graphics.SetSmoothingMode(Gdiplus::SmoothingModeAntiAlias);

            if (white || black) {
                const int inset = tile / 10;
                const int diameter = tile - 2 * inset - 1;
                if (diameter > 0) {
                    Gdiplus::Pen ring(Gdiplus::Color(220, 40, 100, 65), 3.0f);
                    graphics.DrawEllipse(&ring, x + inset, y + inset, diameter, diameter);
                }
            } else {
                const int radius = tile / 9 + 1;
                const int center_x = x + tile / 2;
                const int center_y = y + tile / 2;
                Gdiplus::SolidBrush dot(Gdiplus::Color(180, 40, 100, 65));
                graphics.FillEllipse(&dot, center_x - radius, center_y - radius,
                                    2 * radius, 2 * radius);
            }
        }
        }
    }

    SelectObject(canvas, previous_font);
    DeleteObject(pieces);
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
    case WM_LBUTTONDOWN: {
        RECT bounds{};
        GetClientRect(window, &bounds);

        constexpr int margin = 16;
        const int available = bounds.right < bounds.bottom
            ? bounds.right
            : bounds.bottom;
        const int tile = (available - 2 * margin) / 8;
        if (tile < 1){
            return 0;
        }
        const int board_size = 8 * tile;
        const int left = (bounds.right - board_size) / 2;
        const int top = (bounds.bottom - board_size) / 2;
        
        const int board_x = GET_X_LPARAM(lparam) - left;
        const int board_y = GET_Y_LPARAM(lparam) - top;
        if (board_x < 0 || board_x >= board_size ||
            board_y < 0 || board_y >= board_size) {
                return 0;
            }
        
        const int file = board_x / tile;
        const int rank = 7 - (board_y / tile);

        auto* state = reinterpret_cast<ViewState*>(
            GetWindowLongPtrW(window, GWLP_USERDATA));
        
        if (state == nullptr){
            return 0;
        }
        const auto mask = std::uint64_t{1} << (rank * 8 + file);
        auto& position = state->position;
        const auto occupied = position.white | position.black;

        std::uint64_t* const white_pieces[] = {
            &position.white_pawns, &position.white_knights, &position.white_bishops,
            &position.white_rooks, &position.white_queen, &position.white_king
        };
        std::uint64_t* const black_pieces[] = {
            &position.black_pawns, &position.black_knights, &position.black_bishops,
            &position.black_rooks, &position.black_queen, &position.black_king
        };

        const auto source = state->source_square;
        if (source != 0 && (state->targets & mask) != 0) {
            const bool moving_white = (position.white & source) != 0;
            const auto friendly = moving_white ? position.white : position.black;
            const auto enemy_king = moving_white ? position.black_king : position.white_king;
            auto* const* friendly_pieces = moving_white ? white_pieces : black_pieces;
            auto* const* enemy_pieces = moving_white ? black_pieces : white_pieces;

            if (((friendly | enemy_king) & mask) == 0) {
                std::uint64_t* moving_piece = nullptr;
                for (int i = 0; i < 6; ++i) {
                    if ((*friendly_pieces[i] & source) != 0) {
                        moving_piece = friendly_pieces[i];
                        break;
                    }
                }

                if (moving_piece != nullptr) {
                    for (int i = 0; i < 6; ++i) {
                        if ((*enemy_pieces[i] & mask) != 0) {
                            *enemy_pieces[i] &= ~mask;
                            break;
                        }
                    }

                    *moving_piece = (*moving_piece & ~source) | mask;

                    position.white = 0;
                    for (const auto* pieces : white_pieces) {
                        position.white |= *pieces;
                    }

                    position.black = 0;
                    for (const auto* pieces : black_pieces) {
                        position.black |= *pieces;
                    }
                    
                    position.white_to_move = !position.white_to_move;

                    state->source_square = 0;
                    state->targets = 0;
                    InvalidateRect(window, nullptr, FALSE);
                    return 0;
                }
            }
        }
        state->source_square = 0;
        state->targets = 0;

        const auto side_to_move = position.white_to_move ? position.white : position.black;
        if ((side_to_move & mask) != 0) {
            const bool selected_white = (position.white & mask) != 0;
            const auto friendly = selected_white ? position.white : position.black;
            const auto enemy = selected_white ? position.black : position.white;
            const auto enemy_king = selected_white ? position.black_king : position.white_king;

            std::uint64_t targets = 0;

            if (((position.white_pawns | position.black_pawns) & mask) != 0) {
                targets = selected_white
                    ? white_pawn_moves(file, rank, occupied, enemy)
                    : black_pawn_moves(file, rank, occupied, enemy);
            } else if (((position.white_knights | position.black_knights) & mask) != 0) {
                targets = knight_moves(file, rank);
            } else if (((position.white_bishops | position.black_bishops) & mask) != 0) {
                targets = bishop_moves(file, rank, occupied);
            } else if (((position.white_rooks | position.black_rooks) & mask) != 0) {
                targets = rook_moves(file, rank, occupied);
            } else if (((position.white_queen | position.black_queen) & mask) != 0) {
                targets = queen_moves(file, rank, occupied);
            } else if (((position.white_king | position.black_king) & mask) != 0) {
                targets = king_moves(file, rank);
            }

            state->source_square = mask;
            state->targets = targets & ~(friendly | enemy_king);
        }

        InvalidateRect(window, nullptr, FALSE);
        const wchar_t square_name[] = {
            static_cast<wchar_t>(L'a' + file),
            static_cast<wchar_t>(L'1' + rank),
            L'\0'
        };

        SetWindowTextW(window, square_name);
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
