# Auditus capitum: header comments against code (2026-12-15)

Five read-only review agents (Opus 5.5) compared what 31 headers promise
with what the code does. Nothing was changed. Each line is a finding to
decide: fix the comment, fix the code, or leave it. Fran reviews headers,
so none of these were applied.

Checked by Claude in the main session: only B1 (nuntium). Everything else
is the agent's own reading of the code, graded by the agent.

Grade: C = certain, L = likely.

## A. Real bugs (code is wrong, not only the comment)

- **A1 nuntium, hostile length prefix (C, checked).** `_lector_habet_bytes`
  (lib/nuntium.c:134) tests `positio + n <= mensura` in unsigned 32 bits,
  and the varint length is cast from 64 bits (lib/nuntium.c:709). A length
  near 2^32 wraps, passes, and returns a chorda past the buffer with no
  error set; 2^32+5 is cut to 5. `nuntium_saltare_field` (549-554) has the
  same flaw. No test feeds hostile lengths.
- **A2 tcp, timeout looks like "try again" (C code, L effect).** Blocking
  sockets get SO_RCVTIMEO/SO_SNDTIMEO (30 s). A timeout gives EAGAIN, which
  becomes TCP_ITERUM / 0. `tcp_mittere_omnia` (lib/tcp_posix.c:636-641)
  treats 0 as "sleep 1 ms and retry" with no deadline: a stalled peer
  spins forever instead of FALSUM. tcp.h:142, 153-155, 163-171 do not say
  TCP_ITERUM can be a timeout.
- **A3 piscina_potesne_allocare ignores alignment (C).** piscina.h:192-197;
  lib/piscina.c:811-817. Fixed 16-byte pool after a 3-byte allocation:
  `potesne(13)` is VERUM, then `piscina_allocare(13)` exits. A dynamic
  pool always answers VERUM though the comment says "without growth".
- **A4 argumenta_conari_parsere can exit (C).** argumenta.h:223-232 says
  NIHIL without exiting; lib/argumenta.c:339-346, 361-368 `exit(I)` past
  128 positionals or 128 stored values (`tool *.txt` with 129 files).
- **A5 argumenta, `--opt=value` cut at about 250 characters (C).**
  lib/argumenta.c:392-402 copies into a 256-byte buffer.
- **A6 flatura_maxima_magnitudo_compressa is not a maximum (C).**
  flatura.h:216-224; lib/flatura.c:2254-2263 bounds stored blocks only.
  Fixed Huffman can be 1/8 larger (1000 bytes -> 1145 against 1023); empty
  input gives 23 against 18. Already known in
  lib/flatura.interrogationes.stml:71-80; the header was never corrected.
- **A7 base64_decodificare accepts malformed padding (L).** base64.h:59;
  lib/base64.c:212, 226, 66-77. "AB=C" and "AB==CDEF" decode "successfully".
- **A8 stml labels: tab handling is inconsistent (C).** `habet` and
  `numerus` treat tab as a separator; `removere` and `capere` split on
  space only (lib/stml.c:9659, 9814). `stml_titulum_commutare`
  (9905-9925) ignores the results, so it can return FALSUM while the label
  is still there (stml.h:847).
- **A9 git_aperire refuses a SHA-1 repository whose config contains the
  substring "sha256" anywhere (L).** lib/git.c:603-617.
- **A10 http 431 only when no newline was found (C).** http.h:182-183, 533;
  lib/http.c:2668-2681, 2719-2732. A header block over 64 KB arriving
  whole in one call is accepted.
- **A11 router truncates at 16 segments instead of refusing (L).**
  router.h:42; lib/router.c:133, 200, 347-361. A 20-segment request can
  match a 16-segment route.
- **A12 credo: more than 16 suite fixture volumes (C, edge).**
  credo.h:1041-1042; lib/credo.c:2567-2568, 2657-2666, 2740-2751. The
  extras are flagged as leaks and their live files deleted.
- **A13 credo: arena allocation failure returns without a SUITA line (C,
  rare).** lib/credo.c:3265-3270, 3377-3382. Reported as a crash; the
  suite's temporary area is left behind.
- **A14 chorda_ut_i32 accepts " -5" on Windows (C by standard, not run).**
  chorda.h:267-268; lib/chorda.c:1083-1105 rejects '-' only as byte 0.
- **A15 volumen_error can name a stale failure or none (L).**
  lib/volumen.c:551-564, 1892: `erratum` is cleared only at the start of
  `volumen_massam_condere_ex_filo`; ROLLBACK resets sqlite's message.

## B. Comment promises something the code does not do

- **tabula_dispersa_inserere** says FALSUM on allocation failure; growth
  uses `piscina_allocare`, which exits (tabula_dispersa.h:85-87;
  lib/tabula_dispersa.c:221-223). An empty key also returns FALSUM. (C)
- **tabula_dispersa `_literis` lookups** always hash with FNV-1a and
  compare raw bytes, whatever the table was built with: "not found" for
  present keys (tabula_dispersa.h:111-124; .c:469-474). (C)
- **chorda_aedificator_finire** says the builder is destroyed; it stays
  usable and shares the buffer with the result (h:229-232; c:697-714). (C)
- **chorda_aedificator.h:25** example calls
  `chorda_aedificator_appendere_integer`, which does not exist. (C)
- **chorda_ex_bytes_legibilis** divides by 1000; the examples assume 1024
  (chorda.h:412-418; chorda.c:2190-2210). (C)
- **filum_appendere_firmiter** and **filum_seram_capere** say Windows is
  unsupported; both are implemented (filum.h:181-182, 364-365;
  filum.c:913-952, 1748-1789). The Windows lock is mandatory, not
  advisory. (C)
- **http tempus** never bounds the TCP connect, and a connect or handshake
  timeout gives HTTP_ERROR_CONNEXIO, not TIMEOUT (http.h:221-225;
  tcp_posix.c:260-295; http.c:1265-1291). (C)
- **tls timeout_ms = 0** is documented as infinite; all backends keep the
  30 s default (tls.h:69). (C)
