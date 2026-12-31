/* areolae.c - vide areolae.h */

#include "areolae.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define ANGULI_MAXIMI   96       /* areolae unius, dum secatur */
#define CRATIS          96       /* puncta per latus: area aestimatur */
#define TENTAMINA       64       /* punctum intra formam quaerendum */
#define FASCIAE         64       /* lineae formae per altitudinem */
#define SECTIONES_ORAE  48
#define PARTES_SPATII   6.0      /* lineae orae per spatium medium */
#define PARVUM          1.0e-9

/* linea orae: dextrorsum ab a ad b eunti forma a SINISTRA (orbis
 * positivus) */
nomen structura {
    AreolaePunctum a;
    AreolaePunctum b;
} Linea;

structura AreolaeForma {
    Piscina* piscina;
      Linea* lineae;
        i32  numerus;
        i32  capacitas;
};

nomen structura {
    AreolaePunctum locus;
               f64 pondus;
               b32 gravis;
} Sedes;

/* polygonum convexum; signa[k]: quid ultra latus k ad k + I iaceat */
nomen structura {
    AreolaePunctum puncta[ANGULI_MAXIMI];
               s32 signa[ANGULI_MAXIMI];
               i32 numerus;
} Cella;

nomen structura {
         Piscina* piscina;
           Sedes* sedes;
             i32  numerus;
           Linea* ora;             /* ora vera, minute divisa */
             i32  orae;
  AreolaePunctum  imum;
  AreolaePunctum  summum;
             f64  spatium;
           Linea* in_fasciis;      /* lineae formae, per fascias */
             i32  fasciae[FASCIAE + I];
             f64  per_fasciam;
} Opus;


/* ==================================================
 * Forma
 * ================================================== */

AreolaeForma*
areolae_formam_creare (
    Piscina* piscina)
{
    AreolaeForma* f = (AreolaeForma*)piscina_allocare_ordinatum(piscina,
        magnitudo(*f), VIII);

    si (f)
    {
        memset(f, ZEPHYRUM, magnitudo(*f));
        f->piscina = piscina;
    }
    redde f;
}

b32
areolae_ambitum_addere (
      AreolaeForma* forma,
      constans f64* puncta,
               i32  numerus,
    AreolaeAmbitus  genus)
{
    f64 area = 0.0;
    b32 inverte;
    i32 k;

    si (!forma || numerus < III)
    {
        redde FALSUM;
    }
    si (forma->numerus + numerus > forma->capacitas)
    {
          i32  capacitas = (forma->numerus + numerus) * II;
        Linea* novae     = (Linea*)piscina_allocare_ordinatum(
            forma->piscina, capacitas * magnitudo(Linea), VIII);

        si (!novae)
        {
            redde FALSUM;
        }
        si (forma->numerus > ZEPHYRUM)
        {
            memcpy(novae, forma->lineae, forma->numerus
                * magnitudo(Linea));
        }
        forma->lineae     = novae;
        forma->capacitas  = capacitas;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans f64* p = puncta + k * II;
        constans f64* q = puncta + ((k + I) % numerus) * II;

        area += p[ZEPHYRUM] * q[I] - q[ZEPHYRUM] * p[I];
    }
    inverte = genus == AREOLAE_ADDIT ? area < 0.0
        : genus == AREOLAE_TOLLIT ? area > 0.0
        : genus == AREOLAE_INVERSUS;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans f64* p = puncta + k * II;
        constans f64* q = puncta + ((k + I) % numerus) * II;
               Linea* l;

        si (p[ZEPHYRUM] == q[ZEPHYRUM] && p[I] == q[I])
        {
            perge;
        }
        l       = &forma->lineae[forma->numerus++];
        l->a.x  = inverte ? q[ZEPHYRUM] : p[ZEPHYRUM];
        l->a.y  = inverte ? q[I] : p[I];
        l->b.x  = inverte ? p[ZEPHYRUM] : q[ZEPHYRUM];
        l->b.y  = inverte ? p[I] : q[I];
    }
    redde VERUM;
}

interior b32
_intra_lineas (
    constans Linea* lineae,
               i32  numerus,
               f64  x,
               f64  y)
{
    s32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Linea* l = &lineae[k];

        si ((l->a.y <= y) != (l->b.y <= y))
        {
            f64 latus = (l->b.x - l->a.x) * (y - l->a.y)
                - (x - l->a.x) * (l->b.y - l->a.y);

            si (l->b.y > l->a.y && latus > 0.0)
            {
                summa++;
            }
            alioquin si (l->b.y < l->a.y && latus < 0.0)
            {
                summa--;
            }
        }
    }
    redde summa == I;
}

b32
areolae_intra (
    constans AreolaeForma* forma,
                      f64  x,
                      f64  y)
{
    redde _intra_lineas(forma->lineae, forma->numerus, x, y);
}

AreolaeMores
areolae_mores_ordinarii (
    i64 semen,
    i32 numerus)
{
    AreolaeMores m;

    m.semen             = semen;
    m.numerus           = numerus;
    m.graves            = 0.0;
    m.gravitas          = 0.6;
    m.candidata         = XXIV;
    m.gradus_punctorum  = III;
    m.gradus_angulorum  = VI;
    m.limes_minimus     = 0.12;
    redde m;
}


