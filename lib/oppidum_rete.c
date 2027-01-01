/* oppidum_rete.c - vide oppidum_rete.h */
#include "oppidum_specula.h"
#include "oppidum_rete.h"
#include "oppidum_apparatus.h"
#include "fixus.h"
#include <string.h>

#define U                  OPPIDUM_UNITAS
#define PUNCTA_MAXIMA      1500
#define ITINERA_MAXIMA     2000
#define IANUAE_MAXIMAE     (II * OPPIDUM_AEDIFICIA_MAXIMA)
#define STATIONES_MAXIMAE  CCLVI
#define EVENTA_MAXIMA      CCLVI
#define LONGINQUUM         (1000 * U)

#define PASSUS_VIAE        (III * U)
#define PORTAE_RECESSUS    (V * U / II)   /* punctum intra portam */
#define FINIS_RECESSUS     (III * U / II)
#define CORPUS             29             /* radius 0.45 */
#define VIA_RELICTA        (III * U / II) /* iuxta stantem */

/* idem ac in oppidum_statua.c: fenestrae et ianuae columnas sequuntur */
#define RIVUS_IANUARUM     67u

nomen structura {
    constans Oppidum* o;
         OppidumRete* r;
                 b32  plenum;     /* capacitas superata */
    /* puncta viae cuiusque: series continua */
                 s32 primum[OPPIDUM_VIARUM_MAXIMUM];
                 s32 ultimum[OPPIDUM_VIARUM_MAXIMUM];
} Opus;


/* ==================================================
 * Numeri
 * ================================================== */

interior s32
_minor (
    s32 a,
    s32 b)
{
    redde a < b ? a : b;
}

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

interior s32
_longitudo (
    s32 d_x,
    s32 d_z)
{
    redde (s32)fixus_radix((i64)((s64)d_x * d_x + (s64)d_z * d_z));
}

s32
oppidum_a_segmento (
    s32 x,
    s32 z,
    s32 x0,
    s32 z0,
    s32 x1,
    s32 z1)
{
    s64 d_x  = x1 - x0;
    s64 d_z  = z1 - z0;
    s64 l    = d_x * d_x + d_z * d_z;
    s64 t    = (x - x0) * d_x + (z - z0) * d_z;

    t = t < ZEPHYRUM ? ZEPHYRUM : t > l ? l : t;
    si (l > ZEPHYRUM)
    {
        x0 += (s32)(d_x * t / l);
        z0 += (s32)(d_z * t / l);
    }
    redde _longitudo(x - x0, z - z0);
}

/* quadrangulum convexum, sensu quolibet; 0: intra */
interior s32
_a_quadrangulo (
             s32  x,
             s32  z,
    constans s32* q_x,
    constans s32* q_z)
{
    s32 optima    = LONGINQUUM;
    b32 dexter    = VERUM;
    b32 sinister  = VERUM;
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j = (k + I) & III;
        s64 c = (s64)(q_x[j] - q_x[k]) * (z - q_z[k])
            - (s64)(q_z[j] - q_z[k]) * (x - q_x[k]);

        sinister  = sinister && c >= ZEPHYRUM;
        dexter    = dexter && c <= ZEPHYRUM;
        optima    = _minor(optima, oppidum_a_segmento(x, z, q_x[k],
            q_z[k],
            q_x[j], q_z[j]));
    }
    redde sinister || dexter ? ZEPHYRUM : optima;
}

vacuum
oppidum_puteum_locare (
    constans Oppidum* o,
                 s32* x,
                 s32* z)
{
    constans OppidumArea* a = &o->area;

    *x  = (VI * (a->x[ZEPHYRUM] + a->x[I]) + XIX * (a->x[II]
        + a->x[III])) / L;
    *z  = (VI * (a->z[ZEPHYRUM] + a->z[I]) + XIX * (a->z[II]
        + a->z[III])) / L;
}