- **TcpServusOptiones.tergum** is never read (tcp.h:221). (C)
- **router piscina** is unused; param values are views into the caller's
  path buffer (router.h:163; router.c:244). (C)
- **http_exsequi error text** recommends `http_exsequi_rivus` for bodies
  over 1 GiB; that one fails at 16 MB (http.c:1433, 851-855). (C)
- **stml_attributum_addere** with a `"` in the value builds a child
  element `<@titulus=>`; the text readers do not skip it, so the value
  leaks into the parent's text (stml.h:677-679, 43-45, 455). (C)
- **stml shallow clones** and clones of childless elements have
  `liberi = NIHIL`, and `stml_liberum_addere` then returns FALSUM
  (stml.h:931-934, 709-715; stml.c:6386, 6790-6806). (L)
- **utf8.h:63** invalid bytes are not each counted as 1 (overlong and
  surrogate forms skip the whole sequence). (C, minor)
- **argumenta.h:331, :34** examples are not C89 and fail the house
  flags. (C, cosmetic)
- **git.h:31** says short SHAs are not resolved; they are
  (git.c:1772-1776, tested). (C)
- **imago_png.h:53** says `error` is never silent; with piscina NIHIL it
  is an empty chorda (imago_png.c:161-165). (C, low)
- **credo_omnia_praeterierunt** returns VERUM with failures present when
  all are expected ones (credo.h:69-71; credo.c:197; deliberate since
  2026-10-10). (C)
- **processus PARATUS** does not mean the pipes reached EOF: a reaped
  child with pipes held by a grandchild is finished after at most 8 polls
  (processus.h:267-269; processus_posix.c:753-787, 849-899; tested). (C)
- **volumen_error** never returns NIHIL (volumen.h:130). (C)
- **credo.h:953-955** under CREDO_SUB_ASAN only the arena peak counts. (C)
- **credo.h:1010-1011** exit 1 also when no section ran. (C, low)
- **credo.h:799** `in_filio` is also VERUM in-process (Windows,
  CREDO_ISOLATIO=intra). (C)
- **credo.h:1036-1037** the TMPDIR redirect is silently skipped for a
  TMPDIR of 401 characters or more. (L)

## C. Noted by the Q&A writers (not a systematic audit)

- conspectus_dies.h: `DiesFontes.agenda` may be NIHIL, but
  `conspectus_dies_registrare` returns FALSUM for it.
- navigator_entitatum.h: the `l` key is said to open a property; the code
  does nothing on a property item. `navigare_ad` keeps the `entitas_id`
  pointer (lifetime not stated).
- navigator_petitio.h: `dimittere` also works on an unfinished fetch.
- chronica_eventus.h: `columna` called a byte offset; the worklog says
  screen cells.
- arca_situla.h: `capere` says at most 16 MiB; no size check (deferred
  minor M9). "Already there" counts as success, but a locked bucket's 409
  is a hard failure (worklog 2026-12-08, open).
- moderamen_fons_forma.h: "postea Windows" is out of date.
  moderamen_stml.h: `scribere_stml` also returns empty for unknown
  familia and NIHIL arguments.
- processus.h:33, 234, 265 say select(); the code uses poll().
  persistentia.h:169 "Legit eventus" only opens the log.

## Clean

xar, internamentum, tempus, json, url, uri, reactor, imago, sonus, silex,
persistentia.

## D. Second wave (five more agents, 34 more headers)

Checked by Claude in the main session: only D1 (selectio chain).

### Real bugs

- **D1 selectio: only the last two parts of a selector are tested (C,
  checked).** `selectio_congruit` (lib/selectio.c:1318-1379) matches the
  last compound and one relation to the one before it;
  `_sequentia_congruit` compares a single compound and no caller walks
  the rest. `div > p .x` matches any `.x` under a `p`, with or without a
  `div`. Affects `stml_quaerere`, `stml_quaerere_omnes`,
  `selectio_invenire_*`, `stml_proximus_maior`. The test at
  probationes/probatio_selectio.c:527 has no case that should fail.
- **D2 selectio: the static selector cache keeps pointers into the
  caller's interning table (C by reading).** lib/selectio.c:1492-1561,
  248, 287, 326, 381, 449, 1003. Same selector text after the first
  caller's pool is destroyed reads freed memory.
- **D3 selectio: malformed selectors return successus VERUM (C).**
  lib/selectio.c:670-673, 695-699, 726-765. `div, p` matches only `div`;
  `div >` and `div > [bad` succeed.
- **D4 macho: real universal binaries exit the process (C).** The magic
  is loaded little-endian (macho_filum_ex_memoria), so a real fat file
  reads as the byte-swapped magic and `_macho_verificare_magicam` calls
  exire(I). The header's own /usr/bin/file example dies. No fat test.
- **D5 macho: load-command readers read past the command and the file
  (C).** dylib name offset, LC_MAIN entryoff and LC_UUID are read with no
  cmdsize check; `chorda_ex_literis` scans unbounded.
