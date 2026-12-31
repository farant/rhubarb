/* onus_machinae_posix.c - onus machinae per /proc/stat et getrusage
 * (Linux; vide onus_machinae.h). Systema sine /proc: FALSUM. */

#ifndef _WIN32

#include "postulata_posix.h"
#include "onus_machinae.h"
#include "piscina.h"
#include "filum.h"
#include <stdlib.h>
#include <string.h>
#include <sys/resource.h>
#include <time.h>

/* pulsus C per secundam: Darwin (CLK_TCK) et Linux (USER_HZ) */
#define PULSUS_UNUS   ((i64)10000)

#define LINEA_MAXIMA  CCLVI
/* cpu: usor mitis systema otium exspectatio irq softirq raptum */
#define CAMPI         VIII

b32
onus_machinae_legere (
    OnusMachinae* onus)
{
                 Piscina* piscina;
    FilumOctetorumLector* lector;
                      i8  octeti[LINEA_MAXIMA];
               character  textus[LINEA_MAXIMA];
               character* p;
        structura rusage  usus;
                     i64 campi[CAMPI];
                     s32 lecti = ZEPHYRUM;
                     i32 k;

    si (!onus)
    {
        redde FALSUM;
    }
    memset(onus, ZEPHYRUM, magnitudo(*onus));
    piscina = piscina_generare_dynamicum("onus machinae", MXXIV);
    si (!piscina)
    {
        redde FALSUM;
    }
    lector = filum_octeti_aperire("/proc/stat", piscina);
    si (lector)
    {
        lecti = (s32)filum_octeti_legere(lector, octeti,
            LINEA_MAXIMA - I);
        filum_octeti_claudere(lector);
    }
    piscina_destruere(piscina);
    si (lecti <= IV)
    {
        redde FALSUM;
    }
    si (getrusage(RUSAGE_SELF, &usus) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    memcpy(textus, octeti, (memoriae_index)lecti);
    textus[lecti] = '\0';
    si (strncmp(textus, "cpu ", IV) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    p = textus + IV;
    per (k = ZEPHYRUM; k < CAMPI; k++)
    {
        campi[k] = (i64)strtoul(p, &p, X);
    }
    per (k = ZEPHYRUM; k < CAMPI; k++)
    {
        onus->totum += campi[k] * PULSUS_UNUS;
    }
    onus->occupatum  = onus->totum
        - (campi[III] + campi[IV]) * PULSUS_UNUS;
    onus->proprium   =
        ((i64)usus.ru_utime.tv_sec + (i64)usus.ru_stime.tv_sec)
            * (i64)1000000
        + (i64)usus.ru_utime.tv_usec + (i64)usus.ru_stime.tv_usec;
    redde VERUM;
}

i64
onus_fili_pulsus (vacuum)
{
    structura timespec t;

    si (clock_gettime(CLOCK_THREAD_CPUTIME_ID, &t) != ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    redde (i64)t.tv_sec * (i64)1000000000 + (i64)t.tv_nsec;
}

f64
onus_fili_ms_per_pulsum (vacuum)
{
    redde 1.0e-6;
}

#endif /* _WIN32 */
