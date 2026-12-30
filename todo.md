# todo (team "teamu", branch `teamu`)

The old library is on branch `whitepilled-again`. `notebook.pdf` at the root is the canonical printable notebook (25 pages). The build never touches it: it writes to `pdf/out/` (gitignored). Copy a build over `notebook.pdf` and commit only when a version is final, so the history does not fill up with pdfs.

## left to do
- print `notebook.pdf` in Chennai before the contest on 12-11 (bring the printout, no printing on site)
- any wording changes to `misc/zmisc.tex` after the user's review, then rebuild and, once final, `cp pdf/out/notebook_compact.pdf notebook.pdf` and commit
- ask the organisers whether the Times-only font rule is checked (the code is set in Times too, so we comply either way)

## build
- `python3 pdf/build.py --compact` writes `pdf/out/notebook_compact.pdf`
- needs: xelatex, the TeX Gyre TermesX fonts (newtx) and TeX Gyre Termes Math, fvextra, unicode-math, python3 pygments, clang-format
- use the compact build (clang-format at build time: 2-space indent, attached braces), the plain build is longer
- format rules (Amritapuri 2026): at most 25 single-sided A4 pages, margins >= 2.5 cm, at most 2 columns, Times New Roman 12, code may be monospace but must stay 12 pt, no screenshots or images
- code font: Times too, `ColumnLimit` 52 in pdf/compact.clang-format. Inconsolata (36 characters per column) was 32 pages
- currently 25 pages, header inside the margins (12-29)
- sections print in alphabetical order of title; `zmisc` is always last; titles come from file names (overrides in `TITLES` in pdf/build.py)
- the last page is nearly full; anything added must be matched by a cut

## misc section (`misc/zmisc.tex`)
- typeset prose, not a code file: `\m{label}` starts an item, `\f` a fact on its own line, `\g` a sub fact, `\c{}` inline code
- rules from the user:
  - one fact per line
  - define every symbol and say what things mean (which end is the msb, what phi and mu are, define M before using |M|)
  - no semicolons in prose
  - steps in terms of the notebook's own templates (e.g. `dinic_chan` calls), no template internals without context
  - propose wording before editing an item the user has reviewed
  - never drop or shorten agreed content silently
- cut by the user: aliens trick, insert-only structure, primes list, all-inverses and factorial lines, `__builtin_parityll`, int128 i/o code, debug build line, stack limit line
- undecided, not in:
  - sum d3 = n H^2 (needs a precise statement first)
  - hungarian notes (no template)
  - the unconfirmed 'Proposed by Claude' items in the algo repo's notebook.md (a fast getchar reader among them)
  - more counting: alternating binomial sums, stars and bars with upper bounds, legendre, matrix tree, LGV, coupon collector, chicken mcnugget
  - min cost flow with demands: tested variants exist (any value: t -> s edge; exactly F: s' -> s and t -> t' with cap F), only "handle mcmf similarly" is printed

## style rules (the user's)
- never `long long`: `int64_t` / `uint64_t` (`int64_t(1) * x`, not `1LL * x`)
- `_chan` names, Allman braces, 4 spaces, `and` / `or`, `i ++`, header comment with tc / mc / info, `*` bullets
- header comments are for blackbox use: no inline step comments, no linear algebra jargon
- C++17 only
- do not edit a file the user has reviewed without showing the change first

## testing (done 12-08)
- every template stress-tested against a brute force with `-D_GLIBCXX_DEBUG -fsanitize=undefined` (ASan does not run on the user's machine)
- fixed: euler (directed imbalance beyond 1), crt (overflow for moduli > 2^62), ntt (two length-1 inputs), binary trie `count_less` (k >= 2^B), floor_sum (overflow for n > 3e9)
- timings worth remembering:
  - `whld` with the segment tree: 2e5 path updates + 2e5 path queries about 1.1 s at n = 2e5
  - hld lca is about 10x slower than a sparse table lca (0.34 s per 1e6 queries at n = 1e6)
  - binary trie with B = 60: 659 MB for 1e6 inserts (168 MB at B = 30)
  - suffix tree: 183 MB at n = 1e6
  - assignment with `mcmf_chan`: n = 500 in 0.45 s, n = 1000 in 11 s
  - dinic: 2.9 s on a deep layered graph with 5e5 edges
- recursion depth: connectivity, scc, hld and centroid recurse per node (fine on judges with a large stack)

## not in the notebook, to reconsider for WF
- link cut tree, Li Chao tree, persistent segment tree code (prose only now)
- hungarian (mcmf covers assignment up to n ~ 500), dominator tree, aho-corasick
- 3-prime ntt / arbitrary modulus multiply, fft with doubles
- geometry with doubles (circles, line intersection points, half-plane intersection, rotating calipers)
- xor / and / or convolution
- dsu, krt, offline deletion, block decomposition, cartesian tree, monoid stack / queue / deque, mod int classes (all cut for space, typed from memory)
- O(1) lca (lca comes from `hld_chan`)
- factorize (miller rabin + pollard rho), cut 12-29 for space
- SA-IS, replaced 12-29 by prefix doubling (0.33 s at n = 1e6 in the worst case tried)
- online subset sum with point updates (set f[x] = 1 between items), codeforces.com/blog/entry/160444: guard a = 0; for plain subset sum the current template is faster and shorter

## elsewhere
- `~/Sport/libra` (the user's own library) still has: the wrong property 3 in the suffix_tree comment, combinatorics writing one past its vectors, the centroid fix uncommitted, vscode snippets with the old code
