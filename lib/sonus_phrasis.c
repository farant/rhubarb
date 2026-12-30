/* sonus_phrasis.c - vide sonus_phrasis.h */

#include "sonus_phrasis.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define BIS_PI             6.283185307
#define SUMMA_FREQUENTIA   15000.0   /* supra: harmonica tacet */
#define CAUDA              0.02f     /* secundae post ultimam */
#define COLI_PASSUS        XXXII     /* exempla inter coli mutationes */
#define STREPITUS_VIS      0.35      /* media quadratica optata */
#define STREPITUS_PLANUS   0.577     /* media quadratica [-1, 1] */
#define EVANESCIT          6.9078    /* ln 1000: -60 dB */
#define TACTUS_SURGIT      0.0003    /* secundae */

nomen structura {
             Sors sors;
    SonusResonans colum;
              f64 lucrum;
} Strepitus;

vacuum
sonus_phrasim_parare (
    SonusPhrasis* p)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
}

interior SonusSyllaba*
_addere (
    SonusPhrasis* p,
             f32  initium,
             f32  mora)
{
    SonusSyllaba* y;

    si (p->numerus >= SONUS_PHRASIS_SYLLABAE)
    {
        p->deest = VERUM;
        redde NIHIL;
    }
    y = &p->syllabae[p->numerus];
    memset(y, ZEPHYRUM, magnitudo(*y));
    y->initium          = initium;
    y->mora             = mora;
    y->vis              = 0.7f;
    y->raucitatis       = 85.0;
    y->spiritus_acumen  = 2.0f;
    p->numerus++;
    y->semen = (i64)p->numerus;
    redde y;
}

SonusSyllaba*
sonus_phrasi_syllabam_addere (
    SonusPhrasis* p,
             f32  initium,
             f32  mora)
{
    SonusSyllaba* y = _addere(p, initium, mora);

    si (!y)
    {
        redde NIHIL;
    }
    y->genus                 = SONUS_SYLLABA_TONUS;
    y->harmonicae[ZEPHYRUM]  = 1.0f;
    y->impetus               = 0.012;
    y->cadens                = 0.35;
    redde y;
}

SonusSyllaba*
sonus_phrasi_ictum_addere (
    SonusPhrasis* p,
             f32  initium,
             f32  vis)
{
    SonusSyllaba* y = _addere(p, initium, 0.02f);

    si (!y)
    {
        redde NIHIL;
    }
    y->genus                = SONUS_SYLLABA_ICTUS;
    y->vis                  = vis;
    y->impetus              = 0.003;
    y->spiritus_frequentia  = 2500.0f;
    y->spiritus_acumen      = 0.8f;
    redde y;
}

b32
sonus_ictui_modum_addere (
    SonusSyllaba* y,
             f32  frequentia,
             f32  vis,
             f32  mora)
{
    SonusModus* m;

    si (y->modorum >= SONUS_PHRASIS_MODI)
    {
        redde FALSUM;
    }
    m              = &y->modi[y->modorum];
    m->frequentia  = frequentia;
    m->vis         = vis;
    m->mora        = mora;
    y->modorum++;
    y->mora = mora > y->mora ? mora : y->mora;
    redde VERUM;
}

i32
sonus_phrasis_longitudo (
    constans SonusPhrasis* p)
{
    f32 longa  = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
         constans SonusSyllaba* y      = &p->syllabae[k];
                           f32  finis  = y->initium + y->mora + CAUDA;

        longa = finis > longa ? finis : longa;
    }
    redde (i32)((f64)longa * (f64)SONUS_FREQUENTIA);
}


/* ==================================================
 * CURVA ET VIS
 * ================================================== */

interior f64
_locus_puncti (
    constans SonusSyllaba* y,
                      i32  k)
{
    redde y->locata ? (f64)y->loca[k]
        : (f64)k / (f64)(y->numerus - I);
}

/* clivus in puncto: 0 in extremis localibus, ne curva puncta excedat */
interior f64
_clivus_puncti (
    constans SonusSyllaba* y,
                      i32  k)
{
    f64 ante;
    f64 post;
    f64 spatium_ante;
    f64 spatium_post;

    si (k == ZEPHYRUM || k + I >= y->numerus)
    {
        i32 j  = k == ZEPHYRUM ? ZEPHYRUM : k - I;

        spatium_post = _locus_puncti(y, j + I) - _locus_puncti(y, j);
        redde spatium_post > 1.0e-6
            ? ((f64)y->puncta[j + I] - (f64)y->puncta[j]) / spatium_post
            : 0.0;
    }
    spatium_ante = _locus_puncti(y, k) - _locus_puncti(y, k - I);
    spatium_post = _locus_puncti(y, k + I) - _locus_puncti(y, k);
    si (spatium_ante < 1.0e-6 || spatium_post < 1.0e-6)
    {
        redde 0.0;
    }
    ante = ((f64)y->puncta[k] - (f64)y->puncta[k - I]) / spatium_ante;
    post = ((f64)y->puncta[k + I] - (f64)y->puncta[k]) / spatium_post;
    si (ante * post <= 0.0)
    {
        redde 0.0;
    }
    /* media harmonica: curva inter puncta manet */
    redde 2.0 * ante * post / (ante + post);
}

