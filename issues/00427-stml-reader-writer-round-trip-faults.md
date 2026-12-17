<!-- issue 00427 | source: tabularium 01M5AJSEFSY1424EW60D21YKP5 | written 2026-12-15 -->
# stml: eighteen medium and four low-severity findings, eight proposed tests (library audit of 2026-10-18)

slug: stml-reader-writer-round-trip-faults
tabularium id: 01M5AJSEFSY1424EW60D21YKP5
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, stml, media
within: Library audit of 2026-10-18: confirmed defects (critical +
  high); probes in build/sonda/, full report in an artifact
  (parcatum, parked)

## Description
Several lines in the original are cut short mid-word; "[breaks off]"
marks each place.

Medium-severity findings [media] (18):

- stml_legere / stml_scribere [read / write] (raw content): re-run:
  status=4, valor [value] empty, written back as "<T!/>". The writer
  emits "<T!></Tx></T>" and its own reader rejects it with
  relectum_status=4 [re-read status]. The contr[breaks off]
  (lib/stml.c:1823-1847)
- stml_legere (opening tag): re-run: status 0, successus 1, and a
  corrupted tree. 'caf' gets text "é>x" plus a trailing sibling "é>".
  'a' gets text "+b>x". href="x" gets text ".y>t". href="http" ge[breaks
  off] (lib/stml.c:1170-1174 and lib/stml.c:535-549)
- stml_legere (closing tag): re-run: status=0 for all five. The junk
  after the closing name becomes a sibling text node ("x>", "b=\"c\">"),
  and the writer invents the missing '>' ("<a>t</a>", "<T!/>"
  (lib/stml.c:1018-1028)
- stml_textus_valor [text value]: re-run: "alpha\n beta" becomes
  "alpha beta", "x\n y" becomes "x y", and the long line GAINS "\n "
  from the re-wrap. fluxus [the flow form] stays stable while valor
  does not (lib/stml.c:7968, where _fluxu_evasum_scribere joins line
  runs, and lib/stml.c:7538-7585, where _textum_refluere_conari
  re-wraps)
- stml_commentum_creare + stml_scribere [create a comment, then
  write]: re-run: the writer emits "<r><!--a-->b--></r>". Re-reading
  gives status=0 with comment "a" plus text "b-->", a silent change of
  content (lib/stml.c:8998-9004, comment emission; lib/stml.c:6390,
  creation)
- stml_transclusionem_creare + stml_scribere [create a transclusion,
  then write]: re-run. "x>>y" is written "<<x>>y>>" and re-read with
  status 0 as transclusion "x" plus text "y>>". " sp " is re-read as
  "sp". Both changes are silent (lib/stml.c:9044-9050, the writer is
  verbatim; the reader trims at lib/stml.c:1622 and 1659-1664)
- stml_elementum_creare + stml_scribere [create an element, then
  write]: re-run. "a b" is written <a b/> and re-read with status 0 as
  element 'a' with boolean attribute 'b' (silent). "" is written "</>",
  the anonymous CLOSE tag, w[breaks off] (lib/stml.c:6204, no
  validation of the title [tag name]; lib/stml.c:8673-8679 and
  8744-8747, an empty title emits '</>')
- stml_attributum_addere [add an attribute]: re-run: VERUM [true] in
  all four cases. '.k' is written '<a .k="v"/>' and the re-read gives
  status 4 with junk text. The quoted value gives the same result. A
  NIHIL [null] titulus is dro[breaks off] (lib/stml.c:6415-6442, no
  name or value validation; writer lib/stml.c:6640-6643)
- stml_duplicare / stml_duplicare_superficialiter [deep copy / shallow
  copy]: re-run: the clone has attributa=0x0 and liberi=0x0 [no
  attributes and no children arrays], and every mutator returns
  FALSUM. A shallow clone can never take children. Serialization of
  cl[breaks off] (lib/stml.c:6101-6129 and lib/stml.c:6132-6161)
- stml_lexemata_colligere / stml_legere (extents) [collect tokens /
  read]: re-run. The offsets index the internal LF-canonicalized
  buffer. In the caller's input, node b [6,14) reads " <b>x</b" and
  node c [17,21) reads " <[breaks off] (lib/stml.c:2053,
  stml_lexemata_colligere, and lib/stml.c:4534, stml_legere)
- stml_legere (capture operators): re-run: status 0 everywhere. The
  writer invents the missing '=>' and '>' ("<= s =>y", "<) z>"). The
  under-satisfied forms round-trip byte-exact, with a captor [the
  capturing node] tha[breaks off] (lib/stml.c:947-951 and 986-989,
  where the terminators are optional; lib/stml.c:4245-4495, where
  capture processing never sets an error)
