/* propositum.c - vide propositum.h */

#include "propositum.h"
#include <string.h>

vacuum
propositum_incipere (
    Propositum* p,
           f32  x,
           f32  z,
           f32  radius,
           f32  summa,
           s32  vita)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->x           = x;
    p->z           = z;
    p->radius      = radius;
    p->summa       = summa;
    p->vita_plena  = vita;
    p->vita        = vita;
    p->laesum      = 10.0f;
}

b32
propositum_intra (
    constans Propositum* p,
                    f32  x,
                    f32  z)
{
    f32 d_x = x - p->x;
    f32 d_z = z - p->z;

    redde d_x * d_x + d_z * d_z < p->radius * p->radius;
}

vacuum
propositum_ferire (
    Propositum* p,
           s32  damnum)
{
    si (p->phasis != PROPOSITUM_DEFENDITUR || damnum <= ZEPHYRUM)
    {
        redde;
    }
    p->vita    = p->vita > damnum ? p->vita - damnum : ZEPHYRUM;
    p->laesum  = 0.0f;
}

vacuum
propositum_gradi (
    Propositum* p,
           b32  adest,
           f32  dt)
{
    p->eventus   = PROPOSITUM_EVENTUS_NULLUS;
    p->laesum    += dt;
    p->desertum  = FALSUM;
    si (p->phasis == PROPOSITUM_EXSPECTAT && adest)
    {
        p->phasis   = PROPOSITUM_DEFENDITUR;
        p->tempus   = 0.0f;
        p->eventus  = PROPOSITUM_EVENTUS_INCIPIT;
        redde;
    }
    si (p->phasis == PROPOSITUM_CECIDIT)
    {
        p->tempus += dt;
        si (p->tempus >= PROPOSITUM_MORA_CASUS)
        {
            p->phasis   = PROPOSITUM_EXSPECTAT;
            p->tempus   = 0.0f;
            p->vita     = p->vita_plena;
            p->eventus  = PROPOSITUM_EVENTUS_RESURGIT;
        }
        redde;
    }
    si (p->phasis != PROPOSITUM_DEFENDITUR)
    {
        redde;
    }
    si (p->vita <= ZEPHYRUM)
    {
        p->phasis   = PROPOSITUM_CECIDIT;
        p->tempus   = 0.0f;
        p->eventus  = PROPOSITUM_EVENTUS_CADIT;
        p->casuum++;
        redde;
    }
    p->desertum  = !adest;
    p->tempus    += adest ? dt : 0.0f;
    si (p->tempus >= p->summa)
    {
        p->tempus   = p->summa;
        p->phasis   = PROPOSITUM_PERACTUM;
        p->eventus  = PROPOSITUM_EVENTUS_PERACTUM;
    }
}

f32
propositum_restat (
    constans Propositum* p)
{
    si (p->phasis == PROPOSITUM_PERACTUM)
    {
        redde 0.0f;
    }
    redde p->phasis == PROPOSITUM_DEFENDITUR ? p->summa - p->tempus
        : p->summa;
}