/* ==================================================
 * Cella: polygonum convexum secandum
 * ================================================== */

/* servatur pars ubi nx * x + ny * y <= c; latus novum @signum fert */
interior vacuum
_secare (
    Cella* cella,
      f64  nx,
      f64  ny,
      f64  c,
      s32  signum)
{
    Cella nova;
      i32 k;
      b32 secat = FALSUM;

    per (k = ZEPHYRUM; k < cella->numerus && !secat; k++)
    {
        secat = nx * cella->puncta[k].x + ny * cella->puncta[k].y > c;
    }
    si (!secat || cella->numerus + II > ANGULI_MAXIMI)
    {
        redde;
    }
    nova.numerus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < cella->numerus; k++)
    {
        AreolaePunctum p = cella->puncta[k];
        AreolaePunctum q = cella->puncta[(k + I) % cella->numerus];
                   f64 a = nx * p.x + ny * p.y - c;
                   f64 b = nx * q.x + ny * q.y - c;

        si (a <= 0.0)
        {
            nova.puncta[nova.numerus]   = p;
            nova.signa[nova.numerus++]  = cella->signa[k];
        }
        si ((a <= 0.0) != (b <= 0.0))
        {
            f64 t = a / (a - b);

            nova.puncta[nova.numerus].x = p.x + (q.x - p.x) * t;
            nova.puncta[nova.numerus].y = p.y + (q.y - p.y) * t;
            /* exiens: latus novum incipit; intrans: latus vetus */
            nova.signa[nova.numerus++]   = a <= 0.0 ? signum
                : cella->signa[k];
        }
    }
    *cella = nova;
}

/* quadratum distantiae maximae a (x, y) ad angulum */
interior f64
_radius_quadratus (
    constans Cella* cella,
               f64  x,
               f64  y)
{
    f64 maximus = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < cella->numerus; k++)
    {
        f64 dx = cella->puncta[k].x - x;
        f64 dy = cella->puncta[k].y - y;

        maximus = dx * dx + dy * dy > maximus ? dx * dx + dy * dy
            : maximus;
    }
    redde maximus;
}

interior vacuum
_capsam_facere (
    constans Opus* o,
            Cella* cella)
{
    i32 k;

    cella->numerus      = IV;
    cella->puncta[0].x  = o->imum.x;
    cella->puncta[0].y  = o->imum.y;
    cella->puncta[1].x  = o->summum.x;
    cella->puncta[1].y  = o->imum.y;
    cella->puncta[2].x  = o->summum.x;
    cella->puncta[2].y  = o->summum.y;
    cella->puncta[3].x  = o->imum.x;
    cella->puncta[3].y  = o->summum.y;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        cella->signa[k] = AREOLAE_EXTRA;
    }
}

/* pars plani sedi @i propior quam ceteris */
interior vacuum
_cellam_dividere (
    constans Opus* o,
              i32  i,
            Cella* cella)
{
    constans Sedes* s = &o->sedes[i];
               f64  radius;
               i32  j;

    _capsam_facere(o, cella);
    radius = _radius_quadratus(cella, s->locus.x, s->locus.y);
    per (j = ZEPHYRUM; j < o->numerus && cella->numerus >= III; j++)
    {
        constans Sedes* t   = &o->sedes[j];
                   f64  dx  = t->locus.x - s->locus.x;
                   f64  dy  = t->locus.y - s->locus.y;
                   f64  qq  = dx * dx + dy * dy;
                   f64  h   = (qq + s->pondus - t->pondus) * 0.5;

        /* planum ultra angulum remotissimum: nihil secat */
        si (j == i || qq <= 0.0 || (h > 0.0 && h * h >= radius * qq))
        {
            perge;
        }
        _secare(cella, dx, dy, h + dx * s->locus.x + dy * s->locus.y,
            (s32)j);
        radius = _radius_quadratus(cella, s->locus.x, s->locus.y);
    }
}

/* pars lineae intra cellam; FALSUM: extra aut in latere tantum.
 * *distantia: quadratum a (x, y) ad partem illam */
interior b32
_lineam_attingit (
    constans Cella* cella,
    constans Linea* l,
               f64  parvum,
               f64  x,
               f64  y,
               f64* distantia)
{
    f64 t0 = 0.0;
    f64 t1 = 1.0;
    f64 dx = l->b.x - l->a.x;
    f64 dy = l->b.y - l->a.y;
    f64 t;
    i32 k;

    per (k = ZEPHYRUM; k < cella->numerus; k++)
    {
        AreolaePunctum p   = cella->puncta[k];
        AreolaePunctum q   = cella->puncta[(k + I) % cella->numerus];
                   f64 ex  = q.x - p.x;
                   f64 ey  = q.y - p.y;
                   f64 el  = sqrt(ex * ex + ey * ey);
                   f64 a;
                   f64 b;

        si (el <= PARVUM)
        {
            perge;
        }
        /* cella orbe positivo: intus a sinistra, ultra parvum */
        a = (ex * (l->a.y - p.y) - ey * (l->a.x - p.x)) / el - parvum;
        b = (ex * (l->b.y - p.y) - ey * (l->b.x - p.x)) / el - parvum;
        si (a <= 0.0 && b <= 0.0)
        {
            redde FALSUM;
        }
        si (a < 0.0)
        {
            t   = a / (a - b);
            t0  = t > t0 ? t : t0;
        }
        alioquin si (b < 0.0)
        {
            t   = a / (a - b);
            t1  = t < t1 ? t : t1;
        }
    }
    si (t0 >= t1)
    {
        redde FALSUM;
    }
    t = ((x - l->a.x) * dx + (y - l->a.y) * dy) / (dx * dx + dy * dy);
    t = t < t0 ? t0 : t > t1 ? t1 : t;
    dx = l->a.x + dx * t - x;
    dy = l->a.y + dy * t - y;
    *distantia = dx * dx + dy * dy;
    redde VERUM;
}

