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