s32
oppidum_in_aedificio (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    s32 k;

    per (k = ZEPHYRUM; o && k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        si (   _absolutum(x - a->x[ZEPHYRUM]) < XL * U
            && _absolutum(z - a->z[ZEPHYRUM]) < XL * U
            && _a_quadrangulo(x, z, a->x, a->z) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde -I;
}

/* distantia a capsa punctorum minor vera non est maior: longinqua sic
 * sine radice praetereuntur */
interior s32
_a_capsa (
             s32  x,
             s32  z,
    constans s32* q_x,
    constans s32* q_z,
             s32  numerus)
{
    s32 x0 = q_x[ZEPHYRUM];
    s32 x1 = x0;
    s32 z0 = q_z[ZEPHYRUM];
    s32 z1 = z0;
    s32 k;

    per (k = I; k < numerus; k++)
    {
        x0 = _minor(x0, q_x[k]);
        x1 = _maior(x1, q_x[k]);
        z0 = _minor(z0, q_z[k]);
        z1 = _maior(z1, q_z[k]);
    }
    redde _maior(_maior(x0 - x, x - x1), _maior(z0 - z, z - z1));
}

s32
oppidum_obstaculum (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    s32 optima = LONGINQUUM;
    s32 k;

    si (!o)
    {
        redde ZEPHYRUM;
    }
    si (o->area.adest)
    {
        s32 p_x;
        s32 p_z;

        oppidum_puteum_locare(o, &p_x, &p_z);
        optima = _maior(ZEPHYRUM, _longitudo(x - p_x, z - p_z)
            - OPPIDUM_PUTEI_RADIUS);
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        si (   a->genus                       == OPPIDUM_SPECULA
            || _a_capsa(x, z, a->x, a->z, IV) >= optima)
        {
            perge;
        }
        si (a->genus == OPPIDUM_PORTA)
        {
            /* pilae duae, via inter eas */
            s32 medium = (a->z[ZEPHYRUM] + a->z[II]) / II;
            s32 q_z[IV];

            q_z[ZEPHYRUM] = q_z[I] = a->z[ZEPHYRUM];
            q_z[II] = q_z[III] = medium - a->hiatus / II;
            optima = _minor(optima, _a_quadrangulo(x, z, a->x, q_z));
            q_z[ZEPHYRUM] = q_z[I] = medium + a->hiatus / II;
            q_z[II] = q_z[III] = a->z[II];
            optima = _minor(optima, _a_quadrangulo(x, z, a->x, q_z));
        }
        alioquin
        {
            optima = _minor(optima, _a_quadrangulo(x, z, a->x, a->z));
        }
    }
    si (o->specula.adest)
    {
        constans OppidumSpecula* q = &o->specula;

        optima = _minor(optima, _maior(ZEPHYRUM, oppidum_a_segmento(x,
            z, q->scamnum_x[ZEPHYRUM], q->scamnum_z[ZEPHYRUM],
            q->scamnum_x[I], q->scamnum_z[I])
            - OPPIDUM_SCAMNI_SEMI));
    }
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        constans OppidumMurus* m = &o->muri[k];

        si (_a_capsa(x, z, m->x, m->z, II) - m->crassitudo / II
            >= optima)
        {
            perge;
        }
        optima = _minor(optima, _maior(ZEPHYRUM, oppidum_a_segmento(x,
            z,
            m->x[ZEPHYRUM], m->z[ZEPHYRUM], m->x[I], m->z[I])
                - m->crassitudo / II));
    }
    redde optima;
}

/* dimidia crassitudo muri areae; facies eius in linea areae ipsa stat
 * (oppidum_statua.c: _aream) */
#define AREAE_MURUS      22

/* paries propior quam hoc viam premit */
#define VIAE_LIBERUM     LXXX

/* ut oppidum_obstaculum, et murus qui aream supra viam retinet */
interior s32
_liberum (
    constans Oppidum* o,
                 s32  x,
                 s32  z)
{
    constans OppidumArea* a = &o->area;
                     s32  d = oppidum_obstaculum(o, x, z);

    si (a->adest)
    {
        d = _minor(d, _maior(ZEPHYRUM, oppidum_a_segmento(x, z,
            a->x[III], a->z[III] - AREAE_MURUS, a->x[II], a->z[II]
                - AREAE_MURUS) - AREAE_MURUS));
    }
    redde d;
}

/* distantia minima secundum rectam, fine ultimo 'omissum' praetermisso */
interior s32
_angustiae (
    constans Oppidum* o,
                 s32  x0,
                 s32  z0,
                 s32  x1,
                 s32  z1,
                 s32  omissum)
{
    s32 l       = _maior(I, _longitudo(x1 - x0, z1 - z0));
    s32 optima  = LONGINQUUM;
    s32 t;

    per (t = ZEPHYRUM; t <= l - omissum; t += U / IV)
    {
        optima = _minor(optima, _liberum(o, x0
            + (s32)((s64)(x1 - x0) * t / l), z0 + (s32)((s64)(z1 - z0)
            * t / l)));
    }
    redde optima;
}


/* ==================================================
 * Ianuae
 * ================================================== */

b32
oppidum_sub_arcu (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  semi,
                 s32  imum,
                 s32  summum)
{
    s32 k;

    per (k = ZEPHYRUM; o && k < o->arcuum; k++)
    {
        constans OppidumArcus* a = &o->arcus[k];
                          s32  z0 = (a->z[ZEPHYRUM]
                              + a->z[I]) / II - U;
                          s32 z1 = (a->z[II]
                              + a->z[III]) / II + U;

        /* pes cuneorum: radius fere dimidia latitudo viae */
        si (   x > a->x[ZEPHYRUM] - semi && x < a->x[I] + semi
            && z > z0 && z < z1
            && summum > a->imum - (z1 - z0) / II - U / II
            && imum < a->summum + U * IV / V)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
oppidum_ianuam_locare (
              constans Oppidum* o,
    constans OppidumAedificium* a,
                           b32  superior,
             OppidumIanuaSitus* exitus)
{
    s32 i       = superior ? ZEPHYRUM : III;
    s32 j       = superior ? I : II;
    i32 facies  = superior ? II : I;
    s32 limen;
    s32 d_x;
    s32 d_z;
    s32 l;
    s32 prima;
    s32 k;

    si (   !o || !a || !exitus || a->genus != OPPIDUM_DOMUS
        || !(superior ? a->ianua_superior : a->ianua_inferior))
    {
        redde FALSUM;
    }
    d_x    = a->x[j] - a->x[i];
    d_z    = a->z[j] - a->z[i];
    l      = _maior(I, _longitudo(d_x, d_z));
    limen  = superior ? a->limen_superum : a->limen_inferum;
    /* normalis a medio aedificii averta */
    exitus->d_x = (s32)((s64)-d_z * OPPIDUM_RETIS_DIRECTIO / l);
    exitus->d_z = (s32)((s64)d_x * OPPIDUM_RETIS_DIRECTIO / l);
    si (superior)
    {
        exitus->d_x = -exitus->d_x;
        exitus->d_z = -exitus->d_z;
    }
    exitus->columnae = _maior(I, l * X / (XXIX * U));
    prima = (s32)((s64)fixus_fortuitum(facies * C, RIVUS_IANUARUM,
        a->semen) * exitus->columnae / FIXUS_UNUM);
    /* bis: primum columna quae et arcum vitat, deinde quaelibet ante
     * quam stari potest; si nulla, facies ianuam non habet */
    per (k = ZEPHYRUM; k < II * exitus->columnae; k++)
    {
        s32 c = (prima + k) % exitus->columnae;

        exitus->columna  = c;
        exitus->pars     = (c * FIXUS_UNUM + FIXUS_DIMIDIUM
            + (fixus_fortuitum(facies * C + (i32)c + 1001u,
                RIVUS_IANUARUM, a->semen) - FIXUS_DIMIDIUM) * XXI / L)
            / exitus->columnae;
        exitus->x = a->x[i] + fixus_duc(d_x, exitus->pars);
        exitus->z = a->z[i] + fixus_duc(d_z, exitus->pars);
        /* ante ianuam stari possit: nec porta nec pluteus obstet */
        si (   (k >= exitus->columnae
                   || !oppidum_sub_arcu(o, exitus->x, exitus->z, U,
                          limen, limen + U * X / III))
            && oppidum_obstaculum(o, exitus->x + exitus->d_x * U
                   / OPPIDUM_RETIS_DIRECTIO, exitus->z + exitus->d_z * U
                   / OPPIDUM_RETIS_DIRECTIO) >= U * V / VIII)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Puncta et itinera
 * ================================================== */

interior s32
_punctum (
    Opus* p,
     s32  x,
     s32  y,
     s32  z,
     i32  gradus)
{
    OppidumRetisPunctum* q;

    si (p->r->punctorum >= PUNCTA_MAXIMA)
    {
        p->plenum = VERUM;
        redde ZEPHYRUM;
    }
    q            = &p->r->puncta[p->r->punctorum];
    q->x         = x;
    q->y         = y;
    q->z         = z;
    q->gradus    = (s32)gradus;
    q->latitudo  = II * _liberum(p->o, x, z);
    q->primus    = q->numerus = ZEPHYRUM;
    redde p->r->punctorum++;
}

/* @lata: latitudo strati ipsius, ultra quam non ambulatur */
interior OppidumRetisIter*
_iter (
    Opus* p,
     s32  a,
     s32  b,
     s32  genus,
     s32  lata)
{
       OppidumRetisIter* e;
    OppidumRetisPunctum* q = &p->r->puncta[a];
    OppidumRetisPunctum* s = &p->r->puncta[b];
                    s32  plana = _maior(I, _longitudo(s->x - q->x,
                        s->z - q->z));
                    s32 k;

    si (p->r->iterum >= ITINERA_MAXIMA)
    {
        p->plenum = VERUM;
        redde NIHIL;
    }
    e             = &p->r->itinera[p->r->iterum++];
    e->a          = a;
    e->b          = b;
    e->genus      = genus;
    e->longitudo  = _longitudo(plana, s->y - q->y);
    q->latitudo   = _minor(q->latitudo, lata);
    s->latitudo   = _minor(s->latitudo, lata);
    e->latitudo  = _minor(lata, II * _angustiae(p->o, q->x, q->z, s->x,
        s->z, ZEPHYRUM));
    e->clivus           = (s32)((s64)(s->y - q->y) * 1024 / plana);
    e->caput            = ZEPHYRUM;
    e->gradus_altitudo  = ZEPHYRUM;
    per (k = ZEPHYRUM; genus == OPPIDUM_ITER_VIA && k < p->o->arcuum;
        k++)
    {
        constans OppidumArcus* c  = &p->o->arcus[k];
                          s32  z   = (q->z + s->z)
                              / II;

        si (   _maior(q->x, s->x) > c->x[ZEPHYRUM]
            && _minor(q->x, s->x) < c->x[I] && z > c->z[ZEPHYRUM]
            && z < c->z[II])
        {
            e->caput = c->imum - c->via;
        }
    }
    redde e;
}

interior s32
_medium_x (
    constans OppidumTaenia* t,
                       s32  i)
{
    redde (t->a_x[i] + t->b_x[i]) / II;
}

interior s32
_medium_z (
    constans OppidumTaenia* t,
                       s32  i)
{
    redde (t->a_z[i] + t->b_z[i]) / II;
}

interior constans OppidumTaenia*
_viam (
    constans Oppidum* o,
                 s32  k)
{
    s32 i;

    per (i = ZEPHYRUM; i < o->taeniarum; i++)
    {
        si (   o->taeniae[i].genus  == OPPIDUM_VIA
            && o->taeniae[i].series == k)
        {
            redde &o->taeniae[i];
        }
    }
    redde NIHIL;
}

/* altitudo et medium viae ad x (puncta eius x crescente) */
interior vacuum
_in_via (
    constans OppidumTaenia* t,
                       s32  x,
                       s32* y,
                       s32* z)
{
    s32 i = ZEPHYRUM;
    s32 x0;
    s32 x1;
    s32 pars;

    dum (i + II < t->puncta && t->a_x[i + I] < x)
    {
        i++;
    }
    x0 = t->a_x[i];
    x1 = _maior(x0 + I, t->a_x[i + I]);
    pars  = fixus_coge((s32)((s64)(x - x0) * FIXUS_UNUM / (x1 - x0)),
        ZEPHYRUM, FIXUS_UNUM);
    *y = fixus_misce(t->y[i], t->y[i + I], pars);
    *z = fixus_misce(_medium_z(t, i), _medium_z(t, i + I), pars);
}

b32
oppidum_viam_legere (
    constans Oppidum* o,
                 s32  via,
                 s32  x,
                 s32  z,
                 s32* y)
{
    constans OppidumTaenia* t = o && y && via >= ZEPHYRUM ? _viam(o,
        via) : NIHIL;
    s32 medium;

    si (   !t || t->puncta < II || x < t->a_x[ZEPHYRUM] + U
        || x > t->a_x[t->puncta - I] - U)
    {
        redde FALSUM;
    }
    _in_via(t, x, y, &medium);
    redde _absolutum(z - medium) <= _absolutum(t->b_z[ZEPHYRUM]
        - t->a_z[ZEPHYRUM]) / II;
}

/* punctum viae k proximum ad x */
interior s32
_in_serie (
    constans Opus* p,
              s32  k,
              s32  x)
{
    s32 optimum = p->primum[k];
    s32 i;

    per (i = p->primum[k]; i <= p->ultimum[k]; i++)
    {
        si (_absolutum(p->r->puncta[i].x - x)
            < _absolutum(p->r->puncta[optimum].x - x))
        {
            optimum = i;
        }
    }
    redde optimum;
}

interior vacuum
_eventum (
    s32* eventa,
    s32* numerus,
    s32  x)
{
    s32 i;

    per (i = ZEPHYRUM; i < *numerus; i++)
    {
        si (_absolutum(eventa[i] - x) < U / II)
        {
            redde;
        }
    }
    si (*numerus < EVENTA_MAXIMA)
    {
        i = (*numerus)++;
        dum (i > ZEPHYRUM && eventa[i - I] > x)
        {
            eventa[i] = eventa[i - I];
            i--;
        }
        eventa[i] = x;
    }
}

/* ubi murus areae viam premit, medium LIBERUM eius quaeritur:
 * deorsum tantum, nam supra murum area est */
interior s32
_medium_liberum (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  lata)
{
    s32 optima = _liberum(o, x, z);
    s32 medium = z;
    s32 n;

    si (   optima >= VIAE_LIBERUM
        || optima >= oppidum_obstaculum(o, x, z))
    {
        redde z;
    }
    per (n = U / VIII; n <= lata / II; n += U / VIII)
    {
        s32 infra = _liberum(o, x, z + n);

        si (infra > optima)
        {
            optima = infra;
            medium = z + n;
        }
    }
    redde medium;
}

/* puncta viae: iuncturae, ianuae, deinde passus aequi */
interior vacuum
_viam_ponere (
    Opus* p,
     s32  k)
{
    constans       Oppidum* o     = p->o;
    constans OppidumTaenia* t     = _viam(o, k);
                       s32  viae  = o->praecepta.viae;
                       s32  porta = k == viae - I ? o->latus_portae
                           : k == _maior(ZEPHYRUM, viae
                               - III) ? -o->latus_portae
                           : ZEPHYRUM;
    s32 eventa[EVENTA_MAXIMA];
    s32 numerus = ZEPHYRUM;
    s32 x0;
    s32 x1;
    s32 prior   = ZEPHYRUM;
    s32 i;

    p->primum[k]   = p->r->punctorum;
    p->ultimum[k]  = p->r->punctorum - I;
    si (!t || t->puncta < II)
    {
        redde;
    }
    x0 = t->a_x[ZEPHYRUM] + (porta == -I ? PORTAE_RECESSUS
        : FINIS_RECESSUS);
    x1 = t->a_x[t->puncta - I] - (porta == I ? PORTAE_RECESSUS
        : FINIS_RECESSUS);
    /* fines ubi moenia viam oblique secant: introrsum */
    per (i = ZEPHYRUM; i < XVI; i++)
    {
        s32 y;
        s32 z;

        _in_via(t, x0, &y, &z);
        x0 += oppidum_obstaculum(o, x0, z) < CORPUS + II ? U / IV
            : ZEPHYRUM;
        _in_via(t, x1, &y, &z);
        x1 -= oppidum_obstaculum(o, x1, z) < CORPUS + II ? U / IV
            : ZEPHYRUM;
    }
    _eventum(eventa, &numerus, x0);
    _eventum(eventa, &numerus, x1);
    per (i = ZEPHYRUM; i < o->taeniarum; i++)
    {
        constans OppidumTaenia* s = &o->taeniae[i];

        si (s->genus != OPPIDUM_SCALAE)
        {
            perge;
        }
        si (s->series == k + I)
        {
            _eventum(eventa, &numerus, fixus_coge(_medium_x(s,
                ZEPHYRUM), x0, x1));
        }
        si (s->series == k)
        {
            _eventum(eventa, &numerus, fixus_coge(_medium_x(s, s->puncta
                - I), x0, x1));
        }
    }
    si (o->area.adest)
    {
        /* linea supra quam area patet */
        s32 x = (o->area.x[ZEPHYRUM] + o->area.x[I]) / II;
        s32 y;
        s32 z;

        _in_via(t, x, &y, &z);
        si (_absolutum(y - o->area.y) < U / II)
        {
            _eventum(eventa, &numerus, fixus_coge(x, x0, x1));
        }
    }
    per (i = ZEPHYRUM; i < o->aedificiorum; i++)
    {
        constans OppidumAedificium* a = &o->aedificia[i];
                 OppidumIanuaSitus  s;

        si (   (a->series == k
                   && oppidum_ianuam_locare(o, a, FALSUM, &s))
            || (a->series == k + I
                   && oppidum_ianuam_locare(o, a, VERUM, &s)))
        {
            _eventum(eventa, &numerus, fixus_coge(s.x, x0, x1));
        }
    }
    {
        s32 partes = _maior(I, (x1 - x0) / PASSUS_VIAE);

        per (i = I; i < partes; i++)
        {
            _eventum(eventa, &numerus, x0 + (x1 - x0) * i / partes);
        }
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        s32 lata = _absolutum(t->b_z[ZEPHYRUM] - t->a_z[ZEPHYRUM]);
        s32 y;
        s32 z;
        s32 q;

        _in_via(t, eventa[i], &y, &z);
        si (   (porta == -I && i == ZEPHYRUM)
            || (porta == I && i == numerus - I))
        {
            /* intra portam: potius in axe eius, si via ibi flectitur */
            s32 axis = _medium_z(t, porta == I ? t->puncta - I
                : ZEPHYRUM);
            s32 n;

            per (n = I; n <= II; n++)
            {
                s32 altera = z + (axis - z) * n / II;

                si (oppidum_obstaculum(o, eventa[i], altera)
                    > oppidum_obstaculum(o, eventa[i], z))
                {
                    z = altera;
                }
            }
        }
        alioquin
        {
            z = _medium_liberum(o, eventa[i], z, lata);
        }
        q = _punctum(p, eventa[i], y, z, t->gradus);
        si (i > ZEPHYRUM)
        {
            (vacuum)_iter(p, prior, q, OPPIDUM_ITER_VIA, lata);
        }
        prior = q;
    }
    p->ultimum[k] = p->r->punctorum - I;
}

/* recta per solum, punctis interpositis */
interior vacuum
_per_solum (
    Opus* p,
     s32  a,
     s32  b,
     s32  genus,
     i32  gradus)
{
    OppidumRetisPunctum q = p->r->puncta[a];
    OppidumRetisPunctum s = p->r->puncta[b];
    s32 partes = _maior(I, _longitudo(s.x - q.x, s.z - q.z)
        / PASSUS_VIAE);
    s32 prior = a;
    s32 i;

    per (i = I; i <= partes; i++)
    {
        s32 x = q.x + (s.x - q.x) * i / partes;
        s32 z = q.z + (s.z - q.z) * i / partes;
        s32 novum  = i == partes ? b : _punctum(p, x,
            oppidum_solum(p->o, x, z), z, gradus);

        (vacuum)_iter(p, prior, novum, genus, IV * U);
        prior = novum;
    }
}

/* Redde: punctum summum */
interior s32
_scalas_ponere (
                      Opus* p,
    constans OppidumTaenia* t)
{
    /* limen scalarum summarum gradus non est */
    s32 limen  = t->series == ZEPHYRUM ? I : ZEPHYRUM;
    s32 n      = t->puncta - I - limen;
    s32 plana   = _absolutum(_medium_z(t, n + limen) - _medium_z(t,
        limen));
    s32 partes  = fixus_coge(plana / PASSUS_VIAE, I, n);
    s32 primum  = ZEPHYRUM;
    s32 prior   = ZEPHYRUM;
    s32 i;

    per (i = ZEPHYRUM; i <= partes; i++)
    {
        /* in medio gradu, ubi pes stat */
        s32 j = limen + (n - I) * i / partes;
        s32 q = _punctum(p, (_medium_x(t, j) + _medium_x(t, j + I))
            / II, t->y[j + I], (_medium_z(t, j) + _medium_z(t, j + I))
            / II, t->gradus);

        si (i == ZEPHYRUM)
        {
            primum = q;
        }
        alioquin
        {
            OppidumRetisIter* e = _iter(p, prior, q,
                OPPIDUM_ITER_SCALAE, _absolutum(t->b_x[j] - t->a_x[j]));

            si (e)
            {
                e->gradus_altitudo = _absolutum(t->y[n + limen]
                    - t->y[limen]) / n;
            }
        }
        prior = q;
    }
    si (t->series > ZEPHYRUM)
    {
        (vacuum)_iter(p, _in_serie(p, t->series - I,
            p->r->puncta[primum].x), primum, OPPIDUM_ITER_VIA, III * U);
    }
    si (t->series < p->o->praecepta.viae)
    {
        (vacuum)_iter(p, prior, _in_serie(p, t->series,
            p->r->puncta[prior].x), OPPIDUM_ITER_VIA, III * U);
    }
    redde primum;
}

/* via extra portam: 'k' via oppidi, 'latus' finis eius */
interior vacuum
_foras_ponere (
                      Opus* p,
    constans OppidumTaenia* t,
                       s32  k,
                       s32  latus,
                       s32  genus)
{
    s32 prior = latus > ZEPHYRUM ? p->ultimum[k] : p->primum[k];
    s32 i;

    /* punctum 0 sub ipsa porta est: recta per eam */
    per (i = ZEPHYRUM; i < t->puncta; i++)
    {
        s32 x = _medium_x(t, i);
        s32 z = _medium_z(t, i);
        s32 q;

        si (i > I && (i & I) == ZEPHYRUM && i + I < t->puncta)
        {
            perge;
        }
        q = _punctum(p, x, i < t->strata ? t->y[i] : oppidum_solum(p->o,
            x, z), z, t->gradus);
        {
            OppidumRetisIter* e = _iter(p, prior, q, i <= I
                ? OPPIDUM_ITER_PORTA : genus,
                _longitudo(t->b_x[i] - t->a_x[i], t->b_z[i]
                    - t->a_z[i]));
            s32 j;

            per (j = ZEPHYRUM; e && i <= I && j < p->o->aedificiorum;
                j++)
            {
                constans OppidumAedificium* a = &p->o->aedificia[j];

                si (   a->genus                    == OPPIDUM_PORTA
                    && (a->x[ZEPHYRUM] > ZEPHYRUM) == (latus > ZEPHYRUM)
                    && z > a->z[ZEPHYRUM] && z < a->z[II])
                {
                    e->caput = a->fornix;
                }
            }
        }
        prior = q;
    }
}


/* ==================================================
 * Ianuae et stationes
 * ================================================== */

/* punctum proximum unde recta libera est; -I si nullum */
interior s32
_proximum (
    constans Opus* p,
              s32  x,
              s32  y,
              s32  z,
              s32  omissum)
{
    s32 optimum  = -I;
    s32 minima   = X * U;
    s32 i;

    per (i = ZEPHYRUM; i < p->r->punctorum; i++)
    {
        constans OppidumRetisPunctum* q = &p->r->puncta[i];
                                 s32  d;

        si (   _absolutum(q->x - x) >= minima
            || _absolutum(q->z - z) >= minima
            || _absolutum(q->y - y) > II * U)
        {
            perge;
        }
        d = _longitudo(q->x - x, q->z - z);
        si (   d < minima && _angustiae(p->o, q->x, q->z, x, z, omissum)
            >= CORPUS)
        {
            minima   = d;
            optimum  = i;
        }
    }
    redde optimum;
}

interior vacuum
_ianuam_addere (
    Opus* p,
     s32  aedificium,
     s32  x,
     s32  y,
     s32  z,
     s32  d_x,
     s32  d_z,
     s32  latitudo,
     s32  altitudo)
{
    OppidumRetisIanua* e;
                  s32  q = _proximum(p, x, y, z, U / II + CORPUS / II);

    si (p->r->ianuarum >= IANUAE_MAXIMAE)
    {
        p->plenum = VERUM;
        redde;
    }
    e              = &p->r->ianuae[p->r->ianuarum++];
    e->x           = x;
    e->y           = y;
    e->z           = z;
    e->d_x         = d_x;
    e->d_z         = d_z;
    e->aedificium  = aedificium;
    e->punctum     = q;
    e->latitudo    = latitudo;
    e->altitudo    = altitudo;
}

b32
oppidum_in_scalis (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  radius)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];
                           s32  n = t->puncta - I;
                           s32  q_x[IV];
                           s32  q_z[IV];

        si (t->genus != OPPIDUM_SCALAE)
        {
            perge;
        }
        q_x[ZEPHYRUM]  = t->a_x[ZEPHYRUM];
        q_x[I]         = t->b_x[ZEPHYRUM];
        q_x[II]        = t->b_x[n];
        q_x[III]       = t->a_x[n];
        q_z[ZEPHYRUM]  = t->a_z[ZEPHYRUM];
        q_z[I]         = t->b_z[ZEPHYRUM];
        q_z[II]        = t->b_z[n];
        q_z[III]       = t->a_z[n];
        si (_a_quadrangulo(x, z, q_x, q_z) < radius + U / II)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Redde: index stationis; -I si locus non vacat */
interior s32
_stationem (
    Opus* p,
     s32  genus,
     s32  x,
     s32  y,
     s32  z,
     s32  d_x,
     s32  d_z,
     s32  radius)
{
    OppidumRetisStatio* e;
                   s32  l = _maior(I, _longitudo(d_x, d_z));
                   s32  q;
                   s32  k;

    si (   p->r->stationum >= STATIONES_MAXIMAE
        || oppidum_obstaculum(p->o, x, z) < radius
        || oppidum_in_scalis(p->o, x, z, radius)
        || (genus == OPPIDUM_STATIO_ECCLESIA
               && _a_quadrangulo(x, z, p->o->area.x, p->o->area.z)
                   > ZEPHYRUM))
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < p->r->stationum; k++)
    {
        constans OppidumRetisStatio* s = &p->r->stationes[k];

        si (_longitudo(s->x - x, s->z - z) < s->radius + radius)
        {
            redde -I;
        }
    }
    q = _proximum(p, x, y, z, ZEPHYRUM);
    si (q < ZEPHYRUM)
    {
        redde -I;
    }
    e           = &p->r->stationes[p->r->stationum];
    e->x        = x;
    e->y        = y;
    e->z        = z;
    e->d_x      = (s32)((s64)d_x * OPPIDUM_RETIS_DIRECTIO / l);
    e->d_z      = (s32)((s64)d_z * OPPIDUM_RETIS_DIRECTIO / l);
    e->genus    = genus;
    e->punctum  = q;
    e->radius   = radius;
    e->par      = -I;
    redde p->r->stationum++;
}

/* an stans in (x, z) viam per puncta non angustet: a linea media cuique
 * itineri VIA_RELICTA una ex parte manet */
interior b32
_viam_relinquit (
    constans Opus* p,
              s32  x,
              s32  z,
              s32  radius)
{
    s32 k;

    per (k = ZEPHYRUM; k < p->r->iterum; k++)
    {
        constans OppidumRetisIter* e = &p->r->itinera[k];
        constans OppidumRetisPunctum* a = &p->r->puncta[e->a];
        constans OppidumRetisPunctum* b = &p->r->puncta[e->b];
        s32 d = oppidum_a_segmento(x, z, a->x, a->z, b->x, b->z);

        /* ab ora stantis ad murum adversum: d + latitudo / II */
        si (   d < e->latitudo / II + radius
            && (d < radius
                   || d - radius + e->latitudo / II < VIA_RELICTA))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_ianuas_ponere (
    Opus* p)
{
    constans Oppidum* o = p->o;
                 s32  k;
                 s32  facies;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        per (facies = ZEPHYRUM; facies < II; facies++)
        {
            OppidumIanuaSitus s;
            s32 via  = facies ? a->series - I : a->series;
            s32 y    = facies ? a->limen_superum : a->limen_inferum;
            s32 z;

            si (!oppidum_ianuam_locare(o, a, facies, &s))
            {
                perge;
            }
            si (   a->series >= ZEPHYRUM && via >= ZEPHYRUM
                && via < o->praecepta.viae && _viam(o, via))
            {
                _in_via(_viam(o, via), s.x, &y, &z);
            }
            alioquin
            {
                y = oppidum_solum(o, s.x + s.d_x * U
                    / OPPIDUM_RETIS_DIRECTIO, s.z + s.d_z * U
                    / OPPIDUM_RETIS_DIRECTIO);
            }
            _ianuam_addere(p, k, s.x, y, s.z, s.d_x, s.d_z, III * U
                / II, III * U);
        }
        si (a->genus == OPPIDUM_ECCLESIA && o->area.adest)
        {
            s32 i    = a->frons < ZEPHYRUM ? ZEPHYRUM : I;
            s32 j    = a->frons < ZEPHYRUM ? III : II;
            s32 d_x  = a->x[j] - a->x[i];
            s32 d_z  = a->z[j] - a->z[i];
            s32 l    = _maior(I, _longitudo(d_x, d_z));

            _ianuam_addere(p, k, (a->x[i] + a->x[j]) / II, o->area.y,
                (a->z[i] + a->z[j]) / II, (s32)((s64)d_z * a->frons
                * OPPIDUM_RETIS_DIRECTIO / l), (s32)((s64)-d_x
                * a->frons * OPPIDUM_RETIS_DIRECTIO / l), U * XI / V,
                U * XXI / V);
        }
        si (a->genus == OPPIDUM_TURRIS || a->genus == OPPIDUM_SACELLUM)
        {
            s32 d_x  = a->x[II] - a->x[III];
            s32 d_z  = a->z[II] - a->z[III];
            s32 l    = _maior(I, _longitudo(d_x, d_z));

            d_x = (s32)((s64)d_x * OPPIDUM_RETIS_DIRECTIO / l);
            d_z = (s32)((s64)d_z * OPPIDUM_RETIS_DIRECTIO / l);
            _ianuam_addere(p, k, (a->x[II] + a->x[III]) / II,
                oppidum_solum(o, (a->x[II] + a->x[III]) / II - d_z * U
                / OPPIDUM_RETIS_DIRECTIO, (a->z[II] + a->z[III]) / II
                + d_x * U / OPPIDUM_RETIS_DIRECTIO), (a->z[II]
                + a->z[III]) / II, -d_z, d_x, III * U / II,
                U * XVI / V);
        }
    }
}

/* a via in speculam: punctum prope murum ad dextram scamni */
interior s32
_speculam_iungere (
    Opus* p)
{
        constans OppidumSpecula* q = &p->o->specula;
     constans OppidumAedificium* a;
                            s32  secus;
                            s32  x;
                            s32  z;
                            s32  via;
                            s32  n;

    si (!q->adest)
    {
        redde -I;
    }
    a      = &p->o->aedificia[q->aedificium];
    secus  = _longitudo(a->x[II] - a->x[III], a->z[II] - a->z[III])
        / IV;
    x    = q->x + (s32)((s64)q->d_z * secus / 1024);
    z    = q->z - (s32)((s64)q->d_x * secus / 1024);
    via  = _in_serie(p, p->o->praecepta.viae - I, x);
    n    = _punctum(p, x, a->cornix, z, (i32)p->r->puncta[via].gradus);
    redde _iter(p, via, n, OPPIDUM_ITER_AREA, III * U) ? n : -I;
}

interior vacuum
_stationes_ponere (
    Opus* p)
{
    constans Oppidum* o = p->o;
                 s32  k;
                 s32  n;

    si (o->area.adest)
    {
        constans OppidumArea* a = &o->area;

        /* paria colloquentium: ad latera areae, puteus medius */
        per (n = I; n < IV; n += II)
        {
            s32 pars = n == I ? XVIII : 82;   /* centesimae */
            s32 x = ((a->x[ZEPHYRUM] + a->x[III]) * (C - pars)
                + (a->x[I] + a->x[II]) * pars) / CC;
            s32 z = (a->z[ZEPHYRUM] + a->z[I] + III * (a->z[II]
                + a->z[III])) / VIII;
            s32 i = _stationem(p, OPPIDUM_STATIO_AREA, x - U * IV / V,
                a->y, z, I, ZEPHYRUM, U / II);
            s32 j = i < ZEPHYRUM ? -I : _stationem(p,
                OPPIDUM_STATIO_AREA, x + U * IV / V, a->y, z, -I,
                ZEPHYRUM, U / II);

            si (j >= ZEPHYRUM)
            {
                p->r->stationes[i].par = j;
                p->r->stationes[j].par = i;
            }
        }
    }
    si (o->area.adest)
    {
        /* ad puteum: aquam haurientes */
        s32 x;
        s32 z;

        oppidum_puteum_locare(o, &x, &z);
        per (n = -I; n <= I; n++)
        {
            s32 d_x = n * (OPPIDUM_PUTEI_RADIUS + U * II / III);
            s32 d_z = n ? ZEPHYRUM : OPPIDUM_PUTEI_RADIUS + U * II
                / III;

            (vacuum)_stationem(p, OPPIDUM_STATIO_PUTEUS, x + d_x,
                o->area.y, z + d_z, -d_x, -d_z, CORPUS);
        }
    }
    per (k = ZEPHYRUM; k < p->r->ianuarum; k++)
    {
        constans OppidumRetisIanua* e = &p->r->ianuae[k];
        s32 genus = (s32)o->aedificia[e->aedificium].genus;
        s32 iuxta = e->latitudo / II + U * IV / V;
        s32 ante = U * III / V;

        si (genus != OPPIDUM_DOMUS && genus != OPPIDUM_ECCLESIA)
        {
            perge;
        }
        per (n = -I; n <= I; n += II)
        {
            s32 x = e->x + (e->d_x * ante - e->d_z * iuxta * n)
                / OPPIDUM_RETIS_DIRECTIO;
            s32 z = e->z + (e->d_z * ante + e->d_x * iuxta * n)
                / OPPIDUM_RETIS_DIRECTIO;
            s32 y = e->y;
            s32 q;

            si (genus == OPPIDUM_DOMUS)
            {
                /* via inclinata est */
                q = e->punctum;
                si (q < ZEPHYRUM || !_viam_relinquit(p, x, z, CORPUS))
                {
                    perge;
                }
                {
                    constans OppidumAedificium* a =
                        &o->aedificia[e->aedificium];
                    s32 via = e->d_z > ZEPHYRUM ? a->series : a->series
                        - I;

                    si (   a->series >= ZEPHYRUM && via >= ZEPHYRUM
                        && _viam(o, via))
                    {
                        constans OppidumTaenia* t = _viam(o, via);
                                           s32  medium;

                        /* ultra puncta viae pavimentum portae est */
                        si (   x < p->r->puncta[p->primum[via]].x
                            || x > p->r->puncta[p->ultimum[via]].x)
                        {
                            perge;
                        }
                        _in_via(t, x, &y, &medium);
                        /* extra pavimentum solum nudum est */
                        si (_absolutum(z - medium) > _absolutum(
                            t->b_z[ZEPHYRUM] - t->a_z[ZEPHYRUM]) / II)
                        {
                            perge;
                        }
                    }
                    alioquin
                    {
                        y = oppidum_solum(o, x, z);
                    }
                }
            }
            q = _stationem(p, genus == OPPIDUM_DOMUS
                ? OPPIDUM_STATIO_IANUA : OPPIDUM_STATIO_ECCLESIA, x, y,
                z, e->d_x, e->d_z, CORPUS);
            si (q >= ZEPHYRUM && genus == OPPIDUM_DOMUS)
            {
                frange;
            }
        }
    }
    /* ad murum speculae: tres, vallem spectantes */
    per (n = -I; o->specula.adest && n <= I; n++)
    {
        constans OppidumSpecula* q     = &o->specula;
        constans OppidumAedificium* a  = &o->aedificia[q->aedificium];
        s32 secus = _longitudo(a->x[II] - a->x[III], a->z[II]
            - a->z[III]) * III * n / X;
        s32 ante  = U * V / IV - OPPIDUM_SPECULAE_CRASSITUDO - CORPUS
            - IV;

        (vacuum)_stationem(p, OPPIDUM_STATIO_SPECULA,
            q->x + (q->d_z * secus + q->d_x * ante) / 1024, a->cornix,
            q->z + (q->d_z * ante - q->d_x * secus) / 1024, q->d_x,
            q->d_z, CORPUS);
    }
    /* specula: plutei ad vallem */
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        constans OppidumMurus* m    = &o->muri[k];
                          s32  x     = (m->x[ZEPHYRUM]
                              + m->x[I]) / II;
                          s32 z     = (m->z[ZEPHYRUM]
                              + m->z[I]) / II;
                          s32 d_x   = m->x[I]
                              - m->x[ZEPHYRUM];
                          s32 d_z   = m->z[I]
                              - m->z[ZEPHYRUM];
                          s32 l     = _maior(I,
                              _longitudo(d_x, d_z));
                          s32 ante  = m->crassitudo / II
                              + CORPUS + II;
                          s32 via;

        si (m->genus != OPPIDUM_PLUTEUS || l < U * III / II)
        {
            perge;
        }
        si (d_x < ZEPHYRUM)
        {
            d_x = -d_x;
            d_z = -d_z;
        }
        x += (s32)((s64)d_z * ante / l);
        z -= (s32)((s64)d_x * ante / l);
        per (via = ZEPHYRUM; via < o->praecepta.viae; via++)
        {
            s32 y;
            s32 medium;

            si (!_viam(o, via))
            {
                perge;
            }
            _in_via(_viam(o, via), x, &y, &medium);
            /* via supra murum: hic ad vallem spectat */
            si (   z > medium && z < medium + III * U
                && _viam_relinquit(p, x, z, CORPUS))
            {
                (vacuum)_stationem(p, OPPIDUM_STATIO_SPECULA, x, y, z,
                    -d_z, d_x, CORPUS);
            }
        }
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];

        /* rhedarius extra portam inferiorem viam spectat */
        per (n = IV; t->genus == OPPIDUM_VIA_PORTAE && n < X
            && n < t->puncta; n++)
        {
            s32 d_x  = t->a_x[n] - t->b_x[n];
            s32 d_z  = t->a_z[n] - t->b_z[n];
            s32 l    = _maior(I, _longitudo(d_x, d_z));
            s32 x    = t->b_x[n] - (s32)((s64)d_x * U / (II * l));
            s32 z    = t->b_z[n] - (s32)((s64)d_z * U / (II * l));

            si (   _viam_relinquit(p, x, z, U * IV / V)
                && _stationem(p, OPPIDUM_STATIO_PORTA, x,
                       oppidum_solum(o, x, z), z, d_x, d_z, U * IV / V)
                    >= ZEPHYRUM)
            {
                frange;
            }
        }
    }
}

interior vacuum
_vicinos_ponere (
    OppidumRete* r)
{
    s32 summa = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        r->puncta[r->itinera[k].a].numerus++;
        r->puncta[r->itinera[k].b].numerus++;
    }
    per (k = ZEPHYRUM; k < r->punctorum; k++)
    {
        r->puncta[k].primus   = summa;
        summa                 += r->puncta[k].numerus;
        r->puncta[k].numerus  = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        OppidumRetisPunctum* a = &r->puncta[r->itinera[k].a];
        OppidumRetisPunctum* b = &r->puncta[r->itinera[k].b];

        r->vicini[a->primus + a->numerus++] = k;
        r->vicini[b->primus + b->numerus++] = k;
    }
}

interior vacuum
_aream_ponere (
    Opus* p)
{
    constans OppidumArea* a = &p->o->area;
    s32 medium_x = (a->x[ZEPHYRUM] + a->x[I] + a->x[II] + a->x[III])
        / IV;
    s32 medium_z  = (a->z[ZEPHYRUM] + a->z[I] + a->z[II] + a->z[III])
        / IV;
    s32 q         = _punctum(p, medium_x, a->y, medium_z,
        OPPIDUM_GRADUS_SUPERIOR);
    s32 optimum  = -I;
    s32 x        = (a->x[ZEPHYRUM] + a->x[I]) / II;
    s32 k;

    per (k = ZEPHYRUM; k < p->o->praecepta.viae; k++)
    {
        s32 y;
        s32 z;

        si (!_viam(p->o, k))
        {
            perge;
        }
        _in_via(_viam(p->o, k), x, &y, &z);
        si (_absolutum(y - a->y) < U / II && z < medium_z)
        {
            optimum = _in_serie(p, k, x);
        }
    }
    si (optimum >= ZEPHYRUM)
    {
        (vacuum)_iter(p, optimum, q, OPPIDUM_ITER_AREA, IV * U);
    }
    per (k = ZEPHYRUM; k < p->o->aedificiorum; k++)
    {
        constans OppidumAedificium* e = &p->o->aedificia[k];

        si (e->genus == OPPIDUM_ECCLESIA)
        {
            s32 i = e->frons < ZEPHYRUM ? ZEPHYRUM : I;
            s32 j = e->frons < ZEPHYRUM ? III : II;

            (vacuum)_iter(p, q, _punctum(p, (e->x[i] + e->x[j]) / II
                + e->frons * II * U, a->y, (e->z[i] + e->z[j]) / II,
                OPPIDUM_GRADUS_SUPERIOR), OPPIDUM_ITER_AREA, IV * U);
        }
    }
}

OppidumRete*
oppidum_rete_nudum_struere (
             Piscina* piscina,
    constans Oppidum* o)
{
    Opus p;
     s32 turris = -I;
     s32 k;

    si (!piscina || !o)
    {
        redde NIHIL;
    }
    memset(&p, ZEPHYRUM, magnitudo(p));
    p.o  = o;
    p.r  = (OppidumRete*)piscina_conari_allocare(piscina,
        magnitudo(*p.r));
    si (!p.r)
    {
        redde NIHIL;
    }
    memset(p.r, ZEPHYRUM, magnitudo(*p.r));
    p.r->puncta     = (OppidumRetisPunctum*)piscina_conari_allocare(
        piscina, PUNCTA_MAXIMA * magnitudo(OppidumRetisPunctum));
    p.r->itinera    = (OppidumRetisIter*)piscina_conari_allocare(
        piscina, ITINERA_MAXIMA * magnitudo(OppidumRetisIter));
    p.r->vicini     = (s32*)piscina_conari_allocare(piscina, II
        * ITINERA_MAXIMA * magnitudo(s32));
    p.r->ianuae     = (OppidumRetisIanua*)piscina_conari_allocare(
        piscina, IANUAE_MAXIMAE * magnitudo(OppidumRetisIanua));
    p.r->stationes  = (OppidumRetisStatio*)piscina_conari_allocare(
        piscina, STATIONES_MAXIMAE * magnitudo(OppidumRetisStatio));
    si (   !p.r->puncta || !p.r->itinera || !p.r->vicini
        || !p.r->ianuae || !p.r->stationes)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < o->praecepta.viae; k++)
    {
        _viam_ponere(&p, k);
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        si (a->genus == OPPIDUM_TURRIS)
        {
            s32 x = (a->x[II] + a->x[III]) / II;
            s32 z = (a->z[II] + a->z[III]) / II + III * U / II;

            turris = _punctum(&p, x, oppidum_solum(o, x, z), z,
                OPPIDUM_GRADUS_TURRIS);
        }
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* t = &o->taeniae[k];

        si (t->genus == OPPIDUM_SCALAE)
        {
            s32 summum = _scalas_ponere(&p, t);

            si (t->series == ZEPHYRUM && turris >= ZEPHYRUM)
            {
                _per_solum(&p, summum, turris, OPPIDUM_ITER_SEMITA,
                    OPPIDUM_GRADUS_TURRIS);
            }
        }
        alioquin si (t->genus == OPPIDUM_VIA_PORTAE)
        {
            _foras_ponere(&p, t, o->praecepta.viae - I, o->latus_portae,
                OPPIDUM_ITER_CARRARIA);
        }
        alioquin si (t->genus == OPPIDUM_SEMITA)
        {
            _foras_ponere(&p, t, _maior(ZEPHYRUM, o->praecepta.viae
                - III), -o->latus_portae, OPPIDUM_ITER_SEMITA);
        }
    }
    si (o->area.adest)
    {
        _aream_ponere(&p);
    }
    (vacuum)_speculam_iungere(&p);
    _ianuas_ponere(&p);
    _stationes_ponere(&p);
    _vicinos_ponere(p.r);
    redde p.plenum ? NIHIL : p.r;
}


