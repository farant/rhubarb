/* statua_concursus.c - facies fere coplanares; vide statua_concursus.h */
#include "statua_concursus.h"
#include <math.h>
#include <string.h>

#define CELLULA        4.0f
#define TABULAE_LATUS  4096u
#define ANGULI_MAXIMI  XII

nomen structura {
    f32 u[III];
    f32 v[III];
    f32 d[III];          /* secundum axem */
    f32 minimum[III];    /* u, v, d */
    f32 maximum[III];
    s32 axis;
    b32 positiva;
    i32 statua;
    s32 materia;
} Triangulum;

nomen structura {
    i32 triangulum;
    i32 proximus;        /* plus I; ZEPHYRUM finis */
    s32 cella_u;
    s32 cella_v;
} Nodus;

nomen structura {
    f64 u;
    f64 v;
} Punctum;

interior s32
_cella (
    f32 x)
{
    redde (s32)floor((f64)(x / CELLULA));
}

interior i32
_clavis (
    s32 axis,
    b32 positiva,
    s32 u,
    s32 v)
{
    i32 h = (i32)u * 73856093u ^ (i32)v * 19349663u
        ^ (i32)(axis * II + (positiva ? I : ZEPHYRUM)) * 83492791u;

    redde (h ^ (h >> XVI)) % TABULAE_LATUS;
}

/* Redde: FALSUM si triangulum aream non habet */
interior b32
_triangulum_legere (
    constans Statua* s,
       constans i32* indices,
         Triangulum* t)
{
    f32 p[III][III];
    f64 n[III];
    f64 a;
    s32 k;
    s32 c;

    per (k = ZEPHYRUM; k < III; k++)
    {
        per (c = ZEPHYRUM; c < III; c++)
        {
            p[k][c] = s->positiones[indices[k] * III + (i32)c];
        }
    }
    per (c = ZEPHYRUM; c < III; c++)
    {
        s32 i = (c + I) % III;
        s32 j = (c + II) % III;

        n[c] = (f64)(p[I][i] - p[ZEPHYRUM][i]) * (f64)(p[II][j]
            - p[ZEPHYRUM][j]) - (f64)(p[I][j] - p[ZEPHYRUM][j])
            * (f64)(p[II][i] - p[ZEPHYRUM][i]);
    }
    t->axis = ZEPHYRUM;
    per (c = I; c < III; c++)
    {
        si (fabs(n[c]) > fabs(n[t->axis]))
        {
            t->axis = c;
        }
    }
    a = n[t->axis];
    si (fabs(a) < 1e-6)
    {
        redde FALSUM;
    }
    t->positiva = a > 0.0;
    per (k = ZEPHYRUM; k < III; k++)
    {
        t->u[k] = p[k][(t->axis + I) % III];
        t->v[k] = p[k][(t->axis + II) % III];
        t->d[k] = p[k][t->axis];
    }
    per (c = ZEPHYRUM; c < III; c++)
    {
        constans f32* q = c == ZEPHYRUM ? t->u : c == I ? t->v : t->d;

        t->minimum[c]  = t->maximum[c] = q[ZEPHYRUM];
        per (k = I; k < III; k++)
        {
            t->minimum[c] = q[k] < t->minimum[c] ? q[k] : t->minimum[c];
            t->maximum[c] = q[k] > t->maximum[c] ? q[k] : t->maximum[c];
        }
    }
    redde VERUM;
}

/* polygonum ad semiplanum a u + b v + c >= 0 secare */
interior s32
_secare (
    Punctum* p,
        s32  n,
        f64  a,
        f64  b,
        f64  c)
{
    Punctum q[ANGULI_MAXIMI];
        s32 m = ZEPHYRUM;
        s32 k;

    per (k = ZEPHYRUM; k < n && m + II <= ANGULI_MAXIMI; k++)
    {
        Punctum e = p[k];
        Punctum f = p[(k + I) % n];
            f64 g = a * e.u + b * e.v + c;
            f64 h = a * f.u + b * f.v + c;

        si (g >= 0.0)
        {
            q[m++] = e;
        }
        si ((g >= 0.0) != (h >= 0.0))
        {
            q[m].u = e.u + (f.u - e.u) * g / (g - h);
            q[m].v = e.v + (f.v - e.v) * g / (g - h);
            m++;
        }
    }
    memcpy(p, q, (memoriae_index)m * magnitudo(Punctum));
    redde m;
}

