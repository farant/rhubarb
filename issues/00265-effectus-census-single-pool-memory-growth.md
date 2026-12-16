<!-- issue 00265 | source: tabularium 01M47MDKKRNC3HNZW7ZHGKA8RD | written 2026-12-15 -->
# effectus -census: peak memory ~4.6 GB (RSS) for 306 scripts - one pool for the whole census, nothing returned between files

slug: effectus-census-single-pool-memory-growth
tabularium id: 01M47MDKKRNC3HNZW7ZHGKA8RD
kind: defect
status: (none recorded)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-06   last event: 2026-10-06
tags: (none)
within: "effectus slice 2: what a variable HOLDS - values (certain,
  pattern, prefix, temporary), named causes" (01M47JVWK0, parked work,
  clausum = closed)
blocked by / blocks / follows / relates to: (none)

## Description
Measured 2026-10-05 (effectus-2 T2, `/usr/bin/time -l`, `git ls-files
'*.sh' | effectus -radix $PWD -census`): the binary before T2
4,639,227,904 bytes maximum resident set, after T2 (Valor in pool
strings) 4,890,542,080 (+5%); time 1.8 s the same. Probable cause:
crusta/instrumenta/effectus.c `_modus_census` [census mode] holds one
pool (c.piscina) for all files - summaries, diagnostics twice per file
(with and without excuse), parses - nothing is returned. Not blocking
(the census is run by hand, not in a gate), but T5 (many members,
cross products) will grow. Probable remedy: a pool per file (summary
written to tsv, then piscina_vacare [empty the pool]) or a mark/rewind;
measure before and after.

## Notes
- 2026-10-06: violation: unknown kind at creation (the kind definition
  is missing).

## Original (Latin)
titulus: effectus -census: memoria maxima ~4,6 GB (RSS) pro CCCVI scriptis - piscina una totius census, nihil inter plagulas redditur

corpus: Mensum 2026-10-05 (effectus-2 T2, /usr/bin/time -l, git ls-files '*.sh' | effectus -radix $PWD -census): binarium ante T2 4.639.227.904 octeti maximum resident set, post T2 (Valor in chordis piscinae) 4.890.542.080 (+5%); tempus 1,8 s idem. Causa probabilis: crusta/instrumenta/effectus.c _modus_census piscinam unam (c.piscina) pro omnibus plagulis tenet - summaria, diagnostica bis per plagulam (cum et sine excusatione), parsurae - nihil redditur. Non obstat (census manu curritur, non in porta), sed T5 (membra multa, producta cruciata) crescet. Remedium probabile: piscina per plagulam (summarium in tsv scriptum, deinde piscina_vacare) aut notam/revolutionem; mensura ante et post.

## Audit (2026-12-15)
verdict: still valid
evidence: crusta/instrumenta/effectus.c:380 _modus_census allocates everything from c.piscina and destroys it only at the end (971, 982, 1009); no piscina_vacare per file. Not measured.
suggest: keep
