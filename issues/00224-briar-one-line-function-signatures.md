<!-- issue 00224 | source: tabularium 01M3AJWG9E2NYN382WJ9D4FPNX | written 2026-12-15 -->
# briar -bibliotheca <name> -functiones: one-line signatures through a header summary shared with legatus

slug: briar-one-line-function-signatures
tabularium id: 01M3AJWG9E2NYN382WJ9D4FPNX
kind: parked work
status: tractum (taken up / in progress)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-24   last event: 2026-09-24
tags: briar, documentatio, legati, compendium, silva
within: briar documentation (region)
blocked by / blocks / follows / relates to: none

## Description
Title as filed: briar -bibliotheca <nomen> -functiones [list a
library's functions]: signatures on one line via a header compendium
[summary] shared by legati [legatus, the language server] and briar.

From briar-user feedback (one-line function signatures: return types on
their own line and aligned multi-line parameters make headers hard to
grep for people and agents). Decided with Fran 2026-09-24:
parser-backed, not line-based; extraction SHARED with legati caput [the
legatus header command] so the two cannot drift. Location (i)
officina/instrumenta/ (fallback (ii) its own subsystem) - (i) worked.

Steps: (1) compendium.{h,c} extracted from legatus.c, legati caput on
it, byte-identical except the '( chorda' spacing fix; (2) briar: parse
a corpus header as the MAIN file with silva [the C parser] (closure
from SilexFons, expansion) + -functiones in the tester's aligned format
+ a fumus [smoke test] section; (3) optional: legatus's other extent
consumers on the module. Silva stays frozen - the module only calls its
public API.

Actor: fran. Signed: Opus 5.5.

## Notes
- 2026-09-24: Step 1 done, 49f49fc9: officina/instrumenta/compendium.{h,c}
  (compendium_declarationes / _ordo / _contrahere), legatus -367 lines
  on it; caput output over 10 files byte-identical except 174 lines,
  all the '( chorda' spacing fix. Test probatio_officina_compendium
  (plain-C fixture incl. an OPAQUE typedef defined later); plants
  dedupe / '(' rule / re-pointing each red. Costs on the way:
  legatus.worklog.md is in commissio VETITAE [the commit tool's
  forbidden list] (reverted my append; the note lives in
  compendium.worklog.md); a stale vocabula index let 'typedefi' through
  to the hook (ictus [hit] on 01M2Q0MMVH). Next: step 2 (briar header
  parse + -functiones).
- 2026-09-24: Step 2 done, 1e5e3e85: briar -bibliotheca <x> -functiones.
  briar_silvam_capitis_texere parses a corpus header as the MAIN file
  (closure from SilexFons); compendium module compiled into briar's
  runner; pure aligner briar_bibliotheca_functiones (whole-word name
  before '(', type column cap 24). Whole corpus: 185 libraries, 0
  errors, 2,053 signatures, none truncated. Plants: include closure off
  (caught only after asserting Sors is a TYPEDEF - the first test could
  not see expansion), whole-word check off, function filter off (fumus
  XIX) - each red. Also released: legatus.worklog.md from VETITAE
  (2ca0ff5b, Fran). Step 3 (legatus's other extent consumers) remains
  optional - the park stays tractum until Fran decides.

History: 2026-09-24 status -> tractum.

## Original (Latin)
titulus: briar -bibliotheca <nomen> -functiones: signaturae in lineam unam per compendium capitis commune (legati + briar)

corpus: From briar-user feedback (one-line function signatures: return types on their own line and aligned multi-line parameters make headers hard to grep for people and agents). Decided with Fran 2026-09-24: parser-backed, not line-based; extraction SHARED with legati caput so the two cannot drift. Location (i) officina/instrumenta/ (fallback (ii) own subsystem) - (i) worked. Steps: (1) compendium.{h,c} extracted from legatus.c, legati caput on it, byte-identical except the '( chorda' spacing fix; (2) briar: parse a corpus header as the MAIN file with silva (closure from SilexFons, expansion) + -functiones in the tester's aligned format + fumus section; (3) optional: legatus's other extent consumers on the module. Silva stays frozen - module only calls its public API.

## Audit (2026-12-15)
verdict: partly done
evidence: steps 1-2 are built: officina/instrumenta/compendium.{h,c}
  exist and are used by officina/instrumenta/legatus.c, tools/briar.c
  and apps/exemplar/exemplar_mcp.c; '-functiones' is parsed in
  briar/fontes/briar_imperium.c:160. Step 3 (legatus's other extent
  consumers) is optional and its state was not checked.
suggest: close (steps 1-2 done; Fran to say whether step 3 is wanted,
  and if so file it on its own)
