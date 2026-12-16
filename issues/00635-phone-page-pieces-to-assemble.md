<!-- issue 00635 | source: audit of 2026-12-15 | written 2026-12-15 -->
# The phone page: pieces to assemble from what the house already has

status: open
kind: work item
evidence level: read (found by reading on 2026-12-15 at dd41b2c2e; not run)
severity: medium
confidence: likely
area: hospitium (HTTP server), vitrea_servus, imago_photographica, qr, rete, json
platforms: macOS first; Windows later (needs `rete-has-no-windows-body`)
found by: X6-phone-lane.md, "Shortest list of pieces to write for the phone page", with F1-F7

## What is wanted

While the game runs on the television, a phone in the house pairs
by scanning a QR code on the screen, opens a page served by the
game, sees the things the player holds, and sends back a sentence
and optionally a photo. The game files each request with its
photo, turned upright, scaled down and without location, beside it.

## What already exists (at dd41b2c2e)

- A full pairing precedent: `apps/forum/forum.c:1684-1830` runs a
  `vitrea_servus` on 0.0.0.0, keeps a 64-hex token in
  `~/.rhubarb/forum.tessera`, lists every LAN address with
  `rete_addressus_locales`, and makes one QR per address of
  `http://<addr>:<port>/?clavis=<token>`; `lib/vitrea_servus.c:420-445`
  turns the key into an HttpOnly SameSite=Strict cookie and
  redirects it out of the address bar.
- An upload precedent: `apps/exemplar/exemplar_nucleus.c:402-408`
  serves `<form enctype="multipart/form-data">` with a file input
  and reads it with `colloquium_fila` under a 64 MB limit
  (`EXEMPLAR_PETITIO_MAXIMA`, exemplar_internum.h:29).
- The photo pipeline built for this page:
  `include/imago_photographica.h` (decode JPEG, EXIF orientation,
  exact downscale, P3 to sRGB, PNG copies without EXIF, an STML
  record keyed by SHA-256, a receipt, and English refusal lines).
  HEIF is recognised and refused by name.
- Limits to remember: hospitium refuses requests over 1 MB unless
  `petitio_maxima` is raised (413 before the body); chunked request
  bodies get 411; plain HTTP only.

## Pieces, in order of the request's path

Parallel unless a wait is named.

1. **Phone server, inside the game (Mac first).**
   A bare hospitium on 0.0.0.0 with `petitio_maxima` raised (e.g.
   16 MB) and the token checked by cookie, copying vitrea_servus's
   `?clavis=` to cookie step (about 40 lines); or vitrea_servus
   itself once it allows larger requests and added routes (issue
   `vitrea-servus-cannot-take-photo-uploads`). Set
   `directorium_temporarium` explicitly (the default is `/tmp`).
   House calls: `hospitium_creare`, `hospitium_praebere` (GET /,
   GET /tenta, POST /mittere), `hospitium_gressus(h, ms)` once per
   frame from the game loop, `colloquium_quaestio`,
   `colloquium_crustulum`, `colloquium_crustulum_ponere`,
   `colloquium_redirigere`.
2. **The page.** One static HTML with the held-things list, a
   textarea and `<input type="file" accept="image/*" capture>`; the
   list fetched as JSON from GET /tenta.
   House calls: `colloquium_respondere` or
   `hospitium_directorium_servire` for the page;
   `json_objectum_creare`, `json_tabulatum_addere`, `json_scribere`
   for the list; `colloquium_respondere_filum(col, 200, "image/png",
   via)` for the small pictures (the 256-pixel PNG of piece 4).
3. **Send handler** (POST /mittere).
   House calls: `colloquium_forma(col, "sententia")`,
   `colloquium_fila(col, &fila)` (each file has `via`, `mensura`,
   `mimen`, `sigillum_hex`), `colloquium_filum_retinere(col,
   &fila[k], via_nova)` into the request's folder; the record (held
   things in order, place, sentence, time) with `json_scribere` or
   as STML; `colloquium_redirigere(col, 303, "/")`.
4. **Photo intake**, on the retained file.
   House calls: read the file (`filum`), then
   `imago_recordum_facere(datum, n, {256, 1600}, 2, NIHIL, p, &rec,
   exemplaria)` for two PNG copies; write them and
   `imago_recordum_scribere` / `imago_receptionem_scribere` beside
   the request; on refusal send back
   `imago_photographica_nuntius(status, de.forma)` to the page.
   Show and share only the derived PNGs: the original keeps its GPS
   block, and the house has no JPEG writer to strip it.
5. **Pairing image on the television.** Waits, on Windows only, on
   `rete-has-no-windows-body`.
   House calls: `rete_addressus_locales(tabulatum, VIII)`; build
   `http://addr:port/?clavis=token` as forum.c:1764 does;
   `qr_generare(chorda_ex_literis(url, p), QR_ECC_M, p)`;
   `qr_modulus(&qr, x, y)` per module into an image with
   `imago_creare` and `imago_rectangulum` (a 4-module white border;
   no house call turns a QR grid into pixels yet); hand it to the
   game's texture upload. One QR per candidate address, as forum
   does.

## Open questions

- Bare hospitium or vitrea_servus with a small change (piece 1).
- Whether the payload of a URL with a 64-hex token fits QR version
  X at ECC M (estimated about 100 bytes; not computed).
- Whether Safari's file field always transcodes HEIC to JPEG (the
  spec says so; not tested).

## How to verify

On the Mac with the game running: scan the QR on screen with a
phone on the same network, see the held things, send a sentence and
a 5 MB photo, and find in the request folder the record, the two
PNGs (upright, no EXIF) and the receipt; a HEIC photo gets the
English refusal line on the phone.
