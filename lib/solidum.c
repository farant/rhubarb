/* solidum.c - vide solidum.h */
#include "solidum.h"
#include <string.h>
#include <math.h>

#define PISCINA_TEMPORARIA  ((memoriae_index)IV * MXXIV * MXXIV)

/* quantum vertex acutus ad medium transituum trahitur: in plano
 * et secundum costam, ubi plana locum non definiunt, id regit */
#define TRACTUS_MEDII  0.05
/* quantum solutio extra cellam exire potest antequam reicitur */
#define LICENTIA       0.05
/* productum normalium infra quod duae facies adversae habentur */
#define ADVERSA        (-0.3)

interior memoriae_index
_index (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k)
{
    redde ((memoriae_index)k * (memoriae_index)s->alta
        + (memoriae_index)j) * (memoriae_index)s->lata
        + (memoriae_index)i;
}

interior memoriae_index
_puncta (
    constans Solidum* s)
{
    redde (memoriae_index)s->lata * (memoriae_index)s->alta
        * (memoriae_index)s->longa;
}

Solidum*
solidum_creare (
               Piscina* piscina,
                   s32  lata,
                   s32  alta,
                   s32  longa,
                   f32  gradus,
    StereometriaVector  origo)
{
           Solidum* s;
    memoriae_index  n;
    memoriae_index  q;

    si (   !piscina || lata < II || alta < II || longa < II
        || !(gradus > 0.0f) || lata > SOLIDUM_PUNCTA_MAXIMA
        || alta > SOLIDUM_PUNCTA_MAXIMA
        || longa > SOLIDUM_PUNCTA_MAXIMA)
    {
        redde NIHIL;
    }
    n = (memoriae_index)lata * (memoriae_index)alta;
    si (   n > (memoriae_index)SOLIDUM_PUNCTA_MAXIMA
        || n * (memoriae_index)longa
            > (memoriae_index)SOLIDUM_PUNCTA_MAXIMA)
    {
        redde NIHIL;
    }
    n *= (memoriae_index)longa;
    s = (Solidum*)piscina_allocare(piscina, magnitudo(Solidum));
    si (!s)
    {
        redde NIHIL;
    }
    s->piscina  = piscina;
    s->lata     = lata;
    s->alta     = alta;
    s->longa    = longa;
    s->gradus   = gradus;
    s->origo    = origo;
    s->valores  = (f32*)piscina_allocare(piscina, n * magnitudo(f32));
    si (!s->valores)
    {
        redde NIHIL;
    }
    per (q = ZEPHYRUM; q < n; q++)
    {
        s->valores[q] = SOLIDUM_EXTRA;
    }
    redde s;
}

Solidum*
solidum_duplicare (
    constans Solidum* s,
             Piscina* piscina)
{
    Solidum* exemplar;

    si (!s || !piscina)
    {
        redde NIHIL;
    }
    exemplar = solidum_creare(piscina, s->lata, s->alta, s->longa,
        s->gradus, s->origo);
    si (!exemplar)
    {
        redde NIHIL;
    }
    memcpy(exemplar->valores, s->valores, _puncta(s) * magnitudo(f32));
    redde exemplar;
}

f32
solidum_valor (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k)
{
    si (   !s || i < ZEPHYRUM || j < ZEPHYRUM || k < ZEPHYRUM
        || i >= s->lata || j >= s->alta || k >= s->longa)
    {
        redde SOLIDUM_EXTRA;
    }
    redde s->valores[_index(s, i, j, k)];
}

StereometriaVector
solidum_locus (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k)
{
    si (!s)
    {
        redde stereometria_vector(0.0f, 0.0f, 0.0f);
    }
    redde stereometria_vector(s->origo.x + (f32)i * s->gradus,
        s->origo.y + (f32)j * s->gradus,
        s->origo.z + (f32)k * s->gradus);
}

/* coordinata in cellas: index imus et pars, ad craticulam coacta */
interior s32
_cella (
    f32  locus,
    f32  origo,
    f32  gradus,
    s32  puncta,
    f32* pars)
{
    f32 t = (locus - origo) / gradus;
    s32 n;

    si (!(t > 0.0f))
    {
        *pars = 0.0f;
        redde ZEPHYRUM;
    }
    si (t >= (f32)(puncta - I))
    {
        *pars = 1.0f;
        redde puncta - II;
    }
    n      = (s32)t;
    *pars  = t - (f32)n;
    redde n;
}

f32
solidum_legere (
      constans Solidum* s,
    StereometriaVector  punctum)
{
    f32 pars_x;
    f32 pars_y;
    f32 pars_z;
    s32 i;
    s32 j;
    s32 k;
    f32 summa = 0.0f;
    s32 n;

    si (!s)
    {
        redde SOLIDUM_EXTRA;
    }
    i = _cella(punctum.x, s->origo.x, s->gradus, s->lata, &pars_x);
    j = _cella(punctum.y, s->origo.y, s->gradus, s->alta, &pars_y);
    k = _cella(punctum.z, s->origo.z, s->gradus, s->longa, &pars_z);
    per (n = ZEPHYRUM; n < VIII; n++)
    {
        s32 ultra_i = n & I;
        s32 ultra_j = (n >> I) & I;
        s32 ultra_k = (n >> II) & I;

        summa += s->valores[_index(s, i + ultra_i, j + ultra_j, k
            + ultra_k)]
            * (ultra_i ? pars_x : 1.0f
                - pars_x) * (ultra_j ? pars_y : 1.0f - pars_y)
            * (ultra_k ? pars_z : 1.0f - pars_z);
    }
    redde summa;
}

