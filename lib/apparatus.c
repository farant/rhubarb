/* apparatus.c - vide apparatus.h */
#include "apparatus.h"
#include "fixus.h"
#include <stdio.h>
#include <string.h>

#define U                 APPARATUS_UNITAS
#define DIRECTIO          APPARATUS_DIRECTIO
#define RERUM_MAXIMUM     768
#define LONGINQUUM        (1000 * U)
#define PARIETI_PROPE     III          /* ne cum pariete luctentur */
#define PRONITAS          (U / III)    /* maxima sub re una */
#define SOL_APRICUS       330
#define SOL_UMBROSUS      200
#define PROSPECTUS        (VIII * U)
#define RIVUS             113u

nomen structura {
    constans ApparatusLocus* l;
        ApparatusPositiones* p;
} Opus;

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

/* 0 .. summa - I */
interior s32
_sors (
    i32 semen,
    i32 index,
    s32 summa)
{
    redde (s32)((s64)fixus_fortuitum(index, RIVUS, semen) * summa
        / FIXUS_UNUM);
}

interior s32
_a_segmento (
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


/* ==================================================
 * Spatium
 * ================================================== */

/* res quae in solo stat (ceterae in pariete aut supra capita) */
interior b32
_stat (
    i32 usus)
{
    redde usus == APPARATUS_LIGNA || usus == APPARATUS_SEDES
        || usus == APPARATUS_OLLA || usus == APPARATUS_ARBOR
        || usus == APPARATUS_PUTEUS || usus >= APPARATUS_USUS_ALIENI;
}

/* segmentum medium vestigii */
interior vacuum
_axem_legere (
    constans ApparatusPositio* e,
                          s32* x,
                          s32* z)
{
    s32 l = _maior(ZEPHYRUM, e->semi - e->radius);

    x[ZEPHYRUM]  = e->x + e->d_z * l / DIRECTIO;
    z[ZEPHYRUM]  = e->z - e->d_x * l / DIRECTIO;
    x[I]         = e->x - e->d_z * l / DIRECTIO;
    z[I]         = e->z + e->d_x * l / DIRECTIO;
}

s32
apparatus_obstat (
    constans ApparatusPositiones* p,
                             s32  x,
                             s32  z)
{
    s32 optima = LONGINQUUM;
    s32 k;

    per (k = ZEPHYRUM; p && k < p->numerus; k++)
    {
        constans ApparatusPositio* e = &p->res[k];
                              s32  q_x[II];
                              s32  q_z[II];

        si (   !_stat(e->usus) || _absolutum(e->x - x) > VIII * U
            || _absolutum(e->z - z) > VIII * U)
        {
            perge;
        }
        _axem_legere(e, q_x, q_z);
        optima = _minor(optima, _maior(ZEPHYRUM, _a_segmento(x, z,
            q_x[ZEPHYRUM], q_z[ZEPHYRUM], q_x[I], q_z[I])
                - e->radius));
    }
    redde optima;
}

interior s32
_ad_segmentum (
    constans ApparatusPositio* e,
                          s32  x0,
                          s32  z0,
                          s32  x1,
                          s32  z1)
{
    s32 margo = e->semi + III * U;
    s32 x[II];
    s32 z[II];
    s32 d;

    si (   _maior(x0, x1) < e->x - margo || _minor(x0, x1) > e->x
        + margo || _maior(z0, z1) < e->z - margo || _minor(z0, z1)
            > e->z + margo)
    {
        redde LONGINQUUM;
    }
    _axem_legere(e, x, z);
    d = _a_segmento(x[ZEPHYRUM], z[ZEPHYRUM], x0, z0, x1, z1);
    d = _minor(d, _a_segmento(x[I], z[I], x0, z0, x1, z1));
    d = _minor(d, _a_segmento(x0, z0, x[ZEPHYRUM], z[ZEPHYRUM], x[I],
        z[I]));
    d = _minor(d, _a_segmento(x1, z1, x[ZEPHYRUM], z[ZEPHYRUM], x[I],
        z[I]));
    redde d - e->radius;
}

interior b32
_cedit (
      constans ApparatusLocus* l,
    constans ApparatusPositio* e)
{
    s32 k;

    per (k = ZEPHYRUM; k < l->viarum; k++)
    {
        constans ApparatusVia* v = &l->viae[k];

        si (_ad_segmentum(e, v->a_x, v->a_z, v->b_x, v->b_z)
            < v->libera)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < l->aperturarum; k++)
    {
        constans ApparatusApertura* a = &l->aperturae[k];
          constans ApparatusParies* w = &l->parietes[a->paries];

        si (   a->genus == APPARATUS_IANUA
            && _ad_segmentum(e, a->x, a->z, a->x + w->d_x * U
                / DIRECTIO, a->z
                   + w->d_z * U / DIRECTIO) < a->latitudo / II + VI)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < l->circulorum; k++)
    {
        constans ApparatusCirculus* c = &l->circuli[k];

        si (_ad_segmentum(e, c->x, c->z, c->x, c->z) < c->radius)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* an alius partem parietis iam habeat */
interior b32
_occupatum (
    constans ApparatusLocus* l,
                        s32  paries,
                        s32  t,
                        s32  semi,
                        s32  supra)
{
    s32 k;

    per (k = ZEPHYRUM; k < l->occupatorum; k++)
    {
        constans ApparatusOccupatum* o = &l->occupata[k];

        si (   o->paries == paries && t + semi > o->t0 && t - semi
            < o->t1 && supra < o->altitudo)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
apparatus_addere (
          ApparatusPositiones* p,
    constans ApparatusPositio* e)
{
    si (!p || !e || p->numerus >= p->capacitas)
    {
        redde FALSUM;
    }
    p->res[p->numerus++] = *e;
    redde VERUM;
}

/* rem in solo ponere si vacat; y ex solo legitur */
interior b32
_ponere (
                Opus* p,
    ApparatusPositio* e)
{
    constans ApparatusLocus* l = p->l;
                        s32  x[II];
                        s32  z[II];
                        s32  h[II];
                        s32  k;

    _axem_legere(e, x, z);
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 q_x = k == II ? e->x : x[k];
        s32 q_z = k == II ? e->z : z[k];

        si (   l->spatium(l->datum, q_x, q_z) < e->radius
            || apparatus_obstat(p->p, q_x, q_z) < e->radius + IV)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 s = k ? -e->semi : e->semi;

        h[k] = l->solum(l->datum, e->x + e->d_z * s / DIRECTIO, e->z
            - e->d_x
            * s / DIRECTIO);
    }
    e->y = _minor(l->solum(l->datum, e->x, e->z), _minor(h[ZEPHYRUM],
        h[I]) + V);
    si (_absolutum(h[ZEPHYRUM] - h[I]) > PRONITAS || !_cedit(l, e))
    {
        redde FALSUM;
    }
    redde apparatus_addere(p->p, e);
}


/* ==================================================
 * Sol et prospectus
 * ================================================== */

/* altitudo radii a puncto ad parietem w; FALSUM si non secat */
interior b32
_radium_secare (
    constans ApparatusParies* w,
                         s32  x,
                         s32  z,
                         s32  s_x,
                         s32  s_z,
                         s64* t)
{
    s64 w_x  = w->x[I] - w->x[ZEPHYRUM];
    s64 w_z  = w->z[I] - w->z[ZEPHYRUM];
    s64 a_x  = w->x[ZEPHYRUM] - x;
    s64 a_z  = w->z[ZEPHYRUM] - z;
    s64 n    = (s64)s_x * w_z - (s64)s_z * w_x;
    s64 u    = a_x * s_z - a_z * s_x;

    si (n == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (n < ZEPHYRUM)
    {
        n    = -n;
        u    = -u;
        a_x  = -a_x;
        a_z  = -a_z;
    }
    si (u < ZEPHYRUM || u > n)
    {
        redde FALSUM;
    }
    /* longitudo radii per DIRECTIO partes directionis */
    *t = (a_x * w_z - a_z * w_x) * DIRECTIO / n;
    redde *t > V;
}

s32
apparatus_sol (
    constans ApparatusLocus* locus,
                        s32  x,
                        s32  y,
                        s32  z,
                        s32  d_x,
                        s32  d_z,
                        s32* horae)
{
    s32 summa = ZEPHYRUM;
    s32 k;
    s32 i;

    per (k = ZEPHYRUM; locus && k < APPARATUS_SOLES; k++)
    {
        constans s32* s  = locus->soles[k];
        s32 vis          = (d_x * s[ZEPHYRUM] + d_z * s[II]) / DIRECTIO;

        per (i = ZEPHYRUM; vis > ZEPHYRUM && i < locus->parietum; i++)
        {
            constans ApparatusParies* w = &locus->parietes[i];
                                 s64  t;

            si (   _radium_secare(w, x + d_x * IV / DIRECTIO, z
                + d_z * IV / DIRECTIO,
                       s[ZEPHYRUM], s[II], &t)
                && w->summum > y + (s32)(t * s[I] / DIRECTIO))
            {
                vis = ZEPHYRUM;
            }
        }
        vis = _maior(ZEPHYRUM, vis);
        si (horae)
        {
            horae[k] = vis;
        }
        summa += vis;
    }
    redde _minor(DIRECTIO, summa / II);
}

interior b32
_prospicit (
    constans ApparatusLocus* l,
                        s32  x,
                        s32  y,
                        s32  z,
                        s32  d_x,
                        s32  d_z)
{
    s32 i;

    per (i = ZEPHYRUM; i < l->parietum; i++)
    {
        s64 t;

        si (   _radium_secare(&l->parietes[i], x, z, d_x, d_z, &t)
            && t < PROSPECTUS && l->parietes[i].summum > y + II * U)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Regulae
 * ================================================== */

interior s32
_in_pariete (
    constans ApparatusParies* w,
                         s32  x,
                         s32  z)
{
    redde _longitudo(x - w->x[ZEPHYRUM], z - w->z[ZEPHYRUM]);
}

/* positio ad parietem: t a puncto 0, y dato; FALSUM ultra fines */
interior b32
_ad_parietem (
      constans ApparatusLocus* l,
                          s32  paries,
                          s32  t,
             ApparatusPositio* e)
{
    constans ApparatusParies* w     = &l->parietes[paries];
                         s32  d_x    = w->x[I]
                             - w->x[ZEPHYRUM];
                         s32 d_z    = w->z[I]
                             - w->z[ZEPHYRUM];
                         s32 longa  = _maior(I,
                             _longitudo(d_x, d_z));
                         s32 ante   = e->radius
                             + PARIETI_PROPE;

    si (   t < e->semi + IV || t > longa - e->semi - IV)
    {
        redde FALSUM;
    }
    e->d_x = w->d_x;
    e->d_z = w->d_z;
    e->x      = w->x[ZEPHYRUM] + (s32)((s64)d_x * t / longa) + w->d_x
        * ante / DIRECTIO;
    e->z      = w->z[ZEPHYRUM] + (s32)((s64)d_z * t / longa) + w->d_z
        * ante / DIRECTIO;
    e->sicca  = w->subgrunda >= II * e->radius;
    redde VERUM;
}

/* lux et prospectus positionis */
interior vacuum
_lucem_legere (
    constans ApparatusLocus* l,
           ApparatusPositio* e)
{
    s32 horae[APPARATUS_SOLES];

    e->sol             = apparatus_sol(l, e->x, e->y + U, e->z, e->d_x,
        e->d_z, horae);
    e->umbra_serotina  = horae[APPARATUS_SOLES - I] == ZEPHYRUM;
    e->prospectus      = _prospicit(l, e->x, e->y, e->z, e->d_x,
        e->d_z);
}

interior vacuum
_positionem_parare (
    ApparatusPositio* e,
                 i32  usus,
                 s32  semi,
                 s32  radius,
                 s32  altitudo,
                 i32  causa,
                 s32  causa_index,
                 i32  semen)
{
    memset(e, ZEPHYRUM, magnitudo(*e));
    e->usus         = usus;
    e->semi         = semi;
    e->radius       = radius;
    e->altitudo     = altitudo;
    e->causa        = causa;
    e->causa_index  = causa_index;
    e->semen        = semen;
}

/* rem iuxta ianuam: latus primum 'latus', deinde alterum */
interior b32
_iuxta_ianuam (
                Opus* p,
                 s32  ianua,
    ApparatusPositio* e,
                 s32  latus,
                 s32  intervallum)
{
    constans ApparatusApertura* a = &p->l->aperturae[ianua];
    s32 t = _in_pariete(&p->l->parietes[a->paries], a->x, a->z);
    s32 k;
    s32 passus;

    per (k = ZEPHYRUM; k < II; k++)
    {
        per (passus = ZEPHYRUM; passus < IV; passus++)
        {
            s32 q = t + latus * (a->latitudo / II + intervallum
                + e->semi + passus * U / II);

            si (   _ad_parietem(p->l, a->paries, q, e)
                && !_occupatum(p->l, a->paries, q, e->semi, ZEPHYRUM)
                && _ponere(p, e))
            {
                _lucem_legere(p->l, &p->p->res[p->p->numerus - I]);
                redde VERUM;
            }
        }
        latus = -latus;
    }
    redde FALSUM;
}

interior vacuum
_ianuam_ornare (
    Opus* p,
     s32  k)
{
       constans ApparatusLocus* l = p->l;
    constans ApparatusApertura* a = &l->aperturae[k];
      constans ApparatusParies* w = &l->parietes[a->paries];
       constans ApparatusDomus* domus;
              ApparatusPositio  e;
                           i32  semen;
                           s32  latus;
                           s32  sol;
                           s32  horae[APPARATUS_SOLES];
                           s32  ollae;
                           s32  i;

    si (w->domus < ZEPHYRUM || !l->domus[w->domus].habitata)
    {
        redde;
    }
    domus = &l->domus[w->domus];
    semen = fixus_dispersio(domus->semen, (i32)k, RIVUS);
    latus = _sors(semen, ZEPHYRUM, II) ? I : -I;
    sol    = apparatus_sol(l, a->x, a->y + U, a->z, w->d_x, w->d_z,
        horae);
    /* ollae ad ianuam ipsam: planta solem petit, limen umbrosum raro
     * unam habet */
    ollae = sol >= SOL_APRICUS ? _sors(semen, I, IV) : _sors(semen, I,
        C) < XIV ? I : ZEPHYRUM;
    per (i = ZEPHYRUM; i < ollae; i++)
    {
        _positionem_parare(&e, APPARATUS_OLLA, XVII - _sors(semen, X
            + (i32)i, VI), ZEPHYRUM, U + U / II, APPARATUS_CAUSA_IANUA,
            k, semen + (i32)i * XXXI);
        e.radius = e.semi;
        (vacuum)_iuxta_ianuam(p, k, &e, i & I ? -latus : latus, VIII);
    }
    /* ligna: focus ea petit; sub subgrunda sicca manent */
    si (   domus->caminus && _sors(semen, II, C) < (w->subgrunda
        > ZEPHYRUM ? LX : XV))
    {
        _positionem_parare(&e, APPARATUS_LIGNA, L, XVI, LXXV,
            APPARATUS_CAUSA_IANUA, k, semen + 7u);
        (vacuum)_iuxta_ianuam(p, k, &e, -latus, XIV);
    }
    /* sedes: vespere umbra, aut prospectus quolibet sole */
    si (   (horae[APPARATUS_SOLES - I] == ZEPHYRUM
               || _prospicit(l, a->x, a->y, a->z, w->d_x, w->d_z))
        && _sors(semen, III, C) < XXXVIII)
    {
        _positionem_parare(&e, APPARATUS_SEDES, LVI, XVI, XXXII,
            APPARATUS_CAUSA_IANUA, k, semen + XI);
        (vacuum)_iuxta_ianuam(p, k, &e, latus, XVI);
    }
}

/* funis a labro fenestrae trans viam ad parietem adversum */
interior b32
_funem_tendere (
    Opus* p,
     s32  k,
     i32  semen)
{
     constans ApparatusLocus* l    = p->l;
    constans ApparatusApertura* a  = &l->aperturae[k];
     constans ApparatusParies* w   = &l->parietes[a->paries];
    ApparatusPositio e;
    s32 solum = l->solum(l->datum, a->x + w->d_x * U / DIRECTIO, a->z
        + w->d_z
        * U / DIRECTIO);
    s32 y       = a->y - U / IV;
    s64 minima  = V * U;
    s32 i;

    /* sub funi lintea duas fere unitates pendent, et homo transit */
    si (y < solum + IX * U / II || y > solum + XI * U)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < l->parietum; i++)
    {
        constans ApparatusParies* v = &l->parietes[i];
                             s64  t;

        si (   i        != a->paries && v->domus >= ZEPHYRUM
            && v->domus != w->domus
            && v->d_x * w->d_x + v->d_z * w->d_z < ZEPHYRUM
            && _radium_secare(v, a->x, a->z, w->d_x, w->d_z, &t)
            && t < minima && t > II * U && v->summum > y + U / II)
        {
            minima = t;
        }
    }
    si (minima >= V * U)
    {
        redde FALSUM;
    }
    _positionem_parare(&e, APPARATUS_LINTEA, U * III / II, ZEPHYRUM,
        _minor(III * U / II, y - solum - U * XVI / V),
        APPARATUS_CAUSA_FENESTRA, k, semen);
    e.x        = a->x;
    e.y        = y;
    e.z        = a->z;
    e.d_x      = w->d_x;
    e.d_z      = w->d_z;
    e.finis_x  = a->x + (s32)(w->d_x * minima / DIRECTIO);
    e.finis_y  = y + _sors(semen, V, U / IV);
    e.finis_z  = a->z + (s32)(w->d_z * minima / DIRECTIO);
    /* sol in media via, quoquo versus lintea spectent */
    e.sol      = _maior(apparatus_sol(l, (e.x + e.finis_x) / II, y,
        (e.z + e.finis_z) / II, w->d_x, w->d_z, NIHIL),
        apparatus_sol(l, (e.x + e.finis_x) / II, y, (e.z + e.finis_z)
            / II, -w->d_x, -w->d_z, NIHIL));
    si (e.sol < SOL_APRICUS / II)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < p->p->numerus; i++)
    {
        constans ApparatusPositio* q = &p->p->res[i];

        si (   q->usus == APPARATUS_LINTEA
            && _absolutum(q->y - y) < V * U
            && _longitudo(q->x + q->finis_x - e.x - e.finis_x, q->z
                   + q->finis_z - e.z - e.finis_z) < IX * U)
        {
            redde FALSUM;
        }
    }
    redde apparatus_addere(p->p, &e);
}

interior vacuum
_fenestram_ornare (
    Opus* p,
     s32  k)
{
       constans ApparatusLocus* l = p->l;
    constans ApparatusApertura* a = &l->aperturae[k];
      constans ApparatusParies* w = &l->parietes[a->paries];
              ApparatusPositio  e;
                           i32  semen;
                           s32  sol;

    si (w->domus < ZEPHYRUM || !l->domus[w->domus].habitata)
    {
        redde;
    }
    semen = fixus_dispersio(l->domus[w->domus].semen, (i32)k, RIVUS);
    si (   _sors(semen, ZEPHYRUM, C) < XXXV
        && _funem_tendere(p, k, semen))
    {
        redde;
    }
    sol = apparatus_sol(l, a->x, a->y + U / II, a->z, w->d_x, w->d_z,
        NIHIL);
    /* flores: domus quae colit in pluribus fenestris colit */
    si (   sol < SOL_APRICUS
        || _sors(l->domus[w->domus].semen, 77u, C) > XLV
        || _sors(semen, I, C) > LXX)
    {
        redde;
    }
    _positionem_parare(&e, APPARATUS_LABRUM, a->latitudo / II, XI, U
        / II, APPARATUS_CAUSA_FENESTRA, k, semen);
    si (_ad_parietem(l, a->paries, _in_pariete(w, a->x, a->z), &e))
    {
        e.y    = a->y;
        e.sol  = sol;
        (vacuum)apparatus_addere(p->p, &e);
    }
}

/* an rectangulum parietis aperturis vacet; *summum ad fenestram imam
 * supra id minuitur */
interior b32
_paries_vacat (
    constans ApparatusLocus* l,
                        s32  paries,
                        s32  t,
                        s32  semi,
                        s32  imum,
                        s32* summum)
{
    s32 k;

    per (k = ZEPHYRUM; k < l->aperturarum; k++)
    {
        constans ApparatusApertura* a = &l->aperturae[k];
                               s32  q;

        si (a->paries != paries)
        {
            perge;
        }
        q = _in_pariete(&l->parietes[paries], a->x, a->z);
        si (_absolutum(q - t) > semi + a->latitudo / II + VIII)
        {
            perge;
        }
        si (a->y <= imum && a->y + a->altitudo > imum)
        {
            redde FALSUM;
        }
        si (a->y > imum)
        {
            *summum = _minor(*summum, a->y - VIII);
        }
    }
    redde VERUM;
}

interior vacuum
_parietem_ornare (
    Opus* p,
     s32  k)
{
    constans ApparatusLocus* l   = p->l;
    constans ApparatusParies* w  = &l->parietes[k];
    ApparatusPositio e;
    s32 longa = _longitudo(w->x[I] - w->x[ZEPHYRUM], w->z[I]
        - w->z[ZEPHYRUM]);
    i32 semen;
    s32 i;

    si (w->domus < ZEPHYRUM || longa < III * U)
    {
        redde;
    }
    semen = fixus_dispersio(l->domus[w->domus].semen, (i32)k, RIVUS
        + I);
    /* hedera umbram et humorem amat: pes parietis umbrosi */
    per (i = ZEPHYRUM; i < VI && _sors(semen, I, C) < XXXIV; i++)
    {
        s32 t = longa * (I + _sors(semen, X + (i32)i, XVIII)) / XX;
        s32 summum = w->summum - U / II;

        _positionem_parare(&e, APPARATUS_HEDERA, LV, X, ZEPHYRUM,
            APPARATUS_CAUSA_PARIES, k, semen + (i32)i);
        si (   !_ad_parietem(l, k, t, &e)
            || _occupatum(l, k, t, e.semi, ZEPHYRUM))
        {
            perge;
        }
        e.y = l->solum(l->datum, e.x, e.z);
        _lucem_legere(l, &e);
        si (   e.sol > SOL_UMBROSUS
            || l->spatium(l->datum, e.x + w->d_x * XVI / DIRECTIO, e.z
                + w->d_z
                   * XVI / DIRECTIO) < XVI
            || apparatus_obstat(p->p, e.x, e.z) < e.semi
            || !_paries_vacat(l, k, t, e.semi, e.y, &summum))
        {
            perge;
        }
        e.altitudo = _minor(summum - e.y, II * U + _sors(semen, III, VI
            * U));
        si (e.altitudo >= II * U)
        {
            (vacuum)apparatus_addere(p->p, &e);
            frange;
        }
    }
    /* capparis in iunctura parietis calidi, alte */
    per (i = ZEPHYRUM; i < III && _sors(semen, II, C) < XXX; i++)
    {
        s32 t       = longa * (II + _sors(semen, XL + (i32)i, XVI))
            / XX;
        s32 imum    = w->y[ZEPHYRUM] + III * U + _sors(semen, L
            + (i32)i, V * U);
        s32 summum  = w->summum - U;

        _positionem_parare(&e, APPARATUS_CAPPARIS, XXIV, IX, U,
            APPARATUS_CAUSA_PARIES, k, semen + 60u + (i32)i);
        si (   !_ad_parietem(l, k, t, &e)
            || _occupatum(l, k, t, e.semi, imum - w->y[ZEPHYRUM])
            || !_paries_vacat(l, k, t, e.semi, imum, &summum)
            || summum < imum + U
            /* infra solum paries non patet */
            || l->solum(l->datum, e.x, e.z) > imum - II * U)
        {
            perge;
        }
        e.y    = imum;
        e.sol  = apparatus_sol(l, e.x, e.y, e.z, e.d_x, e.d_z, NIHIL);
        si (e.sol > SOL_APRICUS * III / II)
        {
            (vacuum)apparatus_addere(p->p, &e);
        }
    }
}

/* circum arborem solum fere planum: in labro rupis arbor penderet */
#define ARBORIS_AMBITUS  (III * U)
#define ARBORIS_CASUS    (V * U / II)

interior b32
_solum_circa_planum (
    constans ApparatusLocus* l,
                        s32  x,
                        s32  z)
{
    hic_manens constans s32 AXES[VIII][II] = {
        { I, ZEPHYRUM }, { -I, ZEPHYRUM }, { ZEPHYRUM, I },
        { ZEPHYRUM, -I }, { I, I }, { I, -I }, { -I, I }, { -I, -I }
    };
    s32 y = l->solum(l->datum, x, z);
    s32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        si (_absolutum(l->solum(l->datum, x + AXES[k][ZEPHYRUM]
                * ARBORIS_AMBITUS, z + AXES[k][I] * ARBORIS_AMBITUS)
                    - y)
            > ARBORIS_CASUS)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_arbores_ponere (
    Opus* p)
{
    constans ApparatusLocus* l      = p->l;
                        s32  via    = IV * U;
                        s32  latus  = I;
                        s32  k;

    per (k = ZEPHYRUM; k < l->viarum; k++)
    {
        constans ApparatusVia* v    = &l->viae[k];
                          s32  d_x  = v->b_x - v->a_x;
                          s32  d_z  = v->b_z - v->a_z;
                          s32  longa  = _maior(I,
                              _longitudo(d_x, d_z));
             ApparatusPositio e;
                          i32 semen;
                          s32 ante;

        si (!v->rustica)
        {
            perge;
        }
        via += longa;
        si (via < VII * U)
        {
            perge;
        }
        semen = fixus_dispersio(l->semen, (i32)k, RIVUS + II);
        _positionem_parare(&e, APPARATUS_ARBOR, XXVIII, XXVIII, VI * U
            + _sors(semen, I, V * U), APPARATUS_CAUSA_VIA, k, semen);
        ante   = v->semi + II * U;
        e.d_x  = -d_z * latus * DIRECTIO / longa;
        e.d_z  = d_x * latus * DIRECTIO / longa;
        e.x    = (v->a_x + v->b_x) / II + e.d_x * ante / DIRECTIO;
        e.z    = (v->a_z + v->b_z) / II + e.d_z * ante / DIRECTIO;
        e.sol  = DIRECTIO;
        si (   l->spatium(l->datum, e.x, e.z) > II * U
            && _solum_circa_planum(l, e.x, e.z) && _ponere(p, &e))
        {
            via    = ZEPHYRUM;
            latus  = -latus;
        }
    }
}

ApparatusPositiones*
apparatus_struere (
                    Piscina* piscina,
    constans ApparatusLocus* locus)
{
    Opus p;
     s32 k;

    si (!piscina || !locus || !locus->solum || !locus->spatium)
    {
        redde NIHIL;
    }
    p.l  = locus;
    p.p  = (ApparatusPositiones*)piscina_conari_allocare(piscina,
        magnitudo(*p.p));
    si (!p.p)
    {
        redde NIHIL;
    }
    p.p->numerus    = ZEPHYRUM;
    p.p->capacitas  = RERUM_MAXIMUM;
    p.p->res        = (ApparatusPositio*)piscina_conari_allocare(
        piscina, RERUM_MAXIMUM * magnitudo(ApparatusPositio));
    si (!p.p->res)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < locus->aperturarum; k++)
    {
        si (locus->aperturae[k].genus == APPARATUS_IANUA)
        {
            _ianuam_ornare(&p, k);
        }
    }
    per (k = ZEPHYRUM; k < locus->aperturarum; k++)
    {
        si (locus->aperturae[k].genus == APPARATUS_FENESTRA)
        {
            _fenestram_ornare(&p, k);
        }
    }
    per (k = ZEPHYRUM; k < locus->parietum; k++)
    {
        _parietem_ornare(&p, k);
    }
    _arbores_ponere(&p);
    redde p.p;
}

s32
apparatus_iudicare (
         constans ApparatusLocus* locus,
    constans ApparatusPositiones* p)
{
    s32 vitia = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; locus && p && k < p->numerus; k++)
    {
        vitia += _stat(p->res[k].usus) && !_cedit(locus, &p->res[k]);
    }
    redde vitia;
}


/* ==================================================
 * Verba et stilus
 * ================================================== */

constans character*
apparatus_usus_titulus (
    i32 usus)
{
    hic_manens constans character* constans TITULI[APPARATUS_USUUM] = {
        "firewood", "seat", "potted plant", "window flowers",
        "washing line", "ivy", "caper", "tree by the road", "well"
    };

    redde usus < APPARATUS_USUUM ? TITULI[usus] : "other";
}

vacuum
apparatus_causam_scribere (
    constans ApparatusPositio* e,
                    character* linea)
{
    hic_manens constans character* constans CAUSAE[V] = {
        "door", "window", "wall", "road", "square"
    };
    constans character* cur = "";

    si (!e || !linea)
    {
        redde;
    }
    commutatio (e->usus)
    {
        casus APPARATUS_LIGNA:
            cur =
                e->sicca ? ", house has a chimney, dry under the eaves"
                : ", house has a chimney";
            frange;
        casus APPARATUS_SEDES:
            cur = e->umbra_serotina ? e->prospectus
                ? ", shade in the afternoon and a view"
                : ", shade in the afternoon" : ", a view";
            frange;
        casus APPARATUS_OLLA:
            cur = e->sol >= SOL_APRICUS ? ", sunny doorstep"
                : ", shady doorstep, somebody tries anyway";
            frange;
        casus APPARATUS_LABRUM:
            cur = ", sunny sill";
            frange;
        casus APPARATUS_LINTEA:
            cur = ", sunny gap across the lane";
            frange;
        casus APPARATUS_HEDERA:
            cur = ", foot of a shady wall";
            frange;
        casus APPARATUS_CAPPARIS:
            cur = ", joint of a sunny wall";
            frange;
        casus APPARATUS_ARBOR:
            cur = ", open ground beside it";
            frange;
        ordinarius:
            frange;
    }
    sprintf(linea, "%s at (%.1f, %.1f, %.1f): %s %d%s; sun %d/1024",
        apparatus_usus_titulus(e->usus), (f64)e->x / (f64)U, (f64)e->y
        / (f64)U, (f64)e->z / (f64)U, CAUSAE[e->causa < V ? e->causa
        : IV], (integer)e->causa_index, cur, (integer)e->sol);
}

s32
apparatus_pingere (
            constans ApparatusStilus* stilus,
           constans ApparatusPositio* e,
                                 s32  numerus,
                      StatuaStructor* pictura,
                      StatuaStructor* gressus)
{
    s32 responsa = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; stilus && e && pictura && k < numerus; k++)
    {
        si (   e[k].usus < APPARATUS_USUUM
            && stilus->responsa[e[k].usus]
            && stilus->responsa[e[k].usus](stilus->datum, &e[k],
                   pictura, gressus))
        {
            responsa++;
        }
    }
    redde responsa;
}
