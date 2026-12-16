<!-- issue 00375 | source: tabularium 01M5ACHSKTCGKXVS71FEBPJEPW | written 2026-12-15 -->
# FAQ findings wave II: arbor_syntaxis '...' never stops; arbor2_glr P17 shares fork state; vicus_applicatio overruns and hangs; image/thesaurus/praeconium wraps

slug: faq-wave-two-critical-high-findings
tabularium id: 01M5ACHSKTCGKXVS71FEBPJEPW
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, arbor_syntaxis, arbor2_glr, vicus, imago, memoria, critica
anchored to: lib/arbor_syntaxis.c, lib/vicus_applicatio.c,
  lib/arbor2_glr.c
within: "Library audit of 2026-10-18: confirmed defects (critical and
  high)" (parked)
blocked by / blocks / follows / relates to: none
signature: Opus 5.5

## Description
Refutation pass over the wave II FAQ findings (probes, a second
reviewer): 88 of 96 confirmed (3 critical, 9 high). Critical and high:

[critical] arbor_syntaxis [the C syntax tree parser]: variadic
prototypes ('...') - no handling of ARBOR_LEXEMA_ELLIPSIS
(lib/arbor_syntaxis.c:5363, the translation-unit loop): the parser
never stops and memory grows without limit. Probably the cause of
probatio_arbor_syntaxis using 49 GB compressed on 2026-10-19 (Fran saw
10-50 GB in the arbor tests). build/sonda/arbor_syntaxis_*.c.

[critical] arbor2_glr: P17 (statement_list -> statement_list
statement) grows the Xar [growable array] CORPUS in place, shared
between GLR forks - an ambiguous statement is written once per
surviving interpretation (lib/arbor2_glr.c:5968).
build/sonda/arbor2_glr_r7.c.

[critical] vicus_applicatio responsum_aptare [fit the response]: the
buffer is mensura*2 + w*4 + 64, layout with a hanging indent is ~4x -
a write past the allocation (lib/vicus_applicatio.c:385-387, 159).
build/sonda/vicus_applicatio_r2*.

[high] vicus_applicatio responsum_disponere [lay out the response]:
indent+marker >= width -> infinite loop (vicus_applicatio.c:335-343).
build/sonda/vicus_applicatio_r1.c. (A candidate for vicus's 4 GB -
to be looked into.)

[high] vicus: after a resize the stack window is mounted with its
creation size (lib/vicus.c:2397-2413).

[high] arbor_lexema_omnia [lex everything] stops at the first ERROR
(line continuation, \f \v, bytes >= 0x80) - the promised EOF never
comes, the rest is lost (arbor_lexema.c:1298).

[high] arbor2_expandere RESET_PER_PARSE: included_viae is overwritten
by a nested processare -> a double include again, a self-including
header until stack overflow (arbor2_expandere.c:2196-2199).

[high] imago_opus: max * SCALE_FP_ONE overflows s32 for a limit >=
32768 (imago_opus.c:402, 488). [high] imago_png: (1 + width*4) * height
overflows i32 -> a small buffer, memcpy past it (imago_png.c:179).

[high] flatura/git [inflate/git]: the growing window in
_zlib_e_sarcina grows only on INCOMPLETUS [incomplete], which flatura
never returns - objects > 64 KB in a pack cannot be read
(lib/git.c:954).

[high] praeconium_via: RHUBARB_COLLOQUIA="" -> the buffer sized from
strlen("") but HOME + a long path is written (praeconium.c:25-39).

[high] thesaurus_aperire [open the store]: the guard strlen(radix)+128
< 512 lets sprintf write 521 characters into the 512-byte buffer
(thesaurus.c:352).

Data: scratchpad refutatio2_res.json; medium/low in the report.

## Notes
- 2026-10-19: the arbor_syntaxis ('...') and arbor2_glr (P17) findings
  are MOOT - the code was moved into archivum/ (43efe7de), and the
  defects are named in archivum/CLAUDE.md. The rest (vicus_applicatio,
  vicus, imago_opus, imago_png, git/flatura, praeconium, thesaurus)
  remain live and open.

## Original (Latin)
titulus: unda II inventorum FAQ: arbor_syntaxis '...' numquam sistit et memoriam sine fine auget (XLIX G observati); arbor2_glr P17 statum furcarum communicat; vicus_applicatio aptare ultra alveum scribit et disponere pendet; imago_png/imago_opus/thesaurus/praeconium involutiones

