<!-- issue 00118 | source: tabularium 01KZYXNTKXJW5GT0Z3KXQ2E707 | written 2026-12-15 -->
# A subagent as a TESTING USER: playing a persona, it drives the app through manus and reports confusion

slug: subagent-persona-usability-tester
tabularium id: 01KZYXNTKXJW5GT0Z3KXQ2E707
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-08-14   last event: 2026-08-14
tags: manus, apps, probationes, agentes, ergonomia, mensor, visio
within: manus - UI testing library (a region of the house)
blocked by / blocks / follows / relates to: none

## Description
FRAN'S IDEA (2026-08-13, after the selection session in mensor_ui):
spawn a subagent, explain the manus tool to it a little, then tell it
to play a persona (a craftsman, or a project manager) and handle the
application as a TESTING USER, then report what is missing or
confusing.

WHY IT CAN BE DONE NOW: bin/manus provides everything such an agent
needs: 'affordantiae' [affordances] (what can be touched, without
reading the source), 'premere' [press], 'scribere' [type], 'imago'
[screenshot]. Before this session an agent could not drive the
application except by guessing selectors from the HTML.

FOUR THINGS THAT MAKE THIS AN INFORMATIVE EXPERIMENT RATHER THAN A
MIRROR:

 1. THE DESIGN IS NOT TO BE TOLD. If I tell it what the application
    SHOULD do, it will judge against MY framing. So give it a TASK, not
    a description: 'find out whether the suite got slower this week,
    and why'. Its failure is data.

 2. CONFUSION IS DATA, NOT A SUGGESTION. A model asked 'what is
    missing?' will ALWAYS produce a plausible list, whether or not
    anything is missing. What is diagnostic: where it got stuck, what
    it pressed that did nothing, what it looked for that does not
    exist. Its suggestions weigh less than its traces.

 3. IT SHARES MY BLIND SPOTS. The same kind of model, the same training,
    so it is a WEAK proxy for 'could Fran use this'.

 4. BUT A TRUE PROXY for 'could an AGENT use this', which is the very
    question this whole stack (atrium -vivum + affordances + manus) is
    trying to solve. So the experiment tests ITS OWN population, not
    another. That should be named when the report is read.

STATUS: NOT YET TRIED. Fran: 'no need to try it now'. A candidate once
the comparison view is built; then the application will have a real
question that a testing user can pursue.

## Notes
(none)

## Original (Latin)
titulus:

    Agens subsidiarius ut USOR PROBANS: personam gerens applicationem per manum agitat, confusionem refert

corpus (exactly as stored):

IDEA FRANIS (2026-08-13, post sessionem eligendam in mensor_ui): agentem
subsidiarium gignere, instrumentum manus ei paulum explicare, deinde eum
personam gerere iubere - fabrum, aut curatorem operis - et ut USOREM PROBANTEM
applicationem tractare, deinde referre quid absit aut confundat.

CUR NUNC FIERI POTEST: bin/manus omnia praebet quae talis agens poscit -
'affordantiae' (quid tangi possit, sine fonte legendo), 'premere', 'scribere',
'imago'. Ante hanc sessionem agens applicationem agitare non poterat nisi
selectores ex HTML divinaret.

QUATTUOR RES QUAE HOC EXPERIMENTUM INFORMATIVUM FACIUNT POTIUS QUAM SPECULUM:

 1. CONSILIUM NON NARRANDUM. Si ei dixero quid applicatio agere DEBEAT, contra
    inquadraturam MEAM iudicabit. Ergo OPUS detur, non descriptio: 'invenire an
    suita hac hebdomade tardior facta sit, et cur'. Defectus eius datum est.

 2. CONFUSIO EST DATUM, NON SUGGESTIO. Exemplar rogatum 'quid deest?' indicem
    plausibilem GIGNET semper, sive quid desit sive non. Quod diagnosticum est:
    ubi haesit, quid pressit quod nihil egit, quid quaesivit quod non exstat.
    Suggestiones eius pondus minus habent quam vestigia eius.

 3. CAECITATES MEAS PARTITUR. Idem genus exemplaris, eadem institutio - ergo
    proxy DEBILIS est pro 'an Fran hoc uti possit'.

 4. SED PROXY VERUS pro 'an AGENS hoc uti possit' - quae quaestio ipsa est quam
    tota haec strues (atrium -vivum + affordantiae + manus) solvere temptat.
    Ergo experimentum populationem SUAM probat, non alienam. Id nominandum est
    cum relatio legetur.

STATUS: NONDUM TEMPTATUM. Fran: 'non necesse est nunc temptare'. Candidatus
postquam collatio (comparison view) aedificata erit - tunc applicatio
quaestionem veram habebit quam usor probans persequi possit.

## Audit (2026-12-15)
verdict: still valid (untried, as far as seen)
evidence: the prerequisites now stand: the manus tool has its verbs
  (tools/manus_instrumentum.c, affordantiae / premere / scribere /
  imago), and mensor's UI has a comparison view
  (apps/mensor/assets/index.html:141, 492-536, sessioComparanda and a
  'comparanda' select). Found no report of a persona run (searched the
  manus and mensor worklogs and *.md for 'persona').
suggest: keep parked; its stated trigger (the comparison view) is now
  met, so it can be tried when Fran wants
