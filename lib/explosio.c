/* explosio.c - vide explosio.h */

#include "explosio.h"
#include <math.h>
#include <string.h>

f32
explosio_pars (
    f32 distantia,
    f32 radius)
{
    si (radius <= 0.0f || distantia > radius)
    {
        redde 0.0f;
    }
    redde 1.0f - (1.0f - EXPLOSIO_MARGO) * distantia / radius;
}

/* FALSUM: extra */
interior b32
_tactum (
    ExplosioTactus* t,
               f32  d_x,
               f32  d_y,
               f32  d_z,
               f32  corpus,
               f32  radius,
               f32  vis)
{
    f32 l = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    f32 d = l > corpus ? l - corpus : 0.0f;

    si (d_y > EXPLOSIO_ALTITUDO || d_y < -EXPLOSIO_ALTITUDO)
    {
        redde FALSUM;
    }
    t->vis   = vis * explosio_pars(d, radius);
    t->ad_x  = l > 0.001f ? d_x / l : 0.0f;
    t->ad_z  = l > 0.001f ? d_z / l : 1.0f;
    redde t->vis > 0.0f;
}

i32
explosio_tangere (
    constans Pugna* pugna,
               f32  x,
               f32  y,
               f32  z,
               f32  radius,
               f32  vis,
    ExplosioTactus* tacti)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];

        si (   a->actus != PUGNA_IACET
            && _tactum(&tacti[numerus], a->x - x, a->y - y, a->z - z,
                0.3f, radius, vis))
        {
            tacti[numerus].athleta  = VERUM;
            tacti[numerus].index    = k;
            numerus++;
        }
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];

        si (   c->adest && c->motus != PUGNA_MORITUR
            && _tactum(&tacti[numerus], c->x - x, c->y - y, c->z - z,
                0.5f * c->scala, radius, vis))
        {
            tacti[numerus].athleta  = FALSUM;
            tacti[numerus].index    = k;
            numerus++;
        }
    }
    redde numerus;
}

b32
explosio_ferre (
                   Pugna* pugna,
     constans PugnaMores* mores,
 constans ExplosioTactus* tactus,
                     s32  damnum,
                     f32  impulsus)
{
    si (tactus->athleta)
    {
        redde pugna_athletam_ferire(pugna, mores, tactus->index, damnum,
            tactus->ad_x, tactus->ad_z);
    }
    redde pugna_creaturam_percutere(pugna, mores, tactus->index, damnum,
        tactus->ad_x, tactus->ad_z, impulsus);
}
