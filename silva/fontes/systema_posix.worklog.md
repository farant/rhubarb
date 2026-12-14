# systema_posix.h worklog

## 2026-09-14 — ENOENT, lstat, rmdir, symlink

Found by `filum_arborem_delere` (`lib/filum.c`, briar plan 7 Task 2),
the first committed C code to use any of the four. The examen refused
`lib/filum.c`: `identificator ignotus in expressione: ENOENT` (a
violation, so REICE) plus `vocatio implicita` for `lstat` and `rmdir`;
the probatio drew the same for `symlink`. clang accepted all of it. The
lexicon was behind the real headers; the code was right.

Added in the sections the judged file's own `#include` lines already
evoke: `lstat` beside `stat` (sys/stat.h), `rmdir` and `symlink` beside
`unlink` (unistd.h), `ENOENT 2` at the head of the errno.h section
(Darwin value). The prototypes follow the real ones.

**Certification.** `officina/auspex_posix.sh` gained
`IUNGO_ASSERTA(ENOENT == 2)`; both TUs CONSENTIT. Plant: `ENOENT 3` in
this file → TU nostrum DISSENTIT (`assertum_161`, array of negative
size), restored → CONSENTIT. The gate certifies sizes, offsets and macro
VALUES only. Function prototypes have never been certified (`unlink`,
`opendir`, `snprintf` are the precedent), so the three new functions
stand on the real prototypes, as their neighbours do.

**No rebuild needed:** examen reads this file at runtime
(`silva/instrumenta/principalia/examen.c:311`). After the edit all
three filum files judge ACCIPE with 0 suspecta.

## 2026-10-13 - clock_gettime + getrusage (analytica T2)

tools/mensor.c `cursus currere` (the run chassis) needs a monotonic
duration and the child's rusage. examen REICE'd it at commit time
(CLOCK_MONOTONIC / RUSAGE_CHILDREN unknown, `struct rusage` incomplete)
while clang was happy - the lexicon gap pattern of 09-14. Added
`clockid_t`, CLOCK_REALTIME/CLOCK_MONOTONIC and `clock_gettime` to the
time.h sectio, and a new `sys/resource.h` sectio (poscit sys/time.h for
struct timeval) with the full Darwin `struct rusage` (144 bytes: two
timevals then 14 longs), RUSAGE_SELF/RUSAGE_CHILDREN, `getrusage`.
auspex_posix asserts the macro values, sizeof(clockid_t), sizeof(struct
rusage) and four field offsets; clang agreed on the first run. Plant
CLOCK_MONOTONIC 5 -> TU nostrum DISSENTIT; restored, certified. Note
for readers: Darwin ru_maxrss is BYTES (Linux KiB). Six names tolerated
in the glossary (clockid, gettime, realtime, monotonic, rusage,
getrusage). The same session also moved mensor's two sleeps from usleep
(code 87) to nanosleep.

## 2026-10-14 - EINPROGRESS + SO_ERROR (http-vocatio T3)

`lib/tcp_posix.c` gained a non-blocking connect (`tcp_incipere`,
`tcp_incipere_perficere`): examen REICE'd it for `EINPROGRESS` and
`SO_ERROR` while clang was happy - the lexicon-gap pattern again.
Added `EINPROGRESS 36` to the errno.h sectio and `SO_ERROR 0x1007` to
the sys/socket.h sectio (Darwin values). `officina/auspex_posix.sh`
asserts both; clang agreed on the first run. Plant `EINPROGRESS 37` ->
TU nostrum DISSENTIT (assertum_174), restored -> CONSENTIT.

## 2026-10-15 - AF_INET6 (http-vocatio staggered connects)

`probationes/probatio_nomina.c` (section `alternare`) names AF_INET6;
examen REICE'd it (identificator ignotus). Added `AF_INET6 30` (Darwin;
Linux is 10) next to AF_INET; auspex asserts it - CONSENTIT, plant 31
-> DISSENTIT, restored.

## 2026-10-15 - F_OK X_OK W_OK R_OK (access modes)

