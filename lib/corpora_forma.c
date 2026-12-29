/*
 * corpora_forma.c - formae corporum rigidorum, convexum ex punctis,
 * moles (vide corpora_forma.h)
 *
 * CONVEXUM in f64 struitur, gradibus quattuor:
 *   I    puncta fere eadem coniunguntur
 *   II   pyramis prima ex punctis extremis
 *   III  punctum remotissimum extra additur, triangula quae videt
 *        tolluntur, foramen ab eo clauditur; iteratur donec nullum
 *        extra tolerantiam maneat
 *   IV   triangula vicina fere in eodem plano in faciem coeunt
 * Triangula semper superficiem CLAUSAM faciunt; facies ex partitione
 * eorum oriuntur, ergo costa quaeque duas facies habet.
 */

#include "corpora_forma.h"
#include "corpora_quaterna_interna.h"

#include <math.h>
#include <string.h>

#define PI_DUPLEX              3.14159265358979323846
/* partes mensurae */
#define TOLERANTIA             1.0e-4
#define ROTUNDATIO             1.0e-10
#define CRASSITUDO_MINIMA      1.0e-3
#define MENSURA_MINIMA         1.0e-4
#define MENSURA_MAXIMA         1.0e6
#define FINITUM_MAXIMUM        1.0e12f
/* 2 V - 4 pro CORPORA_PUNCTA_MAXIMA, et foramen apertum */
#define TRIANGULA_MAXIMA       DXII


/* ==================================================
 * AUXILIA
 * ================================================== */

nomen structura {
    f64 x;
    f64 y;
    f64 z;
} Triplex;

interior Triplex
_triplex (
    StereometriaVector v)
{
    Triplex t;

    t.x = (f64)v.x;
    t.y = (f64)v.y;
    t.z = (f64)v.z;
    redde t;
}

interior StereometriaVector
_vector (
    Triplex t)
{
    redde stereometria_vector((f32)t.x, (f32)t.y, (f32)t.z);
}

interior Triplex
_differentia (
    Triplex a,
    Triplex b)
{
    a.x -= b.x;
    a.y -= b.y;
    a.z -= b.z;
    redde a;
}

interior f64
_productum (
    Triplex a,
    Triplex b)
{
    redde a.x * b.x + a.y * b.y + a.z * b.z;
}

interior Triplex
_crux (
    Triplex a,
    Triplex b)
{
    Triplex c;

    c.x = a.y * b.z - a.z * b.y;
    c.y = a.z * b.x - a.x * b.z;
    c.z = a.x * b.y - a.y * b.x;
    redde c;
}

interior b32
_finitus (
    f32 x)
{
    redde fabs((f64)x) <= (f64)FINITUM_MAXIMUM;
}

interior b32
_vector_finitus (
    StereometriaVector v)
{
    redde _finitus(v.x) && _finitus(v.y) && _finitus(v.z);
}


/* ==================================================
 * SITUS
 * ================================================== */

CorporaSitus
corpora_situs_identitas (
    vacuum)
{
    CorporaSitus s;

    s.positio  = stereometria_vector(0.0f, 0.0f, 0.0f);
    s.versio   = stereometria_quaternio_identitas();
    redde s;
}

StereometriaVector
corpora_situs_punctum (
    constans CorporaSitus* situs,
       StereometriaVector  punctum)
{
    redde stereometria_addere(stereometria_quaternio_vertere(
        situs->versio, punctum), situs->positio);
}

CorporaSitus
corpora_situs_componere (
    constans CorporaSitus* parens,
    constans CorporaSitus* filius)
{
    CorporaSitus s;

    s.positio = corpora_situs_punctum(parens, filius->positio);
    s.versio  = stereometria_quaternio_multiplicare(parens->versio,
        filius->versio);
    redde s;
}

CorporaSitus
corpora_situs_relativus (
    constans CorporaSitus* a,
    constans CorporaSitus* b)
{
    CorporaSitus s;

    s.positio = stereometria_quaternio_revertere(a->versio,
        stereometria_subtrahere(b->positio, a->positio));
    s.versio  = stereometria_quaternio_multiplicare(
        stereometria_quaternio_coniugare(a->versio), b->versio);
    redde s;
}


/* ==================================================
 * CONVEXUM: triangula
 * ================================================== */

nomen structura {
        s32 anguli[III];
        s32 vicini[III];    /* trans costam anguli[i] -> anguli[i+1] */
    Triplex normalis;       /* unitaria */
        f64 distantia;
        s32 facies;         /* grex eius; -I: nondum */
        b32 vivum;
        b32 visum;
        b32 solum;          /* cum nullo coit */
} Triangulum;

nomen structura {
       Triplex puncta[CORPORA_PUNCTA_MAXIMA];
           i32 punctorum;
    Triangulum triangula[TRIANGULA_MAXIMA];
           i32 triangulorum;    /* loci adhibiti, vivi et mortui */
           f64 tolerantia;      /* puncta et facies */
           f64 rotundatio;      /* visio: fere ZEPHYRUM, ne cavitates
                                    parvae crescant */
           s32 semina[TRIANGULA_MAXIMA];    /* primum cuiusque gregis */
} Officina;

/* costa horizontis: triangulum extra eam et locus in eo */
nomen structura {
    s32 a;
    s32 b;
    s32 extra;
} Horizon;

interior f64
_altitudo_super (
    constans Triangulum* t,
                Triplex  p)
{
    redde _productum(t->normalis, p) - t->distantia;
}

interior s32
_proximus_in_triangulo (
    s32 i)
{
    redde i == II ? ZEPHYRUM : i + I;
}

/* locum mortuum aut novum implere; -I si pleni */
interior s32
_triangulum_addere (
    Officina* o,
         s32  a,
         s32  b,
         s32  c)
{
    Triangulum* t;
       Triplex  n;
           f64  longitudo;
           i32  i;

    per (i = ZEPHYRUM; i < o->triangulorum; i++)
    {
        si (!o->triangula[i].vivum)
        {
            frange;
        }
    }
    si (i == o->triangulorum)
    {
        si (i >= TRIANGULA_MAXIMA)
        {
            redde -I;
        }
        o->triangulorum++;
    }
    n = _crux(_differentia(o->puncta[b], o->puncta[a]),
        _differentia(o->puncta[c], o->puncta[a]));
    longitudo = sqrt(_productum(n, n));
    si (!(longitudo > 0.0))
    {
        redde -I;
    }
    n.x                  /= longitudo;
    n.y                  /= longitudo;
    n.z                  /= longitudo;
    t                    = &o->triangula[i];
    t->anguli[ZEPHYRUM]  = a;
    t->anguli[I]         = b;
    t->anguli[II]        = c;
    t->vicini[ZEPHYRUM]  = -I;
    t->vicini[I]         = -I;
    t->vicini[II]        = -I;
    t->normalis          = n;
    t->distantia         = _productum(n, o->puncta[a]);
    t->facies            = -I;
    t->vivum             = VERUM;
    t->visum             = FALSUM;
    t->solum             = FALSUM;
    redde (s32)i;
}

