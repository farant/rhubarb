/* probatio_aves_voces.c - turdus et garrulus ex libro idem sonant ac
 * ante: synthesis PRISTINA (aves_voces.c, 2026-12-30, a Frano probata)
 * infra ad verbum servatur et exempla comparantur */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "aves_voces.h"
#include "sonus.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define BIS_PI             6.283185307
#define SYLLABAE_MAXIMAE   XVI
#define HARMONICAE         X
#define SUMMA_FREQUENTIA   15000.0   /* supra: harmonica tacet */

nomen structura {
    f32 initium;            /* secundae */
    f32 mora;
    f32 ab;                 /* Hz: initio, medio, fine */
    f32 medium;
    f32 ad;
    f32 vis;
    f32 tremor;             /* pars frequentiae */
    f32 tremoris;           /* Hz */
    f32 raucitas;           /* 0 .. 1: vis per LXXXV Hz fracta */
    f32 harmonicae[HARMONICAE];
} Syllaba;

nomen structura {
    Syllaba syllabae[SYLLABAE_MAXIMAE];
        i32 numerus;
        f32 longa;          /* secundae, cum cauda */
} Phrasis;

interior f32
_inter (
    Sors* s,
     f32  ab,
     f32  ad)
{
    redde ab + (ad - ab) * sors_f32(s);
}

interior Syllaba*
_addere (
    Phrasis* p,
        f32  initium,
        f32  mora,
        f32  ab,
        f32  medium,
        f32  ad,
        f32  vis)
{
    Syllaba* y = &p->syllabae[p->numerus];

    memset(y, ZEPHYRUM, magnitudo(*y));
    y->initium               = initium;
    y->mora                  = mora;
    y->ab                    = ab;
    y->medium                = medium;
    y->ad                    = ad;
    y->vis                   = vis;
    y->harmonicae[ZEPHYRUM]  = 1.0f;
    y->harmonicae[I]         = 0.10f;
    p->numerus++;
    p->longa = initium + mora + 0.02f;
    redde y;
}

interior vacuum
_phrasis_struere (
    AvisVoxGenus  genus,
             i32  varietas,
         Phrasis* p)
{
    Sors s;
     f32 t = 0.01f;
     i32 k;
     i32 j;

    memset(p, ZEPHYRUM, magnitudo(*p));
    sors_seminare(&s, (i64)varietas + I, 0xA4E0 + (i64)genus);
    commutatio (genus)
    {
        casus VOX_TURDI_CANTUS:
            per (k = ZEPHYRUM; k < VII; k++)
            {
                    f32  mora    = _inter(&s, 0.13f, 0.22f);
                    f32  imum    = _inter(&s, 1900.0f, 2400.0f);
                    f32  summum  = _inter(&s, 2700.0f, 3500.0f);
                    b32  surgit  = (k + varietas) % II == ZEPHYRUM;
                Syllaba* y  = _addere(p, t, mora,
                    surgit ? imum : summum,
                    surgit ? summum : imum,
                    surgit ? summum * 0.88f : imum * 1.25f,
                    _inter(&s, 0.6f, 0.85f));

                y->tremor    = 0.02f;
                y->tremoris  = _inter(&s, 22.0f, 34.0f);
                t += mora + (k % III == II ? 0.17f
                    : _inter(&s, 0.04f, 0.09f));
            }
            frange;
        casus VOX_TURDI_METUS:
            per (k = ZEPHYRUM; k < III; k++)
            {
                Syllaba* y = _addere(p, t, 0.055f, 2500.0f, 1900.0f,
                    1500.0f, 0.8f);

                y->harmonicae[I]   = 0.45f;
                y->harmonicae[II]  = 0.25f;
                t                  += _inter(&s, 0.12f, 0.19f);
            }
            frange;
        casus VOX_GARRULI_CLAMOR:
            per (k = ZEPHYRUM; k < II; k++)
            {
                    f32  f       = _inter(&s, 1000.0f, 1130.0f);
                Syllaba* y  = _addere(p, t, _inter(&s, 0.27f, 0.36f),
                    f * 0.92f, f, f * 0.74f, 0.6f);

                y->raucitas = 0.35f;
                per (j = ZEPHYRUM; j < HARMONICAE; j++)
                {
                    hic_manens constans f32 VIRES[HARMONICAE] = {
                        0.45f, 0.95f, 1.0f, 0.75f, 0.45f, 0.30f, 0.18f,
                        0.12f, 0.07f, 0.04f };

                    y->harmonicae[j] = VIRES[j];
                }
                t += y->mora + _inter(&s, 0.10f, 0.16f);
            }
            frange;
        casus VOX_GARRULI_CAMPANA:
        ordinarius:
            per (k = ZEPHYRUM; k < III; k++)
            {
                    f32  f       = k == I ? 1500.0f : 2050.0f;
                Syllaba* y  = _addere(p, t, k == II ? 0.20f : 0.12f, f,
                    f * 1.03f, f * 0.97f, 0.7f);

                y->harmonicae[I]   = 0.30f;
                y->harmonicae[II]  = 0.12f;
                t                  += y->mora + 0.025f;
            }
            frange;
    }
}

