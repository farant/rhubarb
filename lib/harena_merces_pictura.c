/* harena_merces_pictura.c - vide harena_merces_pictura.h */

#include "harena_merces_pictura.h"
#include "asseclae_pictura.h"
#include "genitor_tentorium.h"
#include "hypogeum_castra.h"
#include "mercator_pictura.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI            3.14159265f
#define AD_OCULUM     (-0.25f * PI)    /* +z formae ad oculum */
#define MERCIS_ALTUM  0.75f
#define TENTORIA      GENITOR_TENTORIUM_FORMAE
#define TENTORII_ANTE 0.4f         /* ab angulo, ne muros secet */
#define SERIES_TENTORII 0x7E47ULL

structura HarenaMercesPictura {
    FormaLocanda nummus;
    FormaLocanda tentoria[TENTORIA];     /* alia in alio solo */
    FormaLocanda tapes;
    FormaLocanda merces[PECULIUM_RES];
 AsseclaePictura asseclae;
 MercatorPictura mercator;
             s32 profunditas;            /* castrorum quae acta sunt */
};


/* ==================================================
 * Formae
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior s32
_color (
    StatuaStructor* s,
               f32  r,
               f32  g,
               f32  b)
{
    redde statua_structor_materia(s, r, g, b, FALSUM);
}

interior vacuum
_gleba (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               f32  latus,
               f32  altum)
{
    statua_structor_gleba(s, materia, _v(x, y, z), _v(latus, altum,
        latus), 0.0f, I);
}

/* tentoria genita (genitor_tentorium.h), unum per figuram. Os ad +z.
 * Mensurae angulo castrorum aptantur; in lapide paxilli non haerent,
 * ergo sine funibus */
