/* harena_merces.c - vide harena_merces.h */

#include "harena_merces.h"
#include "constitutio_mores.h"
#include "hypogeum_castra.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

#define PROPE_MERCEM   1.0f
#define NUNTIUS        2.5f        /* secundae */

#define REI(series, res)                                             \
    (offsetof(HarenaMercesMores, peculium.series)                    \
        + (memoriae_index)(res) * magnitudo(s32))

hic_manens constans ConstitutioMos MORES[] = {
    { "merces.castra", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMercesMores, castra), "0", "100", "5",
      "Merchant camps: on how many floors of 100" },
    { "merces.praeda.pars", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, praeda.pars), "0", "1", "0.05",
      "Acorns: how often a beaten creature drops some" },
    { "merces.praeda.minimum", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMercesMores, praeda.minimum), "1", "20", "1",
      "Acorns: fewest in a drop" },
    { "merces.praeda.maximum", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMercesMores, praeda.maximum), "1", "20", "1",
      "Acorns: most in a drop" },
    { "merces.praeda.trahit", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, praeda.trahit), "0.8", "12", "0.2",
      "Acorns: from how far they fly to you" },
    { "merces.casus", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, peculium.casus_pars), "0", "1",
      "0.05",
      "Acorns: share you lose when everyone falls" },
    { "merces.pretium.crystallus", CONSTITUTIO_NUMERUS,
      REI(pretium, PECULIUM_CRYSTALLUS), "0", "999", "1",
      "Dash crystal: price in acorns" },
    { "merces.pretium.caligae", CONSTITUTIO_NUMERUS,
      REI(pretium, PECULIUM_CALIGAE), "0", "999", "1",
      "High jump boots: price in acorns" },
    { "merces.pretium.pinna", CONSTITUTIO_NUMERUS,
      REI(pretium, PECULIUM_PINNA), "0", "999", "1",
      "Feather: price in acorns" },
    { "merces.pretium.calcei", CONSTITUTIO_NUMERUS,
      REI(pretium, PECULIUM_CALCEI), "0", "999", "1",
      "Swift shoes: price in acorns" },
    { "merces.pretium.comes", CONSTITUTIO_NUMERUS,
      REI(pretium, PECULIUM_COMES), "0", "999", "1",
      "Sproutling pet: price in acorns" },
    { "merces.pretium.remedium", CONSTITUTIO_NUMERUS,
      REI(pretium, PECULIUM_REMEDIUM), "0", "999", "1",
      "Berry: price in acorns" },
    { "merces.maxima.crystallus", CONSTITUTIO_NUMERUS,
      REI(maxima, PECULIUM_CRYSTALLUS), "0", "9", "1",
      "Dash crystal: most you can own (0: never sold)" },
    { "merces.maxima.caligae", CONSTITUTIO_NUMERUS,
      REI(maxima, PECULIUM_CALIGAE), "0", "9", "1",
      "High jump boots: most you can own (0: never sold)" },
    { "merces.maxima.pinna", CONSTITUTIO_NUMERUS,
      REI(maxima, PECULIUM_PINNA), "0", "9", "1",
      "Feather: most you can own (0: never sold)" },
    { "merces.maxima.calcei", CONSTITUTIO_NUMERUS,
      REI(maxima, PECULIUM_CALCEI), "0", "9", "1",
      "Swift shoes: most you can own (0: never sold)" },
    { "merces.maxima.comes", CONSTITUTIO_NUMERUS,
      REI(maxima, PECULIUM_COMES), "0", "12", "1",
      "Sproutling pet: most you can own (0: never sold)" },
    { "merces.maxima.remedium", CONSTITUTIO_NUMERUS,
      REI(maxima, PECULIUM_REMEDIUM), "0", "1", "1",
      "Berry: 1 sold, 0 never" },
    { "merces.pondus.crystallus", CONSTITUTIO_NUMERUS,
      REI(pondus, PECULIUM_CRYSTALLUS), "0", "20", "1",
      "Dash crystal: how often merchants have it" },
    { "merces.pondus.caligae", CONSTITUTIO_NUMERUS,
      REI(pondus, PECULIUM_CALIGAE), "0", "20", "1",
      "High jump boots: how often merchants have it" },
    { "merces.pondus.pinna", CONSTITUTIO_NUMERUS,
      REI(pondus, PECULIUM_PINNA), "0", "20", "1",
      "Feather: how often merchants have it" },
    { "merces.pondus.calcei", CONSTITUTIO_NUMERUS,
      REI(pondus, PECULIUM_CALCEI), "0", "20", "1",
      "Swift shoes: how often merchants have it" },
    { "merces.pondus.comes", CONSTITUTIO_NUMERUS,
      REI(pondus, PECULIUM_COMES), "0", "20", "1",
      "Sproutling pet: how often merchants have it" },
    { "merces.pondus.remedium", CONSTITUTIO_NUMERUS,
      REI(pondus, PECULIUM_REMEDIUM), "0", "20", "1",
      "Berry: how often merchants have it" },
    { "merces.caligae.vis", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, peculium.caligarum_vis), "0", "3",
      "0.1",
      "High jump boots: extra height (1: twice as high)" },
    { "merces.calcei.vis", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, peculium.calceorum_vis), "0", "2",
      "0.05",
      "Swift shoes: extra speed per pair (1: +100%)" },
    { "merces.remedium.vita", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMercesMores, peculium.remedii_vita), "1", "20",
      "1",
      "Berry: hearts it gives back" },
    { "merces.comes.damnum", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMercesMores, comitatus.damnum), "0", "20", "1",
      "Sproutling pet: damage of one hit" },
    { "merces.comes.mora", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, comitatus.mora), "0.2", "10", "0.1",
      "Sproutling pet: seconds between hits" },
    { "merces.comes.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, comitatus.celeritas), "2", "20",
      "0.5",
      "Sproutling pet: speed" },
    { "merces.comes.conspectus", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMercesMores, comitatus.conspectus), "1", "15",
      "0.5",
      "Sproutling pet: how far from you it attacks" }
};

