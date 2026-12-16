<!-- issue 00073 | source: tabularium 01KYB3NNR46B4HSPE47Y9YJSE9 | written 2026-12-15 -->
# Externals declared per file: a .d.ts inside an STML comment (the next annotation)

slug: per-file-external-declarations-stml-comment
tabularium id: 01KYB3NNR46B4HSPE47Y9YJSE9
kind: parked work
status: tractum (taken up, in progress)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-24   last event: 2026-07-27
tags: silva, examen, annotationes, visio, lint
within: comment annotations (regio)
blocked by / blocks / follows / relates to:
  - akin to: examen: external-without-header-without-annotation (the tempus.c class, at edit time) [wanted, apertum = open] (01KY18REB1MQSE8ZFQ8W9F475T)
history: 2026-07-25 status tractum

## Description

From a conversation with Fran (2026-07-24, after the lexicon fix 311240f): "would it be helpful to have a syntax where within a comment within some kind of stml tag a file can declare the external types it is using?"

EXACT ANALOGY: TypeScript declaration files (.d.ts, the word 'declare' = ambient declarations; DefinitelyTyped = the community storehouse). The defining property: they DESCRIBE a surface without an implementation, and they are ERASABLE. silva/fontes/systema_posix.h ALREADY IS a .d.ts for C - hand-written, bodiless, real signatures, for the judge only. Fran reinvented the form independently, with a degree of certification that TypeScript itself does not have.

EXISTING FAMILY: three STML-in-comment annotations already live (<aedilis obiectum>, <exspecta codex>, TOLERA [tolerate]); the parked annotations vision (01KXTX7FA3) explicitly names the destination "TypeScript-shaped, ERASABLE, gradual opt-in stiffening". This is the next annotation of the same family, applied at the platform boundary.

THE DISEASE IT CURES (proven today): the knowledge "this file legitimately uses POSIX" lives in .claude/hooks/examen-custos.sh - a shell script in a hidden directory, structurally DISJOINT from the code it describes. That is why processus_posix.c produced 30 false diagnostics: I wrote a file whose needs the hook did not know, and the hook is not where I was looking. With this syntax the whole thing comes down to one comment block, written by whoever creates the need, AT THE MOMENT they create it.

TWO VARIANTS (they solve different problems):
(a) DERIVATION FROM INCLUDES - the file already declares its dependencies: `#include <sys/select.h>` IS the statement "I use the select surface". examen [the C checker] should read them and load only the matching lexicon sections; this would delete the hook's routing-by-path ENTIRELY. No author effort. But it can only choose from what the global lexicon already has.
(b) AN EXPLICIT <externa> BLOCK - an inserted .d.ts. Covers the case the lexicon does NOT have: tcp_posix.c should carry ITS OWN socket surface instead of a global change or a whole exclusion (exactly the price I paid today, leaving two files blind).

THE LOAD-BEARING DISTINCTION: the PARSING SURFACE can be local; the EXECUTING SURFACE MUST stay certified and global. silva/examen only parses, so a wrong form costs nothing; but the workshop interpreter hands structs to the REAL host - that is why auspex_posix certifies stat=144, timeval=16, fd_set=128. What executes keeps the gate; what is only parsed may be declared locally and cheaply.

THE RISK IS SMALLER THAN IT LOOKS (the argument for doing it): a wrong declaration can only make examen ACCEPT code that clang later REJECTS. examen is an early warning; clang with full flags remains the real gate. So a local lie costs an earlier warning, never a shipped bug - unlike an EXCLUSION, which silences everything (I deleted two such today for this very reason).

## Notes

