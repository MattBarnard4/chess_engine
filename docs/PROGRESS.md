# Chess engine progress

Workspace inspected on 13 December 2026 (Sydney). Evidence (observed) before tracking setup: the folder was empty. There was no implementation or build to check.

| ID | Milestone | Status |
| --- | --- | --- |
| C01 | Board representation | In progress |
| C02 | Position state and FEN | Planned |
| C03 | Move generation | In progress |
| C04 | State changes | Planned |
| C05 | Legal chess | Planned |
| C06 | Perft validation | Planned |
| C07 | First playing engine | Planned |
| C08 | Search improvements | Planned |
| C09 | Playable interface | Planned |
| C10 | Stronger search | Planned |
| C11 | Performance experiments | Planned |
| C12 | Optional advanced work | Planned |

## C01

- Observed in discussion: Matt chose a1 at index 0, increasing toward h1, then continuing with rank 2. Matt explained that h1 has no square to its right.
- Observed in discussion: Matt corrected c3 to index 18 and chose to explore 64-bit bitboards.
- Observed: Matt implemented the starting white-knight bitboard in board.cpp. The existing executable printed 66 (bits 1 and 6) and exited with code 0.
- Observed: the existing executable printed the expected h8 value (9223372036854775808) immediately after 66 and exited with code 0.
- Observed: the g1 occupancy check printed 64. The a1 check printed 0 with an all-zero mask, which cannot check a specific square.
- Observed: Matt corrected the a1 mask to select bit 0. The executable returned 0 for empty a1.
- Observed: Matt combined the a1 mask with the white-knight board and printed 67. The expression was printed directly, so the occupied a1 AND check remains pending.
- Observed: the tutor added a first-rank example and verified that the program prints .N....N. after a build with MSVC.
- Observed: Matt extended the display to eight ranks. A fresh MSVC build printed seven empty rows and .N....N. at the bottom.
- Observed: the tutor added b8 on a separate black-knight bitboard and verified the eight-row display after rebuilding.
- Observed: the tutor added and built a Win32 visual board that uses the existing knight bitboards and target markers.
- Next task: add a coordinate label to the visual board.

## C03

- Observed: the tutor added geometric knight attacks with file and rank bounds checks; the built program displayed a3, c3 and d2 from b1.
- Observed in source: Matt corrected the d2 left shift and inverted friendly occupancy before AND.

## Concepts

| Area | Concept | Stage |
| --- | --- | --- |
| C++ | Zero-based indexing in a one-dimensional array | Practising |
| Chess programming | Mapping files and ranks to square indices | Practising |
| C++ | Unsigned 64-bit integers, shifts and OR | Demonstrated |
| Chess programming | Piece bitboards | Practising |
| Chess programming | Geometric attacks and friendly occupancy | Introduced |
