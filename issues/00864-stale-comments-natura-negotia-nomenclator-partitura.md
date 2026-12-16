<!-- issue 00864 | source: feature inventory of 2026-12-15 | written 2026-12-15 -->
# Stale header comments in natura, negotia, neumae_ductae, nomenclator, partitura and persistentia

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure (persistentia: likely)
area: include/natura.h, include/negotia.h, include/neumae_ductae.h, lib/nomenclator.c, include/partitura.h, include/persistentia.h
platforms: all
found by: inventory/out/L13.md (natura, negotia, neumae_ductae, nomenclator Notes); inventory/out/L14.md (partitura, persistentia Notes and state)

## What is wrong
Six comments say things the code no longer does.

1. natura (loader of the semantic library) says its source files are
   `natura/NOMEN.stml`. The content files are `natura/*.genera` (36 of
   them) and `natura/cocta/*.canon`.
2. negotia (projects and features) says the truth is "acta trium
   generum" (acts of three kinds) and then lists four kinds.
3. neumae_ductae (chant glyph drawing) says it is pure, "solum
   latina.h" (only latina.h); the body includes math.h for sqrt.
4. nomenclator (contacts panel): `clavis_libri` is commented
   "(buffer XXXII)" (32); its callers pass a 48-byte buffer
   (`clavis[XLVIII]`). The 32 is the size of its private `numerus`
   buffer, not the caller's.
5. partitura (song as text) documents the bar header as carrying
   changes of metre, key and tempo only; the writer also emits
   `fermata`, `dynamica` (dynamics) and `repetitio` (repeat) lines
   (added 2026-10-24 per its worklog).
6. persistentia (event-store interface) lists implementations
   "memoria (Xar), nuntium (file), sqlite (futura)". No sqlite
   implementation exists or is planned anywhere found; the newer
   volumen/historia acts machinery took that role. (Inferred that it
   is abandoned; not confirmed with Fran.)

## Where
- `include/natura.h:16` ` * Plagulae STML (natura/NOMEN.stml) VERITAS manent; graphus oneratus`
- `include/negotia.h:3` ` * VERITAS = acta trium generum (JSON), quodque IMAGO PLENA rei:` (four kinds follow at lines 4-7)
- `include/neumae_ductae.h:13-14` `... Purum: nulla allocatio, solum` / ` * latina.h.`; `lib/neumae_ductae.c:12` `#include <math.h>`
- `lib/nomenclator.c:2920` `/* P5b: clavis libri personae: "persona/<id>" (buffer XXXII) */`; `lib/nomenclator.c:2941` `character  clavis[XLVIII];`
- `include/partitura.h:27-28` ` *   mutationes metri, clavis (ad initium mensurae) et temporis (intra` ...; `lib/partitura.c:747` `_litterae(s, "  fermata x");`, `:758` `"  dynamica "`, `:779` `"  repetitio "`
- `include/persistentia.h:18` ` * Implementationes: memoria (Xar), nuntium (file), sqlite (futura).`

## Why it matters
Headers are the house's manual (most of these units have no doc
page). A reader who trusts them looks for files that do not exist,
miscounts record kinds, or writes a parser for partitura's text that
breaks on a fermata line.

## Suggested fix
Correct each comment: `natura/*.genera`; "quattuor generum"; "latina.h
et math.h (sqrt)"; drop or correct the buffer size; add the fermata,
dynamica and repetitio rows to partitura's format comment; drop
"sqlite (futura)" or say where it stands.

## How to verify
Read the six places after the change; grep for `NOMEN.stml` and
`sqlite (futura)` finds nothing.
