<!-- issue 00603 | source: tabularium 01M7DG3JEFBPJP52MWJNXWQS97 | written 2026-12-15 -->
# M5b: calls from native code into interpreted code (callbacks, indirect call to an interpreted target)

slug: native-to-interpreted-callbacks
tabularium id: 01M7DG3JEFBPJP52MWJNXWQS97
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-11-14   last event: 2026-11-14
tags: officina, machinula, m5b, dorsum
within: compiler (a regio, i.e. an area of the codebase)
blocked by / blocks / follows / relates to:
  relates to (answered by the note): "M5b II.6b: qsort is a builtin -
  its callers cannot become native (56 functions in the census)"
  (nota, no status)

## Description
M5 [officina milestone 5: the native back end] makes a function native
only if everything it calls is native or a builtin (aedificatum)
(C9). An indirect call to an interpreted target today halts
("vocatio indirecta non nativa" = "indirect call not native");
qsort/bsearch with an interpreted comparator, and every callback,
stay outside the scope of M5 (spec III). This needs a reentrant
machinula [the interpreter's virtual machine] (the sister wanted
ticket).

Signature: Fable 5.2.

## Notes
(none)

## Original (Latin)
titulus: M5b: vocationes ex nativo in interpretatum (callbacks, vocatio indirecta ad scopum interpretatum)

corpus: M5 functionem nativam facit solum si omne quod vocat nativum aut aedificatum est (C9). Vocatio indirecta ad scopum interpretatum hodie halitum dat ("vocatio indirecta non nativa"); qsort/bsearch cum comparatore interpretato et omnis callback extra scopum M5 manent (spec III). Requirit machinulam reentrantem (desideratum sorori).

## Audit (2026-12-15)
verdict: still valid
evidence: officina/fontes/officina_machinula.c:5020 still halts with
  "vocatio indirecta non nativa". Since the ticket, M5b II.6b
  (officina/phase-log.md:6861) made qsort a builtin that calls back
  into the INTERPRETED comparator (officina_machinula.c:3596-3635),
  so qsort with an interpreted comparator now works in the
  interpreter; but native code calling interpreted code is still not
  built - the section II REPORT (phase-log.md:7221-7341) names it as
  section III ("native code calling interpreted code, qsort first"),
  whose park 01M9PEM0 is parcatum and has no work logged after
  2026-12-12.
suggest: keep (optionally link it into the section III park, which
  is where the work now lives)
