<!-- issue 00445 | source: tabularium 01M5AKHTDATHF04K09DV8FVKRJ | written 2026-12-15 -->
# A VPS as a build server: amalgamate the application into one .c file, send it to the host and compile it there

slug: vps-build-server-single-file-amalgam
tabularium id: 01M5AKHTDATHF04K09DV8FVKRJ
kind: wanted
status: apertum (open)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: aedificatio, linux, amalgama, vps, franus-idea
within: (none)

## Description
Fran, 2026-10-19 (after hospitium v3 [the house web server, version 3]
went live): "at some point it would be nice to have a library for
maybe using a vps as a build server? so ideally this would do
something like make an amalgalm single file to compile (which should
be particularly possible here because we won't have any objective c
files, etc) and then copy the single c file to the server and compile
it or something like that. but we don't have to worry about that yet".

Now: tools/linux/aedificare.sh [build] runs in OrbStack (alpine/musl,
--platform linux/amd64, under Rosetta); Fran is keeping OrbStack for
now.

Material already present: the closure from bin/aedilis [the house
build tool] --varians posix --partes [posix variant, list parts]
(the _posix variants, no .m files); the house amalgamation machinery
(silva/amalgama, bearssl_amalgama, tools/amalgamata_probare.sh [test
the amalgamated build]); dimittere.sh [deploy] (scp + ssh).

To consider: whether vendored code (sqlite, bearssl), which builds
with looser flags, goes into the same amalgam or separate ones; the
compiler on the host (gcc/musl) vs. a brownfield host (villa [the
existing production server]: avoid builds next to live services;
perhaps a VPS of its own for building).

## Notes
- 2026-10-19: TRANSIENT servers (conversation of 2026-10-19).
  (1) Price: from 2026-01-01 DigitalOcean bills droplets PER SECOND,
  minimum 60 s or $0.01 (whichever is greater), with a monthly cap;
  GPU droplets the same. A powered-off droplet is still billed, so it
  must be DELETED. A short job costs about $0.01; price hardly
  matters; the risk is forgetting to delete, and delay.
  (2) Delay: from creation to ssh-ready is about 30-60 s (from
  experience, not measured); use a snapshot image with the tools
  (gcc, musl; or Surya + CUDA) so each start does not install them
  (snapshots are billed per GB-month). So this is for LARGE (batch)
  work, not the interactive loop (OrbStack wins there).
  (3) The house: the oceanus [house DigitalOcean client] droplet API
  should grow (create from a snapshot with an ssh key, wait for
  'active', delete); DELETE in a cleanup path that also runs on
  failure; every transient droplet gets the tag 'rhubarb-transient',
  plus a REAPER that deletes tagged droplets older than N minutes (so
  that no accident leaves a droplet running up charges); a SEPARATE
  key (droplet:create/delete reaches further than DNS).
  (4) Uses: (a) building: amalgam -> droplet -> scp -> compile -> the
  binary comes back -> delete; (b) Fran: batch transcription of PDFs
  with Surya 2, faster than on the Mac: a transient GPU droplet, the
  PDF sent to it, the output comes back, delete. Source:
  docs.digitalocean.com/products/droplets/details/pricing/.
- 2026-10-19: Use (b) made concrete: Surya 2 (Fran: "../lapide-v2 and
  ../old-hebrew-bible/lapide are good examples").
  lapide-v2/docs/research/surya-2.md: surya-ocr 0.22.1, model
  datalab-to/surya-ocr-2-gguf (1.4 GB) via llama-server (build b11201,
  Metal): about 90 s per page on an M2 (21 min for 14 pages, 8
  parallel slots); half the character error rate of Surya 1, reading
  order and layout labels (PageHeader = the Migne columns).
  old-hebrew-bible/lapide: 20+ PDF volumes (OT_01_genesis ...
  NT_21_apocalypsis); the whole edition is thousands of pages, which
  is days or weeks on the Mac. GGUF + llama-server is portable:
  llama.cpp with CUDA on a transient GPU droplet (billed per second),
  or several droplets in parallel (pages are independent, so the
  split is trivial). To measure BEFORE deciding: pages per hour on a
  single GPU droplet vs. the hourly price; a snapshot image with
  llama-server CUDA and the model on disk (so the 1.4 GB is not pulled
  at every start). Weights licence (modified AI Pubs Open Rail-M:
  personal/research use is free): our private use fits; to be
  reviewed before any public use.

## Original (Latin)
titulus: VPS ut servus aedificationis: applicatio in amalgama unam .c, ad hospitem missa et ibi compilata

corpus:
Franus 2026-10-19 (post hospitium v3 vivum): "at some point it would be nice to have a library for maybe using a vps as a build server? so ideally this would do something like make an amalgalm single file to compile (which should be particularly possible here because we won't have any objective c files, etc) and then copy the single c file to the server and compile it or something like that. but we don't have to worry about that yet". Nunc: tools/linux/aedificare.sh in OrbStack (alpine/musl, --platform linux/amd64, Rosetta) - Franus OrbStack servat pro nunc. Materia iam praesens: clausura bin/aedilis --varians posix --partes (variantes _posix, sine .m), machinatio amalgamationis domus (silva/amalgama, bearssl_amalgama, tools/amalgamata_probare.sh), dimittere.sh (scp + ssh). Considerandum: venditi (sqlite, bearssl) cum vexillis laxis in amalgama eadem aut separati; compilator in hospite (gcc/musl) vs. hospes brownfield (villa: aedificationes iuxta servitia viva vitare - fortasse VPS proprius aedificationis).

## Audit (2026-12-15)
verdict: still valid
evidence: no build-server library found: no 'rhubarb-transient' tag
  anywhere in .c/.h/.sh/.py, no droplet create/delete in
  include/oceanus.h. tools/linux/aedificare.sh (OrbStack) is still the
  Linux build. The materials named (silva/amalgama, silva/amalgamare.sh)
  still exist. No recorded decision found in decreta.json.
suggest: keep (it is a parked wish; Fran said "we don't have to worry
  about that yet")