/* cellam ora formae finire: linea proxima prima, donec nulla intra
 * cellam currat */
interior vacuum
_ora_secare (
    constans Opus* o,
              f64  x,
              f64  y,
            Cella* cella)
{
    f64 parvum = o->spatium * 1.0e-6;
    i32 gradus;

    per (gradus = ZEPHYRUM; gradus < SECTIONES_ORAE
        && cella->numerus >= III; gradus++)
    {
        constans Linea* proxima  = NIHIL;
                   f64  minima   = 0.0;
                   f64  radius   = _radius_quadratus(cella, x, y);
                   i32  k;

        per (k = ZEPHYRUM; k < o->orae; k++)
        {
            constans Linea* l   = &o->ora[k];
                       f64  mx  = (l->a.x + l->b.x) * 0.5 - x;
                       f64  my  = (l->a.y + l->b.y) * 0.5 - y;
                       f64  r   = o->spatium / PARTES_SPATII;
                       f64  d;

            /* linea longius quam angulus remotissimus: (a + b)^2 <=
             * 2 a^2 + 2 b^2 */
            si (   mx * mx + my * my > II * (radius + r * r)
                || !_lineam_attingit(cella, l, parvum, x, y, &d)
                || (l->b.x - l->a.x) * (y - l->a.y)
                    <= (x - l->a.x) * (l->b.y - l->a.y))
            {
                perge;
            }
            si (!proxima || d < minima)
            {
                proxima  = l;
                minima   = d;
            }
        }
        si (!proxima)
        {
            redde;
        }
        {
            f64 nx = proxima->b.y - proxima->a.y;
            f64 ny = proxima->a.x - proxima->b.x;

            _secare(cella, nx, ny, nx * proxima->a.x
                + ny * proxima->a.y,
                AREOLAE_EXTRA);
        }
    }
}

/* medium areae; FALSUM: area nulla */
interior b32
_centrum (
    constans AreolaePunctum* p,
                        i32  n,
             AreolaePunctum* centrum,
                        f64* area)
{
    f64 summa  = 0.0;
    f64 sx     = 0.0;
    f64 sy     = 0.0;
    i32 k;

    per (k = I; k + I < n; k++)
    {
        f64 ax  = p[k].x - p[0].x;
        f64 ay  = p[k].y - p[0].y;
        f64 bx  = p[k + I].x - p[0].x;
        f64 by  = p[k + I].y - p[0].y;
        f64 a   = ax * by - bx * ay;

        summa  += a;
        sx     += (ax + bx) * a;
        sy     += (ay + by) * a;
    }
    *area = summa * 0.5;
    si (summa <= 0.0)
    {
        redde FALSUM;
    }
    centrum->x = p[0].x + sx / (3.0 * summa);
    centrum->y = p[0].y + sy / (3.0 * summa);
    redde VERUM;
}


/* ==================================================
 * Puncta spargere
 * ================================================== */

interior vacuum
_fines_quaerere (
    constans AreolaeForma* forma,
                     Opus* o)
{
    i32 k;

    o->imum = o->summum = forma->lineae[0].a;
    per (k = ZEPHYRUM; k < forma->numerus; k++)
    {
        AreolaePunctum p = forma->lineae[k].a;

        o->imum.x    = p.x < o->imum.x ? p.x : o->imum.x;
        o->imum.y    = p.y < o->imum.y ? p.y : o->imum.y;
        o->summum.x  = p.x > o->summum.x ? p.x : o->summum.x;
        o->summum.y  = p.y > o->summum.y ? p.y : o->summum.y;
    }
}

/* crescit cum y, ergo linea per y transiens in fascia eius stat */
interior i32
_fascia (
    constans Opus* o,
              f64  y)
{
    f64 f = (y - o->imum.y) * o->per_fasciam;

    redde f <= 0.0 ? ZEPHYRUM : f >= (f64)(FASCIAE - I) ? FASCIAE - I
        : (i32)f;
}

