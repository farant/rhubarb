<!-- issue 00395 | source: tabularium 01M5AJGT18GNHCV6T2CVG7KYQ7 | written 2026-12-15 -->
# filum: twelve medium and five low findings, twelve proposed tests (library audit of 2026-10-18)

slug: filum-audit-findings
tabularium id: 01M5AJGT18GNHCV6T2CVG7KYQ7
kind: parked work
status: parcatum (parked)
evidence level: read (the audit verdict below came from reading the code on 2026-12-15; nothing run)
created: 2026-10-19   last event: 2026-10-19
tags: audit, filum, media
within: Library audit of 2026-10-18: confirmed defects (critical and
  high); probes in build/sonda/, full report in the artifact (parcatum,
  parked)
blocked by / blocks / follows / relates to: (none)

## Description
filum is the file I/O library. "Re-run" below means the auditor ran
the probe a second time to confirm.

MEDIUM (12):
- filum_copiare [copy]: re-run gives redde [return] = 1 and
  mensura_post [size after] = 0 in all 4 spellings (copying a file onto
  itself). fopen(dest,"wb") truncates the shared inode before the first
  fread, and the loop then sees EOF at once. (lib/filum.c:1058)
- filum_copiare: re-run gives redde=1, error=NIHIL,
  mensura_dest_post=0. fopen(dir,"rb") succeeds on macOS, fread
  returns 0 with EISDIR, and the loop never checks ferror(fons)
  [source]. The destination is trunca[ted] (the text is cut off here in
  the original). (lib/filum.c:1071)
- filum_legere_totum [read whole]: re-run gives mensura=3,
  error=NIHIL, bytes 00 00 00. The whole 4 GiB is allocated and read,
  then '(i32)mensura' silently truncates it. filum_mensura correctly
  reports 4294967299. (lib/filum.c:139)
- filum_lector_lineam_proximam [reader: next line]: re-run gives
  [4094] [0] [1:B], lineae=3, numerus_versus=3, in both cases. The
  chunk ending in '\r' is taken as a complete line (lines 285 and 375),
  so the next fgets retu[rns] (cut off in the original).
  (lib/filum.c:285)
- filum_lector_lineam_proximam: re-run gives [4094] [1:X] (lineae=2).
  Case 2b "a\rX\n" gives [3]. The CR is deleted and treated as a line
  end only when it falls on a 4095-byte chunk boundary.
  (lib/filum.c:285)
- filum_lector_lineam_proximam: re-run gives [2:ab] [2:ef]: 'cd' is
  silently dropped. The long-line case gives [10] [916] [1:Z]: 4084 'B'
  bytes are lost and the tail becomes its own line, so numerus_ver[sus]
  (cut off in the original). (lib/filum.c:277)
- filum_lector_lineam_proximam: re-run gives SEGV in flockfile <-
  fgets (exit code 1). lector->descriptum is NIHIL after claudere
  [close] and is never checked. (lib/filum.c:265)
- filum_existit / filum_mensura (also filum_legere_totum /
  filum_lector_aperire): re-run shows all four killed by the 2 s alarm
  inside fopen() (that is, they hang). filum_status returns redde=1.
  (lib/filum.c:152)
- filum_legere_totum: re-run gives mensura=0, datum=0x0,
  error='piscina_allocare fracta' ['pool allocation failed'] for both.
  piscina_allocare(p, 0) returns NIHIL by design (lib/piscina.c:154),
  and filum reads that as an allocati[on failure] (cut off in the
  original). (lib/filum.c:116)
- filum_scribere / filum_appendere [write / append]: re-run gives scr1
  r=0 mensura_post=5 (old content kept), scr2 r=0 existit=0, scr3 r=0
  'via vel contentum est NIHIL' ['path or content is NIHIL'].
  scriptor_scribere and appendere_firmiter return V[ERUM] (cut off in
  the original). (lib/filum.c:661)
- The whole-file write paths (filum_scribere, filum_appendere, and the
  same pattern in scribere_literis/appendere_literis) discard the
  fclose result, so a write error that stdio defers to flush time
  (EFBIG/...) (cut off in the original). (lib/filum.c:682)
- filum_copiare opens the source with raw fopen and never records it
  in the lectiones [reads] ledger (no L on success, no A when the
  source is absent); only the destination's S is recorded, so fabrica
  [the build tool] loses tha[t dependency] (cut off in the original).
  (lib/filum.c:1051)

LOW (5):
- filum_legere_totum / filum_lector_aperire /
  filum_lector_lineam_proximam / filum_seram_capere [take a lock]:
  re-run gives 'ALLOCATIO PISCINAE FRACTA' ['pool allocation failed']
  and exit code 1 in all four children. filum uses the fatal pisci[na
  allocator] (cut off in the original). (lib/filum.c:116)
- filum_error_recens [most recent error]: re-run gives 'stat fracta'
  ['stat failed'] after each of the five successes (err1 to err5).
  These functions never call _filum_error_purgare [clear error].
  seram_capere never sets an error on any of its NIHIL paths.
  (lib/filum.c:145)
