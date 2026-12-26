/* proles_custodita.h - programma ut PROLEM currere, termino temporis
 * a PARENTE tento (officina M6 II.7a, decretum D5)
 *
 * Cursor POSIX programma quodque per fork segregat et alarm ac signis
 * nititur. Windows nihil horum habet. Haec unitas idem sine eis dicit,
 * in OMNI hospite eodem modo, per lib/processus:
 *   - proles normaliter exit: codex eius redditur;
 *   - proles RUIT: POSIX signum, Windows codex exceptionis (codex
 *     exitus processus >= 0xC0000000) - causa nominata;
 *   - mora excessa: processus (in Windows grex totus) occiditur -
 *     TEMPUS.
 * Effusio prolis capitur et post finem redditur (corpus Windows
 * lib/processus hereditatem effusionis non habet): nihil fluit dum
 * proles currit.
 */

#ifndef PROLES_CUSTODITA_H
#define PROLES_CUSTODITA_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"

nomen enumeratio {
    PROLES_EXIIT = 0,      /* normaliter exiit; codex valet */
    PROLES_RUINA,          /* signo aut exceptione periit */
    PROLES_TEMPUS,         /* mora excessa, occisa */
    PROLES_NON_COEPIT      /* generari aut exspectari non potuit */
} ProlesGenus;

#define PROLES_CAUSA_MENSURA 96

nomen structura {
    ProlesGenus genus;
            i32 codex;     /* EXIIT: codex exitus; RUINA in Windows:
                            * codex exceptionis */
            s32 signum;    /* RUINA in POSIX; in Windows semper 0 */
         chorda effusio;   /* stdout prolis */
         chorda erratum;   /* stderr prolis */
      character causa[PROLES_CAUSA_MENSURA];
                           /* RUINA: "signum 11" aut "exceptio
                            * 0xC0000005 accessus"; NON_COEPIT:
                            * descriptio erroris; aliter vacua */
} ProlesExitus;

/* Prolem currere et exspectare. argumenta: vector NIHIL-terminatus
 * (argumenta[0] = via binarii). mora_ms: terminus durus; 0 = nullus.
 * Effusio et erratum in piscina. */
ProlesExitus
proles_custodita_currere (
    constans character* constans* argumenta,
                             i32  mora_ms,
                         Piscina* piscina);

/* Classis ex fructu processus (pars pura - probabilis sine prole):
 * tempus = mora excessa; signum POSIX; codex exitus. */
ProlesGenus
proles_custodita_classis (
           b32  successus,
           b32  tempus,
           s32  signum,
           i32  codex,
     character* causa);

/* IN PROLE vocandum, ante cursum: ruina prolis dialogum systematis
 * non aperit nec nuntium abruptionis scribit (Windows); in Linux
 * imago nuclei vetatur (ruina aliter per minutum moritur ubi
 * core_pattern fistula est); in macOS nihil agit. Sine hoc in
 * Windows proles ruens sub ssh fenestram exspectat quam nemo videt
 * et terminus solus eam finit. */
vacuum
proles_custodita_silere (vacuum);

#endif /* PROLES_CUSTODITA_H */