The offline TLS server test uses `access(..., R_OK/X_OK)`; examen
REICE'd them (unknown). Added beside the `access` prototype in the
unistd.h sectio (Darwin = the common POSIX values 0/1/2/4); auspex
asserts all four - CONSENTIT, plant R_OK 5 -> DISSENTIT, restored.

## 2026-10-15 - stdint exact-width types (tls-bearssl T1, R3)

`vendor/bearssl_amalgama.h` (BearSSL's public headers, generated) uses
`uint8_t`..`uint64_t` / `int8_t`..`int64_t` everywhere; examen knew only
`intptr_t`, so a house file including it got ~220 "typus nominatus
ignotus" + "specificatores mixti" findings. Added the eight exact-width
types in the semper sectio beside `intptr_t`; 64-bit spelled `long` /
`unsigned long` (LP64, no `long long` in C89 - same choice as intptr_t).
auspex asserts size AND signedness of all eight (real TU includes
<stdint.h>); CONSENTIT both TUs; hand plant uint64_t -> unsigned int ->
TU nostrum DISSENTIT, restored. (silva.planta could not run this plant:
its preflight compiles the header ALONE and systema_posix.h needs the
systema_c89.h prelude - expected, not a bug.)

## 2026-10-21 - postulata_atomica.h: compiler atomics as a REQUIRED surface (sonus S3, sexta)

The sound system's SPSC ring needs two ordered operations (store-release
/ load-acquire) that C89 cannot express; clang/gcc `__atomic_store_n` /
`__atomic_load_n` pass the full house flag set (sonus spec X.7). examen
rejected them: `__ATOMIC_*` unknown identifiers, builtins as implicit
calls. Fran chose (10-20) a REQUIREMENT HEADER over an exemption:

- `include/postulata_atomica.h` - a pure marker (exemplar
  postulata_posix.h). A file that uses `__atomic` includes it DIRECTLY.
- new section `caput="postulata_atomica.h"` here: `__ATOMIC_ACQUIRE 2`,
  `__ATOMIC_RELEASE 3`, and the two builtins typed for `unsigned int`
  ONLY (atomics on another type = "monstratores incompatibiles"). The
  prototypes sit under `#ifndef __clang__`: auspex compiles this file
  with clang, and clang refuses to redeclare a builtin; silva defines no
  `__clang__`, so it sees them.
- the section matcher (silva/instrumenta/silva_lexicon.c) now also
  collects QUOTED includes whose name starts `postulata_` - all other
  quoted includes stay skipped (repository header walk resolves them).
- auspex asserts `__ATOMIC_ACQUIRE == 2 && __ATOMIC_RELEASE == 3`. In TU
  nostrum our `#define` REDEFINES clang's predefinition: identical =
  silent, different = `-Wmacro-redefined` under -Werror. Hand plant
  RELEASE 4 -> DISSENTIT twice (redefinition + assertum), restored.
- end to end: file with the header ACCIPE (0 findings); without it
  REICE; atomics on s64 REICE.

First draft put `#if !defined(__ATOMIC_ACQUIRE) #error` in the header:
examen judging the HEADER ALONE does not include itself, so the section
is not evoked and the #error branch is active in silva's view. Dropped:
a compiler without `__atomic` fails loudly at the use site anyway.
Side gap found: silva has no `#error` directive (an active one reports
"lexema '#' quod grammatica hic non accipit"); inactive ones are
skipped correctly. Filed, not fixed.

## 2026-10-21 - MAP_SHARED (sonus S3a, circulus stress test)

`probationes/probatio_circulus.c` runs the SPSC ring's writer and reader
in two processes over `mmap(MAP_SHARED | MAP_ANON)` + `fork` (the house
has no threads). `MAP_SHARED` was absent from the sys/mman.h section:
added `0x0001` (Darwin; Linux too). auspex asserts it - CONSENTIT;
hand plant 0x0003 -> TU nostrum DISSENTIT, restored. Tolerated-copy
gains `shared` (system name, same cause as store/release).

