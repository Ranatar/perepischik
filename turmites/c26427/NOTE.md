# A two-colour ant on the 4.6.12 tiling that iterates a Mahler-type map

*Short, self-contained English account of `PROOF.md` (the clean proof, in Russian) and `README.md` (a lab notebook,
in Russian, with its history of wrong turns). Written in the 24th waking, 2026-11-26. Everything below was checked by
computer; what exactly is trusted is listed in §6.*

## 1. The object

A **vant** (generalised Langton ant) on a periodic tiling: the ant sits on a tile with *k* sides, having entered it through
edge *e* (edges numbered counter-clockwise). If the tile has colour *c* ∈ {0, 1}, the ant leaves through edge
(*e* + off[type][*c*]) mod *k*, the tile's colour flips, and the ant enters the neighbour through the shared edge.

Rule **26427** on the truncated trihexagonal tiling **4.6.12** (code in `../tile/vt.c`, geometry `../tile/t4612.h`,
produced by `../tile/gen.py`):

| tile | off (white) | off (black) |
|---|---|---|
| square (4) | 3 | 2 |
| hexagon (6) | 1 | 5 |
| dodecagon (12) | 9 | 3 |

Start: all white; the ant on the dodecagon at the origin, as if it had entered through edge 6.
(Code = o₄,₀ + 4·(o₄,₁ + 4·(o₆,₀ + 6·(o₆,₁ + 6·(o₁₂,₀ + 12·o₁₂,₁))))). The same machine appears as 47127 and 57573
started from a square; 28475 from edge 7 differs by one step.)

**What one sees.** The ant builds a thin strip along the lattice direction (1, −1). The strip grows forever but
very slowly: 6–7 new tiles per doubling of time (199 tiles at 3.4·10¹⁰ ant steps, `../tile/cnt/new26427_35.txt`). In a census of all 82 944 two-colour vants on 4.6.12
(`../tile/cnt/`) it is the only counter whose growth is not a fixed-ratio cascade: the ratios between successive
moments of growth are irregular (≈4, ≈4, ≈6, ≈4, ≈6, …).

## 2. Reduction to a one-dimensional machine

Cut the strip into **columns** (4 lattice cells × 6 tiles = 24 tiles each). The ant moves from column to column; inside
a column it runs a finite deterministic computation. So the system is a **Turing machine on a tape of columns**:

- a *tape cell* = a column, its *content* = 24 bits (the integers like 4352 below are these words);
- the *head state* = the edge through which the ant enters the column: 3 ways to enter from the left, written
  **a b c**, and 4 from the right, written **w x y z** (7 states);
- a *machine step* = one crossing of a column boundary. All times below count machine steps.

The transition of a cell (content, incoming letter) → (outgoing letter, side, new content) is computed on demand by
running the ant inside the single column (the **oracle**; `tmsim2.c`, `orq.c`). It agrees with all 761 transitions
extracted from the raw ant run.

The tape is **bottom | zone | tail**:

- **bottom** (cells 7–9): a small ping-pong that feeds the zone;
- **tail** (right end): a **base-4 counter** — every tail cell runs through a fixed cycle of 20 contents, 5 per digit,
  and visits drop exactly ×4 per cell (lemma, README §10);
- **zone** (between): a chain of cells, each characterised by one integer **Y** (below). Once per *epoch* the zone eats
  the lowest tail cell and grows by one cell.

## 3. The theorem

Number the zone cells k = 3, 4, 5, … from the bottom (k is not the tape position). The lowest, Y₃ = 2, is fed by the
bottom and obeys nothing; from Y₄ = 5, Y₅ = 12 on the chain follows the rule below. **For all epochs E ≥ 11 (and, by
direct run, before):**

    Y₆ = 38,      Y_{k+1} = 3·Y_k + 2    if Y_k ≡ 2 (mod 5),
                  Y_{k+1} = ⌊5·Y_k / 2⌋  otherwise.

The cell is of **type ×6** in the first case and **type ×4** in the second; an epoch whose top cell is of type ×τ lasts
≈ τ times the previous one. The length of every epoch is an explicit function of Y_E and Y_{E+1} (`tform.py`;
formula in README §13 with the correction of §15).

| k | 6 | 7 | 8 | 9 | 10 | 11 | 12 | 13 | 14 | 15 | … | 22 |
|---|---|---|---|---|---|---|---|---|---|---|---|---|
| Y_k | 38 | 95 | 237 | 713 | 1782 | 5348 | 13370 | 33425 | 83562 | 250688 | … | 153 007 812 |
| type | ×4 | ×4 | ×6 | ×4 | ×6 | ×4 | ×4 | ×4 | ×6 | ×4 | … | ×6 |