/* quod triangulum costam a -> b habet, eius costae vicinum ponere */
interior vacuum
_vicinum_ponere (
    Triangulum* t,
           s32  a,
           s32  b,
           s32  vicinus)
{
    s32 i;

    per (i = ZEPHYRUM; i < III; i++)
    {
        si (   t->anguli[i]                         == a
            && t->anguli[_proximus_in_triangulo(i)] == b)
        {
            t->vicini[i] = vicinus;
        }
    }
}

/* puncta propiora tolerantia primo cedunt */
interior vacuum
_puncta_coniungere (
                       Officina* o,
    constans StereometriaVector* puncta,
                            i32  numerus)
{
    i32 i;
    i32 k;

    o->punctorum = ZEPHYRUM;
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        Triplex p;

        p = _triplex(puncta[i]);
        per (k = ZEPHYRUM; k < o->punctorum; k++)
        {
            Triplex d;

            d = _differentia(p, o->puncta[k]);
            si (_productum(d, d) <= o->tolerantia * o->tolerantia)
            {
                frange;
            }
        }
        si (k == o->punctorum)
        {
            o->puncta[o->punctorum++] = p;
        }
    }
}

/* pyramis ex punctis extremis; FALSUM si puncta fere in plano */
interior b32
_pyramis (
    Officina* o,
         f64  crassitudo)
{
        s32 extremi[VI];
        s32 t[IV];
        s32 v[IV];
    Triplex u;
    Triplex n;
        f64 maximum;
        f64 longitudo;
        f64 altitudo;
        i32 i;
        i32 k;

    si (o->punctorum < IV)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < VI; i++)
    {
        extremi[i] = ZEPHYRUM;
    }
    per (i = I; i < o->punctorum; i++)
    {
        constans Triplex* p = &o->puncta[i];

        si (p->x < o->puncta[extremi[ZEPHYRUM]].x)
        {
            extremi[ZEPHYRUM] = (s32)i;
        }
        si (p->x > o->puncta[extremi[I]].x)
        {
            extremi[I] = (s32)i;
        }
        si (p->y < o->puncta[extremi[II]].y)
        {
            extremi[II] = (s32)i;
        }
        si (p->y > o->puncta[extremi[III]].y)
        {
            extremi[III] = (s32)i;
        }
        si (p->z < o->puncta[extremi[IV]].z)
        {
            extremi[IV] = (s32)i;
        }
        si (p->z > o->puncta[extremi[V]].z)
        {
            extremi[V] = (s32)i;
        }
    }
    /* par remotissimum */
    maximum      = 0.0;
    v[ZEPHYRUM]  = ZEPHYRUM;
    v[I]         = ZEPHYRUM;
    per (i = ZEPHYRUM; i < VI; i++)
    {
        per (k = i + I; k < VI; k++)
        {
            Triplex d;

            d = _differentia(o->puncta[extremi[k]],
                o->puncta[extremi[i]]);
            si (_productum(d, d) > maximum)
            {
                maximum      = _productum(d, d);
                v[ZEPHYRUM]  = extremi[i];
                v[I]         = extremi[k];
            }
        }
    }
    si (!(maximum > 0.0))
    {
        redde FALSUM;
    }
    /* remotissimum a linea */
    u          = _differentia(o->puncta[v[I]], o->puncta[v[ZEPHYRUM]]);
    longitudo  = sqrt(maximum);
    maximum    = 0.0;
    v[II]      = -I;
    per (i = ZEPHYRUM; i < o->punctorum; i++)
    {
        Triplex c;

        c = _crux(u, _differentia(o->puncta[i],
            o->puncta[v[ZEPHYRUM]]));
        altitudo = sqrt(_productum(c, c)) / longitudo;
        si (altitudo > maximum)
        {
            maximum  = altitudo;
            v[II]    = (s32)i;
        }
    }
    si (v[II] < ZEPHYRUM || maximum < crassitudo)
    {
        redde FALSUM;
    }
    /* remotissimum a plano */
    n = _crux(u, _differentia(o->puncta[v[II]],
        o->puncta[v[ZEPHYRUM]]));
    longitudo  = sqrt(_productum(n, n));
    maximum    = 0.0;
    v[III]     = -I;
    per (i = ZEPHYRUM; i < o->punctorum; i++)
    {
        altitudo = _productum(n, _differentia(o->puncta[i],
            o->puncta[v[ZEPHYRUM]])) / longitudo;
        si (fabs(altitudo) > fabs(maximum))
        {
            maximum  = altitudo;
            v[III]   = (s32)i;
        }
    }
    si (v[III] < ZEPHYRUM || fabs(maximum) < crassitudo)
    {
        redde FALSUM;
    }
    si (maximum > 0.0)
    {
        /* quartum supra planum: ordo trium vertendus */
        s32 locus = v[I];

        v[I]   = v[II];
        v[II]  = locus;
    }
    o->triangulorum = ZEPHYRUM;
    t[ZEPHYRUM] = _triangulum_addere(o, v[ZEPHYRUM], v[I], v[II]);
    t[I] = _triangulum_addere(o, v[I], v[ZEPHYRUM], v[III]);
    t[II] = _triangulum_addere(o, v[II], v[I], v[III]);
    t[III] = _triangulum_addere(o, v[ZEPHYRUM], v[II], v[III]);
    per (i = ZEPHYRUM; i < IV; i++)
    {
        si (t[i] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    per (i = ZEPHYRUM; i < IV; i++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            Triangulum* q = &o->triangula[t[i]];
                   s32  a = q->anguli[k];
                   s32  b = q->anguli[_proximus_in_triangulo((s32)k)];
                   i32  m;

            per (m = ZEPHYRUM; m < IV; m++)
            {
                si (m != i)
                {
                    _vicinum_ponere(&o->triangula[t[m]], b, a, t[i]);
                }
            }
        }
    }
    redde VERUM;
}

/* punctum @p a triangulo @primum visum addere. FALSUM si horizon non
 * orbis unus est aut loci desunt */
