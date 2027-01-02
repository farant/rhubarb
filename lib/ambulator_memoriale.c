/* ambulator_memoriale.c - vide ambulator_memoriale.h */

#include "ambulator_memoriale.h"
#include <string.h>

hic_manens constans i32 BACULI[II] = {
    (i32)I << MODERAMEN_BULLA_BACULUS_SINISTER,
    (i32)I << MODERAMEN_BULLA_BACULUS_DEXTER };

/* bullae quas ludus nunc videre debet */
interior i32
_tradendae (
    constans BaculiSedis* s)
{
    i32 bullae = s->ultima.lectio.bullae
        & ~(BACULI[ZEPHYRUM] | BACULI[I]);
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        si (   s->status[k] == BACULUS_TRADITUS
            || s->status[k] == BACULUS_SOLVENDUS)
        {
            bullae |= BACULI[k];
        }
    }
    redde bullae;
}

b32
ambulator_baculos_colare (
     AmbulatorBaculi* b,
    ModeramenNotitia* notitia,
                 s64  ms)
{
    BaculiSedis* s;
            b32  signum  = FALSUM;
            b32  pressi[II];
            i32  k;

    si (!b || !notitia || notitia->sedes >= MODERAMEN_SEDES_MAXIMAE)
    {
        redde FALSUM;
    }
    s = &b->sedes[notitia->sedes];
    si (notitia->genus != MODERAMEN_NOTITIA_MUTATA)
    {
        memset(s, ZEPHYRUM, magnitudo(*s));
        s->conexa = notitia->genus == MODERAMEN_NOTITIA_CONEXA;
    }
    alioquin
    {
        s->conexa = VERUM;
    }
    s->ultima = *notitia;
    per (k = ZEPHYRUM; k < II; k++)
    {
        pressi[k] = (notitia->lectio.bullae & BACULI[k]) != ZEPHYRUM;
        si (pressi[k] && s->status[k] == BACULUS_LIBER)
        {
            s->status[k]  = BACULUS_PENDET;
            s->ab[k]      = ms;
            s->gradus[k]  = ZEPHYRUM;
            s->gradus_ms  = ms;
        }
        alioquin si (!pressi[k] && s->status[k] == BACULUS_PENDET)
        {
            s->status[k]  = BACULUS_SOLVENDUS;
            s->ab[k]      = ms;
        }
        alioquin si (!pressi[k] && s->status[k] == BACULUS_TRADITUS)
        {
            s->status[k] = BACULUS_LIBER;
        }
    }
    si (   s->status[ZEPHYRUM] == BACULUS_PENDET
        && s->status[I]        == BACULUS_PENDET)
    {
        s->status[ZEPHYRUM]  = BACULUS_TACITUS;
        s->status[I]         = BACULUS_TACITUS;
        signum               = VERUM;
    }
    si (   s->status[ZEPHYRUM] == BACULUS_TACITUS
        && !pressi[ZEPHYRUM] && !pressi[I])
    {
        s->status[ZEPHYRUM]  = BACULUS_LIBER;
        s->status[I]         = BACULUS_LIBER;
    }
    s->tradita              = _tradendae(s);
    notitia->lectio.bullae  = s->tradita;
    redde signum;
}

b32
ambulator_baculos_solvere (
     AmbulatorBaculi* b,
    ModeramenNotitia* notitia,
                 s64  ms)
{
    i32 i;
    i32 k;

    si (!b || !notitia)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < MODERAMEN_SEDES_MAXIMAE; i++)
    {
        BaculiSedis* s = &b->sedes[i];

        si (!s->conexa)
        {
            perge;
        }
        si (ms > s->gradus_ms)
        {
            s->gradus_ms = ms;
            s->gradus[ZEPHYRUM]++;
            s->gradus[I]++;
        }
        per (k = ZEPHYRUM; k < II; k++)
        {
            si (   s->status[k]  == BACULUS_PENDET
                && ms - s->ab[k] >= AMBULATOR_BACULI_MORA
                && s->gradus[k]  >= AMBULATOR_BACULI_GRADUS)
            {
                s->status[k] = BACULUS_TRADITUS;
            }
            alioquin si (   s->status[k] == BACULUS_SOLVENDUS
                         && ms > s->ab[k])
            {
                /* interim denuo pressus: pressus novus est */
                s->status[k] = (s->ultima.lectio.bullae & BACULI[k])
                    ? BACULUS_PENDET : BACULUS_LIBER;
                s->ab[k]      = ms;
                s->gradus[k]  = ZEPHYRUM;
            }
        }
        si (_tradendae(s) != s->tradita)
        {
            s->tradita              = _tradendae(s);
            *notitia                = s->ultima;
            notitia->genus          = MODERAMEN_NOTITIA_MUTATA;
            notitia->lectio.bullae  = s->tradita;
            redde VERUM;
        }
    }
    redde FALSUM;
}
