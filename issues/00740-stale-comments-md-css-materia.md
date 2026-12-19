<!-- issue 00740 | source: audit of 2026-12-15 | written 2026-12-15 -->
# Stale comments in md_decoctum.h, css_arbor.c and materia/CLAUDE.md

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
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

## Further instances

- (J11, from inventory/out/D12.md, md_inlinea Notes) `md/fontes/md_inlinea.h:19-22`
  `LACUNAE NOMINATAE ...: classes Unicode interpunctionis/albi in regulis
  flanking = ASCII; descriptio nexus inlinei lineam non transit; titulus
  referens lineam non transit; entia nominata ~CL.` The named gaps list
  says inline link descriptions do not cross a line (fixed in B3.3 per
  md_arbor.worklog.md) and that named entities number about 150 (the
  body uses the full 2,231-name table since 2026-09-15, as item 1 above
  says for md_decoctum.h). Only the ASCII-flanking gap is still true;
  the reference-title item was not re-checked.

### From J10 (inventory/out/D10.md, materia; also toml and html)

- `materia/fontes/materia_pictor.h:33-34` `... et lib/ materiam
  includere non debet.` ("lib/ must not include materia"). Four lib
  files do: `lib/quaestio.c`, `lib/vicipaedia.c` (materia_nodus),
  `lib/musicxml.c` (materia_diagnosticum), `lib/portae.c`
  (materia_annotationes, materia_lexicon). Either the rule is stale or
  the layering is broken; decide which and fix the other.
- `materia/fontes/materia_coctor.h:21` `Bibliotheca sine plagulis:
  textus intrat, textus exit` ("a library without files"), but
  `materia_registrum_recens` in the same library opens files with
  `lectiones_fopen` (`materia_coctor.c:1241`). Name the exception.
- `materia/unitas.stml:2` `descriptio="... (css md oratio html crusta
  silva toml)"` omits the xml and briar clients.
- `materia/fontes/materia_arbor.c:666` `_nul_fert` and its call at
  `:710` inside `_textus_tutus`: materia/CLAUDE.md:218-219 records that
  this check can no longer be reached by its only caller. Dead code;
  remove it or say why it stays.
- `toml/fontes/toml_coctum.c:1129-1133` and `toml/CLAUDE.md:164` say
  a clean parse skips `materia_diagnostica_derivare` because the
  derivation "in profunditate quadratica est" (quadratic in depth).
  `materia/fontes/materia_diagnostica.c:3-8` (last changed e3706fb28,
  2026-11-12) now says the walk is one iterative linear pass (quaestio
  01M2R9MKFQ). The reason given in toml is stale; the skip itself is
  harmless (its equivalence is asserted in toml's totality gate) and
  may simply be kept as a shortcut with a corrected reason.
- `html/probationes/probatio_html_totalitas.c:29-31` and `:460`
  `NUL: ... scriptor STML eum NOMINATIM recusat` (the STML writer
  refuses NUL). Since 2026-09-19 the writer carries NUL as offsets in a
  `nul` attribute; the test's own later comment at `:484-485` says so
  (`OLIM recusatio nominata ...`). The head comment and section title
  are stale.