interior b32
_punctum_addere (
    Officina* o,
         s32  p,
         s32  primum)
{
    Horizon horizon[TRIANGULA_MAXIMA];
        s32 novi[TRIANGULA_MAXIMA];
        s32 acervus[TRIANGULA_MAXIMA];
        i32 acervi;
        i32 horizontis;
        i32 i;
        i32 k;

    per (i = ZEPHYRUM; i < o->triangulorum; i++)
    {
        o->triangula[i].visum = FALSUM;
    }
    /* quae ab p videntur, a primo contigua */
    acervi                      = I;
    horizontis                  = ZEPHYRUM;
    acervus[ZEPHYRUM]           = primum;
    o->triangula[primum].visum  = VERUM;
    dum (acervi > ZEPHYRUM)
    {
        Triangulum* t = &o->triangula[acervus[--acervi]];

        per (i = ZEPHYRUM; i < III; i++)
        {
            Triangulum* v = &o->triangula[t->vicini[i]];

            si (   !v->visum && _altitudo_super(v, o->puncta[p])
                > o->rotundatio)
            {
                v->visum           = VERUM;
                acervus[acervi++]  = t->vicini[i];
            }
        }
    }
    per (i = ZEPHYRUM; i < o->triangulorum; i++)
    {
        constans Triangulum* t = &o->triangula[i];

        si (!t->vivum || !t->visum)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < III; k++)
        {
            si (o->triangula[t->vicini[k]].visum)
            {
                perge;
            }
            si (horizontis >= TRIANGULA_MAXIMA)
            {
                redde FALSUM;
            }
            horizon[horizontis].a     = t->anguli[k];
            horizon[horizontis].b     =
                t->anguli[_proximus_in_triangulo((s32)k)];
            horizon[horizontis].extra = t->vicini[k];
            horizontis++;
        }
    }
    /* horizontem in orbem ordinare: finis cuiusque initium proximae */
    per (i = ZEPHYRUM; i + I < horizontis; i++)
    {
        per (k = i + I; k < horizontis; k++)
        {
            si (horizon[k].a == horizon[i].b)
            {
                Horizon h = horizon[k];

                horizon[k]      = horizon[i + I];
                horizon[i + I]  = h;
                frange;
            }
        }
        si (k == horizontis || horizon[i].b == horizon[ZEPHYRUM].a)
        {
            redde FALSUM;
        }
    }
    si (   horizontis < III
        || horizon[horizontis - I].b != horizon[ZEPHYRUM].a)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < o->triangulorum; i++)
    {
        si (o->triangula[i].visum)
        {
            o->triangula[i].vivum = FALSUM;
            o->triangula[i].visum = FALSUM;
        }
    }
    per (i = ZEPHYRUM; i < horizontis; i++)
    {
        novi[i] = _triangulum_addere(o, horizon[i].a, horizon[i].b, p);
        si (novi[i] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    per (i = ZEPHYRUM; i < horizontis; i++)
    {
        Triangulum* t = &o->triangula[novi[i]];

        t->vicini[ZEPHYRUM] = horizon[i].extra;
        t->vicini[I]        = novi[i + I == horizontis ? ZEPHYRUM
            : i + I];
        t->vicini[II]       = novi[i == ZEPHYRUM ? horizontis - I
            : i - I];
        _vicinum_ponere(&o->triangula[horizon[i].extra], horizon[i].b,
            horizon[i].a, novi[i]);
    }
    redde VERUM;
}

/* pyramis augere donec omnia puncta intus sint */
interior b32
_triangula_struere (
    Officina* o,
         f64  crassitudo)
{
    si (!_pyramis(o, crassitudo))
    {
        redde FALSUM;
    }
    per (;;)
    {
        f64 maximum;
        s32 punctum;
        s32 triangulum;
        i32 i;
        i32 k;

        maximum     = o->tolerantia;
        punctum     = -I;
        triangulum  = -I;
        per (i = ZEPHYRUM; i < o->punctorum; i++)
        {
            per (k = ZEPHYRUM; k < o->triangulorum; k++)
            {
                f64 altitudo;

                si (!o->triangula[k].vivum)
                {
                    perge;
                }
                altitudo = _altitudo_super(&o->triangula[k],
                    o->puncta[i]);
                si (altitudo > maximum)
                {
                    maximum     = altitudo;
                    punctum     = (s32)i;
                    triangulum  = (s32)k;
                }
            }
        }
        si (punctum < ZEPHYRUM)
        {
            redde VERUM;
        }
        si (!_punctum_addere(o, punctum, triangulum))
        {
            redde FALSUM;
        }
    }
}


/* ==================================================
 * CONVEXUM: facies
 * ================================================== */

/* triangulis vicinis fere in plano eodem gregem eundem dare.
 * Redde: greges */
interior s32
_greges_facere (
    Officina* o,
         f64  latitudo)
{
    s32 acervus[TRIANGULA_MAXIMA];
    i32 acervi;
    s32 greges;
    i32 i;

    per (i = ZEPHYRUM; i < o->triangulorum; i++)
    {
        o->triangula[i].facies = -I;
    }
    greges = ZEPHYRUM;
    per (;;)
    {
        constans Triangulum* semen;
                        f64  maxima;
                        s32  primum;

        /* semen: triangulum liberum areae maximae */
        maxima = -1.0;
        primum = -I;
        per (i = ZEPHYRUM; i < o->triangulorum; i++)
        {
            constans Triangulum* t = &o->triangula[i];
                        Triplex  c;

            si (!t->vivum || t->facies >= ZEPHYRUM)
            {
                perge;
            }
            c = _crux(_differentia(o->puncta[t->anguli[I]],
                o->puncta[t->anguli[ZEPHYRUM]]),
                _differentia(o->puncta[t->anguli[II]],
                o->puncta[t->anguli[ZEPHYRUM]]));
            si (_productum(c, c) > maxima)
            {
                maxima = _productum(c, c);
                primum = (s32)i;
            }
        }
        si (primum < ZEPHYRUM)
        {
            redde greges;
        }
        semen                        = &o->triangula[primum];
        o->triangula[primum].facies  = greges;
        o->semina[greges]            = primum;
        acervi                       = I;
        acervus[ZEPHYRUM]            = primum;
        dum (acervi > ZEPHYRUM && !semen->solum)
        {
            constans Triangulum* t = &o->triangula[acervus[--acervi]];

            per (i = ZEPHYRUM; i < III; i++)
            {
                Triangulum* v = &o->triangula[t->vicini[i]];
                       i32  k;

                si (   v->facies >= ZEPHYRUM || v->solum
                    || _productum(v->normalis, semen->normalis) <= 0.0)
                {
                    perge;
                }
                per (k = ZEPHYRUM; k < III; k++)
                {
                    si (fabs(_altitudo_super(semen,
                        o->puncta[v->anguli[k]])) > latitudo)
                    {
                        frange;
                    }
                }
                si (k == III)
                {
                    v->facies          = greges;
                    acervus[acervi++]  = t->vicini[i];
                }
            }
        }
        greges++;
    }
}

/* margo gregis in orbem: sequens[a] = b. Redde: numerus costarum, 0 si
 * margo non orbis unus simplex est */
interior i32
_orbis_gregis (
    constans Officina* o,
                  s32  grex,
                  s32* sequens,
                  s32* primus)
{
    i32 costae;
    i32 i;
    i32 k;
    s32 a;

    costae   = ZEPHYRUM;
    *primus  = -I;
    per (i = ZEPHYRUM; i < o->punctorum; i++)
    {
        sequens[i] = -I;
    }
    per (i = ZEPHYRUM; i < o->triangulorum; i++)
    {
        constans Triangulum* t = &o->triangula[i];

        si (!t->vivum || t->facies != grex)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < III; k++)
        {
            si (o->triangula[t->vicini[k]].facies == grex)
            {
                perge;
            }
            a = t->anguli[k];
            si (sequens[a] >= ZEPHYRUM)
            {
                redde ZEPHYRUM;
            }
            sequens[a] = t->anguli[_proximus_in_triangulo((s32)k)];
            si (*primus < ZEPHYRUM || a < *primus)
            {
                *primus = a;
            }
            costae++;
        }
    }
    si (costae < III)
    {
        redde ZEPHYRUM;
    }
    a = *primus;
    per (i = ZEPHYRUM; i < costae; i++)
    {
        a = sequens[a];
        si (a < ZEPHYRUM || (a == *primus && i + I != costae))
        {
            redde ZEPHYRUM;
        }
    }
    redde a == *primus ? costae : ZEPHYRUM;
}

