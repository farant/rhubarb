<!-- issue 00417 | source: tabularium 01M5AJQS9J4Q0GZECSQM2W1089 | written 2026-12-15 -->
# plist: five medium and eight low findings, ten proposed tests (library audit of 2026-10-18)

slug: plist-audit-findings
tabularium id: 01M5AJQS9J4Q0GZECSQM2W1089
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-30
tags: audit, plist, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
plist is the Apple property-list (XML plist) reader and writer. "Re-run"
means the auditor ran the probe a second time to confirm; plutil and
Python's plistlib were used as oracles.

MEDIUM (5):
- plist_scribere [write]: the writer emits <data/>. plutil -lint:
  'Encountered empty <data> on line 6'. plistlib accepts it. Status 0,
  and the house reader round-trips it (aequalis [equal] = 1), so G4
  hides the defect. (lib/plist.c:432-441)
- plist_scribere: re-run: scribere=0 for all four. plutil -lint:
  'Unable to convert string to correct encoding'. plistlib: ExpatError
  not well-formed. (U+FFFE: plutil OK, expat rejects.) (lib/plist.c:
  339-356 (_signum_vetitum [forbidden character]), :376, :482)
- plist_legere [read]: re-run: status 0 with fabricated NULs. QQ==QUJD
  gives D[6] 41 00 00 41 42 43; QQ=A and QQ=Q give D[2] 41 00.
  (lib/base64.c:~207-235 (handling of '=' in c/d), :60-72 (padding
  count); reached via lib/plist.c:821)
- plist_legere: re-run: status 0, giving S[2] "ac", key "ac", and B:1
  for both <true> cases. (lib/plist.c:757-769 (string/true/false),
  :774/:786/:798/:812 (other scalars), :920 (key))
- plist_legere: re-run with -nudus [bare, no sanitizers]: N=5000 0.32
  s, N=20000 6.46 s (4x keys, 20x time). An equivalent 40000-element
  ARRAY of the same size parses in 0.06 s, which isolates the cost to
  the dict path. In m... (cut off in the original). (lib/plist.c:919 ->
  :167-175)

LOW (8):
- plist_scribere / plist_aequalis: re-run: all three modes
  stack-overflow under ASan (recursion at plist.c:324/:302,
  tabula_dispersa via _nodum_ex_valore). (lib/plist.c:162-183 /
  :195-206 (no ancestry check), :497 and :452 (writer recursion),
  :302/:324 (aequalis recursion))
- plist_aequalis: re-run: aequalis(nan, nan, same pointer)=0,
  aequalis(self)=0, aequalis(lectum [what was read])=0.
  (lib/plist.c:285-286)
- plist_legere / plist_scribere: re-run: 'ALLOCATIO PISCINAE FRACTA:
  parva (indigentia 4104)' ['pool allocation failed: small (needed
  4104)'] and process exit 1. PLIST_ERROR_MEMORIA is unreachable, and
  the NIHIL checks after allocations are dead code. (lib/plist.c:31,
  :671; lib/piscina.c:217-222 (exire(I)) [exit(1)])
- plist_scribere_plagulam [write to file]: re-run: redde [return] = 0,
  status=0 in all three cases. (lib/plist.c:589-595)
- plist_legere: re-run: ante_radicem [before the root], post_radicem
  [after the root], post_radicem_plist2 and nul_post all give status 0
  with root S[1]:a. (lib/xml.c:~1476-1600 (pre-root skip, no post-root
  check); used at lib/plist.c:970)
- plist_legere: re-run: status 0 with literal "&#65;", "&#x41;",
  "&foo;", "a & b". (lib/xml.c (the unrecognized-entity branch of
  _legere_textus; the spec cites :951-957))
- plist_legere: re-run: status 0, giving S[3] a\x01b and a\x00b.
  Writing them back gives SIGNUM (9), so read-modify-write cannot save
  such a file. (lib/plist.c:759-760 (no C0 check on read); xml
  _legere_textus accepts any byte)
- plist_legere: re-run: semita [error path] = plist/key[0]; key_key
  gives plist/key[0]/key with causa 'elementum ignotum' ['unknown
  element']; nested gives plist/array[0]/key[0]/sordes (the dict
  segment is missing). (lib/plist.c:895-896, :913)

PROPOSED TESTS (10; cases that behave correctly but are not tested):
- plist_legere: duplicate keys in one dict (a=1, b=2, a=3)
- plist_legere: <integer> beyond S64 or in hex: 0x1F,
  9223372036854775808, 18446744073709551615
- plist_legere: <real> hex float 0x1p3 and <date> with a +HH:MM offset
- plist_scribere: DIES [date] year 0000 and 0999
- plist_legere: CDATA section, duplicated version attribute,
  'bplist15' and the 7-byte 'bplist0' magic
- plist_scribere / plist_legere: raw CR and CRLF in strings and keys
- plist_dictio_ponere / plist_chordam_creare: caller buffer aliasing
  (key stored by reference)
- plist_aequalis: -0.0 against +0.0, veritas [boolean] 2 against 1,
  INTEGER 1 against REALIS 1.0
- plist_legere: <data> that is whitespace only, and non-zero padding
  bits (QR==)
- plist_legere_plagulam [read from file]: missing file against
  directory against empty file

