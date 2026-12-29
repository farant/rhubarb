/* harena_sedes.c - vide harena_sedes.h */

#include "harena_sedes.h"
#include <string.h>

#define INITIUM         (I << MODERAMEN_BULLA_INITIUM)
#define BACULUS_LIMEN   16000

vacuum
harena_sedes_initiare (
    HarenaSedes* s)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->prima    = HARENA_SEDES_NULLA;
    s->secunda  = HARENA_SEDES_NULLA;
}

interior b32
_longe (
    s16 axis)
{
    redde axis > BACULUS_LIMEN || axis < -BACULUS_LIMEN;
}

HarenaNotitiaFructus
harena_sedes_accipere (
                  HarenaSedes* s,
    constans ModeramenNotitia* notitia,
                          b32  licet)
{
    s32 sedes = (s32)notitia->sedes;
    i32 bullae;
    b32 initium;

    si (notitia->sedes >= MODERAMEN_SEDES_MAXIMAE)
    {
        redde HARENA_NOTITIA_PRIMI;
    }
    si (notitia->genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        s->bullae[sedes]  = ZEPHYRUM;
        s->prima          = s->prima == sedes ? HARENA_SEDES_NULLA
            : s->prima;
        si (s->secunda != sedes)
        {
            redde HARENA_NOTITIA_PRIMI;
        }
        s->secunda    = HARENA_SEDES_NULLA;
        s->exspectat  = VERUM;
        redde HARENA_NOTITIA_ABEST;
    }
    bullae             = notitia->lectio.bullae;
    /* bulla iam in conexione tenta ictus non est */
    initium            = notitia->genus == MODERAMEN_NOTITIA_MUTATA
        && (bullae & INITIUM) && !(s->bullae[sedes] & INITIUM);
    s->bullae[sedes]   = bullae;
    si (sedes == s->secunda)
    {
        redde HARENA_NOTITIA_SECUNDI;
    }
    si (sedes == s->prima)
    {
        redde HARENA_NOTITIA_PRIMI;
    }
    si (   initium && s->secunda == HARENA_SEDES_NULLA && (s->exspectat
        || (licet && (s->prima != HARENA_SEDES_NULLA
        || s->claviatura))))
    {
        s->secunda    = sedes;
        s->exspectat  = FALSUM;
        redde HARENA_NOTITIA_ACCEDIT;
    }
    si (   s->prima == HARENA_SEDES_NULLA && ((bullae & ~(i32)INITIUM)
        || _longe(notitia->lectio.sinister_x)
        || _longe(notitia->lectio.sinister_y)))
    {
        s->prima = sedes;
    }
    redde HARENA_NOTITIA_PRIMI;
}

vacuum
harena_sedes_dimittere (
    HarenaSedes* s)
{
    s->secunda    = HARENA_SEDES_NULLA;
    s->exspectat  = FALSUM;
}
