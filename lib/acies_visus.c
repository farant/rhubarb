/* acies_visus.c - vide acies_visus.h */

#include "acies_visus.h"

#include <math.h>

/* infra hanc vim zona non iam crescit (divisio) */
#define VIS_MINIMA           0.05f

AciesVisusMores
acies_visus_mores_ordinarii (
    vacuum)
{
    AciesVisusMores m;

    m.vis = 0.5f;
    redde m;
}

f32
acies_visus_sursum (
    f32 inclinatio)
{
    f32 p = (ACIES_SURSUM_INITIUM - inclinatio)
        / (ACIES_SURSUM_INITIUM - ACIES_SURSUM_FINIS);

    si (!(p > 0.0f))
    {
        redde 0.0f;
    }
    si (p > 1.0f)
    {
        redde 1.0f;
    }
    redde p * p * (3.0f - 2.0f * p);
}

vacuum
acies_visus_in_lucem (
    constans AciesVisusStatus* status,
             StatuaPictrixLux* lux)
{
    f32 d = status->ad_personam;
    f32 vis;
    f32 laxitas;    /* quanto zona et transitus latiores: 1 / vis */
    f32 p;
    f32 citra;
    f32 ultra;

    si (status->modus == ACIES_NULLA || !(status->vis > 0.0f))
    {
        redde;
    }
    vis      = status->vis < ACIES_VIS_MAXIMA ? status->vis
        : ACIES_VIS_MAXIMA;
    laxitas  = 1.0f / (vis > VIS_MINIMA ? vis : VIS_MINIMA);
    /* PROFUNDA: omnia ab oculo usque ad duplum distantiae personae
     * acuta; ultra, hebetudo lente crescit */
    lux->acies_distantia  = d;
    lux->acies_zona       = d;
    lux->acies_transitus  = (40.0f + 3.0f * d) * laxitas;
    lux->acies_radius     = 0.007f * vis;
    si (status->modus == ACIES_EXEMPLAR)
    {
        /* zona acuta [citra, ultra]. Longe: citra ad 2.5 distantias
         * it; ultra per LOGARITHMUM ad finem (unda aciei foras
         * currit, caelum ultimum acuitur) */
        p      = status->longe > status->sursum ? status->longe
            : status->sursum;
        citra  = (0.82f + 1.68f * p) * d
            - 0.18f * (laxitas - 1.0f) * d;
        ultra  = 1.18f * d + 0.18f * (laxitas - 1.0f) * d;
        si (citra < 0.0f)
        {
            citra = 0.0f;
        }
        si (p > 0.0f)
        {
            ultra = (f32)((f64)ultra * exp((f64)p
                * log((f64)(ACIES_LONGE_FINIS / ultra))));
        }
        lux->acies_distantia  = 0.5f * (citra + ultra);
        lux->acies_zona       = 0.5f * (ultra - citra);
        lux->acies_transitus  = (1.1f + 0.9f * p) * d * laxitas;
        lux->acies_radius     = 0.012f * vis;
        /* prospectus: margines leniter obscurantur */
        lux->marginum_umbra   = 0.55f * status->longe;
    }
    alioquin si (status->modus == ACIES_FASCIA)
    {
        lux->acies_fascia             = 1.0f;
        lux->acies_fasciae_centrum    = 0.5f;
        lux->acies_fasciae_latitudo   = 0.14f * laxitas;
        lux->acies_fasciae_transitus  = 0.30f * laxitas;
        lux->acies_radius             = 0.012f * vis;
    }
}

f32
acies_visus_vis_proxima (
    f32 vis,
    b32 plus)
{
    f64 gradus = (f64)vis / (f64)ACIES_VIS_GRADUS;
    f32 nova;

    /* 0.01: valor qui iam in scala est rotundatione non haeret */
    nova = (f32)(plus ? floor(gradus + 0.01) + 1.0
        : ceil(gradus - 0.01) - 1.0) * ACIES_VIS_GRADUS;
    si (!(nova > 0.0f))
    {
        redde 0.0f;
    }
    redde nova > ACIES_VIS_MAXIMA ? ACIES_VIS_MAXIMA : nova;
}
