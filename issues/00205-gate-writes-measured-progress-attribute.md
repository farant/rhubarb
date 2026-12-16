<!-- issue 00205 | source: tabularium 01M34WDAC9MH7YKMJP2R9BWZZW | written 2026-12-15 -->
# Tabularium arc 13: measured progress written by the gate (a 'progressus' attribute on a step that has an oracle)

slug: gate-writes-measured-progress-attribute
tabularium id: 01M34WDAC9MH7YKMJP2R9BWZZW
kind: task
status: pendens (pending)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-09-22   last event: 2026-09-22
tags: gesta, tabularium, k4, textus
within: "Gesta K4.5: affordances of the core" (a parked item, status
  tractum, taken up)
blocked by / blocks / follows / relates to:
  blocked by: "A home-grown text stack: FreeType + HarfBuzz + ICU + PDF
    in one C89 tree (Fran's cause; Latin names not yet sealed)"
    (parcatum, parked)
  born from (natum-de): "tabularium arc 10: the READY views as a daily
    report - age in order, the day the blocker closed, a short form, the
    'sequitur' order" (perfectum, completed)

## Description
Done when: the oracle runner (or silva.porta [the gate runner]) writes
'progressus' ("3412/5100") into the step's item by the cold path
(-mutatio), the READY views and the parent's summary show it in the
row, and the attribute is then DECLARED in the seed (the machine reads
it - the law of words). It waits for a REAL CONSUMER: a text-stack step
with an oracle (the Unicode conformance bundles = step 1). Split off from
task 10 on 2026-09-22: half the view is useful today, the progress half
would be a pin before the rise.

## Notes
(none)

## Original (Latin)
titulus: tabularii arcus XIII: progressus mensuratus a porta scriptus (attributum 'progressus' in gradu cum oraculo)

corpus:
```
Perfectum cum: cursor oraculi (aut silva.porta) 'progressus' ("3412/5100") in rem gradus per viam frigidam scribit (-mutatio), visus parata et breviarium parentis eum in ordine monstrant, attributum tunc DECLARATUM in semine (machina id legit - lex verborum). CONSUMPTOREM VERUM exspectat: gradum acervi textus cum oraculo (fasciculi conformitatis Unicode = gradus I). Ex opere X 2026-09-22 scissum: dimidium visus hodie utile, dimidium progressus pinna ante ascensum esset.
```

## Audit (2026-12-15)
verdict: still valid
evidence: gesta/fontes/tabularium.c:370 still says the attribute is
  declared once the machine reads it - "'progressus' nondum" [not yet].
  Its blocker, the text-stack parked item, is still parked. Step 1 now
  has an oracle (runae against GraphemeBreakTest, per that item's
  2026-09-29 note), so a real consumer may now exist; not checked
  whether its gate could write progress.
suggest: keep (consider whether the runae gate is the awaited
  consumer)
