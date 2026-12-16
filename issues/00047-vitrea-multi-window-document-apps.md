<!-- issue 00047 | source: tabularium 01KXZVGE0J59QZ8G8TVSRT277T | written 2026-12-15 -->
# vitrea: a document-app structure (multi-window, multi-document)

slug: vitrea-multi-window-document-apps
tabularium id: 01KXZVGE0J59QZ8G8TVSRT277T
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-07-20   last event: 2026-07-20
tags: vitrea, fenestra, visio
within: vitrea (a region)

## Description
Fran's vision, 2026-07-20: a document-app kind of app on vitrea [the
webview app shell] — each document = its own window + its own vitrea
+ its own state.

FEASIBILITY ANALYSIS (before Phase B): internuntius [the JS<->C message
bridge] is ALREADY fit — one Internuntius PER document window, the same
method table registered into each (function pointers — free), the
handler's user data = that document's state (per-document scoping
falls out of the seam, no API change; replies route themselves to the
calling window because each one's sender is bound to its own vitrea).
vitrea is ALREADY per-instance (webview / porter / queue / pool all
owned — N pairs without change; documents could even serve different
capsules).

THE ONE OBSTACLE: the window pump — the NSApp event queue is one,
app-wide, but polling drains into the queue of the CALLED WINDOW; with
two windows, B's events would be wrongly attributed into A's queue
(raw sendEvent routes correctly — only the Eventus attribution is
wrong). The known remedy: the translator inspects eventus_ns.window
and pushes into the matching Fenestra's [window's] queue (a small
window registry in fenestra) — a pump change, not an API-surface
change. Phase B-first opens the pump (expectare / casus-15 / static)
— the attribution must be verified there, and additions must not
deepen the single-window assumption.

BEYOND multi-window: a File menu (Cmd+N/O/S), NSOpen/SavePanel dialogs
(their own future library, never vitrea), dirty tracking, recents —
all app-level or new libraries ON TOP of the current design; nothing
in it changes.

## Notes
- 2026-07-20: Fran re-nominated it on the radar 2026-07-20 (first of
  nine wanted items) — a candidate for the next pull; the shape of
  the fix is already known (the fenestra pump lacks a .window guard).

## Original (Latin)
titulus: Vitrea: structura app documentalis (multi-fenestra, multi-documentum)

corpus: Visio Fran 2026-07-20: genus app documentale super vitream - documentum quodque = fenestra propria + vitrea propria + status proprius. ANALYSIS VIABILITATIS (ante Phasim B): internuntius IAM aptus - Internuntius unus PER fenestram documenti, tabula methodorum eadem in quemque registrata (indices functionum - gratis), datum usoris tractatoris = status documenti illius (scoping per-documentum e sutura cadit, nulla mutatio API; responsa sponte ad fenestram vocantem itinerantur quia missor cuiusque ligatus vitreae suae). vitrea IAM per-instantiam (webview/portitor/cauda/piscina omnia possessa - N paria sine mutatione; documenta etiam capsulas diversas servire possent). OBSTACULUM UNUM: pumpa fenestrae - cauda eventuum NSApp una app-lata, sed perscrutari in caudam FENESTRAE VOCATAE trahit; duabus fenestris eventa B in caudam A male attribuerentur (sendEvent crudum recte itinerat - attributio Eventus sola fallit). Remedium notum: translator eventus_ns.window inspicit, in caudam Fenestrae congruentis pellit (registrum fenestrarum parvum in fenestra) - mutatio pumpae, non superficiei API. Phasis B-primum pumpam aperit (expectare/casus-15/static) - attributio ibi verificanda et additamenta ne assumptionem uni-fenestralem profundent. ULTRA multi-fenestram: menu File (Cmd+N/O/S), dialogi NSOpen/SavePanel (bibliotheca futura propria, numquam vitrea), vestigium sordidum, recentia - omnia app-gradus aut bibliothecae novae SUPER consilium currens, nihil in eo mutant.

## Audit (2026-12-15)
verdict: still valid
evidence: the fenestra pump still drains the app-wide queue into the
  called window's queue with no window check:
  lib/fenestra_macos.m 906-909 (`[NSApp nextEventMatchingMask:...
  dequeue:YES]`); the only [eventus_ns window] use is coordinate
  conversion in _positionem (470-478). No window registry found.
suggest: keep
