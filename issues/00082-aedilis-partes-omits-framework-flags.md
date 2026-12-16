<!-- issue 00082 | source: tabularium 01KYMC7Y6KE2K69KEZVPFASMDM | written 2026-12-15 -->
# aedilis --partes is silent about framework flags (.m in the closure) - compile_tests adds them BLINDLY to everything

slug: aedilis-partes-omits-framework-flags
tabularium id: 01KYMC7Y6KE2K69KEZVPFASMDM
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-28   last event: 2026-07-28
tags: aedilis, instrumenta, ergonomia, machinula
within: none
blocked by / blocks / follows / relates to: none
other fields: {"signatura": "Fable 5"}

## Description

Measured 2026-07-28 (the http/tcp arc, native compile of probatio_http): aedilis [the build tool] --partes [parts] gives the source closure PERFECTLY (including tls_macos.m + fenestra_macos.m), but does NOT emit the link flags (-framework Cocoa/Security/WebKit). So a native compile needed a hand guess of the frameworks. compile_tests.sh adds the three frameworks BLINDLY to every target (lines 254/321/377, whether or not a .m is in the closure) - so the knowledge exists but in the worst form: neither derived nor per target.

Fix: aedilis should inspect the closure's .m files, DERIVE the required frameworks (a .m -> framework table, or a per-file annotation <externa framework="Cocoa"/> the way the POSIX lexicon is derived), and a --nexus [link] flag (or an extension of --partes) should emit them. Then both my native compile and compile_tests would read the same derived truth (now compile_tests gives everything to everyone - a pure-ISO test links the Cocoa framework uselessly). A related pattern: the systema_posix.h sections derived from #include.

Cost today: minutes in a native compile; but related to the conversation's wanted ticket (01KYB9JMDX) - whenever I want to exercise an allocating library I compile natively, and the closure + frameworks must be assembled by hand.

## Notes

(none)

## Original (Latin)

titulus: aedilis --partes tacet de vexillis frameworkorum (.m in clausura) - compile_tests ea CAECE omnibus addit

corpus:

Mensuratum 2026-07-28 (arcus http/tcp, compilatio nativa probatio_http): aedilis --partes clausuram fontium PERFECTE dat (inclusis tls_macos.m + fenestra_macos.m), sed vexilla nexus (-framework Cocoa/Security/WebKit) NON emittit. Ergo compilatio nativa manu coniecturam framework poposcit. compile_tests.sh tria framework CAECE omni scopo addit (lineae 254/321/377, sive .m in clausura est sive non) - ergo scientia exsistit sed forma pessima: nec derivata nec per scopum.

Emendatio: aedilis clausuram .m inspiciat, framework requisita DERIVET (tabula .m -> framework, aut annotatio per plagulam <externa framework="Cocoa"/> ut lexicon POSIX derivat), et vexillum --nexus (aut extensio --partes) ea emittat. Tunc et compilatio nativa mea et compile_tests eandem veritatem derivatam legerent (nunc compile_tests omnibus omnia dat - probatio pure-ISO framework Cocoa inutiliter nectit). Cognatum exemplar: systema_posix.h sectiones derivatae ex #include.

Pretium hodie: minutae in compilatione nativa; sed cognatum desiderato colloquii (01KYB9JMDX) - quotiens bibliothecam allocantem exercere volo, nativam compilo, et clausura + framework manu assemblanda est.

## Audit (2026-12-15)

verdict: partly done
evidence: aedilis now emits link flags: tools/aedilis.c registers
  "--nexus" (line 1086, "link flags of the closure, one per line
  (aedilis.stml rules + annotated, deduplicated)") and prints them via
  aedilis_vexilla_nexus (line 1345); aedilis.stml lines 75-116 hold
  per-object rules (fenestra_macos -> -framework Cocoa,
  tls_securetransport_macos and fiducia_macos -> Security +
  CoreFoundation, vitrea_macos -> WebKit + Cocoa, energia_macos ->
  IOKit, and others). The flag came with commit 583c4dc8b
  (2026-10-24, testa-ios T3). Not done: compile_tests.sh still links
  every target with $HOSPES_NEXUS (lines 337, 350, 385, 477, 545, 551,
  754), which tools/hospes.sh:38 sets on macOS to all four frameworks
  (Cocoa, Security, WebKit, IOKit), so tests still get the frameworks
  blindly rather than from aedilis --nexus.
suggest: rewrite (the remaining work is to make compile_tests.sh take
  each target's link flags from aedilis --nexus instead of
  HOSPES_NEXUS)