/* fines indicum circa centrum (radius non positivus: omnia) */
interior vacuum
_fines (
      constans Solidum* s,
    StereometriaVector  centrum,
                   f32  radius,
                   s32  primi[III],
                   s32  ultimi[III])
{
    f32 loci[III];
    f32 origines[III];
    s32 puncta[III];
    s32 a;

    loci[ZEPHYRUM]      = centrum.x;
    loci[I]             = centrum.y;
    loci[II]            = centrum.z;
    origines[ZEPHYRUM]  = s->origo.x;
    origines[I]         = s->origo.y;
    origines[II]        = s->origo.z;
    puncta[ZEPHYRUM]    = s->lata;
    puncta[I]           = s->alta;
    puncta[II]          = s->longa;
    per (a = ZEPHYRUM; a < III; a++)
    {
        primi[a]   = ZEPHYRUM;
        ultimi[a]  = puncta[a] - I;
        si (radius > 0.0f)
        {
            f32 infra = (loci[a] - radius - origines[a]) / s->gradus;
            f32 supra = (loci[a] + radius - origines[a]) / s->gradus;

            si (infra > (f32)ultimi[a])
            {
                primi[a] = ultimi[a] + I;
            }
            alioquin si (infra > 0.0f)
            {
                primi[a] = (s32)infra;
            }
            si (supra < 0.0f)
            {
                ultimi[a] = -I;
            }
            alioquin si (supra < (f32)ultimi[a])
            {
                ultimi[a] = (s32)supra + I;
            }
        }
    }
}

interior f32
_distantia (
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  p)
{
    f32 maxima = -SOLIDUM_EXTRA;
    i32 n;

    per (n = ZEPHYRUM; n < numerus; n++)
    {
        f32 d = stereometria_productum(plana[n].normalis, p)
            - plana[n].distantia;

        si (d > maxima)
        {
            maxima = d;
        }
    }
    redde maxima;
}

interior vacuum
_miscere (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
                 constans s32  primi[III],
                 constans s32  ultimi[III],
                          b32  demere,
                          f32  profundum)
{
    s32 i;
    s32 j;
    s32 k;

    per (k = primi[II]; k <= ultimi[II]; k++)
    {
        per (j = primi[I]; j <= ultimi[I]; j++)
        {
            per (i = primi[ZEPHYRUM]; i <= ultimi[ZEPHYRUM]; i++)
            {
                f32* v = &s->valores[_index(s, i, j, k)];
                f32  d = _distantia(plana, numerus,
                    solidum_locus(s, i, j, k));

                si (!demere)
                {
                    si (d < *v)
                    {
                        *v = d;
                    }
                    perge;
                }
                /* extra solidum ablatum manere: -d; sulcus: aut
                 * satis profunde sub superficie priore */
                d = -d;
                si (profundum > 0.0f && *v + profundum < d)
                {
                    d = *v + profundum;
                }
                si (d > *v)
                {
                    *v = d;
                }
            }
        }
    }
}

/* plana quorum producta per ordinem semel computantur */
#define PLANA_ORDINIS  XVI

/* unio in finibus datis. Arithmetica eadem ac _distantia in
 * solidum_locus (n.x * x + n.y * y + n.z * z - distantia, ordine
 * eodem), sed producta y et z semel per ordinem, sine vocatu per
 * punctum; unio minimum servat, ergo planum unum quod valorem
 * priorem attingit punctum iam excludit */
interior vacuum
_unire (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
                 constans s32  primi[III],
                 constans s32  ultimi[III])
{
    f32 secundum_y[PLANA_ORDINIS];
    f32 secundum_z[PLANA_ORDINIS];
    s32 i;
    s32 j;
    s32 k;
    i32 n;

    si (numerus > PLANA_ORDINIS)
    {
        _miscere(s, plana, numerus, primi, ultimi, FALSUM, 0.0f);
        redde;
    }
    per (k = primi[II]; k <= ultimi[II]; k++)
    {
        f32 z = s->origo.z + (f32)k * s->gradus;

        per (n = ZEPHYRUM; n < numerus; n++)
        {
            secundum_z[n] = plana[n].normalis.z * z;
        }
        per (j = primi[I]; j <= ultimi[I]; j++)
        {
            f32* v = &s->valores[_index(s, ZEPHYRUM, j, k)];
            f32  y = s->origo.y + (f32)j * s->gradus;

            per (n = ZEPHYRUM; n < numerus; n++)
            {
                secundum_y[n] = plana[n].normalis.y * y;
            }
            per (i = primi[ZEPHYRUM]; i <= ultimi[ZEPHYRUM]; i++)
            {
                f32 x       = s->origo.x + (f32)i * s->gradus;
                f32 prior   = v[i];
                f32 maxima  = -SOLIDUM_EXTRA;

                per (n = ZEPHYRUM; n < numerus; n++)
                {
                    f32 d = plana[n].normalis.x * x + secundum_y[n]
                        + secundum_z[n] - plana[n].distantia;

                    si (d >= prior)
                    {
                        frange;
                    }
                    si (d > maxima)
                    {
                        maxima = d;
                    }
                }
                si (n == numerus)
                {
                    v[i] = maxima;
                }
            }
        }
    }
}

vacuum
solidum_addere (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  centrum,
                          f32  radius)
{
    s32 primi[III];
    s32 ultimi[III];

    si (!s || !plana || numerus < I)
    {
        redde;
    }
    _fines(s, centrum, radius, primi, ultimi);
    _unire(s, plana, numerus, primi, ultimi);
}

vacuum
solidum_addere_in_capsa (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  imum,
           StereometriaVector  summum)
{
    f32 minima[III];
    f32 maxima[III];
    f32 origines[III];
    s32 puncta[III];
    s32 primi[III];
    s32 ultimi[III];
    s32 a;

    si (!s || !plana || numerus < I)
    {
        redde;
    }
    minima[ZEPHYRUM]    = imum.x;
    minima[I]           = imum.y;
    minima[II]          = imum.z;
    maxima[ZEPHYRUM]    = summum.x;
    maxima[I]           = summum.y;
    maxima[II]          = summum.z;
    origines[ZEPHYRUM]  = s->origo.x;
    origines[I]         = s->origo.y;
    origines[II]        = s->origo.z;
    puncta[ZEPHYRUM]    = s->lata;
    puncta[I]           = s->alta;
    puncta[II]          = s->longa;
    per (a = ZEPHYRUM; a < III; a++)
    {
        f64 infra = ceil((f64)(minima[a] - origines[a])
            / (f64)s->gradus);
        f64 supra = floor((f64)(maxima[a] - origines[a])
            / (f64)s->gradus);

        si (   !(infra <= supra) || supra < 0.0
            || infra > (f64)(puncta[a] - I))
        {
            redde;
        }
        primi[a]   = infra > 0.0 ? (s32)infra : ZEPHYRUM;
        ultimi[a]  = supra < (f64)(puncta[a] - I) ? (s32)supra
            : puncta[a] - I;
    }
    _unire(s, plana, numerus, primi, ultimi);
}

