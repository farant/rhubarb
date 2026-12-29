/* ambulator_asseclae.c - vide ambulator_asseclae.h */

#include "ambulator_asseclae.h"
#include <string.h>

#define RELICTI        30.0f     /* ultra hanc iuxta eam nascuntur */
#define CELERITATIS    0.9f      /* pars: relicti ipsi festinant */
#define TRANSILIT      2.0f      /* per gradum: locus novus, non motus */

vacuum
ambulator_asseclas_incipere (
    AmbulatorAsseclae* a)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->mores = asseclae_mores_ordinarii();
    asseclae_incipere(&a->asseclae);
    asseclae_incipere(&a->priores);
}

interior b32
_relicti (
        constans Asseclae* a,
    constans PugnaAthleta* dux)
{
    i32 k;

    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        f32 x = a->comites[k].x - dux->x;
        f32 z = a->comites[k].z - dux->z;

        si (x * x + z * z > RELICTI * RELICTI)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

vacuum
ambulator_asseclas_gradui (
     AmbulatorAsseclae* a,
     constans Peculium* peculium,
                 Pugna* pugna,
   constans PugnaMores* pugna_mores,
                   f32  celeritas,
                   b32  licet,
                   f32  dt)
{
    PugnaAthleta* dux      = &pugna->athletae[ZEPHYRUM];
             b32  in_solo  = dux->in_solo;
             s32  numerus  = peculium->res[PECULIUM_ASSECLA];

    a->mundi    += dt;
    a->priores  = a->asseclae;
    si (licet && in_solo && _relicti(&a->asseclae, dux))
    {
        asseclae_incipere(&a->asseclae);
    }
    si (!licet && numerus > (s32)a->asseclae.numerus)
    {
        numerus = (s32)a->asseclae.numerus;    /* nemo in aqua nascitur */
    }
    /* comites ad ducem in solo stantem solum saliunt */
    dux->in_solo        = in_solo && licet;
    a->mores.celeritas  = celeritas * CELERITATIS;
    (vacuum)asseclae_gradi(&a->asseclae, &a->mores,
        numerus > ZEPHYRUM ? (i32)numerus : ZEPHYRUM, peculium->formae,
        pugna_mores->vita, pugna, pugna_mores, dt);
    dux->in_solo = in_solo;
}

interior f32
_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    f32 d = b - a;

    redde d > TRANSILIT || d < -TRANSILIT ? b : a + d * pars;
}

vacuum
ambulator_asseclas_locare (
    constans AmbulatorAsseclae* a,
               AsseclaePictura* pictura,
                 StatuaLocatae* index,
                           f32  pars)
{
    i32 k;

    per (k = ZEPHYRUM; k < a->asseclae.numerus; k++)
    {
                 Assecla  c = a->asseclae.comites[k];
        constans Assecla* b = &a->priores.comites[k];

        si (k < a->priores.numerus && b->actus == c.actus)
        {
            c.x       = _inter(b->x, c.x, pars);
            c.y       = _inter(b->y, c.y, pars);
            c.z       = _inter(b->z, c.z, pars);
            c.passus  = _inter(b->passus, c.passus, pars);
            c.tempus  = c.actus == ASSECLA_SEQUITUR ? c.tempus
                : _inter(b->tempus, c.tempus, pars);
        }
        asseclam_locare(pictura, index, k, &c, a->mundi
            + (pars - 1.0f) * PUGNA_DT);
    }
}

vacuum
ambulator_asseclarum_effectus_locare (
    constans AmbulatorAsseclae* a,
     constans AsseclaeEffectus* effectus,
                 StatuaLocatae* index,
                           f32  pars,
                           f32  ad_oculum)
{
    (vacuum)asseclae_effectus_locare(effectus, index, &a->asseclae,
        &a->priores, pars, ad_oculum);
}
