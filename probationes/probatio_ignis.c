/* probatio_ignis.c - vide ignis.h
 *
 * Mora, catena quae serpit, murus catenam sistit, series plena catenam
 * non rumpit, corpora sublata; bita: digestum fixum.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "credo.h"
#include "ignis.h"
#include "opifices.h"
#include "piscina.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define BITORUM_DIGESTUM  0x0288277Cu
#define DOLIA             XX
#define TACTI             CXXVIII

nomen structura {
          Piscina* piscina;
    CorporaMundus* mundus;
            Ignis  ignes[DOLIA];
              i32  numerus;
       IgnisMores  mores;
 CorporaVisTactus  tacti[TACTI];
    IgnisExplosio  explosiones[DOLIA];
} Theatrum;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior vacuum
_aperire (
    Theatrum* t)
{
    CorporaSoliMores solum = corpora_solum_ordinarium();

    memset(t, ZEPHYRUM, magnitudo(*t));
    t->piscina  = piscina_generare_dynamicum("probatio_ignis",
        1048576u);
    t->mundus  = corpora_creare(t->piscina, NIHIL, NIHIL);
    t->mores   = ignis_mores_ordinarii();
    CREDO_NON_NIHIL (t->mundus);
    CREDO_VERUM (corpora_solum_ponere(t->mundus, &solum));
}

interior CorporaManubrium
_capsam (
                Theatrum* t,
    CorporaCorporisGenus  genus,
      StereometriaVector  p,
      StereometriaVector  dimidium)
{
     CorporaConvexum c;
        CorporaForma f;
        CorporaSitus s        = corpora_situs_identitas();
      CorporaMateria materia  = corpora_materia_ordinaria();
    CorporaManubrium m;

    s.positio         = p;
    materia.densitas  = 200.0f;
    corpora_convexum_capsa(dimidium, &c);
    f = corpora_forma_convexum(&c);
    m = corpora_addere(t->mundus, genus, &s);
    CREDO_VERUM (corpora_formam_addere(t->mundus, m, &f, NIHIL,
        &materia));
    redde m;
}

/* dolium 0.6 latum, 0.9 altum */
interior vacuum
_dolium (
    Theatrum* t,
         f32  x,
         f32  z)
{
    ignis_ponere(&t->ignes[t->numerus++], _capsam(t, CORPORA_MOBILE,
        _v(x, 0.45f, z), _v(0.3f, 0.45f, 0.3f)));
}

interior i32
_gradi (
    Theatrum* t)
{
    corpora_gradi(t->mundus, NIHIL);
    redde ignes_gradi(t->ignes, t->numerus, t->mundus, &t->mores, NIHIL,
        ZEPHYRUM, t->tacti, TACTI, t->explosiones);
}