/* forma multas lineas habet, punctum paucas in altitudine sua */
interior b32
_fascias_facere (
    constans AreolaeForma* forma,
                     Opus* o)
{
    f64 altitudo  = o->summum.y - o->imum.y;
    i32 summa     = ZEPHYRUM;
    i32 k;
    i32 f;

    o->per_fasciam = altitudo > 0.0 ? (f64)FASCIAE / altitudo : 0.0;
    per (f = ZEPHYRUM; f < FASCIAE; f++)
    {
        o->fasciae[f] = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < forma->numerus; k++)
    {
        i32 a = _fascia(o, forma->lineae[k].a.y);
        i32 b = _fascia(o, forma->lineae[k].b.y);

        per (f = a < b ? a : b; f <= (a < b ? b : a); f++)
        {
            o->fasciae[f]++;
        }
    }
    /* fines, deinde retro implentur donec initia fiant */
    per (f = ZEPHYRUM; f < FASCIAE; f++)
    {
        summa          += o->fasciae[f];
        o->fasciae[f]  = summa;
    }
    o->fasciae[FASCIAE]  = summa;
    o->in_fasciis        =
        (Linea*)piscina_allocare_ordinatum(o->piscina,
        (summa + I) * magnitudo(Linea), VIII);
    si (!o->in_fasciis)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < forma->numerus; k++)
    {
        i32 a = _fascia(o, forma->lineae[k].a.y);
        i32 b = _fascia(o, forma->lineae[k].b.y);

        per (f = a < b ? a : b; f <= (a < b ? b : a); f++)
        {
            o->in_fasciis[--o->fasciae[f]] = forma->lineae[k];
        }
    }
    redde VERUM;
}

/* idem ac areolae_intra, celerius */
interior b32
_intra (
    constans Opus* o,
              f64  x,
              f64  y)
{
    i32 f = _fascia(o, y);

    redde _intra_lineas(o->in_fasciis + o->fasciae[f],
        o->fasciae[f + I] - o->fasciae[f], x, y);
}

/* area formae per cratem punctorum */
interior f64
_area_aestimata (
    constans Opus* o)
{
    f64 dx     = (o->summum.x - o->imum.x) / (f64)CRATIS;
    f64 dy     = (o->summum.y - o->imum.y) / (f64)CRATIS;
    i32 intus  = ZEPHYRUM;
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < CRATIS; y++)
    {
        per (x = ZEPHYRUM; x < CRATIS; x++)
        {
            intus += _intra(o, o->imum.x + ((f64)x + 0.5)
                * dx, o->imum.y + ((f64)y + 0.5) * dy) ? I : ZEPHYRUM;
        }
    }
    redde (f64)intus * dx * dy;
}

/* oram veram minute dividere: partes quarum latus unum solum intra
 * formam est (ambitus se tegentes intus non finiunt) */
interior b32
_oram_facere (
    constans AreolaeForma* forma,
                     Opus* o)
{
    f64 pars    = o->spatium / PARTES_SPATII;
    f64 parvum  = o->spatium * 1.0e-4;
    i32 capax   = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < forma->numerus; k++)
    {
        f64 dx = forma->lineae[k].b.x - forma->lineae[k].a.x;
        f64 dy = forma->lineae[k].b.y - forma->lineae[k].a.y;

        capax += (i32)(sqrt(dx * dx + dy * dy) / pars) + I;
    }
    o->ora   = (Linea*)piscina_allocare_ordinatum(o->piscina, capax
        * magnitudo(Linea), VIII);
    o->orae  = ZEPHYRUM;
    si (!o->ora)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < forma->numerus; k++)
    {
        constans Linea* l      = &forma->lineae[k];
                   f64  dx     = l->b.x - l->a.x;
                   f64  dy     = l->b.y - l->a.y;
                   f64  longa  = sqrt(dx * dx + dy * dy);
                   i32  n      = (i32)(longa / pars) + I;
                   i32  j;

        per (j = ZEPHYRUM; j < n; j++)
        {
            f64 t   = ((f64)j + 0.5) / (f64)n;
            f64 mx  = l->a.x + dx * t;
            f64 my  = l->a.y + dy * t;
            f64 nx  = -dy / longa * parvum;
            f64 ny  = dx / longa * parvum;

            si (   _intra(o, mx + nx, my + ny)
                && !_intra(o, mx - nx, my - ny))
            {
                Linea* e = &o->ora[o->orae++];

                e->a.x = l->a.x + dx * (f64)j / (f64)n;
                e->a.y = l->a.y + dy * (f64)j / (f64)n;
                e->b.x = l->a.x + dx * (f64)(j + I) / (f64)n;
                e->b.y = l->a.y + dy * (f64)(j + I) / (f64)n;
            }
        }
    }
    redde o->orae > ZEPHYRUM;
}

