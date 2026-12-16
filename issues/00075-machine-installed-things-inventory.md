<!-- issue 00075 | source: tabularium 01KYBDVYP4AG8T12X7A2A4NBXW | written 2026-12-15 -->
# A machine inventory: what is INSTALLED, refreshed through a control plane (a third form after gesta and metrum)

slug: machine-installed-things-inventory
tabularium id: 01KYBDVYP4AG8T12X7A2A4NBXW
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-25   last event: 2026-07-25
tags: villa, visio, gesta
within: villa - cloud asset management (regio)
blocked by / blocks / follows / relates to:
  - akin to: Metrum: a time-series library (RRD form - fixed size forever) [parked work, parcatum = parked] (01KYAMZVFNP83E5PCD76K7WM9E)
other fields: {"signatura": "Opus 5"}

## Description

From Fran's post 2026-07-24 (after villa V3.6): "at some point i would love to start having some kind of 'installed things inventory' for machines that is periodically updated through some kind of control plane or whatever". EXPLICITLY not urgent - kept here so it does not vanish.

A THIRD FORM. The house already has or plans two:
  - gesta   = WHAT HAPPENED (lossless, forever)
  - metrum  = WHAT WAS TRUE over time (lossy, RRD rings) - parked ticket 01KYAMZVFN
  - inventarium = WHAT IS now, as of the last sync
The third form is NEITHER an event NOR a series: it is a SNAPSHOT of the present state, to be refreshed again and again. Confusing them would be an error - an inventory put into gesta would fill the logs with noise (the same argument as 'telemetry is not history' in the villa spec).

THE REAL VALUE IS NOT THE LIST BUT THE DIFFERENCE. A list of packages is tedious in itself; the question that cannot be answered without an inventory is "WHAT HAS CHANGED since the last sync?" - a package nobody meant to upgrade, a configuration that has drifted, something someone installed by hand and forgot. So the inventory should keep TWO snapshots and produce the difference; and the difference is what deserves to be written into GESTA (a transition, not samples - the same law that joins metrum to gesta through thresholds).

CONNECTION WITH VILLA: villa already reads systemd units and nginx sites, which is a narrow species of inventory. Pure readers (villa_lectores) are the right form: 'dpkg -l', 'apt list --installed', 'systemctl list-unit-files', binary versions. The same plan - capture real fixtures, parse purely, test against fixtures.

The 'CONTROL PLANE' Fran names is either villa itself (a headless agent, which V4a builds) or a household agent on the box (a named future, waiting on arca). Neither needs anything new - the inventory sits on top of either.

OPEN QUESTIONS (not to be solved now): how often to refresh? how many snapshots to keep? how to include a machine without ssh (phone, remarkable)? an inventory PER machine or one across all?

## Notes

(none)

## Original (Latin)

titulus: Inventarium machinarum: quid INSTALLATUM sit, per planum moderandi renovatum (tertia forma post gesta et metrum)

corpus:

Ex pipato Franis 2026-07-24 (post villam V3.6): "at some point i would love to start having some kind of 'installed things inventory' for machines that is periodically updated through some kind of control plane or whatever". EXPLICITE non urgens - hic servatur ne evanescat.

FORMA TERTIA. Domus iam duas habet aut destinat:
  - gesta   = QUID ACCIDIT (sine damno, aeternum)
  - metrum  = QUID VERUM ERAT per tempus (cum damno, anuli RRD) - parcum 01KYAMZVFN
  - inventarium = QUID EST nunc, ut ad ultimam synchronizationem
Tertia forma NEC eventus est NEC series: est PHOTOGRAPHIA STATUS
praesentis, iterum atque iterum reficienda. Confundere eas erratum
esset - inventarium in gesta positum acta strepitu impleret (idem
argumentum quod 'telemetria non est historia' in specificatione
villae).

PRETIUM VERUM NON EST LISTA SED DIFFERENTIA. Lista pacchettorum per
se tediosa est; quaestio quae solvi non potest sine inventario est
"QUID MUTATUM EST ex ultima synchronizatione?" - pacchettum quod
nemo intendit renovare, configuratio quae vagata est, aliquid quod
quis manu installavit et oblitus est. Ergo inventarium DUAS
photographias servet et differentiam pariat; et differentia est
res quae in GESTA scribi meretur (transitus, non sampla - eadem
lex quae metrum ad gesta per limina iungit).

CONIUNCTIO CUM VILLA: villa iam unitates systemd et situs nginx
legit, quae inventarii species angusta est. Lectores puri
(villa_lectores) forma recta sunt: 'dpkg -l', 'apt list --installed',
'systemctl list-unit-files', versiones binariorum. Idem consilium -
capere fixa vera, parsare pure, contra fixa probare.

'PLANUM MODERANDI' quod Fran nominat aut villa ipsa est (agens
sine facie, quem V4a aedificat) aut agens domesticus in capsa
(futurum nominatum, quod arcam exspectat). Neutrum novum postulat -
inventarium supra utrumque sedet.

QUAESTIONES APERTAE (non nunc solvendae): quam saepe renovare?
photographias quot servare? machinam sine ssh (telephonum,
remarkable) quomodo includere? inventarium PER machinam an unum
trans omnes?

## Audit (2026-12-15)

verdict: still valid (name now taken)
evidence: no machine inventory found: grep for dpkg / 'apt list' /
  list-unit-files over lib/, apps/, include/ finds nothing;
  lib/villa_lectores.c and villa_agens.c exist (the readers and agent
  the ticket would sit on). The name 'inventarium' now means
  something else: project-specs/inventarium-spec.md ("tables of rows
  x lenses in the tabularium", T1-T5 done 2026-09-23/24) and
  gesta/fontes/gesta_inventarium.c.
suggest: rewrite - rename (inventarium is taken) and keep as parked.
