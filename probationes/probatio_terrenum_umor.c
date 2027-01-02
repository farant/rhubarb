/* probatio_terrenum_umor.c - muscus et aqua: facies qua laminae
 * exeunt humida est, adversa sicca; granitum nudum manet; idem locus
 * idem dat; omnia in facie sua iacent. */

#include "latina.h"
#include "credo.h"
#include "granitum_iuncturae.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_umor.h"
#include <math.h>
#include <string.h>

#define LATUS_MURI  XL
#define CELLA_MURI  0.5f
#define ALTUS_MURI  XVI

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_terrenum_umor",
        (memoriae_index)II * MXXIV * MXXIV);
}

/* murus erectus cuius normalis 'signum * lapsus' est */
interior vacuum
_murum_facere (
    constans TerrenumPetrae* petrae,
                        f32  signum,
                         i8  genus,
                    Piscina* piscina,
    TerrenumMolesReticulum* moles)
{
                   f64 a = (f64)petrae->directio * 0.01745329252;
    StereometriaVector n = stereometria_vector(signum * (f32)cos(a),
        0.0f, signum * (f32)sin(a));
    StereometriaVector s = stereometria_crux(stereometria_vector(0.0f,
        1.0f, 0.0f), n);
                   i32 i;
                   i32 j;

    memset(moles, ZEPHYRUM, magnitudo(*moles));
    moles->anguli = (StereometriaVector*)piscina_allocare(piscina,
        (memoriae_index)LATUS_MURI * ALTUS_MURI * VI
            * magnitudo(StereometriaVector));
    moles->genera = (i8*)piscina_allocare(piscina,
        (memoriae_index)LATUS_MURI * ALTUS_MURI * II);
    CREDO_NECESSE (moles->anguli && moles->genera);
    per (i = ZEPHYRUM; i < LATUS_MURI; i++)
    {
        per (j = ZEPHYRUM; j < ALTUS_MURI; j++)
        {
            StereometriaVector p[IV];
                           i32 k;

            per (k = ZEPHYRUM; k < IV; k++)
            {
                p[k]    = stereometria_scalare(s, CELLA_MURI
                    * (f32)(i + (k == I || k == II ? I : ZEPHYRUM)));
                p[k].y  = CELLA_MURI * (f32)(j + (k >= II ? I
                    : ZEPHYRUM));
            }
            moles->anguli[moles->triangula * III]       = p[ZEPHYRUM];
            moles->anguli[moles->triangula * III + I]   = p[I];
            moles->anguli[moles->triangula * III + II]  = p[II];
            moles->genera[moles->triangula++]           = genus;
            moles->anguli[moles->triangula * III]       = p[ZEPHYRUM];
            moles->anguli[moles->triangula * III + I]   = p[II];
            moles->anguli[moles->triangula * III + II]  = p[III];
            moles->genera[moles->triangula++]           = genus;
        }
    }
}

interior f32
_area (
    constans TerrenumUmor* u,
                       i8  primum,
                       i8  ultimum)
{
    f32 summa = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < u->triangula; k++)
    {
        StereometriaVector n;

        si (u->genera[k] < primum || u->genera[k] > ultimum)
        {
            perge;
        }
        n = stereometria_crux(stereometria_subtrahere(
            u->anguli[k * III + I], u->anguli[k * III]),
            stereometria_subtrahere(u->anguli[k * III + II],
            u->anguli[k * III]));
        summa += 0.5f * (f32)sqrt((f64)stereometria_productum(n, n));
    }
    redde summa;
}

/* solum lene: ad ortum paulum surgit, et undat */
interior f32
_solum_lene (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    redde 0.05f * x + 0.04f * (f32)sin((f64)(x + 2.0f * z));
}