- 2026-07-25: VARIANT (b) SHIPPED 2026-07-25, commit 71e30ab. One consumer (lib/reactor.c), one vocabulary - the TOLERA way.

  The FORM chosen by Fran from three (a block + caput= [header=], against a block without an attribute and against a self-closing form per declaration): the content is PURE C, so it can be promoted to a lexicon source; 'caput=' required as the promotion key.

  EFFECT: reactor.c REJECT (11) -> ACCEPT (0). Judged from BLIND.

  A FAULT NEARLY MISSED, worth noting because I chased its class all session: the first version of the extractor printed an error message THEN returned ACCEPT - a bad annotation produced a clean verdict. Cause: NIHIL [nothing] for 'no block' and NIHIL for 'bad block' were the same signal. Now distinct (a 'fractum' [broken] out-param); a bad block = INFRA [below] (exit 2). General lesson: a tool that PRINTS a refusal but does not ENFORCE it is worse than one that stays silent.

  MEASUREMENTS FOR THE FOLLOWING STEPS (taken today):
  - systema_posix.h is ALREADY divided by headers (banners: sys/time.h, sys/stat.h, unistd.h, sys/wait.h, fcntl.h, sys/select.h, sys/socket.h+netinet). So variant (a) 'derivation from includes' needs much less preparation than I estimated - the banners must be made machine-readable, the file need not be restructured.
  - percursus.sh [the corpus sweep] -posix does not route AT ALL (grep zero). So the corpus sweep judges ISO-only, and reactor.c MUST STAY in exclusiones.txt until routing is unified. A deliberately added divergence (a fourth file with filum/via/uuid) - the alternative was to leave the file blind.
  - reactor.c is NOT executed by the workshop (in the runner's exclusions, outside the waves), so its forms need no certifying. tcp_posix.c the same - so the next step is safe.

  NEXT: tcp_posix.c should carry its own block (socket surface, 35 violations). Then variant (a).
- 2026-07-25: VARIANT (a) SHIPPED 2026-07-25, commit dd30242. The parked ticket is now implemented on both sides.

  systema_posix.h divided into 14 marked sections (<sectio caput=.../semper=.../poscit=...> [header / always / requires]). That 'poscit' was necessary was DISCOVERED, not foreseen: select() requires struct timeval, struct stat requires struct timespec - without transitive closure the derivation would produce a BROKEN lexicon. Sections are emitted in source order, so the order of declarations is correct by construction.

  THE MEASUREMENT THAT MADE DELETING THE TABLE LEGITIMATE: the derivation equals the FULL lexicon on ALL 32 files that include POSIX headers - no difference anywhere. Not 'seems to work' but 'equals the surface it replaces'. The hook's routing table has been DELETED.

  THE FIRST REAL FINDING, on the same day I predicted they would come: tcp_posix.c used struct timeval but never included <sys/time.h> - it came silently through <sys/socket.h> on Darwin. Include added. Exactly the kind of thing derivation should catch.

  A MINOR BUT USEFUL ARCHITECTURAL DECISION: the hook consults exclusions AFTER judgement, not before. Before, an excluded file was never judged, so a file that BECAME clean stayed silent until someone edited the list by hand - the list itself was an obstacle to healing. Now an exclusion silences noise, never a clean verdict; reactor.c and tcp_posix.c stay in exclusiones.txt (the sweep baseline untouched) AND are still judged.

  REMAINING FOR 01KYBAG1MJ: legatus [the language-server agent] still has a per-session cum_posix, percursus still derives nothing. The sections now exist, so the way is open for both; the migration of the shared loader (a named parked ticket) is the natural place.
- 2026-07-27: EXTRACTION INTO A SHARED MODULE, commit e00ca6c. silva/instrumenta/silva_lexicon.{h,c} - two public functions (silva_lexicon_posix_derivare, silva_lexicon_externa_excerpere), internals unchanged, the whole doctrine moved into the header. examen.c the first consumer; percursus/legatus will take from it, so that no fourth twin of the loaders arises.

  A REAL FAULT FOUND WHILE EXTRACTING (the third of this arc in the class 'the tool fools itself'): examen.c could not judge itself - exit 2. The string literals of the extractor's ERROR MESSAGES carried the opening sequence of the tag, so a refusal message triggered a refusal, in the very file that defines the extractor. The extractor scans textually: string literal, comment, code - all the same to it. The next-character guard protects code literals ('"<externa"' safe because '"' follows), but the messages '...: <externa> not closed' had the open bracket followed by a space.

  FIX AND WRITTEN LAW: messages and comments use the bare word 'externa' without brackets; a CAVE [beware] written at the head of silva_lexicon.c. This is the same class that the refusal test caught on the first day (print-but-not-enforce) - a textual-scanner surface always has this hazard: whoever WRITES about a tag in a file that the scanner will read can summon the tag.

  The censor gate widened along the way: amalgamare (b) now checks instrumenta/*.c (silva_amalgama was never checked - an old gap closed along the way).

## Original (Latin)

titulus: Externa per plagulam declarata: .d.ts in commentario STML (annotatio proxima)

corpus:

Ex colloquio Franis (2026-07-24, post sanationem lexici 311240f): "would it be helpful to have a syntax where within a comment within some kind of stml tag a file can declare the external types it is using?"

ANALOGIA EXACTA: plagulae declarationum TypeScript (.d.ts, verbum 'declare' = declarationes ambientes; DefinitelyTyped = horreum communitatis). Proprietas definiens: superficiem DESCRIBUNT sine implementatione, et ERASIBILES sunt. silva/fontes/systema_posix.h IAM EST .d.ts pro C - manu scriptum, sine corpore, signaturis veris, ad iudicem solum. Fran formam independenter reinvenit, cum gradu certificationis quem TypeScript ipse non habet.

FAMILIA EXSISTENS: tres annotationes STML-in-commentario iam vivunt (<aedilis obiectum>, <exspecta codex>, TOLERA); visio annotationum parcata (01KXTX7FA3) destinationem "TypeScript-shaped, ERASABLE, gradual opt-in stiffening" expresse nominat. Haec est annotatio proxima eiusdem familiae, ad limitem platformae applicata.

MORBUS QUEM SANAT (hodie probatus): scientia "haec plagula POSIX iure adhibet" in .claude/hooks/examen-custos.sh habitat - scriptum conchae in directorio occulto, structuraliter DISIUNCTUM a codice quem describit. Ideo processus_posix.c XXX diagnostica falsa peperit: plagulam scripsi cuius necessitates uncus non noverat, et uncus non est ubi quaerebam. Cum hac syntaxi tota res ad unum blocum commentarii redit, ab eo scriptum qui necessitatem creat, EO MOMENTO QUO eam creat.

DUAE VARIANTES (problemata diversa solvunt):
(a) DERIVATIO EX INCLUSIONIBUS - plagula iam dependentias declarat: `#include <sys/select.h>` EST dictum "superficie select utor". examen ea legat et sectiones lexici aptas solas oneret; hoc iter-per-viam unci OMNINO deleret. Nullus labor auctoris. Sed eligere potest solum ex eo quod lexicon globale iam habet.
(b) BLOCUM <externa> EXPRESSUM - .d.ts insertum. Casum tegit quem lexicon NON habet: tcp_posix.c superficiem socketorum SUAM ferat pro mutatione globali aut exclusione tota (exacte pretium quod hodie solvi, duas plagulas caecas relinquens).

DISTINCTIO PORTANS: SUPERFICIES-PARSANDI localis esse potest; SUPERFICIES-EXSEQUENDI certificata et globalis manere DEBET. silva/examen parsat solum, ergo forma prava nihil constat; sed interpres officinae structuras ad hospitem VERUM tradit - ideo auspex_posix stat=144, timeval=16, fd_set=128 certificat. Quod exsequitur portam servet; quod parsatur solum localiter et vili declaretur.

PERICULUM MINUS QUAM VIDETUR (argumentum pro faciendo): declaratio errans efficere potest solum ut examen codicem ACCIPIAT quem clang postea REICIT. examen monitio praevia est; clang cum vexillis plenis porta vera manet. Ergo mendacium locale monitionem priorem constat, numquam mendum missum - dissimile EXCLUSIONI, quae omnia silet (duas tales hodie delevi ob hanc ipsam causam).

## Audit (2026-12-15)

verdict: already done
evidence: the shared module silva/instrumenta/silva_lexicon.{h,c}
  exists; the remainder named in the 2026-07-25 note is done:
  percursus now composes the lexicon the same way
  (silva/instrumenta/principalia/percursus.c:32, :85, :738
  silva_lexicon_componere, "EADEM compositio quam examen"), and
  legatus derives it per file (officina/instrumenta/legatus.c:26,
  :4830 silva_lexicon_posix_derivare; cum_posix kept as an opt-in at
  :4825). examen.c:402 uses silva_lexicon_componere. Note: no source
  file now carries an <externa> block (grep over all .c/.h/.m outside
  vendor/ finds only silva_lexicon.c), so variant (b) has no live
  consumer - lib/reactor.c's block is gone.
suggest: close
