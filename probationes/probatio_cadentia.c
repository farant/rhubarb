/* probatio_cadentia.c - recepta rerum cadentium: ordinaria eadem quae
 * ambulator olim constantia habebat (bito pro bito); mores mutati
 * quid moveant */
#include "latina.h"
#include "piscina.h"
#include "cadentia.h"
#include "credo.h"

#include <math.h>
#include <string.h>

/* recepta vetera ex tools/ambulator.c (eb3d85f9b) transcripta: NON ex
 * bibliotheca derivanda */
interior ParticulaeRecepta
_nix_vetus (
    vacuum)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus              = ZEPHYRUM;
    r.vita_minima        = 11.0f;
    r.vita_maxima        = 14.0f;
    r.directio[I]        = -1.0f;
    r.dispersio          = 0.3f;
    r.celeritas_minima   = 1.2f;
    r.celeritas_maxima   = 1.8f;
    r.radius             = 26.0f;
    r.quadrata           = VERUM;
    r.spatium_altum      = 2.0f;
    r.gravitas           = 2.4f;
    r.resistentia        = 1.6f;
    r.venti_pondus       = 1.5f;
    r.mensura_initio     = 0.0f;
    r.mensura_summa      = 0.085f;
    r.mensura_fine       = 0.05f;
    r.summum             = 0.04f;
    r.mensurae_varietas  = 0.4f;
    r.fluctus            = 0.5f;
    r.fluctus_tempus     = 2.6f;
    r.arca               = 26.0f;
    redde r;
}

interior ParticulaeRecepta
_pluvia_vetus (
    constans f32* ventus)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus               = V;
    r.vita_minima         = 1.5f;
    r.vita_maxima         = 1.5f;
    r.directio[ZEPHYRUM]  = ventus[ZEPHYRUM] / 17.0f;
    r.directio[I]         = -1.0f;
    r.directio[II]        = ventus[I] / 17.0f;
    r.dispersio           = 0.0f;
    r.celeritas_minima    = 17.0f * 0.9f;
    r.celeritas_maxima    = 17.0f * 1.1f;
    r.radius              = 14.0f;
    r.quadrata            = VERUM;
    r.spatium_altum       = 3.0f;
    r.gravitas            = 0.0f;
    r.resistentia         = 0.0f;
    r.venti_pondus        = 0.0f;
    r.mensura_initio      = 1.0f;
    r.mensura_summa       = 1.0f;
    r.mensura_fine        = 1.0f;
    r.mensurae_varietas   = 0.35f;
    r.arca                = 14.0f;
    redde r;
}

interior ParticulaeRecepta
_folium_vetus (
    s32 genus,
    f32 radius)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus              = genus;
    r.vita_minima        = 12.0f;
    r.vita_maxima        = 17.0f;
    r.directio[I]        = -1.0f;
    r.dispersio          = 0.8f;
    r.celeritas_minima   = 0.2f;
    r.celeritas_maxima   = 0.8f;
    r.radius             = radius;
    r.gravitas           = 2.2f;
    r.resistentia        = 2.0f;
    r.venti_pondus       = 1.2f;
    r.mensura_initio     = 0.5f;
    r.mensura_summa      = 0.5f;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.85f;
    r.mensurae_varietas  = 0.3f;
    r.gyrus              = 260.0f;
    r.fluctus            = 1.3f;
    r.fluctus_tempus     = 1.7f;
    r.humus              = PARTICULAE_HUMUS_SISTIT;
    r.arca               = 30.0f;
    redde r;
}

interior b32
_idem (
    ParticulaeRecepta a,
    ParticulaeRecepta b)
{
    redde memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM;
}

interior b32
_prope (
    f32 a,
    f32 b)
{
    redde fabs((f64)(a - b)) < 0.0005;
}

interior vacuum
_sectio_ordinaria (
    CredoContextus* c)
{
    CadentiaMores m = cadentia_mores_ordinarii();
              f32 tractus[II];
              i32 k;

    (vacuum)c;
    CREDO_GRADUS("nix");
    CREDO_VERUM(_idem(cadentia_nivis_receptum(&m), _nix_vetus()));
    CREDO_AEQUALIS_I32(m.nivis_numerus, 1800);

    CREDO_GRADUS("pluvia sub ventis variis");
    per (k = ZEPHYRUM; k < L; k++)
    {
        f32 ventus = (f32)k * 0.0731f;

        cadentia_pluviae_tractus(&m, ventus, tractus);
        CREDO_VERUM(tractus[ZEPHYRUM] == 0.8f * ventus * 14.0f);
        CREDO_VERUM(tractus[I] == 0.6f * ventus * 14.0f);
        CREDO_VERUM(_idem(cadentia_pluviae_receptum(&m, tractus),
            _pluvia_vetus(tractus)));
    }
    CREDO_AEQUALIS_I32(m.pluviae_numerus, 2400);
    CREDO_VERUM(m.pluviae_latitudo == 0.03f);
    CREDO_VERUM(m.pluviae_longitudo == 0.9f);
    CREDO_VERUM(m.pluviae_casus
        * cadentia_pluviae_receptum(&m, tractus).vita_maxima
        == 17.0f * 1.5f);

    CREDO_GRADUS("folia: genera quattuor, coronae variae");
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 genus   = CADENS_FOLIUM + (s32)k;
        f32 radius  = 1.8f * (0.7f + 0.2f * (f32)k);

        CREDO_VERUM(_idem(cadentia_folii_receptum(&m, genus, radius),
            _folium_vetus(genus, radius)));
    }
    per (k = ZEPHYRUM; k < L; k++)
    {
        f32 dt      = 0.001f * (f32)(k + I);
        f32 ventus  = 0.037f * (f32)k;

        CREDO_VERUM(cadentia_foliorum_cellae(&m, dt, ventus)
            == dt * 420.0f * (1.0f + 6.0f * ventus));
    }
}