vacuum
solidum_demere (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  centrum,
                          f32  radius,
                          f32  profundum)
{
    s32 primi[III];
    s32 ultimi[III];

    si (!s || !plana || numerus < I)
    {
        redde;
    }
    _fines(s, centrum, radius, primi, ultimi);
    _miscere(s, plana, numerus, primi, ultimi, VERUM, profundum);
}

/* partes loci in CCLVI partes unitatis (strepitus fixus) */
#define SULCI_PARTES  256.0f

vacuum
solidum_sulcare (
               Solidum* s,
      constans Solidum* corpus,
    StereometriaVector  normalis,
                   f32  locus,
                   f32  latitudo,
                   f32  profundum,
                   f32  variatio,
                   f32  periodus,
                   i32  semen)
{
    s32 latus;
    s32 i;
    s32 j;
    s32 k;

    si (   !s || !(latitudo > 0.0f) || !(profundum > 0.0f)
        || !(periodus > 0.0f))
    {
        redde;
    }
    si (!corpus)
    {
        corpus = s;
    }
    si (   corpus->lata  != s->lata || corpus->alta != s->alta
        || corpus->longa != s->longa)
    {
        redde;
    }
    variatio = !(variatio > 0.0f) ? 0.0f
        : variatio > 1.0f ? 1.0f : variatio;
    latus = (s32)(periodus * SULCI_PARTES);
    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        per (j = ZEPHYRUM; j < s->alta; j++)
        {
            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                               f32* v = &s->valores[_index(s, i, j,
                                   k)];
                StereometriaVector p;
                               f32 altum = corpus->valores[_index(s,
                                   i, j, k)];
                               f32 a;
                               f32 pars;
                               f32 ora;
                               s32 cella[III];
                               s32 partes[III];

                /* extra solidum aut sub profundo: nihil */
                si (!(*v < 0.0f) || !(altum > -profundum))
                {
                    perge;
                }
                p = solidum_locus(s, i, j, k);
                a = stereometria_productum(normalis, p) - locus;
                a = a < 0.0f ? -a : a;
                si (a > latitudo)
                {
                    perge;
                }
                fixus_cellam((s32)(p.x * SULCI_PARTES), latus,
                    &cella[ZEPHYRUM], &partes[ZEPHYRUM]);
                fixus_cellam((s32)(p.y * SULCI_PARTES), latus,
                    &cella[I], &partes[I]);
                fixus_cellam((s32)(p.z * SULCI_PARTES), latus,
                    &cella[II], &partes[II]);
                pars = (f32)fixus_strepitus_spatii(cella, partes,
                    semen) / (f32)FIXUS_UNUM;
                /* dimidia latitudo hic, ad profundum coiens */
                ora = latitudo * 0.5f
                    * (1.0f + variatio * (2.0f * pars - 1.0f))
                    * (1.0f + altum / profundum);
                /* rima tertia parte cellae tenuior non inciditur:
                 * reticulum eam non caperet, sed puncta in plano
                 * ipso corpus secarent */
                si (ora < s->gradus * 0.35f)
                {
                    perge;
                }
                si (ora - a > *v)
                {
                    *v = ora - a;
                }
            }
        }
    }
}

/* media mobilis secundum axem unum, latitudine II * r + I, margine
 * repetito: ab 'ex' in 'ad' */
interior vacuum
_media_axis (
    constans Solidum* s,
        constans f32* ex,
                 f32* ad,
                 s32  axis,
                 s32  r)
{
               s32 puncta[III];
    memoriae_index passus[III];
               s32 u;
               s32 v;
               s32 t;
               s32 a    = axis;
               s32 b    = (axis + I) % III;
               s32 d    = (axis + II) % III;
               f32 lat  = (f32)(II * r + I);

    puncta[ZEPHYRUM]  = s->lata;
    puncta[I]         = s->alta;
    puncta[II]        = s->longa;
    passus[ZEPHYRUM]  = I;
    passus[I]         = (memoriae_index)s->lata;
    passus[II]        = (memoriae_index)s->lata
        * (memoriae_index)s->alta;
    per (u = ZEPHYRUM; u < puncta[b]; u++)
    {
        per (v = ZEPHYRUM; v < puncta[d]; v++)
        {
            memoriae_index basis = (memoriae_index)u * passus[b]
                + (memoriae_index)v * passus[d];
                       s32 ultimus  = puncta[a] - I;
                       f32 summa    = 0.0f;

            per (t = -r; t <= r; t++)
            {
                s32 q = t < ZEPHYRUM ? ZEPHYRUM
                    : t > ultimus ? ultimus : t;

                summa += ex[basis + (memoriae_index)q * passus[a]];
            }
            per (t = ZEPHYRUM; t <= ultimus; t++)
            {
                s32 exiens = t - r < ZEPHYRUM ? ZEPHYRUM : t - r;
                s32 intrat = t + r + I > ultimus ? ultimus
                    : t + r + I;

                ad[basis + (memoriae_index)t * passus[a]]
                    = summa / lat;
                summa += ex[basis + (memoriae_index)intrat
                    * passus[a]] - ex[basis + (memoriae_index)exiens
                    * passus[a]];
            }
        }
    }
}

/* pars solidi circa quodque punctum (media ter per quemque axem):
 * exitus in 'pars'; 'alter' locus laboris */
interior vacuum
_partem_computare (
    constans Solidum* s,
                 f32* pars,
                 f32* alter,
                 s32  r)
{
    memoriae_index n = _puncta(s);
    memoriae_index q;
               s32 axis;
               s32 iter;

    per (q = ZEPHYRUM; q < n; q++)
    {
        f32 p = 0.5f - s->valores[q] / s->gradus;

        pars[q] = p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p;
    }
    per (axis = ZEPHYRUM; axis < III; axis++)
    {
        /* tres mediae: bis ab uno in alterum et retro, tertia
         * iterum retro transcripta */
        per (iter = ZEPHYRUM; iter < III; iter++)
        {
            _media_axis(s, pars, alter, axis, r);
            memcpy(pars, alter, n * magnitudo(f32));
        }
    }
}

/* declivitas inversa mediae triplicis in superficie plana, in
 * cellis: 4 w^3 / (3 w^2 + 1) */
