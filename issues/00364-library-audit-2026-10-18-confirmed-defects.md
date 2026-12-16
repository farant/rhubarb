<!-- issue 00364 | source: tabularium 01M56KN2H67CEEZ5FMG4W316A9 | written 2026-12-15 -->
# Library audit of 2026-10-18: confirmed defects (critical and high), probes in build/sonda/, full report in an artifact

slug: library-audit-2026-10-18-confirmed-defects
tabularium id: 01M56KN2H67CEEZ5FMG4W316A9
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-18   last event: 2026-10-19
tags: audit, cimices, sonda, 2026-10-18
within: none (this ticket is the parent of the audit's tickets)
blocked by / blocks / follows / relates to: none; it CONTAINS (each is
  'intra' [within] this one) the tickets listed under "Contains" below
signature: Opus 5.5

## Description
A multi-agent overnight audit (Fran allowed it on 2026-10-17;
quinta [apparently the rhubarb worktree it ran in]). Findings CONFIRMED by executable probes (tools/sonda.sh:
the real library under ASan+UBSan) and re-run by a second reviewer:
a domain audit of 22 libraries (197 confirmed: 8 critical, 29 high) +
a refutation pass over the FAQ findings (62 confirmed: 3 critical, 8
high). Here there is one child parked ticket per library (critical +
high only); medium/low findings are in the report. NOTHING in the
libraries' code was changed - Fran chooses what gets fixed. Probes:
build/sonda/<unitas>_*.c [unitas = unit] (./tools/sonda.sh VIA re-runs
one). Data: scratchpad dominium_res.json, refutatio_res.json.

## Notes
- 2026-10-19: The PROBES are now in probationes/fixa/sondae_auditus/
  (b82d00df, in quinta; 376 patches) - the paths
  'build/sonda/<via>.c' in the parked tickets =
  probationes/fixa/sondae_auditus/<via>.c. To run one:
  ./tools/sonda.sh -domus <via>. When a parked ticket is repaired:
  probe -> a credo section [a test section] in the library's suite
  (red before, green after), then the probe is deleted. Six parked
  arbor* tickets closed (moved to the archive, 43efe7de); 79 open.

## Contains
Critical/high tickets (status parcatum, parked, unless noted):
- chorda: four memory defects (fissio_chorda over-read; i32 wrap in
  duplicare/substituere/concatenare)
- uri: uri_parse finds the scheme by '://' anywhere; uri_resolvere
  fails 16 of 47 RFC 3986 5.4 cases
- fasti: Unix epoch 1980 instead of 1970; fasti_ad_iso(fasti_nunc)
  local time with 'Z'; scribere_diem without bounds
- tempus: interpolare_angulum range; interpolare_colorem UB;
  circumvolvere hangs; exspectare_quadrum f64-to-i32 conversion
- xml + plist: whitespace-only text lost; unbounded recursion; empty
  attribute unreadable (clausum, closed)
- via_normalizare mishandles '..'; delineare unsigned interpolate
- organum_legere: unbounded sprintf into fixed 256-byte stack buffers
- friatio SHA-1/SHA-256 addere wrap; NIHIL+0 UB; sigillum_finire
  leaves massa_mensura at 64
- url + base64 + http: i32 size wraps; http Location over-read and
  '://' in the query treated as absolute
- stml + stml_macros: pretty-printing loses spaces; unbounded
  recursion; empty template argument NULL dereference
- miscellaneous high: filum_arborem_delere follows a symlink;
  multipart boundary independent of seed; tabula_dispersa tombstones;
  capsula index overrun; numerus_romanus_exprimere invalid C
- FAQ wave II: arbor_syntaxis '...' never stops; arbor2_glr P17;
  vicus_applicatio overruns and hangs; image/thesaurus/praeconium wraps
- sanitizer sweep: UB in insula.c:552, diurna.c:228, nuntium.c:762 and
  in the probatio_tempus suite; slow suites to re-run
- html round trip broken: emit(parse(x)) != x for a mutated input;
  probe probationes/fixa/sondae_auditus/html_rotunda.c (780 bytes)
Per-library medium/low tickets, each titled "<unit>: N medium, M low,
K proposed tests (audit 2026-10-18)": aedilis, aemulator, base64,
canon, capsula, chorda, chorda_aedificator, componens, credo,
css_lexema, delineare, dithering, entitas, eventus_stml, fasti, filum,
flatura, fractio, friatio, html_lexema, http, imago_opus, imago_png,
insula, internamentum, iter_directoria, json, lapifex_generare, magnus,
manus_ludus, mensura, multipart, numerus_romanus, organum_montatio,
pictor_applicatio, pictor_componentia, pictor_documentum, plist,
provenientia, pseudoterminale, reactor, registrum_commandi, runae,
scriba_applicatio, scrinium, sigillum, silex, stml, stml_macros,
tabellarius, tabula_characterum, tabula_dispersa, tempus, terminale,
thema, tls, uri, url, utf8, vates, via, vicus_applicatio, vim, volumen,
widget (all parked); arbor2_expandere, arbor2_glr, arbor2_lexema,
arbor2_token, arbor_lexema, arbor_syntaxis, xml (closed).

## Original (Latin)
titulus: audit bibliothecarum 2026-10-18: vitia confirmata (critica + alta) - sondae in build/sonda/, relatio plena in artefacto

corpus: Audit nocturnus multi-agens (Franus 2026-10-17 permisit; quinta). Inventa CONFIRMATA per sondas exsecutabiles (tools/sonda.sh: bibliotheca vera sub ASan+UBSan) et iterum cursa a recensore altero: domain audit 22 bibliothecarum (197 confirmata: 8 critica, 29 alta) + refutatio inventorum FAQ (62 confirmata: 3 critica, 8 alta). Hic parca filia per bibliothecam (critica + alta tantum); media/humilia in relatione. NIHIL in codice bibliothecarum mutatum - Franus eligit quae emendentur. Sondae: build/sonda/<unitas>_*.c (./tools/sonda.sh VIA iterum currit). Data: scratchpad dominium_res.json, refutatio_res.json.

## Audit (2026-12-15)
verdict: partly done
evidence: the 'build/sonda/' paths in the title and body are out of
  date (the 2026-10-19 note moved the probes);
  probationes/fixa/sondae_auditus/ now holds 368 files and
  tools/sonda.sh exists. Of the children checked tonight, the chorda,
  tempus, organum, friatio and delineare defects still show in the
  code, the porta_linux and fasti-epoch items are fixed, uri mostly
  fixed (see those drafts). The other children were not checked.
suggest: keep as the parent; rewrite the title to name
  probationes/fixa/sondae_auditus/ instead of build/sonda/
