<!-- issue 00255 | source: tabularium 01M3ZMTMTEPKS9GANVR70XW32T | written 2026-12-15 -->
# json audit II (2026-10-02): keys interned globally, quadratic objects, json_via index wraps around

slug: json-interned-keys-quadratic-objects-index-wrap
tabularium id: 01M3ZMTMTEPKS9GANVR70XW32T
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-03   last event: 2026-10-03
tags: json, audit, bibliotheca, residentes
within: Rhubarb libraries (region)
blocked by / blocks / follows / relates to: (none)
anchored to: lib/json.c; symbols json_via, json_objectum_capere

## Description
Second audit of lib/json.c (after parcum 01M35TSSMM, closed), where the
first did not look: memory over time, cost on large input, json_via
[path lookup], failure paths. Probes in a scratchpad (nothing in lib/
changed), tree rhubarb-tertia at a7a7d6f2. CONFIRMED:

(1) all keys are put into internamentum_globale [the global intern
table] and never freed - 10,000 reads of unique keys, with the pool
emptied after each, leave 10,000 entries; and json_objectum_capere
[object get] on an ABSENT key interns it (1,000 vain queries = 1,000
entries). MCP residents read client input for days. Remedy: get
through chorda_est_internata [is the string interned] first (a key
never interned is in no object); reading: a table per document in the
pool, or a documented cost.

(2) QUADRATIC objects: the duplicate-key guard, get and set are linear
per key - 5,000 keys 0.036 s, 10,000 0.143 s, 20,000 0.565 s (a hostile
client can send one large object). Remedy: above a small threshold a
tabula_dispersa [hash table] in the pool, or a limit on keys as on
depth.

(3) json_via: the guard 'numerus - cifra' [number - digit] underflows
in an unsigned i32 if digit > number, the index wraps across 2^32 - on
{"a":["zero"]} the path "a.4294967296" returns "zero". Remedy:
accumulate the index in an unsigned i64 and compare with the count
once.

IN PASSING: strings are copied twice (_parser_token_valor then
_unescape_chorda), numbers twice; a failing xar_addere [array append]
silently drops the pair and success is returned. Speed (corpus
tabularium.jsonl, 4318 lines, 3.5 MB, -O2): reading 354 MB/s, writing
379 MB/s (python json C: 219 / 198). Page: docs/bibliothecae/json.html
in rhubarb-tertia. NB: 29 gates depend on json.h - the remedies need a
heavy commit.

## Notes
- 2026-10-03: IN REAL USE (2026-10-02):
  ../lapide-v2/docs/briar-feedback/feature-requests/025 (briar v4 +
  unpublished 13). 'textus lectio' indexes 14,628 OCR word ids as the
  keys of one object: without an index 5.7 s (sample:
  json_objectum_capere_chorda -> xar_obtinere), with a JSON object as
  index 3.1 s, with tabula_dispersa 1.2 s - a JSON object as a map is
  ~2.5x slower at this size, and grows. Finding (2) of this parcum
  confirmed outside the probe. Suggested remedy (re-derived, not
  transcribed): keys ALREADY are interned pointers, so index = an open
  table pointer -> slot in the pool, built lazily above a small
  threshold (8-16 keys); the xar keeps the write order. One remedy
  solves three: get, set, AND the duplicate-key guard in reading (the
  hostile-client case). Plus a note in json.h: 'objects for small
  records; tabula_dispersa for maps' - true today, useful later.
  JsonValor in json.h needs a new field -> 29 gates: to be joined in
  ONE commit with remedies (1) get without interning and (3) json_via.

## Original (Latin)
titulus: json audit II 2026-10-02: claves globaliter internatae, objecta quadratica, json_via indicem involvit

corpus: Audit secundum lib/json.c (post parcum 01M35TSSMM, clausum), ubi primum non spectavit: memoria per tempus, sumptus in input magno, json_via, viae defectus. Probae in scratchpad (nihil in lib/ mutatum), arbor rhubarb-tertia ad a7a7d6f2. CONFIRMATA: (1) claves omnes in internamentum_globale ponuntur et numquam liberantur - X000 lectiones clavium unicarum, piscina vacata post singulas, X000 introitus relinquunt; et json_objectum_capere clavis ABSENTIS eam internat (M quaestiones vanae = M introitus). Residentes MCP input clientium per dies legunt. Remedium: capere per chorda_est_internata primum (clavis numquam internata in nullo objecto est); lectio: tabula per documentum in piscina, aut sumptus documentatus. (2) objecta QUADRATICA: custos clavium duplicatarum, capere, ponere lineares per clavem - V000 claves 0.036 s, X000 0.143 s, XX000 0.565 s (cliens hostilis objectum unum magnum mittere potest). Remedium: supra limen parvum tabula_dispersa in piscina, aut limes clavium ut profunditas. (3) json_via: custos 'numerus - cifra' in i32 insignato subfluit si cifra > numerus, index trans 2^32 involvitur - in {"a":["zero"]} via "a.4294967296" "zero" reddit. Remedium: index in i64 insignato cumulare et cum numero semel conferre. PER LECTIONEM: chordae bis copiantur (_parser_token_valor deinde _unescape_chorda), numeri bis; xar_addere deficiens par tacite omittit et successus redditur. Celeritas (corpus tabularium.jsonl, 4318 lineae, 3.5 MB, -O2): lectio 354 MB/s, scriptura 379 MB/s (python json C: 219 / 198). Pagina: docs/bibliothecae/json.html in rhubarb-tertia. NB: json.h a XXIX portis pendet - remedia commissionem gravem poscunt.

## Audit (2026-12-15)
verdict: still valid
evidence: lib/json.c:75-96 still interns every key in internamentum_globale, and json_objectum_capere (1545-1546) interns the asked key; lookup is still a linear loop over xar_numerus (1589); json_via (2444-2459) still guards with i32 "json_tabulatum_numerus(nunc) - (i32)(c - '0')", which can underflow. Not run.
suggest: keep
