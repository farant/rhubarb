<!-- issue 00113 | source: tabularium 01KZVF4S5M7HFQASWEXMBDTMCK | written 2026-12-15 -->
# silex: polish the way in, a report from the first real contact (the laboratorium seeded)

slug: silex-onboarding-polish-first-contact
tabularium id: 01KZVF4S5M7HFQASWEXMBDTMCK
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-12   last event: 2026-08-13
tags: silex, introitus, documentatio, usabilitas, silicetum
within: none
blocked by / blocks / follows / relates to: none
anchored to: tools/silex.c, lib/silex.c
signature: Opus 5

## Description
MEASURED 2026-08-12 while ../silicetum/laboratorium was being seeded. A
report from REAL use, not from reading; that is the signal Fran asked
for ("if silex is confusing from a fresh start this is great signal").

GENERAL PATTERN FOUND: silex is at its BEST on 'what do I do next'
affordances (at the point of success), at its WORST on discovering
'what can I do at all'. They are two different things and only one is
solved.

== WHAT IT DOES WELL (keep; the polish must not lose it) ==
1. 'partes' [parts] closes its output with: "(ABEST = what 'renovare
   -scribere' would vendor)": THE TOOL NAMES THE NEXT COMMAND. From
   this alone I knew what to do next.
2. 'novum' [new] closes the same way: "next: cd ... && ./aedificare.sh
   && ./probare.sh".
3. An unknown verb lists all the valid verbs.
4. The DERIVED closure was right down to subtle cases: asked for stml,
   it vendored internamentum, tabula_dispersa, xar, selectio, friatio,
   including selectio (a cyclic pair with stml, in the BODY only) and
   friatio (reachable only through tabula_dispersa.c). Exactly what the
   census was hand-corrected to this morning: two independent tools
   derived the same graph.

== ROUGH EDGES (in order of annoyance) ==
1. THE SOURCE IS NOT REMEMBERED. 'novum' knows where rhubarb is;
   'partes' and 'renovare' ask for it AGAIN (-f
   ~/Documents/projects/rhubarb) whenever you run outside the rhubarb
   tree, that is ALWAYS, since the project lives in ../silicetum. I
   typed it twice within five minutes. The volumen could store the
   source. THE BIGGEST ANNOYANCE.
2. NO 'auxilium' [help] VERB. 'silex auxilium' -> "unknown verb:
   auxilium". The verb list in the error exists (good), but you cannot
   ASK for it on purpose. Add auxilium (and perhaps -h).
3. BARE 'silex': opens the ui with no message, and from a pipe/agent
   prints NOTHING at all (pure silence). Fran himself noticed this.
   Suggest: if not a TTY, print usage; if a TTY, say "silex: opening
   ui..." first.
4. The usage of 'novum' cannot be discovered without reading the
   source. 'silex novum' with no title says "title missing" but does
   NOT print the usage line. I learned the -f/-d options by grepping
   tools/silex.c. RULE: every error that says an argument is missing
   should print the usage.
5. 'semen vitreum' [glass seed] MISLEADS. Help says "novum: glass seed
   (heart of the volumen + 4 build orders)". I expected a GLASS seed
   (assets/, vitrea.h, capsula) because 'vitrea' in the house means
   the webview; I got a plain C core (chorda, piscina, credo,
   chorda_aedificator). And ../silicetum/salve_vitreum REALLY has
   assets/ + vendor/ + instrumenta/ + build/, so the difference is real
   and unexplained. Either the phrase or the seed must change.
6. The README covers two of eight verbs. It names aedificare.sh and
   probare.sh; status, condere, historia, proicere, renovare, partes
   NEVER. That is: a newcomer will NEVER learn that their project has a
   VCS, which is silex's whole reason. 'condere' [commit] would not be
   found.
7. The README does not say HOW TO ADD A LIBRARY, the obvious next
   question after "it builds". And the answer is the best thing about
   silex: you do NOT declare dependencies, you write #include and run
   'renovare -scribere'. DERIVED, not declared (the same doctrine as
   aedilis). This should be CENTRAL in the README, not absent.

== SUGGESTED ORDER ==
(1) source stored in the volumen [biggest annoyance, small fix]
(2) README: an 'adding a library' section + the list of verbs
(3) an auxilium verb + usage on every argument error
(4) bare silex: a message or usage
(5) 'semen vitreum' to be clarified

Origin: the laboratorium session (plan:
project-specs/laboratorium-spec.md).

