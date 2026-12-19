<!-- issue 00267 | source: tabularium 01M481GHRG1HCSQQ90VM1VYBQD | written 2026-12-15 -->
# effectus summaries on disk were UNREADABLE where a site's text held '"' (via=""$X""): raw STML attributes emitted, effectus did not escape

slug: effectus-summary-attributes-not-escaped
tabularium id: 01M481GHRG1HCSQQ90VM1VYBQD
kind: defect
status: (none recorded) (the body says found and fixed 2026-10-06)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-06   last event: 2026-10-06
tags: (none)
within: "effectus slice 3: which definition REACHES a use - walking
  back through the crusta tree, arguments of scripts and functions"
  (01M48134YG, parked work, clausum = closed)
blocked by / blocks / follows / relates to: (none)

## Description
Found and fixed 2026-10-06 (effectus-3 T1): `./crusta/effectus.sh
tools/sera.sh > x.stml; stml formare x.stml -probare` -> fault 146:3.
STML par. 5.4 (project-specs/stml-instrumentum-spec.md:335): written
attributes are kept RAW and emitted byte for byte - whoever sets a
value with '"' must escape it. crusta_effectus.c `_attributum` now
'"' -> &quot;, '&' -> &amp;. Since slice 1 every unresolved site with
quoted text broke the summary on disk; nobody read it (census, key,
tests read the tree in memory; the oracle's gold files were observed
paths without quotes). Consequence: source text in attributes is now
'&quot;$X&quot;'. Test: -subsumere [subsume] the sera summary against
itself (rc 0); the slice 2 relation binary re-frozen after the fix
(slice 2 analysis the same).

## Notes
- 2026-10-06: violation: unknown kind at creation (the kind definition
  is missing).

## Original (Latin)
titulus: summaria effectus in disco ILLEGIBILIA ubi textus situs '"' tenebat (via=""$X""): attributa STML cruda emittuntur, effectus non effugiebat

corpus: Inventum et emendatum 2026-10-06 (effectus-3 T1): ./crusta/effectus.sh tools/sera.sh > x.stml; stml formare x.stml -probare -> vitium 146:3. STML par. 5.4 (project-specs/stml-instrumentum-spec.md:335): attributa inscripta CRUDA servantur et octetim emittuntur - qui valorem cum '"' ponit, effugere debet. crusta_effectus.c _attributum nunc '"' -> &quot;, '&' -> &amp;. Ab slice 1 omnis situs irresolutus cum textu citato summarium in disco fregit; nemo id legebat (census, clavis, probationes arborem in memoria legunt; aurae oraculi viae observatae sine citationibus). Consequentia: textus fontis in attributis nunc '&quot;$X&quot;'. Probatio: -subsumere summarium sera contra se ipsum (rc 0); binarium relationis slice 2 post emendationem iterum congelatum (analysis slice 2 eadem).

## Audit (2026-12-15)
verdict: already done
evidence: The ticket records its own fix; crusta/fontes/crusta_effectus.c:7052 emits &quot;. Its status field is empty.
suggest: close (set status to closed)