/* initium celere, finis lenis */
interior f64
_vis (
    f64 u,
    f64 mora)
{
    f64 surgit  = u * mora / 0.012;
    f64 cadit   = (1.0 - u) / 0.35;

    surgit  = surgit > 1.0 ? 1.0 : surgit;
    cadit   = cadit > 1.0 ? 1.0 : cadit;
    redde surgit * cadit * cadit * (3.0 - 2.0 * cadit);
}

interior vacuum
_syllabam_reddere (
    constans Syllaba* y,
                 f32* exempla,
                 i32  capacitas)
{
    f64 frequentia  = (f64)SONUS_FREQUENTIA;
    i32 primum      = (i32)((f64)y->initium * frequentia);
    i32 n           = (i32)((f64)y->mora * frequentia);
    f64 summa       = 0.0;
    f64 phasis      = 0.0;
    i32 k;
    i32 j;

    per (j = ZEPHYRUM; j < HARMONICAE; j++)
    {
        summa += (f64)y->harmonicae[j];
    }
    /* harmonicae numquam omnes simul in summo stant */
    summa = 1.0 + (summa - 1.0) * 0.6;
    per (k = ZEPHYRUM; k < n && primum + k < capacitas; k++)
    {
        f64 u = (f64)k / (f64)n;
        f64 w = 1.0 - u;
        f64 t = (f64)k / frequentia;
        f64 f = (w * w * (f64)y->ab + 2.0 * u * w
            * (2.0 * (f64)y->medium
                - 0.5 * ((f64)y->ab + (f64)y->ad))
            + u * u * (f64)y->ad)
            * (1.0 + (f64)y->tremor * sin(BIS_PI
                * (f64)y->tremoris * t));
        f64 v = 0.0;

        phasis += BIS_PI * f / frequentia;
        per (j = ZEPHYRUM; j < HARMONICAE; j++)
        {
            si (   y->harmonicae[j] > 0.0f
                && f * (f64)(j + I) < SUMMA_FREQUENTIA)
            {
                v += (f64)y->harmonicae[j] * sin(phasis * (f64)(j + I)
                    + 0.7 * (f64)(j * j));
            }
        }
        v *= (1.0 - (f64)y->raucitas * (0.5 + 0.5
            * sin(BIS_PI * 85.0 * t))) * _vis(u, (f64)y->mora)
            * (f64)y->vis / summa;
        v                    = v > 1.0 ? 1.0 : v < -1.0 ? -1.0 : v;
        exempla[primum + k]  = (f32)v;
    }
}

interior i32
_longitudo_pristina (
    AvisVoxGenus genus,
             i32 varietas)
{
    Phrasis p;

    _phrasis_struere(genus, varietas, &p);
    redde (i32)((f64)p.longa * (f64)SONUS_FREQUENTIA);
}

interior i32
_reddere_pristine (
    AvisVoxGenus genus,
             i32 varietas,
            f32* exempla,
             i32 capacitas)
{
    Phrasis p;
        i32 n;
        i32 k;

    _phrasis_struere(genus, varietas, &p);
    n = (i32)((f64)p.longa * (f64)SONUS_FREQUENTIA);
    n = n > capacitas ? capacitas : n;
    memset(exempla, ZEPHYRUM, (memoriae_index)n * magnitudo(f32));
    per (k = ZEPHYRUM; k < p.numerus; k++)
    {
        _syllabam_reddere(&p.syllabae[k], exempla, n);
    }
    redde n;
}

#define VARIETATES  XL

