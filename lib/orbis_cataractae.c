/* orbis_cataractae.c - vide orbis_cataractae.h */
#include "orbis_cataractae.h"
#include <math.h>
#include <string.h>

/* a loco dato, unitates: flumen quaeritur; et pars eius */
#define LOCUS_REMOTUS     24.0f
#define PARS_ULTRA        8.0f
#define PARS_LONGISSIMA   90.0f

#define DIMIDIUM_MINIMUM  2.0f
#define DEVIATIO_MAXIMA   3.5f
#define CASUS_MINIMUS     8.0f     /* summa lapsuum */
#define PLANITIES_FINIUM  4.0f     /* aqua plana ante primum labrum et
                                    * post ultimum pedem */
#define PUNCTA_MAXIMA     XXXII

/* solum ante labrum iam descendit: reticulum terrae latum est */
#define SOLUM_ANTE        1.6f
#define ORA_LONGA         3.0f
/* solum pictum craticula rara est: si statim a ripa surgeret, dentes
 * eius per petram ripae exstarent */
#define ORA_PLENA         1.0f
#define ORA_LATA          3.0f

interior f32
_mundi (
    s32 v)
{
    redde (f32)v / (f32)ORBIS_FLUMINIS_UNITAS;
}

interior f32
_unitates (
    s32 v)
{
    redde (f32)v / (f32)FIXUS_UNUM;
}

interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

vacuum
orbis_cataractae_axes (
    constans OrbisCataracta* c,
                        f32  x,
                        f32  z,
                        f32* secundum,
                        f32* latus)
{
    f32 d_x = x - c->x;
    f32 d_z = z - c->z;

    *secundum  = d_x * c->cursus_x + d_z * c->cursus_z;
    *latus     = d_z * c->cursus_x - d_x * c->cursus_z;
}

/* puncta p[0 .. n - I] ut cataracta. Redde: summa lapsuum, 0 si haec
 * pars petram non fert */
interior f32
_partem_probare (
    constans OrbisFluminisPunctum* p,
                              s32  n,
                   OrbisCataracta* c)
{
    f32 summa    = 0.0f;
    f32 prior    = 0.0f;
    f32 primum   = -1.0f;
    f32 ultimum  = 0.0f;
    f32 d_x      = _mundi(p[n - I].x) - _mundi(p[ZEPHYRUM].x);
    f32 d_z      = _mundi(p[n - I].z) - _mundi(p[ZEPHYRUM].z);
    s32 k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->longa = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    si (c->longa < 1.0f || c->longa > PARS_LONGISSIMA)
    {
        redde 0.0f;
    }
    c->puncta    = p;
    c->numerus   = n;
    c->x         = _mundi(p[ZEPHYRUM].x);
    c->z         = _mundi(p[ZEPHYRUM].z);
    c->cursus_x  = d_x / c->longa;
    c->cursus_z  = d_z / c->longa;
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 semi = _unitates(p[k].latitudo) * 0.5f;
        f32 w;
        f32 l;

        orbis_cataractae_axes(c, _mundi(p[k].x), _mundi(p[k].z), &w,
            &l);
        si (   semi < DIMIDIUM_MINIMUM
            || l > DEVIATIO_MAXIMA || l < -DEVIATIO_MAXIMA
            || (k > ZEPHYRUM && w < prior + 0.1f))
        {
            redde 0.0f;
        }
        si (k > ZEPHYRUM && p[k - I].lapsus > ZEPHYRUM)
        {
            ultimum = w;
        }
        si (p[k].lapsus > ZEPHYRUM && k + I < n)
        {
            f32 altus = _unitates(p[k].lapsus);

            si (altus > ORBIS_CATARACTAE_LAPSUS)
            {
                redde 0.0f;
            }
            summa   += altus;
            primum  = primum < 0.0f ? w : primum;
            c->lapsuum++;
        }
        c->dimidium  = semi > c->dimidium ? semi : c->dimidium;
        prior        = w;
    }
    redde c->lapsuum >= II && summa >= CASUS_MINIMUS
        && primum >= PLANITIES_FINIUM
        && c->longa - ultimum >= PLANITIES_FINIUM ? summa : 0.0f;
}

