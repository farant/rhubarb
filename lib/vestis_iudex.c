/* vestis_iudex.c - vide vestis_iudex.h */

#include "vestis_iudex.h"
#include <math.h>
#include <string.h>

/* pars ossis, a capitibus, ubi iudicium siletur: coxa sub cingulo,
 * talus sub ora */
#define OSSIS_CAPUT  0.06f

b32
vestis_rete_parare (
    VestisRete* r,
           i32  triangula,
       Piscina* piscina)
{
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->puncta = (StereometriaVector*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)triangula * III * magnitudo(StereometriaVector),
        IV);
    r->capacitas = r->puncta ? triangula : ZEPHYRUM;
    redde r->puncta != NIHIL;
}

interior StereometriaVector
_vertex (
    constans Statua* s,
                i32  index)
{
    constans f32* v = s->positiones + (memoriae_index)III * index;

    redde stereometria_vector(v[ZEPHYRUM], v[I], v[II]);
}

b32
vestis_rete_addere (
                    VestisRete* r,
               constans Statua* statua,
                           i32  nodus,
   constans StereometriaMatrix* sedes)
{
    constans StatuaRete* t;
                    i32  j;
                    i32  k;

    si (statua->nodi[nodus].rete < ZEPHYRUM)
    {
        redde VERUM;
    }
    t = &statua->retia[statua->nodi[nodus].rete];
    per (j = t->pars_prima; j < t->pars_prima + t->partium; j++)
    {
        constans StatuaPars* p = &statua->partes[j];

        si (r->triangulorum + p->indicum / III > r->capacitas)
        {
            redde FALSUM;
        }
        per (k = ZEPHYRUM; k < p->indicum; k++)
        {
            r->puncta[r->triangulorum * III + k]
                = stereometria_punctum_transformare(*sedes, _vertex(
                    statua, statua->indices[p->index_primus + k]),
                    NIHIL);
        }
        r->triangulorum += p->indicum / III;
    }
    redde VERUM;
}

/* quota parte segmenti @a -> @a+d triangulum transeatur; -1: numquam */
interior f32
_transitus (
              StereometriaVector  a,
              StereometriaVector  d,
     constans StereometriaVector* t)
{
    StereometriaVector u = stereometria_subtrahere(t[I], t[ZEPHYRUM]);
    StereometriaVector v = stereometria_subtrahere(t[II], t[ZEPHYRUM]);
    StereometriaVector p = stereometria_crux(d, v);
    StereometriaVector q;
    StereometriaVector o;
                   f32 det = stereometria_productum(u, p);
                   f32 x;
                   f32 y;
                   f32 z;

    si (det > -1e-12f && det < 1e-12f)
    {
        redde -1.0f;
    }
    o = stereometria_subtrahere(a, t[ZEPHYRUM]);
    x = stereometria_productum(o, p) / det;
    si (x < 0.0f || x > 1.0f)
    {
        redde -1.0f;
    }
    q = stereometria_crux(o, u);
    y = stereometria_productum(d, q) / det;
    si (y < 0.0f || x + y > 1.0f)
    {
        redde -1.0f;
    }
    z = stereometria_productum(v, q) / det;
    redde z >= 0.0f && z <= 1.0f ? z : -1.0f;
}

/* in axe uno: triangulum totum extra segmentum */
interior b32
_extra (
    f32 a,
    f32 b,
    f32 p,
    f32 q,
    f32 r)
{
    f32 minimus = a < b ? a : b;
    f32 maximus = a < b ? b : a;

    redde (p < minimus && q < minimus && r < minimus)
        || (p > maximus && q > maximus && r > maximus);
}

/* capsa trianguli segmentum tangit? */
interior b32
_vicinum (
              StereometriaVector  a,
              StereometriaVector  b,
     constans StereometriaVector* t)
{
    redde !_extra(a.x, b.x, t[ZEPHYRUM].x, t[I].x, t[II].x)
        && !_extra(a.y, b.y, t[ZEPHYRUM].y, t[I].y, t[II].y)
        && !_extra(a.z, b.z, t[ZEPHYRUM].z, t[I].z, t[II].z);
}