interior f64
_per_puncta (
    constans SonusSyllaba* y,
                      f64  u)
{
    i32 k  = ZEPHYRUM;
    f64 a;
    f64 b;
    f64 s;

    si (u <= _locus_puncti(y, ZEPHYRUM))
    {
        redde (f64)y->puncta[ZEPHYRUM];
    }
    si (u >= _locus_puncti(y, y->numerus - I))
    {
        redde (f64)y->puncta[y->numerus - I];
    }
    dum (k + II < y->numerus && u > _locus_puncti(y, k + I))
    {
        k++;
    }
    a = _locus_puncti(y, k);
    b = _locus_puncti(y, k + I) - a;
    si (b < 1.0e-6)
    {
        redde (f64)y->puncta[k + I];
    }
    s = (u - a) / b;
    redde (2.0 * s * s * s - 3.0 * s * s + 1.0) * (f64)y->puncta[k]
        + (s * s * s - 2.0 * s * s + s) * b * _clivus_puncti(y, k)
        + (3.0 * s * s - 2.0 * s * s * s) * (f64)y->puncta[k + I]
        + (s * s * s - s * s) * b * _clivus_puncti(y, k + I);
}

interior f64
_altitudo (
    constans SonusSyllaba* y,
                      f64  u)
{
    f64 w = 1.0 - u;

    si (y->numerus == ZEPHYRUM)
    {
        redde 0.0;
    }
    si (y->numerus == I)
    {
        redde (f64)y->puncta[ZEPHYRUM];
    }
    si (y->numerus == III && !y->locata)
    {
        redde w * w * (f64)y->puncta[ZEPHYRUM] + 2.0 * u * w
            * (2.0 * (f64)y->puncta[I]
                - 0.5 * ((f64)y->puncta[ZEPHYRUM] + (f64)y->puncta[II]))
            + u * u * (f64)y->puncta[II];
    }
    redde _per_puncta(y, u);
}

/* initium celere, finis lenis */
interior f64
_vis (
    constans SonusSyllaba* y,
                      f64  u)
{
    f64 surgit  = y->impetus > 0.0
        ? u * (f64)y->mora / y->impetus : 1.0;
    f64 cadit   = y->cadens > 0.0 ? (1.0 - u) / y->cadens : 1.0;

    surgit  = surgit > 1.0 ? 1.0 : surgit;
    cadit   = cadit > 1.0 ? 1.0 : cadit;
    redde surgit * cadit * cadit * (3.0 - 2.0 * cadit);
}

interior f64
_pars (
    f32 valor,
    f32 mutatio,
    f64 u)
{
    f64 v = (f64)valor + (f64)mutatio * u;

    redde v < 0.0 ? 0.0 : v > 1.0 ? 1.0 : v;
}


/* ==================================================
 * STREPITUS
 * ================================================== */

/* colum quo angustius, eo minus strepitus transmittit: lucrum id
 * compensat */
interior vacuum
_colum_dirigere (
                 Strepitus* s,
     constans SonusSyllaba* y,
                       f64  frequentia,
                       b32  primum)
{
    f64 acumen  = y->spiritus_acumen > 0.3f ? (f64)y->spiritus_acumen
        : 0.3;
    f64 pars;

    frequentia = frequentia < 40.0 ? 40.0
        : frequentia > SUMMA_FREQUENTIA ? SUMMA_FREQUENTIA : frequentia;
    si (primum)
    {
        sonus_resonans_parare(&s->colum, SONUS_RESONANS_MEDIA,
            (f32)frequentia, (f32)acumen);
    }
    alioquin
    {
        sonus_resonans_ponere(&s->colum, (f32)frequentia, (f32)acumen);
    }
    pars = 1.5708 * frequentia / acumen
        / ((f64)SONUS_FREQUENTIA * 0.5);
    pars       = pars > 1.0 ? 1.0 : pars;
    s->lucrum  = STREPITUS_VIS / (STREPITUS_PLANUS * sqrt(pars));
}

interior f64
_strepitus_proximus (
    Strepitus* s)
{
    f32 x = 2.0f * sors_f32(&s->sors) - 1.0f;

    redde (f64)sonus_resonans_proximum(&s->colum, x) * s->lucrum;
}


/* ==================================================
 * REDDERE
 * ================================================== */