Probes [sondae]: build/sonda/plist_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
- 2026-10-30: (xml_arbor P15, Friday) plist migrated to
  xml_documentum.h (a strict XML 1.0 reader). SOLVED by the migration:
  text before/after the root (now an XML error); references
  &#65; / &foo; / 'a & b' (decoded or errors, never literal); C0 and NUL
  in text being read (XML Char -> error); CDATA (tested, G2b). A direct
  writer (the old form, byte for byte) plus PLIST_PROFUNDITAS_MAXIMA
  [maximum depth] 512 in reader and writer: the writer's cycle (a list
  that contains itself) and unbounded recursion are solved (G8).
  aequalis still does not guard against a cycle. REMAINING: empty
  <data/> (plutil warns), base64 '=' in the middle, dict O(n^2),
  aequalis on nan / on itself, piscina exire(I) [the pool exits the
  process], semita without 'dict', scribere_plagulam status. The
  plist_* probes remain (the parked item stays open).

## Original (Latin)
titulus: plist: 5 media, 8 humilia, 10 probationes propositae (audit 2026-10-18)

corpus: MEDIA (5):
- plist_scribere: The writer emits <data/>. plutil -lint: 'Encountered empty <data> on line 6'. plistlib accepts it. Status 0, and the house reader round-trips it (aequalis=1), so G4 hides the defect. (lib/plist.c:432-441)
- plist_scribere: Re-run: scribere=0 for all four. plutil -lint: 'Unable to convert string to correct encoding'. plistlib: ExpatError not well-formed. (U+FFFE: plutil OK, expat rejects.) (lib/plist.c:339-356 (_signum_vetitum), :376, :482)
- plist_legere: Re-run: status 0 with fabricated NULs. QQ==QUJD gives D[6] 41 00 00 41 42 43; QQ=A and QQ=Q give D[2] 41 00. (lib/base64.c:~207-235 (c/d '=' handling), :60-72 (padding count); reached via lib/plist.c:821)
- plist_legere: Re-run: status 0, giving S[2] "ac", key "ac", and B:1 for both <true> cases (lib/plist.c:757-769 (string/true/false), :774/:786/:798/:812 (other scalars), :920 (key))
- plist_legere: Re-run with -nudus: N=5000 0.32 s, N=20000 6.46 s (4x keys, 20x time). An equivalent 40000-element ARRAY of the same size parses in 0.06 s, which isolates the cost to the dict path. In m (lib/plist.c:919 -> :167-175)

HUMILIA (8):
- plist_scribere / plist_aequalis: Re-run: all three modes stack-overflow under ASan (plist.c:324/:302 recursion, tabula_dispersa via _nodum_ex_valore) (lib/plist.c:162-183 / :195-206 (no ancestry check), :497 and :452 (writer recursion), :302/:324 (aequalis recursion))
- plist_aequalis: Re-run: aequalis(nan,nan same ptr)=0, aequalis(self)=0, aequalis(lectum)=0 (lib/plist.c:285-286)
- plist_legere / plist_scribere: Re-run: 'ALLOCATIO PISCINAE FRACTA: parva (indigentia 4104)' and process exit 1. PLIST_ERROR_MEMORIA is unreachable, and the NIHIL checks after allocations are dead code (lib/plist.c:31, :671; lib/piscina.c:217-222 (exire(I)))
- plist_scribere_plagulam: Re-run: redde=0 status=0 in all three cases (lib/plist.c:589-595)
- plist_legere: Re-run: ante_radicem, post_radicem, post_radicem_plist2 and nul_post all give status 0 with root S[1]:a (lib/xml.c:~1476-1600 (pre-root skip, no post-root check); used at lib/plist.c:970)
- plist_legere: Re-run: status 0 with literal "&#65;", "&#x41;", "&foo;", "a & b" (lib/xml.c (_legere_textus unrecognized-entity branch; spec cites :951-957))
- plist_legere: Re-run: status 0, giving S[3] a\x01b and a\x00b. Writing them back gives SIGNUM (9), so read-modify-write cannot save such a file. (lib/plist.c:759-760 (no C0 check on read); xml _legere_textus accepts any byte)
- plist_legere: Re-run: semita=plist/key[0]; key_key gives plist/key[0]/key with causa 'elementum ignotum'; nested gives plist/array[0]/key[0]/sordes (dict segment missing) (lib/plist.c:895-896, :913)

PROBATIONES PROPOSITAE (10; casus recte se gerentes sed non probati):
- plist_legere - Duplicate keys in one dict (a=1,b=2,a=3)
- plist_legere - <integer> beyond S64 or in hex: 0x1F, 9223372036854775808, 18446744073709551615
- plist_legere - <real> hex float 0x1p3 and <date> with +HH:MM offset
- plist_scribere - DIES year 0000 and 0999
- plist_legere - CDATA section, duplicated version attribute, 'bplist15' and 7-byte 'bplist0' magic
- plist_scribere / plist_legere - Raw CR and CRLF in strings and keys
- plist_dictio_ponere / plist_chordam_creare - Caller buffer aliasing (key stored by reference)
- plist_aequalis - -0.0 vs +0.0, veritas 2 vs 1, INTEGER 1 vs REALIS 1.0
- plist_legere - <data> whitespace-only and non-zero padding bits (QR==)
- plist_legere_plagulam - Missing file vs directory vs empty file

Sondae: build/sonda/plist_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: the ticket's own note of 2026-10-30 records the items solved
  by the move to xml_documentum.h (commit 815ed0ea6; lib/xml.c is
  deleted, so the xml.c references are out of date). Of the remaining
  items, checked: plist_aequalis (:268-290) still has no same-pointer
  shortcut and compares reals with ==, so nan and self still compare
  unequal; plist still allocates with the fatal piscina_allocare (:31,
  :680). Others not re-checked. No commit to plist since 2026-10-30.
  Not run.
suggest: rewrite (keep only the items the 2026-10-30 note lists as
  remaining, plus the aequalis cycle guard)
