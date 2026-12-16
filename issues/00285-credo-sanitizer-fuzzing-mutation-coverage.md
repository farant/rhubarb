<!-- issue 00285 | source: tabularium 01M4ENBMATW0JTADMWY3ABZDAY | written 2026-12-15 -->
# Tools around credo: sanitizer gate (ASan/UBSan), parser fuzzing, mutation through silva, 'one path only' coverage

slug: credo-sanitizer-fuzzing-mutation-coverage
tabularium id: 01M4ENBMATW0JTADMWY3ABZDAY
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-08   last event: 2026-10-19
tags: credo, probationes, sanitizer, fuzzing, mutatio, coverage
within: C89 development stack (area)
blocked by / blocks / follows / relates to:
- born of (natum-de): Conventions as declared data: credo, code generation, libraries vs applications, kind prefixes, implicit manifest, medicus (apertum, open)
- relates to (pertinet-ad): credo III: API before migrating subsystems + missing capabilities (comparison with Unity/Check/cmocka/Criterion/gtest/Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19) (apertum, open)

## Description
From the conversation of 2026-10-08 (vision …R43654). Outside credo,
all consuming the credo verdicts file. (1) SANITIZER GATE:
-fsanitize=address,undefined in clang (no dependency) - suites under
ASan/UBSan as a variant of the gate; Claude ranked it first for C89 code
of this size (knotapel D117 triage already did UBSan). (2) FUZZING:
clang -fsanitize=fuzzer; silva/materia/toml/stml/md - 'any bytes ->
tree + diagnostics, never a crash'; a seed corpus in fixa/. (3)
MUTATION THROUGH SILVA: automatic plants [deliberately broken inputs] -
AST mutations (< -> <=, return omitted, condition negated), 'function
survived 12 of 15 mutations' = the tests do not constrain it; a
systematic doctrine of tool trust (a double test of a broken dependency,
only one path tested, would have been found). (4) COVERAGE:
-fprofile-instr-generate + llvm-cov; the leading question 'which
functions does no suite reach / only the smoke test reaches'. A tool,
not a gate, at first. Later: properties with shrinking (magnus,
fractio, polynomium), flakiness measurement (not retry), a fake clock.

## Notes
- 2026-10-19: Part done 2026-10-18/19 (quinta, ca865508, e6bce751):
  ./tools/tegmen_probationum.sh = coverage MEASURED by llvm-cov (each
  library by its own suite; lines, functions, branches, functions never
  entered, bare lines; 232 libraries: lines 72.8%, branches 62.5%) and
  -sanitare = ASan + UBSan over all suites (findings: 11 suites read
  their verdict from freed memory, UB in insula/diurna/nuntium - parked
  item ...J0ZX). ./tools/sonda.sh = a probe against the real libraries
  under sanitizers with a memory/time guard. NOT YET: a sanitizer
  gate, fuzzing, mutation through silva. Pool red zones (ASan blind
  inside arenas): wanted ...2MXG.
- 2026-10-19: 2026-10-19 (credo III comparison, parent 01M5B3AQ1RXB):
  sanitizer gate + coverage PARTLY done (tools/tegmen_probationum.sh
  [-sanitare], tools/sonda.sh; in main f633c6c4). What remains here,
  with the proposed shape: (a) FUZZING with the corpus as a suite -
  fuzz scope = section; seed corpus + every failing case found runs
  forever in the ordinary suite, a separate long mode fuzzes (Go native
  fuzzing, cargo-fuzz); Apple's clang perhaps lacks the libFuzzer
  runtime (Homebrew LLVM has it) - a blind mutator over sors [the
  house random library] works everywhere. (b) MUTATION through silva =
  automatic plants: byte-exact AST edits (< -> <=, delete '+ 1',
  negate a condition), run the library's suite, name the surviving
  mutants - the strength of the tests, not only which lines ran ('green
  tests prove nothing'). Fits well with the audit parks: run before and
  after a library repair. Related: properties 01M5B3DH33TY.

## Original (Latin)
titulus: Instrumenta circa credo: porta sanitizatorum (ASan/UBSan), fuzzing parsatorum, mutatio per silvam, coverage 'via una sola'

corpus: Ex colloquio 2026-10-08 (visio …R43654). Extra credo, omnia plagulam verdictorum credo consumunt. (1) PORTA SANITIZATORUM: -fsanitize=address,undefined in clang (nulla dependentia) - suitae sub ASan/UBSan ut variatio portae; Claudius primum ordinavit pro codice C89 tantae magnitudinis (knotapel D117 triage UBSan iam fecit). (2) FUZZING: clang -fsanitize=fuzzer; silva/materia/toml/stml/md - 'bytes quaelibet -> arbor + diagnostica, numquam ruina'; corpus seminum in fixa/. (3) MUTATIO PER SILVAM: planta automatica - mutationes AST (< -> <=, redde omissum, condicio negata), 'functio XII ex XV mutationibus superfuit' = probationes eam non cogunt; doctrina fidei instrumentorum systematice (duplex probatio dependentiae fractae, una via tantum probata, inventa fuisset). (4) COVERAGE: -fprofile-instr-generate + llvm-cov; quaestio princeps 'quas functiones nulla suita attingit / solum fumus attingit'. Instrumentum, non porta, initio. Postea: proprietates cum contractione (magnus, fractio, polynomium), mensura instabilitatis (non iteratio), horologium fictum.

## Audit (2026-12-15)
verdict: partly done
evidence: Coverage and sanitizer runs exist
  (tools/tegmen_probationum.sh, tools/sonda.sh). Beyond the notes, a
  sanitizer gate now exists: tools/venenum_probare.sh and the action
  probationes_veneni (aedificatio.stml ~1621-1633, 2026-10-22) run 20
  suites with `-fsanitize=address,undefined`. No fuzzing found (no
  -fsanitize=fuzzer or LLVMFuzzerTestOneInput in the tree) and no
  mutation tool.
suggest: rewrite to the remainder: fuzzing with the corpus as a suite,
  and mutation through silva