/* aqua solum tegit: anguli et media laterum */
interior b32
_supra_solum (
         constans TerrenumRegio* regio,
    constans StereometriaVector* t)
{
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        constans StereometriaVector* a = &t[k];
        constans StereometriaVector* b = &t[(k + I) % III];

        si (   terrenum_altitudo(regio, a->x, a->z) > a->y
            || terrenum_altitudo(regio, (a->x + b->x) * 0.5f,
                (a->z + b->z) * 0.5f) > a->y + 0.02f)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* agger non ut dolium stat: triangulum minus quam III/V surgit */
interior b32
_agger_humilis (
    constans StereometriaVector* t)
{
    StereometriaVector n = stereometria_crux(stereometria_subtrahere(
        t[I], t[ZEPHYRUM]), stereometria_subtrahere(t[II],
        t[ZEPHYRUM]));

    redde n.y * n.y * 0.36f >= n.x * n.x + n.z * n.z;
}

interior vacuum
_sectio_umor (
    CredoContextus* contextus)
{
                   Piscina* piscina = _piscina();
             TerrenumRegio  regio = terrenum_regio(VII,
                                ZEPHYRUM);
             TerrenumRegio lenis = terrenum_regio(VII,
                                ZEPHYRUM);
            TerrenumPetrae petrae;
    TerrenumMolesReticulum humida;
    TerrenumMolesReticulum sicca;
    TerrenumMolesReticulum granitum;
              TerrenumUmor u;
              TerrenumUmor iterum;
                       f32 musci[II]  = { 0.0f, 0.0f };
                       f32 aquae[II]  = { 0.0f, 0.0f };
                       b32 prope      = VERUM;
                       b32 librata    = VERUM;
                       b32 prisca     = VERUM;
                       b32 tecta      = VERUM;
                       b32 humilis    = VERUM;
                       b32 notae      = VERUM;
                       i32 lacunae    = ZEPHYRUM;
                       i32 obscurae   = ZEPHYRUM;
                       i32 semen;
                       i32 k;

    (vacuum)contextus;
    CREDO_NECESSE (piscina != NIHIL);
    lenis.formae[ZEPHYRUM].altitudo  = _solum_lene;
    lenis.formae[ZEPHYRUM].radius    = 100.0f;
    lenis.formae[ZEPHYRUM].margo     = 10.0f;
    per (semen = I; semen <= XII; semen++)
    {
        petrae             = terrenum_petrae_ordinariae(semen);
        petrae.inclinatio  = 45.0f;
        _murum_facere(&petrae, 1.0f, TERRENUM_MOLES_FRACTURA, piscina,
            &humida);
        _murum_facere(&petrae, -1.0f, TERRENUM_MOLES_FRACTURA, piscina,
            &sicca);
        CREDO_VERUM (terrenum_umorem_struere(&regio, &petrae, &humida,
            piscina, &u));
        musci[ZEPHYRUM] += _area(&u, TERRENUM_UMOR_MUSCUS,
            TERRENUM_UMOR_MUSCUS_OBSCURUS);
        aquae[ZEPHYRUM] += _area(&u, TERRENUM_UMOR_MADOR_LAMINAE,
            TERRENUM_UMOR_AQUA);
        lacunae += u.lacunae;
        per (k = ZEPHYRUM; k < u.triangula; k++)
        {
            prisca = prisca
                && u.genera[k] < TERRENUM_UMOR_FILUM_LAMINAE;
        }
        petrae.fontes_obscuri = VERUM;
        CREDO_VERUM (terrenum_umorem_struere(&regio, &petrae, &humida,
            piscina, &iterum));
        petrae.fontes_obscuri = FALSUM;
        CREDO_VERUM (iterum.lacunae <= u.lacunae);
        petrae.fontes_obscuri = VERUM;
        CREDO_VERUM (terrenum_umorem_struere(&lenis, &petrae, &humida,
            piscina, &iterum));
        petrae.fontes_obscuri  = FALSUM;
        obscurae               += iterum.lacunae;
        notae = notae && iterum.locorum == iterum.lacunae
            && (iterum.locorum == ZEPHYRUM
                || iterum.madidum[ZEPHYRUM] > 0.0f);
        per (k = ZEPHYRUM; k < iterum.triangula; k++)
        {
            constans StereometriaVector* t = iterum.anguli + k * III;

            prisca  = prisca && iterum.genera[k] != TERRENUM_UMOR_AQUA;
            librata = librata
                && (iterum.genera[k] != TERRENUM_UMOR_AQUA_OBSCURA
                || (t[ZEPHYRUM].y == t[I].y && t[I].y == t[II].y));
            tecta   = tecta && (iterum.genera[k]
                != TERRENUM_UMOR_AQUA_OBSCURA
                || _supra_solum(&lenis, t));
            humilis = humilis && (iterum.genera[k]
                != TERRENUM_UMOR_LIMUS || _agger_humilis(t));
        }
        CREDO_VERUM (terrenum_umorem_struere(&regio, &petrae, &humida,
            piscina, &iterum));
        CREDO_VERUM (u.triangula == iterum.triangula
            && (u.triangula < I || memcmp(u.anguli, iterum.anguli,
                (memoriae_index)u.triangula * III
                    * magnitudo(StereometriaVector)) == ZEPHYRUM));
        CREDO_VERUM (terrenum_umorem_struere(&regio, &petrae, &sicca,
            piscina, &u));
        musci[I] += _area(&u, TERRENUM_UMOR_MUSCUS,
            TERRENUM_UMOR_MUSCUS_OBSCURUS);
        aquae[I] += _area(&u, TERRENUM_UMOR_MADOR_LAMINAE,
            TERRENUM_UMOR_AQUA);
        /* murus per originem it: triangula ante eum paulum stant */
        per (k = ZEPHYRUM; k < u.triangula * III; k++)
        {
            f64 a = (f64)petrae.directio * 0.01745329252;
            f32 v = -(u.anguli[k].x * (f32)cos(a)
                + u.anguli[k].z * (f32)sin(a));

            prope = prope && v > 0.0f && v < 0.1f;
        }
    }
    CREDO_VERUM (prope);

    CREDO_GRADUS("humida virida et madens, adversa siccior");
    CREDO_VERUM (musci[ZEPHYRUM] > 2.0f * musci[I]);
    CREDO_VERUM (aquae[ZEPHYRUM] > 1.0f);
    CREDO_VERUM (aquae[I] == 0.0f);

    CREDO_GRADUS("fontes obscuri iussi soli: aqua lacunae librata");
    CREDO_VERUM (lacunae > ZEPHYRUM);
    CREDO_VERUM (obscurae > ZEPHYRUM);
    CREDO_VERUM (prisca);
    CREDO_VERUM (librata);
    CREDO_VERUM (tecta);
    CREDO_VERUM (humilis);
    CREDO_VERUM (notae);

    CREDO_GRADUS("granitum nudum; argumenta prava");
    _murum_facere(&petrae, 1.0f, TERRENUM_MOLES_GRANITUM, piscina,
        &granitum);
    CREDO_VERUM (terrenum_umorem_struere(&regio, &petrae, &granitum,
        piscina, &u));
    CREDO_AEQUALIS_I32 (u.triangula, ZEPHYRUM);
    CREDO_FALSUM (terrenum_umorem_struere(&regio, NIHIL, &granitum,
        piscina, &u));
    CREDO_VERUM (terrenum_umoris_faciei(NIHIL, stereometria_vector(
        1.0f, 0.0f, 0.0f)) == 0.0f);
    piscina_destruere(piscina);
}

/* summum tabulae in rima @index ipsa; puncta quaeque 'tremor' supra
 * aut infra, ut reticulum rupis ea ponit */
interior vacuum
_tabulam_facere (
    constans GranitumIuncturae* iuncturae,
                           s32  index,
                           f32  tremor,
                       Piscina* piscina,
       TerrenumMolesReticulum* moles)
{
    f32 locus = granitum_iuncturae_locus(iuncturae, II, index);
    i32 k;

    memset(moles, ZEPHYRUM, magnitudo(*moles));
    moles->triangula = LATUS_MURI * ALTUS_MURI * II;
    moles->anguli = (StereometriaVector*)piscina_allocare(piscina,
        (memoriae_index)moles->triangula * III
            * magnitudo(StereometriaVector));
    moles->genera = (i8*)piscina_allocare(piscina,
        (memoriae_index)moles->triangula);
    CREDO_NECESSE (moles->anguli && moles->genera);
    memset(moles->genera, TERRENUM_MOLES_LAMINA,
        (memoriae_index)moles->triangula);
    per (k = ZEPHYRUM; k < moles->triangula * III; k++)
    {
        hic_manens constans i32 LATERE[VI]  = { 0, 1, 1, 0, 1, 0 };
        hic_manens constans i32 ALTE[VI]    = { 0, 0, 1, 0, 1, 1 };
                            i32 cella       = k
                                / VI;
                            s32 d;
                            s32 a;

        d = (s32)(cella % LATUS_MURI + LATERE[k % VI]);
        a = (s32)(cella / LATUS_MURI + ALTE[k % VI]);
        moles->anguli[k] = stereometria_addere(stereometria_scalare(
            iuncturae->normales[ZEPHYRUM], CELLA_MURI * (f32)d),
            stereometria_addere(stereometria_scalare(
                iuncturae->normales[I], CELLA_MURI * (f32)a),
                stereometria_scalare(iuncturae->normales[II],
                    locus + ((d * VII + a * III) % V < II ? tremor
                        : -tremor))));
    }
    /* facies sursum spectet */
    si (stereometria_productum(stereometria_crux(
        stereometria_subtrahere(moles->anguli[I],
            moles->anguli[ZEPHYRUM]), stereometria_subtrahere(
            moles->anguli[II], moles->anguli[ZEPHYRUM])),
        iuncturae->normales[II]) < 0.0f)
    {
        per (k = ZEPHYRUM; k < moles->triangula; k++)
        {
            StereometriaVector p = moles->anguli[k * III + I];

            moles->anguli[k * III + I]   = moles->anguli[k * III + II];
            moles->anguli[k * III + II]  = p;
        }
    }
}

/* summum tabulae in rima iacens: reticuli tremor vittam in maculas
 * non frangit */
interior vacuum
_sectio_tremor (
    CredoContextus* contextus)
{
      Piscina* piscina  = _piscina();
TerrenumRegio  regio    = terrenum_regio(VII, ZEPHYRUM);
          f32  tota     = 0.0f;
          s32  semen;
          s32  j;

    (vacuum)contextus;
    CREDO_NECESSE (piscina != NIHIL);
    per (semen = I; semen <= IV; semen++)
    {
           TerrenumPetrae petrae = terrenum_petrae_ordinariae(
                              (i32)semen);
        GranitumIuncturae iuncturae;

        petrae.inclinatio = 45.0f;
        terrenum_petrae_iuncturae(&petrae, &iuncturae);
        per (j = -X; j <= X; j++)
        {
            TerrenumMolesReticulum moles;
                      TerrenumUmor u;
                               f32 plana;

            _tabulam_facere(&iuncturae, j, 0.0f, piscina, &moles);
            CREDO_VERUM (terrenum_umorem_struere(&regio, &petrae,
                &moles, piscina, &u));
            plana = _area(&u, TERRENUM_UMOR_MADOR_LAMINAE,
                TERRENUM_UMOR_MADOR_LAMINAE);
            _tabulam_facere(&iuncturae, j, 0.02f, piscina, &moles);
            CREDO_VERUM (terrenum_umorem_struere(&regio, &petrae,
                &moles, piscina, &u));
            CREDO_VERUM (fabs((f64)(_area(&u,
                TERRENUM_UMOR_MADOR_LAMINAE,
                TERRENUM_UMOR_MADOR_LAMINAE) - plana))
                <= 0.02 * (f64)plana);
            tota += plana;
        }
    }
    CREDO_VERUM (tota > 10.0f);
    piscina_destruere(piscina);
}

/* gramen lacunam vitat: in aqua nullum, in limo pauci, extra omnes */
interior vacuum
_sectio_gramen (
    CredoContextus* contextus)
{
    TerrenumLacuna l;
               f32 prior = 0.0f;
               i32 k;

    (vacuum)contextus;
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.x = 10.0f;
    l.z = -20.0f;
    per (k = ZEPHYRUM; k < TERRENUM_LACUNAE_LATERA; k++)
    {
        l.aqua[k]   = 1.0f;
        l.limus[k]  = 2.0f;
    }
    /* lutus longior uno latere: -k * 2 pi / LATERA, ergo versus -z */
    l.limus[TERRENUM_LACUNAE_LATERA / IV] = 3.0f;
    CREDO_VERUM (terrenum_lacunae_radius(&l) == 3.0f);
    CREDO_VERUM (terrenum_lacunae_radius(NIHIL) == 0.0f);
    CREDO_VERUM (terrenum_lacunae_gramen(NIHIL, 0.0f, 0.0f) == 1.0f);
    per (k = ZEPHYRUM; k < XXXII; k++)
    {
        f64 a = (f64)k * 0.19634954;
        f32 c = (f32)cos(a);
        f32 s = (f32)sin(a);

        CREDO_VERUM (terrenum_lacunae_gramen(&l, l.x + 0.99f * c,
            l.z + 0.99f * s) == 0.0f);
        CREDO_VERUM (terrenum_lacunae_gramen(&l, l.x + 3.01f * c,
            l.z + 3.01f * s) == 1.0f);
    }
    per (k = XI; k < XX; k++)
    {
        f32 v = terrenum_lacunae_gramen(&l, l.x + 0.1f * (f32)k, l.z);

        CREDO_VERUM (v >= prior && v < 1.0f);
        prior = v;
    }
    CREDO_VERUM (prior > 0.5f);
    CREDO_VERUM (terrenum_lacunae_gramen(&l, l.x, l.z - 2.5f) < 1.0f);
    CREDO_VERUM (terrenum_lacunae_gramen(&l, l.x, l.z + 2.5f) == 1.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "gramen", _sectio_gramen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umor", _sectio_umor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tremor", _sectio_tremor, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("terrenum_umor", SECTIONES);
}
