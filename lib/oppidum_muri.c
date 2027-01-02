/* oppidum_muri.c - vide oppidum_muri.h */
#include "oppidum_muri.h"
#include "oppidum_rete.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

#define U              ((f64)OPPIDUM_UNITAS)
#define ORDO           OPPIDUM_MURI_ORDO
#define CRASSITUDO     1.0
#define ANGULO_LIBER   1.55       /* lapis angularis longior */
#define INTER          0.5        /* pila minima inter aperturas */

f64
oppidum_muri_altitudo (
    vacuum* datum,
       f64  x,
       f64  z)
{
    redde (f64)oppidum_solum((constans Oppidum*)datum, (s32)floor(x * U
        + 0.5), (s32)floor(z * U + 0.5)) / U;
}

/* aperturam addere si a ceteris eiusdem faciei distat */
interior b32
_aperire (
    MuriConsilium* c,
              s32  cursus,
              f64  longa,
              f64  s,
              f64  semi,
              s32  imum,
              s32  summum)
{
    MuriFenestra* f;
             s32  priores = ZEPHYRUM;
             s32  k;

    si (   s < semi + ANGULO_LIBER || s > longa - semi - ANGULO_LIBER
        || c->fenestrae_numerus >= MURI_FENESTRAE_MAXIMAE)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < c->fenestrae_numerus; k++)
    {
        f = &c->fenestrae[k];
        si (f->cursus != cursus)
        {
            perge;
        }
        priores++;
        si (   fabs(f->s - s) < f->latitudo + semi + INTER && imum
            <= f->summum + II && summum + II >= f->imum)
        {
            redde FALSUM;
        }
    }
    si (priores >= MURI_FORAMINA_MAXIMA)
    {
        redde FALSUM;
    }
    f            = &c->fenestrae[c->fenestrae_numerus++];
    f->cursus    = cursus;
    f->s         = s;
    f->latitudo  = semi;
    f->imum      = imum;
    f->summum    = summum;
    redde VERUM;
}

interior vacuum
_faciem_aperire (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
                           f64  basis,
                 MuriConsilium* c,
            OppidumDomusMurata* e)
{
      OppidumFenestra f[OPPIDUM_FENESTRAE_MAXIMAE];
    OppidumIanuaSitus situs;
                  s32 i       = superior ? ZEPHYRUM : III;
                  s32 j       = superior ? I : II;
                  f64 d_x     = (f64)(a->x[j] - a->x[i]) / U;
                  f64 d_z     = (f64)(a->z[j] - a->z[i]) / U;
                  f64 longa   = sqrt(d_x * d_x + d_z * d_z);
                  s32 cursus  = superior ? ZEPHYRUM : II;
                  s32 n = oppidum_fenestras_legere(o, a, superior,
                      f);
                  s32 k;

    si (oppidum_ianuam_locare(o, a, superior, &situs))
    {
        f64 limen  = (f64)(superior ? a->limen_superum
            : a->limen_inferum) / U;
        f64 pars = (f64)situs.pars / (f64)FIXUS_UNUM;
        s32 imum = (s32)floor((limen - basis) / ORDO + 0.01);

        si (_aperire(c, cursus, longa, longa * (superior ? pars : 1.0
            - pars), 0.75, imum - I, imum + V))
        {
            e->aperturae++;
            e->aperta[superior ? I : ZEPHYRUM][ZEPHYRUM] = VERUM;
        }
        alioquin
        {
            e->omissae++;
        }
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        f64 pars   = (f64)f[k].pars / (f64)FIXUS_UNUM;
        s32 imum   = (s32)floor(((f64)f[k].imum / U - basis) / ORDO
            + 0.5);
        s32 altae  = (s32)floor((f64)f[k].altitudo / U / ORDO + 0.5);

        si (_aperire(c, cursus, longa, longa * (superior ? pars : 1.0
            - pars), 0.45, imum, imum + altae - I))
        {
            e->aperturae++;
            e->aperta[superior ? I : ZEPHYRUM][k + I] = VERUM;
        }
        alioquin
        {
            e->omissae++;
        }
    }
}

