/* cadentia.c - mores et recepta rerum cadentium; caput
 * include/cadentia.h
 */

#include "cadentia.h"

/* celeritates ordinariae: vitae et celeritates primae ad eas scribuntur
 * et pro casu mutato proportione sequuntur (ratio I nihil mutat) */
#define NIVIS_CASUS          1.5f
#define NIVIS_RESISTENTIA    1.6f
#define PLUVIAE_CASUS        17.0f
#define PLUVIAE_VITA         1.5f
#define FOLIORUM_RESISTENTIA 2.0f
#define FOLIORUM_VITA        17.0f

CadentiaMores
cadentia_mores_ordinarii (
    vacuum)
{
    CadentiaMores m;

    m.nivis_numerus      = 1800;
    m.nivis_casus        = NIVIS_CASUS;
    m.nivis_mensura      = 0.085f;
    m.nivis_ventus       = 1.5f;
    m.nivis_fluctus      = 0.5f;
    m.nivis_arca         = 26.0f;
    m.pluviae_numerus    = 2400;
    m.pluviae_casus      = PLUVIAE_CASUS;
    m.pluviae_latitudo   = 0.03f;
    m.pluviae_longitudo  = 0.9f;
    m.pluviae_ventus     = 14.0f;
    /* arca minor quam nivis: guttae tenues procul non videntur, ergo
     * prope oculum densae sint */
    m.pluviae_arca       = 14.0f;
    m.foliorum_copia     = 420.0f;
    m.foliorum_excussio  = 6.0f;
    m.foliorum_casus     = 1.1f;
    m.foliorum_mensura   = 0.5f;
    m.foliorum_vita      = FOLIORUM_VITA;
    m.foliorum_ventus    = 1.2f;
    m.foliorum_gyrus     = 260.0f;
    m.foliorum_fluctus   = 1.3f;
    m.foliorum_arca      = 30.0f;
    redde m;
}

ParticulaeRecepta
cadentia_nivis_receptum (
    constans CadentiaMores* mores)
{
    ParticulaeRecepta r      = particulae_recepta_ordinaria();
                  f32 ratio  = mores->nivis_casus / NIVIS_CASUS;

    r.genus             = CADENS_NIX;
    r.vita_minima       = 11.0f / ratio;
    r.vita_maxima       = 14.0f / ratio;
    r.directio[I]       = -1.0f;
    r.dispersio         = 0.3f;
    r.celeritas_minima  = 1.2f * ratio;
    r.celeritas_maxima  = 1.8f * ratio;
    r.radius            = mores->nivis_arca;
    r.quadrata          = VERUM;
    r.spatium_altum     = 2.0f;
    /* celeritas ultima = gravitas / resistentia */
    r.gravitas           = mores->nivis_casus * NIVIS_RESISTENTIA;
    r.resistentia        = NIVIS_RESISTENTIA;
    r.venti_pondus       = mores->nivis_ventus;
    r.mensura_initio     = 0.0f;
    r.mensura_summa      = mores->nivis_mensura;
    r.mensura_fine       = 0.05f * (mores->nivis_mensura / 0.085f);
    r.summum             = 0.04f;
    r.mensurae_varietas  = 0.4f;
    r.fluctus            = mores->nivis_fluctus;
    r.fluctus_tempus     = 2.6f;
    r.arca               = mores->nivis_arca;
    redde r;
}

vacuum
cadentia_pluviae_tractus (
    constans CadentiaMores* mores,
                       f32  ventus,
                       f32* tractus)
{
    tractus[ZEPHYRUM]  = 0.8f * ventus * mores->pluviae_ventus;
    tractus[I]         = 0.6f * ventus * mores->pluviae_ventus;
}

ParticulaeRecepta
cadentia_pluviae_receptum (
    constans CadentiaMores* mores,
              constans f32* tractus)
{
    ParticulaeRecepta r          = particulae_recepta_ordinaria();
                  f32 celeritas  = mores->pluviae_casus;

    r.genus               = CADENS_PLUVIA;
    r.vita_maxima         = PLUVIAE_VITA * (PLUVIAE_CASUS / celeritas);
    r.vita_minima         = r.vita_maxima;
    r.directio[ZEPHYRUM]  = tractus[ZEPHYRUM] / celeritas;
    r.directio[I]         = -1.0f;
    r.directio[II]        = tractus[I] / celeritas;
    r.dispersio           = 0.0f;
    r.celeritas_minima    = celeritas * 0.9f;
    r.celeritas_maxima    = celeritas * 1.1f;
    r.radius              = mores->pluviae_arca;
    r.quadrata            = VERUM;
    r.spatium_altum       = 3.0f;
    r.gravitas            = 0.0f;
    r.resistentia         = 0.0f;
    r.venti_pondus        = 0.0f;
    r.mensura_initio      = 1.0f;
    r.mensura_summa       = 1.0f;
    r.mensura_fine        = 1.0f;
    r.mensurae_varietas   = 0.35f;
    r.arca                = mores->pluviae_arca;
    redde r;
}

ParticulaeRecepta
cadentia_folii_receptum (
    constans CadentiaMores* mores,
                       s32  genus,
                       f32  radius)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus = genus;
    r.vita_minima = 12.0f * (mores->foliorum_vita
        / FOLIORUM_VITA);
    r.vita_maxima       = mores->foliorum_vita;
    r.directio[I]       = -1.0f;
    r.dispersio         = 0.8f;
    r.celeritas_minima  = 0.2f;
    r.celeritas_maxima  = 0.8f;
    r.radius            = radius;
    /* celeritas ultima = gravitas / resistentia */
    r.gravitas           = mores->foliorum_casus * FOLIORUM_RESISTENTIA;
    r.resistentia        = FOLIORUM_RESISTENTIA;
    r.venti_pondus       = mores->foliorum_ventus;
    r.mensura_initio     = mores->foliorum_mensura;
    r.mensura_summa      = mores->foliorum_mensura;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.85f;
    r.mensurae_varietas  = 0.3f;
    r.gyrus              = mores->foliorum_gyrus;
    r.fluctus            = mores->foliorum_fluctus;
    r.fluctus_tempus     = 1.7f;
    r.humus              = PARTICULAE_HUMUS_SISTIT;
    r.arca               = mores->foliorum_arca;
    redde r;
}

f32
cadentia_foliorum_cellae (
    constans CadentiaMores* mores,
                       f32  secundae,
                       f32  ventus)
{
    redde secundae * mores->foliorum_copia
        * (1.0f + mores->foliorum_excussio * ventus);
}