/* res in solo et partes parietum ab aliis petitae */
interior s32
_res_obstat (
                constans Oppidum* o,
    constans ApparatusPositiones* p,
                             s32  x,
                             s32  z)
{
    s32 optima = apparatus_obstat(p, x, z);
    s32 k;

    per (k = ZEPHYRUM; k < o->occupatorum; k++)
    {
         constans OppidumOccupatum* e = &o->occupata[k];
        constans OppidumAedificium* a;
                               s32  i = e->superior ? ZEPHYRUM : III;
                               s32  j = e->superior ? I : II;
                               s32  d_x;
                               s32  d_z;
                               s32  l;

        /* puteus areae nullum aedificium habet */
        si (e->aedificium < ZEPHYRUM)
        {
            perge;
        }
        a    = &o->aedificia[e->aedificium];
        d_x  = a->x[j] - a->x[i];
        d_z  = a->z[j] - a->z[i];
        l    = _maior(I, _longitudo(d_x, d_z));

        optima = _minor(optima, _maior(ZEPHYRUM, oppidum_a_segmento(x,
            z, a->x[i] + (s32)((s64)d_x * e->t0 / l), a->z[i]
            + (s32)((s64)d_z * e->t0 / l), a->x[i] + (s32)((s64)d_x
            * e->t1 / l), a->z[i] + (s32)((s64)d_z * e->t1 / l))
            - e->profunditas));
    }
    redde optima;
}

