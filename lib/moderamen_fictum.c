/* moderamen_fictum.c - vide include/moderamen_fictum.h et
 * lib/moderamen_fictum.worklog.md */
#include "moderamen_fictum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define CIRCULUS   6.2831853f
/* baculus plenus: paulo infra MODERAMEN_AXIS_MAXIMUS */
#define PLENUS     32000.0

vacuum
moderamen_fictum_ponere (
        ModeramenFictum* fictum,
     constans character* series)
{
    si (!fictum)
    {
        redde;
    }
    memset(fictum, ZEPHYRUM, magnitudo(*fictum));
    fictum->series = series;
}

b32
moderamen_fictum_legere (
     ModeramenFictum* fictum,
                 s64  nunc,
    ModeramenNotitia* notitia)
{
    constans character* p;
                   f64  t;
                   f64  finis = 0.0;

    si (!fictum || !fictum->series || !notitia)
    {
        redde FALSUM;
    }
    si (!fictum->conexum)
    {
        fictum->initium = nunc;
    }
    t = (f64)(nunc - fictum->initium) / 1000.0;
    memset(notitia, ZEPHYRUM, magnitudo(*notitia));
    notitia->genus = fictum->conexum ? MODERAMEN_NOTITIA_MUTATA
        : MODERAMEN_NOTITIA_CONEXA;
    fictum->conexum  = VERUM;
    p                = fictum->series;
    dum (*p)
    {
                    duplex sx        = 0.0;
                    duplex sy        = 0.0;
                    duplex dx        = 0.0;
                    duplex dy        = 0.0;
                    duplex secundae  = 0.0;
        insignatus integer bullae    = ZEPHYRUM;

        si (sscanf(p, "%lf %lf %lf %lf %x %lf", &sx, &sy, &dx, &dy,
            &bullae, &secundae) != VI)
        {
            frange;
        }
        finis += secundae;
        si (t < finis)
        {
            notitia->lectio.sinister_x  = (s16)(PLENUS * sx);
            notitia->lectio.sinister_y  = (s16)(PLENUS * sy);
            notitia->lectio.dexter_x    = (s16)(PLENUS * dx);
            notitia->lectio.dexter_y    = (s16)(PLENUS * dy);
            notitia->lectio.bullae      = (i32)bullae;
            frange;
        }
        p = strchr(p, ';');
        si (!p)
        {
            frange;
        }
        p++;
    }
    redde VERUM;
}

vacuum
moderamen_fictum_orbis (
                 i32  quadrum,
    ModeramenNotitia* notitia)
{
    f32 angulus = (f32)(quadrum % MODERAMEN_FICTUM_ORBIS)
                * CIRCULUS / (f32)MODERAMEN_FICTUM_ORBIS;

    si (!notitia)
    {
        redde;
    }
    memset(notitia, ZEPHYRUM, magnitudo(*notitia));
    notitia->genus = quadrum == ZEPHYRUM ? MODERAMEN_NOTITIA_CONEXA
                                         : MODERAMEN_NOTITIA_MUTATA;
    notitia->lectio.sinister_x = (s16)(PLENUS * cos((f64)angulus));
    notitia->lectio.sinister_y = (s16)(PLENUS * sin((f64)angulus));
}