HarenaMercesMores
harena_merces_mores_ordinarii (vacuum)
{
    HarenaMercesMores m;

    m.peculium   = peculium_mores_ordinarii();
    m.praeda     = praeda_mores_ordinarii();
    m.comitatus  = comitatus_mores_ordinarii();
    m.castra     = LX;
    redde m;
}

b32
harena_merces_mores_instituere (
          Constitutio* tabula,
    HarenaMercesMores* mores,
     ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "merces", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

vacuum
harena_merces_incipere (
    HarenaMerces* merces,
             s32  nummi,
             i64  semen)
{
    memset(merces, ZEPHYRUM, magnitudo(*merces));
    peculium_incipere(&merces->peculium, nummi);
    praeda_incipere(&merces->praeda, semen);
    merces->semen      = semen;
    merces->cubiculum  = HYPOGEUM_ABEST;
    merces->ad_mercem  = HARENA_MERCES_NULLA;
}

vacuum
harena_merces_solum_novum (
                  HarenaMerces* merces,
    constans HarenaMercesMores* mores,
       constans HarenaHypogeum* h)
{
    memset(merces->praeda.nummi, ZEPHYRUM,
        magnitudo(merces->praeda.nummi));
    comitatus_incipere(&merces->comitatus);
    peculium_tabernam_struere(&merces->peculium, &mores->peculium,
        merces->semen, h->solum.profunditas, &merces->taberna);
    merces->cubiculum      = hypogeum_castra_cubiculum(&h->solum);
    merces->ad_mercem      = HARENA_MERCES_NULLA;
    merces->nuntii_tempus  = 0.0f;
}

vacuum
harena_merces_ante (
         constans HarenaMerces* merces,
    constans HarenaMercesMores* mores,
                         Pugna* pugna)
{
    i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        peculium_augere(&merces->peculium, &mores->peculium,
            &pugna->athletae[k]);
    }
}

vacuum
harena_merces_locus (
      constans HarenaMerces* merces,
    constans HarenaHypogeum* h,
                        i32  index,
                        f32* x,
                        f32* z)
{
    HypogeumCastraLocus l = hypogeum_castra_merx(index);

    harena_hypogeum_medium(h, merces->cubiculum, x, z);
    *x += l.x;
    *z += l.z;
}

/* merx nondum vendita quae athletae proxima est */
interior s32
_merx_proxima (
      constans HarenaMerces* m,
    constans HarenaHypogeum* h,
      constans PugnaAthleta* a)
{
    s32 proxima  = HARENA_MERCES_NULLA;
    f32 minima   = PROPE_MERCEM * PROPE_MERCEM;
    i32 k;

    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        f32 x;
        f32 z;
        f32 d;

        harena_merces_locus(m, h, k, &x, &z);
        d = (x - a->x) * (x - a->x) + (z - a->z) * (z - a->z);
        si (!m->taberna.vendita[k] && d < minima)
        {
            minima   = d;
            proxima  = (s32)k;
        }
    }
    redde proxima;
}

