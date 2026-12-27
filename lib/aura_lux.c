/* aura_lux.c - vide aura_lux.h */

#include "aura_lux.h"

#define NUBIUM_CELERITAS  6.0f     /* unitates per secundam, vento I */
#define NUBIUM_UMBRAE     0.7f     /* vis umbrarum nubium in terra */
#define NUBIUM_MUTATIO    0.004f   /* phasis per secundam */

vacuum
aura_nubes_gradi (
    AuraNubes* nubes,
          f32  ventus,
          s64  ms)
{
    si (!nubes)
    {
        redde;
    }
    /* directio venti (0.8, 0.6); locus strati contra ventum it */
    nubes->locus[ZEPHYRUM] -= 0.8f * NUBIUM_CELERITAS
        * ventus * (f32)ms / 1000.0f;
    nubes->locus[I] -= 0.6f * NUBIUM_CELERITAS
        * ventus * (f32)ms / 1000.0f;
    nubes->phasis += NUBIUM_MUTATIO * (f32)ms / 1000.0f;
}

/* color ad griseum claritatis suae, parte data */
interior vacuum
_colorem_hebetare (
    f32* color,
    f32  pars)
{
    f32 g = 0.30f * color[ZEPHYRUM] + 0.59f * color[I]
        + 0.11f * color[II];
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        color[k] += (g - color[k]) * pars;
    }
}

vacuum
aura_in_lucem (
         constans Aura* aura,
    constans AuraNubes* nubes,
      StatuaPictrixLux* lux)
{
    AuraEffectus e;
             i32 k;

    si (!aura || !nubes || !lux)
    {
        redde;
    }
    e = aura_effectus(aura);
    _colorem_hebetare(lux->zenith, 0.85f * e.griseum);
    _colorem_hebetare(lux->horizon, 0.85f * e.griseum);
    _colorem_hebetare(lux->nebula, 0.85f * e.griseum);
    per (k = ZEPHYRUM; k < III; k++)
    {
        lux->sol[k]     *= e.sol;
        lux->caelum[k]  *= e.caelum;
        lux->humus[k]   *= e.caelum;
        /* caelum tectum aequale est: zenith ad horizontem */
        lux->zenith[k]  += (lux->horizon[k] - lux->zenith[k])
            * 0.7f * e.griseum;
        lux->zenith[k]   *= e.pictum;
        lux->horizon[k]  *= e.pictum;
        lux->nebula[k]   *= e.pictum;
        lux->discus[k]   *= e.discus;
    }
    lux->nebulae_densitas        *= e.nebula;
    lux->stellae                 *= e.discus;
    lux->via_lactea              *= e.discus;
    lux->umor                    = e.umor;
    lux->nubium_umbrae           = NUBIUM_UMBRAE;
    lux->nubes                   = aura->status.nubes;
    lux->nubium_locus[ZEPHYRUM]  = nubes->locus[ZEPHYRUM];
    lux->nubium_locus[I]         = nubes->locus[I];
    lux->nubium_phasis           = nubes->phasis;
    lux->nubium_obscuritas       = aura->status.praecipitatio;
}