- filum_status: re-run gives potest_scribere [can write] = 1 for both,
  while access(W_OK) fails. The field is S_IWUSR, the owner's bit,
  regardless of who the caller is. (lib/filum.c:1366)
- filum_existit / filum_mensura: re-run gives filum_existit(dir)=1 and
  filum_mensura(dir)=64 (the directory's st_size via fseek/ftell),
  while filum_legere_totum(dir) fails 'fread fracta'. (lib/filum.c:173)
- filum_arborem_delere [delete tree]: re-run gives redde=0 'rmdir
  fracta' with x_post=0 and sub_post=0: the whole contents are gone,
  then rmdir('.') fails with EINVAL. Draft D16 using
  '/tmp/test_rhubarb_arbor_punctum (cut off in the original).
  (lib/filum.c:999)

PROPOSED TESTS (12; cases that behave correctly but are not tested):
- filum_directorium_creare_cum_modo: fresh create under umask 022 with
  0777; existing 0755 dir coerced to 0700; path is a regular file;
  missing parent
- filum_modum_ponere / filum_directorium_creare_cum_modo: modus -1 and
  a modus with bits above 07777 (010755)
- filum_arborem_delere: tree deeper than PATH_MAX (600 levels, about
  1210 B path); subdirectory mode 0500 mid-tree; nonexistent via [path]
- filum_copiare: missing source leaves the existing destination intact;
  empty source creates an empty destination; missing destination pa[rent]
  (cut off in the original)
- filum_lector_finis [reader at end]: before any read; after reading a
  final line that has no trailing newline (short and over 4095 B);
  after the FALSUM call
- filum_lector_lineam_proximam: 1 MB line without internal newline;
  '\n' only; '\n\n'; 'abc\r\r\n'; last line without newline
- filum_appendere / filum_appendere_literis /
  filum_scriptor_aperire(APPENDERE): target file missing
- filum_scriptor_lineam_scribere: linea already ending in '\n'; linea
  NIHIL
- filum_movere [move]: existing destination; same path; directory into
  its own subdirectory
- filum_seram_capere / filum_seram_liberare [lock / unlock]: mora_ms
  [wait] 0 while contended (immediate NIHIL); mora 1 or 5 (about 10 ms
  granularity); double release; NIHIL; via a directory; m... (cut off
  in the original)
- filum_directorium_creare_cum_parentibus: length 4095 against 4096;
  '//a///b//'; 'x/../y/z'; a file as the middle segment; ''
- filum_status: status_out on failure; symlink to a directory; FIFO

Probes [sondae]: build/sonda/filum_*.c (run with ./tools/sonda.sh
VIA). Report [relatio]: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Notes
(none)

## Original (Latin)
titulus: filum: 12 media, 5 humilia, 12 probationes propositae (audit 2026-10-18)

corpus: MEDIA (12):
- filum_copiare: Re-run gives redde=1 and mensura_post=0 in all 4 spellings. fopen(dest,"wb") truncates the shared inode before the first fread, and the loop then sees EOF at once. (lib/filum.c:1058)
- filum_copiare: Re-run gives redde=1, error=NIHIL, mensura_dest_post=0. fopen(dir,"rb") succeeds on macOS, fread returns 0 with EISDIR, and the loop never checks ferror(fons). The destination is trunca (lib/filum.c:1071)
- filum_legere_totum: Re-run gives mensura=3, error=NIHIL, bytes 00 00 00. The whole 4 GiB is allocated and read, then '(i32)mensura' silently truncates it. filum_mensura correctly reports 4294967299. (lib/filum.c:139)
- filum_lector_lineam_proximam: Re-run gives [4094] [0] [1:B], lineae=3, numerus_versus=3, in both cases. The chunk ending in '\r' is taken as a complete line (lines 285 and 375), so the next fgets retu (lib/filum.c:285)
- filum_lector_lineam_proximam: Re-run gives [4094] [1:X] (lineae=2). casus2b "a\rX\n" gives [3]. The CR is deleted and treated as a line end only when it falls on a 4095-byte chunk boundary. (lib/filum.c:285)
- filum_lector_lineam_proximam: Re-run gives [2:ab] [2:ef]: 'cd' is silently dropped. The long-line case gives [10] [916] [1:Z]: 4084 'B' bytes are lost and the tail becomes its own line, so numerus_ver (lib/filum.c:277)
- filum_lector_lineam_proximam: Re-run gives SEGV in flockfile <- fgets (exitus 1). lector->descriptum is NIHIL after claudere and is never checked. (lib/filum.c:265)
- filum_existit / filum_mensura (also filum_legere_totum / filum_lector_aperire): Re-run shows all four killed by the 2 s alarm inside fopen(). filum_status returns redde=1. (lib/filum.c:152)
- filum_legere_totum: Re-run gives mensura=0, datum=0x0, error='piscina_allocare fracta' for both. piscina_allocare(p, 0) returns NIHIL by design (lib/piscina.c:154), and filum reads that as an allocati (lib/filum.c:116)
- filum_scribere / filum_appendere: Re-run gives scr1 r=0 mensura_post=5 (old content kept), scr2 r=0 existit=0, scr3 r=0 'via vel contentum est NIHIL'. scriptor_scribere and appendere_firmiter return V (lib/filum.c:661)
- Whole-file write paths (filum_scribere, filum_appendere, and the same pattern in scribere_literis/appendere_literis) discard the fclose result, so a write error that stdio defers to flush time (EFBIG/ (lib/filum.c:682)
- filum_copiare opens the source with raw fopen and never records it in the lectiones ledger (no L on success, no A when the source is absent); only the destination's S is recorded, so fabrica loses tha (lib/filum.c:1051)

HUMILIA (5):
- filum_legere_totum / filum_lector_aperire / filum_lector_lineam_proximam / filum_seram_capere: Re-run gives 'ALLOCATIO PISCINAE FRACTA' and exit code 1 in all four children. filum uses the fatal pisci (lib/filum.c:116)
- filum_error_recens: Re-run gives 'stat fracta' after each of the five successes (err1-err5). These functions never call _filum_error_purgare. seram_capere never sets an error on any of its NIHIL paths (lib/filum.c:145)
- filum_status: Re-run gives potest_scribere=1 for both, while access(W_OK) fails. The field is S_IWUSR, the owner's bit, regardless of who the caller is. (lib/filum.c:1366)
- filum_existit / filum_mensura: Re-run gives filum_existit(dir)=1 and filum_mensura(dir)=64 (the directory's st_size via fseek/ftell), while filum_legere_totum(dir) fails 'fread fracta'. (lib/filum.c:173)
- filum_arborem_delere: Re-run gives redde=0 'rmdir fracta' with x_post=0 and sub_post=0: the whole contents are gone, then rmdir('.') fails with EINVAL. Draft D16 using '/tmp/test_rhubarb_arbor_punctum (lib/filum.c:999)

PROBATIONES PROPOSITAE (12; casus recte se gerentes sed non probati):
- filum_directorium_creare_cum_modo - fresh create under umask 022 with 0777; existing 0755 dir coerced to 0700; path is a regular file; missing parent
- filum_modum_ponere / filum_directorium_creare_cum_modo - modus -1 and modus with bits above 07777 (010755)
- filum_arborem_delere - tree deeper than PATH_MAX (600 levels, ~1210 B path); subdirectory mode 0500 mid-tree; nonexistent via
- filum_copiare - missing source leaves the existing destination intact; empty source creates an empty destination; missing destination pa
- filum_lector_finis - before any read; after reading a final line that has no trailing newline (short and >4095 B); after the FALSUM call
- filum_lector_lineam_proximam - 1 MB line without internal newline; '\n' only; '\n\n'; 'abc\r\r\n'; last line without newline
- filum_appendere / filum_appendere_literis / filum_scriptor_aperire(APPENDERE) - target file missing
- filum_scriptor_lineam_scribere - linea already ending in '\n'; linea NIHIL
- filum_movere - existing destination; same path; directory into its own subdirectory
- filum_seram_capere / filum_seram_liberare - mora_ms 0 while contended (immediate NIHIL); mora 1 or 5 (~10 ms granularity); double release; NIHIL; via a directory; m
- filum_directorium_creare_cum_parentibus - length 4095 vs 4096; '//a///b//'; 'x/../y/z'; a file as the middle segment; ''
- filum_status - status_out on failure; symlink to a directory; FIFO

Sondae: build/sonda/filum_*.c (./tools/sonda.sh VIA). Relatio: https://claude.ai/artifact/7mEAYTsDQzM3JFMGuDnhRN

## Audit (2026-12-15)
verdict: partly done
evidence: lib/filum.c has had 7 commits since 2026-10-19 (Windows port,
  appendere_firmiter, mode records) and is now 1855 lines, so the cited
  line numbers are out of date. Still present: filum_copiare (now
  :1339) opens dest "wb" before reading (same-file truncation), never
  checks ferror(fons), and carries a comment "LACUNA: fons copiae non
  notatur" [gap: the copy's source is not recorded]; filum_legere_totum
  still `fructus.mensura = (i32)mensura;` (:152) and still treats
  piscina_allocare(p, 0) == NIHIL (lib/piscina.c:213) as failure;
  filum_existit / filum_mensura still fopen the path (:158-200);
  filum_lector_lineam_proximam (:260) still fgets on
  lector->descriptum with no NIHIL check; filum_scribere still discards
  the fclose result; filum_status still S_IWUSR (:1709). Apparently
  fixed: the filum_error_recens finding - _filum_error_purgare is now
  called at the head of most functions (:100, :231, :488, ...). The
  proposed tests were not checked one by one. Not run.
suggest: rewrite (drop the filum_error_recens item after confirming,
  and restate the remaining items against current line numbers)
