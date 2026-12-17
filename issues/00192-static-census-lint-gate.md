<!-- issue 00192 | source: tabularium 01M2S9JQ29R19Y7KW6BTX4WHX6 | written 2026-12-15 -->
# A static-census lint: a gate that keeps the house thread-agnostic (task VIII of parked item 01KYB7TY5P, never built)

slug: static-census-lint-gate
tabularium id: 01M2S9JQ29R19Y7KW6BTX4WHX6
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-18   last event: 2026-09-18
tags: lint, fundamentum, concurrentia, porta, c89
within: none
blocked by / blocks / follows / relates to:
  born from (natum-de; this ticket is side a): "Threads in the house:
    what must be added to make concurrency possible (arenas are already
    nearly enough)" (parcatum, parked)

## Description
Parked item 01KYB7TY5P ('Threads in the house', 2026-07-24) named one
task for TODAY, and only that one: NOT to build threads, but to add a
CENSUS OF STATICS AS A LINT, so that the house STAYS agnostic while it
grows. The reason given there: 'cost today ~zero; cost if deferred: when
threads come in three years, the census will be archaeology across 131
libraries rather than a gate already green. House doctrine: gate at
birth.'

IT WAS NEVER BUILT (verified 2026-09-17: nothing in tools/, silva/,
oratio/ performs such a census).

AND THE CENSUS IS ALREADY STALE. The original census found 38 mutable
file-scope statics in 13 files out of ~131 libraries. A CRUDE grep today
(2026-09-17) finds non-constant 'hic_manens' [the house's macro for
static] in 85 of 229 .c files - but that number is NOT COMPARABLE with
the census, because my grep counts constant tables whose 'constans'
sits on a later line, and multi-line declarations. What has really grown
I CANNOT KNOW without a real census redone. THAT IS THE ARGUMENT ITSELF:
without a gate nobody knows.

WHAT THE GATE WOULD DO: list mutable file-scope statics and sort them
into the four shapes of the original census - (a) lazily initialised
tables (remedy: eager initialisation), (b) ERROR POCKETS (filum.c,
sectio.c; errno-shaped; TRULY hostile because two threads erase each
other's messages; remedy: RETURN the error), (c) global singletons,
(d) counters/rings. Pin DESCENDING only, like unknown words.

RELATED PRECONDITION (the completion spec, par. 13): declare silva's 15
data tables 'constans' - 'a one-build experiment: if it compiles, silva
is re-entrant and the compiler has PROVED it'. Cheap, and independent of
threads.

WHY IT IS RECORDED NOW: decision 01M2S9GR5WA4F0SV849HXBK68Y DEFERS the C
migration and parallelism, and if it ever happens it will choose
PROCESSES, not threads. So this gate does not serve threads - it serves
so that the option is not lost, and because a library without globals is
better in any case (arena from the caller, state through parameters, no
decision taken away from the caller).

## Notes
(none)

## Original (Latin)
titulus: Lint censūs staticorum: porta quae domum AGNOSTICAM servet (opus VIII parci 01KYB7TY5P, numquam aedificatum)

corpus:
```
Parcum 01KYB7TY5P ('Fila in domo', 2026-07-24) unum opus HODIERNUM nominavit, et id solum: fila NON aedificare, sed CENSUM STATICORUM UT LINTEM addere, ut domus agnostica MANEAT dum crescit. Ratio ibi data: 'pretium hodie ~zephyrum; pretium si differtur: cum fila post triennium venerint, census erit archaeologia per CXXXI bibliothecas potius quam porta iam viridis. Doctrina domus: porta in ortu.'

NUMQUAM AEDIFICATUM EST (verificatum 2026-09-17: nihil in tools/, silva/, oratio/ censum talem agit).

ET CENSUS IAM RANCIDUS EST. Census originalis XXXVIII statica mutabilia scopi-plagulae in XIII plagulis ex ~CXXXI bibliothecis invenit. Grep RUDIS hodie (2026-09-17) 'hic_manens' non-constans in LXXXV ex CCXXIX plagulis .c invenit - sed numerus ille cum censu COMPARABILIS NON EST, quia grep meus tabulas constantes numerat quarum 'constans' in linea posteriore sedet, et declarationes multi-lineas. Quid revera creverit SCIRE NON POSSUM sine censu vero refecto. HOC IPSUM EST ARGUMENTUM: sine porta nemo scit.

QUOD PORTA AGERET: statica mutabilia scopi-plagulae enumerare et in quattuor formas census originalis distribuere - (a) tabulae pigre initiatae (remedium: initium avidum), (b) SACCULI ERRORUM (filum.c, sectio.c; forma errno; VERE hostiles quia duo fila nuntios alterius delent; remedium: errorem REDDERE), (c) singularia globalia, (d) numeratores/anuli. Pinna solum DESCENDENS, ut vocabula ignota.

PRAECONDICIO COGNATA (specificatio perficiendi par. XIII): tabulas datorum silvae XV 'constans' declarare - 'experimentum unius aedificationis: si compilat, silva reentrans est et compilator id PROBAVIT'. Vile, et independens a filis.

CUR NUNC REFERTUR: decretum 01M2S9GR5WA4F0SV849HXBK68Y migrationem C et parallelismum DIFFERT, et si umquam fiet PROCESSUS eliget, non fila. Ergo haec porta filis non servit - servit ne optio pereat, et quia bibliotheca sine globalibus melior est utcumque (arena per vocantem, status per parametros, nullum decretum vocatori ereptum).
```

## Audit (2026-12-15)
verdict: still valid
evidence: no gate was found that lists mutable file-scope statics,
  sorts them into the four shapes, or pins a descending count (searched
  tools/, silva/, officina/ for staticorum / statica census; no commit
  message names such a census). Nearby machinery that could feed it now
  exists: tools/corpus_infixum.sh:34-163 derives a table of file-scope
  statics from build/nexus.tsv (for the embedded symbol corpus, not a
  lint), and commit c6fb55233 added a storage column (externus /
  staticus) to the nexus table. Whether silva's data tables were
  declared 'constans' was not checked.
suggest: keep (note that build/nexus.tsv's storage column is a ready
  source for the census)
