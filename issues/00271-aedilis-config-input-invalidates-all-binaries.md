<!-- issue 00271 | source: tabularium 01M49YRAXFG78DMXX4TFRVR57Y | written 2026-12-15 -->
# fabrica: every house binary's action takes the WHOLE of aedilis.stml as a 'configuratio' input, so any change to it invalidates the provenance digest of every binary (and every verdict that uses them)

slug: aedilis-config-input-invalidates-all-binaries
tabularium id: 01M49YRAXFG78DMXX4TFRVR57Y
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-07   last event: 2026-10-07
tags: (none)
within: fabrica - makefile replacement (area)

## Description
Found in fabrica-5 T4 (commit e2fcbaba). The actions that build the
house binaries (in aedificatio.stml: mensor, aedilis, compilator,
fabrica, ...) declare `<ingressus genus="configuratio"
via="aedilis.stml"/>` [ingressus = input]. The provenance digest
(`bin/fabrica digestum X`, `tools/provenientia_scribere.sh`) therefore
follows every change to aedilis.stml. Measured in porta_toml [the toml
gate]: 7 of 150 commits went through bin/mensor alone (the others were
hidden under the first cause by other binaries). Same class as the
include/ enumeration (T2): the part of the configuration that touches
this binary (the flags, the roots its closure really uses) should be
sealed, not the whole file - the manifest already carries the closure.

## Notes
(none)

## Original (Latin)
titulus: fabrica: aedilis.stml ut ingressus 'configuratio' TOTUS omnis actionis binarii domus - digestum provenientiae omnium binariorum (et omnia verdicta ea utentia) quavis mutatione irritat

corpus: fabrica-5 T4 (e2fcbaba): actiones binariorum domus (aedificatio.stml: mensor, aedilis, compilator, fabrica, ...) '<ingressus genus="configuratio" via="aedilis.stml"/>' declarant; digestum provenientiae (bin/fabrica digestum X, tools/provenientia_scribere.sh) ideo omnem mutationem aedilis.stml sequitur. Mensum in porta_toml: VII ex CL commissionibus per bin/mensor solum (aliae per binaria alia sub causa prima celatae). Eadem classis ac enumeratio include/ (T2): pars configurationis quae binarium hoc tangit (vexilla, radices quas clausura eius vere adhibet) sigillanda est, non plagula tota - manifestum clausuram iam fert.

## Audit (2026-12-15)
verdict: still valid
evidence: aedificatio.stml still has 38 actions carrying `<ingressus
  genus="configuratio" via="aedilis.stml"/>` (lines 46, 61, 76, ...);
  no per-binary sealing of the relevant part seen.
suggest: keep
