# Review notes

## C01 — a1 occupancy check uses an empty mask

- Fixed in board.cpp: Matt changed the a1 mask from zero to one, selecting bit 0.
- Expected for a mask selecting bit 0: zero on the starting white-knight board and one after a knight is added at a1.
- Observed: the existing executable returned 64 for g1 and 0 for a1. After the fix, the executable still returned 0 for empty a1. The occupied a1 check is pending.

## C03 — Friendly destination filter

- Both operators are fixed in source. Expected display with a simulated friendly piece on d2: attacks on a3 and c3 only.
- The d2 mask uses less-than instead of left shift, setting bit 0 rather than bit 11. The filter also intersects with friendly squares directly, which keeps friendly destinations. Verify the fix against the expected two stars.
