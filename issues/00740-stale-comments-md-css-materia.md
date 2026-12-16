<!-- issue 00740 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Stale comments in md_decoctum.h, css_arbor.c and materia/CLAUDE.md

status: open
verified: no (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: low
confidence: sure
area: md/fontes, css/fontes, materia
platforms: all (documentation)
found by: R03-materia-parsers.md F9

## What is wrong

Three comments describe an earlier state of the code:

1. `md_decoctum.h` (Markdown entity decoding) says the named-entity
   table is "PARTIALIS (~CL communia)", a partial table of about 150
   common names. Since 2026-09-15 `md_decoctum.c` uses the full HTML5
   table of 2,231 names (lib/entitates_html).
2. `css_arbor.c` (CSS tree builder) says in its head that
   declarations come in phase B3 and at-rules and error recovery in
   B4, and near line 1142 that "B4 will bring spec-defined recovery;
   meanwhile ...". css/CLAUDE.md says "B1-B10 COMPLETE".
3. materia/CLAUDE.md, registry section, says "All three clients
   migrated (oratio, css, md ...)". html, xml, toml (and crusta) also
   have generated `_registrum_coctum.c` files now.

## Where

- `md/fontes/md_decoctum.h:7`
  `* Entia nominata: tabula PARTIALIS (~CL communia) - HTML5 MMCCXXXI habet.`
- `md/fontes/md_decoctum.c:131-133`
  `/* tabula HTML5 tota (lib/entitates_html, MMCCXXXI): ...`
  ` * decoquit (O2b-4, 2026-09-15; olim tabula LVII hic) */`
- `css/fontes/css_arbor.c:3-4`
  `* B2: regulae qualificatae + saepta + valores componentes.`
  `* Declarationes B3 veniunt, regulae-apud et recuperatio B4.`
- `css/fontes/css_arbor.c:1142-1143`
  `* servantur. B4 recuperationem spec-definitam (regula-mala)`
  `* adferet; hoc interim TOTALITAS est, non forma finalis. */`
- `css/CLAUDE.md:13` `B1-B10 COMPLETE; ...`
- `materia/CLAUDE.md:344-345` `All three clients` / `migrated (oratio, css, md; ...`

## Why it matters

Readers (and agents) trust these comments; the md one would lead
someone to think unknown entities are expected gaps.

## Suggested fix

Rewrite the md header line to name the full table; replace the css
phase notes with what the code does now (check whether the line-1142
interim behaviour is still the final one); list every registry
client in materia/CLAUDE.md, or drop the count.

## How to verify

Read the three places against the code.
