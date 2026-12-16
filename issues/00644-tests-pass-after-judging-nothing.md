<!-- issue 00644 | source: audit of 2026-12-15 | written 2026-12-15 -->
# A test or oracle reports success when the program or corpus it needs is absent

status: open
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: high
confidence: sure
area: probationes/, xml/probationes/ (and every suite with an outside oracle or fetched corpus)
platforms: all; worst on a fresh clone and on Linux and Windows, where Fran's Mac-only programs and corpora are absent
found by: X2-outside-programs.md F2 (with F1); R03-materia-parsers.md F4; further instances found by reading while gathering (marked below)

This is a CLASS issue: one file holding every instance. Other agents
append further instances at the end.

## What is wrong

The house rule is that a test which could not run says so by exiting
2 with "NIHIL CURSUM" (nothing run), so that a gate never counts it as
a pass: "NIHIL CURSUM numquam sanitas tacita" (never a silent health),
probationes/probatio_natura_glossae.c:303. The go-oracle tests keep
the rule (probatio_http2_nexus.c:689 prints "NIHIL CURSUM: go deest"
and returns 2).

Many other tests do not. When the outside program (curl, cjpeg) or
the outside corpus (the W3C XML suite, the wild XML files, the
MusicXML and GregoBase corpora, sqlite's fts5) is missing, they print
a note such as "sectio omissa" (section skipped), "omissum" (skipped)
or "OMISSA" and return normally. The binary exits 0, and the gate
reads that as a pass, having judged nothing. The note scrolls by in
the output; nothing counts it.

A second shape: a differential test asserts only "disagreements are
at most the pinned number", so zero files judged gives zero
disagreements and a pass.

Behind both lies a missing declaration (X2 F1): the only way a test
declares a program it runs, `<aedilis instrumentum="bin/X"/>`
(include/aedilis.h:198-203), accepts house binaries under bin/ only
and refuses any other path. No test that needs go, openssl, curl,
tmux, cjpeg or bash 5.2 declares that need anywhere, so fabrica (the
build judge) cannot list or report outside needs before running, and
each test improvises its own absence handling: four different ways
across the tree (X2 F2).

## Where

Outside programs:
- `probationes/probatio_hospitium_corpus.c:736-740` (curl, X2 F2)
  `si (!filum_existit("/usr/bin/curl"))` /
  `imprimere("  NOTA: /usr/bin/curl absens - sectio omissa\n");` /
  `redde;`
- `probationes/probatio_hospitium_auxilia.c:600-604` (curl, X2 F-A),
  the same three lines; the cookie-jar section `curl_vas` passes
  without running.
- `probationes/probatio_imago_velocitas_benchmark.c:16` header:
  `cjpeg absens -> "omissum", exitus 0.`; and lines 165-169:
  `si (!r.successus || r.codex_exitus != 0)` /
  `imprimere("  omissum: cjpeg abest aut fefellit\n");` / `redde;`
  Note "aut fefellit" (or failed): a cjpeg that runs and fails is
  also turned into a pass, not only an absent one.

Outside corpora (R03 F4):
- `xml/probationes/probatio_xml_oraculum.c:208-213`
  `si (nn.xmlts_absens)` / `imprimere("  OMISSA: suite W3C abest"` /
  `" (./xml/xmlts_arcessere.sh)\n");` / ... / `redde;`
  The W3C conformance suite is fetched by hand with curl; no fabrica
  action fetches it, so on a fresh clone it is always absent.
- `xml/probationes/xml_corpus_ambulare.c:117` sets
  `numeri->xmlts_absens = !filum_existit(via);` and lines 172-178
  skip each wild-corpus file whose seal does not match with
  `numeri->omissae++;` / `perge;` (count only, no failure).
- `xml/probationes/probatio_xml_differentia.c:297`
  `CREDO_MINOR_I32 (st.discordes, (i32)PINNA_DISCORDIAE + I);`
  is the only assertion on the expat/libxml2 differential: zero files
  judged passes. The wild corpus is 7,931 paths on Fran's Mac
  (~/Documents/projects, /opt/homebrew, /System/Library); elsewhere
  none exist.
- `xml/probationes/probatio_xml_canon.c:626-630` (found while
  gathering): prints the same "OMISSA: suite W3C abest" and carries
  on, with no assertion on how many were judged.
- `probationes/probatio_musicxml_suite.c:500-505` (found while
  gathering): `si (absentes == numerus)` /
  `imprimere("MUSICXML SILVESTRIA: OMISSA: corpus abest in %s "` /
  ... / `redde;`
- `probationes/probatio_psalmodia_corpus.c:6-7` (found while
  gathering), header: `Absens: sectio quaeque OMISSA` /
  `dicit et transit.` (absent: each section says OMISSA and passes);
  lines 141-153 print "PSALMODIA CORPUS: OMISSA" and return FALSUM to
  the section, which then passes.
- `probationes/probatio_arca_volumen.c:880-884` (found while
  gathering, low): `/* sqlite sine fts5: gradus non applicabilis -
  notatur */` / `imprimere("  (fts5 abest: tabula virtualis non
  probata)\n");`. The virtual-table step passes on a sqlite built
  without fts5.

The contrast that shows the fix exists already:
- `toml/probationes/toml_corpus_ambulare.h:29-37` defines
  `TOML_CORPUS_SILVESTRIA_POSCUNTUR` (wild files demanded), VERUM on
  `__APPLE__`, so on the Mac an empty wild corpus fails; xml has no
  such floor.
- `probationes/fixa/icones/generare.py:79-80` (sips) and
  `probationes/probatio_plist_plutil.sh:27` (plutil) exit 2 by name.

The declaration gap (X2 F1):
- `include/aedilis.h:198-203`
  `Xar* instrumenta; /* chorda: <aedilis instrumentum= "bin/X"/> ...`
  `Extra bin/, in plagula non-scopo aut duplex -> recusatio nominata */`

## Why it matters

A green gate is supposed to mean "this was checked". On Linux, on
Windows, on a fresh clone, or on the Mac before the corpora are
fetched, the gates above are green having judged no outside case:
the HTTP server is never exercised by a foreign client, the JPEG
decoder is never timed against libjpeg, the XML parser is never
compared with expat and libxml2 or the W3C suite. A regression in
those areas passes every gate off Fran's Mac, which is exactly where
the porting work is now happening.

## Suggested fix

1. Every place above: when the program or corpus is absent, end the
   test binary with exit 2 and a line beginning "NIHIL CURSUM:
   <what> deest", as the go tests do; for a single section inside a
   larger suite, record a named not-run that the suite turns into
   exit 2 at the end (or that credo counts and reports separately
   from passes).
2. cjpeg: separate "absent" (exit 2, named) from "ran and failed" (a
   failure).
3. xml: add an xml equivalent of `TOML_CORPUS_SILVESTRIA_POSCUNTUR`
   so the Mac demands a non-empty wild corpus, and assert a floor on
   files judged in probatio_xml_differentia.c alongside the
   disagreement pin.
4. Longer term (X2 F1): a sibling annotation such as
   `<aedilis alienum="go"/>`, read into AedilisFructus beside
   `instrumenta`, so fabrica can list outside needs, report the
   missing ones before running, and put their identity in the cache
   key.

## How to verify

On a machine without /usr/bin/curl and cjpeg, and with
xml/build/xmlts absent, run the hospitium, imago benchmark and xml
suites: today each exits 0. After the fix each must exit 2 and name
what was missing, and the gate summary must count them as not run.
Also grep for `omiss`, `OMISSA`, `abest`, `absens` and `deest` beside
`redde;` in probationes/ and the subsystem probationes/ folders for
any instance not listed here.

## Further instances

### From R03-materia-parsers.md F4 (I-R03): xml outside oracles

xml's three outside oracles skip silently and the xml suite still
passes when their corpora are absent (fresh clone, any non-Mac
machine). Verified by reading at dd41b2c2e.

- `xml/probationes/probatio_xml_oraculum.c:208-213`: when
  `xml/build/xmlts` (W3C XML Conformance Test Suite, fetched by hand
  with `./xml/xmlts_arcessere.sh`; no build action fetches it) is
  missing, prints `OMISSA: suite W3C abest` and returns with no failed
  assertion.
- `xml/probationes/xml_corpus_ambulare.c:117-119` sets `xmlts_absens`;
  `:172-178` skips each wild-corpus file (7,931 paths on Fran's Mac)
  whose seal does not match or which is missing, counting `omissae`.
- `xml/probationes/probatio_xml_differentia.c:297`
  `CREDO_MINOR_I32 (st.discordes, (i32)PINNA_DISCORDIAE + I);` is the
  only assertion of the expat/libxml2 differential, so zero files
  judged is a pass.
- Contrast: toml has a floor on purpose,
  `TOML_CORPUS_SILVESTRIA_POSCUNTUR` (true on macOS only),
  `toml/probationes/toml_corpus_ambulare.h:33-37`; xml has none.

Fix for this instance: an xml equivalent of
TOML_CORPUS_SILVESTRIA_POSCUNTUR, and an absent xmlts reported as a
named skip by the gate (or a failure on macOS).

(Owner note, I-X2: the R03 F4 instance above is folded into
"Where" in the body; kept here as I-R03 wrote it.)

### From I-X5-X6 (X6-phone-lane.md F7)

- `probationes/probatio_qr_gyrus.sh:33-36` (the only test that
  decodes the QR bits, through Apple CoreImage) exits 0 when
  `osascript` is absent:
  `echo "qr gyrus: osascript abest - OMISSUM (non fractum)"`
  `exit 0`
  It prints that it skipped, but its exit status is the same as a
  pass, so on Linux or Windows the QR encoder's correctness is never
  judged and a runner counting exit codes reports green. The script's
  own head says structural tests (probatio_qr.c) cannot see broken
  bits, and that this once hid a V4+ fault for months. Fix: a
  distinct skip status the runners recognise, or a portable decoder
  oracle. Verified by reading at dd41b2c2e; not run.

### From J08 (inventory/out/D03.md, "tree writer and corpus fidelity tests" Notes)

- `silva/probationes/probatio_silva_solarium.c:147-167` reads
  `$RHUBARB_RADIX/../solarium` (a sibling repository, not vendored)
  and, when the directory cannot be opened, prints
  `"--- SOLARIUM ABEST (%s) - probatio praetermissa ..."` and
  `redde ZEPHYRUM;` (returns 0). The head comment (`:9-11`) records
  this on purpose: `absens -> probatio VIRIDIS cum nota clara`
  ("absent -> test GREEN with a clear note"). So on any machine
  without the solarium checkout (every CI or fresh clone) silva's
  only real foreign-corpus fidelity check (148 files) judges nothing
  and the suite counts it as passed. Fix: a distinct not-run status
  the runners report, as for the other instances. Verified by
  reading at dd41b2c2e; not run.