interior f32
_mensura_radii (
    s32 r)
{
    f32 w = (f32)(II * r + I);

    redde 4.0f * w * w * w / (3.0f * w * w + 1.0f);
}

b32
solidum_atterere (
    Solidum* s,
        f32  radius_imus,
        f32  radius_summus)
{
           Piscina* temporaria;
               f32* partes[II];
               f32* alter;
               s32  radii[II];
               s32  numerus;
    memoriae_index  n;
               s32  i;
               s32  j;
               s32  k;

    si (!s)
    {
        redde FALSUM;
    }
    radii[ZEPHYRUM] = radius_imus > 0.0f
        ? (s32)(radius_imus / s->gradus + 0.5f) : ZEPHYRUM;
    radii[I] = radius_summus > 0.0f
        ? (s32)(radius_summus / s->gradus + 0.5f) : ZEPHYRUM;
    si (radii[ZEPHYRUM] < I && radii[I] < I)
    {
        redde VERUM;
    }
    n = _puncta(s);
    temporaria = piscina_generare_dynamicum("solidum",
        PISCINA_TEMPORARIA);
    si (!temporaria)
    {
        redde FALSUM;
    }
    numerus  = radii[ZEPHYRUM] == radii[I] ? I : II;
    alter    = (f32*)piscina_allocare(temporaria, n * magnitudo(f32));
    partes[ZEPHYRUM] = (f32*)piscina_allocare(temporaria,
        n * magnitudo(f32));
    partes[I] = numerus == II ? (f32*)piscina_allocare(temporaria,
        n * magnitudo(f32)) : partes[ZEPHYRUM];
    si (!alter || !partes[ZEPHYRUM] || !partes[I])
    {
        piscina_destruere(temporaria);
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (radii[k] >= I)
        {
            _partem_computare(s, partes[k], alter, radii[k]);
        }
    }
    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        per (j = ZEPHYRUM; j < s->alta; j++)
        {
            f32 t = (f32)j / (f32)(s->alta - I);

            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                memoriae_index q       = _index(s, i, j, k);
                           f32 imus    = s->valores[q];
                           f32 summus  = s->valores[q];
                           f32 f;

                si (radii[ZEPHYRUM] >= I)
                {
                    imus = (0.5f - partes[ZEPHYRUM][q])
                        * _mensura_radii(radii[ZEPHYRUM])
                        * s->gradus;
                }
                si (radii[I] >= I)
                {
                    summus = (0.5f - partes[I][q])
                        * _mensura_radii(radii[I]) * s->gradus;
                }
                f = imus + (summus - imus) * t;
                si (f > s->valores[q])
                {
                    s->valores[q] = f;
                }
            }
        }
    }
    piscina_destruere(temporaria);
    redde VERUM;
}

/* semina: puncta interiora cum n . p <= distantia; normalis NIHIL:
 * ordines craticulae usque ad altitudinem 'distantia' */
interior s32
_purgare (
                        Solidum* s,
    constans StereometriaVector* normalis,
                            f32  distantia)
{
           Piscina* temporaria;
                i8* visa;
    memoriae_index* acervus;
    memoriae_index  passus[III];
    memoriae_index  n;
    memoriae_index  q;
    memoriae_index  summa    = ZEPHYRUM;
               s32  sublata  = ZEPHYRUM;
               s32  puncta[III];
               s32  limes;
               s32  i;
               s32  j;
               s32  k;

    si (!s)
    {
        redde -I;
    }
    n = _puncta(s);
    temporaria = piscina_generare_dynamicum("solidum_purgare",
        PISCINA_TEMPORARIA);
    si (!temporaria)
    {
        redde -I;
    }
    visa     = (i8*)piscina_allocare(temporaria, n);
    acervus  = (memoriae_index*)piscina_allocare(temporaria,
        n * magnitudo(memoriae_index));
    si (!visa || !acervus)
    {
        piscina_destruere(temporaria);
        redde -I;
    }
    memset(visa, ZEPHYRUM, n);
    puncta[ZEPHYRUM]  = s->lata;
    puncta[I]         = s->alta;
    puncta[II]        = s->longa;
    passus[ZEPHYRUM]  = I;
    passus[I]         = (memoriae_index)s->lata;
    passus[II]        = (memoriae_index)s->lata
        * (memoriae_index)s->alta;
    /* semina: puncta interiora ad altitudinem aut infra */
    limes = distantia < s->origo.y ? -I
        : (s32)((distantia - s->origo.y) / s->gradus);
    si (normalis || limes >= s->alta)
    {
        limes = s->alta - I;
    }
    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        per (j = ZEPHYRUM; j <= limes; j++)
        {
            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                q = _index(s, i, j, k);
                si (   s->valores[q] < 0.0f
                    && (!normalis || stereometria_productum(*normalis,
                        solidum_locus(s, i, j, k)) <= distantia))
                {
                    visa[q]           = I;
                    acervus[summa++]  = q;
                }
            }
        }
    }
    dum (summa > ZEPHYRUM)
    {
        s32 locus[III];
        s32 a;

        q                = acervus[--summa];
        locus[ZEPHYRUM]  = (s32)(q % passus[I]);
        locus[I]         = (s32)((q / passus[I])
            % (memoriae_index)s->alta);
        locus[II]        = (s32)(q / passus[II]);
        per (a = ZEPHYRUM; a < III; a++)
        {
            s32 d;

            per (d = -I; d <= I; d += II)
            {
                memoriae_index vicinum;

                si (   locus[a] + d < ZEPHYRUM
                    || locus[a] + d >= puncta[a])
                {
                    perge;
                }
                vicinum = d < ZEPHYRUM ? q - passus[a]
                    : q + passus[a];
                si (!visa[vicinum] && s->valores[vicinum] < 0.0f)
                {
                    visa[vicinum]     = I;
                    acervus[summa++]  = vicinum;
                }
            }
        }
    }
    per (q = ZEPHYRUM; q < n; q++)
    {
        si (s->valores[q] < 0.0f && !visa[q])
        {
            s->valores[q] = s->gradus * 0.5f;
            sublata++;
        }
    }
    piscina_destruere(temporaria);
    redde sublata;
}

s32
solidum_purgare (
    Solidum* s,
        f32  altitudo)
{
    redde _purgare(s, NIHIL, altitudo);
}

