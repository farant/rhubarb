/* sermones.c - vide sermones.h */

#include "sermones.h"

#define PONDUS_COMMUNE   IV
#define PONDUS_QUANDO    X
#define PONDUS_REI       XXIV
#define PONDUS_COLLOQUII XX
#define PONDUS_NOVAE     III      /* numquam audita: toties */

/* ZEPHYRUM: nunc dici non potest */
interior i32
_pondus (
              constans Sermo* s,
                         i32  audita,
    constans SermonesMemoria* memoria,
    constans SermonesPetitum* petitum)
{
    i32 quando = s->quando & ~SERMONES_RARUM;
    i32 pondus;

    si (   !(s->quis & petitum->quis) || s->causa != petitum->causa
        || (quando & petitum->adsunt) != quando
        || (s->res != SERMONES_RES_NULLA && s->res != petitum->res)
        || (s->respondet && !(s->respondet & petitum->socii))
        || (audita
        && memoria->numerus - audita < SERMONES_RECENTES))
    {
        redde ZEPHYRUM;
    }
    si (s->quando & SERMONES_RARUM)
    {
        redde I;
    }
    pondus = s->res != SERMONES_RES_NULLA ? PONDUS_REI
        : s->respondet ? PONDUS_COLLOQUII
        : quando ? PONDUS_QUANDO : PONDUS_COMMUNE;
    redde audita ? pondus : pondus * PONDUS_NOVAE;
}

i32
sermones_eligere (
              constans Sermo* tabula,
                         i32  numerus,
    constans SermonesMemoria* memoria,
    constans SermonesPetitum* petitum,
                        Sors* sors)
{
    i32 summa = ZEPHYRUM;
    i32 sortitum;
    i32 k;

    numerus = numerus < SERMONES_MAXIMI ? numerus : SERMONES_MAXIMI;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        summa += _pondus(&tabula[k], memoria->audita[k], memoria,
            petitum);
    }
    si (!summa)
    {
        redde SERMONES_NULLUS;
    }
    sortitum = sors_intra(sors, summa);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 pondus = _pondus(&tabula[k], memoria->audita[k], memoria,
            petitum);

        si (sortitum < pondus)
        {
            frange;
        }
        sortitum -= pondus;
    }
    redde k;
}

vacuum
sermones_audire (
    SermonesMemoria* memoria,
                i32  index)
{
    si (index < SERMONES_MAXIMI)
    {
        memoria->audita[index] = ++memoria->numerus;
    }
}