/* vertex k facierum quae @ante foras motae sunt */
interior vacuum
_verticem_ante (
    constans OppidumAedificium* a,
                           s32  k,
                           f64  ante,
                    MuriVertex* v)
{
    f64 n_x[II];
    f64 n_z[II];
    f64 m_x = 0.0;
    f64 m_z = 0.0;
    f64 d;
    s32 i;

    per (i = ZEPHYRUM; i < IV; i++)
    {
        m_x += (f64)a->x[i] / U * 0.25;
        m_z += (f64)a->z[i] / U * 0.25;
    }
    per (i = ZEPHYRUM; i < II; i++)
    {
        s32 p    = (k + III + i) & III;
        s32 q    = (p + I) & III;
        f64 d_x  = (f64)(a->x[q] - a->x[p]) / U;
        f64 d_z  = (f64)(a->z[q] - a->z[p]) / U;
        f64 l    = sqrt(d_x * d_x + d_z * d_z);

        l       = l > 0.01 ? l : 0.01;
        n_x[i]  = d_z / l;
        n_z[i]  = -d_x / l;
        si (  ((f64)a->x[p] / U - m_x) * n_x[i]
            + ((f64)a->z[p] / U - m_z) * n_z[i] < 0.0)
        {
            n_x[i] = -n_x[i];
            n_z[i] = -n_z[i];
        }
    }
    /* angulus duarum facierum: bisectrix, ad utramque eadem via */
    d     = 1.0 + n_x[ZEPHYRUM] * n_x[I] + n_z[ZEPHYRUM] * n_z[I];
    d     = d > 0.3 ? d : 0.3;
    v->x  = (f64)a->x[k] / U + (n_x[ZEPHYRUM] + n_x[I]) * ante / d;
    v->z  = (f64)a->z[k] / U + (n_z[ZEPHYRUM] + n_z[I]) * ante / d;
}

b32
oppidum_domum_lapidare (
                       Piscina* piscina,
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           f64  ante,
            OppidumDomusMurata* exitus)
{
    MuriConsilium* c;
    MuriPraecepta  p = muri_praecepta_ordinaria();
    /* muri.h datum mutabile poscit, legit tantum */
    unio {
        constans vacuum* constans_locus;
                 vacuum* locus;
    } datum;
    f64 basis;
    f64 cornix;
    s32 k;

    si (   !piscina || !o || !a || !exitus
        || a->genus != OPPIDUM_DOMUS)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    c = (MuriConsilium*)piscina_allocare(piscina, magnitudo(*c));
    si (!c)
    {
        redde FALSUM;
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
    cornix = (f64)a->cornix / U;
    basis = floor((f64)a->limen_superum / U / ORDO + 0.01) * ORDO;
    c->clausus = VERUM;
    c->vertices_numerus = IV;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _verticem_ante(a, k, ante, &c->vertices[k]);
    }
    p.lapis                = muri_lapis_arenarius();
    p.lapis.cellula        = OPPIDUM_MURI_CELLULA;
    p.ordo_altitudo        = ORDO;
    p.ordines              = (s32)floor((cornix - basis) / ORDO + 0.01);
    p.crassitudo           = CRASSITUDO;
    p.pinnae               = ZEPHYRUM;
    p.fasciae              = FALSUM;
    p.lateres              = FALSUM;
    p.semen                = a->semen;
    p.angulares.longior    = 1.5;
    p.angulares.brevior    = 0.75;
    p.angulares.aperturae  = VERUM;
    p.pes.sequitur         = VERUM;
    p.pes.libratus         = VERUM;
    p.pes.y                = basis;
    exitus->summum         = basis + (f64)p.ordines * ORDO;
    _faciem_aperire(o, a, VERUM, basis, c, exitus);
    _faciem_aperire(o, a, FALSUM, basis, c, exitus);
    datum.constans_locus  = o;
    exitus->datum         = datum.locus;
    exitus->murus = muri_struere(piscina, c, &p, oppidum_muri_altitudo,
        datum.locus);
    redde exitus->murus && muri_incipere(exitus->murus);
}