s32
solidum_purgare_ad_planum (
               Solidum* s,
    StereometriaVector  normalis,
                   f32  distantia)
{
    redde _purgare(s, &normalis, distantia);
}

b32
solidum_fulcrum (
      constans Solidum* s,
    StereometriaVector  directio,
                   f32* fulcrum)
{
    b32 inventum  = FALSUM;
    f32 maximum   = 0.0f;
    s32 i;
    s32 j;
    s32 k;

    si (!s || !fulcrum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        per (j = ZEPHYRUM; j < s->alta; j++)
        {
            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                f32 d;

                si (!(s->valores[_index(s, i, j, k)] < 0.0f))
                {
                    perge;
                }
                d = stereometria_productum(directio,
                    solidum_locus(s, i, j, k));
                si (!inventum || d > maximum)
                {
                    maximum   = d;
                    inventum  = VERUM;
                }
            }
        }
    }
    *fulcrum = maximum;
    redde inventum;
}

/* valor puncti, indicibus in craticulam coactis */
interior f32
_valor_coactus (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k)
{
    i = i < ZEPHYRUM ? ZEPHYRUM : (i >= s->lata ? s->lata - I : i);
    j = j < ZEPHYRUM ? ZEPHYRUM : (j >= s->alta ? s->alta - I : j);
    k = k < ZEPHYRUM ? ZEPHYRUM : (k >= s->longa ? s->longa - I : k);
    redde s->valores[_index(s, i, j, k)];
}

/* declivitas campi IN TRANSITU costae: punctum (i, j, k) et
 * vicinum eius secundum 'axis', pars t inter ea. Secundum costam
 * differentia punctorum ipsa est. Per axes transversos valores in
 * lineis parallelis (uno et duobus gradibus utrimque, parte t
 * interpolati) sumuntur, et differentia AB EO LATERE ubi campus
 * rectior est (differentia secunda minor): prope costam solidi
 * latus alterum iam planum vicinum sentit, et differentia media
 * normalem inter duo plana daret - costa tum rotunda fieret.
 * Lateribus paribus: media */
interior vacuum
_declivitas_transitus (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k,
                 s32  axis,
                 f64  t,
                 f64  g[III])
{
    constans f32* medius;
          longus  passus[III];
             b32  intra;
             s32  e[III];
             s32  transversus;

    e[ZEPHYRUM]  = axis == ZEPHYRUM ? I : ZEPHYRUM;
    e[I]         = axis == I ? I : ZEPHYRUM;
    e[II]        = axis == II ? I : ZEPHYRUM;
    /* via celer: omnia puncta intra craticulam sunt, ergo passus recti
     * sine coactione (eadem puncta, idem valores) */
    intra = i >= II && j >= II && k >= II && i + III < s->lata
        && j + III < s->alta && k + III < s->longa;
    medius            = s->valores + _index(s, i, j, k);
    passus[ZEPHYRUM]  = I;
    passus[I]         = (longus)s->lata;
    passus[II]        = (longus)s->lata * (longus)s->alta;
    g[axis] = (f64)_valor_coactus(s, i + e[ZEPHYRUM], j + e[I],
        k + e[II]) - (f64)_valor_coactus(s, i, j, k);
    per (transversus = ZEPHYRUM; transversus < III; transversus++)
    {
        f64 w[V];
        f64 flexus_ante;
        f64 flexus_post;
        f64 limen = (f64)s->gradus * 0.001;
        s32 n;

        si (transversus == axis)
        {
            perge;
        }
        per (n = ZEPHYRUM; n < V; n++)
        {
            s32 m = n - II;
            s32 ultra_i;
            s32 ultra_j;
            s32 ultra_k;
            f64 a;
            f64 b;

            si (intra)
            {
                constans f32* v = medius + m * passus[transversus];

                a     = (f64)v[ZEPHYRUM];
                b     = (f64)v[passus[axis]];
                w[n]  = a + t * (b - a);
                perge;
            }
            ultra_i = transversus == ZEPHYRUM ? m : ZEPHYRUM;
            ultra_j = transversus == I ? m : ZEPHYRUM;
            ultra_k = transversus == II ? m : ZEPHYRUM;
            a = (f64)_valor_coactus(s, i + ultra_i, j + ultra_j,
                k + ultra_k);
            b = (f64)_valor_coactus(s, i + ultra_i + e[ZEPHYRUM],
                j + ultra_j + e[I], k + ultra_k + e[II]);
            w[n] = a + t * (b - a);
        }
        flexus_ante = w[IV] - 2.0 * w[III] + w[II];
        flexus_post = w[ZEPHYRUM] - 2.0 * w[I] + w[II];
        flexus_ante = flexus_ante < 0.0 ? -flexus_ante : flexus_ante;
        flexus_post = flexus_post < 0.0 ? -flexus_post : flexus_post;
        si (flexus_ante + limen < flexus_post)
        {
            g[transversus] = w[III] - w[II];
        }
        alioquin si (flexus_post + limen < flexus_ante)
        {
            g[transversus] = w[II] - w[I];
        }
        alioquin
        {
            g[transversus] = 0.5 * (w[III] - w[I]);
        }
    }
}

/* determinans matricis III x III */
interior f64
_determinans (
    f64 m[III][III])
{
    redde m[ZEPHYRUM][ZEPHYRUM] * (m[I][I] * m[II][II]
            - m[I][II] * m[II][I])
        - m[ZEPHYRUM][I] * (m[I][ZEPHYRUM] * m[II][II]
            - m[I][II] * m[II][ZEPHYRUM])
        + m[ZEPHYRUM][II] * (m[I][ZEPHYRUM] * m[II][I]
            - m[I][I] * m[II][ZEPHYRUM]);
}

/* vertex cellae (i, j, k); FALSUM si cella superficiem non tenet.
 * acies 0: medium transituum in costis cellae ('surface nets').
 * acies > 0: punctum quod planis per transitus ductis (normalis =
 * declivitas campi ibi) optime congruit, leniter ad medium
 * tractum et in cellam coactum ('dual contouring'): in costa et
 * angulo solidi vertex IN ACIE sedet; 'acies' inter medium (0) et
 * id punctum (1) miscet */
/* normalis superficiei in transitu costae, semel pro quattuor cellis
 * quae costam tangunt computata. status: 0 costa signum non mutat,
 * I normalis valida, II declivitas nulla */
