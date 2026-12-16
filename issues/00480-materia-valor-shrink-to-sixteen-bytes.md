<!-- issue 00480 | source: tabularium 01M5FK1HK7ZTKE054X0T1EKWDA | written 2026-12-15 -->
# materia: shrink MateriaValor from 24 to 16 bytes

slug: materia-valor-shrink-to-sixteen-bytes
tabularium id: 01M5FK1HK7ZTKE054X0T1EKWDA
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-21   last event: 2026-10-21
tags: materia, memoria, oratio
anchored to: materia/fontes/materia_nodus.h
links: none

## Description

materia: MateriaValor [materia's value struct] 24 -> 16 B (the list's
length moved into the padding after the kind) - gain oratio ~19%, silva
~1%, md ~6%.

MateriaValor = genus [kind] (4) + foramen [padding] (4) + a union of 16
(the list view {Xar*, i32} aligned to 16) = 24 B; moving the view's
length out of the union into the padding -> 16 B, the same branch
semantics. ~45 direct uses of datum.lista.xar/.mensura (materia ~15;
md_arbor/md_inlinea, html_arbor, silva_commissio, silva_glr,
probationes); silva's SilvaValor is only an alias (the name), the
amalgamation to be regenerated. Measured 2026-10-21
(build/sonda_valor/sonda_valor.c, HEAD): silva lib/stml.c piscina
[arena] 63.8 MiB, 56K slots -> ~0.6 MiB gain; md phase-log.md 23.3 MiB
-> ~1.3 MiB; oratio cicero annotated 93.3 MiB, 1.85M slots -> ~17.6 MiB.
Fran: useful for oratio's memory, LATER (after the silva profile and
the direct STML writer). Base tree hashes in the probe (c9a09f08 silva,
91633cff md, 51092e69 oratio) to prove equality.

## Notes

(none)

## Original (Latin)

titulus: materia: MateriaValor 24 -> 16 B (mensura listae in foramen post genus) - lucrum oratio ~19%, silva ~1%, md ~6%

corpus: MateriaValor = genus (4) + foramen (4) + unio 16 (prospectus listae {Xar*, i32} ad XVI ordinatus) = 24 B; mensura prospectus extra unionem in foramen -> 16 B, semantica furcarum eadem. ~45 usus directi datum.lista.xar/.mensura (materia ~15; md_arbor/md_inlinea, html_arbor, silva_commissio, silva_glr, probationes); silva SilvaValor alias tantum (nomen), amalgama regeneranda. Mensuratum 2026-10-21 (build/sonda_valor/sonda_valor.c, HEAD): silva lib/stml.c piscina 63.8 MiB, loci 56K -> ~0.6 MiB lucrum; md phase-log.md 23.3 MiB -> ~1.3 MiB; oratio cicero annotatus 93.3 MiB, loci 1.85M -> ~17.6 MiB. Franus: utile pro memoria orationis, POSTEA (post profilum silvae et scriptorem STML directum). Hash arborum basis in sonda (c9a09f08 silva, 91633cff md, 51092e69 oratio) ad aequalitatem probandam.

## Audit (2026-12-15)
verdict: still valid
evidence: materia/fontes/materia_nodus.h:95-113 - MateriaValor is still
  genus + a union holding MateriaListaProspectus {Xar* xar; i32
  mensura}, i.e. the length still sits inside the union (24 B on
  64-bit, not measured).
suggest: keep