## 2026-10-21 - AF_UNIX surface (canalis T1)

`lib/canalis_posix.c` compiled clean under clang but examen REICE'd it:
`struct sockaddr_un`, `AF_UNIX`, `ECONNABORTED`, `getpeereid`, `geteuid`,
`socketpair`, `S_ISSOCK` unknown. Added (Darwin forms): S_IFSOCK 0140000 +
S_ISSOCK in sys/stat.h; ECONNABORTED 53 in errno.h; AF_UNIX 1 and
socketpair in sys/socket.h; a new `sys/un.h` sectio with `sockaddr_un
{sun_len, sun_family, sun_path[104]}`; geteuid + getpeereid in the
unistd.h identity sectio. auspex asserts values, sizeof 106 and offsets
(real TU now includes <sys/un.h>) - CONSENTIT both TUs; hand plant
sun_path[103] -> TU nostrum DISSENTIT (assertum_185), restored ->
CERTIFICATAE. The Linux-only branch (`struct ucred`, SO_PEERCRED) is not
modelled: examen judges the Darwin preprocessing.

## 2026-10-21 - shutdown/SHUT_* and MSG_NOSIGNAL (canalis T2)

`mcp_canalis_pons` half-closes with `shutdown(s, SHUT_WR)`; added
`shutdown` + SHUT_RD/WR/RDWR (0/1/2) to the sys/socket.h sectio. And
`tcp_mittere` now sends with MSG_NOSIGNAL on Darwin as well (SO_NOSIGPIPE
is not honoured on a socket accepted after its peer closed): added
`MSG_NOSIGNAL 0x80000` (Darwin SDK value). auspex asserts both - planted
SHUT_WR 2 -> DISSENTIT, restored -> CERTIFICATAE.

## 2026-10-22 - netdb: AI_NUMERICHOST, AI_NUMERICSERV, EAI_NONAME (nomina_posix.c)