nomen structura {
    f64 normalis[III];
    s32 status;
} NormalisCostae;

/* normalis unitaria in transitu costae a puncto (i, j, k) secundum
 * axem. FALSUM: declivitas nulla */
interior b32
_normalis_transitus (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k,
                 s32  axis,
                 f64  t,
                 f64  normalis[III])
{
    f64 longitudo = 0.0;
    s32 r;

    _declivitas_transitus(s, i, j, k, axis, t, normalis);
    per (r = ZEPHYRUM; r < III; r++)
    {
        longitudo += normalis[r] * normalis[r];
    }
    si (!(longitudo > 1.0e-18))
    {
        redde FALSUM;
    }
    longitudo = sqrt(longitudo);
    per (r = ZEPHYRUM; r < III; r++)
    {
        normalis[r] /= longitudo;
    }
    redde VERUM;
}

interior b32
_vertex_cellae (
      constans Solidum* s,
                   s32  i,
                   s32  j,
                   s32  k,
                   f32  acies,
          constans s32* cellae,
 constans NormalisCostae* costae,
    StereometriaVector* vertex)
{

    hic_manens constans s32 COSTAE[XII][II] = {
        { 0, 1 }, { 2, 3 }, { 4, 5 }, { 6, 7 },
        { 0, 2 }, { 1, 3 }, { 4, 6 }, { 5, 7 },
        { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 }
    };
    f32 v[VIII];
    f64 matrix[III][III];
    f64 dextrum[III];
    f64 solutio[III];
    f64 normales[XII][III];
    s32 normalium  = ZEPHYRUM;
    b32 adversae   = FALSUM;
    f64 d;
    s32 r;
    s32 q;
    f32 x          = 0.0f;
    f32 y          = 0.0f;
    f32 z          = 0.0f;
    s32 intus      = ZEPHYRUM;
    s32 transitus  = ZEPHYRUM;
    s32 n;

    per (n = ZEPHYRUM; n < VIII; n++)
    {
        v[n] = s->valores[_index(s, i + (n & I), j + ((n >> I) & I),
            k + ((n >> II) & I))];
        si (v[n] < 0.0f)
        {
            intus++;
        }
    }
    si (intus == ZEPHYRUM || intus == VIII)
    {
        redde FALSUM;
    }
    si (acies > 0.0f)
    {
        per (r = ZEPHYRUM; r < III; r++)
        {
            dextrum[r] = 0.0;
            per (q = ZEPHYRUM; q < III; q++)
            {
                matrix[r][q] = 0.0;
            }
        }
    }
    per (n = ZEPHYRUM; n < XII; n++)
    {
        s32 a = COSTAE[n][ZEPHYRUM];
        s32 b = COSTAE[n][I];
        f32 t;

        si ((v[a] < 0.0f) == (v[b] < 0.0f))
        {
            perge;
        }
        t = v[a] / (v[a] - v[b]);
        si (acies > 0.0f)
        {
                                f64  locus[III];
            constans NormalisCostae* nota = NIHIL;
                                f64  normalis[III];
                                f64  productum  = 0.0;
                                s32  basis_i    = i + (a & I);
                                s32  basis_j    = j + ((a >> I) & I);
                                s32  basis_k    = k + ((a >> II) & I);
                                b32  valida;

            locus[ZEPHYRUM] = (f64)(a & I)
                + (f64)t * (f64)((b & I) - (a & I));
            locus[I] = (f64)((a >> I) & I)
                + (f64)t * (f64)(((b >> I) & I) - ((a >> I) & I));
            locus[II] = (f64)((a >> II) & I)
                + (f64)t * (f64)(((b >> II) & I) - ((a >> II) & I));
            /* costae a puncto minore ad maius eunt: axis n / IV */
            /* cella cuius angulus imus basis costae est normalem
             * servat (si in craticula cellarum est) */
            si (   costae && basis_i < s->lata - I
                && basis_j < s->alta - I && basis_k < s->longa - I)
            {
                s32 m = cellae[((memoriae_index)basis_k
                    * (memoriae_index)(s->alta - I)
                    + (memoriae_index)basis_j)
                    * (memoriae_index)(s->lata - I)
                    + (memoriae_index)basis_i];

                si (   m                               >= ZEPHYRUM
                    && costae[m * III + n / IV].status != ZEPHYRUM)
                {
                    nota = &costae[m * III + n / IV];
                }
            }
            si (nota)
            {
                normalis[ZEPHYRUM]  = nota->normalis[ZEPHYRUM];
                normalis[I]         = nota->normalis[I];
                normalis[II]        = nota->normalis[II];
                valida              = nota->status == I;
            }
            alioquin
            {
                valida = _normalis_transitus(s, basis_i, basis_j,
                    basis_k, n / IV, (f64)t, normalis);
            }
            si (valida)
            {
                per (r = ZEPHYRUM; r < III; r++)
                {
                    productum += normalis[r] * locus[r];
                }
                /* duae facies ADVERSAE in cella una (rima cella
                 * tenuior, lamina): cella rem non capit, plana
                 * eius dentes darent - medium manet */
                per (q = ZEPHYRUM; q < normalium; q++)
                {
                    si (normalis[ZEPHYRUM] * normales[q][ZEPHYRUM]
                        + normalis[I] * normales[q][I]
                        + normalis[II] * normales[q][II] < ADVERSA)
                    {
                        adversae = VERUM;
                    }
                }
                normales[normalium][ZEPHYRUM]  = normalis[ZEPHYRUM];
                normales[normalium][I]         = normalis[I];
                normales[normalium][II]        = normalis[II];
                normalium++;
                per (r = ZEPHYRUM; r < III; r++)
                {
                    dextrum[r] += normalis[r] * productum;
                    per (q = ZEPHYRUM; q < III; q++)
                    {
                        matrix[r][q] += normalis[r] * normalis[q];
                    }
                }
            }
        }
        x += (f32)(a & I) + t * (f32)((b & I) - (a & I));
        y += (f32)((a >> I) & I)
            + t * (f32)(((b >> I) & I) - ((a >> I) & I));
        z += (f32)((a >> II) & I)
            + t * (f32)(((b >> II) & I) - ((a >> II) & I));
        transitus++;
    }
    x /= (f32)transitus;
    y /= (f32)transitus;
    z /= (f32)transitus;
    si (acies > 0.0f)
    {
        /* (A'A + tractus) p = A'b + tractus * medium */
        f64 medium[III];
        f64 m[III][III];

        medium[ZEPHYRUM]  = (f64)x;
        medium[I]         = (f64)y;
        medium[II]        = (f64)z;
        per (r = ZEPHYRUM; r < III; r++)
        {
            matrix[r][r]  += TRACTUS_MEDII;
            dextrum[r]    += TRACTUS_MEDII * medium[r];
        }
        d = _determinans(matrix);
        si (d > 1.0e-12 || d < -1.0e-12)
        {
            b32 intra = !adversae;

            per (q = ZEPHYRUM; q < III; q++)
            {
                s32 u;

                per (r = ZEPHYRUM; r < III; r++)
                {
                    per (u = ZEPHYRUM; u < III; u++)
                    {
                        m[r][u] = u == q ? dextrum[r] : matrix[r][u];
                    }
                }
                solutio[q] = _determinans(m) / d;
                /* solutio extra cellam: plana ibi sibi non constant
                 * (rima tenuis, declivitas incerta) - medium manet,
                 * ne spinae fiant */
                si (   solutio[q] < -LICENTIA
                    || solutio[q] > 1.0 + LICENTIA)
                {
                    intra = FALSUM;
                }
                solutio[q] = solutio[q] < 0.0 ? 0.0
                    : (solutio[q] > 1.0 ? 1.0 : solutio[q]);
            }
            si (intra)
            {
                x += acies * ((f32)solutio[ZEPHYRUM] - x);
                y += acies * ((f32)solutio[I] - y);
                z += acies * ((f32)solutio[II] - z);
            }
        }
    }
    vertex->x = s->origo.x + ((f32)i + x) * s->gradus;
    vertex->y = s->origo.y + ((f32)j + y) * s->gradus;
    vertex->z = s->origo.z + ((f32)k + z) * s->gradus;
    redde VERUM;
}