interior vacuum
_sectio_mora (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 k;

    (vacuum)contextus;
    _aperire(&t);
    _dolium(&t, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < X; k++)
    {
        CREDO_AEQUALIS_I32 (_gradi(&t), ZEPHYRUM);
    }
    CREDO_F32_PROXIMUS (ignis_pars(&t.ignes[0]), 0.0f, 0.0f);
    CREDO_VERUM (ignis_accendere(&t.ignes[0], XX));
    /* tardius recusatur, citius accipitur */
    CREDO_VERUM (ignis_accendere(&t.ignes[0], XC));
    per (k = ZEPHYRUM; k < X; k++)
    {
        CREDO_AEQUALIS_I32 (_gradi(&t), ZEPHYRUM);
    }
    CREDO_F32_PROXIMUS (ignis_pars(&t.ignes[0]), 0.5f, 1.0e-6f);
    CREDO_VERUM (ignis_accendere(&t.ignes[0], III));
    CREDO_AEQUALIS_I32 (_gradi(&t), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_gradi(&t), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_gradi(&t), I);
    CREDO_AEQUALIS_I32 ((i32)t.ignes[0].status, (i32)IGNIS_ABEST);
    CREDO_FALSUM (corpora_vivit(t.mundus, t.ignes[0].corpus));
    CREDO_F32_PROXIMUS (t.explosiones[0].locus.y, 0.45f, 0.02f);
    CREDO_FALSUM (ignis_accendere(&t.ignes[0], I));
    CREDO_AEQUALIS_I32 (_gradi(&t), ZEPHYRUM);
    /* mora ZEPHYRUM: gradu proximo; corpus a ludo sublatum: nihil */
    _dolium(&t, 5.0f, 0.0f);
    _dolium(&t, -5.0f, 0.0f);
    CREDO_VERUM (ignis_accendere(&t.ignes[1], ZEPHYRUM));
    CREDO_VERUM (ignis_accendere(&t.ignes[2], I));
    CREDO_VERUM (corpora_tollere(t.mundus, t.ignes[2].corpus));
    CREDO_AEQUALIS_I32 (_gradi(&t), I);
    CREDO_AEQUALIS_I32 (t.explosiones[0].ignis, I);
    CREDO_AEQUALIS_I32 ((i32)t.ignes[2].status, (i32)IGNIS_ABEST);
    /* vicina: intra radium 3.5 ambo, sed 3.4 longe vis 0.27 infra
     * limen est, 3.0 longe 0.36 supra */
    _dolium(&t, 20.0f, 0.0f);
    _dolium(&t, 23.7f, 0.0f);
    _dolium(&t, 16.7f, 0.0f);
    CREDO_VERUM (ignis_accendere(&t.ignes[3], I));
    CREDO_AEQUALIS_I32 (_gradi(&t), I);
    CREDO_AEQUALIS_I32 (t.explosiones[0].tactorum, II);
    CREDO_AEQUALIS_I32 ((i32)t.ignes[4].status, (i32)IGNIS_STAT);
    CREDO_AEQUALIS_I32 ((i32)t.ignes[5].status, (i32)IGNIS_ARDET);
    piscina_destruere(t.piscina);
}

/* ordo doliorum: per gradus serpit, unum post aliud. @capacitas: series
 * tactorum angusta idem facit */
interior vacuum
_catenam_probare (
    i32 capacitas)
{
    Theatrum t;
         i32 gradus[VIII];
         i32 k;
         i32 g;
         i32 n;

    _aperire(&t);
    /* sine impulsu dolia stant: sola catena mensuratur */
    t.mores.impulsus = 0.0f;
    /* cista ante omnia: seriem angustam sola implet */
    (vacuum)_capsam(&t, CORPORA_MOBILE, _v(0.0f, 0.3f, 1.5f), _v(0.3f,
        0.3f, 0.3f));
    /* vis limine 0.3 ad 3.27 m pertinet: vicinum solum */
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        gradus[k] = ZEPHYRUM;
        _dolium(&t, (f32)k * 2.5f, 0.0f);
    }
    CREDO_VERUM (ignis_accendere(&t.ignes[0], V));
    per (g = I; g <= CC; g++)
    {
        corpora_gradi(t.mundus, NIHIL);
        n = ignes_gradi(t.ignes, t.numerus, t.mundus, &t.mores, NIHIL,
            ZEPHYRUM, t.tacti, capacitas, t.explosiones);
        CREDO_VERUM (n <= I);
        si (n)
        {
            gradus[t.explosiones[0].ignis] = g;
            CREDO_VERUM (t.explosiones[0].tactorum <= capacitas);
        }
    }
    CREDO_AEQUALIS_I32 (gradus[0], V);
    per (k = I; k < VIII; k++)
    {
        CREDO_AEQUALIS_I32 (gradus[k], gradus[k - I] + X);
    }
    piscina_destruere(t.piscina);
}

interior vacuum
_sectio_catena (
    CredoContextus* contextus)
{
    (vacuum)contextus;
    _catenam_probare(TACTI);
    _catenam_probare(I);
    _catenam_probare(ZEPHYRUM);
}