/* transitus primus; -1: nullus */
interior f32
_primus (
         StereometriaVector  a,
         StereometriaVector  b,
        constans VestisRete* rete)
{
    StereometriaVector d        = stereometria_subtrahere(b, a);
                   f32 optimus  = -1.0f;
                   i32 k;

    per (k = ZEPHYRUM; k < rete->triangulorum; k++)
    {
        constans StereometriaVector* t = &rete->puncta[k * III];
                                f32  u;

        si (!_vicinum(a, b, t))
        {
            perge;
        }
        u = _transitus(a, d, t);
        si (u >= 0.0f && (optimus < 0.0f || u < optimus))
        {
            optimus = u;
        }
    }
    redde optimus;
}

interior StereometriaVector
_inter (
    StereometriaVector a,
    StereometriaVector b,
                   f32 u)
{
    redde stereometria_miscere(a, b, u);
}

vacuum
vestis_iudicare (
              constans Sceletus* s,
    constans StereometriaMatrix* matrices,
    constans StereometriaMatrix* sedes,
            constans VestisRete* rete,
                   VestisVitium* vitia)
{
    i32 k;

    per (k = ZEPHYRUM; k < VESTIS_MEMBRA; k++)
    {
                       i32 os     = (i32)SCELETUS_CRUS + k;
                       s32 nodus  = s->nodi[os];
                       s32 finis  = s->nodi[os + II];
        StereometriaMatrix m;
        StereometriaVector nullus  = stereometria_vector(0.0f, 0.0f,
            0.0f);
        StereometriaVector  a;
        StereometriaVector  b;
        StereometriaVector  d;
       constans StatuaRete* t;
                       f32  longum;
                       f32  u;
                       i32  j;

        memset(&vitia[k], ZEPHYRUM, magnitudo(vitia[k]));
        vitia[k].os = os;
        si (   nodus < ZEPHYRUM || finis < ZEPHYRUM
            || s->statua->nodi[nodus].rete < ZEPHYRUM)
        {
            perge;
        }
        m = stereometria_multiplicare(*sedes, matrices[nodus]);
        a = stereometria_punctum_transformare(m, nullus, NIHIL);
        b = stereometria_punctum_transformare(stereometria_multiplicare(
            *sedes, matrices[finis]), nullus, NIHIL);
        d       = stereometria_subtrahere(b, a);
        longum  = stereometria_productum(d, d);
        si (longum <= 0.0f)
        {
            perge;
        }
        u = _primus(_inter(a, b, OSSIS_CAPUT), b, rete);
        si (u >= 0.0f)
        {
            vitia[k].transit = VERUM;
        }
        t = &s->statua->retia[s->statua->nodi[nodus].rete];
        per (j = t->pars_prima; j < t->pars_prima + t->partium; j++)
        {
            constans StatuaPars* p      = &s->statua->partes[j];
                            i32  prior  = (i32)-1;
                            i32  n;

            per (n = ZEPHYRUM; n < p->indicum; n++)
            {
                               i32 index = s->statua->indices[
                                   p->index_primus + n];
                StereometriaVector v;
                StereometriaVector x;
                               f32 altum;

                /* vertices fere contigui iterantur */
                si (index <= prior && prior != (i32)-1)
                {
                    perge;
                }
                prior  = index;
                v      = stereometria_punctum_transformare(m, _vertex(
                    s->statua, index), NIHIL);
                u = stereometria_productum(stereometria_subtrahere(v,
                    a), d) / longum;
                si (u < OSSIS_CAPUT || u > 1.0f - OSSIS_CAPUT)
                {
                    perge;
                }
                x = _inter(a, b, u);
                u = _primus(x, v, rete);
                si (u < 0.0f)
                {
                    perge;
                }
                altum = stereometria_longitudo(stereometria_subtrahere(
                    v, x)) * (1.0f - u);
                si (altum > vitia[k].altum)
                {
                    vitia[k].altum = altum;
                    vitia[k].locus = v;
                }
            }
        }
    }
}
