<!-- issue 00256 | source: tabularium 01M3ZQ97SP2QCH0JJ6YDV3N9QT | written 2026-12-15 -->
# nexus: record the linkage (static vs external) of function sites - private helpers of the same name now count as public definitions

slug: nexus-record-function-linkage-static
tabularium id: 01M3ZQ97SP2QCH0JJ6YDV3N9QT
kind: wanted
status: apertum (open)
evidence level: reported (the audit of 2026-12-15 could not settle it from the code)
created: 2026-10-03   last event: 2026-10-03
tags: nexus, silva, legati, instrumenta, documentatio
within: legati - lsp (region)
blocked by / blocks / follows / relates to: (none)

## Description
build/nexus.tsv [the cross-reference index]: the seventh column is 0 in
all 23,257 function sites (2026-10-02); linkage is not recorded. So
'where is X defined' confuses private homonyms with the public one:
cohibere [clamp] = tempus.c:610 (public, f32 x3) + delineare.c:1156
(interior [static], s32); symbolum_invenire = symbola.c:326 (public) +
lapifex_generare.c:45 (hic_manens [static]) +
silva/instrumenta/silva_generare.c:47. Found while filling the
'libraries (include)' inventory: the file lens made two libraries
falsely 'multi-file' (corrected by reading the line before the name - a
workaround, not a remedy). Remedy: silva should write the storage class
(interior/hic_manens/static) into the function site; nexus.sh and
legati [the language-server tools] symbolum/vocantes [symbol/callers]
should show it and distinguish 'public site' from 'private homonym'.
Useful also as a lint rule: a private homonym of some header's public
function = a trap (if the header is ever included, compilation breaks).

## Notes
(none)

## Original (Latin)
titulus: nexus: sedes functionum nexum (static vs externum) notare - adiutores privati eiusdem nominis nunc ut definitiones publicae numerantur

corpus: build/nexus.tsv: columna septima 0 in omnibus XXIII257 sedibus functionum (2026-10-02), nexus (linkage) non notatur. Ergo 'ubi definitur X' homonyma privata cum publica confundit: cohibere = tempus.c:610 (publica, f32 x3) + delineare.c:1156 (interior, s32); symbolum_invenire = symbola.c:326 (publica) + lapifex_generare.c:45 (hic_manens) + silva/instrumenta/silva_generare.c:47. Inventum dum inventarium 'bibliothecae (include)' implebatur: lens plagulae duas bibliothecas falso 'multi-plagularias' fecit (correctum per lectionem lineae ante nomen - circumventio, non remedium). Remedium: silva classem repositionis (interior/hic_manens/static) in sedem functionis scribat; nexus.sh et legati symbolum/vocantes eam ostendant et 'sedes publica' a 'homonymo privato' distinguant. Utile etiam ut regula lint: homonymum privatum functionis publicae alicuius capitis = laqueus (si caput umquam includitur, compilatio frangitur).

## Audit (2026-12-15)
verdict: cannot tell
evidence: build/nexus.tsv is not in this checkout (generated, never committed: silva/nexus.sh:20); silva/instrumenta/principalia/nexus.c was not read for a linkage column.
suggest: keep