corpus: Refutatio inventorum undae II FAQ (sondae, recensor alter): 88 ex 96 confirmata (III critica, IX alta). Critica et alta:
[critical] arbor_syntaxis: prototypa variadica ('...') - nulla tractatio ARBOR_LEXEMA_ELLIPSIS (lib/arbor_syntaxis.c:5363 cyclus unitatis translationis): parsator numquam sistit, memoria sine limite crescit. Verisimiliter causa probatio_arbor_syntaxis XLIX G compressorum 2026-10-19 (Franus vidit 10-50 G in probationibus arbor). build/sonda/arbor_syntaxis_*.c.
[critical] arbor2_glr: P17 (statement_list -> statement_list statement) Xar CORPUS in loco auget, inter furcas GLR communicatum - sententia ambigua semel per interpretationem superstitem scribitur (lib/arbor2_glr.c:5968). build/sonda/arbor2_glr_r7.c.
[critical] vicus_applicatio responsum_aptare: alveus mensura*II + w*IV + LXIV, dispositio cum indentatione pendente ~IV x - scriptura ultra allocationem (lib/vicus_applicatio.c:385-387, 159). build/sonda/vicus_applicatio_r2*.
[high] vicus_applicatio responsum_disponere: indentatio+signum >= latitudo -> cyclus infinitus (vicus_applicatio.c:335-343). build/sonda/vicus_applicatio_r1.c. (Candidatus pro vicus IV G - inspiciendum.)
[high] vicus: fenestra acervi post mutationem magnitudinis cum magnitudine creationis montatur (lib/vicus.c:2397-2413).
[high] arbor_lexema_omnia ad primum ERROR sistit (continuatio linea, \f \v, octeti >= 0x80) - EOF promissum numquam venit, reliquum amittitur (arbor_lexema.c:1298).
[high] arbor2_expandere RESET_PER_PARSE: included_viae a processare nidificato obruitur -> include duplex iterum, caput se includens usque ad stack overflow (arbor2_expandere.c:2196-2199).
[high] imago_opus: max * SCALE_FP_ONE s32 involvitur pro limite >= 32768 (imago_opus.c:402, 488). [high] imago_png: (1 + latitudo*4) * altitudo i32 involvitur -> alveus parvus, memcpy ultra (imago_png.c:179).
[high] flatura/git: fenestra crescens _zlib_e_sarcina solum in INCOMPLETUS crescit, quod flatura numquam reddit - obiecta > 64 KB in pack legi nequeunt (lib/git.c:954).
[high] praeconium_via: RHUBARB_COLLOQUIA="" -> alveus ex strlen("") sed HOME + via longa scribitur (praeconium.c:25-39).
[high] thesaurus_aperire: custodia strlen(radix)+128 < 512 sinit sprintf 521 characterum in alveum DXII (thesaurus.c:352).
Data: scratchpad refutatio2_res.json; media/humilia in relatione.

## Audit (2026-12-15)
verdict: partly done
evidence: rhubarb dd41b2c2e. Gone from lib/ (now only under
  archivum/lib/): arbor_syntaxis.c, arbor2_glr.c, arbor_lexema.c,
  arbor2_expandere.c - so the arbor_lexema and arbor2_expandere items
  are moot too, like the two the note names. Fixed: git/flatura -
  flatura now returns FLATURA_STATUS_INCOMPLETUS (lib/flatura.c:1357,
  1586) and lib/git.c:956 grows the window on it; thesaurus - paths now
  built with _viam_iungere into VIA_MAXIMA buffers
  (lib/thesaurus.c:91-109, 192). Still as described: praeconium_via
  sizes the buffer from strlen(RHUBARB_COLLOQUIA) + 64, and when that
  variable is "" writes HOME + "/.rhubarb/colloquia/eventa.jsonl"
  into it (lib/praeconium.c:24-40); vicus_applicatio responsum_aptare
  still allocates mensura*2 + w*4 + 64 (lib/vicus_applicatio.c:440-
  442); imago_opus still computes max * SCALE_FP_ONE
  (lib/imago_opus.c:402-403); imago_png still (1 + latitudo*canales) *
  altitudo in i32 (lib/imago_png.c:179-180). Not checked: the
  responsum_disponere loop (now ~lib/vicus_applicatio.c:271-350) and
  the vicus.c resize item. No probe re-run.
suggest: rewrite - keep vicus_applicatio (both), vicus resize,
  imago_opus, imago_png, praeconium; drop arbor_*, git/flatura,
  thesaurus