interior b32
_punctum_sortiri (
      constans Opus* o,
               Sors* sors,
     AreolaePunctum* p)
{
    i32 k;

    per (k = ZEPHYRUM; k < TENTAMINA * TENTAMINA; k++)
    {
        p->x = o->imum.x + (o->summum.x - o->imum.x) * sors_f64(sors);
        p->y = o->imum.y + (o->summum.y - o->imum.y) * sors_f64(sors);
        si (_intra(o, p->x, p->y))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_spargere (
    constans AreolaeMores* mores,
                     Opus* o)
{
    Sors sors;
     f64 amplius  = mores->gravitas * o->spatium;
     i32 graves   = (i32)(mores->graves * (f64)mores->numerus + 0.5);
     i32 k;

    sors_seminare(&sors, mores->semen, ZEPHYRUM);
    o->numerus = ZEPHYRUM;
    /* gravia prima: spatium suum capiunt dum locus vacat */
    per (k = ZEPHYRUM; k < mores->numerus; k++)
    {
        Sedes optima;
          f64 optimum = 0.0;
          b32 inventa = FALSUM;
          i32 c;

        memset(&optima, ZEPHYRUM, magnitudo(optima));
        per (c = ZEPHYRUM; c < mores->candidata || c == ZEPHYRUM; c++)
        {
            AreolaePunctum p;
                       f64 minimum = 1.0e300;
                       i32 j;

            si (!_punctum_sortiri(o, &sors, &p))
            {
                redde FALSUM;
            }
            per (j = ZEPHYRUM; j < o->numerus; j++)
            {
                f64 dx = p.x - o->sedes[j].locus.x;
                f64 dy = p.y - o->sedes[j].locus.y;
                f64 d  = sqrt(dx * dx + dy * dy)
                    - (o->sedes[j].gravis ? amplius : 0.0);

                minimum = d < minimum ? d : minimum;
            }
            si (!inventa || minimum > optimum)
            {
                inventa       = VERUM;
                optimum       = minimum;
                optima.locus  = p;
            }
        }
        optima.gravis = k < graves;
        optima.pondus = optima.gravis ? amplius * amplius : 0.0;
        o->sedes[o->numerus++] = optima;
    }
    redde VERUM;
}

/* puncta in media areolarum suarum */
interior b32
_puncta_laxare (
    Opus* o)
{
    AreolaePunctum* nova = (AreolaePunctum*)piscina_allocare_ordinatum(
        o->piscina, o->numerus * magnitudo(AreolaePunctum), VIII);
             Cella cella;
               i32 k;

    si (!nova)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < o->numerus; k++)
    {
        AreolaePunctum s = o->sedes[k].locus;
                   f64 area;

        nova[k] = s;
        _cellam_dividere(o, k, &cella);
        _ora_secare(o, s.x, s.y, &cella);
        si (   cella.numerus < III
            || !_centrum(cella.puncta, cella.numerus, &nova[k], &area)
            || !_intra(o, nova[k].x, nova[k].y))
        {
            nova[k] = s;
        }
    }
    per (k = ZEPHYRUM; k < o->numerus; k++)
    {
        o->sedes[k].locus = nova[k];
    }
    redde VERUM;
}


/* ==================================================
 * Rete: anguli communes
 * ================================================== */

/* anguli crudi, cella post cellam; parens: anguli iidem iuncti */
nomen structura {
               i32* primus;        /* per sedem, et finis */
    AreolaePunctum* loci;
               s32* signa;
               b32* in_ora;
               i32* parens;
               i32  numerus;
} Crudi;

interior i32
_radicem (
    Crudi* c,
      i32  k)
{
    dum (c->parens[k] != k)
    {
        c->parens[k]  = c->parens[c->parens[k]];
        k             = c->parens[k];
    }
    redde k;
}

/* angulus in ora manet ubi est; aliter index minor vincit */
interior vacuum
_iungere (
    Crudi* c,
      i32  a,
      i32  b)
{
    a = _radicem(c, a);
    b = _radicem(c, b);
    si (a == b)
    {
        redde;
    }
    si (c->in_ora[a] != c->in_ora[b] ? c->in_ora[b] : b < a)
    {
        i32 t = a;

        a = b;
        b = t;
    }
    c->parens[b] = a;
}

interior i32
_sequentem (
    constans Crudi* c,
               i32  areola,
               i32  k)
{
    redde k + I < c->primus[areola + I] ? k + I : c->primus[areola];
}

interior b32
_crudos_facere (
     Opus* o,
    Crudi* c)
{
     Cella   cella;
     Cella** omnes;
       i32   summa = ZEPHYRUM;
       i32   k;
       i32   j;

    omnes      = (Cella**)piscina_allocare_ordinatum(o->piscina,
        o->numerus * magnitudo(Cella*), VIII);
    c->primus  = (i32*)piscina_allocare_ordinatum(o->piscina,
        (o->numerus + I) * magnitudo(i32), VIII);
    si (!omnes || !c->primus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < o->numerus; k++)
    {
        _cellam_dividere(o, k, &cella);
        _ora_secare(o, o->sedes[k].locus.x, o->sedes[k].locus.y,
            &cella);
        cella.numerus  = cella.numerus < III ? ZEPHYRUM : cella.numerus;
        omnes[k]       = (Cella*)piscina_allocare_ordinatum(o->piscina,
            magnitudo(Cella), VIII);
        si (!omnes[k])
        {
            redde FALSUM;
        }
        *omnes[k]     = cella;
        c->primus[k]  = summa;
        summa         += cella.numerus;
    }
    c->primus[o->numerus]  = summa;
    c->numerus             = summa;
    c->loci    = (AreolaePunctum*)piscina_allocare_ordinatum(o->piscina,
        (summa + I) * magnitudo(AreolaePunctum), VIII);
    c->signa   = (s32*)piscina_allocare_ordinatum(o->piscina,
        (summa + I) * magnitudo(s32), VIII);
    c->in_ora  = (b32*)piscina_allocare_ordinatum(o->piscina,
        (summa + I) * magnitudo(b32), VIII);
    c->parens  = (i32*)piscina_allocare_ordinatum(o->piscina,
        (summa + I) * magnitudo(i32), VIII);
    si (!c->loci || !c->signa || !c->in_ora || !c->parens)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < o->numerus; k++)
    {
        i32 n = omnes[k]->numerus;

        per (j = ZEPHYRUM; j < n; j++)
        {
            i32 q = c->primus[k] + j;

            c->loci[q]    = omnes[k]->puncta[j];
            c->signa[q]   = omnes[k]->signa[j];
            c->parens[q]  = q;
            c->in_ora[q]  = omnes[k]->signa[j] == AREOLAE_EXTRA
                || omnes[k]->signa[(j + n - I) % n] == AREOLAE_EXTRA;
        }
    }
    redde VERUM;
}