The commit hook's examen refused the new `lib/nomina_posix.c` (unknown
macro = violation): the netdb sectio had the addrinfo shape and the
three functions but no flags or error codes. Added the three names with
Darwin values (0x4, 0x1000, 8 - Linux differs: 0x400 and -2, which is
why the lexicon is a Darwin certificate, not a Linux one; the Docker
compile is Linux's judge). auspex asserts them - planted EAI_NONAME 9 ->
DISSENTIT, restored -> CERTIFICATAE. EAI_NODATA deliberately NOT added:
nomina_posix.c uses it only under `#ifdef`, an untaken arm stays quiet.
Glossary: numerichost, numericserv, eai, noname as ignotum-permissum.
Lesson: judge with `./silva/examen.sh VIA -machina` ONE file at a time
(as the hook does) - a multi-file call accepted the file the hook
refused.

## 2026-10-22 — section postulata_neon.h (sigillum)

The same pattern as postulata_atomica.h. `#define __ARM_FEATURE_SHA2 1` (equal to clang's predefined value; auspex_posix asserts it; plant value 2 → auspex fails) so silva evaluates the `#if defined(__ARM_FEATURE_SHA2)` branch instead of skipping it as undefined. The vector types are C89 structs and the prototypes cover only the 10 intrinsics sigillum uses, under `#ifndef __clang__`. An intrinsic used but not declared here is an implicit call, so REICE (verified). Adding one means a line here, which is the point: the vector surface is declared, not exempt.

## 2026-10-23 — NDK Android sections (testa B1 T3b)

The first Android-only file (lib/testa_android.c) met examen with 43
violations: examen judges against this lexicon, not real headers, and
nothing here knew the NDK. Fran chose to build the lexicon (option a)
rather than exempt the file. Sections `android/rect.h`,
`android/asset_manager.h`, `android/native_window.h`,
`android/looper.h`, `android/input.h` (+ keycodes the input header pulls
in), `android/native_activity.h`, `android/choreographer.h`,
`android/configuration.h`, `android/log.h`, `sys/system_properties.h`,
appended in one block at the end of this file (kept here, not in a new
file, because the path is hard-coded in examen, percursus, renominare,
ambigua and the corpus capsule; sections are evoked only by a file's own
includes, so nothing else sees them). examen: ACCIPE, 0 violations.

Certifier `officina/auspex_android.sh` (twin of auspex_posix): two TUs
under the NDK clang aarch64-linux-android30 - real NDK headers vs this
file - one table: 4 struct sizes, 36 field offsets (every field the
shell touches plus its neighbours), 22 enum/macro values. clang 18
rejects the old `&((S*)0)->C` OFF as a constant (-Wgnu-folding-constant)
-> `__builtin_offsetof`. Plant ANDROID_LOG_INFO 4->5: only TU nostrum
DISSENTIT (negative array), restored green. Java fields of
ANativeActivity (vm, env, clazz) are void* here - same size/offset,
certified; JNI waits for B3.

Latin lint: the NDK names are fixed foreign API (event, window, looper,
activity...). Glossary entries were ruled out (real English words shadow
the oracle - house rule); the 37 words went into the tolerated copy by
deliberate regeneration, diff checked == exactly the expected 37. My own
coinages were renamed instead (testa_geometriam_in_area,
testa_congruentia_initus).

A comment containing `android/*` broke auspex_posix (-Wcomment: `/*`
inside a block comment) - the host TU compiles this whole file.

## 2026-11-04 — MAP_JIT, PROT_EXEC, pthread.h, libkern/OSCacheControl.h (officina M5 T4)

lib/memoria_exsecutabilis_macos.c (the house's one JIT-memory file)
was REICE: PROT_EXEC and MAP_JIT unknown here, and
pthread_jit_write_protect_np / sys_icache_invalidate synthesized as
implicit int calls. Added the two macros to the sys/mman.h section
(Darwin values 0x04, 0x0800 from the SDK) and two new one-prototype
sections. auspex_posix asserts PROT_EXEC == 0x04 && MAP_JIT == 0x0800;
plant MAP_JIT 0x0801 -> TU nostrum DISSENTIT, restored, certified.
The five API words (pthread, jit, protect, icache, invalidate) went
into oratio's tolerated set by deliberate regeneration (English words,
so not glossary - Android precedent); diff checked: +5, and -3 words
already vanished from tracked code (navigatoris, protocollum,
reactor).

## 2026-11-04 — signal context, sigaltstack, sigsetjmp (officina M5 T6 prep)

For officina's escape layer (native-code faults -> machinula halts):
- struct sigaction now has Darwin's real shape: union __sigaction_u
  { __sa_handler; __sa_sigaction } + the same `sa_handler` /
  `sa_sigaction` macros the SDK uses. Size/offsets unchanged (16; 0,
  8, 12); the four existing users (processus_posix, reactor,
  terminalis_posix, tessera_pons_posix) stay ACCIPE.
- siginfo_t opaque (never dereferenced); SA_ONSTACK 0x1, SA_SIGINFO
  0x40, SS_DISABLE 0x4, MINSIGSTKSZ 32768, SIGSTKSZ 131072; stack_t
  (24) and sigaltstack().
- ucontext_t (56; uc_mcontext at 48) -> struct __darwin_mcontext64
  (__es 16 bytes, __ss at 16) -> struct __darwin_arm_thread_state64
  (272; __fp 232, __pc 256). Non-opaque form (the opaque __opaque_pc
  variant is arm64e/ptrauth only). __ns (NEON state, 16-aligned) is
  left out of mcontext on purpose: its size is never taken.
- setjmp.h POSIX section: sigjmp_buf int[49] (arm64 _JBLEN 48 + 1),
  sigsetjmp, siglongjmp.
All certified in officina/auspex_posix.sh (setjmp.h added to TU
verum). Plant: __pc and __sp swapped -> TU nostrum DISSENTIT,
restored IDEM, certified.

## 2026-11-10 — pthread_atfork

One more prototype in the pthread.h section: pthread_atfork, for
memoria_exsecutabilis_macos (the child of a fork must get the JIT
write switch re-applied; see that library's worklog of this date).
Without the entry examen reports the call as suspect (implicit
function); with it ACCIPE. auspex_posix still certifies. The house
still does not use threads.

## 2026-11-13 — siginfo_t no longer opaque

officina M5 T9 step 4: the effugium signal handler reads `si_addr`
(a fault address next to sp means the host stack is exhausted), and
examen rightly said "accessus structurae incompletae". siginfo_t now
has its real Darwin shape: 104 bytes, si_addr at 24, si_value (union
sigval) at 32, si_band at 40, then `__pad[7]`. si_pid / si_uid are
written as int / unsigned int (pid_t and uid_t live in other
sections). Certified in officina/auspex_posix.sh (size and four
offsets: si_status 20, si_addr 24, si_value 32, si_band 40). Plants:
si_band dropped, si_code dropped, si_status dropped -> TU nostrum
DISSENTIT each time; restored, certified. The si_status offset was
added because of the plants: with size and si_addr alone, dropping one
of the six leading ints went unseen (the pointer re-aligns to 24 and
the size stays 104).

## 2026-11-30 — PROT_NONE (M5b II.1b)

`PROT_NONE 0x00` added beside the other protection constants: the
regio reserves an unreadable range for absent external data
(officina_regio.c). Certified in officina/auspex_posix.sh (one
assertion). Plant: value 0x01 -> TU nostrum DISSENTIT; restored.

## 2026-12-01 — HUGE_VAL is infinity (M5b II.2, systema_c89.h)

`HUGE_VAL` in systema_c89.h was `1e308`, a finite number. Nothing in
silva reads its value, but officina's interpreter takes the lexicon as
its libc headers, so `strtod("1e400", 0) == HUGE_VAL` was false there
and lib/json.c accepted an overflowing number (suite `json` failed
interpreted only). Now `(1e300 * 1e300)`.

Why that spelling and not `1e999`: both give infinity interpreted,
native and in a static initialiser (probed), but an out-of-range
literal is not valid C89 (clang: `-Wliteral-range`, an error under the
house flags) and works only because the host strtod returns infinity
on overflow. The product is what Microsoft's runtime uses
(`_HUGE_ENUF * _HUGE_ENUF`). Cost: demissio does not fold it in a
function body, so each use there is one multiply; in a static
initialiser it is folded.

auspex_posix does not cover systema_c89.h. The certification is the
test: lanceatores "valor ingens" runs
officina/probationes/fixa/nativum/valor_ingens.c through the real
`<math.h>`, interpreted and native (six checks, a bitmask, 63).
Plants: `1e308` and `1.7976931348623157e308` (largest finite) -> red
both; restored.

Still open: the lexicon has no float.h section (`DBL_MAX`, `FLT_MAX`
unknown to examen and to the interpreter).

## 2026-12-14 - names for clonatio_posix

lib/clonatio_posix.c (the Linux tree copy) used five names the
lexicon lacked; examen said REICE on the three macros. Added:
- errno.h: `ENAMETOOLONG` 63, `ENOTSUP` 45 (Darwin values);
- fcntl.h: `AT_SYMLINK_NOFOLLOW` 0x0020, beside `AT_FDCWD`;
- sys/stat.h: `utimensat`, marked `gradus` scriptura (codex 97)
  like `utime`, since fabrica's photographs compare times;
- unistd.h: `readlink` (no mark: it reads a link's target, not a
  file's content).

The three macro values are asserted in officina/auspex_posix.sh
and certified on the Mac mini (TU verum and TU nostrum agree). The
prototypes are not certified, as before. Glossary: readlink,
utimensat, enametoolong, enotsup as `ignotum-permissum`.

Same day, second addition: `mprotect` in the sys/mman.h section,
for lib/memoria_exsecutabilis_posix.c (pages switch between
writable and executable). A prototype only, so nothing to certify;
glossary line `mprotect` added.
