# officina_dorsum worklog

## 2026-12-02 — M5b II.7: narrow operations (8 and 16 bits)

Before this the backend refused every arithmetic or compare with an
8- or 16-bit type ("operatio <op> nondum nativa"; census: 1,185
functions at a narrow compare, 6 at a narrow add).

The rule is the interpreter's (`machinula_gradus`), read op by op.
"Fit to T" = keep the low 8 or 16 bits, extend by T's sign
(`_canonicum`). Native holds a fitted value in 32 bits (W form), which
is what `_latitudinem_aptare` already produces.

| op | interpreter | native |
|---|---|---|
| add, sub, mul, negate, and, or, xor, not | compute on whatever the registers hold, fit the RESULT | compute in 32 bits, fit the result (low bits depend only on low bits) |
| six compares | fit BOTH operands, compare by T's sign, result 0 or 1 | fit both into scratch, 32-bit compare, condition by T's sign |
| divide, remainder | fit both; divisor 0 halts "divisio per zephyrum"; fit result | same; the zero test is on the FITTED divisor |
| shifts | fit the left operand; count = b & (width - 1), so & 7 or & 15; right shift arithmetic for signed T; fit result | same |

Not obvious:

- No overflow halt for narrow signed division. The interpreter halts
  on minimum / -1 only for s32 and s64. (s8)-128 / -1 = 128, fitted
  back to -128; remainder 0. Same as C after promotion and store.
- The shift count is masked to the NARROW width. `sinistrorsum.i8 1,
  9` is 2, where C (`c << 9`, promoted to int, stored back) gives 0.
  This is not C behaviour. It does not bite today: demissio emits
  arithmetic, shifts and division at the promoted type; only
  compares, ++/--, unary minus, ~ and ! can carry a narrow type
  (read in `_binarium`, `_unarium`, the increment path; eight C
  probes run through the interpreter all matched C). If demissio
  ever emits a narrow shift, this rule must change in BOTH engines.
- A fitted divisor can be zero when the register is not: 32768 under
  an 8-bit type is 0.
- Operand registers are NOT assumed fitted: a register written under
  s32 may be read by an s8 op (the interpreter fits at read).

## 2026-12-03 — M5b II.7: two simplifications, plants

Both came from reading the emitted sequences against the rule.

- Right shift uses LSRV for signed types too. The left operand is
  already sign-extended into 32 bits and the count is at most 15, so
  the low 8 or 16 bits of a logical shift equal those of an
  arithmetic one; the closing fit puts the sign back. One form
  instead of two.
- The remainder is written straight to the destination with no fit.
  Both operands are fitted, the remainder of a truncating division
  has the dividend's sign and a magnitude below the divisor's, so it
  is already in range. The QUOTIENT still needs the fit
  ((s8)-128 / -1).

Plants: 19, all red against probatio_officina_nativum, source IDEM
afterwards. Two notes:

- "wide ops sent down the narrow path" (the guard negated) did not
  fail an assertion: the miscompiled suite spun at 100% CPU for
  22 h 45 min until I killed my own test process. Red, but only
  because the suite never passed. Nothing bounds a suite under a
  plant (wish 01M8V3W2..., second hit).
- "shift count masked to five bits" first did not compile (the
  width flag went unused under -Werror); rewritten to keep the flag,
  then red.

The capture array in `_angustam_conferre` (144 runs) was a function
static; examen refuses that (state that survives between sections).
It is a plain local now.

## 2026-12-09 — M5b II.8: recursion groups (circuli)

Before: callees are compiled first so their entries are known; a
callee still being compiled (`in_opere`) was refused, so every member
of a call cycle refused every other ("vocat $x interpretatum"). The
census called it "recursio mutua": 1,080 functions.

Now, section V of the file:

- `_gregem_invenire`: the group of a function = its strongly
  connected component over DIRECT calls, found on demand by an
  iterative depth-first walk (explicit stack, no C recursion) and
  remembered in `DorsumFunctio.grex_caput` / `grex_sequens` (members
  chained in ascending index, head = lowest index). `GREX_SOLUS` =
  in no cycle; a function that only calls itself is SOLUS and takes
  the old path. The walk reads ALL blocks, reachable or not: the
  group can be larger than strictly needed, never smaller.
- `_gregem_compilare`: every member is emitted into its own encoder
  buffer, in ascending order. A call to a member (itself included) is
  a FORAMEN: a fixed movz + 3 movk with zero immediates, position and
  target recorded. Only when all members have emitted are offsets
  assigned, code copied, holes filled (`_foramen_implere`), memory
  sealed, and ONLY THEN the function table written. A refused member
  means nothing was installed; there is no undo path.
- Refusal: "circulus: $<membrum> recusatum: <causa>", the same text
  from whichever member is asked (ascending order makes the first
  failing member the same every time). An outside caller of a failed
  group still gets "vocat $x interpretatum".
- `_functionem_compilare_intus` was split: `_functionem_emittere`
  (to buffer), `_codicem_locare` (copy, fill, seal),
  `_functionem_inscribere` (table).

Traps met:

- A self-call inside a group must be a hole. The old self-call path
  uses "area base + cursor" as the future entry; in a group that is
  the entry of the FIRST member. A test with the self-caller as first
  member passed by luck; the test now has it second (`mixta_a`).
- "No member installed" is only visible AFTER a later successful
  compile: `machinula_nativum_compilare` flips every function that
  has an entry, and only on success. The test re-checks the failed
  group after other compiles succeed.
- A wrong hole address is a wild jump, not a tidy failure: the plant
  that dropped the upper half of the address spun until the plant
  time limit (900 s, PENDET - the II.7c guard's first real catch).
  Dropping only bits 48-63 is an equivalent mutant (always zero).

Not done: one bad member blocks its whole group (plan). Letting good
members call a bad one through the interpreter is a different
mechanism (native code calling interpreted code); the census's
"circulus" rows show what it would be worth.

## 2026-12-10 — M5b II.9: two refusal texts for a call

`_vocatum_resolvere` falls through when the callee symbol is neither
an interpreted function nor a built-in: it is not in the linked world
(host function with no built-in, or code never loaded - vendor, .m).
That case now reads "vocat $x: aedificatum deest". "vocat $x
interpretatum" is left to `_clausuram_compilare` alone: x is a house
function that was itself refused. The backend cannot tell a missing
libc built-in from unloaded vendor code (both are an unresolved
symbol), so one text covers both; the census root line "vocatum
absens: x" stays the neutral name.
