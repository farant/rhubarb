<!-- issue 00450 | source: tabularium 01M5B3AQ1RXBKAEGH203DF6S1F | written 2026-12-15 -->
# credo III: settle the API before migrating the subsystems, plus the missing features (compared with Unity, Check, cmocka, Criterion, gtest, Catch2, Go, Rust, pytest, Hypothesis, insta; 2026-10-19)

slug: credo-iii-api-before-migration
tabularium id: 01M5B3AQ1RXBKAEGH203DF6S1F
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: credo, credo-III, probationes, API
within: C89 development stack (status not given)
blocks / follows: (none)
contains [these are within this ticket]:
  - "credo III: where a section's new fields live - signa [tags] as
    the place of extension (the word 'gravis' [heavy], the
    CREDO_MEMORIA_MB environment variable), or table macros
    (CREDO_SECTIO_SIMPLEX / _PLENA), or both - before the 241 suites"
    (clausum, closed)
  - "credo III: suite fixture 'read only' and interning - interning
    per section, or a rule 'order-free (idempotent) caches are
    allowed' in credo.h + lint, or the fixture offers only constant
    views" (clausum, closed)
  - "credo v2: migration of the 241 subsystem suites (silva 54, briar
    25, crusta 20, oratio 19, tessera 15, officina 15,
    md/materia/html 14, toml/saltuarius 13, css 10 ...): the verifier
    to be adapted to subsystem structures, css as the pilot first,
    silva last" (apertum, open)
  - "credo III (1): value diagnostics - CREDO_CHORDA_AEQUALIS /
    CONTINET / INCIPIT / TERMINATUR should report both values (now via
    CREDO_VERUM: the expression only), CREDO_LITERAE_AEQUALES,
    CREDO_OCTETI_AEQUALES (hex offset of the first difference), the
    full 64-bit family, f32, a memory-index macro, relative/ULP float
    comparison" (impletum, fulfilled)
  - "credo III (2): properties with shrinking (QuickCheck / Hypothesis
    / proptest) - CREDO_PROPRIETAS(generator, property, n) over sors
    [the random library], named seed, failing case shrunk to a
    minimum" (apertum, open)
  - "credo III (3): golden (snapshot) assertions with an update mode -
    CREDO_AUREUM("title", string) against a stored file,
    CREDO_AUREA_RENOVARE=1 rewrites, the diff reviewed through git
    (insta, Jest, Go -update)" (apertum, open)
  - "credo III (4): case tables with a verdict per case (pytest
    parametrize, gtest TEST_P, Go t.Run) - named section/case,
    filterable, one case failing does not hide the others" (apertum,
    open)
  - "credo III (5): a public API for custom assertions (credo_notare
    with values and location) + rich diffs (unified diff of multiline
    strings) - so that a library CREDO_STML_AEQUALIS (by tree path)
    can name the first difference" (apertum, open)
  - "credo III (6): runner conveniences - list sections without
    running (CREDO_INDEX), filter by pattern not exact title,
    CREDO_ITERA=N (go test -count, flakiness), slowest sections
    (pytest --durations, from mensor [the timing log])" (apertum, open)
  - "credo III (7): benchmarks as a kind of section (Go testing.B,
    criterion.rs) - warm-up, iterations, statistics, comparison with
    mensor history (named regression)" (apertum, open)
  - "credo III (8): documentation tests (Rust doctests, Python
    doctest) - run the query recipes (ancorae imperium) as tests, so
    'Caution: unfixed' and disagreeing code turn red" (apertum, open)
  - "probationes/: 17 probatio_* files without credo - 12 window
    programs (demonstrations; the pure tests inside
    tempus/delineare/gradientum to be extracted into real suites, the
    window with -imago), capsula + libri (hand-made: to convert to
    credo v2), flatura_benchmark (not a test: under tools/ or the
    benchmark kind), combinado + capsula_caudae (arguments)" (apertum,
    open)
  - "credo III: new section fields through SIGNA + environment + a
    header constant (the existing conventions), not through a struct
    field or table macros - memory: tag 'gravis', CREDO_MEMORIA_MB,
    CREDO_MEMORIA_ORDINARIA_MB / _GRAVIS_MB" (status not given)
  - "credo III: suite fixture read-only EXCEPT for interning - sections
    may intern into the fixture's intern table (one named exception in
    credo.h and a rule of the status check); a section's own intern
    table is the default where pointer identity with the fixture is not
    required" (status not given)
relates to [pertinet-ad]:
  - "credo: memory per section - a registry of live arenas in piscina
    + a process footprint (memoria_processus), peak per section in
    SECTIO, a CREDO_MEMORIA_MB guard that names the section"
    (impletum, fulfilled)
  - "Tools around credo: a sanitizer gate (ASan/UBSan), parser
    fuzzing, mutation through silva, 'one path only' coverage"
    (apertum, open)

## Description
credo is the house test framework; credo III is its next round of
design.

Conversation between Fran and Claude, 2026-10-19 (after probationes/
[the core test folder] was migrated to credo v2, before the 241
subsystem suites). Children: two questions (Fran's decisions, which
block the migration) + wanted items.