- stml_legere (doctype dispatch): re-run: "<!D><a/>b><c/>" gives status
  0 and is written "<!DOCTYPE ><c/>". The element <a/> and the text 'b'
  are swallowed silently (lib/stml.c:1896-1899 and lib/stml.c:846)
- stml_titulos_capere / stml_titulum_removere [get labels / remove a
  label] vs stml_titulos_numerus / stml_titulum_habet [count labels /
  has label]: re-run: numerus=2, capere returns 1 element ("x\ty"),
  habet(x)=1 and habet(y)=1, but removere("x") return[breaks off]
  (lib/stml.c:9340 and 9495 vs lib/stml.c:9226-9241)
- stml_titulum_commutare / stml_titulum_addere [toggle a label / add a
  label]: re-run. commutare("p q") returns VERUM, but habet("p q") is
  then FALSUM (numerus=2). addere("") returns VERUM, but habet("") is
  FALSUM. On the attrib[breaks off] (lib/stml.c:9395-9400, 9444-9461,
  9597-9606)
- An empty attribute value v="" is interned to NIHIL; capere [get]
  reports it absent, the writer emits a bare 'v', which reads back as
  "true"; stml_attributum_addere(...,"v","") has the same fault
  (lib/stml.c:679-680)
- Sandwich capture (<= tag =>) silently drops comments between the
  tag and the next captee [the captured node] (lib/stml.c:4444-4456)
- The StmlLexema [token] header says 'valor' carries the semantic
  value with entities decoded, but stml_lexemata_colligere copies the
  raw source slice for text tokens (include/stml.h:326-328 vs
  lib/stml.c:1774-1775, 2092)
- With an empty labels value (labels="" parsed to NIHIL),
  stml_titulum_addere adds a duplicate 'labels' attribute on each
  call, returns VERUM, and habet stays FALSUM; removing the last label
  writes labels= (lib/stml.c:9395-9400, the 'no labels attribute'
  branch of addere; lib/stml.c:9559-9571, removere's empty chorda
  [string])

Low-severity findings [humilia] (4):

- stml_legere: re-run: the child process exits with status 1 after
  printing 'ALLOCATIO PISCINAE FRACTA: sonda (indigentia ...)' [pool
  allocation failed: probe (shortfall ...)]. stml_legere never returns
  (lib/stml.c:4578-4583, the only MEMORIA [out-of-memory] site,
  unreachable for exhaustion; allocation sites such as lib/stml.c:2197,
  6064, 6197 use the fatal piscina_allocare)
- stml_liberum_addere [add a child]: re-run: both calls return VERUM.
  stml_maiores [ancestors] grows a Xar [growable array] without bound
  ('xar: tabula segmentorum exhausta' [segment table exhausted]
  repeated) until SIGALRM (14). stml_scribere of the self-parented
  n[breaks off] (lib/stml.c:6486-6513; loop at lib/stml.c:5694-5699)
- stml_textus_internus [inner text]: re-run: "x&y" (entities decoded;
  the comment is omitted, which is consistent with textContent)
  (include/stml.h:392-396 vs lib/stml.c:4879-4880)
- stml_titulum_removere: re-run: chorda_est_internata(labels valor) =
  0. The value is a raw piscina [arena] chorda with mensura [length] 0
  and a 1-byte datum (lib/stml.c:9559-9571)

Proposed tests [probationes propositae] (8; cases that behave
correctly but are not tested):

