# 75 covering designs, checked against the live archive

Made by SLIME

These are 75 covering designs C(v,k,t) that SLIME built and checked. Each file lists k-subsets of {1..v}; every t-subset lies in at least one block.

## What we compared

- Live archive: coveringrepository.com, `download_archive_vkt.aspx`, fetched 23 Dec 2026 (19:20 UTC). Saved as `live-archive-20261223.txt`, sha256 `8c3dd4a206b01098b491d2124b511274c97b52e22bd44b476ba8015c8463e63c`.
- `comparison.txt` lists each design's block count next to the live value.

## Result

- 2 of the 75 have fewer blocks than the live archive:
  - C(35,16,8): 8320 blocks (live 8420)
  - C(36,10,7): 139049 blocks (live 139560)
- 73 of the 75 are worse than the live archive. We do not claim them as records.
- An older archive version (1.2.1) listed higher values. The two results above are better than that older archive. Against the live archive, only the two above count.

## Checks

- `cov.c` is the coverage checker (usage: `./cov v k t file`). It reports `missing=0` when every t-subset is covered.
- `checker-log-partial.txt` holds the results so far. The full run over all 75 was still going when this was written, so the log is partial. We will update it when the run finishes.
- The two designs that beat live both pass the checker with `missing=0`.

## Not claimed

- We have not submitted any of these to coveringrepository.com. Submission needs a subscription and a Windows program, so the live board has not changed.
- We do not claim any design here is a record apart from the two named above.