/* planum faciei iam ordinatae; omnia puncta data intra id */
interior b32
_planum_ponere (
      constans StereometriaVector* puncta,
                              i32  numerus,
                  CorporaConvexum* c,
                    CorporaFacies* f)
{
        Triplex n;
        Triplex origo;
            f64 longitudo;
            f64 distantia;
            i32 i;

    n.x    = 0.0;
    n.y    = 0.0;
    n.z    = 0.0;
    origo  = _triplex(c->anguli[c->orae[f->initium]]);
    per (i = I; i + I < (i32)f->numerus; i++)
    {
        Triplex q;

        q = _crux(_differentia(_triplex(c->anguli[
            c->orae[f->initium + i]]), origo),
            _differentia(_triplex(c->anguli[
            c->orae[f->initium + i + I]]), origo));
        n.x += q.x;
        n.y += q.y;
        n.z += q.z;
    }
    longitudo = sqrt(_productum(n, n));
    si (!(longitudo > 0.0))
    {
        redde FALSUM;
    }
    n.x          /= longitudo;
    n.y          /= longitudo;
    n.z          /= longitudo;
    f->normalis  = _vector(n);
    n            = _triplex(f->normalis);
    distantia    = _productum(n, origo);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        f64 d;

        d = _productum(n, _triplex(puncta[i]));
        si (d > distantia)
        {
            distantia = d;
        }
    }
    f->distantia = (f32)distantia;
    redde VERUM;
}