/* costa a puncto p secundum axem: si signum mutat et quattuor
 * cellae circa eam sunt, duo triangula. Redde: triangula addita
 * (0 aut II); 'anguli' NIHIL: numerat solum */
interior i32
_costam_claudere (
      constans Solidum* s,
          constans s32* cellae,
    StereometriaVector* vertices,
                   s32  p[III],
                   s32  axis,
    StereometriaVector* anguli)
{
    s32 puncta[III];
    s32 b = (axis + I) % III;
    s32 d = (axis + II) % III;
    s32 q[III];
    s32 circa[IV];
    f32 hic;
    f32 ultra;
    s32 n;

    puncta[ZEPHYRUM]  = s->lata;
    puncta[I]         = s->alta;
    puncta[II]        = s->longa;
    si (   p[axis] + I >= puncta[axis] || p[b] < I || p[d] < I
        || p[b] + I    >= puncta[b] || p[d] + I >= puncta[d])
    {
        redde ZEPHYRUM;
    }
    q[ZEPHYRUM]  = p[ZEPHYRUM];
    q[I]         = p[I];
    q[II]        = p[II];
    hic          = s->valores[_index(s, q[ZEPHYRUM], q[I], q[II])];
    q[axis]++;
    ultra        = s->valores[_index(s, q[ZEPHYRUM], q[I], q[II])];
    si ((hic < 0.0f) == (ultra < 0.0f))
    {
        redde ZEPHYRUM;
    }
    si (!anguli)
    {
        redde II;
    }
    /* cellae circa costam, ordine quo normalis secundum axem
     * positivum spectat: (b-, d-), (b+, d-), (b+, d+), (b-, d+) */
    per (n = ZEPHYRUM; n < IV; n++)
    {
        q[axis]  = p[axis];
        q[b]     = p[b] - ((n == I || n == II) ? ZEPHYRUM : I);
        q[d]     = p[d] - (n >= II ? ZEPHYRUM : I);
        circa[n] = cellae[((memoriae_index)q[II]
            * (memoriae_index)(s->alta - I) + (memoriae_index)q[I])
            * (memoriae_index)(s->lata - I)
            + (memoriae_index)q[ZEPHYRUM]];
        si (circa[n] < ZEPHYRUM)
        {
            redde ZEPHYRUM;
        }
    }
    si (hic < 0.0f)
    {
        anguli[ZEPHYRUM]  = vertices[circa[ZEPHYRUM]];
        anguli[I]         = vertices[circa[I]];
        anguli[II]        = vertices[circa[II]];
        anguli[III]       = vertices[circa[ZEPHYRUM]];
        anguli[IV]        = vertices[circa[II]];
        anguli[V]         = vertices[circa[III]];
    }
    alioquin
    {
        anguli[ZEPHYRUM]  = vertices[circa[ZEPHYRUM]];
        anguli[I]         = vertices[circa[II]];
        anguli[II]        = vertices[circa[I]];
        anguli[III]       = vertices[circa[ZEPHYRUM]];
        anguli[IV]        = vertices[circa[III]];
        anguli[V]         = vertices[circa[II]];
    }
    redde II;
}

b32
solidum_reticulum (
       constans Solidum*  s,
                Piscina*  piscina,
     StereometriaVector** anguli,
                    i32*  triangula)
{
    redde solidum_reticulum_acutum(s, piscina, 0.0f, anguli,
        triangula);
}

/* cella (i, j, k) superficiem secat: anguli eius non omnes eiusdem
 * signi. Idem iudicium ac _vertex_cellae, sine verticis computatione */
interior b32
_cella_mixta (
      constans f32* v,
    memoriae_index  ordo,
    memoriae_index  stratum)
{
    b32 intus = v[ZEPHYRUM] < 0.0f;

    redde (v[I] < 0.0f) != intus
        || (v[ordo] < 0.0f) != intus
        || (v[ordo + I] < 0.0f) != intus
        || (v[stratum] < 0.0f) != intus
        || (v[stratum + I] < 0.0f) != intus
        || (v[stratum + ordo] < 0.0f) != intus
        || (v[stratum + ordo + I] < 0.0f) != intus;
}

