/* fossa.h - fossae systematis sub ansa: exspectatio, par, signa
 *
 * Stratum tenue inter reactorem (et ceteros qui olim poll() recta
 * vocabant) et systema. Reactor ipse plagula una manet, sine
 * bracchiis systematis.
 *
 * Variantes aedilis:
 *   lib/fossa_posix.c    poll(), pipe(), sigaction()
 *   lib/fossa_windows.c  WSAPoll(), par socketorum in 127.0.0.1,
 *                        signal() CRT
 *
 * WINDOWS: fossa exspectata SOCKETUM esse debet (WSAPoll aliud non
 * capit) - fistulae filiorum, terminale, plagulae non intrant. SOCKET
 * manubrium LXIV bitorum est; valores in XXXII bita cadunt et hic ut
 * integer feruntur (ut tcp.h).
 */

#ifndef FOSSA_H
#define FOSSA_H

#include "latina.h"

/* Eventus (bitmask) - valores iidem ac REACTOR_* */
#define FOSSA_LEGERE    0x01u  /* petitur et redditur */
#define FOSSA_SCRIBERE  0x02u  /* petitur et redditur */
#define FOSSA_ERROR     0x04u  /* redditur solum */
#define FOSSA_CLAUSUM   0x08u  /* redditur solum */

/* Fossae simul exspectatae (tabula in acervo vocationis) */
#define FOSSA_EXSPECTATAE_MAXIMAE  MXXIV

nomen structura {
    integer fossa;
        i32 petita;    /* FOSSA_LEGERE | FOSSA_SCRIBERE */
        i32 reddita;   /* a fossa_exspectare impletur */
} FossaExspectata;

/* Exitus fossa_exspectare praeter numerum (>= 0) */
#define FOSSA_EXSPECTATIO_ERROR        (-I)
#define FOSSA_EXSPECTATIO_INTERRUPTA   (-II)  /* signum venit (EINTR) */

/* Exspectare donec fossa ulla parata sit aut mora transeat.
 *
 * mora_ms: -1 = sine fine, 0 = statim.
 * numerus ZEPHYRUM licet: mora sola dormitur (poll() id sponte facit;
 * WSAPoll recusat, varians Windows ergo dormit - et sine fossis CUM
 * mora infinita ERROR reddit, quia nihil eam expergefacere posset).
 * Plures quam FOSSA_EXSPECTATAE_MAXIMAE: ERROR.
 *
 * Redde: numerus fossarum cum reddita != 0; 0 si mora transiit;
 * FOSSA_EXSPECTATIO_INTERRUPTA; FOSSA_EXSPECTATIO_ERROR. */
s32
fossa_exspectare (
    FossaExspectata* fossae,
                i32  numerus,
                s32  mora_ms);

/* Par fossarum coniunctarum: fines[0] legenda, fines[I] scribenda.
 * Ambae non obstruentes, a filiis non hereditatae. Via expergefaciendi
 * ansam (signa, eventus ex filo alio systematis). */
b32
fossa_par_creare (
    integer fines[II]);

/* Octeti praesentes: > 0 lecti, 0 finis (par clausum), -1 nihil nunc
 * aut error. Numquam obstat in fossa paris. */
s32
fossa_legere (
    integer  fossa,
     vacuum* alveus,
        i32  mensura);

/* Redde octetos scriptos aut -1. In tractatore signi vocari licet
 * (async-signal-safe: errno non servat - vocator servet). */
s32
fossa_scribere (
            integer  fossa,
    constans vacuum* data,
                i32  mensura);

/* Fossam paris claudere; fossa negativa nihil facit */
vacuum
fossa_claudere (
    integer fossa);

/* Tractator signi systematis. Signa processui toti pertinent.
 *
 * POSIX: sigaction cum SA_RESTART, signum quodlibet.
 * Windows: signal() CRT - SIGINT (Ctrl-C), SIGBREAK, SIGTERM, SIGABRT
 * et pauca alia; signum quod systema nescit FALSUM. Tractator ibi IN
 * FILO ALIO systematis currit et post quodque signum iterum ponitur
 * (CRT eum tollit): nihil in eo nisi fossa_scribere.
 *
 * Redde: FALSUM si systema recusat. */
nomen vacuum (*FossaSigniTractator)(integer signum);

b32
fossa_signum_capere (
                integer signum,
    FossaSigniTractator tractator);

/* Tractatorem ordinarium systematis restituere */
vacuum
fossa_signum_dimittere (
    integer signum);

#endif /* FOSSA_H */
