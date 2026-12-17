<!-- issue 00834 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Doc stubs for libraries fabrica to importatio_visus name a wrong function or say things no longer true

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: likely
area: docs/bibliothecae/*.html (generated library pages; text comes from
  the tabularium inventory 'bibliothecae (include)' via
  docs/instrumenta/pagina_bibliothecae.py)
platforms: documentation only
found by: inventory/out/L07.md (fenestra, flatura, fabrica_ordo /
  fabrica_sanare Notes), L08.md (friatio, git, glyphae_ductae,
  herbarium, historia Notes; Unit summary finding 1), L09.md
  (hospitium, http, icones Notes; Unit summary finding 5)

## What is wrong

Every page in this range is a one-paragraph generated stub ("A stub:
one paragraph so far. Generated from the ledger"), so omission of
functions is expected and is NOT the subject here. The subject is
pages whose paragraph is wrong, or describes an earlier version so
that the reader is misled. One entry per page:

- fenestra.html: says input is polled with `fenestra_perscrutari`; the
  function is `fenestra_perscrutari_eventus` (include/fenestra.h:160).
  Confirmed by grep of the page.
- glyphae_ductae.html: "scriba and pictor draw text through the font
  alone and do not see these yet." lib/fenestra_textus.c now includes
  glyphae_ductae.h and draws drawn runes (`:8`, `:34`, `:59`); the
  sentence is likely stale. Not checked: whether scriba and pictor draw
  through fenestra_textus (confidence: guess for this entry).
  The page also stops at v2 (2026-10-08): v3 accented letters and the
  chant characters and † ≠ (10-28, 11-04, 11-12) are absent.
- friatio.html: lists FNV-1a, DJB2, SHA-1, SHA-256 and CRC32 and says
  "tabula_dispersa and internamentum hash with it"; MD5, which friatio
  provides, is not mentioned (grep of the page: 0 hits), and the
  inventory counts 14 users, not two.
- hospitium.html: describes the v1 server only; nothing of v3 (deferred
  responses, body streaming, uploads, cookies, proxy trust, soft stop),
  which is what current callers use.
- git.html: omits the index reader, tree diff, sha-by-path and
  `git_continet` (ancestry), so it reads as an object/ref reader only.
- historia.html: omits replicas (`historia_aperire_alienam`,
  `historia_sequi`), `historia_genera` and act bases.
- herbarium.html: omits the streaming pair (`herbarium_vectura_rivi`,
  `herbarium_reddens_rivi`) and the per-variant masking rule.
- icones.html: omits `icones_amplificare` (added for testa-ios).
- fabrica.html (shared by the fabrica slices) is right where fabrica.h
  is wrong: it says actions "heal and are judged in parallel". The
  stale header comment is filed under
  `fabrica-header-omits-aedilis-dependency` (Further instances).

## Where

- `docs/bibliothecae/fenestra.html` (paragraph: "fenestra_perscrutari
  polls")
- `docs/bibliothecae/glyphae_ductae.html` ("do not see these yet")
- `docs/bibliothecae/friatio.html`, `hospitium.html`, `git.html`,
  `historia.html`, `herbarium.html`, `icones.html`
- source of the text: the tabularium inventory, exported by
  `./gesta/frigida.sh -inventarium` (docs/instrumenta/
  pagina_bibliothecae.py:3-5); the page says "edit the inventory, not
  this page"

## Why it matters

The stubs are the house's public face for each library and the seed
for the planned fuller HTML docs. A wrong function name sends a reader
to a symbol that does not exist; v1-only descriptions hide the parts
programs actually use.

## Suggested fix

Correct the inventory entries (not the pages) for the libraries above,
then regenerate. For the longer run, generate the function list of each
page from its header so names cannot drift.

## How to verify

Regenerate the pages; grep each for the corrected names
(`fenestra_perscrutari_eventus`, `MD5`, ...) and confirm every function
named on a page exists in its header.