interior b32
_tentoria_struere (
                Piscina* piscina,
    HarenaMercesPictura* p)
{
    hic_manens constans structura {
        constans character* titulus;
                       f32  valor;
    } MORES[] = {
        { "latitudo", 2.9f }, { "profunditas", 2.5f },
        { "altitudo", 3.1f }, { "funes", 0.0f }, { "lucerna", 1.0f },
        { "apertura", 0.8f }
    };
    hic_manens constans i32 SEMINA[TENTORIA] = { XXI, XI, III, I, IV };
    hic_manens constans f32 PANNI[TENTORIA] = { 1.0f, 6.0f, 0.0f, 2.0f,
        3.0f };
      constans Genitor* g = genitor_tentorium();
        GenitorPetitio  petitio;
                Statua* statua;
                   i32  k;
                   i32  j;

    per (k = ZEPHYRUM; k < (i32)TENTORIA; k++)
    {
        si (!genitor_tentorium_variare(SEMINA[k], (s32)k, &petitio))
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < (i32)(magnitudo(MORES)
            / magnitudo(MORES[ZEPHYRUM])); j++)
        {
            (vacuum)genitor_valorem_ponere(g, &petitio,
                genitor_parametrum_invenire(g, MORES[j].titulus),
                MORES[j].valor);
        }
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "pannus"), PANNI[k]);
        statua = genitor_gignere(g, &petitio, piscina);
        si (   !statua || !forma_locanda_facere(piscina, statua,
            &p->tentoria[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* tentorium soli: idem semen et profunditas, idem tentorium */
interior constans FormaLocanda*
_tentorium_soli (
    constans HarenaMercesPictura* p,
         constans HarenaHypogeum* h)
{
    Sors basis;
    Sors sors;

    sors_seminare(&basis, (i64)h->solum.semen, SERIES_TENTORII);
    sors = sors_derivare(&basis, (i64)(i32)h->solum.profunditas);
    redde &p->tentoria[sors_intra(&sors, (i32)TENTORIA)];
}

interior b32
_merces_struere (
                Piscina* piscina,
    HarenaMercesPictura* p)
{
    StatuaStructor* s;
               s32  a;
               s32  b;
               i32  k;

    /* crystallus: turris angusta facetis */
    s = statua_structor_creare(piscina);
    a = _color(s, 120.0f, 226.0f, 255.0f);
    b = _color(s, 214.0f, 248.0f, 255.0f);
    statua_structor_capsa(s, a, _v(0.0f, 0.12f, 0.0f), _v(0.26f, 0.42f,
        0.26f));
    statua_structor_capsa(s, a, _v(0.0f, 0.0f, 0.0f), _v(0.14f, 0.66f,
        0.14f));
    statua_structor_capsa(s, b, _v(0.15f, 0.05f, 0.08f), _v(0.1f, 0.3f,
        0.1f));
    statua_structor_capsa(s, b, _v(-0.14f, 0.08f, -0.06f), _v(0.1f,
        0.24f, 0.1f));
    si (!forma_locanda_finire(piscina, s,
        &p->merces[PECULIUM_CRYSTALLUS]))
    {
        redde FALSUM;
    }
    p->merces[PECULIUM_CRYSTALLUS].statua->materiae[a].emissiva = VERUM;
    p->merces[PECULIUM_CRYSTALLUS].statua->materiae[b].emissiva = VERUM;

    /* caligae altae */
    s = statua_structor_creare(piscina);
    a = _color(s, 150.0f, 84.0f, 200.0f);
    b = _color(s, 240.0f, 190.0f, 74.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 0.17f : -0.17f;

        statua_structor_capsa(s, b, _v(u, 0.0f, 0.06f), _v(0.22f, 0.1f,
            0.42f));
        statua_structor_capsa(s, a, _v(u, 0.1f, 0.08f), _v(0.2f, 0.14f,
            0.36f));
        statua_structor_capsa(s, a, _v(u, 0.2f, -0.04f), _v(0.2f, 0.3f,
            0.2f));
        statua_structor_capsa(s, b, _v(u, 0.48f, -0.04f), _v(0.25f,
            0.09f, 0.25f));
    }
    si (!forma_locanda_finire(piscina, s, &p->merces[PECULIUM_CALIGAE]))
    {
        redde FALSUM;
    }

    /* pinna */
    s = statua_structor_creare(piscina);
    a = _color(s, 244.0f, 246.0f, 252.0f);
    b = _color(s, 104.0f, 170.0f, 236.0f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 l = 0.1f + 0.05f * (f32)(k < IV ? k : VII - k);

        statua_structor_capsa(s, k > IV ? b : a, _v((f32)k * 0.025f,
            0.12f + (f32)k * 0.09f, 0.0f), _v(l * 1.6f, 0.1f, 0.06f));
    }
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, 0.0f), _v(0.05f, 0.2f,
        0.05f));
    si (!forma_locanda_finire(piscina, s, &p->merces[PECULIUM_PINNA]))
    {
        redde FALSUM;
    }

    /* calcei humiles alati */
    s = statua_structor_creare(piscina);
    a = _color(s, 232.0f, 72.0f, 60.0f);
    b = _color(s, 250.0f, 246.0f, 232.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 0.18f : -0.18f;
        f32 v = k ? 0.14f : -0.14f;

        statua_structor_capsa(s, b, _v(u, 0.0f, 0.0f), _v(0.22f, 0.08f,
            0.5f));
        statua_structor_capsa(s, a, _v(u, 0.08f, 0.02f), _v(0.2f, 0.15f,
            0.44f));
        statua_structor_capsa(s, a, _v(u, 0.2f, -0.12f), _v(0.2f, 0.12f,
            0.18f));
        statua_structor_capsa(s, b, _v(u + v, 0.22f, -0.16f), _v(0.05f,
            0.22f, 0.24f));
        statua_structor_capsa(s, b, _v(u + v, 0.36f, -0.28f), _v(0.05f,
            0.14f, 0.16f));
    }
    si (!forma_locanda_finire(piscina, s, &p->merces[PECULIUM_CALCEI]))
    {
        redde FALSUM;
    }

    /* baca */
    s = statua_structor_creare(piscina);
    a = _color(s, 236.0f, 64.0f, 92.0f);
    b = _color(s, 96.0f, 190.0f, 86.0f);
    _gleba(s, a, -0.13f, 0.18f, 0.0f, 0.17f, 0.18f);
    _gleba(s, a, 0.15f, 0.16f, 0.05f, 0.15f, 0.16f);
    _gleba(s, a, 0.0f, 0.32f, -0.05f, 0.15f, 0.15f);
    statua_structor_capsa(s, b, _v(0.0f, 0.46f, 0.0f), _v(0.05f, 0.18f,
        0.05f));
    statua_structor_capsa(s, b, _v(0.12f, 0.58f, 0.0f), _v(0.24f, 0.05f,
        0.14f));
    si (!forma_locanda_finire(piscina, s,
        &p->merces[PECULIUM_REMEDIUM]))
    {
        redde FALSUM;
    }
    redde VERUM;
}

HarenaMercesPictura*
harena_merces_pictura_creare (
    Piscina* piscina)
{
    HarenaMercesPictura* p = (HarenaMercesPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);
         StatuaStructor* s;
                    s32  a;
                    s32  b;
                    i32  k;

    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    s = statua_structor_creare(piscina);
    mercator_glandem_addere(s, 0.0f, 1.0f);
    si (   !forma_locanda_finire(piscina, s, &p->nummus)
        || !_tentoria_struere(piscina, p)
        || !mercator_picturam_struere(&p->mercator, piscina)
        || !asseclae_picturam_struere(&p->asseclae, piscina)
        || !_merces_struere(piscina, p))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < ASSECLAE_FORMAE; k++)
    {
        p->merces[PECULIUM_ASSECLA + k] = p->asseclae.simulacra[k];
    }

    s = statua_structor_creare(piscina);
    a = _color(s, 150.0f, 62.0f, 92.0f);
    b = _color(s, 240.0f, 200.0f, 110.0f);
    statua_structor_capsa(s, b, _v(0.0f, 0.0f, 0.0f), _v(1.2f, 0.03f,
        1.2f));
    statua_structor_capsa(s, a, _v(0.0f, 0.02f, 0.0f), _v(1.0f, 0.03f,
        1.0f));
    redde forma_locanda_finire(piscina, s, &p->tapes) ? p : NIHIL;
}