b32
solidum_reticulum_acutum (
       constans Solidum*  s,
                Piscina*  piscina,
                    f32   acies,
     StereometriaVector** anguli,
                    i32*  triangula)
{
               Piscina* temporaria;
                   s32* cellae;
                   s32* loci      = NIHIL;
        NormalisCostae* costae    = NIHIL;
    StereometriaVector* vertices  = NIHIL;
    StereometriaVector* exitus    = NIHIL;
        memoriae_index  n;
        memoriae_index  q;
        memoriae_index  ordo;
        memoriae_index  stratum;
                   s32  verticum  = ZEPHYRUM;
                   i32  numerus   = ZEPHYRUM;
                   i32  scripta   = ZEPHYRUM;
                   s32  transitus;
                   s32  p[III];
                   s32  axis;
                   s32  m;

    si (!s || !piscina || !anguli || !triangula)
    {
        redde FALSUM;
    }
    acies = !(acies > 0.0f) ? 0.0f : (acies > 1.0f ? 1.0f : acies);
    *anguli = NIHIL;
    *triangula = ZEPHYRUM;
    n = (memoriae_index)(s->lata - I) * (memoriae_index)(s->alta - I)
        * (memoriae_index)(s->longa - I);
    ordo     = (memoriae_index)s->lata;
    stratum  = (memoriae_index)s->lata * (memoriae_index)s->alta;
    temporaria = piscina_generare_dynamicum("solidum_reticulum",
        PISCINA_TEMPORARIA);
    si (!temporaria)
    {
        redde FALSUM;
    }
    cellae = (s32*)piscina_allocare(temporaria, n * magnitudo(s32));
    si (!cellae)
    {
        piscina_destruere(temporaria);
        redde FALSUM;
    }
    /* transitus primus: cellae superficiei signo solo numerantur
     * (pleraeque cellae totae intus aut totae extra sunt) */
    q = ZEPHYRUM;
    per (p[II] = ZEPHYRUM; p[II] < s->longa - I; p[II]++)
    {
        per (p[I] = ZEPHYRUM; p[I] < s->alta - I; p[I]++)
        {
            constans f32* v = s->valores + _index(s, ZEPHYRUM, p[I],
                p[II]);

            per (p[ZEPHYRUM] = ZEPHYRUM; p[ZEPHYRUM] < s->lata - I;
                p[ZEPHYRUM]++)
            {
                cellae[q++] = _cella_mixta(v + p[ZEPHYRUM], ordo,
                    stratum) ? verticum++ : -I;
            }
        }
    }
    si (verticum == ZEPHYRUM)
    {
        piscina_destruere(temporaria);
        redde VERUM;
    }
    vertices = (StereometriaVector*)piscina_allocare(temporaria,
        (memoriae_index)verticum * magnitudo(StereometriaVector));
    loci = (s32*)piscina_allocare(temporaria,
        (memoriae_index)verticum * III * magnitudo(s32));
    si (acies > 0.0f)
    {
        costae = (NormalisCostae*)piscina_allocare(temporaria,
            (memoriae_index)verticum * III * magnitudo(NormalisCostae));
    }
    si (!vertices || !loci || (acies > 0.0f && !costae))
    {
        piscina_destruere(temporaria);
        redde FALSUM;
    }
    /* transitus alter: loci cellarum superficiei */
    q = ZEPHYRUM;
    per (p[II] = ZEPHYRUM; p[II] < s->longa - I; p[II]++)
    {
        per (p[I] = ZEPHYRUM; p[I] < s->alta - I; p[I]++)
        {
            per (p[ZEPHYRUM] = ZEPHYRUM; p[ZEPHYRUM] < s->lata - I;
                p[ZEPHYRUM]++)
            {
                m = cellae[q++];
                si (m < ZEPHYRUM)
                {
                    perge;
                }
                loci[m * III]       = p[ZEPHYRUM];
                loci[m * III + I]   = p[I];
                loci[m * III + II]  = p[II];
            }
        }
    }
    /* normales transituum: quaeque costa a quattuor cellis tangitur,
     * sed normalis eius SEMEL computatur - a cella cuius angulus imus
     * basis costae est */
    per (m = ZEPHYRUM; costae && m < verticum; m++)
    {
        constans f32* v = s->valores + _index(s, loci[m * III],
            loci[m * III + I], loci[m * III + II]);

        per (axis = ZEPHYRUM; axis < III; axis++)
        {
            NormalisCostae* nota  = &costae[m * III + axis];
                       f32  hic   = v[ZEPHYRUM];
                       f32  ultra  = v[axis == ZEPHYRUM ? I
                           : (axis == I ? ordo : stratum)];

            nota->status = ZEPHYRUM;
            si ((hic < 0.0f) == (ultra < 0.0f))
            {
                perge;
            }
            nota->status = _normalis_transitus(s, loci[m * III],
                loci[m * III + I], loci[m * III + II], axis,
                (f64)(hic / (hic - ultra)), nota->normalis) ? I : II;
        }
    }
    /* vertex cuiusque cellae superficiei, semel */
    per (m = ZEPHYRUM; m < verticum; m++)
    {
        (vacuum)_vertex_cellae(s, loci[m * III], loci[m * III + I],
            loci[m * III + II], acies, cellae, costae, &vertices[m]);
    }
    /* costae: quaeque costa signum mutans a puncto p cellam p inter
     * quattuor suas habet, ergo cellae superficiei solae spectantur
     * (ordine eodem ac craticula tota). Primum numerantur, deinde
     * scribuntur */
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        si (transitus == I)
        {
            si (numerus == ZEPHYRUM)
            {
                frange;
            }
            exitus = (StereometriaVector*)piscina_allocare(piscina,
                (memoriae_index)numerus * III
                * magnitudo(StereometriaVector));
            si (!exitus)
            {
                piscina_destruere(temporaria);
                redde FALSUM;
            }
        }
        per (m = ZEPHYRUM; m < verticum; m++)
        {
            p[ZEPHYRUM]  = loci[m * III];
            p[I]         = loci[m * III + I];
            p[II]        = loci[m * III + II];
            per (axis = ZEPHYRUM; axis < III; axis++)
            {
                si (transitus == ZEPHYRUM)
                {
                    numerus += _costam_claudere(s, cellae, vertices,
                        p, axis, NIHIL);
                }
                alioquin
                {
                    scripta += _costam_claudere(s, cellae, vertices,
                        p, axis, &exitus[scripta * III]);
                }
            }
        }
    }
    piscina_destruere(temporaria);
    *anguli     = exitus;
    *triangula  = scripta;
    redde VERUM;
}