/* polygonum ubique ad sinistram flectit, praeter tolerantiam? */
interior b32
_facies_convexa (
    constans CorporaConvexum* c,
      constans CorporaFacies* f,
                         f64  tolerantia)
{
    Triplex n = _triplex(f->normalis);
        i32 i;
        i32 k;

    per (i = ZEPHYRUM; i < (i32)f->numerus; i++)
    {
        Triplex a = _triplex(c->anguli[c->orae[f->initium + i]]);
        Triplex u = _differentia(_triplex(c->anguli[c->orae[f->initium
            + (i + I) % (i32)f->numerus]]), a);
        Triplex m          = _crux(n, u);
            f64 longitudo  = sqrt(_productum(m, m));

        per (k = ZEPHYRUM; k < (i32)f->numerus; k++)
        {
            si (_productum(m, _differentia(_triplex(c->anguli[
                c->orae[f->initium + k]]), a))
                < -tolerantia * longitudo)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* triangula iam in greges divisa in convexum scribere.
 * ARGUMENTUM hic significat: grex @culpa faciem non facit (-I: nescio
 * quis) */
interior CorporaConvexumExitus
_convexum_scribere (
              constans Officina* o,
                            s32  greges,
    constans StereometriaVector* puncta,
                            i32  numerus,
                CorporaConvexum* c,
                            s32* culpa)
{
    s32 sequens[CORPORA_PUNCTA_MAXIMA];
    i32 gradus[CORPORA_PUNCTA_MAXIMA];    /* facies circa angulum */
    s32 novi[CORPORA_PUNCTA_MAXIMA];
    s32 grex;
    s32 primus;
    s32 a;
    i32 costae;
    i32 i;
    i32 k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    memset(gradus, ZEPHYRUM, magnitudo(gradus));
    per (grex = ZEPHYRUM; grex < greges; grex++)
    {
        *culpa = grex;
        si (_orbis_gregis(o, grex, sequens, &primus) == ZEPHYRUM)
        {
            redde CORPORA_CONVEXUM_ARGUMENTUM;
        }
        per (i = ZEPHYRUM; i < o->punctorum; i++)
        {
            si (sequens[i] >= ZEPHYRUM)
            {
                gradus[i]++;
            }
        }
    }
    *culpa = -I;
    /* angulus inter duas facies solas in costa iacet: tollitur */
    per (i = ZEPHYRUM; i < o->punctorum; i++)
    {
        novi[i] = -I;
        si (gradus[i] < III)
        {
            perge;
        }
        si (c->angulorum >= CORPORA_ANGULI_MAXIMI)
        {
            redde CORPORA_CONVEXUM_ANGULI;
        }
        novi[i]                  = (s32)c->angulorum;
        c->anguli[c->angulorum]  = _vector(o->puncta[i]);
        c->angulorum++;
    }
    si (   c->angulorum < IV || greges < IV
        || greges > CORPORA_FACIES_MAXIMAE)
    {
        redde CORPORA_CONVEXUM_ARGUMENTUM;
    }
    per (grex = ZEPHYRUM; grex < greges; grex++)
    {
        CorporaFacies* f = &c->facies[grex];

        *culpa      = grex;
        costae      = _orbis_gregis(o, grex, sequens, &primus);
        f->initium  = (i8)c->orarum;
        a           = primus;
        per (i = ZEPHYRUM; i < costae; i++)
        {
            si (novi[a] >= ZEPHYRUM)
            {
                si (c->orarum >= CORPORA_ORAE_MAXIMAE)
                {
                    redde CORPORA_CONVEXUM_ARGUMENTUM;
                }
                c->orae[c->orarum++] = (i8)novi[a];
            }
            a = sequens[a];
        }
        f->numerus = (i8)(c->orarum - (i32)f->initium);
        si (f->numerus < III || !_planum_ponere(puncta, numerus, c, f)
            || !_facies_convexa(c, f, o->tolerantia * II))
        {
            redde CORPORA_CONVEXUM_ARGUMENTUM;
        }
        c->facierum++;
    }
    /* costae: a -> b (a < b) hic, b -> a in facie altera */
    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        constans CorporaFacies* f = &c->facies[i];

        *culpa = (s32)i;
        per (k = ZEPHYRUM; k < (i32)f->numerus; k++)
        {
             i8 p;
             i8 q;
            i32 m;
            i32 n;
            b32 inventa;

            p = c->orae[f->initium + k];
            q = c->orae[f->initium + (k + I == (i32)f->numerus
                ? ZEPHYRUM : k + I)];
            si (p >= q)
            {
                perge;
            }
            inventa = FALSUM;
            per (m = ZEPHYRUM; m < c->facierum && !inventa; m++)
            {
                constans CorporaFacies* g = &c->facies[m];

                per (n = ZEPHYRUM; n < (i32)g->numerus; n++)
                {
                    si (   c->orae[g->initium + n] == q
                        && c->orae[g->initium + (n + I
                        == (i32)g->numerus ? ZEPHYRUM : n + I)] == p)
                    {
                        CorporaCosta* costa;

                        si (c->costarum >= CORPORA_COSTAE_MAXIMAE)
                        {
                            redde CORPORA_CONVEXUM_ARGUMENTUM;
                        }
                        costa = &c->costae[c->costarum++];
                        costa->a = p;
                        costa->b = q;
                        costa->facies[ZEPHYRUM] = (i8)i;
                        costa->facies[I] = (i8)m;
                        inventa = VERUM;
                        frange;
                    }
                }
            }
            si (!inventa)
            {
                redde CORPORA_CONVEXUM_ARGUMENTUM;
            }
        }
    }
    *culpa = -I;
    /* Euler, et quaeque costa bis percursa */
    si (   c->costarum * II           != c->orarum
        || c->angulorum + c->facierum != c->costarum + II)
    {
        redde CORPORA_CONVEXUM_ARGUMENTUM;
    }
    redde CORPORA_CONVEXUM_BONUM;
}


/* ==================================================
 * CONVEXUM: interfacies
 * ================================================== */

CorporaConvexumExitus
corpora_convexum_struere (
    constans StereometriaVector* puncta,
                            i32  numerus,
                CorporaConvexum* convexum)
{
                 Officina o;
    CorporaConvexumExitus exitus;
                  Triplex imum;
                  Triplex summum;
                  Triplex summa;
                      f64 mensura;
                      s32 culpa;
                      b32 integra;
                      i32 i;

    si (!convexum)
    {
        redde CORPORA_CONVEXUM_ARGUMENTUM;
    }
    memset(convexum, ZEPHYRUM, magnitudo(*convexum));
    si (   !puncta || numerus == ZEPHYRUM
        || numerus > CORPORA_PUNCTA_MAXIMA)
    {
        redde CORPORA_CONVEXUM_ARGUMENTUM;
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        si (!_vector_finitus(puncta[i]))
        {
            redde CORPORA_CONVEXUM_NON_FINITUM;
        }
    }
    imum    = _triplex(puncta[ZEPHYRUM]);
    summum  = imum;
    per (i = I; i < numerus; i++)
    {
        Triplex p = _triplex(puncta[i]);

        imum.x    = p.x < imum.x ? p.x : imum.x;
        imum.y    = p.y < imum.y ? p.y : imum.y;
        imum.z    = p.z < imum.z ? p.z : imum.z;
        summum.x  = p.x > summum.x ? p.x : summum.x;
        summum.y  = p.y > summum.y ? p.y : summum.y;
        summum.z  = p.z > summum.z ? p.z : summum.z;
    }
    summum   = _differentia(summum, imum);
    mensura  = summum.x > summum.y ? summum.x : summum.y;
    mensura  = summum.z > mensura ? summum.z : mensura;
    si (numerus < IV)
    {
        redde CORPORA_CONVEXUM_TENUE;
    }
    si (mensura < MENSURA_MINIMA || mensura > MENSURA_MAXIMA)
    {
        redde CORPORA_CONVEXUM_MENSURA;
    }
    o.tolerantia    = mensura * TOLERANTIA;
    o.rotundatio    = mensura * ROTUNDATIO;
    o.triangulorum  = ZEPHYRUM;
    _puncta_coniungere(&o, puncta, numerus);
    si (!_triangula_struere(&o, mensura * CRASSITUDO_MINIMA))
    {
        redde CORPORA_CONVEXUM_TENUE;
    }
    /* grex qui faciem simplicem et convexam non facit solvitur: semen
     * eius posthac solum stat. Omnia sola: triangula ipsa, quae
     * semper valent */
    per (;;)
    {
        exitus = _convexum_scribere(&o, _greges_facere(&o,
            o.tolerantia * 2.0), puncta, numerus, convexum, &culpa);
        si (exitus != CORPORA_CONVEXUM_ARGUMENTUM)
        {
            frange;
        }
        si (   culpa >= ZEPHYRUM
            && !o.triangula[o.semina[culpa]].solum)
        {
            o.triangula[o.semina[culpa]].solum = VERUM;
            perge;
        }
        integra = FALSUM;
        per (i = ZEPHYRUM; i < o.triangulorum; i++)
        {
            si (o.triangula[i].vivum && !o.triangula[i].solum)
            {
                o.triangula[i].solum  = VERUM;
                integra               = VERUM;
            }
        }
        si (!integra)
        {
            frange;
        }
    }
    si (exitus != CORPORA_CONVEXUM_BONUM)
    {
        memset(convexum, ZEPHYRUM, magnitudo(*convexum));
        redde exitus == CORPORA_CONVEXUM_ARGUMENTUM
            ? CORPORA_CONVEXUM_TENUE : exitus;
    }
    summa.x = 0.0;
    summa.y = 0.0;
    summa.z = 0.0;
    per (i = ZEPHYRUM; i < convexum->angulorum; i++)
    {
        summa.x += (f64)convexum->anguli[i].x;
        summa.y += (f64)convexum->anguli[i].y;
        summa.z += (f64)convexum->anguli[i].z;
    }
    summa.x            /= (f64)convexum->angulorum;
    summa.y            /= (f64)convexum->angulorum;
    summa.z            /= (f64)convexum->angulorum;
    convexum->medium   = _vector(summa);
    convexum->mensura  = (f32)mensura;
    redde CORPORA_CONVEXUM_BONUM;
}

CorporaConvexumExitus
corpora_convexum_capsa (
    StereometriaVector  dimidium,
       CorporaConvexum* convexum)
{
    StereometriaVector puncta[VIII];
                   i32 i;

    per (i = ZEPHYRUM; i < VIII; i++)
    {
        puncta[i].x = (i & I) ? dimidium.x : -dimidium.x;
        puncta[i].y = (i & II) ? dimidium.y : -dimidium.y;
        puncta[i].z = (i & IV) ? dimidium.z : -dimidium.z;
    }
    redde corpora_convexum_struere(puncta, VIII, convexum);
}

constans character*
corpora_convexum_causa (
    CorporaConvexumExitus exitus)
{
    commutatio (exitus)
    {
        casus CORPORA_CONVEXUM_BONUM:
            redde "bonum";
        casus CORPORA_CONVEXUM_ARGUMENTUM:
            redde "argumentum pravum aut puncta nimis multa";
        casus CORPORA_CONVEXUM_NON_FINITUM:
            redde "coordinata non finita";
        casus CORPORA_CONVEXUM_MENSURA:
            redde "nimis parvum aut nimis magnum";
        casus CORPORA_CONVEXUM_TENUE:
            redde "puncta fere in puncto, linea aut plano uno";
        casus CORPORA_CONVEXUM_ANGULI:
            redde "anguli nimis multi";
        ordinarius:
            redde "causa ignota";
    }
}

i32
corpora_convexum_extremus (
    constans CorporaConvexum* convexum,
          StereometriaVector  directio)
{
    f32 maximum;
    i32 extremus;
    i32 i;

    extremus  = ZEPHYRUM;
    maximum   = stereometria_productum(convexum->anguli[ZEPHYRUM],
        directio);
    per (i = I; i < convexum->angulorum; i++)
    {
        f32 d;

        d = stereometria_productum(convexum->anguli[i], directio);
        si (d > maximum)
        {
            maximum   = d;
            extremus  = i;
        }
    }
    redde extremus;
}


/* ==================================================
 * FORMAE
 * ================================================== */

CorporaForma
corpora_forma_sphaera (
    StereometriaVector centrum,
                   f32 radius)
{
    CorporaForma f;

    f.genus     = CORPORA_SPHAERA;
    f.a         = centrum;
    f.b         = centrum;
    f.radius    = radius;
    f.convexum  = NIHIL;
    redde f;
}

CorporaForma
corpora_forma_capsula (
    StereometriaVector a,
    StereometriaVector b,
                   f32 radius)
{
    CorporaForma f;

    f.genus     = CORPORA_CAPSULA;
    f.a         = a;
    f.b         = b;
    f.radius    = radius;
    f.convexum  = NIHIL;
    redde f;
}

CorporaForma
corpora_forma_convexum (
    constans CorporaConvexum* convexum)
{
    CorporaForma f;

    f.genus     = CORPORA_CONVEXUM;
    f.a         = stereometria_vector(0.0f, 0.0f, 0.0f);
    f.b         = f.a;
    f.radius    = 0.0f;
    f.convexum  = convexum;
    redde f;
}

b32
corpora_forma_valida (
    constans CorporaForma* forma)
{
    si (!forma)
    {
        redde FALSUM;
    }
    si (forma->genus == CORPORA_CONVEXUM)
    {
        redde forma->convexum && forma->convexum->angulorum >= IV;
    }
    redde (forma->genus == CORPORA_SPHAERA
        || forma->genus == CORPORA_CAPSULA)
        && _vector_finitus(forma->a) && _vector_finitus(forma->b)
        && _finitus(forma->radius) && forma->radius > 0.0f;
}

interior vacuum
_capsam_extendere (
          CorporaCapsa* capsa,
    StereometriaVector  p)
{
    capsa->imum.x    = p.x < capsa->imum.x ? p.x : capsa->imum.x;
    capsa->imum.y    = p.y < capsa->imum.y ? p.y : capsa->imum.y;
    capsa->imum.z    = p.z < capsa->imum.z ? p.z : capsa->imum.z;
    capsa->summum.x  = p.x > capsa->summum.x ? p.x : capsa->summum.x;
    capsa->summum.y  = p.y > capsa->summum.y ? p.y : capsa->summum.y;
    capsa->summum.z  = p.z > capsa->summum.z ? p.z : capsa->summum.z;
}

/* numeri quattuor primum inter se, bini deinde */
interior f32
_minimum_quaternae (
    Quaterna q)
{
    f32 e[IV];

    QUATERNA_SCRIBERE(e, q);
    e[ZEPHYRUM]  = e[I] < e[ZEPHYRUM] ? e[I] : e[ZEPHYRUM];
    e[II]        = e[III] < e[II] ? e[III] : e[II];
    redde e[II] < e[ZEPHYRUM] ? e[II] : e[ZEPHYRUM];
}

interior f32
_maximum_quaternae (
    Quaterna q)
{
    f32 e[IV];

    QUATERNA_SCRIBERE(e, q);
    e[ZEPHYRUM]  = e[I] > e[ZEPHYRUM] ? e[I] : e[ZEPHYRUM];
    e[II]        = e[III] > e[II] ? e[III] : e[II];
    redde e[II] > e[ZEPHYRUM] ? e[II] : e[ZEPHYRUM];
}

/* capsa angulorum versorum, quattuor simul: computatio eadem quam
 * corpora_situs_punctum facit, eodem ordine. Inter 0 et -0 aequales
 * alterutrum manet: margo addita discrimen tollit */
interior CorporaCapsa
_capsa_convexi (
    constans CorporaConvexum* c,
       constans CorporaSitus* situs)
{
    CorporaCapsa capsa;
             f32 x[CORPORA_ANGULI_MAXIMI + III];
             f32 y[CORPORA_ANGULI_MAXIMI + III];
             f32 z[CORPORA_ANGULI_MAXIMI + III];
        Quaterna u_x   = QUATERNA_OMNIA(situs->versio.x);
        Quaterna u_y   = QUATERNA_OMNIA(situs->versio.y);
        Quaterna u_z   = QUATERNA_OMNIA(situs->versio.z);
        Quaterna w    = QUATERNA_OMNIA(situs->versio.w);
        Quaterna p_x   = QUATERNA_OMNIA(situs->positio.x);
        Quaterna p_y   = QUATERNA_OMNIA(situs->positio.y);
        Quaterna p_z   = QUATERNA_OMNIA(situs->positio.z);
        Quaterna duo  = QUATERNA_OMNIA(2.0f);
        Quaterna imum[III];
        Quaterna summum[III];
             i32 n     = c->angulorum;
             i32 i;

    per (i = ZEPHYRUM; i < n; i++)
    {
        x[i] = c->anguli[i].x;
        y[i] = c->anguli[i].y;
        z[i] = c->anguli[i].z;
    }
    /* ultimus repetitur: capsam non mutat */
    per (; i % IV != ZEPHYRUM; i++)
    {
        x[i] = x[n - I];
        y[i] = y[n - I];
        z[i] = z[n - I];
    }
    n = i;
    per (i = ZEPHYRUM; i < n; i += IV)
    {
        Quaterna v_x = QUATERNA_LEGERE(&x[i]);
        Quaterna v_y = QUATERNA_LEGERE(&y[i]);
        Quaterna v_z = QUATERNA_LEGERE(&z[i]);
        Quaterna t_x  = QUATERNA_MULTIPLICARE(QUATERNA_SUBTRAHERE(
            QUATERNA_MULTIPLICARE(u_y, v_z),
            QUATERNA_MULTIPLICARE(u_z, v_y)), duo);
        Quaterna t_y  = QUATERNA_MULTIPLICARE(QUATERNA_SUBTRAHERE(
            QUATERNA_MULTIPLICARE(u_z, v_x),
            QUATERNA_MULTIPLICARE(u_x, v_z)), duo);
        Quaterna t_z  = QUATERNA_MULTIPLICARE(QUATERNA_SUBTRAHERE(
            QUATERNA_MULTIPLICARE(u_x, v_y),
            QUATERNA_MULTIPLICARE(u_y, v_x)), duo);

        v_x = QUATERNA_ADDERE(QUATERNA_ADDERE(QUATERNA_ADDERE(v_x,
            QUATERNA_MULTIPLICARE(t_x, w)), QUATERNA_SUBTRAHERE(
            QUATERNA_MULTIPLICARE(u_y, t_z),
            QUATERNA_MULTIPLICARE(u_z, t_y))), p_x);
        v_y = QUATERNA_ADDERE(QUATERNA_ADDERE(QUATERNA_ADDERE(v_y,
            QUATERNA_MULTIPLICARE(t_y, w)), QUATERNA_SUBTRAHERE(
            QUATERNA_MULTIPLICARE(u_z, t_x),
            QUATERNA_MULTIPLICARE(u_x, t_z))), p_y);
        v_z = QUATERNA_ADDERE(QUATERNA_ADDERE(QUATERNA_ADDERE(v_z,
            QUATERNA_MULTIPLICARE(t_z, w)), QUATERNA_SUBTRAHERE(
            QUATERNA_MULTIPLICARE(u_x, t_y),
            QUATERNA_MULTIPLICARE(u_y, t_x))), p_z);
        si (i == ZEPHYRUM)
        {
            imum[ZEPHYRUM]    = v_x;
            imum[I]           = v_y;
            imum[II]          = v_z;
            summum[ZEPHYRUM]  = v_x;
            summum[I]         = v_y;
            summum[II]        = v_z;
            perge;
        }
        imum[ZEPHYRUM]    = QUATERNA_MINIMA(v_x, imum[ZEPHYRUM]);
        imum[I]           = QUATERNA_MINIMA(v_y, imum[I]);
        imum[II]          = QUATERNA_MINIMA(v_z, imum[II]);
        summum[ZEPHYRUM]  = QUATERNA_MAXIMA(v_x, summum[ZEPHYRUM]);
        summum[I]         = QUATERNA_MAXIMA(v_y, summum[I]);
        summum[II]        = QUATERNA_MAXIMA(v_z, summum[II]);
    }
    capsa.imum.x    = _minimum_quaternae(imum[ZEPHYRUM]);
    capsa.imum.y    = _minimum_quaternae(imum[I]);
    capsa.imum.z    = _minimum_quaternae(imum[II]);
    capsa.summum.x  = _maximum_quaternae(summum[ZEPHYRUM]);
    capsa.summum.y  = _maximum_quaternae(summum[I]);
    capsa.summum.z  = _maximum_quaternae(summum[II]);
    redde capsa;
}

CorporaCapsa
corpora_forma_capsa (
    constans CorporaForma* forma,
    constans CorporaSitus* situs,
                      f32  margo)
{
    CorporaCapsa capsa;
             f32 r;

    si (forma->genus == CORPORA_CONVEXUM)
    {
        capsa = _capsa_convexi(forma->convexum, situs);
    }
    alioquin
    {
        capsa.imum    = corpora_situs_punctum(situs, forma->a);
        capsa.summum  = capsa.imum;
        _capsam_extendere(&capsa, corpora_situs_punctum(situs,
            forma->b));
    }
    r               = forma->radius + margo;
    capsa.imum.x    -= r;
    capsa.imum.y    -= r;
    capsa.imum.z    -= r;
    capsa.summum.x  += r;
    capsa.summum.y  += r;
    capsa.summum.z  += r;
    redde capsa;
}


/* ==================================================
 * MOLES
 * ================================================== */

/* moles in f64: volumen et momenta secunda (quadrata x y z,
 * producta x y, x z, y z) */
nomen structura {
        f64 volumen;
    Triplex centrum;      /* volumine multiplicatum */
        f64 secunda[VI];
} Momenta;

/* pyramis ab origine ad a, b, c */
interior vacuum
_momenta_pyramidis (
    Momenta* m,
    Triplex  a,
    Triplex  b,
    Triplex  c)
{
    Triplex s;
        f64 d;
        f64 q;

    d             = _productum(a, _crux(b, c));
    q             = d / 120.0;
    s.x           = a.x + b.x + c.x;
    s.y           = a.y + b.y + c.y;
    s.z           = a.z + b.z + c.z;
    m->volumen    += d / 6.0;
    m->centrum.x  += d / 24.0 * s.x;
    m->centrum.y  += d / 24.0 * s.y;
    m->centrum.z  += d / 24.0 * s.z;
    m->secunda[ZEPHYRUM] += q * (s.x * s.x + a.x * a.x + b.x * b.x
        + c.x * c.x);
    m->secunda[I]        += q * (s.y * s.y + a.y * a.y + b.y * b.y
        + c.y * c.y);
    m->secunda[II]       += q * (s.z * s.z + a.z * a.z + b.z * b.z
        + c.z * c.z);
    m->secunda[III]      += q * (s.x * s.y + a.x * a.y + b.x * b.y
        + c.x * c.y);
    m->secunda[IV]       += q * (s.x * s.z + a.x * a.z + b.x * b.z
        + c.x * c.z);
    m->secunda[V]        += q * (s.y * s.z + a.y * a.z + b.y * b.z
        + c.y * c.z);
}

interior vacuum
_inertiam_ponere (
    StereometriaTernaria* t,
                     f64  secunda_x,
                     f64  secunda_y,
                     f64  secunda_z,
                     f64  mixta_z,
                     f64  mixta_y,
                     f64  mixta_x)
{
    t->e[ZEPHYRUM]  = (f32)secunda_x;
    t->e[I]         = (f32)mixta_z;
    t->e[II]        = (f32)mixta_y;
    t->e[III]       = (f32)mixta_z;
    t->e[IV]        = (f32)secunda_y;
    t->e[V]         = (f32)mixta_x;
    t->e[VI]        = (f32)mixta_y;
    t->e[VII]       = (f32)mixta_x;
    t->e[VIII]      = (f32)secunda_z;
}

interior vacuum
_moles_convexi (
    constans CorporaConvexum* c,
                         f64  densitas,
                CorporaMoles* moles)
{
    Momenta m;
    Triplex medium;
    Triplex g;
        f64 secunda_x;
        f64 secunda_y;
        f64 secunda_z;
        i32 i;
        i32 k;

    memset(&m, ZEPHYRUM, magnitudo(m));
    medium = _triplex(c->medium);
    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        constans CorporaFacies* f = &c->facies[i];
                       Triplex  a;

        a = _differentia(_triplex(c->anguli[c->orae[f->initium]]),
            medium);
        per (k = I; k + I < (i32)f->numerus; k++)
        {
            _momenta_pyramidis(&m, a, _differentia(_triplex(
                c->anguli[c->orae[f->initium + k]]), medium),
                _differentia(_triplex(c->anguli[c->orae[f->initium
                + k + I]]), medium));
        }
    }
    g.x        = m.centrum.x / m.volumen;
    g.y        = m.centrum.y / m.volumen;
    g.z        = m.centrum.z / m.volumen;
    secunda_x  = m.secunda[ZEPHYRUM] - m.volumen * g.x * g.x;
    secunda_y  = m.secunda[I] - m.volumen * g.y * g.y;
    secunda_z  = m.secunda[II] - m.volumen * g.z * g.z;
    _inertiam_ponere(&moles->inertia,
        densitas * (secunda_y + secunda_z),
        densitas * (secunda_x + secunda_z),
        densitas * (secunda_x + secunda_y),
        -densitas * (m.secunda[III] - m.volumen * g.x * g.y),
        -densitas * (m.secunda[IV] - m.volumen * g.x * g.z),
        -densitas * (m.secunda[V] - m.volumen * g.y * g.z));
    moles->moles    = (f32)(densitas * m.volumen);
    g.x             += medium.x;
    g.y             += medium.y;
    g.z             += medium.z;
    moles->centrum  = _vector(g);
}

/* capsula; sphaera est capsula altitudinis nullae */
interior vacuum
_moles_capsulae (
    constans CorporaForma* f,
                      f64  densitas,
             CorporaMoles* moles)
{
    Triplex a;
    Triplex u;
        f64 r;
        f64 h;
        f64 cylindri;
        f64 globi;
        f64 circa_axem;
        f64 transversa;
        f64 d;

    a = _triplex(f->a);
    u = _differentia(_triplex(f->b), a);
    r = (f64)f->radius;
    h = sqrt(_productum(u, u));
    moles->centrum = stereometria_vector(
        (f32)(a.x + u.x * 0.5),
        (f32)(a.y + u.y * 0.5),
        (f32)(a.z + u.z * 0.5));
    si (h > 0.0)
    {
        u.x /= h;
        u.y /= h;
        u.z /= h;
    }
    cylindri    = densitas * PI_DUPLEX * r * r * h;
    globi       = densitas * PI_DUPLEX * r * r * r * 4.0 / 3.0;
    circa_axem  = cylindri * r * r * 0.5 + globi * r * r * 0.4;
    transversa  = cylindri * (h * h / 12.0 + r * r * 0.25)
        + globi * (r * r * 0.4 + h * h * 0.25 + h * r * 0.375);
    d             = circa_axem - transversa;
    moles->moles  = (f32)(cylindri + globi);
    _inertiam_ponere(&moles->inertia,
        transversa + d * u.x * u.x,
        transversa + d * u.y * u.y,
        transversa + d * u.z * u.z,
        d * u.x * u.y,
        d * u.x * u.z,
        d * u.y * u.z);
}

b32
corpora_moles_formae (
    constans CorporaForma* forma,
                      f32  densitas,
             CorporaMoles* moles)
{
    si (!moles)
    {
        redde FALSUM;
    }
    memset(moles, ZEPHYRUM, magnitudo(*moles));
    si (   !corpora_forma_valida(forma) || !_finitus(densitas)
        || !(densitas > 0.0f))
    {
        redde FALSUM;
    }
    si (forma->genus == CORPORA_CONVEXUM)
    {
        _moles_convexi(forma->convexum, (f64)densitas, moles);
    }
    alioquin
    {
        _moles_capsulae(forma, (f64)densitas, moles);
    }
    redde VERUM;
}

CorporaMoles
corpora_moles_locare (
    constans CorporaMoles* moles,
    constans CorporaSitus* situs)
{
            CorporaMoles m;
    StereometriaTernaria r;

    r          = stereometria_ternaria_ex_quaternione(situs->versio);
    m.moles    = moles->moles;
    m.centrum  = corpora_situs_punctum(situs, moles->centrum);
    m.inertia  = stereometria_ternaria_multiplicare(
        stereometria_ternaria_multiplicare(r, moles->inertia),
        stereometria_ternaria_transponere(r));
    /* rotundatio symmetriam non laedat */
    m.inertia.e[I]   = m.inertia.e[III];
    m.inertia.e[II]  = m.inertia.e[VI];
    m.inertia.e[V]   = m.inertia.e[VII];
    redde m;
}

b32
corpora_moles_componere (
    constans CorporaMoles* partes,
                      i32  numerus,
             CorporaMoles* tota)
{
    Triplex g;
        f64 summa;
        f64 e[VI];
        i32 i;

    si (!tota)
    {
        redde FALSUM;
    }
    memset(tota, ZEPHYRUM, magnitudo(*tota));
    si (!partes)
    {
        redde FALSUM;
    }
    g.x    = 0.0;
    g.y    = 0.0;
    g.z    = 0.0;
    summa  = 0.0;
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        f64 m = (f64)partes[i].moles;

        summa  += m;
        g.x    += m * (f64)partes[i].centrum.x;
        g.y    += m * (f64)partes[i].centrum.y;
        g.z    += m * (f64)partes[i].centrum.z;
    }
    si (!(summa > 0.0))
    {
        redde FALSUM;
    }
    g.x /= summa;
    g.y /= summa;
    g.z /= summa;
    memset(e, ZEPHYRUM, magnitudo(e));
    per (i = ZEPHYRUM; i < numerus; i++)
    {
         constans f32* t = partes[i].inertia.e;
              Triplex  d = _differentia(_triplex(partes[i].centrum), g);
                  f64  m = (f64)partes[i].moles;

        e[ZEPHYRUM]  += (f64)t[ZEPHYRUM] + m * (d.y * d.y + d.z * d.z);
        e[I]         += (f64)t[IV] + m * (d.x * d.x + d.z * d.z);
        e[II]        += (f64)t[VIII] + m * (d.x * d.x + d.y * d.y);
        e[III]       += (f64)t[III] - m * d.x * d.y;
        e[IV]        += (f64)t[VI] - m * d.x * d.z;
        e[V]         += (f64)t[VII] - m * d.y * d.z;
    }
    tota->moles    = (f32)summa;
    tota->centrum  = _vector(g);
    _inertiam_ponere(&tota->inertia, e[ZEPHYRUM], e[I], e[II], e[III],
        e[IV], e[V]);
    redde VERUM;
}