WHAT WE ALREADY HAVE (rare among test runners): a piscina [arena] of
its own per section; an EMPTY/NOTHING-TESTED section fails; strict
exspectata_fracta [expected failures] (an unexpected pass is
INOPINATA, a failure); CREDO_ORDO mixed order with a seed; signa
[tags] + CREDO_SIGNA_OMITTE [skip tags]; credo_area [a scratch
directory, like pytest's tmp_path]; CREDO_NON_RUIT / NON_PENDET /
RUIT_CUM [does not crash / does not hang / crashes with] (death tests
by fork); CREDO_GRADUS [steps]; a TSV file (CREDO_VERDICTA) + INCIPIT
[start marker] (a crash is named); sections in mensor's [the timing
log's] records. Finding: the manual table is safe because sections are
'interior' [static]: -Wall -Werror rejects a section left out of the
table.

PROPOSED ORDER: (1) value diagnostics (no change to the suites); (2)
the two decisions; (3) memory per section (01M5AJAB1GMC); (4) the
subsystem verifier + the css pilot; (5) the rest as below.

ON WHAT COMES BEFORE THE MIGRATION (the shape of the API): the table
row has 6 positional fields (1,457 rows; -Wmissing-field-initializers
means a seventh field = an edit of every suite) -> child question; the
suite fixture and interning (mutation that is idempotent through
c->suita) -> child question; the names _sectio_prima/_secunda
(ordinals, because of the Latin lint) say nothing in the trace -
renominare.sh [the rename tool] later, not urgent.

DELIBERATELY ABSENT: a mock factory (the house seam is enough);
threads inside a suite (no threads, by design; the test farm works by
processes); linker-registered sections (Criterion); JUnit XML/TAP (TSV
is the house form). Measurements (2026-10-19, all suites):
(vacuum)c; CDXXIV [424] - noise only. [This last sentence is as
terse in the original.]

## Notes
(none)

## Original (Latin)
titulus: credo III: API ante migrationem subsystematum + facultates absentes (comparatio cum Unity/Check/cmocka/Criterion/gtest/Catch2/Go/Rust/pytest/Hypothesis/insta, 2026-10-19)

corpus:
Colloquium Frani et Claude 2026-10-19 (post migrationem probationes/ ad credo v2, ante CCXLI suitas subsystematum). Filii: quaestiones duae (decisiones Frani, migrationem impediunt) + desiderata.

IAM HABEMUS (rara inter cursores): piscina propria per sectionem; VACUA/NIHIL PROBATUM fracta; exspectata_fracta stricta (INOPINATA); CREDO_ORDO mixtus cum semine; signa + CREDO_SIGNA_OMITTE; credo_area (tmp_path); CREDO_NON_RUIT/NON_PENDET/RUIT_CUM (death tests per furcam); CREDO_GRADUS; plagula TSV (CREDO_VERDICTA) + INCIPIT (ruina nominata); sectiones in annalibus mensoris. Inventio: tabula manualis tuta est quia sectiones 'interior' sunt - -Wall -Werror sectionem extra tabulam recusat.

ORDO PROPOSITUS: (1) diagnostica valorum (sine mutatione suitarum); (2) decisiones duae; (3) memoria per sectionem (01M5AJAB1GMC); (4) verificator subsystematum + gubernaculum css; (5) cetera ut infra.

DE ANTE MIGRATIONEM (forma API): ordo tabulae VI campi positionales (MCDLVII ordines; -Wmissing-field-initializers: campus septimus = editio omnium suitarum) -> quaestio filia; fixura suitae et internamentum (mutatio idempotens per c->suita) -> quaestio filia; nomina _sectio_prima/_secunda (ordinalia ob lint Latinum) nihil in vestigio dicunt - renominare.sh postea, non urgens.

CONSULTO ABSENTES: fabrica simulacrorum (mocks - sutura domus sufficit); fila intra suitam (nulla fila ex consilio; fabrica per processus); registratio per sectiones linkeris (Criterion); JUnit XML/TAP (TSV forma domus). Mensurae (2026-10-19, omnes suitae): (vacuum)c; CDXXIV - strepitus solum.

## Audit (2026-12-15)
verdict: partly done
evidence: step (1) value diagnostics is in: CREDO_CHORDA_AEQUALIS and
  CREDO_OCTETI_AEQUALES are in include/credo.h (child ticket
  impletum). Steps (2) and (3) are done: both decision questions are
  closed and memory per section is in (CREDO_MEMORIA_MB,
  CREDO_MEMORIA_ORDINARIA_MB in include/credo.h and lib/credo.c).
  credo_notare exists in include/credo.h and lib/credo.c (child 5
  partly). Not found in include/credo*.h or lib/credo*.c:
  CREDO_PROPRIETAS (child 2), CREDO_AUREUM / CREDO_AUREA_RENOVARE
  (child 3), CREDO_INDEX and CREDO_ITERA (child 6). 16 of the
  probationes/probatio_*.c files still do not mention credo (the
  ticket said 17). The subsystem migration child is still open.
suggest: keep (it is the parent of open children; update its
  'proposed order' to show steps 1-3 done)