OppidumRete*
oppidum_rete_struere (
             Piscina* piscina,
    constans Oppidum* o)
{
            OppidumRete* r = oppidum_rete_nudum_struere(piscina, o);
    ApparatusPositiones* s = oppidum_apparatum_struere(piscina, o, r,
        NIHIL);
                s32 k;

    si (!r || !s)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < r->punctorum; k++)
    {
        OppidumRetisPunctum* q = &r->puncta[k];

        q->latitudo = _minor(q->latitudo, II
            * _res_obstat(o, s, q->x, q->z));
    }
    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        OppidumRetisIter* e = &r->itinera[k];
        constans OppidumRetisPunctum* a = &r->puncta[e->a];
        constans OppidumRetisPunctum* b = &r->puncta[e->b];
        s32 n = _maior(I, e->longitudo * IV / U);
        s32 t;

        per (t = ZEPHYRUM; t <= n; t++)
        {
            e->latitudo = _minor(e->latitudo, II
                * _res_obstat(o, s, a->x + (b->x - a->x) * t
                / n, a->z + (b->z - a->z) * t / n));
        }
    }
    redde r;
}


/* ==================================================
 * Iudicium
 * ================================================== */

interior vacuum
_culpare (
    OppidumRetisIudicium* e,
                     s32* numerus,
                     s32  x,
                     s32  z)
{
    si (e->vitia == ZEPHYRUM)
    {
        e->x = x;
        e->z = z;
    }
    (*numerus)++;
    e->vitia++;
}

