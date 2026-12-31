/* probatio_orbis_cataractae.c - flumen insulae per petram gradatam:
 * pars recta eligitur, solum sub petra sola deprimitur, petra in medio
 * rivo sub aqua manet nisi ubi aqua cadit, nusquam rima sub ripis */

#include "latina.h"
#include "ambulator_schisti.h"
#include "credo.h"
#include "orbis.h"
#include "orbis_cataractae.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LATUS_INSULAE  DXII
#define INCLINATIO     28.0f

interior f32
_libra_puncti (
    constans OrbisCataracta* q,
                        s32  k)
{
    redde (f32)q->puncta[k].libra / (f32)FIXUS_UNUM;
}

/* punctum k in axibus cataractae */
interior vacuum
_punctum (
    constans OrbisCataracta* q,
                        s32  k,
                        f32* w,
                        f32* l)
{
    orbis_cataractae_axes(q,
        (f32)q->puncta[k].x / (f32)ORBIS_FLUMINIS_UNITAS,
        (f32)q->puncta[k].z / (f32)ORBIS_FLUMINIS_UNITAS, w, l);
}

/* aqua in via w; *cadit: hic cadit aut mox cecidit */
interior f32
_aqua (
    constans OrbisCataracta* q,
                        f32  w,
                        f32* medium,
                        f32* dimidium,
                        b32* cadit)
{
    s32 k;

    *cadit = FALSUM;
    per (k = I; k < q->numerus - I; k++)
    {
        f32 a;
        f32 l;

        _punctum(q, k, &a, &l);
        si (w < a)
        {
            frange;
        }
    }
    {
        f32 a;
        f32 b;
        f32 l;
        f32 m;
        f32 t;

        _punctum(q, k - I, &a, &l);
        _punctum(q, k, &b, &m);
        t        = (w - a) / (b - a);
        *medium  = l + (m - l) * t;
        *dimidium  = (f32)q->puncta[k - I].latitudo / (f32)FIXUS_UNUM
            * 0.5f;
        *cadit     = q->puncta[k - I].lapsus > ZEPHYRUM;
        redde _libra_puncti(q, k - I) + (_libra_puncti(q, k)
            - _libra_puncti(q, k - I)) * t;
    }
}

/* statua partis unius contra flumen et solum */
interior vacuum
_partem_conferre (
                 CredoContextus* c,
        constans OrbisCataracta* q,
    constans AmbulatorSchistiLocus* p,
         constans TerrenumRegio* regio,
                            b32  procul)
{
    Piscina* labor = piscina_generare_dynamicum("pars_cataractae",
        (memoriae_index)XVI * MXXIV * MXXIV);
     Statua* s = procul ? ambulator_schisti_procul_struere(p, NIHIL,
         ZEPHYRUM, labor) : ambulator_schisti_struere(p, NIHIL,
         ZEPHYRUM, labor);
    i32 exstantes  = ZEPHYRUM;
    i32 extra      = ZEPHYRUM;
    i32 ripae      = ZEPHYRUM;
    f32 altissime  = 0.0f;
    f32 imum       = 1.0e9f;
    i32 k;

    (vacuum)c;
    CREDO_NECESSE (s != NIHIL);
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 x = p->origo_x + s->positiones[k * III];
        f32 y = p->pes + s->positiones[k * III + I];
        f32 z = p->origo_z + s->positiones[k * III + II];
        f32 w;
        f32 l;
        f32 medium;
        f32 dimidium;
        f32 aqua;
        b32 cadit;

        imum = y < imum ? y : imum;
        orbis_cataractae_axes(q, x, z, &w, &l);
        /* tabula cuius medium intra est paulum exstare potest */
        extra += l < p->sinistra - 4.0f || l > p->dextra + 4.0f
            ? I : ZEPHYRUM;
        aqua  = _aqua(q, w, &medium, &dimidium, &cadit);
        l     = l < medium ? medium - l : l - medium;
        si (   l < dimidium - 0.5f && !cadit && y > aqua - 0.02f)
        {
            exstantes++;
            altissime = y - aqua > altissime ? y - aqua : altissime;
        }
        si (   l < dimidium - 0.5f && !cadit && y > aqua - 0.02f
            && exstantes < VI)
        {
            imprimere("   exstat: w %.2f l %.2f y %.2f aqua %.2f\n",
                (f64)w, (f64)l, (f64)(y - p->pes),
                (f64)(aqua - p->pes));
        }
        ripae += l > dimidium && y > terrenum_altitudo(regio, x, z)
            + 0.2f ? I : ZEPHYRUM;
    }
    imprimere("  pars %s: %u vertices, %u triangula, exstant %u"
        " (%.2f), extra %u, ripae %u, imum %.2f\n", procul ? "procul"
        : "prope", (insignatus integer)s->verticum,
        (insignatus integer)(s->indicum / III),
        (insignatus integer)exstantes, (f64)altissime,
        (insignatus integer)extra, (insignatus integer)ripae,
        (f64)(imum - p->pes));
    CREDO_AEQUALIS_I32 (exstantes, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (extra, ZEPHYRUM);
    /* petra ripas vestit, et sub solum infimum descendit */
    CREDO_VERUM (ripae > C);
    CREDO_VERUM (imum <= p->pes + p->flumen->fundus + 0.01f);
    piscina_destruere(labor);
}