## Notes
- 2026-08-13: CORRECTION + TWO NEW ROUGH EDGES (the laboratorium's glass
  shell built, 2026-08-13).

  == ITEM 5 WITHDRAWN ==
  "'semen vitreum' MISLEADS" was MY error, not silex's. '-vitrea' is a
  FLAG, and the description "novum: semen vitreum (...)" follows this
  parser's usual form, <word>: <description>, the same as "-machina
  ... partes: machine TSV" and "-ad ... proicere: fold up to seq". I
  read it as if it described the verb 'novum'. `silex novum X -vitrea`
  gives the FULL glass seed: 51 files vendored, 10 generated, fenestra
  + capsula + vitrea + internuntius + volumen + pipa, with aedificare.sh
  carrying 4 build orders. It runs and tests green at once.

  So item 5 is to be DELETED. The other rough edges stand (the source
  not being remembered stays the biggest).

  == NEW ROUGH EDGE VIII: the derived closure SILENTLY LEAVES OUT
  IMPLEMENTATIONS ==
  silex's rule (lib/silex.c:503-518): include/X.h -> lib/X.c, falling
  back to lib/X_macos.m where X.c is missing. A THIRD form is not
  handled: include/tcp.h -> lib/tcp_posix.c WAS LEFT OUT. 'partes'
  shows the line "C ABEST include/tcp.h" WITHOUT a companion 'O' line,
  and warned of NOTHING.

  AEDILIS RESOLVES THE SAME CORRECTLY: `bin/aedilis lib/hospitium.c
  --partes` returns "O lib/tcp_posix.c". Two tools deriving the same
  graph from the same tree DISAGREE, and silex's version fails
  SILENTLY.

  The failure mode is the WORST kind: not an error in derivation but a
  LINK error much later ("_via_normalizare not found"), when the cause
  is already far away. Suggested fix: silex should borrow aedilis's
  resolution (which already does it right), or at least WARN when a
  header with no implementation found enters the closure.

  lib/via.c suffered the same: vendored (through instrumenta), but it
  did not appear in the app's closure.

  == NEW ROUGH EDGE IX: renovare does NOT refresh aedificare.sh ==
  aedificare.sh lists its sources EXPLICITLY ("explicit sources - never
  a glob": rightly, so a glob does not change silently). But 'renovare
  -scribere' vendors the files and leaves the build script UNTOUCHED.
  So adding a library takes TWO steps, the second of which is MANUAL
  and UNDOCUMENTED. Adding hospitium I wrote nine lines by hand
  (hospitium, http, tcp_posix, reactor, router, url, iter_directoria,
  tempus, tls_macos.m) + '-framework Security'.

  silex KNOWS the closure: it prints it itself. So it can regenerate
  the list (or write a marked section between markers, so hand changes
  survive). This rough edge joins VII (the README does not say how to
  add a library): the doctrine 'derived, not declared' is only half
  done, because the other half still has to be declared by hand.

  SUGGESTED ORDER, REVISED: (1) source in the volumen; (2) the closure
  should find all implementations [VIII: a real defect, not a
  convenience]; (3) renovare should touch aedificare.sh [IX]; (4)
  README; (5) auxilium + usage on errors; (6) bare silex.
- 2026-08-13: HIT: silex's closure left out lib/processus_posix.c AGAIN
  (2026-08-13, the second time today; the first was lib/tcp_posix.c in
  the same way). Symptom: 'silex renovare' says '0 refreshed, 72
  untouched', that is SILENCE, not a warning; then the link fails with
  '_processus_effusio_hactenus undefined'. A file copied by hand stays
  invisible for ever: renovare does not touch it because the mapping
  include/X.h -> lib/X.c does not catch the _posix variant, and nothing
  says the file lies outside the fabrica. Copied by hand again. SHAPE:
  every hand-copied file is a PERPETUAL debt that nobody reports; worse
  than an error, because a stale copy can give a GREEN test of OLD code
  (here the link failed, which was luck).

## Original (Latin)
titulus:

    silex: politura introitus - relatio ex primo contactu vero (laboratorium seminatum)

corpus (exactly as stored):

MENSURATUM 2026-08-12 dum ../silicetum/laboratorium seminaretur. Relatio ex usu VERO, non ex lectione - id est signum quod Fran petiit ("if silex is confusing from a fresh start this is great signal").

FIGURA GENERALIS INVENTA: silex OPTIMUS est in affordantiis 'quid deinde faciam' (in puncto successus), PESSIMUS in inventione 'quid omnino facere possim'. Duo diversa sunt et alterum solum solutum est.

== QUOD BENE FACIT (servandum, ne politura id perdat) ==
1. 'partes' exitum claudit: "(ABEST = quod 'renovare -scribere' vendicaret)" - INSTRUMENTUM MANDATUM PROXIMUM NOMINAT. Hoc solo sciebam quid deinde agerem.
2. 'novum' eodem modo claudit: "deinde: cd ... && ./aedificare.sh && ./probare.sh".
3. Verbum ignotum omnia verba valida enumerat.
4. Clausura DERIVATA recta erat usque ad casus subtiles: stml petito, vendicavit internamentum, tabula_dispersa, xar, selectio, friatio - inclusis selectione (par cyclicum cum stml, in CORPORE solo) et friatione (per tabula_dispersa.c sola attingibili). Idem prorsus quod census hodie mane manu correctus est: duo instrumenta independentia idem graphum derivaverunt.

== ASPERITATES (ordine molestiae) ==
1. FONS NON MEMORATUR. 'novum' scit ubi rhubarb sit; 'partes' et 'renovare' id ITERUM poscunt (-f ~/Documents/projects/rhubarb) quotiens extra arborem rhubarb curris - id est SEMPER, cum proiectum in ../silicetum vivat. Bis intra quinque minuta scripsi. Volumen fontem condere posset. MOLESTIA MAXIMA.
2. NULLUM VERBUM 'auxilium'. 'silex auxilium' -> "verbum ignotum: auxilium". Enumeratio verborum in errore adest (bonum), sed CONSULTO petere non licet. Adde auxilium (et fortasse -h).
3. 'silex' NUDUM: ui aperit sine nuntio, et ex fistula/agente NIHIL omnino imprimit (silentium purum). Fran ipse hoc notavit. Suadeo: si non-TTY, usum imprime; si TTY, "silex: ui aperiens..." dic prius.
4. USUS 'novum' non inveniendus nisi fonte lecto. 'silex novum' sine titulo dicit "titulus deest" - sed lineam usus NON imprimit. Vias -f/-d e tools/silex.c grep-ando didici. REGULA: quisque error qui argumentum deesse dicit usum imprimat.
5. 'semen vitreum' FALLIT. Auxilium dicit "novum: semen vitreum (cor voluminis + ordines IV)". Exspectavi semen VITREUM (assets/, vitrea.h, capsula) quia 'vitrea' in domo webview significat; accepi nucleum C planum (chorda, piscina, credo, chorda_aedificator). Et ../silicetum/salve_vitreum RE VERA assets/ + vendor/ + instrumenta/ + build/ habet - ergo differentia vera est et inexplicata. Aut phrasis aut semen mutandum.
6. README duo ex octo verbis tractat. aedificare.sh et probare.sh nominat; status, condere, historia, proicere, renovare, partes NUMQUAM. Id est: novus homo NUMQUAM discet proiectum suum VCS habere - quod silicis tota ratio est. 'condere' non inveniretur.
7. README non dicit QUOMODO BIBLIOTHECAM ADDAS - quaestio proxima obvia post "aedificatur". Et responsum optima res silicis est: dependentias NON DECLARAS, sed #include scribis et 'renovare -scribere' curris. DERIVATUM, non declaratum (eadem doctrina qua aedilis). Hoc in README CENTRUM esse debet, non absens.

== SUASIO ORDINIS ==
(1) fons in volumine conditus [molestia maxima, sanatio parva]
(2) README: sectio 'bibliothecam addere' + enumeratio verborum
(3) verbum auxilium + usus in omni errore argumenti
(4) silex nudum: nuntius aut usus
(5) 'semen vitreum' clarificandum

Origo: sessio laboratorii (consilium project-specs/laboratorium-spec.md).

## Audit (2026-12-15)
verdict: partly done
evidence: tools/silex.c, lib/silex.c. (1) largely done: silex now finds
  the workshop by walking up from cwd for fabrica.stml
  (silex_fabricam_invenire, lib/silex.c:244), takes --fabrica, and
  falls back to a source corpus built into the binary
  (silex_fons_corporis, tools/silex.c:866-872), so -f is no longer
  needed (inferred from reading). (2) partly: -h/--help exist
  (tools/silex.c:807, 833) and run before the source is found; there
  is still no 'auxilium' verb (not in the verb list at 1656-1659). (3)
  not done: bare 'silex' still goes straight to the UI with no TTY
  check (tools/silex.c:888-892). (4) not done: 'silex novum' with no
  title still prints only 'silex novum: titulus deest' (1666), no
  usage. (5) not done: help still says 'novum: semen vitreum' (806).
  Items after (5) were not checked.
suggest: rewrite to the remaining items: auxilium verb, non-TTY
  behaviour of bare silex, usage on missing arguments, the 'semen
  vitreum' wording