/* pars optima fluminis circa locum */
interior b32
_locum_probare (
        constans OrbisFlumina* f,
    constans OrbisInsulaLocus* l,
               OrbisCataracta* exitus)
{
    f32 proximum  = LOCUS_REMOTUS * LOCUS_REMOTUS;
    f32 semi      = l->longitudo * 0.5f + PARS_ULTRA;
    f32 optima    = 0.0f;
    s32 cursus    = -I;
    s32 c;
    s32 i;
    s32 j;

    per (c = ZEPHYRUM; c < f->cursuum; c++)
    {
        per (i = ZEPHYRUM; i < f->cursus[c].numerus; i++)
        {
            constans OrbisFluminisPunctum* p =
                &f->puncta[f->cursus[c].primum + i];
            f32 d_x = _mundi(p->x) - l->x;
            f32 d_z = _mundi(p->z) - l->z;

            si (d_x * d_x + d_z * d_z < proximum)
            {
                proximum  = d_x * d_x + d_z * d_z;
                cursus    = c;
            }
        }
    }
    si (cursus < ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < f->cursus[cursus].numerus - I; i++)
    {
        constans OrbisFluminisPunctum* p =
            &f->puncta[f->cursus[cursus].primum + i];

        per (j = i; j < f->cursus[cursus].numerus
            && j < i + PUNCTA_MAXIMA; j++)
        {
            constans OrbisFluminisPunctum* q =
                &f->puncta[f->cursus[cursus].primum + j];
                       f32 d_x = _mundi(q->x) - l->x;
                       f32 d_z = _mundi(q->z) - l->z;
            OrbisCataracta nova;
                       f32 summa;

            si (d_x * d_x + d_z * d_z > semi * semi)
            {
                frange;
            }
            si (j == i)
            {
                perge;
            }
            summa = _partem_probare(p, j - i + I, &nova);
            /* pari casu pars brevior: ora plana non prodest */
            si (summa > optima)
            {
                optima   = summa;
                *exitus  = nova;
            }
        }
    }
    exitus->semen = l->semen;
    redde optima > 0.0f;
}

OrbisCataractae*
orbis_cataractas_eligere (
                      Piscina* piscina,
        constans OrbisFlumina* flumina,
    constans OrbisInsulaLocus* loca,
                          s32  locorum)
{
    OrbisCataractae* c;
                s32  k;

    si (!piscina || !flumina || (!loca && locorum > ZEPHYRUM))
    {
        redde NIHIL;
    }
    c = (OrbisCataractae*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisCataractae), VIII);
    si (!c)
    {
        redde NIHIL;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    per (k = ZEPHYRUM; k < locorum
        && c->numerus < ORBIS_CATARACTAE_MAXIMAE; k++)
    {
        si (   loca[k].genus == ORBIS_LOCUS_CATARACTA
            && _locum_probare(flumina, &loca[k],
                &c->cataractae[c->numerus]))
        {
            c->numerus++;
        }
    }
    redde c;
}

/* libra aquae in via w */
interior f32
_libra (
    constans OrbisCataracta* c,
                        f32  w)
{
    f32 prior  = 0.0f;
    f32 y      = _unitates(c->puncta[ZEPHYRUM].libra);
    s32 k;

    per (k = I; k < c->numerus; k++)
    {
        f32 altera = _unitates(c->puncta[k].libra);
        f32 via;
        f32 latus;

        orbis_cataractae_axes(c, _mundi(c->puncta[k].x),
            _mundi(c->puncta[k].z), &via, &latus);
        si (w < via)
        {
            redde w <= prior ? y : y + (altera - y) * (w - prior)
                / (via - prior);
        }
        prior  = via;
        y      = altera;
    }
    redde y;
}

f32
orbis_cataractae_depressio (
    constans OrbisCataractae* c,
                         f32  x,
                         f32  z,
                         f32  ripa)
{
    s32 k;

    si (!c || ripa >= ORA_LATA)
    {
        redde 0.0f;
    }
    per (k = ZEPHYRUM; k < c->numerus; k++)
    {
        constans OrbisCataracta* q = &c->cataractae[k];
                            f32  w;
                            f32  l;
                            f32  ora;

        orbis_cataractae_axes(q, x, z, &w, &l);
        si (   w <= 0.0f || w >= q->longa
            || l > q->dimidium + DEVIATIO_MAXIMA + ORA_LATA
            || l < -q->dimidium - DEVIATIO_MAXIMA - ORA_LATA)
        {
            perge;
        }
        ora = _gradatio(0.0f, ORA_LONGA, w)
            * _gradatio(0.0f, ORA_LONGA, q->longa - w)
            * (1.0f - _gradatio(ORA_PLENA, ORA_LATA, ripa));
        redde ora * (ORBIS_CATARACTAE_IMUM + _libra(q, w)
            - _libra(q, w + SOLUM_ANTE));
    }
    redde 0.0f;
}
