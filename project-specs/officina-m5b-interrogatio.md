# OFFICINA M5b — INTERROGATIO (design interview)

2026-11-14. Fran's decisions for M5b, taken against
`officina-m5b-fundamenta.md` §III. Fran answered the four questions
that change what gets built (A1, A2, B4, D1/D6) and said of the whole
recommendation "that looks like a good plan to me". The other
questions therefore stand at Claude's recommendation and are marked
PROPOSITUM, not DECISUS: Fran did not review them one by one, and
each comes back with its task's header text. Rationale written here
is Claude's summary.

## A. Order and cut

**A1. DECISUS: three slices, the small refusals second.**
1. credo runnable in the interpreter, with the shared built-ins;
2. backend breadth (narrow operations, mutual recursion, missing host
   functions, the census);
3. native -> interpreted calls and the cursor's native lane.
Fran: "small refusals in suite 2 sounds good."

**A2. DECISUS: two ratchets.** The number of root suites passing in
the cursor, and the share of library functions that compile natively
(85% on 2026-11-14). Both are pinned and may only go up. Fran: "those
ratchets sound good."

## B. credo in the interpreter

**B4. DECISUS: vendor code through the toolchain is wanted, as its
own project.** Fran: "ideally we'd like to be able to run vendor code
through but it's okay if that's its own scope as a project." So M5b
does not lower sqlite or bearssl. The 84 suites behind sqlite (and 8
behind bearssl) stay red by name in M5b; they are that project's bar.
Ledger: desideratum 01M7DZE7. M5b only softens the world's
omission rule (a header is dropped when its OWN implementation is
vendor, macOS-only or too large).

**B1. PROPOSITUM: bridge the calls; no second credo.**
**B2. PROPOSITUM: a child that halts inside a forked interpreter ends
the way the native program would** (VITIUM raises the matching
signal; a trap or sistere is a failure, never a pass).
**B3. PROPOSITUM: fork and the directory calls are refused in
sessions** by the existing flags.
**B5. PROPOSITUM: the `sizeof` SISTERE is fixed in slice 1.**
**B6. PROPOSITUM: the interpreter's world does not define
`__ARM_FEATURE_SHA2`.**

## C. Backend breadth

**C1. PROPOSITUM: narrow operations in 32 bits.**
**C2. PROPOSITUM: a recursion group is compiled together.**
**C3. PROPOSITUM: a separate refusal text for a host function with no
built-in.**
**C4. PROPOSITUM: `officina/census_nativus.sh`, the share pinned**
(the ratchet of A2).
**C5. PROPOSITUM: verify whether pure built-ins can be table rows;
adopt if it holds.**

## D. Native -> interpreted

**D1. DECISUS: a re-entrant interpreter with bridge-style direct
calls first** (fundamenta design A). The fuller design (an AAPCS64
entry for every function) only if the census after slice 2 still asks
for it. Fran: "slice 3 design looks good."

**D6. DECISUS (with D1): slice 3 is specified after slices 1 and 2.**

**D2. PROPOSITUM: stepping inside interpreted code called from native
code is a named limit.**
**D3. PROPOSITUM: custodia against host-stack addresses is a named
difference.**
**D4. PROPOSITUM: a depth counter with an honest halt.**
**D5. PROPOSITUM: qsort and bsearch as built-ins with a host
comparator.**