interior vacuum
_syllabam_reddere (
    constans SonusSyllaba* y,
                      f32* exempla,
                      i32  capacitas)
{
          f64 frequentia  = (f64)SONUS_FREQUENTIA;
          i32 primum      = (i32)((f64)y->initium * frequentia);
          i32 n           = (i32)((f64)y->mora * frequentia);
          f64 summa       = 0.0;
          f64 phasis      = 0.0;
          b32 flat        = y->spiritus > 0.0f
              || y->spiritus_mutatio > 0.0f;
    Strepitus strepitus;
          i32 k;
          i32 j;

    per (j = ZEPHYRUM; j < SONUS_PHRASIS_HARMONICAE; j++)
    {
        summa += (f64)y->harmonicae[j];
    }
    /* harmonicae numquam omnes simul in summo stant */
    summa = summa > 1.0 ? 1.0 + (summa - 1.0) * 0.6 : 1.0;
    si (flat)
    {
        sors_seminare(&strepitus.sors, y->semen, 0x5B1A);
    }
    per (k = ZEPHYRUM; k < n && primum + k < capacitas; k++)
    {
        f64 u = (f64)k / (f64)n;
        f64 t = (f64)k / frequentia;
        f64 f = _altitudo(y, u)
            * (1.0 + (f64)y->tremor * sin(BIS_PI
                * (f64)y->tremoris * t));
        f64 v         = 0.0;
        f64 raucitas  = _pars(y->raucitas, y->raucitas_mutatio, u);

        phasis += BIS_PI * f / frequentia;
        per (j = ZEPHYRUM; j < SONUS_PHRASIS_HARMONICAE; j++)
        {
            si (   y->harmonicae[j] > 0.0f
                && f * (f64)(j + I) < SUMMA_FREQUENTIA)
            {
                v += (f64)y->harmonicae[j] * sin(phasis * (f64)(j + I)
                    + 0.7 * (f64)(j * j));
            }
        }
        si (flat)
        {
            f64 pars = _pars(y->spiritus, y->spiritus_mutatio, u);

            si (k % COLI_PASSUS == ZEPHYRUM)
            {
                _colum_dirigere(&strepitus, y,
                    y->spiritus_frequentia > 0.0f
                        ? (f64)y->spiritus_frequentia : f,
                    k == ZEPHYRUM);
            }
            v = v * (1.0 - pars)
                + _strepitus_proximus(&strepitus) * pars * summa;
        }
        v *= (1.0 - raucitas * (0.5 + 0.5
            * sin(BIS_PI * y->raucitatis * t))) * _vis(y, u)
            * (f64)y->vis / summa;
        exempla[primum + k] += (f32)v;
    }
}

interior vacuum
_ictum_reddere (
    constans SonusSyllaba* y,
                      f32* exempla,
                      i32  capacitas)
{
          f64 frequentia  = (f64)SONUS_FREQUENTIA;
          i32 primum      = (i32)((f64)y->initium * frequentia);
          i32 n           = (i32)((f64)y->mora * frequentia);
          f64 summa       = (f64)y->spiritus;
    Strepitus strepitus;
          i32 k;
          i32 j;

    per (j = ZEPHYRUM; j < y->modorum; j++)
    {
        summa += (f64)y->modi[j].vis;
    }
    summa = summa > 1.0 ? 1.0 + (summa - 1.0) * 0.6 : 1.0;
    sors_seminare(&strepitus.sors, y->semen, 0x5B1A);
    _colum_dirigere(&strepitus, y, (f64)y->spiritus_frequentia, VERUM);
    per (k = ZEPHYRUM; k < n && primum + k < capacitas; k++)
    {
        f64 t      = (f64)k / frequentia;
        f64 finis  = (f64)(n - k) / 48.0;
        f64 v      = 0.0;

        per (j = ZEPHYRUM; j < y->modorum; j++)
        {
            constans SonusModus* m = &y->modi[j];

            si (m->mora > 0.0f && (f64)m->frequentia < SUMMA_FREQUENTIA)
            {
                v += (f64)m->vis * sin(BIS_PI * (f64)m->frequentia * t)
                    * exp(-EVANESCIT * t / (f64)m->mora);
            }
        }
        si (y->spiritus > 0.0f && y->impetus > 0.0)
        {
            f64 surgit = t / TACTUS_SURGIT;

            v += _strepitus_proximus(&strepitus) * (f64)y->spiritus
                * (surgit > 1.0 ? 1.0 : surgit)
                * exp(-t / y->impetus) * 2.0;
        }
        v *= (f64)y->vis / summa * (finis > 1.0 ? 1.0 : finis);
        exempla[primum + k] += (f32)v;
    }
}

i32
sonus_phrasim_reddere (
    constans SonusPhrasis* p,
                      f32* exempla,
                      i32  capacitas)
{
    i32 n  = sonus_phrasis_longitudo(p);
    i32 k;

    n = n > capacitas ? capacitas : n;
    memset(exempla, ZEPHYRUM, (memoriae_index)n * magnitudo(f32));
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        si (p->syllabae[k].genus == SONUS_SYLLABA_ICTUS)
        {
            _ictum_reddere(&p->syllabae[k], exempla, n);
        }
        alioquin
        {
            _syllabam_reddere(&p->syllabae[k], exempla, n);
        }
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 v = exempla[k];

        exempla[k] = v > 1.0f ? 1.0f : v < -1.0f ? -1.0f : v;
    }
    redde n;
}