/* ==================================================
 * Locare
 * ================================================== */

/* Mercator ad (x, z): lusorem proximum spectat */
interior vacuum
_mercatorem_movere (
     HarenaMercesPictura* p,
   constans HarenaMerces* m,
 constans HarenaHypogeum* h,
                     f32  x,
                     f32  z,
                     f32  mundi)
{
    i32 venditae   = ZEPHYRUM;
    f32 distantia  = 1000.0f;
    f32 petitum    = 0.0f;       /* ab AD_OCULUM */
    i32 k;

    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        venditae += m->taberna.vendita[k] ? I : ZEPHYRUM;
    }
    si (p->profunditas != m->profunditas)
    {
        p->profunditas = m->profunditas;
        mercator_actum_renovare(&p->mercator, venditae, mundi);
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        f32 d_x  = h->tutus[k][COLLISIO_X] - x;
        f32 d_z  = h->tutus[k][COLLISIO_Z] - z;
        f32 d    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

        si (   d >= distantia
            || (k > ZEPHYRUM && h->cubiculum_socii == HYPOGEUM_ABEST))
        {
            perge;
        }
        distantia  = d;
        petitum    = (f32)atan2((f64)d_x, (f64)d_z) - AD_OCULUM;
        petitum    = petitum > PI ? petitum - 2.0f * PI : petitum;
    }
    mercator_actum_gradui(&p->mercator, distantia, petitum, venditae,
        mundi);
}