/* d = f[0] u + f[1] v + f[2] in plano trianguli */
interior vacuum
_planum (
    constans Triangulum* t,
                    f64* f)
{
    f64 a = (f64)(t->u[I] - t->u[ZEPHYRUM]);
    f64 b = (f64)(t->v[I] - t->v[ZEPHYRUM]);
    f64 c = (f64)(t->u[II] - t->u[ZEPHYRUM]);
    f64 e = (f64)(t->v[II] - t->v[ZEPHYRUM]);
    f64 g = (f64)(t->d[I] - t->d[ZEPHYRUM]);
    f64 h = (f64)(t->d[II] - t->d[ZEPHYRUM]);
    f64 m = a * e - b * c;

    f[ZEPHYRUM]  = (g * e - b * h) / m;
    f[I]         = (a * h - g * c) / m;
    f[II]        = (f64)t->d[ZEPHYRUM] - f[ZEPHYRUM]
        * (f64)t->u[ZEPHYRUM] - f[I] * (f64)t->v[ZEPHYRUM];
}

interior b32
_concurrere (
    constans Triangulum* a,
    constans Triangulum* b,
                    f32  distantia,
                    f32  area_minima,
        StatuaConcursus* exitus)
{
    Punctum p[ANGULI_MAXIMI];
        f64 plana[II][III];
        f64 g[III];
        f64 signum;
        f64 area  = 0.0;
        f64 u     = 0.0;
        f64 v     = 0.0;
        f64 d;
        f32 locus[III];
        s32 n = III;
        s32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        p[k].u = (f64)a->u[k];
        p[k].v = (f64)a->v[k];
    }
    signum = ((f64)(b->u[I] - b->u[ZEPHYRUM]) * (f64)(b->v[II]
        - b->v[ZEPHYRUM]) - (f64)(b->v[I] - b->v[ZEPHYRUM])
        * (f64)(b->u[II] - b->u[ZEPHYRUM])) > 0.0 ? 1.0 : -1.0;
    per (k = ZEPHYRUM; k < III && n > II; k++)
    {
        s32 m    = (k + I) % III;
        f64 e_u  = (f64)(b->u[m] - b->u[k]);
        f64 e_v  = (f64)(b->v[m] - b->v[k]);

        n = _secare(p, n, -e_v * signum, e_u * signum, signum
            * (e_v * (f64)b->u[k] - e_u * (f64)b->v[k]));
    }
    si (n < III)
    {
        redde FALSUM;
    }
    _planum(a, plana[ZEPHYRUM]);
    _planum(b, plana[I]);
    per (k = ZEPHYRUM; k < III; k++)
    {
        g[k] = plana[ZEPHYRUM][k] - plana[I][k];
    }
    n = _secare(p, n, g[ZEPHYRUM], g[I], g[II] + (f64)distantia);
    si (n > II)
    {
        n = _secare(p, n, -g[ZEPHYRUM], -g[I], (f64)distantia - g[II]);
    }
    per (k = ZEPHYRUM; k + II < n; k++)
    {
        f64 pars = fabs((p[k + I].u - p[ZEPHYRUM].u) * (p[k + II].v
            - p[ZEPHYRUM].v) - (p[k + I].v - p[ZEPHYRUM].v) * (p[k
            + II].u - p[ZEPHYRUM].u)) * 0.5;

        area  += pars;
        u     += pars * (p[ZEPHYRUM].u + p[k + I].u + p[k + II].u)
            / 3.0;
        v     += pars * (p[ZEPHYRUM].v + p[k + I].v + p[k + II].v)
            / 3.0;
    }
    si (n < III || area < (f64)area_minima)
    {
        redde FALSUM;
    }
    u /= area;
    v /= area;
    d  = plana[ZEPHYRUM][ZEPHYRUM] * u + plana[ZEPHYRUM][I] * v
        + plana[ZEPHYRUM][II];
    locus[a->axis]               = (f32)d;
    locus[(a->axis + I) % III]   = (f32)u;
    locus[(a->axis + II) % III]  = (f32)v;
    exitus->locus      = stereometria_vector(locus[ZEPHYRUM], locus[I],
        locus[II]);
    exitus->area = (f32)area;
    exitus->distantia = (f32)fabs(g[ZEPHYRUM] * u + g[I] * v + g[II]);
    exitus->axis = a->axis;
    exitus->positiva = a->positiva;
    exitus->statuae[ZEPHYRUM] = a->statua;
    exitus->statuae[I] = b->statua;
    exitus->materiae[ZEPHYRUM] = a->materia;
    exitus->materiae[I] = b->materia;
    exitus->tectus = FALSUM;
    redde VERUM;
}

