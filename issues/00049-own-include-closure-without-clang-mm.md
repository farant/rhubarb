<!-- issue 00049 | source: tabularium 01KY01QF8E7FVFTVSWAZ2F1ZTD | written 2026-12-15 -->
# Our own include closure: watcher manifests without clang -MM

slug: own-include-closure-without-clang-mm
tabularium id: 01KY01QF8E7FVFTVSWAZ2F1ZTD
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-20   last event: 2026-07-20 (no later event)
tags: silva, vigilia, instrumenta, visio
within: aedilis - dependency calculation (a region)
succeeds (succedit): "Watcher: the manifest = the true include
  closure, not a glob of include/" (wanted, impletum / fulfilled)

## Description
Fran's idea (2026-07-20, after 01KXZYFVER): the house tools ALREADY
have the include graph — legatus's inclusiones [includes] gives the
edges + the reverse closure (edit radius); the FORWARD transitive
closure = a trivial edge walk. Build launcher manifests from our own
source, not from the oracle [clang].

FOR: (1) ONE source of truth — the same graph that serves legatus's
edit radius; (2) no preprocessing = faster (-MM ~0.3 s preprocesses
everything); (3) a SUPERSET-SAFE property: the static graph does not
evaluate #ifdef conditionals -> both branches are included -> a
slightly bigger closure = the SAFE direction for staleness (a rare
superfluous recompile, never blindness) — so our own tool can be
SIMPLER than -MM and still correct; (4) ethos: owned dependency
computation = part of an owned toolchain; the incremental officina
will want it someday.

AGAINST / CATCH: (1) BOOTSTRAP ORDER — the resident launchers BUILD;
the silva tool must exist before the resident -> a fallback ladder:
own closure (warm) -> clang -MM (clang is already required, it
compiles) -> superset glob; cold always -MM or glob; (2) the cold form
is missing today: inclusiones = MCP only (live resident); small work
= a cold silva/clausura.sh (the graph from the link index or a direct
scan); (3) .m files outside silva (vitrea / fenestra / tls) — the
launchers still compile only .c, so it does not touch them; (4) the
-I resolution order must be imitated (quoted include in the
including file's directory first — the stale-header-shadow lesson).

PROBABLE SHAPE: silva/clausura.sh <source.c...> -> a union of paths
(cold, from scanning #include with the -I chain) + legatus's warm
tool; the launchers use the fallback ladder above. Measure of
success: manifests byte-identical to -MM (modulo the conditional
superset).

## Notes
(none)

## Original (Latin)
titulus: Clausura inclusionum propria: manifesta vigiliae sine clang -MM

corpus: Idea Frani (2026-07-20, post 01KXZYFVER): instrumenta domestica graphum inclusionum IAM habent - legati inclusiones dat margines + clausuram reversam (radius editionis); clausura DIRECTA transitiva = ambulatio marginum trivialis. Manifesta launcherum ex fonte proprio, non ex oraculo.

PRO: (1) fons veritatis UNUS - idem graphus qui radium editionis legati servit; (2) sine praeparatione = celerior (-MM ~0.3s praeparat omnia); (3) proprietas SUPERSET-TUTA: graphus staticus conditionales #ifdef non aestimat -> ambo rami includuntur -> clausura paulo maior = directio TUTA pro staleness (recompilatio rara superflua, numquam caecitas) - ergo instrumentum proprium SIMPLICIUS esse potest quam -MM et tamen rectum; (4) ethos: computatio dependentiarum possessa = pars toolchain possessae; officina incrementalis eam olim volet.

CONTRA/CATCH: (1) ORDO BOOTSTRAP - launcheres residentes AEDIFICANT; instrumentum silvae ante residentem exsistere debet -> scala regressus: clausura-propria (calida) -> clang -MM (clang iam requiritur, compilat enim) -> glob superset; frigida semper -MM aut glob; (2) forma frigida deest hodie: inclusiones = MCP solum (residens vivus); opus parvum = silva/clausura.sh frigidum (graphum ex indice nexus aut scansione directa); (3) plagulae .m extra silvam (vitrea/fenestra/tls) - launcheres tamen .c sola compilant, non tangit; (4) -I ordo resolutionis imitandus (quoted-include dir-includentis primum - lectio stale-header-shadow).

FORMA PROBABILIS: silva/clausura.sh <fons.c...> -> viae unio (frigidum, ex scansione #include cum -I catena) + legati instrumentum calidum; launcheres scalam regressus supra adhibent. Mensura successus: manifesta byte-similia -MM (modulo superset conditionalium).

## Audit (2026-12-15)
verdict: still valid
evidence: no silva/clausura.sh (ls: no such file). clang -MM is still
  used by tools (grep hits in tools/aedilis_porta.sh,
  tools/fiducia_diffisa_generare.sh, tools/instrumenta_fumus.sh). The
  .m file list it names has grown (lib/ now has ten .m files, and
  lib/tls_macos.m is now lib/tls_securetransport_macos.m).
suggest: keep