/* laesissimus stans; PUGNA_NEMO: omnes integri */
interior i32
_laesus (
    constans Pugna* pugna,
               s32  plena)
{
    i32 laesus  = PUGNA_NEMO;
    s32 minima  = plena;
    i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];

        si (a->actus != PUGNA_IACET && a->vita < minima)
        {
            minima  = a->vita;
            laesus  = k;
        }
    }
    redde laesus;
}

interior vacuum
_emere (
                  HarenaMerces* m,
    constans HarenaMercesMores* mores,
                         Pugna* pugna,
                           i32  emptor,
                           s32  index,
                           s32  plena)
{
    PeculiumRes res     = m->taberna.merx[index];
            i32 aegrum  = PUGNA_NEMO;

    m->res            = res;
    m->sanus          = FALSUM;
    m->nuntii_tempus  = NUNTIUS;
    m->amissi         = ZEPHYRUM;
    si (res == PECULIUM_REMEDIUM)
    {
        aegrum = pugna->athletae[emptor].vita < plena ? emptor
            : _laesus(pugna, plena);
        si (aegrum == PUGNA_NEMO)
        {
            m->sanus   = VERUM;
            m->emptio  = PECULIUM_NIHIL_EMPTUM;
            redde;
        }
    }
    m->emptio = peculium_emere(&m->peculium, &mores->peculium,
        &m->taberna, (i32)index);
    si (m->emptio != PECULIUM_EMPTUM)
    {
        redde;
    }
    m->emit = VERUM;
    si (aegrum != PUGNA_NEMO)
    {
        s32 vita = pugna->athletae[aegrum].vita
            + mores->peculium.remedii_vita;

        pugna->athletae[aegrum].vita = vita > plena ? plena : vita;
    }
}

interior vacuum
_tabernam_curare (
                  HarenaMerces* m,
    constans HarenaMercesMores* mores,
       constans HarenaHypogeum* h,
                         Pugna* pugna,
           constans PugnaMores* pugna_mores,
        constans PugnaVoluntas* voluntates,
         constans PugnaAthleta* priores)
{
    s32 plena = harena_hypogeum_vita(h, pugna_mores);
    i32 k;

    m->ad_mercem = HARENA_MERCES_NULLA;
    si (m->cubiculum == HYPOGEUM_ABEST)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        s32 merx = pugna->athletae[k].actus == PUGNA_IACET
            ? HARENA_MERCES_NULLA : _merx_proxima(m, h,
                &pugna->athletae[k]);

        si (merx == HARENA_MERCES_NULLA)
        {
            perge;
        }
        m->ad_mercem = merx;
        si (voluntates[k].ictus && !priores[k].prior_ictus)
        {
            _emere(m, mores, pugna, k, merx, plena);
        }
    }
    si (   m->ad_mercem != HARENA_MERCES_NULLA
        && m->taberna.vendita[m->ad_mercem])
    {
        m->ad_mercem = HARENA_MERCES_NULLA;
    }
}

vacuum
harena_merces_post (
                  HarenaMerces* merces,
    constans HarenaMercesMores* mores,
       constans HarenaHypogeum* h,
                         Pugna* pugna,
           constans PugnaMores* pugna_mores,
        constans PugnaVoluntas* voluntates,
         constans PugnaAthleta* priores,
                           f32  dt)
{
    merces->emit           = FALSUM;
    merces->nuntii_tempus  = merces->nuntii_tempus > dt
        ? merces->nuntii_tempus - dt : 0.0f;
    /* comites ante praedam: quos ipsi vincunt eodem gradu spargunt */
    (vacuum)comitatus_gradi(&merces->comitatus, &mores->comitatus,
        (i32)merces->peculium.res[PECULIUM_COMES], pugna, pugna_mores,
        dt);
    merces->capti = praeda_gradi(&merces->praeda, &mores->praeda, pugna,
        dt);
    peculium_nummos_addere(&merces->peculium, merces->capti);
    _tabernam_curare(merces, mores, h, pugna, pugna_mores, voluntates,
        priores);
}

vacuum
harena_merces_cadere (
                  HarenaMerces* merces,
    constans HarenaMercesMores* mores)
{
    merces->amissi  = peculium_cadere(&merces->peculium,
        &mores->peculium);
    merces->emptio  = PECULIUM_NIHIL_EMPTUM;
    merces->sanus   = FALSUM;
    memset(merces->praeda.nummi, ZEPHYRUM,
        magnitudo(merces->praeda.nummi));
    comitatus_incipere(&merces->comitatus);
    merces->nuntii_tempus = merces->amissi > ZEPHYRUM ? 2.0f * NUNTIUS
        : 0.0f;
}