interior b32
_capsae_tangunt (
    constans Triangulum* a,
    constans Triangulum* b,
                    f32  distantia)
{
    redde a->minimum[ZEPHYRUM] < b->maximum[ZEPHYRUM]
        && b->minimum[ZEPHYRUM] < a->maximum[ZEPHYRUM]
        && a->minimum[I] < b->maximum[I]
        && b->minimum[I] < a->maximum[I]
        && a->minimum[II] < b->maximum[II] + distantia
        && b->minimum[II] < a->maximum[II] + distantia;
}

/* radius a loco secundum axem: quid primum offendat (utroque versum
 * spectans)? */
interior b32
_tectus_est (
     constans Triangulum* triangula,
          constans Nodus* nodi,
            constans i32* capita,
constans StatuaConcursus* c,
                     f32  distantia)
{
    constans f32* p       = &c->locus.x;
             f64  u       = (f64)p[(c->axis + I) % III];
             f64  v       = (f64)p[(c->axis + II) % III];
             f64  signum  = c->positiva ? 1.0 : -1.0;
             f64  initium  = (f64)p[c->axis] * signum
                 + (f64)distantia * 1.5;
             f64 proxima  = 1e30;
             b32 tectus   = FALSUM;
             s32 modus;

    per (modus = ZEPHYRUM; modus < II; modus++)
    {
        s32 cella_u = _cella((f32)u);
        s32 cella_v = _cella((f32)v);
        i32 sequens = capita[_clavis(c->axis, modus, cella_u,
            cella_v)];

        per (; sequens != ZEPHYRUM;
             sequens = nodi[sequens - I].proximus)
        {
                 constans Nodus* q         = &nodi[sequens - I];
            constans Triangulum* t         = &triangula[q->triangulum];
                            b32  positiva  = FALSUM;
                            b32  negativa  = FALSUM;
                            f64  plana[III];
                            f64  d;
                            s32  k;

            si (   q->cella_u != cella_u || q->cella_v != cella_v
                || t->axis    != c->axis || t->positiva != modus)
            {
                perge;
            }
            per (k = ZEPHYRUM; k < III; k++)
            {
                s32 m = (k + I) % III;
                f64 e = (f64)(t->u[m] - t->u[k]) * (v - (f64)t->v[k])
                    - (f64)(t->v[m] - t->v[k]) * (u - (f64)t->u[k]);

                positiva = positiva || e > 0.0;
                negativa = negativa || e < 0.0;
            }
            si (positiva && negativa)
            {
                perge;
            }
            _planum(t, plana);
            d = (plana[ZEPHYRUM] * u + plana[I] * v + plana[II])
                * signum;
            si (d > initium && d < proxima)
            {
                proxima  = d;
                tectus   = t->positiva == c->positiva;
            }
        }
    }
    redde tectus;
}