interior vacuum
_sectio_mutata (
    CredoContextus* c)
{
        CadentiaMores m = cadentia_mores_ordinarii();
    ParticulaeRecepta r;
                  f32 tractus[II];

    (vacuum)c;
    CREDO_GRADUS("nix duplo celerior: via eadem, vita dimidia");
    m.nivis_casus  = 3.0f;
    r              = cadentia_nivis_receptum(&m);
    CREDO_VERUM(_prope(r.gravitas / r.resistentia, 3.0f));
    CREDO_VERUM(_prope(r.vita_maxima, 7.0f));
    CREDO_VERUM(_prope(r.vita_minima, 5.5f));
    CREDO_VERUM(_prope(r.celeritas_maxima, 3.6f));

    CREDO_GRADUS("mensura, ventus, fluctus, arca");
    m.nivis_mensura  = 0.17f;
    m.nivis_ventus   = 4.0f;
    m.nivis_fluctus  = 2.0f;
    m.nivis_arca     = 40.0f;
    r                = cadentia_nivis_receptum(&m);
    CREDO_VERUM(_prope(r.mensura_summa, 0.17f));
    CREDO_VERUM(_prope(r.mensura_fine, 0.1f));
    CREDO_VERUM(r.venti_pondus == 4.0f && r.fluctus == 2.0f);
    CREDO_VERUM(r.arca == 40.0f && r.radius == 40.0f);

    CREDO_GRADUS("pluvia: columna eadem, inclinatio ex casu");
    m.pluviae_casus   = 34.0f;
    m.pluviae_ventus  = 28.0f;
    m.pluviae_arca    = 20.0f;
    cadentia_pluviae_tractus(&m, 1.0f, tractus);
    CREDO_VERUM(_prope(tractus[ZEPHYRUM], 22.4f));
    r = cadentia_pluviae_receptum(&m, tractus);
    CREDO_VERUM(_prope(r.vita_maxima, 0.75f));
    CREDO_VERUM(r.vita_minima == r.vita_maxima);
    CREDO_VERUM(_prope(r.directio[ZEPHYRUM], 22.4f / 34.0f));
    CREDO_VERUM(_prope(r.celeritas_maxima, 37.4f));
    CREDO_VERUM(r.arca == 20.0f && r.radius == 20.0f);

    CREDO_GRADUS("folia");
    m.foliorum_vita = 34.0f;
    m.foliorum_casus = 2.2f;
    m.foliorum_mensura = 1.0f;
    m.foliorum_ventus = 3.0f;
    m.foliorum_gyrus = 90.0f;
    m.foliorum_fluctus = 0.0f;
    m.foliorum_arca = 12.0f;
    r = cadentia_folii_receptum(&m, CADENS_FOLIUM, 2.0f);
    CREDO_VERUM(_prope(r.vita_minima, 24.0f) && r.vita_maxima == 34.0f);
    CREDO_VERUM(_prope(r.gravitas / r.resistentia, 2.2f));
    CREDO_VERUM(r.mensura_initio == 1.0f && r.mensura_summa == 1.0f);
    CREDO_VERUM(r.venti_pondus == 3.0f && r.gyrus == 90.0f);
    CREDO_VERUM(r.fluctus == 0.0f && r.arca == 12.0f);
    CREDO_VERUM(r.radius == 2.0f);

    CREDO_GRADUS("copia foliorum: nulla, et sine excussione");
    m.foliorum_copia = 0.0f;
    CREDO_VERUM(cadentia_foliorum_cellae(&m, 1.0f, 5.0f) == 0.0f);
    m.foliorum_copia     = 100.0f;
    m.foliorum_excussio  = 0.0f;
    CREDO_VERUM(cadentia_foliorum_cellae(&m, 0.5f, 5.0f) == 50.0f);
}

/* recepta mutata particulas veras movent: nix duplo celerior duplo
 * plus descendit */
interior f32
_descensus (
              Piscina* piscina,
    ParticulaeRecepta  r)
{
       Particulae* p = particulae_creare(piscina, C, VII);
              f32  ventus[II];
              f32  summa = 0.0f;
              i32  k;
    ParticulaVisa  v;

    ventus[ZEPHYRUM]  = 0.0f;
    ventus[I]         = 0.0f;
    r.spatium_altum   = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, C, NIHIL);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        particulae_gradi(p, 0.05f, ventus, NIHIL, NIHIL);
    }
    per (k = ZEPHYRUM; k < particulae_numerus(p); k++)
    {
        si (particulae_legere(p, k, &v))
        {
            summa -= v.y;
        }
    }
    redde summa / (f32)particulae_numerus(p);
}

interior vacuum
_sectio_particulae (
    CredoContextus* c)
{
    CadentiaMores m = cadentia_mores_ordinarii();
              f32 lente;
              f32 cito;

    lente = _descensus(c->piscina,
        cadentia_nivis_receptum(&m));
    m.nivis_casus = 3.0f;
    cito = _descensus(c->piscina,
        cadentia_nivis_receptum(&m));
    CREDO_VERUM(lente > 2.0f && lente < 4.0f);
    CREDO_VERUM(cito > 1.8f * lente && cito < 2.2f * lente);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordinaria", _sectio_ordinaria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutata", _sectio_mutata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "particulae", _sectio_particulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("cadentia", SECTIONES);
}