/* Areolae vicinae latus commune ex utraque parte vident: termini eius
 * iidem sunt, quantumvis rotundatio aut ora eos separet */
interior vacuum
_latera_iungere (
    constans Opus* o,
            Crudi* c)
{
    i32 k;
    i32 q;

    per (k = ZEPHYRUM; k < o->numerus; k++)
    {
        per (q = c->primus[k]; q < c->primus[k + I]; q++)
        {
            s32 vicina = c->signa[q];
            i32 r;
            b32 inventum = FALSUM;

            si (vicina == AREOLAE_EXTRA)
            {
                perge;
            }
            per (r = c->primus[vicina]; r < c->primus[vicina + I]
                && !inventum; r++)
            {
                si (c->signa[r] == (s32)k)
                {
                    inventum = VERUM;
                    si (vicina > (s32)k)
                    {
                        _iungere(c, q, _sequentem(c, (i32)vicina, r));
                        _iungere(c, _sequentem(c, k, q), r);
                    }
                }
            }
            si (!inventum)
            {
                c->in_ora[_radicem(c, q)]                    = VERUM;
                c->in_ora[_radicem(c, _sequentem(c, k, q))]  = VERUM;
            }
        }
    }
}

interior vacuum
_brevia_contrahere (
    constans Opus* o,
            Crudi* c,
              f64  minimus)
{
    i32 k;
    i32 q;

    per (k = ZEPHYRUM; k < o->numerus; k++)
    {
        per (q = c->primus[k]; q < c->primus[k + I]; q++)
        {
            i32 a   = _radicem(c, q);
            i32 b   = _radicem(c, _sequentem(c, k, q));
            f64 dx  = c->loci[a].x - c->loci[b].x;
            f64 dy  = c->loci[a].y - c->loci[b].y;

            si (a != b && dx * dx + dy * dy < minimus * minimus)
            {
                _iungere(c, a, b);
            }
        }
    }
}

interior b32
_ambitus_scribere (
    constans Opus* o,
            Crudi* c,
          Areolae* rete)
{
    s32* novi = (s32*)piscina_allocare_ordinatum(o->piscina,
        (c->numerus + I) * magnitudo(s32), VIII);
    i32 scripti = ZEPHYRUM;
    i32 k;
    i32 q;

    rete->areolae  = (Areola*)piscina_allocare_ordinatum(o->piscina,
        (o->numerus + I) * magnitudo(Areola), VIII);
    rete->anguli   = (AreolaeAngulus*)piscina_allocare_ordinatum(
        o->piscina, (c->numerus + I) * magnitudo(AreolaeAngulus), VIII);
    rete->ambitus  = (i32*)piscina_allocare_ordinatum(o->piscina,
        (c->numerus + I) * magnitudo(i32), VIII);
    si (!novi || !rete->areolae || !rete->anguli || !rete->ambitus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < c->numerus; k++)
    {
        novi[k] = -I;
    }
    per (k = ZEPHYRUM; k < o->numerus; k++)
    {
        Areola* a = &rete->areolae[rete->numerus];
           i32  j;
           i32  i;
           b32  bona = VERUM;

        a->primus     = scripti;
        a->angulorum  = ZEPHYRUM;
        a->gravis     = o->sedes[k].gravis;
        per (q = c->primus[k]; q < c->primus[k + I]; q++)
        {
            i32 r = _radicem(c, q);

            si (   a->angulorum                              == ZEPHYRUM
                || rete->ambitus[scripti + a->angulorum - I] != r)
            {
                rete->ambitus[scripti + a->angulorum++] = r;
            }
        }
        dum (   a->angulorum > I && rete->ambitus[scripti]
            == rete->ambitus[scripti + a->angulorum - I])
        {
            a->angulorum--;
        }
        per (j = ZEPHYRUM; j < a->angulorum; j++)
        {
            per (i = ZEPHYRUM; i < j; i++)
            {
                bona = bona && rete->ambitus[scripti + i]
                    != rete->ambitus[scripti + j];
            }
        }
        si (a->angulorum < III || !bona)
        {
            perge;                     /* areola in lineam contracta */
        }
        per (j = ZEPHYRUM; j < a->angulorum; j++)
        {
            i32 r = rete->ambitus[scripti + j];

            si (novi[r] < ZEPHYRUM)
            {
                novi[r] = (s32)rete->angulorum;
                rete->anguli[rete->angulorum].locus = c->loci[r];
                rete->anguli[rete->angulorum].in_ora = c->in_ora[r];
                rete->angulorum++;
            }
            rete->ambitus[scripti + j] = (i32)novi[r];
        }
        scripti += a->angulorum;
        rete->numerus++;
    }
    redde rete->numerus > ZEPHYRUM;
}