interior vacuum
_castra_locare (
     HarenaMercesPictura* p,
   constans HarenaMerces* m,
 constans HarenaHypogeum* h,
           StatuaLocatae* index,
                     f32  mundi)
{
    HypogeumCastraLocus l;
                    f32 x;
                    f32 z;
                    i32 k;

    harena_hypogeum_medium(h, m->cubiculum, &x, &z);
    l = hypogeum_castra_locus(HYPOGEUM_CASTRA_TENTORIUM);
    forma_locanda_addere(index, _tentorium_soli(p, h),
        x + l.x - TENTORII_ANTE, 0.0f, z + l.z + TENTORII_ANTE,
        AD_OCULUM);
    l = hypogeum_castra_locus(HYPOGEUM_CASTRA_MERCATOR);
    _mercatorem_movere(p, m, h, x + l.x, z + l.z, mundi);
    mercator_locare(&p->mercator, index, x + l.x, 0.0f, z + l.z,
        AD_OCULUM, mundi);
    l = hypogeum_castra_locus(HYPOGEUM_CASTRA_IGNIS);
    mercator_focum_locare(&p->mercator, index, x + l.x, 0.0f, z + l.z,
        AD_OCULUM, mundi);
    l = hypogeum_castra_locus(HYPOGEUM_CASTRA_CISTA);
    forma_locanda_addere(index, &p->mercator.cista, x + l.x, 0.0f,
        z + l.z, AD_OCULUM);
    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        b32 electa  = m->ad_mercem == (s32)k;
        i32 merx    = (i32)m->taberna.merx[k];
        /* comites in tapete stant, cetera pendent */
        b32 stat    = merx >= PECULIUM_ASSECLA
            && merx < PECULIUM_ASSECLA + (i32)ASSECLAE_FORMAE
            && p->asseclae.vivit[merx - PECULIUM_ASSECLA];

        harena_merces_locus(m, h, k, &x, &z);
        forma_locanda_addere(index, &p->tapes, x, 0.01f, z, AD_OCULUM);
        si (!m->taberna.vendita[k])
        {
            forma_locanda_addere(index, &p->merces[merx], x,
                stat ? 0.05f
                + (electa ? 0.2f : 0.0f)
                : MERCIS_ALTUM + (electa ? 0.25f : 0.0f)
                + 0.06f * (f32)sin((f64)(mundi * 2.4f + (f32)k)), z,
                electa ? mundi * 3.0f : AD_OCULUM
                    + 0.5f * (f32)sin((f64)(mundi * 0.8f + (f32)k)));
        }
    }
}

constans character*
harena_merces_comitis_via (
    AsseclaForma forma)
{
    redde asseclae_statuae_via(forma);
}

constans character*
harena_merces_mercatoris_via (vacuum)
{
    redde mercator_statuae_via();
}

b32
harena_merces_mercatorem_vestire (
     HarenaMercesPictura* pictura,
                 Piscina* piscina,
                  Statua* statua)
{
    redde pictura && mercator_picturam_vestire(&pictura->mercator,
        piscina, statua);
}

b32
harena_merces_comitem_vestire (
     HarenaMercesPictura* pictura,
                 Piscina* piscina,
            AsseclaForma  forma,
                  Statua* statua)
{
    si (!pictura || !asseclae_picturam_vestire(&pictura->asseclae,
        piscina, forma, statua))
    {
        redde FALSUM;
    }
    pictura->merces[PECULIUM_ASSECLA + (i32)forma] =
        pictura->asseclae.simulacra[forma];
    redde VERUM;
}

vacuum
harena_merces_locare (
     HarenaMercesPictura* pictura,
   constans HarenaMerces* merces,
 constans HarenaHypogeum* h,
           StatuaLocatae* index,
                     f32  mundi)
{
    i32 k;

    si (merces->profunditas != h->solum.profunditas)
    {
        redde;                   /* solum novum nondum paratum */
    }
    si (   merces->cubiculum != HYPOGEUM_ABEST
        && harena_hypogeum_patet(h, merces->cubiculum))
    {
        per (k = ZEPHYRUM; k < ASSECLAE_FORMAE; k++)
        {
            /* in tapete spirant */
            asseclae_simulacrum_movere(&pictura->asseclae,
                (AsseclaForma)k, mundi);
        }
        _castra_locare(pictura, merces, h, index, mundi);
    }
    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        constans PraedaNummus* n = &merces->praeda.nummi[k];

        si (n->adest)
        {
            forma_locanda_addere(index, &pictura->nummus, n->x, n->y
                + 0.28f, n->z,
                mundi * 3.0f + (f32)k);
        }
    }
    per (k = ZEPHYRUM; k < merces->asseclae.numerus; k++)
    {
        asseclam_locare(&pictura->asseclae, index, k,
            &merces->asseclae.comites[k], mundi);
    }
}
