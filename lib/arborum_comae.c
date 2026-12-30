/* arborum_comae.c - vide arborum_comae.h */

#include "arborum_comae.h"

#include <math.h>
#include <string.h>

#define ANNULI         XXIV
#define PARS_INTRA     0.80f   /* pars verticum intra radium */
#define RADIUS_MINIMUS 0.45f   /* infra hunc truncus est, non coma */
#define CLIVUS_MAXIMUS 1.5f    /* radius per altitudinem: normalis */
#define ALTITUDO_MINIMA 3.0f   /* humilior frutex est: transitur */

vacuum
arborum_comae_initiare (
    ArborumComae* c)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
}

/* vertex per indicem: x z in planum, y in altitudinem */
interior StereometriaVector
_vertex (
                constans Statua* s,
    constans StereometriaMatrix* m,
                            i32  index)
{
    constans f32* p = &s->positiones[s->indices[index] * III];

    redde stereometria_punctum_transformare(*m,
        stereometria_vector(p[ZEPHYRUM], p[I], p[II]), NIHIL);
}

/* transitus: 0 fines, 1 numeri per tabulata et annulos */
interior vacuum
_percurrere (
                constans Statua* s,
    constans StereometriaMatrix* matrices,
               ArborumComaForma* f,
                            i32  transitus,
                            i32  numeri[ARBORUM_COMAE_TABULATA]
                                [ANNULI],
                            i32* summae)
{
    i32 n;
    i32 k;
    i32 j;

    per (n = ZEPHYRUM; n < s->nodorum; n++)
    {
        constans StatuaRete* rete;

        si (s->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &s->retia[s->nodi[n].rete];
        per (k = ZEPHYRUM; k < rete->partium; k++)
        {
            constans StatuaPars* p = &s->partes[rete->pars_prima + k];

            per (j = ZEPHYRUM; j < p->indicum; j++)
            {
                StereometriaVector v = _vertex(s, &matrices[n],
                    p->index_primus + j);
                               f32 r = (f32)sqrt((f64)(v.x * v.x
                                   + v.z * v.z));
                               s32 t;
                               s32 a;

                si (transitus == ZEPHYRUM)
                {
                    f->ima        = v.y < f->ima ? v.y : f->ima;
                    f->summa      = v.y > f->summa ? v.y : f->summa;
                    f->latissima  = r > f->latissima ? r : f->latissima;
                    perge;
                }
                t = (s32)((v.y - f->ima) / (f->summa - f->ima)
                    * (f32)ARBORUM_COMAE_TABULATA);
                a = (s32)(r / f->latissima * (f32)ANNULI);
                t = t < ZEPHYRUM ? ZEPHYRUM
                    : t >= (s32)ARBORUM_COMAE_TABULATA
                    ? (s32)ARBORUM_COMAE_TABULATA - I : t;
                a = a < ZEPHYRUM ? ZEPHYRUM : a >= (s32)ANNULI
                    ? (s32)ANNULI - I : a;
                numeri[t][a]++;
                summae[t]++;
            }
        }
    }
}

b32
arborum_comam_metiri (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
               ArborumComaForma* forma)
{
    i32 numeri[ARBORUM_COMAE_TABULATA][ANNULI];
    i32 summae[ARBORUM_COMAE_TABULATA];
    f32 latissima = 0.0f;
    i32 t;
    i32 a;

    memset(forma, ZEPHYRUM, magnitudo(*forma));
    memset(numeri, ZEPHYRUM, magnitudo(numeri));
    memset(summae, ZEPHYRUM, magnitudo(summae));
    forma->statua  = statua;
    forma->ima     = 1.0e9f;
    forma->summa   = -1.0e9f;
    si (!statua || !matrices)
    {
        redde FALSUM;
    }
    _percurrere(statua, matrices, forma, ZEPHYRUM, numeri, summae);
    si (   forma->summa - forma->ima < ALTITUDO_MINIMA
        || forma->latissima < RADIUS_MINIMUS)
    {
        forma->latissima = 0.0f;
        redde FALSUM;
    }
    _percurrere(statua, matrices, forma, I, numeri, summae);
    per (t = ZEPHYRUM; t < ARBORUM_COMAE_TABULATA; t++)
    {
        i32 n = ZEPHYRUM;

        per (a = ZEPHYRUM; a < ANNULI && summae[t] > ZEPHYRUM; a++)
        {
            n += numeri[t][a];
            si ((f32)n >= PARS_INTRA * (f32)summae[t])
            {
                forma->radii[t] = (f32)(a + I) / (f32)ANNULI
                    * forma->latissima;
                frange;
            }
        }
        si (forma->radii[t] < RADIUS_MINIMUS)
        {
            forma->radii[t] = 0.0f;
        }
        latissima = forma->radii[t] > latissima ? forma->radii[t]
            : latissima;
    }
    forma->latissima = latissima;
    redde latissima > 0.0f;
}

interior i32
_formam_invenire (
             ArborumComae* c,
    constans StatuaLocata* l)
{
    i32 k;

    per (k = ZEPHYRUM; k < c->formarum; k++)
    {
        si (c->formae[k].statua == l->statua)
        {
            redde k;
        }
    }
    si (c->formarum < ARBORUM_COMAE_FORMAE)
    {
        k = c->formarum++;
    }
    alioquin
    {
        k                 = c->proxima_forma;
        c->proxima_forma  = (k + I) % ARBORUM_COMAE_FORMAE;
    }
    (vacuum)arborum_comam_metiri(l->statua, l->matrices, &c->formae[k]);
    redde k;
}

vacuum
arborum_comae_colligere (
             ArborumComae* c,
    constans StatuaLocata* locatae,
                      i32  numerus,
                      f32  x,
                      f32  z)
{
    i32 k;

    c->locatarum = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus
        && c->locatarum < ARBORUM_COMAE_PROXIMAE; k++)
    {
        constans StatuaLocata* l   = &locatae[k];
            ArborumComaLocata* q   = &c->locatae[c->locatarum];
                          f32  dx  = l->locatio.e[XII] - x;
                          f32  d_z = l->locatio.e[XIV] - z;

        si (   !l->statua || !l->matrices
            || dx * dx + d_z * d_z > ARBORUM_COMAE_SPATIUM
                * ARBORUM_COMAE_SPATIUM)
        {
            perge;
        }
        q->forma = _formam_invenire(c, l);
        si (!(c->formae[q->forma].latissima > 0.0f))
        {
            perge;
        }
        q->x      = l->locatio.e[XII];
        q->y      = l->locatio.e[XIII];
        q->z      = l->locatio.e[XIV];
        q->scala  = stereometria_longitudo(stereometria_vector(
            l->locatio.e[IV], l->locatio.e[V], l->locatio.e[VI]));
        c->locatarum++;
    }
}

