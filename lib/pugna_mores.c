/* pugna_mores.c - vide pugna_mores.h */

#include "pugna_mores.h"

interior PugnaMosIctus
_ictus (
    f32 tempus,
    f32 catena,
    f32 finis,
    s32 damnum,
    f32 distantia,
    f32 angulus,
    f32 impulsus,
    f32 gelu,
    f32 gressus)
{
    PugnaMosIctus i;

    i.tempus     = tempus;
    i.catena     = catena;
    i.finis      = finis;
    i.damnum     = damnum;
    i.distantia  = distantia;
    i.angulus    = angulus;
    i.impulsus   = impulsus;
    i.gelu       = gelu;
    i.gressus    = gressus;
    redde i;
}

PugnaMores
pugna_mores_ordinarii (vacuum)
{
    PugnaMores m;

    m.celeritas           = 6.4f;
    m.acceleratio         = 80.0f;
    m.gyrus               = 16.0f;
    m.aer_celeritas       = 6.0f;
    m.aer_acceleratio     = 45.0f;
    m.saltus_vis          = 11.2f;
    m.saltus_aeris        = I;
    m.gravitas            = 26.0f;
    m.fuga_celeritas      = 18.0f;
    m.fuga_tempus         = 0.24f;
    m.fuga_mora           = 0.25f;
    m.fugae_refectio      = 1.5f;
    m.fuga_transit        = VERUM;
    m.fuga_tuta           = VERUM;
    m.vita                = V;
    m.tutum_tempus        = 1.0f;
    m.laesus_tempus       = 0.3f;
    m.laesus_impulsus     = 6.0f;
    m.memoria             = 0.2f;
    m.auxilium_distantia  = 3.4f;
    m.auxilium_angulus    = 66.0f;
    m.appulsus            = 1.15f;
    m.appulsus_maximus    = 2.4f;
    m.exitus              = 0.72f;
    m.ictus[ZEPHYRUM] = _ictus(0.15f, 0.25f, 0.5f, I, 1.9f, 66.0f,
        3.2f, 0.05f, 1.8f);
    m.ictus[I]        = _ictus(0.11f, 0.21f, 0.5f, I, 1.9f, 66.0f,
        3.2f, 0.05f, 1.4f);
    m.ictus[II]       = _ictus(0.23f, 0.0f, 0.75f, II, 2.1f, 52.0f,
        9.0f, 0.11f, 2.8f);
    m.impressio                = VERUM;
    m.impressio_altitudo       = 0.35f;
    m.impressio_mora           = 0.16f;
    m.impressio_celeritas      = 24.0f;
    m.impressio_distantia      = 2.4f;
    m.impressio_prope          = 1.0f;
    m.impressio_damnum         = III;
    m.impressio_damnum_procul  = I;
    m.impressio_impulsus       = 7.0f;
    m.impressio_gelu           = 0.11f;
    m.impressio_quies          = 0.45f;
    m.limax_vita               = IV;
    m.limax_vita_parva         = II;
    m.limax_partitur           = VERUM;
    m.limax_scala_parva        = 0.62f;
    m.limax_mora               = 0.9f;
    m.limax_mora_varia         = 0.5f;
    m.limax_compressio         = 0.25f;
    m.limax_saltus             = 0.42f;
    m.limax_celeritas          = 2.6f;
    m.limax_conspectus         = 2.6f;
    m.limax_admonitio          = 0.5f;
    m.limax_impetus            = 0.28f;
    m.limax_impetus_iter       = 2.4f;
    m.limax_quies              = 0.4f;
    m.limax_damnum             = I;
    m.limax_laesa              = 0.35f;
    m.limax_frictio            = 7.0f;
    m.spora_vita               = IV;
    m.spora_celeritas          = 2.5f;
    m.spora_propior            = 1.9f;
    m.spora_ulterior           = 2.8f;
    m.spora_conspectus         = 4.5f;
    m.spora_mutatio            = 1.2f;
    m.spora_reversio           = 0.92f;
    m.spora_mora               = 0.7f;
    m.spora_mora_varia         = 1.0f;
    m.spora_admonitio          = 0.6f;
    m.spora_impetus            = 0.2f;
    m.spora_impetus_iter       = 1.9f;
    m.spora_quies              = 0.6f;
    m.spora_damnum             = I;
    m.spora_laesa              = 0.4f;
    m.spora_timida             = VERUM;
    m.spora_timoris_celeritas  = 3.6f;
    m.doni_sors                = 0.25f;
    m.doni_tempus              = 8.0f;
    m.doni_vita                = I;
    m.oppugnantes              = II;
    m.undae                    = IV;
    m.sporarum                 = III;
    m.undarum_mora             = 1.0f;
    redde m;
}