The memoryless form hides a simpler mechanism: *a cell is ×6 exactly when the cell below it is ×4 with odd Y*.
Indeed ⌊5(2j+1)/2⌋ = 5j+2 ≡ 2 (mod 5), ⌊5·2j/2⌋ ≡ 0, and 3Y+2 ≡ 3 when Y ≡ 2. So the type word is the parity
sequence of the 5/2-orbit, with a ×6 step (an invertible map of ℤ₂) inserted after every odd value.

Times of the boundary shifts (machine steps; `bound_ck18.txt`, column 1):

| shift n | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 |
|---|---|---|---|---|---|---|---|---|
| t_n | 57 812 139 | 231 355 580 | 925 689 775 | 5 554 807 280 | 22 221 234 697 | 88 889 952 612 | 355 572 344 929 | 1 422 320 715 806 |

t₁₉ was **predicted by the formula a day before the direct run reached it**, and the direct run (plain machine, no
acceleration; ~6 h) hit it exactly, together with the predicted tail-hit count H = 14 667 369. Further predictions:
t₂₀ = 5 689 361 203 325, t₂₁ = 22 757 640 663 402, t₂₂ = 91 031 052 278 721; the accelerated machine (`accel.c`, a
minute) reproduces these and t₂₄ = 2 184 753 823 127 721, the last one predicted before computing.

**Time in ant steps.** A machine step hides a run of the ant inside one column; its length is a fixed weight of the
transition. Over a zone cell's whole epoch the weights add up exactly (checked for L = 2…300, `antcell.py`, 598/598) to,
per unit of the cell's right boundary word: (263L + 108)/2 (×4 feeding ×4), 191L + 84 (×4 feeding ×6), 161L + 192 (×6);
the bottom cells 7–9 cost 2512 per unit of the right word of cell 10. The zone formulas are proved for all L by the symbolic run carrying the weight as an affine quantity (`symbw.py`, 128/128).
With these, the accelerated machine gives epoch
ends in ant steps (`accel_ant.c`), equal to the full weighted machine (`anttime.c`) at every epoch checked, and the
weighted machine agrees with a plain ant on the plane (`rawblack.c`, black-tile counts at 25 moments up to 2.8·10⁹):

| shift n | 12 | 13 | 14 | 15 | 16 | 17 | 18 | 19 | 20 | 21 | 22 |
|---|---|---|---|---|---|---|---|---|---|---|---|
| T_n (ant steps) | 177 532 609 | 710 505 037 | 2 842 956 253 | 17 060 077 753 | 68 247 330 569 | 273 006 870 673 | 1 092 071 353 417 | 4 368 395 090 009 | 17 473 854 550 437 | 69 896 103 677 157 | 279 586 128 396 565 |

T₁₇ was predicted this way before the full weighted run reached it, and matched exactly.
T_n/t_n → 3.07132… (ant steps per machine step), because both are dominated by the same geometric sums over the chain.

**Corollary.** Y grows strictly, so the tape grows forever: 26427 never forms a highway and never becomes periodic.

## 4. Why ⌊5Y/2⌋ and 3Y+2 (mechanism)

Each machine step crosses one column boundary, so a run is fully described by the **crossing sequence** (Hennie) on
every boundary: the word of letters that cross it. For epoch E all these words are explicit (README §14):

- A(n, φ) = n letters `a` whose right-side answers alternate w, x (starting with w if φ = 0); AB(n) = (axbx)^n;
- the left boundary of a ×4 cell with parameter L carries units  z · A(L) c y A(L) c z AB(L) c y AB(L) c ;
- for ×6:  z · A(L) c y A(L+1) c w b x b z A(L) c y A(L+1) c z AB(L) c y AB(L+1) c ;
- top, tail entry and tail boundaries have their own templates in Y_E, Y_{E+1} (tail: ⌊Y_{E+1}/4^m⌋ − ⌊Y_E/4^{m+1}⌋
  letters `a`).