interior vacuum
_cataractam_scrutari (
              CredoContextus* c,
      constans OrbisTerrenum* o,
              TerrenumRegio*  regio,
     constans OrbisCataracta* q)
{
    AmbulatorSchistiLocus partes[AMBULATOR_SCHISTI_PARTES];
    i32 n = ambulator_schisti_cataractam_ponere(q, regio,
        o->loca ? 89.4f : 0.0f, INCLINATIO, c->piscina, partes);
    i32 k;
    f32 w;

    imprimere("cataracta %.0f %.0f: longa %.1f, dimidium %.1f,"
        " lapsus %d, partes %u\n", (f64)q->x, (f64)q->z,
        (f64)q->longa, (f64)q->dimidium, q->lapsuum,
        (insignatus integer)n);
    CREDO_NECESSE (n > ZEPHYRUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        imprimere(" pars %u: %.1f .. %.1f, gradus %d, pes %.1f, alta"
            " %.1f\n", (insignatus integer)k,
            (f64)partes[k].flumen->initium,
            (f64)partes[k].flumen->finis, partes[k].flumen->gradus,
            (f64)partes[k].pes, (f64)partes[k].altitudo);
        CREDO_VERUM (partes[k].flumen->pergit == (k + I == n));
        si (k > ZEPHYRUM)
        {
            /* sine hiatu */
            CREDO_VERUM (partes[k].flumen->initium
                < partes[k - I].flumen->finis - 1.0f);
        }
        _partem_conferre(c, q, &partes[k], regio, FALSUM);
        _partem_conferre(c, q, &partes[k], regio, VERUM);
    }
    /* solum sub aqua deprimitur, ripae et finis non */
    per (w = 4.0f; w < q->longa - 4.0f; w += 3.0f)
    {
        f32 medium;
        f32 dimidium;
        b32 cadit;
        f32 aqua  = _aqua(q, w, &medium, &dimidium, &cadit);
        f32 x     = q->x + q->cursus_x * w - q->cursus_z * medium;
        f32 z     = q->z + q->cursus_z * w + q->cursus_x * medium;

        CREDO_VERUM (terrenum_altitudo(regio, x, z) < aqua - 0.9f);
        CREDO_VERUM (orbis_cataractae_depressio(o->cataractae, x, z,
            -dimidium) >= 0.9f);
        CREDO_VERUM (orbis_cataractae_depressio(o->cataractae, x, z,
            1.0f) >= 0.9f);
        CREDO_VERUM (!(orbis_cataractae_depressio(o->cataractae, x, z,
            3.1f) > 0.0f));
    }
}

interior vacuum
_sectio_insula (
    CredoContextus* c)
{
         OrbisMundus mundus = orbis_mundus(I);
       TerrenumRegio regio = terrenum_regio(I, TERRENUM_PLAGA_PINETUM);
       OrbisTerrenum* o;
              Piscina* p = piscina_generare_dynamicum("cataractae",
                  (memoriae_index)XVI * MXXIV * MXXIV);
    constans character* vitium;
                   b32  prima = FALSUM;
                   s32  k;

    CREDO_NECESSE (p != NIHIL);
    mundus.formula.insulae_latus = LATUS_INSULAE;
    o = orbis_terrenum_insulam_parare(p, &mundus, LATUS_INSULAE + LXIV,
        &regio, &vitium);
    CREDO_NECESSE (o != NIHIL && o->cataractae != NIHIL);
    imprimere("cataractae: %d\n", o->cataractae->numerus);
    CREDO_VERUM (o->cataractae->numerus >= I);
    per (k = ZEPHYRUM; k < o->cataractae->numerus; k++)
    {
        constans OrbisCataracta* q = &o->cataractae->cataractae[k];
        f32 x = q->x + q->cursus_x * q->longa * 0.5f + 216.0f;
        f32 z = q->z + q->cursus_z * q->longa * 0.5f + 2104.0f;

        prima = prima || x * x + z * z < 400.0f;
        _cataractam_scrutari(c, o, &regio, q);
    }
    CREDO_VERUM (prima);
    /* procul a cataractis nihil */
    CREDO_VERUM (!(orbis_cataractae_depressio(o->cataractae, 0.0f, 0.0f,
        -5.0f) > 0.0f));
    CREDO_VERUM (!(orbis_cataractae_depressio(NIHIL, 0.0f, 0.0f,
        -5.0f) > 0.0f));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "insula", _sectio_insula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("orbis_cataractae", SECTIONES);
}