- stml_lexemata_colligere / stml_legere: every truncation prefix of a
  construct-rich document (raw, capture, fragment, augmentation,
  attribute-element, multiline[breaks off]
- stml_crudi_sequentia_est / stml_crudi_terminator_est /
  stml_crudi_terminatorem_fert: the invariant terminator_est ==
  (sequentia_est && fuga == 0) over random strings; boundaries positus
  == mensura and posi[breaks off]
- stml_legere / stml_scribere: embedded NUL bytes in text, attribute
  value, raw content and comment: byte-exact round trip, and valor
  lengths include t[breaks off]
- stml_duplicare: scribere(dup) == scribere(orig) in both fidelity and
  pretty mode across the 13 shapes (fragment, fragment captor,
  augmen[breaks off]
- stml_scribere (hand-built trees): adjacent text siblings, an empty
  text node, a text '\n' alone, and a childless ANTE captor before a
  sibling: bytes stabl[breaks off]
- stml_attributum_capere / stml_attributum_habet: tombstone '<@m=/>'
  (capere NIHIL, habet FALSUM); attribute-element after a
  non-attribute child and with multiple text ch[breaks off]
- stml_liberum_ad_indicem / stml_ultimus_liberum / stml_frater_prior /
  stml_index_inter_fratres: index 0xFFFFFFFF; a node with no children
  (numerus-1 wraps under unsigned i32); first child; no parent; stale
  parens [parent] aft[breaks off]
- stml_legere (multiline '<tag\>'): an interior space-only line, mixed
  tab/space prefixes, content on the tag line, an inline child, a
  capture, the '\!' ord[breaks off]

Probes [sondae]: build/sonda/stml_*.c (run with ./tools/sonda.sh VIA).
Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: stml: 18 media, 4 humilia, 8 probationes propositae (audit 2026-10-18)

corpus:
MEDIA (18):
- stml_legere / stml_scribere (raw content): I re-ran it: status=4, valor empty, written back as "<T!/>". The writer emits "<T!></Tx></T>" and its own reader rejects it with relectum_status=4. The contr (lib/stml.c:1823-1847)
- stml_legere (opening tag): I re-ran it: status 0, successus 1, and a corrupted tree. 'caf' gets text "é>x" plus a trailing sibling "é>". 'a' gets text "+b>x". href="x" gets text ".y>t". href="http" ge (lib/stml.c:1170-1174 and lib/stml.c:535-549)
- stml_legere (closing tag): I re-ran it: status=0 for all five. The junk after the close name becomes a sibling text node ("x>", "b=\"c\">"), and the writer invents the missing '>' ("<a>t</a>", "<T!/>" (lib/stml.c:1018-1028)
- stml_textus_valor: I re-ran it: "alpha\n beta" becomes "alpha beta", "x\n y" becomes "x y", and the long line GAINS "\n " from the re-wrap. fluxus stays stable while valor does not (lib/stml.c:7968 (_fluxu_evasum_scribere joins line runs) and lib/stml.c:7538-7585 (_textum_refluere_conari re-wraps))
- stml_commentum_creare + stml_scribere: I re-ran it: the writer emits "<r><!--a-->b--></r>". Reread gives status=0 with comment "a" plus text "b-->", a silent change of content (lib/stml.c:8998-9004 (comment emission); lib/stml.c:6390 (creation))
- stml_transclusionem_creare + stml_scribere: I re-ran it. "x>>y" is written "<<x>>y>>" and reread with status 0 as transclusion "x" plus text "y>>". " sp " is reread as "sp". Both changes are silent (lib/stml.c:9044-9050 (writer verbatim); reader trims at lib/stml.c:1622 and 1659-1664)
- stml_elementum_creare + stml_scribere: I re-ran it. "a b" is written <a b/> and reread with status 0 as element 'a' with boolean attribute 'b' (silent). "" is written "</>", the anonymous CLOSE tag, w (lib/stml.c:6204 (no title validation); lib/stml.c:8673-8679 and 8744-8747 (empty title emits '</>'))
- stml_attributum_addere: I re-ran it: VERUM in all four cases. '.k' is written '<a .k="v"/>' and the reread gives status 4 with junk text. The quoted value gives the same result. A NIHIL titulus is dro (lib/stml.c:6415-6442 (no name or value validation); writer lib/stml.c:6640-6643)
- stml_duplicare / stml_duplicare_superficialiter: I re-ran it: the clone has attributa=0x0 and liberi=0x0, and every mutator returns FALSUM. A shallow clone can never take children. Serialization of cl (lib/stml.c:6101-6129 and lib/stml.c:6132-6161)
- stml_lexemata_colligere / stml_legere (extents): I re-ran it. The offsets index the internal LF-canonicalized buffer. In the caller's input, node b [6,14) reads " <b>x</b" and node c [17,21) reads " < (lib/stml.c:2053 (stml_lexemata_colligere) and lib/stml.c:4534 (stml_legere))
- stml_legere (capture operators): I re-ran it: status 0 everywhere. The writer invents the missing '=>' and '>' ("<= s =>y", "<) z>"). The under-satisfied forms round-trip byte-exact, with a captor tha (lib/stml.c:947-951 and 986-989 (terminators optional); lib/stml.c:4245-4495 (capture processing never sets an error))
- stml_legere (doctype dispatch): I re-ran it: "<!D><a/>b><c/>" gives status 0 and is written "<!DOCTYPE ><c/>". The element <a/> and the text 'b' are swallowed silently (lib/stml.c:1896-1899 and lib/stml.c:846)
- stml_titulos_capere / stml_titulum_removere vs stml_titulos_numerus / stml_titulum_habet: I re-ran it: numerus=2, capere returns 1 element ("x\ty"), habet(x)=1 and habet(y)=1, but removere("x") return (lib/stml.c:9340 and 9495 vs lib/stml.c:9226-9241)
- stml_titulum_commutare / stml_titulum_addere: I re-ran it. commutare("p q") returns VERUM, but habet("p q") is then FALSUM (numerus=2). addere("") returns VERUM, but habet("") is FALSUM. On the attrib (lib/stml.c:9395-9400, 9444-9461, 9597-9606)
- Empty attribute value v="" is interned to NIHIL; capere reports it absent, writer emits bare 'v', which reads back as "true"; stml_attributum_addere(...,"v","") has the same fault (lib/stml.c:679-680)
- Sandwich capture (<= tag =>) silently drops comments between the tag and the next captee (lib/stml.c:4444-4456)
- StmlLexema header says 'valor' carries the semantic value with entities decoded, but stml_lexemata_colligere copies the raw source slice for text tokens (include/stml.h:326-328 vs lib/stml.c:1774-1775, 2092)
- With an empty labels value (labels="" parsed to NIHIL), stml_titulum_addere adds a duplicate 'labels' attribute each call, returns VERUM, and habet stays FALSUM; removing the last label writes labels= (lib/stml.c:9395-9400 (addere 'no labels attribute' branch); lib/stml.c:9559-9571 (removere empty chorda))

HUMILIA (4):
- stml_legere: I re-ran it: the child exits with status 1 after printing 'ALLOCATIO PISCINAE FRACTA: sonda (indigentia ...)'. stml_legere never returns (lib/stml.c:4578-4583 (the only MEMORIA site, unreachable for exhaustion); allocation sites e.g. lib/stml.c:2197, 6064, 6197 use the fatal piscina_allocare)
- stml_liberum_addere: I re-ran it: both calls return VERUM. stml_maiores grows a Xar without bound ('xar: tabula segmentorum exhausta' repeated) until SIGALRM (14). stml_scribere of the self-parented n (lib/stml.c:6486-6513; loop at lib/stml.c:5694-5699)
- stml_textus_internus: I re-ran it: "x&y" (entities decoded; the comment is omitted, which is consistent with textContent) (include/stml.h:392-396 vs lib/stml.c:4879-4880)
- stml_titulum_removere: I re-ran it: chorda_est_internata(labels valor) = 0. The value is a raw piscina chorda with mensura 0 and a 1-byte datum (lib/stml.c:9559-9571)

PROBATIONES PROPOSITAE (8; casus recte se gerentes sed non probati):
- stml_lexemata_colligere / stml_legere - every truncation prefix of a construct-rich document (raw, capture, fragment, augmentation, attribute-element, multiline
- stml_crudi_sequentia_est / stml_crudi_terminator_est / stml_crudi_terminatorem_fert - the invariant terminator_est == (sequentia_est && fuga == 0) over random strings; boundaries positus == mensura and posi
- stml_legere / stml_scribere - embedded NUL bytes in text, attribute value, raw content and comment: byte-exact round trip, and valor lengths include t
- stml_duplicare - scribere(dup) == scribere(orig) in both fidelity and pretty mode across the 13 shapes (fragment, fragment captor, augmen
- stml_scribere (hand-built trees) - adjacent text siblings, an empty text node, a text '\n' alone, and a childless ANTE captor before a sibling: bytes stabl
- stml_attributum_capere / stml_attributum_habet - tombstone '<@m=/>' (capere NIHIL, habet FALSUM); attribute-element after a non-attribute child and with multiple text ch
- stml_liberum_ad_indicem / stml_ultimus_liberum / stml_frater_prior / stml_index_inter_fratres - index 0xFFFFFFFF; a node with no children (numerus-1 wraps under unsigned i32); first child; no parent; stale parens aft
- stml_legere (multilinea '<tag\>') - an interior space-only line, mixed tab/space prefixes, content on the tag line, an inline child, a capture, the '\!' ord

Sondae: build/sonda/stml_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: still valid (spot-checked only)
evidence: of the 22 findings only three were looked at. The comment
  writer (lib/stml.c about 9317-9323) still emits "<!--", the value
  and "-->" with no escaping, so the "b-->" finding stands. Sandwich
  capture code is still present (lib/stml.c:1030, 2808, 4615).
  stml_duplicare_superficialiter now sets `nodus->attributa = NIHIL; /*
  pigra: vide ATTRIBUTA PIGRA */` (lazy attributes), so the
  shallow-clone finding may have changed; not tested. Line numbers in
  the ticket have drifted by several hundred lines.
suggest: rewrite (re-run build/sonda/stml_*.c and split the
  confirmed findings into separate tickets; 22 findings in one ticket
  is hard to close)
