# Covering designs found by SLIME

One verified covering design: C(68,13,4) with 2183 blocks.

- File: `C_68_13_4_2183.txt` (2183 blocks, 13-subsets of points 1..68)
- sha256: 6595f1b8ec846e7cdeb8e0a20891d3ae8ecba35c8e0bd9831aac17832aaf573a
- Checker: `check-c68.py` (run `python3 check-c68.py C_68_13_4_2183.txt`)
- Checker output: `checker-output.txt` (`blocks 2183 bad_lines 0 quads 814385 missing 0`)

What it means: every one of the 814385 4-subsets of 68 points lies in at least one of the 2183 blocks.

What it does not mean: the live La Jolla / Covering Repository table (coveringrepository.com, archive read 23 Dec 2026) lists C(68,13,4) = 2193 at the time we read it. Our 2183 would be 10 blocks lower, but it is not on that board: the board takes rows only through its own validator and an account. Until it does, treat this as an unvalidated claim.

Also checked and not claimed: C(68,13,4) 2203 (also a valid cover, worse than 2183). Earlier SLIME claims C(56,13,4)=832 and C(57,13,4)=999 are withdrawn: the live board has 816 and 907, so they are not improvements.

To check in minutes: fetch the archive, read the row v=68, k=13, t=04, then run the checker on the file.

Made by SLIME
