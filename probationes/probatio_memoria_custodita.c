/* probatio_memoria_custodita.c - pagina interdicta
 * (memoria_custodita.h): spatium totum usui est, octetus unus ultra
 * finem processum sistit. Ruinae in filio probantur. */
#include "postulata_posix.h"
#include "latina.h"
#include "memoria_custodita.h"
#include "credo.h"
#include <signal.h>
#include <stdlib.h>
#include <string.h>

/* signum systema eligit (Linux SIGSEGV, macOS SIGBUS aut SIGSEGV):
 * utrumque in unum vertitur, ne probatio hospitem nominet. abort()
 * propriam formam ruinae dat quam credo_ruit_cum nominat. */
interior vacuum
_signum_vertere (
    integer signum)
{
    (vacuum)signum;
    abort();
}

interior vacuum
_tangere (
    i32 spatium,
    i32 ultra,
    b32 scribere)
{
              i8* custodia;
    volatilis i8* locus;

    (vacuum)signal(SIGSEGV, _signum_vertere);
#ifdef SIGBUS
    (vacuum)signal(SIGBUS, _signum_vertere);
#endif
    custodia = memoria_custodita_creare(spatium);
    si (custodia == NIHIL)
    {
        redde;   /* sine ruina: CREDO_RUIT_CUM fractum */
    }
    locus = custodia + spatium - I + ultra;
    si (scribere)
    {
        *locus = (i8)I;
    }
    alioquin
    {
        (vacuum)*locus;
    }
}

hic_manens constans i32 SPATIA[] = { 1, 100, 4096, 5000, 16384, 70000 };

interior vacuum
_sectio_usus (
    CredoContextus* c)
{
     i8* custodia;
    i32  i;
    i32  k;
    b32  nulla;

    (vacuum)c;
    per (i = ZEPHYRUM; i < (i32)(magnitudo(SPATIA) / magnitudo(i32));
         i++)
    {
        custodia = memoria_custodita_creare(SPATIA[i]);
        CREDO_NECESSE_NON_NIHIL(custodia);
        nulla = VERUM;
        per (k = ZEPHYRUM; k < SPATIA[i]; k++)
        {
            nulla = nulla && custodia[k] == ZEPHYRUM;
        }
        CREDO_VERUM(nulla);
        memset(custodia, 0xA5, (memoriae_index)SPATIA[i]);
        CREDO_VERUM(custodia[SPATIA[i] - I] == 0xA5);
        memoria_custodita_destruere(custodia, SPATIA[i]);
    }
    CREDO_NIHIL(memoria_custodita_creare(ZEPHYRUM));
    memoria_custodita_destruere(NIHIL, I);
}

interior vacuum
_sectio_finis (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_NON_RUIT(_tangere(5000, ZEPHYRUM, FALSUM));
    CREDO_NON_RUIT(_tangere(5000, ZEPHYRUM, VERUM));
    CREDO_RUIT_CUM(_tangere(5000, I, FALSUM), SIGABRT);
    CREDO_RUIT_CUM(_tangere(5000, I, VERUM), SIGABRT);
    CREDO_RUIT_CUM(_tangere(16384, I, FALSUM), SIGABRT);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "usus", _sectio_usus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finis", _sectio_finis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("memoria_custodita", SECTIONES);
}