b32
oppidum_rete_iudicare (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* r,
    OppidumRetisIudicium* exitus)
{
     i8* attacta;
    s32* acies;
    s32  caput = ZEPHYRUM;
    s32  cauda = ZEPHYRUM;
    s32  k;
    s32  i;

    si (!piscina || !o || !r || !exitus)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    attacta  = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)r->punctorum + I);
    acies    = (s32*)piscina_conari_allocare(piscina,
        ((memoriae_index)r->punctorum + I) * magnitudo(s32));
    si (!attacta || !acies)
    {
        redde FALSUM;
    }
    memset(attacta, ZEPHYRUM, (memoriae_index)r->punctorum + I);
    per (k = ZEPHYRUM; k < r->iterum && cauda == ZEPHYRUM; k++)
    {
        si (r->itinera[k].genus == OPPIDUM_ITER_CARRARIA)
        {
            attacta[r->itinera[k].b]  = I;
            acies[cauda++]            = r->itinera[k].b;
        }
    }
    dum (caput < cauda)
    {
        constans OppidumRetisPunctum* q    = &r->puncta[acies[caput]];
                                 s32  hic_  =
                                     acies[caput++];

        per (i = ZEPHYRUM; i < q->numerus; i++)
        {
            constans OppidumRetisIter* e =
                &r->itinera[r->vicini[q->primus + i]];
            s32 alter = e->a == hic_ ? e->b : e->a;

            si (!attacta[alter])
            {
                attacta[alter] = I;
                acies[cauda++] = alter;
            }
        }
    }
    per (k = ZEPHYRUM; k < r->punctorum; k++)
    {
        constans OppidumRetisPunctum* q = &r->puncta[k];

        si (!attacta[k])
        {
            _culpare(exitus, &exitus->disiuncta, q->x, q->z);
        }
        si (oppidum_obstaculum(o, q->x, q->z) < CORPUS)
        {
            _culpare(exitus, &exitus->in_muro, q->x, q->z);
        }
    }
    per (k = ZEPHYRUM; k < r->iterum; k++)
    {
        constans OppidumRetisIter* e = &r->itinera[k];

        si (e->latitudo < II * CORPUS)
        {
            _culpare(exitus, &exitus->in_muro, r->puncta[e->a].x,
                r->puncta[e->a].z);
        }
        alioquin si (e->latitudo < 84)
        {
            exitus->angusta++;
        }
    }
    per (k = ZEPHYRUM; k < r->ianuarum; k++)
    {
        constans OppidumRetisIanua* e = &r->ianuae[k];

        si (e->punctum < ZEPHYRUM || !attacta[e->punctum])
        {
            _culpare(exitus, o->aedificia[e->aedificium].genus
                == OPPIDUM_TURRIS ? &exitus->turres_clausae
                : &exitus->ianuae_clausae, e->x, e->z);
        }
    }
    per (k = ZEPHYRUM; k < r->stationum; k++)
    {
        constans OppidumRetisStatio* s = &r->stationes[k];

        si (   !attacta[s->punctum]
            || oppidum_obstaculum(o, s->x, s->z) < s->radius)
        {
            _culpare(exitus, &exitus->stationes_malae, s->x, s->z);
        }
    }
    redde VERUM;
}