interior vacuum
_sectio_murus (
    CredoContextus* contextus)
{
    Theatrum t;
         i32 summa = ZEPHYRUM;
         i32 k;

    (vacuum)contextus;
    _aperire(&t);
    _dolium(&t, 0.0f, 0.0f);
    _dolium(&t, 2.0f, 0.0f);
    _dolium(&t, -2.0f, 0.0f);
    _dolium(&t, -2.0f, 1.0f);
    (vacuum)_capsam(&t, CORPORA_FIXUM, _v(1.0f, 1.0f, 0.0f), _v(0.1f,
        1.0f, 4.0f));
    CREDO_VERUM (ignis_accendere(&t.ignes[0], I));
    per (k = ZEPHYRUM; k < CC; k++)
    {
        i32 n = _gradi(&t);

        summa += n;
        si (n == II)
        {
            /* simul: ordine indicum, serie sine lacuna */
            CREDO_AEQUALIS_I32 (t.explosiones[0].ignis, II);
            CREDO_AEQUALIS_I32 (t.explosiones[1].ignis, III);
            CREDO_AEQUALIS_I32 (t.explosiones[1].primus,
                t.explosiones[0].tactorum);
        }
    }
    CREDO_AEQUALIS_I32 (summa, III);
    CREDO_AEQUALIS_I32 ((i32)t.ignes[1].status, (i32)IGNIS_STAT);
    piscina_destruere(t.piscina);
}

interior i32
_aream_currere (
    i32 operarii,
    b32 cum_filis)
{
    Theatrum  t;
    Opifices* o         = NIHIL;
         i32  digestum  = 2166136261u;
         i32  summa     = ZEPHYRUM;
         i32  k;
         i32  j;

    _aperire(&t);
    per (k = ZEPHYRUM; k < DOLIA; k++)
    {
        _dolium(&t, (f32)(k % V) * 1.6f, (f32)(k / V) * 2.1f);
    }
    per (k = ZEPHYRUM; k < XL; k++)
    {
        (vacuum)_capsam(&t, CORPORA_MOBILE, _v((f32)(k % VIII) * 0.9f,
            1.3f + (f32)(k / VIII) * 0.7f, (f32)(k % V) * 1.3f),
            _v(0.3f, 0.3f, 0.3f));
    }
    si (cum_filis)
    {
        o = opifices_creare((s32)operarii, t.piscina);
    }
    CREDO_VERUM (ignis_accendere(&t.ignes[7], XXX));
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        i32 n;

        corpora_gradi(t.mundus, o);
        n = ignes_gradi(t.ignes, t.numerus, t.mundus, &t.mores, NIHIL,
            ZEPHYRUM, t.tacti, TACTI, t.explosiones);
        summa += n;
        per (j = ZEPHYRUM; j < n; j++)
        {
            digestum = (digestum ^ t.explosiones[j].ignis)
                * 16777619u;
            digestum = (digestum ^ k) * 16777619u;
            digestum = (digestum ^ t.explosiones[j].tactorum)
                * 16777619u;
        }
    }
    CREDO_VERUM (summa > X);
    digestum ^= corpora_digestum(t.mundus);
    si (o)
    {
        opifices_destruere(o);
    }
    piscina_destruere(t.piscina);
    redde digestum;
}

interior vacuum
_sectio_bita (
    CredoContextus* contextus)
{
    i32 digestum = _aream_currere(ZEPHYRUM, FALSUM);

    (vacuum)contextus;
    CREDO_AEQUALIS_I32 (_aream_currere(I, VERUM), digestum);
    CREDO_AEQUALIS_I32 (_aream_currere(IV, VERUM), digestum);
    si (digestum != BITORUM_DIGESTUM)
    {
        imprimere("\n    bita: digestum 0x%08Xu\n", digestum);
    }
    CREDO_AEQUALIS_I32 (digestum, BITORUM_DIGESTUM);
}