interior vacuum
_sectio_idem (
    CredoContextus* c)
{
     Piscina* piscina  = piscina_generare_dynamicum("aves_voces",
         (memoriae_index)MXXIV * MXXIV);
           i32  capacitas  = V * SONUS_FREQUENTIA;
    AviumVoces  v;
           f32* ante;
           f32* post;
           i32  genus;
           i32  k;
           i32  j;

    (vacuum)c;
    CREDO_NECESSE(aves_voces_aperire(&v, piscina));
    ante = (f32*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(f32));
    post = (f32*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(f32));
    CREDO_NECESSE(ante != NIHIL && post != NIHIL);
    CREDO_GRADUS("XL varietates cuiusque vocis: exempla eadem");
    per (genus = ZEPHYRUM; genus < (i32)VOX_CARDINALIS_CANTUS; genus++)
    {
        i32 diversa   = ZEPHYRUM;
        i32 sonantia  = ZEPHYRUM;
        i32 longae    = ZEPHYRUM;

        per (k = ZEPHYRUM; k < VARIETATES; k++)
        {
            i32 n = _longitudo_pristina((AvisVoxGenus)genus, k);

            longae += n == aves_vocis_longitudo(&v,
                (AvisVoxGenus)genus, k) ? I : ZEPHYRUM;
            (vacuum)_reddere_pristine((AvisVoxGenus)genus, k, ante,
                capacitas);
            (vacuum)aves_vocem_reddere(&v, (AvisVoxGenus)genus, k, post,
                capacitas);
            per (j = ZEPHYRUM; j < n; j++)
            {
                diversa   += ante[j] == post[j] ? ZEPHYRUM : I;
                sonantia  += fabs((f64)ante[j]) > 0.01 ? I : ZEPHYRUM;
            }
        }
        CREDO_AEQUALIS_I32(longae, VARIETATES);
        CREDO_AEQUALIS_I32(diversa, ZEPHYRUM);
        CREDO_VERUM(sonantia > 100000);
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_amplitudines (
    CredoContextus* c)
{
     Piscina* piscina = piscina_generare_dynamicum("aves_voces",
         (memoriae_index)MXXIV * MXXIV);
    AviumVoces v;

    (vacuum)c;
    CREDO_NECESSE(aves_voces_aperire(&v, piscina));
    CREDO_VERUM(aves_vocis_amplitudo(&v, VOX_TURDI_CANTUS) == 0.30f);
    CREDO_VERUM(aves_vocis_amplitudo(&v, VOX_TURDI_METUS) == 0.30f);
    CREDO_VERUM(aves_vocis_amplitudo(&v, VOX_GARRULI_CLAMOR) == 0.34f);
    CREDO_VERUM(aves_vocis_amplitudo(&v, VOX_GARRULI_CAMPANA) == 0.26f);
    piscina_destruere(piscina);
}

/* aves novae: quaeque sonat, intra fines, sine crepitu in finibus */
interior vacuum
_sectio_omnes (
    CredoContextus* c)
{
     Piscina* piscina    = piscina_generare_dynamicum("aves_voces",
         (memoriae_index)MXXIV * MXXIV);
             i32  capacitas  = VI * SONUS_FREQUENTIA;
      AviumVoces  v;
    SonusPhrasis  p;
             f32* e;
             i32  index;
             i32  k;
             i32  j;

    (vacuum)c;
    CREDO_NECESSE(aves_voces_aperire(&v, piscina));
    e = (f32*)piscina_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(f32));
    CREDO_NECESSE(e != NIHIL);
    CREDO_VERUM(sonus_phrasis_libri_numerus(v.liber) >= XI);
    per (index = ZEPHYRUM; index < sonus_phrasis_libri_numerus(v.liber);
         index++)
    {
        CREDO_GRADUS(sonus_phrasis_libri_titulus(v.liber, index));
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            f32 summum = 0.0f;
            i32 n;

            CREDO_VERUM(sonus_phrasis_libri_phrasis(v.liber, index, k,
                &p));
            n = sonus_phrasis_longitudo(&p);
            CREDO_VERUM(n > 4800 && n < capacitas);
            n = sonus_phrasim_reddere(&p, e, capacitas);
            per (j = ZEPHYRUM; j < n; j++)
            {
                f32 a = (f32)fabs((f64)e[j]);

                summum = a > summum ? a : summum;
            }
            CREDO_VERUM(summum > 0.2f && summum < 0.999f);
            CREDO_VERUM(fabs((f64)e[ZEPHYRUM]) < 0.01
                && fabs((f64)e[n - I]) < 0.01);
        }
    }
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "idem", _sectio_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "amplitudines", _sectio_amplitudines, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "omnes", _sectio_omnes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("aves_voces", SECTIONES);
}