/* limes quisque semel: areola altera eundem contra currentem invenit
 * per catenam anguli minoris */
interior b32
_limites_scribere (
    Piscina* piscina,
    Areolae* rete)
{
    i32 summa = rete->areolae[rete->numerus - I].primus
        + rete->areolae[rete->numerus - I].angulorum;
    s32* caput = (s32*)piscina_allocare_ordinatum(piscina,
        rete->angulorum * magnitudo(s32), VIII);
    s32* catena = (s32*)piscina_allocare_ordinatum(piscina, summa
        * magnitudo(s32), VIII);
    i32 k;
    i32 j;

    rete->limites = (AreolaeLimes*)piscina_allocare_ordinatum(piscina,
        summa * magnitudo(AreolaeLimes), VIII);
    si (!caput || !catena || !rete->limites)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < rete->angulorum; k++)
    {
        caput[k] = -I;
    }
    per (k = ZEPHYRUM; k < rete->numerus; k++)
    {
        constans Areola* a = &rete->areolae[k];

        per (j = ZEPHYRUM; j < a->angulorum; j++)
        {
            i32 p      = rete->ambitus[a->primus + j];
            i32 q      = rete->ambitus[a->primus + (j + I)
                % a->angulorum];
            i32 minor  = p < q ? p : q;
            s32 l      = caput[minor];

            dum (   l >= ZEPHYRUM && !(rete->limites[l].a == q
                && rete->limites[l].b == p
                && rete->limites[l].dextra == AREOLAE_EXTRA))
            {
                l = catena[l];
            }
            si (l >= ZEPHYRUM)
            {
                rete->limites[l].dextra = (s32)k;
                perge;
            }
            rete->limites[rete->limitum].a = p;
            rete->limites[rete->limitum].b = q;
            rete->limites[rete->limitum].sinistra = (s32)k;
            rete->limites[rete->limitum].dextra = AREOLAE_EXTRA;
            catena[rete->limitum] = caput[minor];
            caput[minor] = (s32)rete->limitum++;
        }
    }
    /* quod areolam unam solam tangit ora est */
    per (k = ZEPHYRUM; k < rete->limitum; k++)
    {
        si (rete->limites[k].dextra == AREOLAE_EXTRA)
        {
            rete->anguli[rete->limites[k].a].in_ora = VERUM;
            rete->anguli[rete->limites[k].b].in_ora = VERUM;
        }
    }
    redde VERUM;
}

/* area minima triangulorum a centro ad latera: positiva si centrum
 * omnia latera videt */
interior f64
_apertura (
    constans Areolae* rete,
     constans Areola* a)
{
    f64 minima  = 1.0e300;
    f64 cx      = 0.0;
    f64 cy      = 0.0;
    i32 j;

    per (j = ZEPHYRUM; j < a->angulorum; j++)
    {
        AreolaePunctum p = rete->anguli[rete->ambitus[a->primus
            + j]].locus;

        cx += p.x;
        cy += p.y;
    }
    cx /= (f64)a->angulorum;
    cy /= (f64)a->angulorum;
    per (j = ZEPHYRUM; j < a->angulorum; j++)
    {
        AreolaePunctum p = rete->anguli[rete->ambitus[a->primus
            + j]].locus;
        AreolaePunctum q = rete->anguli[rete->ambitus[a->primus
            + (j + I) % a->angulorum]].locus;
                   f64 t = (p.x - cx) * (q.y - cy)
                       - (q.x - cx) * (p.y - cy);

        minima = t < minima ? t : minima;
    }
    redde minima;
}

/* Anguli ipsi sedes fiunt et in media cellarum SUARUM moventur (ora
 * manet). Motus qui areolam inverteret non fit. */