/* dolium areae: vi pulsum (@distantia), aut lente a persona (0) */
interior f32
_dolium_pellere (
    f32 distantia,
    b32 iacet)
{
            Theatrum t;
         IgnisDolium dolium = ignis_dolium_ordinarium(0.3f, 0.9f);
     CorporaConvexum solidum;
      CorporaMateria materia;
        CorporaForma forma;
        CorporaSitus situs = corpora_situs_identitas();
    CorporaManubrium m;
    CorporaManubrium persona;
                 f32 x;
                 f32 z;
                 i32 k;

    _aperire(&t);
    CREDO_VERUM (ignis_dolium_struere(&dolium, &solidum, &materia));
    forma          = corpora_forma_convexum(&solidum);
    situs.positio  = _v(distantia, iacet ? 0.301f : 0.45f, 0.0f);
    si (iacet)
    {
        situs.versio.x = 0.70710678f;
        situs.versio.w = 0.70710678f;
    }
    m = corpora_addere(t.mundus, CORPORA_MOBILE, &situs);
    CREDO_VERUM (corpora_formam_addere(t.mundus, m, &forma, NIHIL,
        &materia) >= ZEPHYRUM);
    per (k = ZEPHYRUM; k < CC; k++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    situs  = corpora_situs(t.mundus, m);
    x      = situs.positio.x;
    z      = situs.positio.z;
    si (distantia > 0.0f)
    {
        CorporaVis vis = corpora_vis_ordinaria(_v(0.0f, 0.45f, 0.0f),
            3.2f, 420.0f);

        vis.margo             = 0.25f;
        vis.sursum            = 0.35f;
        vis.celeritas_maxima  = 9.0f;
        (vacuum)corpora_vim_effundere(t.mundus, &vis, NIHIL, ZEPHYRUM,
            NIHIL, ZEPHYRUM);
    }
    alioquin
    {
        persona = _capsam(&t, CORPORA_DUCTUM, _v(-1.0f, 0.9f, 0.0f),
            _v(0.25f, 0.8f, 0.25f));
        per (k = ZEPHYRUM; k < XXX; k++)
        {
            corpora_velocitatem_ponere(t.mundus, persona, _v(k < XV
                ? 4.0f : 0.0f, 0.0f, 0.0f), _v(0.0f, 0.0f, 0.0f));
            corpora_gradi(t.mundus, NIHIL);
        }
    }
    per (k = ZEPHYRUM; k < CD; k++)
    {
        corpora_gradi(t.mundus, NIHIL);
    }
    CREDO_VERUM (corpora_quiescit(t.mundus, m));
    situs = corpora_situs(t.mundus, m);
    piscina_destruere(t.piscina);
    redde (f32)sqrt((f64)((situs.positio.x - x) * (situs.positio.x - x)
        + (situs.positio.z - z) * (situs.positio.z - z)));
}

/* 'prius': dolium octo laterum, sine resistentia volutationis */
interior vacuum
_sectio_volvitur (
    CredoContextus* contextus)
{
    f32 iacens_prope  = _dolium_pellere(2.8f, VERUM);
    f32 iacens_longe  = _dolium_pellere(3.3f, VERUM);
    f32 stans_prope   = _dolium_pellere(2.8f, FALSUM);
    f32 stans_longe   = _dolium_pellere(3.3f, FALSUM);
    f32 lente         = _dolium_pellere(0.0f, VERUM);

    (vacuum)contextus;
    imprimere("\n    iacens ad 2.8: 7.10 -> %.2f, ad 3.3: 3.80 -> %.2f"
        "; stans 2.80 -> %.2f, 1.83 -> %.2f; lente pulsum %.2f\n",
        (f64)iacens_prope, (f64)iacens_longe, (f64)stans_prope,
        (f64)stans_longe, (f64)lente);
    CREDO_VERUM (iacens_prope > 14.2f && iacens_prope < 22.0f);
    CREDO_VERUM (iacens_longe > 7.6f);
    CREDO_VERUM (stans_prope > 5.6f);
    CREDO_VERUM (stans_longe > 3.6f);
    CREDO_VERUM (lente > 0.5f && lente < 6.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mora", _sectio_mora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "catena", _sectio_catena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "murus", _sectio_murus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volvitur", _sectio_volvitur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ignis", SECTIONES);
}