/* radius in tabulato fracto @h (0 .. TABULATA), inter media lenitus */
interior f32
_radius (
    constans ArborumComaForma* f,
                          f32  h)
{
    f32 u = h - 0.5f;
    s32 k = (s32)floor((f64)u);
    f32 a;
    f32 b;

    a  = k < ZEPHYRUM || k >= (s32)ARBORUM_COMAE_TABULATA ? 0.0f
        : f->radii[k];
    b  = k + I < ZEPHYRUM || k + I >= (s32)ARBORUM_COMAE_TABULATA
        ? 0.0f : f->radii[k + I];
    redde a + (b - a) * (u - (f32)k);
}

b32
arborum_comae_tangere (
    constans ArborumComae* c,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  corpus,
       StereometriaVector* normalis,
                      f32* altum)
{
    b32 tacta = FALSUM;
    i32 k;

    *altum = 0.0f;
    per (k = ZEPHYRUM; k < c->locatarum; k++)
    {
        constans ArborumComaLocata* q = &c->locatae[k];
         constans ArborumComaForma* f = &c->formae[q->forma];
                               f32  dx        = x - q->x;
                               f32  d_z       = z - q->z;
                               f32  d         = (f32)sqrt((f64)(dx * dx
                                   + d_z * d_z));
                               f32  tabulatum = (f->summa - f->ima)
                                   * q->scala
                                   / (f32)ARBORUM_COMAE_TABULATA;
                               f32  h;
                               f32  r;
                               f32  clivus;
                               f32  n;

        si (   d >= f->latissima * q->scala + corpus
            || !(tabulatum > 0.0f))
        {
            perge;
        }
        h  = (y - q->y - f->ima * q->scala) / tabulatum;
        r  = _radius(f, h) * q->scala;
        si (r <= 0.0f || d >= r + corpus)
        {
            perge;
        }
        clivus = (_radius(f, h - 1.0f) - _radius(f, h + 1.0f))
            * q->scala / (2.0f * tabulatum);
        clivus = clivus > CLIVUS_MAXIMUS ? CLIVUS_MAXIMUS
            : clivus < -CLIVUS_MAXIMUS ? -CLIVUS_MAXIMUS : clivus;
        n = (f32)sqrt((f64)(1.0f + clivus * clivus));
        si ((r + corpus - d) / n <= *altum)
        {
            perge;
        }
        *altum       = (r + corpus - d) / n;
        *normalis    = d > 0.001f ? stereometria_vector(dx / (d * n),
            clivus / n, d_z / (d * n))
            : stereometria_vector(0.0f, 1.0f, 0.0f);
        tacta = VERUM;
    }
    redde tacta;
}
