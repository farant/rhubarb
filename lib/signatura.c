/* signatura.c - signatura cursus; vide signatura.h */
#include "signatura.h"
#include <stdio.h>
#include <string.h>

/* FNV-1a, per partes continuata (friatio.h unum textum solum friat) */
#define INITIUM   2166136261u
#define PRIMUS    16777619u

interior i32
_continuare (
                i32  friatio,
    constans vacuum* datum,
                i32  octeti)
{
    constans insignatus character* p =
        (constans insignatus character*)datum;
                              i32  k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        friatio  = (friatio ^ (i32)p[k]) * PRIMUS;
    }
    redde friatio;
}

vacuum
signatura_incipere (
                       Signatura* s,
    constans character* constans* tituli,
                             i32  partium)
{
    i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    s->partium = partium < SIGNATURAE_PARTES ? partium
        : SIGNATURAE_PARTES;
    per (k = ZEPHYRUM; k < s->partium; k++)
    {
        s->tituli[k] = tituli[k];
    }
    s->summa = INITIUM;
    signatura_quadrum_incipere(s);
}

vacuum
signatura_quadrum_incipere (
    Signatura* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < SIGNATURAE_PARTES; k++)
    {
        s->friationes[k] = INITIUM;
    }
}

vacuum
signatura_addere (
           Signatura* s,
                 i32  pars,
     constans vacuum* datum,
                 i32  octeti)
{
    si (pars < s->partium && datum)
    {
        s->friationes[pars] = _continuare(s->friationes[pars], datum,
            octeti);
    }
}

vacuum
signatura_quadrum_claudere (
    Signatura* s)
{
    insignatus character octeti[IV];
                    i32  k;
                    i32  j;

    /* ordo octetorum hic figitur: summa eadem in omni machina */
    per (k = ZEPHYRUM; k < s->partium; k++)
    {
        per (j = ZEPHYRUM; j < IV; j++)
        {
            octeti[j] = (insignatus character)((s->friationes[k]
                >> (j * VIII)) & 0xFFu);
        }
        s->summa = _continuare(s->summa, octeti, IV);
    }
    s->quadra++;
}

b32
signatura_scribere (
    constans Signatura* s,
             character* linea,
                   i32  capacitas)
{
    i32 usus;
    i32 k;

    si (capacitas == ZEPHYRUM)
    {
        redde FALSUM;
    }
    linea[ZEPHYRUM] = '\0';
    si (capacitas < SIGNATURAE_LINEA)
    {
        redde FALSUM;
    }
    usus = (i32)sprintf(linea, "quadrum %lu",
        (insignatus longus)s->quadra);
    per (k = ZEPHYRUM; k < s->partium; k++)
    {
        usus += (i32)sprintf(linea + usus, " %.*s %08lX",
            SIGNATURAE_TITULUS, s->tituli[k],
            (insignatus longus)s->friationes[k]);
    }
    sprintf(linea + usus, " summa %08lX", (insignatus longus)s->summa);
    redde VERUM;
}
