<!-- issue 00561 | source: tabularium 01M67FFBNKB8Z1VCPNDH13GX3R | written 2026-12-15 -->
# pictor sign-in: 'Check your email' should show the address (Sent to ...); a typo is otherwise invisible

slug: pictor-signin-show-sent-to-address
tabularium id: 01M67FFBNKB8Z1VCPNDH13GX3R
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-30   last event: 2026-10-30
tags: communio, pictor, inscriptio, ux
anchored to: lib/pictor_componentia.c

## Description
2026-10-30, T10: Amanda first mistyped her email address, then typed
it correctly (POST intrare, the sign-in call, at 14:09:10 and
14:09:43); neither was confirmed. Later (22:35) she tried again and it
worked. The EXSPECTAT (waiting) step (lib/pictor_componentia.c ~760)
does not name the address: the server silently refuses an unknown
address (the same 202, no email), so the user waits with no clue.

Remedy: a line 'Sent to <address>' in the dialog (the address kept in
memory only, never in the volume - the spec says the device does not
store the address; after a resume the line is left out). Also: Cancel
clears the field - perhaps leave the previous address in the field.

## Notes
(none)

## Original (Latin)
titulus: pictor inscriptio: 'Check your email' epistulam monstret (Sent to ...) - error typographicus aliter invisibilis

corpus: 2026-10-30 T10: Amanda primum epistulam male scripsit, deinde recte (POST intrare 14:09:10, 14:09:43), neutrum confirmatum; postea (22:35) iterum, prospere. Gradus EXSPECTAT (lib/pictor_componentia.c ~760) epistulam non nominat: servus epistulam ignotam tacite recusat (202 idem, nulla epistula), ergo usor exspectat sine indicio. Remedium: lineam 'Sent to <epistula>' in dialogo (epistula in memoria tantum, numquam in volumine - spec: apparatus epistulam non servat; post resumptionem linea omittitur). Item: Cancel campum purgat - fortasse epistulam priorem in campo relinquere.

## Audit (2026-12-15)
verdict: partly done
evidence: lib/pictor_componentia.c:760-768 now shows "Sent to
  <address>" (falling back to general text after a resume), commit
  bc76aff98 (2026-10-30). The second point is not done: Cancel still
  clears the fields, lib/pictor_actiones.c:2131-2140
  (campos_inscriptionis_purgare).
suggest: close, or rewrite to the Cancel point alone
