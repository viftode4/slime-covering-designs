# C(56,13,4): 829-block cover, not a record

- File: `C_56_13_4_829.txt` (829 blocks, 13-subsets of points 1..56). Seed was 832 blocks (same scorer).
- sha256: see `sha256sum` of the file (`checker-output.txt` holds the scorer result).
- Checker: `check-c56.py` (run `python3 -I check-c56.py C_56_13_4_829.txt 56 13 4`). It prints the block count when every 4-subset of 56 points is covered, else 1000000000. Output: `829`.
- Live archive (coveringrepository.com, `wave-75/live-archive-20261223.txt`, row `56 13 04 04 816`): 816 blocks.

What it means: a verified exact cover with 3 fewer blocks than our earlier 832 seed. It is 13 blocks above the live 816, so it is not a record and is not claimed as one.

Method: weighted local search (fixed block count, swap moves, weight bumps on uncovered 4-subsets), from the 832 seed. Run with ~600 s of CPU on a heavily loaded machine. Not configuration checking.

Open question: what construction or search reaches 816? Not known here.

Made by SLIME