- **D6 macho: fat-arch bounds test wraps in 32 bits; arch[0] read without
  a size check (C; reachable only through D4's wrong-order magic).**
- **D7 macho.h:134 `MACHO_LC_DYLD_INFO_ONLY` has no parentheses (C,
  latent, no user today).**
- **D8 musicxml: s64 overflow in duration scaling (C that it overflows).**
  lib/musicxml.c:782, 1367, 2022; factor up to 2^31-1 times a value up to
  about 2e14, unchecked. Breaks "nihil rotundatur / numquam ruina".
- **D9 paginarium: altitudo 0 or latitudo 0 loops forever, memory grows
  (C).** lib/paginarium.c:177-347.
- **D10 paginarium: verse detection reads past the paragraph (C).**
  lib/paginarium.c:66-111 against paginarium.h:9.
- **D11 multipart: fields after the 32nd are silently dropped (C).**
  lib/multipart.c:19, 166-169, 199-202; the adders return vacuum.
- **D12 communio_tesseram_legere accepts a file longer than 43 characters,
  cut to 43 (C).** communio_cliens.h:203-205; lib/communio_cliens.c:1550
  passes capacity 43, not 44 (secretum.h:40-44 says how). A wrong token is
  loaded, the server answers 401, the client marks itself refused.
- **D13 communio_cliens_pulsum_inscribere with bad input cancels a
  pending good registration (C, low).** lib/communio_cliens.c:1448-1457.
- **D14 hpack: Huffman buffer size wraps for n of 2^29 or more (C on the
  arithmetic; not reachable through http2.c:605, which caps the block).**
  lib/hpack.c:332-333.
- **D15 uuid_ex_chorda does not check the dashes (C, small).**
  lib/uuid.c:360-364.
- **D16 fiducia_der: partes is not re-zeroed on most FALSE returns (C,
  small; the in-tree caller ignores partes on FALSE).**
  fiducia_der.h:38-39; lib/fiducia_der.c:172-277.
- **D17 horreum `_numerus`: s64 overflow on server-supplied digits (C,
  low harm).** lib/horreum.c:217-232, 2636.

### Comment promises something the code does not do

- argon2id.h:12-13 "piscina propria ... destructa", "allocatio UNA": two
  allocations from the CALLER's pool, only zeroed (argon2id.c:444, 458).
  lib/arca_phrasis.c:372 passes its caller's pool; lifetime not checked.
- "NIHIL if memory runs out" can never happen (piscina_allocare exits):
  argon2id.h:43, hpack.h:108-109, tls13_recordum.h:42-43,
  fiducia_catena.h:20. custodia.c:291 plans a recovery that cannot run.
- aead.h:38-40 "signum PRIMUM probatur": decryption happens in the same
  pass, the buffer is wiped on a bad tag. Outcome as promised.
- uuid.h:58 names `UUID_NAMESPACE_DNS`, which is not defined anywhere.
- communio_cliens.h:8-9 batch "at most 512 KB" is not a hard cap (one
  large act goes alone; JSON escaping is not counted). :19-20 "retry
  after 30 s" is 1 s when mora is 0.
- pulsus_forma.h:21-23 omits `content-available` from the aps object.
- horreum.h:510-512 delay formula ignores the 60 s doubling cap and the
  600 s Retry-After cap.
- http2.h:82 the outgoing view can move (memmove) when another frame is
  queued before it is consumed; the current caller is not affected.
- quaerere.h:29 `QUAERERE_BONUS_INITIUM` is never used.
- paginarium.h:17-22 and macho.h:23-28, 43, 369, 411 examples do not
  compile (wrong type; C99 declarations). macho.h:159, 192 misplace
  where the process exits.
- dialogus.h:116 says the overlay dims the background; it does not.
  admonitiones.h:49 omits a second FALSUM case.
- imago_forma.h: HEIF brand list is incomplete; `ImagoRelatio.causa` also
  carries plain reasons. dithering_exemplaria.h: "grisei" default differs
  for palette index I. graphis_specimen.h: sheet size is the old one.
  scaena_latus.h: "nullum ostium in $world" is out of date. fiducia.h:
  "postea fiducia_windows.c" and "Ambae" are out of date.

### Clean (second wave)

blake2b, signatura_aws, tessera_es256, arca_segmentum, arca_anulus,
aerarium, communio_forma, statua_glb, sonus_wav, qr, differentia,
excerptum, plist, http2_forma, tls13_nuntii. Spot-checked only: arca,
gabc, musicxml.

## E. Third wave (three more agents: scrinium, secretum, custodia, mensura, xar again, magnus, fractio, pecunia)

None of these was re-checked by the main session.

### Real bugs

- **E1 secretum_legere: a read error partway through is reported as
  success with a truncated secret (C).** secretum.h:46-47;
  lib/secretum_posix.c:59-73 (read() == -1 breaks with status BENE and a
  partial *lecta); lib/secretum_windows.c:202-218 the same. custodia is
  safe only because it demands exactly 32 bytes.
- **E2 custodia: a full reactor loses the job and jams the queue (C on
  the path; needs 64 labors in the reactor).** lib/custodia.c:289-293
  ignores the result of reactor_laborem_adicere; the callback never
  fires, the slot stays CURRENS, `currentia` never drops, the argon2id
  pool leaks.
- **E3 custodia: throttle shift overflows for frenum_conatus of 25 or
  more (C; default V is safe; the value comes from configuration).**
  lib/custodia.c:630 `CUSTODIA_MORA_BASIS << (defectus - n)` on int.
- **E4 mensura_condere loses a run whose initium line is over 4096 bytes
  (C).** lib/mensura.c:101, 415, 488, 642, 951: fgets splits the line,
  both pieces count as malformed, the diarium is deleted, the orphan
  finis is skipped. No test covers a long argv.
- **E5 mensura session keys truncate the time on Windows (L).**
  lib/mensura.c:130-131, 149-150 `%012lx` with a 32-bit long.
- **E6 mensura_ex_linea accepts numbers followed by junk (C).**
  lib/mensura.c:301-305, 314-317 check only finis == tabula.
- **E7 mensura number reader: s64 overflow on 20 or more digits (C).**
  lib/mensura.c:57.
- **E8 scrinium_claudere ignores SQLITE_BUSY from sqlite3_close and drops
  the handle (L).** lib/scrinium.c:408-409.
- **E9 xar: a magnum array with primum 1 or 2 exits the process at
  segment 31 instead of the named refusal (C, low).**
  lib/xar.c:65-71; xar.h:30-33, 116-118.

### Comment promises something the code does not do

- scrinium.h:51 says ":memoria:" opens in memory; SQLite's name is
  ":memory:", so ":memoria:" makes a file in the current directory
  (scrinium.c:373). Already noted in lib/scrinium.interrogationes.stml.
- scrinium.h:83 says the error text lives as long as the scrinium;
  sqlite3_errmsg may be overwritten by the next call.
- xar.h:194 "NIHIL si allocatio fracta": the allocators exit; NIHIL only
  when the segment table is exhausted.
- scrinium.h:24-33 and fractio.h:15-19 examples mix declarations and
  code (not C89).
- From the Q&A writers: arx_caeli.h:28 example has the wrong arguments,
  and card positions are pixels, not characters; actor.h:20 says boxes
  are allocated lazily, they are not; concha.h:151
  `concha_ponere_layout` is a TODO that returns VERUM; `concha_currere`
  destroys the pool that holds the Concha itself; cursus.h:23 example has
  4 arguments, the function takes 5, and cursus.c:179 says the payload is
  copied when the pointer is stored; coloratio_computare does not check
  its own size against the table (overrun on mismatch).

### Clean (third wave)

magnus, pecunia; fractio apart from the example; xar otherwise.


## F. Final round (six agents, reports verbatim; 10-minute deadline; NOT re-checked by the main session)

Groups: servers (hospitium, mcp_servus*), push (communio_servus, pulsus, apns), web text (vicipaedia, navigator_petitio, entitates_html, conllu), sputnik, actors (actor, cursus, servitium, tractator, eventus_cauda), terminal.

### F1

AUDIT: interpres_terminalis, codificator_terminalis, series_terminalis, copia_terminalis (read-only, inside the 10-minute limit)

FINDING 1 (copia_terminalis)
- Header: include/copia_terminalis.h:21-23 says "Piscina deficiens: chorda vacua", meaning that if the pool fails, the function returns an empty chorda.
- Implementation: lib/copia_terminalis.c:16 calls base64_codificare, which uses piscina_allocare at lib/base64.c:107. Line 21 then calls piscina_allocare directly. piscina_allocare exits the process when memory runs out, so the NIHIL check at line 23 never fires.
- Consequence: a caller expecting an empty chorda when memory runs out gets a process exit instead. The promised failure path does not exist.
- Confidence: certain. Stale comment (or the code should use piscina_conari_allocare).

FINDING 2 (interpres_terminalis)
- Header: include/interpres_terminalis.h:64 and :84-85 say SGR and X10 mouse reports are placed at the centre of the cell, in our pixels.
- Implementation: lib/interpres_terminalis.c:332-335 computes `in->indicator_x = (x - I) * in->cellula_latitudo + in->cellula_latitudo / II;` in s32, and the same for y. The coordinates come from terminal input with no range check: interpres_lexema passes l->parametra[I] and [II] straight in at :746-747. series_terminalis saturates parameters only at 0x7FFFFFFF (series_terminalis.h:53, series_terminalis.c:406-409).
- Consequence: an oversized SGR mouse report, such as `ESC [ < 0 ; 99999999 ; 1 M`, causes signed overflow, which is undefined behaviour. In practice it gives wrapped, garbage coordinates in the event, in indicator_x/y, and in later drop positions. A coordinate of 0 also gives a negative position.
- Confidence: certain. Code bug.

FINDING 3 (series_terminalis)
- Header: include/series_terminalis.h:86 says `crudum` holds the bytes of the sequence, "(ESC ... finale)".
- Implementation: lib/series_terminalis.c:570-590. When ESC closes a chord in STATUS_DCS_IGNORARE, _chordam_reddere returns FALSUM, so `habet` is false and the loop continues in the same call. crudum_mensura is not reset to the single ESC; that reset only happens through `crudum_esc` at the start of the next call (lines 554-559). Every DCS body byte was already appended to crudum (line 732, up to 64 bytes).
- Consequence: an ignored DCS (for example one with ':' in its parameters) closed by an ESC that starts a new sequence in the same buffer (`... ESC [ A`) produces a CSI or ESC lexema whose crudum is old DCS bytes plus "[A", with no leading ESC. Code that inspects crudum, such as interpres _sola_fuga and the length-2 FUGA test at interpres_terminalis.c:708, sees the wrong bytes.
- Confidence: likely. It is certain from reading the code; the input is rare. Code bug.

CLEAN (no verified mismatches)
- codificator_terminalis: lib/codificator_terminalis.c checked for the entry point and consumed count, the legacy, mouse and X10 paths, LNM, and buffers. The fixed i8[IV] buffers only receive utf8_codere output, which is at most 4 bytes. The X10 codex fits in a byte.
- series_terminalis apart from finding 3: params, intermediates, chord and crudum are all bounded, and the too-many-params drop behaves as the header says.
- interpres_terminalis apart from finding 2: the kitty text buffer is i8[96], with at most 24 values of at most 4 bytes each. The glutinum truncation and the depositio "0 if no space" return match their headers.

### F2

AUDIT: vicipaedia, navigator_petitio, entitates_html, conllu (read-only; nothing modified)

1. include/vicipaedia.h:69-76: vicipaedia_url_quaestionis takes any i32 `limes` and documents nothing that limits it.
   lib/vicipaedia.c:1672-1674: `character numerus[XVI]; sprintf(numerus, "&limit=%u", (insignatus integer)limes);`. The prefix "&limit=" is 7 bytes, so any limes of 100000000 or more (9 or 10 digits) needs 17 to 18 bytes and overflows the 16-byte stack buffer.
   Consequence: a caller passing a large limit corrupts the stack. The only current caller, navigator_petitio, passes XX, so nothing triggers it today.
   Confidence: certain. Code bug (fixed-size buffer written without a bound).

2. include/navigator_petitio.h:6-7: "finis SEMEL, numquam intra navigator_petere".
   lib/navigator_petitio.c:135-141: `_differre` falls back to calling `_finire(np)` synchronously when `reactor_timer_adicere` returns REACTOR_TIMER_ERROR ("tabula timerorum plena: nihil melius"). This path runs inside navigator_petere (lines 356, 360 via _vocare 306/328) and inside navigator_quaerere (line 386).
   Consequence: when the reactor's timer table is full, `finis` runs before navigator_petere has returned the handle. A caller that stores the handle or calls dimittere in the callback then works on a petition it does not yet know about, which the header rules out.
   Confidence: certain (rare path). Code bug, or the header needs to admit the exception.

3. include/vicipaedia.h:7-8: vicipaedia_articulus returns "NIHIL solum memoria deficiente".
   lib/vicipaedia.c:1444 uses `piscina_allocare`, and 1456-1459 and 1480 use xar_creare and xar_addere (lib/xar.c:162, 205 use piscina_allocare and piscina_allocare_ordinatum). All of these exit the process when memory runs out, so the `!a`, `!a->sectiones || !servatae` and `!novus` NIHIL returns can never happen for memory. Any NIHIL that does come back comes from html_arbor_parsare instead.
   Consequence: the NIHIL-to-NAVIGATOR_VITIUM handling for memory failure (navigator_petitio.c:238, "extractio aut volumen defecit") cannot trigger, because the process exits instead of failing softly.
   Confidence: certain. Stale comment.

4. include/conllu.h:61-63: conllu_legere returns NIHIL with causa "memoria" "si allocatio fallit".
   lib/conllu.c:135, 178, 185, 257 use xar_creare and xar_addere, which go through piscina_allocare and piscina_allocare_ordinatum (lib/xar.c:162, 205) and exit when memory runs out. The "memoria" branches at 144-147, 179-183, 189-192 and 258-262 cannot be reached.
   Consequence: a caller relying on a soft "memoria" error gets a process exit instead.
   Confidence: certain. Stale comment.

5. include/conllu.h:8-9: "Linea cum campis non X aut ID malo lectionem SISTIT".
   lib/conllu.c:43-65: `_numerus` accumulates `v = v * X + digit` in an unsigned i32 with no length limit. The HEAD field gets a 9-digit cap at line 74; the ID field (lines 236, 249) gets none. An outside ID such as "4294967297" wraps to 1 and is accepted.
   Consequence: a malformed treebank line is read as a valid token with a wrong ID instead of stopping the read. conllu_arbor's consecutive-ID check can then accept it as word 1.
   Confidence: certain. Code bug (unsigned wrap on outside input), low impact.

CLEAN: entitates_html (lookup and decoding match the header: numeric references with or without ';', 0/surrogate/over-limit become U+FFFD, the C1 table, the longest match with the ';' form first, the attribute exception, and output of at most 6 bytes into a buffer of at least 8; the table count of 2231 matches MMCCXXXI). The rest of conllu (conllu_textus, conllu_proprietas, conllu_spatium_post, conllu_arbor with piscina_conari_allocare) also matches its header. The rest of navigator_petitio (statuses, abort and dismiss order, radix_fontis slicing) and vicipaedia_sedem_legere, url_articuli, url_fontis ('/' becomes %2F through url_codificare) and eventus_legere match their headers.

### F3

READ-ONLY AUDIT: communio_servus, pulsus, apns, apns_mittens (include/apns_mittens.h exists; its body is lib/apns_mittens.c)

FINDING 1. Severity: low. Confidence: likely. Type: code bug (the timeout message can never be set).
- Header: include/apns.h:56-59 (apns_mittere) says the call blocks for at most 30 s and returns VERUM with either a response or a failure written into r.
- Implementation: lib/apns.c:250-266. The return value of http2_nexus_petere is ignored. After the 30 s loop, http2_nexum_claudere(x) runs at :258. Its contract (include/http2_nexus.h:87-89) says pending requests "finiuntur cum defectu ANTE reditum", so _finis (lib/apns.c:139) runs and sets k.factum = I and r->causa to the closure cause. The check `si (!k.factum)` at :260 is therefore false whenever a request was pending. The message "apns: nullum responsum intra XXX s" is dead code on the timeout path.
- Consequence: when Apple does not answer, the caller of bin/apns sees the generic connection-closure cause instead of the timeout cause.

FINDING 2. Severity: low. Confidence: certain. Type: stale comment (the header promises more than the code does).
- Header: include/pulsus.h:118-119 (pulsus_probare) says the test notification goes to all of the person's devices that are not revoked, and returns FALSUM only if the person is unknown.
- Implementation: lib/pulsus.c:876-915 returns FALSUM only when cives_per_id fails. Sending then goes through _corpus_mittere, and lib/pulsus.c:367 skips every device whose owner is not CIVIS_ACTIVUS (_persona_activa, :203-211).
- Consequence: for a known but suspended or inactive person, pulsus_probare returns VERUM and sends nothing, so the caller cannot tell "sent" from "skipped".

NOT FINDINGS (checked and in bounds; listed so nobody re-checks them):
- lib/communio_servus.c:1683-1693: the email nexus, text and HTML buffers (512, 1024, 2048) fit their worst-case inputs.
- lib/communio_servus.c:2039: the "Signed in" page fits, worst case 497 of 512.
- lib/communio_servus.c:2079: the confirmation GET page fits, worst case 1009 of 1024. The aditus id must match a stored 26-character id, and signum is exactly 43 characters. The margin is only 15 bytes: if any of those limits grows, this sprintf overflows.
- lib/apns_mittens.c: the via buffer (280 bytes for 10 + 256 characters), the bearer buffer (7 + under 504 bytes of 512), host copies (under 256), and the order of zeroing in _finire.
- lib/pulsus.c: (i32)mora is capped at one hour.
- piscina_allocare: the NIHIL checks after it are dead code, but no header in this set promises NIHIL when memory runs out.

CLEAN HEADERS (no verified mismatches):
- include/apns_mittens.h
- include/pulsus.h, apart from Finding 2
- include/apns.h, apart from Finding 1
- include/communio_servus.h: partial. Only the email, aditus HTML-page and buffer paths of lib/communio_servus.c (2791 lines) were checked before the deadline. The rest of that file (registry, replicam_ligare return codes, acta protocol, aditus_confirmare) was not read, so it is unaudited, not clean.

### F4

READ-ONLY AUDIT: actor, cursus, servitium, tractator, eventus_cauda (all five headers and their lib/*.c files exist; there are no lib/S_*.c split files)

1. Unbounded sprintf into a fixed buffer (servitium)
- Header: include/servitium.h:77-86. servitium_registrare takes any titulus and "Automatice addit notam '#service::nomen' ad entitatem". No length limit is documented.
- Implementation: lib/servitium.c:54 declares `character nota_buffer[CXXVIII];`. Line 82 does `sprintf(nota_buffer, "%s%s", SERVITIUM_NOTA_PRAEFIXUM, titulus);` with no bound check. The prefix is 10 bytes.
- Consequence: a titulus longer than 117 characters overflows the stack buffer. That is a stack smash, and it happens after the table insert has already succeeded.
- Confidence: certain. Code bug.

2. Deregistered services come back (servitium)
- Header: include/servitium.h:83 says registrare adds the "#service::nomen" nota. Lines 100-103 describe servitium_deregistrare as "Deregistrare servitium ... VERUM si deregistratum". Lines 148-153 say servitium_discoperire registers every entity that carries a "#service::" nota.
- Implementation: lib/servitium.c:105-120. Deregistrare only calls tabula_dispersa_delere on reg->nomina. It never calls repositorium->nota_delere, which exists (include/entitas_repositorium.h:232). So the nota stays on the entity, and lib/servitium.c:294-299 re-inserts it on the next discoperire.
- Consequence: after servitium_deregistrare(reg,"x") then servitium_discoperire(reg), "x" is registered again and counted as newly discovered.
- Confidence: certain. Code bug.

3. Discovery truncates long names to 63 bytes (servitium)
- Header: include/servitium.h:150-151 says discoperire "extrahit nomen post praefixum, registrat".
- Implementation: lib/servitium.c:278-291 clamps the name to LXIII bytes in `nomen_buffer[LXIV]`. registrare accepts names up to 117 bytes before it overflows (see finding 1).
- Consequence: a service registered with a 64-117 character name gets its nota rediscovered under a truncated key. That creates a second, wrong entry and counts it as discovered.
- Confidence: certain. Code bug.

4. Header example does not compile (servitium)
- Header: include/servitium.h:25 shows `registrum_servitii_creare(piscina, repo);`.
- Implementation: the prototype at include/servitium.h:66-70 and lib/servitium.c:10-14 takes three arguments (piscina, repositorium, intern).
- Consequence: the example is a compile error.
- Confidence: certain. Stale comment.

5. Header example does not compile (cursus)
- Header: include/cursus.h:27 shows `cursus_mittere(cursus, destinatio_id, "tick", NIHIL);`, which is 4 arguments.
- Implementation: cursus_mittere (include/cursus.h:97-103, lib/cursus.c:157-163) takes five: cursus, mittens_id, destinatio_id, genus_nuntii, datum.
- Consequence: the example is a compile error. Even with the right count, the arguments would be shifted, with destinatio_id landing in mittens_id.
- Confidence: certain. Stale comment.

6. Header example does not compile (tractator)
- Header: include/tractator.h:26 shows `registrum_tractatoris_creare(piscina);`.
- Implementation: it takes (piscina, intern) at include/tractator.h:102-105 and lib/tractator.c:41-44.
- Consequence: the example is a compile error.
- Confidence: certain. Stale comment.

7. registrum_tractatoris_habet answers yes for any message when a fallback exists (tractator)
- Header: include/tractator.h:162 says "Verificare si tractator registratus" for (genus_entitatis, genus_nuntii).
- Implementation: lib/tractator.c:256-263 returns `invenire_literis(...) != NIHIL`. invenire (lib/tractator.c:216-220) falls back to reg->fallbacks.
- Consequence: once any fallback is set for an entity genus, habet returns VERUM for every message genus, including ones never registered.
- Confidence: certain. Code bug, or the comment needs to say it counts fallbacks.

8. Lookups allocate in the arena on every call (tractator)
- Header: include/tractator.h:155-167 presents invenire_literis and habet as queries ("Quaestio").
- Implementation: lib/tractator.c:242-246 calls chorda_ex_literis twice per lookup. Each call does a piscina_allocare copy (lib/chorda.c:37) and may also intern a new string.
- Consequence: calling habet or invenire_literis in a loop or every frame grows the registry's arena without bound, even though nothing is written.
- Confidence: certain. Code bug.

9. registrum_tractatoris_numerus leaves out fallbacks (tractator)
- Header: include/tractator.h:174 says "Numerus tractatoris registratorum".
- Implementation: lib/tractator.c:270-296 sums only reg->genera sub-tables. Handlers registered with ponere_fallback are never counted.
- Consequence: a registry holding only fallbacks reports 0 handlers.
- Confidence: likely. Code bug or stale comment.

10. nuntius_datum_capere_s32 reports success on out-of-range values (actor)
- Header: include/actor.h:114-116 says "VERUM si inventum et conversio successit".
- Implementation: lib/actor.c:36-43 calls `strtol` with no ERANGE or range check, then `*resultus = (s32)val;`.
- Consequence: "4294967296" returns VERUM with value 0. "2147483648" returns VERUM with a wrapped negative value.
- Confidence: certain. Code bug.

11. nuntius_datum_capere_s64 overflows silently (actor)
- Header: include/actor.h:124-130 is the s64 counterpart of the "conversio successit" contract.
- Implementation: lib/actor.c:96 computes `val = val * X + ...` with no overflow test.
- Consequence: a numeric string longer than 19 digits causes signed overflow (undefined behaviour), and VERUM is returned with garbage.
- Confidence: certain. Code bug.

12. Long values are truncated before parsing, so trailing junk passes (actor)
- Header: include/actor.h:114-138 says conversion must succeed.
- Implementation: lib/actor.c:28-34 clamps the s32 input to 63 bytes, and lib/actor.c:135-141 clamps the f64 input to 127 bytes. The `*endptr != '\0'` check only sees the clamped copy.
- Consequence: a 64+ byte value such as 63 zeros followed by "x" parses as 0 with VERUM, although the full value is invalid.
- Confidence: certain. Code bug (low impact).

13. Dropped events still use up the payload buffer (eventus_cauda)
- Header: include/eventus_cauda.h:50, 56-57 and 78-80. impellere returns FALSUM when the ring is full. Depositio says "tabula sine loco -> FALSUM, nihil impulsum".
- Implementation: lib/eventus_cauda.c:74-77 and 97-102 copy the bytes and advance textus_mensura before calling eventus_caudae_impellere. When the ring is full (256 events), the event is dropped but the bytes stay allocated. They are reclaimed only by lectio_incipit on an empty queue.
- Consequence: under ring overflow, text and path payloads the caller never receives fill the 64 KiB area. Later text events get needlessly truncated, and later drops are refused.
- Confidence: certain. Code bug (low impact).

14. "NIHIL si fractura" cannot happen for out-of-memory (actor, cursus, servitium, tractator)
- Headers: include/actor.h:59 (nuntius_creare), include/actor.h:192 (capsa_creare), include/cursus.h:67, include/servitium.h:64 and include/tractator.h:100 all say "Redde: ... NIHIL si fractura".
- Implementation: every allocation path uses piscina_allocare, which is fatal (lib/piscina.c:493-499 passes VERUM as `fatalis`), so the `si (!x) redde NIHIL` checks are dead. This is at lib/actor.c:204, 517; lib/cursus.c:119; lib/servitium.c:23; lib/tractator.c:26, 53. Only bad arguments, or a failed intern or table insert, produce NIHIL.
- Consequence: a caller cannot recover from memory exhaustion as the docs suggest, because the process exits instead.
- Confidence: certain. Stale comment.

Clean headers: none is fully clean. eventus_cauda has only finding 13: every other contract I checked in it holds (capacity and textus constants, coalescing with EVENTUS_EXEMPLA_MAXIMA = 64, mensura 0 returning FALSUM, residuum truncating toward zero, FIFO extrahere). The cursus header's only finding is its example (5); its other documented behaviour matches lib/cursus.c.

### F5

AUDIT sputnik_lexema / sputnik_parser / sputnik_interpres (read-only, nothing modified)

1. Negative indices are not rejected: the `idx < 0` checks can never be true (code bug, certain)
- Header: include/sputnik_interpres.h:29-34 describes halt-immediate error handling. The `< 0` guard is the code's own promise.
- Implementation: lib/sputnik_interpres.c:3764 (array index assignment), :3990 (array index read) and :4030 (string index read) all do `i32 idx = (i32)index.ut.numerus; si (idx < ZEPHYRUM || idx >= ...)`. i32 is unsigned (latina.h:4073), so `idx < ZEPHYRUM` is always false. Converting a negative double to unsigned is undefined behaviour; on arm64 it saturates to 0. charAt at :1573 passes the same cast into chorda_character_ad, whose `index < ZEPHYRUM` test (lib/chorda.c:1975) is also dead.
- Consequence: on this Mac, `arr[-1]` reads `arr[0]`, `arr[-1] = v` silently overwrites element 0, `"abc"[-1]` gives "a", and charAt(-1) gives the first character, where the code clearly meant to raise "Index extra limites".
- substring and slice already got this exact fix to s32 on 2026-07-17 (comments at :1683 and :1043). These four sites were missed.

2. sputnik_lexator_aspicere and sputnik_lexator_finis change lexer state (code bug, certain)
- Header: include/sputnik_lexema.h:221 says "Aspicere proximum lexema sine consumptione", i.e. peeking does not consume.
- Implementation: lib/sputnik_lexema.c:1231-1250 saves and restores only positus, linea and columna. sputnik_lexator_legere also changes `template_profunditas`: `++` at the start of an interpolation (around :560), `--` in the template continuation (around :697). It also changes `bracchium_profunditas` in the `{`/`}` cases (around :1185-1196). sputnik_lexator_finis (:1256) calls aspicere, so it has the same side effects.
- Consequence: when a caller peeks before reading, the depth is counted twice. Peeking at `` `a${ `` leaves template depth at 2. Peeking at a `{` inside an interpolation means the closing `}` is lexed as BRACCHIUM_C instead of a template continuation, so the template never closes and the token stream is wrong.

3. The header examples would not compile, or would fail if run (stale comment, certain)
- include/sputnik_parser.h:25-27 calls `chorda_ex_constante(...)`. No such function is defined anywhere in include/ or lib/, so the example does not compile.
- Both examples use the keyword `let` (sputnik_parser.h:26; sputnik_interpres.h:29-31, `"let x = 2 + 3; x * 2"`). The lexer's keyword is `sit` (lib/sputnik_lexema.c:19), so `let` lexes as an identifier. Parsing then fails at `x` with "Expectabatur ; post expressione" (lib/sputnik_parser.c, in _parsere_sententiam).
- The interpres example also has no final `;` after `x * 2`, which is a second parse error.
- Consequence: `r.successus` is FALSUM, not 10.0 as the example's comment says.

4. sputnik_valor_ad_chordam prints large whole numbers and currency amounts wrong (code bug, certain)
- Header: include/sputnik_interpres.h:261-265 says it converts a value to a string.
- Implementation: lib/sputnik_interpres.c:480-483 takes the integer path for whole numbers within ±1e15, but then casts to s32. Any value with |n| ≥ 2^31 (for example 3000000000) is an out-of-range conversion, which is undefined behaviour, so it prints garbage.
- Currency has the same problem at :518: `(s32)pars_integra` mangles amounts of 21474836.48$ or more.
- Consequence: print and string conversion of ordinary large numbers or currency give wrong text.

5. Parsing a currency literal can overflow a signed 64-bit integer (code bug, certain, low practical impact)
- Implementation: lib/sputnik_parser.c, `_parsere_pecuniam` (around :455-480). It computes `pars_integra = pars_integra * X + digit` and then `pars_integra * C` on s64 with no overflow check. The lexer accepts any number of digits.
- Consequence: a literal such as `99999999999999999999$` causes signed overflow (undefined behaviour), giving a wrong value rather than a parse error.

6. "Redde NIHIL si fractura" is only true when piscina is NIHIL (stale comment, likely)
- Header: include/sputnik_lexema.h:191 says it returns NIHIL on failure.
- Implementation: lib/sputnik_lexema.c:946-950 uses piscina_allocare, which exits when memory runs out. The only NIHIL return is the piscina==NIHIL guard at :941-944.
- The same dead `== NIHIL` checks after piscina_allocare appear in the lexer string and template buffers (:442, :551, :679) and in parser _creare_nodum (lib/sputnik_parser.c:217).
- Consequence: a caller cannot get a recoverable failure from running out of memory.

7. One brace counter is shared by all nested template levels (code bug, likely)
- Implementation: lib/sputnik_lexema.c holds a single `bracchium_profunditas`. It is only checked for zero (around :1100) and is not saved per template level.
- Consequence: `` `${ {a: `${x}`} }` `` mis-lexes. The `}` that should end the inner interpolation is treated as a plain brace, because the outer object's `{` is still counted.

8. substring cuts off at an embedded NUL character (code bug, certain, minor)
- Implementation: lib/sputnik_interpres.c:1722-1726 copies the bytes into a buffer and then rebuilds the result with `chorda_ex_literis(buffer)`, which stops at the first NUL. The lexer supports the `\0` escape (lib/sputnik_lexema.c:399).
- Consequence: `"a\0b".substring(0,3)` returns a string of length 1.

Clean headers: none. All three have at least one verified finding: sputnik_lexema (2, 6, 7), sputnik_parser (3, 5), sputnik_interpres (1, 3, 4, 8).

### F6

AUDIT REPORT: hospitium, mcp_servus, mcp_servus_http, mcp_servus_canalis (read-only; nothing built, run or changed)

I found three real mismatches. All are low severity, and none is a memory-safety bug.

FINDING 1: the line-length limit is not exact
- Header: include/mcp_servus_canalis.h:11-12 says "linea ultra MCP_CANALIS_LINEA_MAXIMA connexionem claudit". The limit is 1 MiB.
- Implementation: lib/mcp_servus_canalis.c:352-368 (`_lineas_tractare`) handles every complete line in the buffer first. Only after that does it check `k->lectio.longitudo > MCP_CANALIS_LINEA_MAXIMA`, and it checks only the leftover partial line. `_legere` reads in chunks of 16 KiB (FRUSTUM_LECTIONIS, line 383). So the leftover can be up to 1 MiB, and the next chunk can add up to 16383 more bytes plus the '\n'. That whole line is accepted and handed to mcp_servus_tractare.
- Consequence: a peer can send a line of up to about 1 MiB + 16 KiB and have it handled. The connection is not closed as the header promises.
- Confidence: certain. Code bug (small overshoot of the limit).

FINDING 2: mcp_servus_tractare can return VERUM without calling reddere
- Header: include/mcp_servus.h:145-149 says "'reddere' SEMEL vocatur pro omni corpore ... VERUM si responsum iam redditum".
- Implementation: lib/mcp_servus.c:847-850 returns VERUM when `!servus || !piscina`, and never calls reddere.
- Consequence: a caller that waits for reddere to send its reply gets VERUM ("already answered") but nothing was sent, so its client never gets a response. Both transports in the tree check these arguments first, so today only an outside or direct caller would hit this.
- Confidence: certain. Code bug (an argument-check path breaks the documented promise).

FINDING 3: the stdio loop does not report a failed write of a deferred response
- Header: include/mcp_servus.h:230-231 says mcp_servus_stdio_currere returns "0 ad EOF, I si scriptura fracta".
- Implementation: lib/mcp_servus.c:994-998 sets `l->status = NIHIL` once a call is deferred. `_stdio_reddere` (lib/mcp_servus.c:939-944) records a write failure only `si l->status`, so a failed write of a later deferred response is dropped. The loop then returns 0 at EOF. A related problem: deferred calls still pending at EOF keep their memory pool, and if they are answered after the function returns they write to `extra`.
- Consequence: a caller sees status 0 (clean end) even though a deferred response was never delivered.
- Confidence: certain. Code bug (deferred path not covered by the status).

CLEAN HEADERS (no mismatch found in what I checked)
- include/mcp_servus_http.h against lib/mcp_servus_http.c: everything I checked matches.
  - 405 with Allow: POST for GET/DELETE.
  - 413 on a body over 1 MiB (MXXIV*MXXIV) or a body spilled to a temporary file; 415 for a wrong Content-Type.
  - 202 for notifications, 400 for batches and malformed JSON-RPC.
  - Unknown MCP-Protocol-Version gives 400 with -32022 and data.supported.
  - Origin checked against the allowed list, with NIHIL meaning no Origin is allowed.
  - Bearer token required on every request, and a token in the query string gives 400.
  - The token's verifier is given the configured audience URL as `audientia`.
  - 401/403 WWW-Authenticate headers, and both PRM paths are mounted.
  - Options and strings are copied into the pool.
  - The log line never includes the token.
- include/hospitium.h against lib/hospitium.c: I checked the defaults, the public helper functions and the deferred-response path, not the whole 2781-line file. Everything I checked matches.
  - Defaults: 128 connections, capped at 128. 1 MB request and 8 KB URI, taken from the parser's HTTP_PETITIO_MAXIMA_DEFALTA and HTTP_URI_MAXIMA_DEFALTA. Idle 30 s, headers 10 s, deferred response 30 s, 1 MB in-memory body. 127.0.0.1 as the default host.
  - Header cap of 32 plus 2 reserved, with CR/LF/NUL rejected.
  - "First call wins", and 500 when a handler gives no response.
  - colloquium_respondere_filum sends 404 and returns FALSUM when the file cannot be opened.
  - Deferred-response generation handle and the 503 timeout; dilatum_colloquium returns NIHIL when the handle is stale.
  - Cookie defaults: HttpOnly, SameSite=Lax, Path=/, no Max-Age, Secure only over https.
  - X-Forwarded-For / X-Forwarded-Proto trusted only from a loopback peer when procurator_fidus is set.
  - colloquium_redirigere sends 500 for a bad Location.
  - colloquium_filum_retinere renames the file and returns FALSUM if the rename fails.
  - Content-Length overflow saturates, so the 413 check still fires.
- include/mcp_servus_canalis.h: apart from Finding 1, everything matches. The fixed caller identity, at most 8 connections (the 9th is closed), dropping a last line with no '\n', the "par recusatus" message on stderr, mcp_canalis_claudere removing the socket path, the 30 s call timeout, and the return codes of pons and vocare all agree with the code.
