<!-- issue 00089 | source: tabularium 01KYRGEGV4NHJEZ2THF3BBSW9E | written 2026-12-15 -->
# Articles: STML capture blocks -> generated things (stamping <#nid (> into the text)

slug: articles-stml-capture-blocks-generate-things
tabularium id: 01KYRGEGV4NHJEZ2THF3BBSW9E
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-30   last event: 2026-07-30
tags: forum, stml, gesta, visio, ergonomia, apps
within: none
blocked by / blocks / follows / relates to:
  - blocked by: stml: the anonymous capture <(> today parses BY ACCIDENT (empty title, round trip broken) - either a real form or a refusal [wanted, impletum = fulfilled] (01KYRFMW58ARQTZMRKE9NQHT21)
  - gave birth to: stml: an anonymous closing tag </> - closes the nearest open tag [wanted, impletum = fulfilled] (01KYSPRF9RSTCBMPV6PM6Q63CQ)

## Description

From a conversation with Fran 2026-07-30 (after the STML exploration). FLOW: in an article one writes an <ideas> block with anonymous capture lines; the daemon-side save parses the block, creates the kind if absent (the title field already designated in the definition), creates a thing per line (text -> title), and REWRITES the line with a ULID prefix as a fragment: '<# (> eat a cake' -> '<#01KYRF (> eat a cake'. A later edit of a stamped line -> gerere change of the title. DECIDED (Fran): deleting a line = an orphan with a soft mark, the thing never dies (notes/links survive); daemon-side parsing (the G-series pattern: the machine judges); ARTICLES first (posts, 240 characters, do not capture); division of ownership = the TEXT owns the title, the TABLE the rest (status/notes/links) - bidirectional sync deliberately deferred. FORM = a fragment-with-id, NOT a nid attribute: a designated syntax space (# after < is never a normal tag), the same as the house's citation convention (##PREFIX in code, prefixes >= 6 on the board), and UNIFICATION with transclusion for free: a stamped line = a fragment with an id, '<<#01KYRF>>' already parses - transclusion resolution gets its first natural scope (the forum corpus). MEASURED today: the fragment tokenizer does NOT YET read the capture parentheses (a small change: _tok_legere_fragmentum + parser + writer + pins); '< nid=".." (>' parses by accident but '<nid=' is read as a named tag - the attribute path is fragile, the fragment path right. OPEN: '<(>' as author's sugar normalised to '<# (>' (leaning: yes - the author's form is ephemeral); the prefix length; is a new kind created silently or with a health mark.

## Notes

- 2026-07-30: THE NEXT DOOR (Fran, before compaction 2026-07-30): a new session dedicated to this work. BUILD ORDER: (I) the lib/stml arc - fragment capture (parentheses in _tok_legere_fragmentum, a parser branch, the writer, byte-exact round-trip pins for the stamped form '<#01KYRF (>'), and a bare '<(>' either a clear refusal or normalisation - 01KYRFMW58 is fulfilled in the same arc; (II) the gesta arc - daemon-side capture pass to addere/mutatio (no id: mint a ULID prefix + create the kind if absent + create the thing with the title from the text + REWRITE the body; with an id: diff-and-update the title; a deleted line: a soft orphan mark); (III) forum integration = almost nothing (the rewrite = an ordinary change, the logs carry everything, the app re-renders). Experiment harness: the probatio_stml pattern (piscina + internamentum_creare + stml_legere_ex_literis); native closure = stml,piscina,chorda,internamentum,chorda_aedificator,xar,selectio,tabula_dispersa,friatio. Memory: forum-project.md section NEXT DESIGNED; worklog: lib/stml.worklog.md 2026-07-30.
- 2026-07-30: ARC (1) DONE (2026-07-30): lib/stml knows fragment captures. '<#id (>' / '<# (>' / '<#a ((>' + the sugar '<(>'. Four seams: the lexer (a parenthesis loop after attributes, kind FRAGMENTUM_AUTO with the captio_numerus [capture count] field discriminating - the CRUDUS pattern, a new enum member not needed); the sugar through _tok_legere_captio_nuda; the parser copies the capture fields of an auto-fragment + creates a children container (auto-fragments leave children NULL - _processare_captiones would break without it); the writer has an existing branch in fragments (children inline, no closing tag). _processare_captiones ITSELF untouched - fragments are an ELEMENT, the existing branch simply worked. ROUND-TRIP LAW clarified: capture forms = a FIXED POINT (write->reread->rewrite stable), not the author's bytes; but the stamped inline form '<doc><#01KYRF (>eat a cake</doc>' round-trips byte-identical (pinned - this is the form the daemon stamps). 4 new pins, green on the first run; root 108/108. NEXT: arc (2) - the gesta pass (mint a prefix + create kind/thing + rewrite the body).
- 2026-07-30: ARC (2) DECISIONS (Fran, 2026-07-30): (1) STAMP FORM: a fresh random-variant mint per call (capture things only) + a 12-character stamp (time 10 + random 2), extended automatically if it collides with a sibling in the batch or an existing thing. A MEASURED FACT that sharpened the decision: moneta_ulid is monotonic - twins in the same millisecond differ only in the LAST character, so short prefixes of the ordinary mint are structurally impossible. Later ULIDs cannot collide (another ms => the first 10 characters differ); prefix resolution stays clear-refusal. (2) A KIND BORN SILENTLY + origin "captura:<article-id>" carries provenance in the logs; the response names the creation; no mark in the data (the record-don't-block culture).
- 2026-07-30: ARC (2) DONE (2026-07-30): the daemon-side capture pass is LIVE. <kind> blocks in articles (addere + gerere/mutatio, trunk only): unstamped lines minted + stamped (a 12-character prefix from a NEW moneta_ulid_fortuita - the monotonic mint, with same-ms twins differing only in the last character, forbids short prefixes, MEASURED; extension on collision + refusal if an earlier stamp would prefix a complete new one); kind absent -> a definition born silently with origin 'captura:<article>'; titles diffed-and-updated (title + the kind's campus_tituli); deleted line -> orphan (a new system key in gesta - the field judgement does not judge its own machine); revived -> orphan removal (a 'redivivae' [revived] count in the summary, so it would not lie). AN ATOMIC BATCH gesta_fascis_scribere - a crash never leaves unstamped text beside created things. PITFALLS SOLVED: a thing's kind must be read from the COLUMN (the fold does NOT keep the kind in the data - reading the data is always empty); custody notes carry key words forever (the strstr test was unsatisfiable until the orphan became a system key). Tests: section 22 of probatio_tabularii; gesta 4/4, root 108/108. REMAINING: residents to refresh (STALE 8), arc (3) = a live test in the forum (the app re-renders through the logs - almost nothing to build).

## Original (Latin)

titulus: Articuli: bloci STML capturarum -> res generatae (stampatio <#nid (> in textum)

corpus:

Ex colloquio Franis 2026-07-30 (post explorationem STML). FLUXUS: in articulo scribitur blocus <ideas> cum lineis capturae anonymae; salvatio daemon-latere blocum parsat, genus creat si abest (campus tituli designatus iam in definitione), res per lineam creat (textus -> titulus), et lineam RESCRIBIT cum praefixo ULID ut fragmentum: '<# (> eat a cake' -> '<#01KYRF (> eat a cake'. Editio posterior lineae stampatae -> gerere mutatio tituli. DECISA (Fran): deletio lineae = orphanus signo molli, res numquam moritur (notae/nexus supervivunt); parsatio daemon-latere (exemplar G-seriei: machina iudicat); ARTICULI primum (pipata CCXL codicilli non capiunt); divisio dominii = TEXTUS titulum possidet, TABULA cetera (status/notae/nexus) - sync bidirectionalis consulto dilata. FORMA = fragmentum-cum-id NON attributum nid: spatium syntaxis designatum (# post < numquam tagus normalis), conventio citationum domus eadem (##PREFIX in codice, praefixa >= VI in tabula), et UNIFICATIO cum transclusione gratis: linea stampata = fragmentum cum id, '<<#01KYRF>>' iam parsatur - resolutio transclusionis scopum primum naturalem accipit (corpus fori). MENSURATA hodie: tokenizator fragmentorum parentheses capturae NONDUM legit (mutatio parva: _tok_legere_fragmentum + parser + scriptor + pinnae); '< nid=".." (>' casu parsatur sed '<nid=' ut tagus nominatus legitur - via attributi fragilis, via fragmenti recta. APERTA: '<(>'  ut saccharum auctoris quod ad '<# (>' normalizatur (inclinatio: ita - forma authoris ephemera est); longitudo praefixi; genus novum tacite an cum signo salutis creatum.

## Audit (2026-12-15)

verdict: already done
evidence: arc 1: lib/stml.c carries the capture count on fragment
  tokens (captio_numerus, lines 312, 836, 897). Arc 2: the daemon-side
  capture pass is in gesta/fontes/tabularium.c (origin "captura:" at
  line 6001, stamps minted with moneta_ulid_fortuita at 6045, declared
  in include/moneta.h:38, revived-orphan count 'redivivae' at 5393 and
  6295). Arc 3: apps/forum/assets/index.html has STML highlighting for
  capture lines in the article view (lines 123-125, 933-936, naming
  the daemon's _capturas_invenire). Whether the live forum test was
  done cannot be seen from the code.
suggest: close (after Fran confirms the live forum test)