i32
statua_concursus_quaerere (
                       Piscina* piscina,
      constans Statua* constans* statuae,
                           i32  numerus,
                           f32  distantia,
                           f32  area_minima,
               StatuaConcursus* exitus,
                           i32  capacitas,
                           b32* memoria)
{
    Triangulum* triangula;
         Nodus* nodi;
           i32* capita;
           i32  summa    = ZEPHYRUM;
           i32  n        = ZEPHYRUM;
           i32  nodorum  = ZEPHYRUM;
           i32  liber    = ZEPHYRUM;
           i32  inventa  = ZEPHYRUM;
           i32  k;
           i32  i;
           i32  j;

    *memoria = FALSUM;
    si (   !piscina || !statuae || !(distantia > 0.0f)
        || !(area_minima > 0.0f))
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        summa += statuae[k] ? statuae[k]->indicum / III : ZEPHYRUM;
    }
    triangula  = (Triangulum*)piscina_conari_allocare(piscina,
        ((memoriae_index)summa + I) * magnitudo(Triangulum));
    capita     = (i32*)piscina_conari_allocare(piscina,
        TABULAE_LATUS * magnitudo(i32));
    si (!triangula || !capita)
    {
        redde ZEPHYRUM;
    }
    memset(capita, ZEPHYRUM, TABULAE_LATUS * magnitudo(i32));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Statua* s = statuae[k];

        per (i = ZEPHYRUM; s && i < s->partium; i++)
        {
            constans StatuaPars* p = &s->partes[i];

            per (j = ZEPHYRUM; j + II < p->indicum; j += III)
            {
                Triangulum* t = &triangula[n];

                si (_triangulum_legere(s, &s->indices[p->index_primus
                    + j], t))
                {
                    t->statua   = k;
                    t->materia  = p->materia;
                    nodorum     += (i32)((_cella(t->maximum[ZEPHYRUM])
                        - _cella(t->minimum[ZEPHYRUM]) + I)
                        * (_cella(t->maximum[I])
                            - _cella(t->minimum[I]) + I));
                    n++;
                }
            }
        }
    }
    nodi = (Nodus*)piscina_conari_allocare(piscina,
        ((memoriae_index)nodorum + I) * magnitudo(Nodus));
    si (!nodi)
    {
        redde ZEPHYRUM;
    }
    *memoria = VERUM;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans Triangulum* t = &triangula[k];
                        s32  u;
                        s32  v;

        per (u = _cella(t->minimum[ZEPHYRUM]);
             u <= _cella(t->maximum[ZEPHYRUM]); u++)
        {
            per (v = _cella(t->minimum[I]); v <= _cella(t->maximum[I]);
                 v++)
            {
                i32 clavis = _clavis(t->axis, t->positiva, u, v);
                i32 sequens;

                per (sequens = capita[clavis]; sequens != ZEPHYRUM;
                     sequens = nodi[sequens - I].proximus)
                {
                         constans Nodus* q = &nodi[sequens - I];
                    constans Triangulum* a = &triangula[q->triangulum];
                        StatuaConcursus  r;

                    /* par in cella una sola numeratur: ubi capsa
                     * communis incipit */
                    si (   q->cella_u  != u || q->cella_v != v
                        || a->axis     != t->axis
                        || a->positiva != t->positiva
                        || !_capsae_tangunt(a, t, distantia)
                        || _cella(a->minimum[ZEPHYRUM]
                               > t->minimum[ZEPHYRUM]
                               ? a->minimum[ZEPHYRUM]
                               : t->minimum[ZEPHYRUM]) != u
                        || _cella(a->minimum[I] > t->minimum[I]
                               ? a->minimum[I] : t->minimum[I]) != v
                        || !_concurrere(a, t, distantia, area_minima,
                               &r))
                    {
                        perge;
                    }
                    si (exitus && inventa < capacitas)
                    {
                        exitus[inventa] = r;
                    }
                    inventa++;
                }
                nodi[liber].triangulum  = k;
                nodi[liber].cella_u     = u;
                nodi[liber].cella_v     = v;
                nodi[liber].proximus    = capita[clavis];
                capita[clavis]          = ++liber;
            }
        }
    }
    per (k = ZEPHYRUM; exitus && k < inventa && k < capacitas; k++)
    {
        exitus[k].tectus = _tectus_est(triangula, nodi, capita,
            &exitus[k], distantia);
    }
    redde inventa;
}
