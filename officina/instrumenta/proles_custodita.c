/* proles_custodita.c - vide proles_custodita.h */

#include "officina_systema_windows.h"
#include "proles_custodita.h"

#include "processus.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#if defined(__linux__)
#include <sys/prctl.h>
#endif

/* codices exceptionum Windows: codex exitus processus qui exceptione
 * non tractata periit. Limen: gravitas 'error' (duo bita summa). */
#define EXCEPTIO_LIMEN       0xC0000000U
#define EXCEPTIO_ACCESSUS    0xC0000005U
#define EXCEPTIO_INSTRUCTIO  0xC000001DU
#define EXCEPTIO_DIVISIO     0xC0000094U
#define EXCEPTIO_STIVA       0xC00000FDU

interior constans character*
_exceptio_titulus (
    i32 codex)
{
    si (codex == EXCEPTIO_ACCESSUS) redde " accessus";
    si (codex == EXCEPTIO_INSTRUCTIO) redde " instructio illicita";
    si (codex == EXCEPTIO_DIVISIO) redde " divisio per zephyrum";
    si (codex == EXCEPTIO_STIVA) redde " stiva exhausta";
    redde "";
}

ProlesGenus
proles_custodita_classis (
           b32  successus,
           b32  tempus,
           s32  signum,
           i32  codex,
     character* causa)
{
    causa[ZEPHYRUM] = '\0';
    si (tempus) redde PROLES_TEMPUS;
    si (!successus) redde PROLES_NON_COEPIT;
    si (signum != ZEPHYRUM)
    {
        sprintf(causa, "signum %d", (int)signum);
        redde PROLES_RUINA;
    }
    si (codex >= EXCEPTIO_LIMEN)
    {
        sprintf(causa, "exceptio 0x%08lX%s", (insignatus longus)codex,
            _exceptio_titulus(codex));
        redde PROLES_RUINA;
    }
    redde PROLES_EXIIT;
}

ProlesExitus
proles_custodita_currere (
    constans character* constans* argumenta,
                             i32  mora_ms,
                         Piscina* piscina)
{
    ProcessusOptiones optiones;
    ProcessusResultus r;
         ProlesExitus exitus;

    memset(&exitus, ZEPHYRUM, magnitudo(ProlesExitus));
    memset(&optiones, ZEPHYRUM, magnitudo(ProcessusOptiones));
    /* grex proprius: terminus nepotes quoque occidit */
    optiones.grex_proprius = VERUM;
    r = processus_exsequi_cum(argumenta, &optiones, mora_ms, piscina);
    exitus.genus = proles_custodita_classis(r.successus,
        (b32)(r.error == PROCESSUS_ERROR_TEMPUS), (s32)r.signum,
        r.codex_exitus, exitus.causa);
    exitus.codex    = r.codex_exitus;
    exitus.signum   = (s32)r.signum;
    exitus.effusio  = r.effusio;
    exitus.erratum  = r.erratum;
    si (exitus.genus == PROLES_NON_COEPIT)
    {
          constans character* titulus  = processus_error_nomen(r.error);
              memoriae_index  m        = strlen(titulus);

        si (m >= PROLES_CAUSA_MENSURA) m = PROLES_CAUSA_MENSURA - I;
        memcpy(exitus.causa, titulus, m);
        exitus.causa[m] = '\0';
    }
    redde exitus;
}

vacuum
proles_custodita_silere (vacuum)
{
#if defined(__linux__)
    /* sine imagine nuclei (ut cursor.c, M6 I.5). Ubi core_pattern
     * fistula est (WSL2), nucleus imaginem TOTIUS prolis - regio
     * reservata inclusa - per fistulam mittit: proles ruens plus quam
     * LX secundas moriebatur et parens TEMPUS pro RUINA legebat
     * (mensum in Ubuntu 2026-12-23). Signum immutatum manet. */
    (vacuum)prctl(PR_SET_DUMPABLE, 0L, 0L, 0L, 0L);
#endif
#ifdef _WIN32
    (vacuum)SetErrorMode(SEM_FAILCRITICALERRORS
        | SEM_NOGPFAULTERRORBOX | SEM_NOOPENFILEERRORBOX);
    (vacuum)_set_abort_behavior(ZEPHYRUM,
        _WRITE_ABORT_MSG | _CALL_REPORTFAULT);
#endif
}
