/* solidum.c - vide solidum.h */
#include "solidum.h"
#include <string.h>

#define PISCINA_TEMPORARIA  ((memoriae_index)IV * MXXIV * MXXIV)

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
           StereometriaVector  centrum,
                          f32  radius,
                          b32  demere,
                          f32  profundum)
{
    s32 primi[III];
    s32 ultimi[III];
    s32 i;
    s32 j;
    s32 k;

    si (!s || !plana || numerus < I)
    {
        redde;
    }
    _fines(s, centrum, radius, primi, ultimi);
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

vacuum
solidum_addere (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  centrum,
                          f32  radius)
{
    _miscere(s, plana, numerus, centrum, radius, FALSUM, 0.0f);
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
    _miscere(s, plana, numerus, centrum, radius, VERUM, profundum);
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

s32
solidum_purgare (
    Solidum* s,
        f32  altitudo)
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
    limes = altitudo < s->origo.y ? -I
        : (s32)((altitudo - s->origo.y) / s->gradus);
    si (limes >= s->alta)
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
                si (s->valores[q] < 0.0f)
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

/* vertex cellae (i, j, k): medium transituum in costis eius; FALSUM
 * si cella superficiem non tenet */
interior b32
_vertex_cellae (
      constans Solidum* s,
                   s32  i,
                   s32  j,
                   s32  k,
    StereometriaVector* vertex)
{
    hic_manens constans s32 COSTAE[XII][II] = {
        { 0, 1 }, { 2, 3 }, { 4, 5 }, { 6, 7 },
        { 0, 2 }, { 1, 3 }, { 4, 6 }, { 5, 7 },
        { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 }
    };
    f32 v[VIII];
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
        x += (f32)(a & I) + t * (f32)((b & I) - (a & I));
        y += (f32)((a >> I) & I)
            + t * (f32)(((b >> I) & I) - ((a >> I) & I));
        z += (f32)((a >> II) & I)
            + t * (f32)(((b >> II) & I) - ((a >> II) & I));
        transitus++;
    }
    vertex->x = s->origo.x + ((f32)i + x / (f32)transitus) * s->gradus;
    vertex->y = s->origo.y + ((f32)j + y / (f32)transitus) * s->gradus;
    vertex->z = s->origo.z + ((f32)k + z / (f32)transitus) * s->gradus;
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
               Piscina* temporaria;
                   s32* cellae;
    StereometriaVector* vertices  = NIHIL;
    StereometriaVector* exitus    = NIHIL;
        memoriae_index  n;
        memoriae_index  q;
                   s32  verticum  = ZEPHYRUM;
                   i32  numerus   = ZEPHYRUM;
                   i32  scripta   = ZEPHYRUM;
                   s32  transitus;
                   s32  p[III];
                   s32  axis;

    si (!s || !piscina || !anguli || !triangula)
    {
        redde FALSUM;
    }
    *anguli     = NIHIL;
    *triangula  = ZEPHYRUM;
    n = (memoriae_index)(s->lata - I) * (memoriae_index)(s->alta - I)
        * (memoriae_index)(s->longa - I);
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
    /* transitus primus: cellae superficiei numerantur; alter:
     * vertices scribuntur */
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        StereometriaVector vertex;

        si (transitus == I)
        {
            si (verticum == ZEPHYRUM)
            {
                piscina_destruere(temporaria);
                redde VERUM;
            }
            vertices = (StereometriaVector*)piscina_allocare(
                temporaria, (memoriae_index)verticum
                * magnitudo(StereometriaVector));
            si (!vertices)
            {
                piscina_destruere(temporaria);
                redde FALSUM;
            }
            verticum = ZEPHYRUM;
        }
        q = ZEPHYRUM;
        per (p[II] = ZEPHYRUM; p[II] < s->longa - I; p[II]++)
        {
            per (p[I] = ZEPHYRUM; p[I] < s->alta - I; p[I]++)
            {
                per (p[ZEPHYRUM] = ZEPHYRUM;
                    p[ZEPHYRUM] < s->lata - I; p[ZEPHYRUM]++)
                {
                    cellae[q] = -I;
                    si (_vertex_cellae(s, p[ZEPHYRUM], p[I], p[II],
                        &vertex))
                    {
                        si (transitus == I)
                        {
                            vertices[verticum] = vertex;
                        }
                        cellae[q] = verticum++;
                    }
                    q++;
                }
            }
        }
    }
    /* costae: primum numerantur, deinde scribuntur */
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
        per (p[II] = ZEPHYRUM; p[II] < s->longa; p[II]++)
        {
            per (p[I] = ZEPHYRUM; p[I] < s->alta; p[I]++)
            {
                per (p[ZEPHYRUM] = ZEPHYRUM; p[ZEPHYRUM] < s->lata;
                    p[ZEPHYRUM]++)
                {
                    per (axis = ZEPHYRUM; axis < III; axis++)
                    {
                        si (transitus == ZEPHYRUM)
                        {
                            numerus += _costam_claudere(s, cellae,
                                vertices, p, axis, NIHIL);
                        }
                        alioquin
                        {
                            scripta += _costam_claudere(s, cellae,
                                vertices, p, axis,
                                &exitus[scripta * III]);
                        }
                    }
                }
            }
        }
    }
    piscina_destruere(temporaria);
    *anguli     = exitus;
    *triangula  = scripta;
    redde VERUM;
}
