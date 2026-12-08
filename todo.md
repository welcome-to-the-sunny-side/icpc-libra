# todo (rebuild branch)

## misc section (written last)
- hashing: val * P^(id) for sequences; cnt * P^(val) for multisets; sets: that, or XOR of random u64s.
  mod 2^61 - 1 with a random base, NEVER natural overflow mod 2^64 (known anti-hash input)
- flows with lower bounds (construction is in the algo repo, notebook.md)
- min vertex cover / max independent set from a matching (now only a comment in bipartite.cpp, which refers to the local dinic object `f`)
- old Extra items to re-decide: bitset API, submask loops, SOS, int128 IO, bellman-ford, floyd, ternary search, primes, sqrt-groups bitset knapsack, monge note
- dropped from old Extra because they are code now: 2-sat prose, euler path prose
- everything queued in the algo repo's notebook.md (identities, powl / input timings, a + b + c <= N, monge, debug build line, ...)
- items from the sheet that the user has in mind

## sections still to do
- data structures
- numeric / number theory
- dp (cht, li chao?)
- template, stress-test script

## decisions to revisit
- hungarian: left out for now (mcmf covers assignment up to n ~ a few hundred)
- dominator tree: left out for Chennai, add back for WF
- aho-corasick / trie: left out for Chennai. The user's hand-rolled dp state (bad string id, matched length) with a table [id][len][c] IS the aho-corasick automaton; a template would merge shared prefixes, build the table by bfs over failure links, and propagate 'bad' along failure links (a pattern that is a suffix of the state). Reconsider for WF.
- linear (schieber-vishkin) lca: left out; lca comes from hld_chan, write the sparse table one if O(1) is needed

## testing pass
- binary_trie: proper stress (only a small multiset comparison done so far), B = 64 edge cases
 (only after content and style are final)
- stress test every file against a brute force
- time: hld lca vs sparse table lca; dinic matching vs the old bipartite_chan; this sa-is vs the 263-line one in ~/Sport/libra
- whld_chan against the real segment tree
- build with -D_GLIBCXX_DEBUG -fsanitize=address,undefined

## logistics
- ask the organisers whether a monospace font is allowed for code (rule says Times New Roman 12)
- which C++ standard do the Chennai machines compile with?
- pdf build: <= 25 single-sided A4 pages, margins >= 2.54 cm, page number top right, university + team name top left
- merge rebuild into main
- ~/Sport/libra/string/suffix_tree.cpp still has the wrong property 3 in its comment (ids are NOT bottom-up; fixed here)
- ~/Sport/libra: centroid fix applied (uncommitted); regenerate the vscode snippets, they still have the old code

## data structures (in progress)
- copied unchanged from ~/Sport/libra, style/comment pass still owed: fenwick_tree, krt, offline_deletion, hash_map, segtree (monoid, monoid_tag)
- done: ordered multiset erase note; lazy segtree max_right (only max_right for now, no min_left); disjoint sparse only, query now inclusive [l, r], bit_width -> __builtin_clz
- block decomposition: cut (helpers only; process() was C++20)
- on hold, to build/decide together after the rest of this section: treap (general; should also cover what dynamic_array.cpp did), LCT, persistent segtrees (simple 145 lines, lazy 191 in ~/Sport/libra), Li Chao tree (never used by the user; CHT used in its place)
- added, copied unchanged, style/comment pass owed: dsu, mo
- cut: cartesian tree, monoid stack/queue/deque, recursive simple segtree, fast segtrees, bitset, dynamic_array
- testing: stress max_right and disjoint sparse properly (one small check each so far)
- fixed here, NOT in ~/Sport/libra: offline_deletion put() recursed into put instead of rec (did not compile once used); mo process() and krt constructor took `auto` parameters (C++20), now templates
- offline deletion: outline only by the user's decision (stays 1-indexed, comment added); no rollback dsu
- data structures section closed for now (user, 12-08): treap, LCT, persistent segtrees (and Li Chao) to be handled later

## numeric (in progress)
- done (new): crt + ext_gcd, sieve (lp, primes, phi, mu, factorize), ntt (self contained, no mod int)
- xor_basis: rewritten as a reduced basis (84 lines, same interface minus pcnt); the user's original is in commit 5c78979 if they prefer it
- ntt: templated on <mod, g>; exact_multiply_chan (two primes, coefficients < ~1.0028e18) added
- dropped: mod_int, dynamic_mod_int, mod_int_multi, combinatorics, fft (doubles)
- misc: one line on modular inverse (fermat, ext gcd) and mod exp; factorial / inverse factorial precompute (note ~/Sport/libra combinatorics.cpp sizes its vectors n but writes index n)
- poly_arbitrary (3-prime ntt): the user doubts it for regionals; decide, revisit for WF
- gaussian elimination, linear diophantine: the user is looking into them
- to raise: miller-rabin + pollard rho, floor sum, discrete log
- testing: stress crt (big moduli, overflow limits), sieve, ntt at full size and time it

