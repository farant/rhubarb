<!-- issue 00562 | source: tabularium 01M67KW1XRKG2DY1E1VR63ZX36 | written 2026-12-15 -->
# communio plan-5: deferred small fixes (final fable review)

slug: communio-plan5-deferred-small-fixes
tabularium id: 01M67KW1XRKG2DY1E1VR63ZX36
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-30   last event: 2026-10-30
tags: communio, plan-5, minora
anchored to: lib/communio_cliens.c, lib/pictor_communio.c,
  lib/pictor_applicatio.c

## Description
From the plan-5 worklog (2026-10-29), final review - small items not
fixed:
1. Send is silent if inscriptionem_incipere (start sign-in) fails (old
   token, no network) - show "Can't reach the server".
2. confirmare (confirm) counts any non-0/non-200 status (429, 502) as
   a wrong code and uses up an attempt - count only 403.
3. The sign-in field truncates by bytes (UTF-8 can be split), and the
   field's layout computes the tail/cursor in bytes - cosmetic, for
   non-ASCII.
4. Copies of the token stay in emptied pools / c->tessera after a 401
   (in the same process).
5. communio_inscriptionem_resumere (resume sign-in) deletes the token
   file if the pending entry is malformed - delete only if access was
   read.
6. _advenerunt (arrivals) repeats the device list per batch while a
   foreign replica is unknown - limit it to once a minute.
7. pictor_exemplum_facere (make a copy) leaves the copy without an
   origin if originem_ponere (set origin) fails.

## Notes
(none)

## Original (Latin)
titulus: communio plan-5: minora dilata (recensio finalis fable)

corpus: Ex libro rationum plan-5 (2026-10-29), recensio finalis - minora non correcta:
1. Send tacet si inscriptionem_incipere deficit (tessera vetus, sine rete) - "Can't reach the server" monstrare.
2. confirmare quemvis statum non-0/non-200 (429, 502) ut codicem falsum numerat et conatum consumit - solum 403 numerare.
3. campus inscriptionis per octetos truncat (UTF-8 scindi potest), figura campi caudam/cursorem in octetis computat - cosmeticum pro non-ASCII.
4. copiae tesserae in piscinis vacuatis / c->tessera post 401 manent (eodem processu).
5. communio_inscriptionem_resumere filum tesserae delet si introitus pendens malformatus - delere solum si aditus lectus.
6. _advenerunt indicem apparatuum per fasciculum repetit dum replica aliena ignota - semel per minutum terminare.
7. pictor_exemplum_facere copiam sine origine relinquit si originem_ponere deficit.

## Audit (2026-12-15)
verdict: still valid (items 2, 5, 6, 7 checked; 1, 3, 4 not)
evidence: item 2: lib/communio_cliens.c:1908-1928, any status other
  than 200 or 0 counts an attempt. Item 5: lib/communio_cliens.c:
  2066-2076 deletes the token file when the pending entry's aditus is
  not 26 bytes. Item 6: lib/communio_applicatio.c:495-527, _advenerunt
  asks for the device list per batch with no once-a-minute limit. Item
  7: lib/pictor_applicatio.c:485-494, no cleanup when
  pictor_originem_ponere fails. The anchors are out of date:
  lib/pictor_communio.c was rewritten as a wrapper over
  lib/communio_applicatio.c (186d8683c, 2026-11-16), where _advenerunt
  now lives.
suggest: rewrite (add lib/communio_applicatio.c to the anchors; keep
  the items)