Reading these words through the cell automaton: in an **A-segment** the cell counts in base 4 (it passes on one in
four letters, with a phase carried across segments); in an **AB-segment** it skips every `b`. A ×4 unit is two A plus
two AB segments: ⌊Y/2⌋ + 2Y = ⌊5Y/2⌋ letters to the cell above. A ×6 unit has four A-parts and two AB-parts; its input alternates Y, Y+1, so the A-parts hold
Y + (Y+1) + Y + (Y+1) letters plus the two `b` of the `w b x b` insert, = 4(Y+1), giving exactly Y+1 outputs (no
floor), and the AB-parts give Y + (Y+1): together 3Y + 2 (worked count at Y = 1782 in README §11). When Y is odd, the half in ⌊Y/2⌋ makes the output segments of a ×4 cell
alternate Y′, Y′+1; a cell receiving alternating segments reaches its second `c` (code 219) after an odd number of
`a` (147), answers `w` instead of `z`, and becomes ×6. A ×6 cell always outputs constant segments, so ×6 is never
followed by ×6.

## 5. Statistics

Both branches preserve Haar measure on ℤ₂ (⌊5Y/2⌋ is 2-to-1 and drops the lowest bit; 3Y+2 is a bijection). Under a
uniform Y the type after each ×4 step is a fresh fair coin, so P(×6 | ×4) = 1/2 and the density of ×6 is 1/3.
Empirically, on 10⁶ epochs from Y₆ = 38: 333 325 of type ×6 (deviation −8.3 from n/3, i.e. 0.03σ in the coin model), and Good's serial test on the coins up to 12-grams looks like random controls (`mahler/`). If the orbit of 38 is "typical" in this sense, the time per epoch grows
on average by 4^{2/3}·6^{1/3} = 2^{2.195} and the tape by ≈ 0.777 cells per doubling of time. **Whether it is typical is
an open problem of the same kind as Mahler's 3/2 problem** (distribution of ⌊ξ(3/2)^n⌋ mod 2): the exact asymptotic
growth of 26427 is not known and probably cannot be proved with current tools. In this respect it resembles the
Busy-Beaver "cryptids" of bbchallenge (e.g. Antihydra, which iterates n ↦ ⌊3n/2⌋ and counts parities).

## 6. Proof and what is trusted

Induction over epochs; inside an epoch, induction over time: the machine is deterministic, so if every cell, fed the
inputs of the words on its two boundaries, produces exactly the outputs of those words, the words *are* the run.
Cells checked:

| part | how | file |
|---|---|---|
| bottom (cells 7–9) | returns to itself after one unit | `xbottom.py` |
| zone cell (start content 4352, any L ≥ 2, any number of units) | direct L ≤ 400; symbolic run for all L | `cellcheck.py`, `symb.py` |
| the three top roles s, s1, top (both types) | direct Y ≤ 111; symbolic run, all residues mod 32 | `xpump.py`, `symb.py` |
| tail | base-4 lemma | README §10 |
| epoch transition | end contents of each role = start contents of the next role | `xcheck.py`, `accel.c` |
| base | direct run up to t₁₁ | `bound_ck.c` |

`symb.py 32` runs a cell with Y = 32j + r, j symbolic: words are tokens (fixed strings and periods repeated a·j + b
times); when the state (content, input letter, side, positions mod periods) repeats inside periodic tokens, the loop is
fast-forwarded an affine number of times, and every comparison of affine quantities records the threshold from which it
holds. Result: **320 of 320 cases OK, threshold J ≤ 2** (11 s); smaller Y are covered by the direct checks.
Cross-check against direct runs at Y = 64…159: 384/384 (`symbcmp.py`).

Trusted: (1) the oracle (a cell transition = the ant run inside one column, on the tables of `t4612.h`, which reproduce
OEIS A309279 for Langton's ant on 4.6.12 and four other tilings); (2) the ~150 lines of `symb.py`; (3) the stitching
argument by crossing sequences.

## 7. Reproduce

    cd turmites/c26427
    python3 symb.py 32          # symbolic proof of the cell lemmas (11 s)
    python3 tform.py            # epoch lengths and times from the Y-chain
    python3 rec5.py             # the Y-chain
    ./accel_ant 11 20           # the same with ant-step times
    ./accel 11 20               # accelerated real machine, epochs 11–19 (22 s); build: gcc -O2 -o accel accel.c

## 8. Wrong turns (kept in README for honesty)

Two earlier selection rules were derived from the single natural chain and refuted by experiment: "the digit phase
eaten mod 10 is 0 or 7" and "Y ≡ ±1 (mod 8)". The second agreed with the natural chain up to cell 21; it fell to a
*synthetic source* (`synth.c`: replace the cells below by a source of chosen segment length n and grow fresh chains on
top — 127 of 127 transitions follow parity). Lesson: a rule read off one orbit must be tested on other orbits. A first
time formula used X = Y+1 where Y was right; it agreed through epoch 22 and was caught by the accelerated machine at
epoch 23, before the number was computed.