## pdf build
- `python3 pdf/build.py [--compact]` -> pdf/out/ (xelatex, TeX Gyre TermesX 12 pt like the old trd.pdf, 2.54 cm margins, two columns)
- preliminary (12-08, 32 files, 2032 lines): plain = 22 pages, compact (clang-format, 2-space, attached braces) = 18 pages
- fill in UNIVERSITY / TEAM in pdf/build.py
- highlighting: pygments with pdf/nbstyle.py (colours as in the old notebook), numbered headings, column rule, "Page x of N"; with these: plain 23 pages, compact 19
- still loose: header comments keep their 4-space indent and wrap in compact mode; long signatures wrap

## style rules (the user's)
- never `long long`: use int64_t / uint64_t (int64_t(1) * x, not 1LL * x)
- cut 12-08: offline deletion, krt

## essentials list (the user, 12-08)
- misc (most important), stress script (done: misc/checker.sh), cht (done: dp/cht.cpp, 64 lines, exact, replaces the 129-line double-based one)
- treap and/or lct: undecided which
- persistent segtree: prose note in misc only, no template
- number theory: which parts matter most, undecided (candidates: gaussian elimination, miller-rabin + pollard rho, floor sum; prose only for discrete log, linear diophantine)
- done 12-08: data/treap.cpp (implicit, info/tag as segtree_chan, 162 lines), numeric/factorize.cpp (miller rabin + rho), numeric/gauss.cpp (mod prime), numeric/floor_sum.cpp
- treap: ragg cut (the user, 12-08); reverse needs a commutative unite, noted in its header
- lct: only if pages remain after misc, else WF notebook
- testing: treap at scale + timing, factorize on many random 62-bit numbers, gauss with large prime mod
- header comments are for blackbox use: no inline step comments in code, no linear algebra jargon (the user, 12-08)
- done 12-08: misc/template.cpp (bits/stdc++.h in place of the 33 single includes, debug macro simplified since dbg.h is not at the venue), geometry/geometry.cpp (integer only: point, cross, hull, area2, segment intersection, point in polygon, polar sort)
- geometry not covered: anything with doubles (circles, line intersection points, distances, rotating calipers, half-plane intersection); decide if any of it is wanted
- cut 12-08: dsu (its dependants offline deletion and krt were already cut); compact build 22 pages

## state at the end of 12-08 (read this first in a new session)
- branch `teamu` (was `rebuild`) is now the default branch; the old library is on `whitepilled-again` (was `main`). Compact build = 25 pages (22 code + 3 misc), last page has room.
- stress pass done (six groups, every template against a brute force); five bugs fixed (euler directed, crt overflow, ntt size 1, trie count_less k >= 2^B, floor_sum overflow), comments corrected.
- misc lives in `misc/zmisc.tex` (typeset prose, NOT a code file): `\m{label}` item, `\f` fact on its own line, `\g` sub fact, `\c{}` inline code. Included last by pdf/build.py.
- misc rules from the user: one fact per line; say what things mean (which end is the msb, define phi and mu, define M before using |M|); no semicolons in prose; steps in terms of the notebook's own templates (dinic_chan calls), not abstract constructions; no template internals without context; propose wording before editing reviewed items.
- cut from misc by the user: aliens trick, insert-only structure, primes list, all-inverses and factorial lines, __builtin_parityll, int128 io code, debug build line, stack limit line.
- not in misc, undecided: sum d3 = n H^2 (needs a precise statement), hungarian notes, the unconfirmed 'Proposed by Claude' items in the algo repo's notebook.md (fast reader among them), second tier counting items (alternating sums, bounded stars and bars, legendre, matrix tree, LGV, coupon collector, chicken mcnugget).
- to build anywhere: needs xelatex, the TeX Gyre TermesX fonts (newtx) and TeX Gyre Termes Math, fvextra, unicode-math, python3 pygments, clang-format. `python3 pdf/build.py --compact` -> pdf/out/notebook_compact.pdf. Only the compact build fits in 25 pages.
- sections print in alphabetical order of title; header reads "IIIT Bangalore -- teamu".
- left to do: print in Chennai before the contest on 12-11 (organisers: bring the printout, no printing on site).