interior b32
_angulos_laxare (
        Opus* o,
     Areolae* rete,
         i32  gradus)
{
     Opus  anguli = *o;
    Cella  cella;
      i32  g;
      i32  k;
      i32  j;
      i32* tangunt;     /* per angulum: areolae, initia */
      i32* index;

    anguli.numerus  = rete->angulorum;
    anguli.sedes    = (Sedes*)piscina_allocare_ordinatum(o->piscina,
        rete->angulorum * magnitudo(Sedes), VIII);
    tangunt         = (i32*)piscina_allocare_ordinatum(o->piscina,
        (rete->angulorum + II) * magnitudo(i32), VIII);
    index           = (i32*)piscina_allocare_ordinatum(o->piscina,
        (rete->limitum * II + I) * magnitudo(i32), VIII);
    si (!anguli.sedes || !tangunt || !index)
    {
        redde FALSUM;
    }
    memset(tangunt, ZEPHYRUM, (rete->angulorum + II) * magnitudo(i32));
    memset(anguli.sedes, ZEPHYRUM, rete->angulorum * magnitudo(Sedes));
    per (k = ZEPHYRUM; k < rete->numerus; k++)
    {
        per (j = ZEPHYRUM; j < rete->areolae[k].angulorum; j++)
        {
            tangunt[rete->ambitus[rete->areolae[k].primus + j] + II]++;
        }
    }
    per (k = II; k < rete->angulorum + II; k++)
    {
        tangunt[k] += tangunt[k - I];
    }
    per (k = ZEPHYRUM; k < rete->numerus; k++)
    {
        per (j = ZEPHYRUM; j < rete->areolae[k].angulorum; j++)
        {
            index[tangunt[rete->ambitus[rete->areolae[k].primus + j]
                + I]++] = k;
        }
    }
    per (g = ZEPHYRUM; g < gradus; g++)
    {
        per (k = ZEPHYRUM; k < rete->angulorum; k++)
        {
            anguli.sedes[k].locus = rete->anguli[k].locus;
        }
        per (k = ZEPHYRUM; k < rete->angulorum; k++)
        {
            AreolaePunctum prior = rete->anguli[k].locus;
            AreolaePunctum medium;
                       f64 area;
                       f64 ante = 1.0e300;
                       f64 post = 1.0e300;

            si (rete->anguli[k].in_ora)
            {
                perge;
            }
            _cellam_dividere(&anguli, k, &cella);
            si (   cella.numerus < III || !_centrum(cella.puncta,
                cella.numerus, &medium, &area))
            {
                perge;
            }
            per (j = tangunt[k]; j < tangunt[k + I]; j++)
            {
                f64 a = _apertura(rete, &rete->areolae[index[j]]);

                ante = a < ante ? a : ante;
            }
            rete->anguli[k].locus.x = (prior.x + medium.x) * 0.5;
            rete->anguli[k].locus.y = (prior.y + medium.y) * 0.5;
            per (j = tangunt[k]; j < tangunt[k + I]; j++)
            {
                f64 a = _apertura(rete, &rete->areolae[index[j]]);

                post = a < post ? a : post;
            }
            si (post <= o->spatium * o->spatium * 0.02 && post < ante)
            {
                rete->anguli[k].locus = prior;
            }
        }
    }
    redde VERUM;
}

/* polygonum forte non convexum: triangula signata ab angulo primo */
interior vacuum
_areas_computare (
    Areolae* rete)
{
    i32 k;

    per (k = ZEPHYRUM; k < rete->numerus; k++)
    {
                Areola* a = &rete->areolae[k];
        AreolaePunctum  p[ANGULI_MAXIMI];
                   i32  j;

        per (j = ZEPHYRUM; j < a->angulorum; j++)
        {
            p[j] = areolae_angulus(rete, k, j);
        }
        a->centrum = p[0];
        (vacuum)_centrum(p, a->angulorum, &a->centrum, &a->area);
    }
}

AreolaePunctum
areolae_angulus (
    constans Areolae* rete,
                 i32  areola,
                 i32  k)
{
    constans Areola* a = &rete->areolae[areola];

    redde rete->anguli[rete->ambitus[a->primus + k
        % a->angulorum]].locus;
}

Areolae*
areolae_facere (
                  Piscina* piscina,
    constans AreolaeForma* forma,
    constans AreolaeMores* mores)
{
    Areolae* rete;
       Opus  o;
      Crudi  crudi;
        f64  area;
        i32  k;

    si (   !forma || !mores || forma->numerus == ZEPHYRUM
        || mores->numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.piscina = piscina;
    _fines_quaerere(forma, &o);
    si (!_fascias_facere(forma, &o))
    {
        redde NIHIL;
    }
    area     = _area_aestimata(&o);
    rete     = (Areolae*)piscina_allocare_ordinatum(piscina,
        magnitudo(*rete), VIII);
    o.sedes  = (Sedes*)piscina_allocare_ordinatum(piscina,
        mores->numerus * magnitudo(Sedes), VIII);
    si (!rete || !o.sedes || area <= 0.0)
    {
        redde NIHIL;
    }
    memset(rete, ZEPHYRUM, magnitudo(*rete));
    o.spatium      = sqrt(area / (f64)mores->numerus);
    rete->spatium  = o.spatium;
    si (!_oram_facere(forma, &o) || !_spargere(mores, &o))
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < mores->gradus_punctorum; k++)
    {
        si (!_puncta_laxare(&o))
        {
            redde NIHIL;
        }
    }
    si (!_crudos_facere(&o, &crudi))
    {
        redde NIHIL;
    }
    _latera_iungere(&o, &crudi);
    _brevia_contrahere(&o, &crudi, mores->limes_minimus * o.spatium);
    si (   !_ambitus_scribere(&o, &crudi, rete)
        || !_limites_scribere(piscina, rete)
        || !_angulos_laxare(&o, rete, mores->gradus_angulorum))
    {
        redde NIHIL;
    }
    _areas_computare(rete);
    redde rete;
}
