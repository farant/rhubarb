/* curriculum.c - via cursuum ut linea cum latitudine; caput
 * include/curriculum.h
 */

#include "curriculum.h"
#include "mathematica.h"

#include <math.h>
#include <string.h>

#define EXEMPLA_MAXIMA  4096u
#define SUBTILIA        XXXII         /* inter puncta, ad metiendum */
#define VICINIA         XII           /* exempla utrimque quaesita */
#define SUPRA_PEDEM     1.5f          /* terra tam alta adhuc tenet */
#define MURI_PROFUNDUM  2.5f          /* infra viam murus desinit */

interior f32
_radix (
    f32 x)
{
    redde x > 0.0f ? (f32)sqrt((f64)x) : 0.0f;
}

interior f32
_abs (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

interior f32
_inter (
    f32 x,
    f32 minimum,
    f32 maximum)
{
    redde x < minimum ? minimum : x > maximum ? maximum : x;
}

interior f32
_lineam_flectere (
    f32 a,
    f32 b,
    f32 c,
    f32 d,
    f32 t)
{
    redde 0.5f * (2.0f * b + (c - a) * t
        + (2.0f * a - 5.0f * b + 4.0f * c - d) * t * t
        + (3.0f * b - a - 3.0f * c + d) * t * t * t);
}

/* punctum lineae in spatio @k ad @t; y levius ne supra puncta saliat */
interior vacuum
_in_linea (
    constans CurriculiPunctum* p,
                          i32  numerus,
                          i32  k,
                          f32  t,
           StereometriaVector* q)
{
    constans CurriculiPunctum* a = &p[(k + numerus - I) % numerus];
    constans CurriculiPunctum* b = &p[k % numerus];
    constans CurriculiPunctum* c = &p[(k + I) % numerus];
    constans CurriculiPunctum* d = &p[(k + II) % numerus];
                          f32  u = t * t * (3.0f - 2.0f * t);

    q->x = _lineam_flectere(a->x, b->x, c->x, d->x, t);
    q->z = _lineam_flectere(a->z, b->z, c->z, d->z, t);
    q->y = b->y + (c->y - b->y) * u;
}

/* y per unitatem; ad labrum ab una parte sola */
interior vacuum
_clivos_ponere (
    Curriculum* c)
{
                           i32  n = c->numerus;
    constans CurriculiExemplum* a;
    constans CurriculiExemplum* b;
                           f32  d;
                           i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        a = &c->exempla[(k + n - I) % n];
        b = &c->exempla[(k + I) % n];
        d = 2.0f * c->gradus;
        si (c->exempla[k].labrum)
        {
            b = &c->exempla[k];
            d = c->gradus;
        }
        alioquin si (a->labrum)
        {
            a = &c->exempla[k];
            d = c->gradus;
        }
        c->exempla[k].clivus = (b->y - a->y) / d;
    }
}

b32
curriculum_struere (
                   Curriculum* c,
    constans CurriculiPunctum* puncta,
                          i32  numerus,
                      Piscina* piscina)
{
            StereometriaVector  q;
            StereometriaVector  prius;
             CurriculiExemplum* e;
             CurriculiExemplum* sequens;
             CurriculiExemplum* exempla;
             CurriculiExemplum* praecedens;
     constans CurriculiPunctum* p;
     constans CurriculiPunctum* proximum;
                           f32  longitudo  = 0.0f;
                           f32  iter       = 0.0f;
                           f32  pars;
                           f32  d;
                           f32  t;
                           f32  u;
                           i32  k;
                           i32  n;
                           i32  exemplum   = ZEPHYRUM;
                           i32  capacitas;

    exempla    = c->exempla;
    capacitas  = c->capacitas;
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->exempla    = exempla;
    c->capacitas  = capacitas;
    si (numerus < IV)
    {
        redde FALSUM;
    }
    _in_linea(puncta, numerus, ZEPHYRUM, 0.0f, &prius);
    per (k = I; k <= numerus * SUBTILIA; k++)
    {
        _in_linea(puncta, numerus, (k - I) / SUBTILIA,
            (f32)((k - I) % SUBTILIA + I) / (f32)SUBTILIA, &q);
        longitudo += _radix((q.x - prius.x) * (q.x - prius.x)
            + (q.z - prius.z) * (q.z - prius.z));
        prius = q;
    }
    n = (i32)(longitudo + 0.5f);
    si (n < XVI || n > EXEMPLA_MAXIMA)
    {
        redde FALSUM;
    }
    si (n > c->capacitas)
    {
        /* paulo plus, ne via proxima paulo longior iterum poscat */
        c->capacitas  = n + n / IV;
        c->exempla    = (CurriculiExemplum*)piscina_allocare_ordinatum(
            piscina, magnitudo(*c->exempla) * c->capacitas, VIII);
        si (!c->exempla)
        {
            c->capacitas = ZEPHYRUM;
            redde FALSUM;
        }
    }
    memset(c->exempla, ZEPHYRUM, magnitudo(*c->exempla) * n);
    c->numerus    = n;
    c->longitudo  = longitudo;
    c->gradus     = longitudo / (f32)n;

    _in_linea(puncta, numerus, ZEPHYRUM, 0.0f, &prius);
    per (k = I; k <= numerus * SUBTILIA; k++)
    {
        _in_linea(puncta, numerus, (k - I) / SUBTILIA,
            (f32)((k - I) % SUBTILIA + I) / (f32)SUBTILIA, &q);
        d = _radix((q.x - prius.x) * (q.x - prius.x)
            + (q.z - prius.z) * (q.z - prius.z));
        dum (   exemplum < n
             && (f32)exemplum * c->gradus <= iter + d)
        {
            pars = d > 0.0f ? ((f32)exemplum * c->gradus - iter) / d
                : 0.0f;
            e = &c->exempla[exemplum];
            p = &puncta[(k - I) / SUBTILIA];
            proximum = &puncta[((k - I) / SUBTILIA + I) % numerus];
            t = ((f32)((k - I) % SUBTILIA) + pars) / (f32)SUBTILIA;
            u = t * t * (3.0f - 2.0f * t);
            e->x = prius.x + (q.x - prius.x) * pars;
            e->y = prius.y + (q.y - prius.y) * pars;
            e->z = prius.z + (q.z - prius.z) * pars;
            e->dimidium     = p->dimidium
                + (proximum->dimidium - p->dimidium) * u;
            e->limbus       = p->limbus
                + (proximum->limbus - p->limbus) * u;
            e->transversum  = p->transversum
                + (proximum->transversum - p->transversum) * u;
            e->sinistra  = p->sinistra;
            e->dextra    = p->dextra;
            e->hiatus    = p->hiatus;
            e->punctum   = (k - I) / SUBTILIA;
            exemplum++;
        }
        iter   += d;
        prius  = q;
    }
    dum (exemplum < n)
    {
        /* rotundatio in fine */
        c->exempla[exemplum] = c->exempla[exemplum - I];
        exemplum++;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        e           = &c->exempla[k];
        sequens     = &c->exempla[(k + I) % n];
        praecedens  = &c->exempla[(k + n - I) % n];
        e->ante_x   = sequens->x - praecedens->x;
        e->ante_z   = sequens->z - praecedens->z;
        d           = _radix(e->ante_x * e->ante_x
            + e->ante_z * e->ante_z);
        si (d < 0.0001f)
        {
            redde FALSUM;
        }
        e->ante_x /= d;
        e->ante_z /= d;
    }
    _clivos_ponere(c);
    per (k = ZEPHYRUM; k < n; k++)
    {
        e           = &c->exempla[k];
        sequens     = &c->exempla[(k + II) % n];
        praecedens  = &c->exempla[(k + n - II) % n];
        /* sinus anguli inter directiones; dextra (-z, x) */
        e->curvatura = (sequens->ante_x * -praecedens->ante_z
            + sequens->ante_z * praecedens->ante_x)
            / (4.0f * c->gradus);
    }
    redde VERUM;
}

b32
curriculum_laminam_addere (
       Curriculum* c,
              f32  s,
              f32  latus,
              f32  longitudo,
              f32  dimidium,
    VehiculiSolum  solum)
{
    CurriculiLamina* l;

    si (c->laminarum >= CURRICULI_LAMINAE)
    {
        redde FALSUM;
    }
    l             = &c->laminae[c->laminarum];
    l->s          = curriculi_circulus(c, s);
    l->latus      = latus;
    l->longitudo  = longitudo;
    l->dimidium   = dimidium;
    l->solum      = solum;
    c->laminarum++;
    redde VERUM;
}

vacuum
curriculum_salientem_ponere (
    Curriculum* c,
           f32  s,
           f32  ascensus,
           f32  altitudo,
           f32  hiatus)
{
    CurriculiExemplum* e;
                  i32  labrum = (i32)(curriculi_circulus(c, s)
                      / c->gradus)
                      % c->numerus;
                  i32 a = (i32)(ascensus / c->gradus);
                  i32 h = (i32)(hiatus / c->gradus);
                  i32 k;
                  f32 t;

    per (k = ZEPHYRUM; k <= a && k < c->numerus; k++)
    {
        e = &c->exempla[(labrum + c->numerus - a + k) % c->numerus];
        t = (f32)k / (f32)(a > ZEPHYRUM ? a : I);
        /* initio levis, in fine rectus: labrum ipsum clivum plenum
         * habet */
        e->y  += altitudo * t * t * (1.5f - 0.5f * t);
    }
    c->exempla[labrum].labrum = VERUM;
    per (k = I; k <= h; k++)
    {
        c->exempla[(labrum + k) % c->numerus].hiatus = VERUM;
    }
    _clivos_ponere(c);
}

f32
curriculi_circulus (
    constans Curriculum* c,
                    f32  s)
{
    dum (s >= c->longitudo)
    {
        s -= c->longitudo;
    }
    dum (s < 0.0f)
    {
        s += c->longitudo;
    }
    redde s;
}

interior vacuum
_locum_miscere (
           constans Curriculum* c,
                           i32  k,
                           f32  t,
                CurriculiLocus* l,
            StereometriaVector* medium)
{
    constans CurriculiExemplum* a = &c->exempla[k];
    constans CurriculiExemplum* b = &c->exempla[(k + I) % c->numerus];
                           f32  d;

    l->index   = (s32)k;
    l->s       = curriculi_circulus(c, ((f32)k + t) * c->gradus);
    l->ante_x  = a->ante_x + (b->ante_x - a->ante_x) * t;
    l->ante_z  = a->ante_z + (b->ante_z - a->ante_z) * t;
    d               = _radix(l->ante_x * l->ante_x
        + l->ante_z * l->ante_z);
    l->ante_x    /= d;
    l->ante_z    /= d;
    l->dextra_x  = -l->ante_z;
    l->dextra_z  = l->ante_x;
    l->clivus       = a->labrum ? a->clivus
        : a->clivus + (b->clivus - a->clivus) * t;
    l->transversum  = a->transversum
        + (b->transversum - a->transversum) * t;
    l->dimidium  = a->dimidium + (b->dimidium - a->dimidium) * t;
    l->limbus    = a->limbus + (b->limbus - a->limbus) * t;
    medium->x    = a->x + (b->x - a->x) * t;
    medium->y    = a->labrum ? a->y : a->y + (b->y - a->y) * t;
    medium->z    = a->z + (b->z - a->z) * t;
}

vacuum
curriculum_ad (
    constans Curriculum* c,
                    f32  s,
                    f32  latus,
         CurriculiLocus* locus,
     StereometriaVector* punctum)
{
        CurriculiLocus l;
    StereometriaVector medium;
                   f32 t;
                   i32 k;

    t = curriculi_circulus(c, s) / c->gradus;
    k = (i32)t;
    k = k < c->numerus ? k : c->numerus - I;
    _locum_miscere(c, k, _inter(t - (f32)k, 0.0f, 1.0f), &l, &medium);
    l.latus     = latus;
    l.altitudo  = medium.y + latus * l.transversum;
    si (punctum)
    {
        punctum->x = medium.x + l.dextra_x * latus;
        punctum->y = l.altitudo;
        punctum->z = medium.z + l.dextra_z * latus;
    }
    si (locus)
    {
        *locus = l;
    }
}

interior f32
_distantia (
    constans CurriculiExemplum* e,
                           f32  x,
                           f32  y,
                           f32  z)
{
    f32 dy = y - e->y;

    /* via superior aut inferior in ponte aliena est */
    redde (x - e->x) * (x - e->x) + (z - e->z) * (z - e->z)
        + dy * dy * 4.0f;
}

vacuum
curriculum_quaerere (
    constans Curriculum* c,
                    f32  x,
                    f32  y,
                    f32  z,
                    s32* vestigium,
         CurriculiLocus* locus)
{
    constans CurriculiExemplum* a;
    constans CurriculiExemplum* b;
            StereometriaVector  medium;
                           f32  d;
                           f32  proxima  = 0.0f;
                           f32  t;
                           f32  longum;
                           i32  k;
                           i32  i;
                           i32  initium  = ZEPHYRUM;
                           i32  quot     = c->numerus;
                           i32  optimum  = ZEPHYRUM;

    si (*vestigium >= ZEPHYRUM)
    {
        initium  = (i32)*vestigium + c->numerus - VICINIA;
        quot     = II * VICINIA + I;
    }
    per (i = ZEPHYRUM; i < quot; i++)
    {
        k = (initium + i) % c->numerus;
        d = _distantia(&c->exempla[k], x, y, z);
        si (i == ZEPHYRUM || d < proxima)
        {
            proxima = d;
            optimum = k;
        }
    }
    *vestigium = (s32)optimum;
    /* in segmentum ante aut post exemplum */
    a = &c->exempla[optimum];
    t = (x - a->x) * a->ante_x + (z - a->z) * a->ante_z;
    si (t < 0.0f)
    {
        optimum = (optimum + c->numerus - I) % c->numerus;
    }
    a = &c->exempla[optimum];
    b = &c->exempla[(optimum + I) % c->numerus];
    longum  = (b->x - a->x) * (b->x - a->x)
        + (b->z - a->z) * (b->z - a->z);
    t       = longum > 0.0f ? ((x - a->x) * (b->x - a->x)
        + (z - a->z) * (b->z - a->z)) / longum : 0.0f;
    _locum_miscere(c, optimum, _inter(t, 0.0f, 1.0f), locus, &medium);
    locus->latus     = (x - medium.x) * locus->dextra_x
        + (z - medium.z) * locus->dextra_z;
    locus->altitudo  = medium.y + locus->latus * locus->transversum;
}


/* ==================================================
 * Functiones vehiculi
 * ================================================== */

interior b32
_terra (
     constans vacuum* datum,
                 f32  x,
                 f32  y,
                 f32  z,
                 s32* vestigium,
      VehiculiTactus* tactus)
{
            constans Curriculum* c = (constans Curriculum*)datum;
     constans CurriculiExemplum* e;
       constans CurriculiLamina* l;
                 CurriculiLocus  p;
                            f32  extra;
                            f32  d;
                            i32  k;

    curriculum_quaerere(c, x, y, z, vestigium, &p);
    e      = &c->exempla[p.index];
    extra  = _abs(p.latus) - p.dimidium;
    si (e->hiatus || y < p.altitudo - SUPRA_PEDEM)
    {
        redde FALSUM;
    }
    si (   extra > p.limbus
        && (p.latus > 0.0f ? e->dextra : e->sinistra)
           == CURRICULI_PRAECEPS)
    {
        redde FALSUM;
    }
    tactus->altitudo  = p.altitudo;
    tactus->normalis  = stereometria_normalizare(stereometria_vector(
        -p.ante_x * p.clivus - p.dextra_x * p.transversum, 1.0f,
        -p.ante_z * p.clivus - p.dextra_z * p.transversum));
    tactus->solum = extra > 0.0f ? VEHICULI_SOLUM_MOLLE
        : VEHICULI_SOLUM_VIA;
    per (k = ZEPHYRUM; k < c->laminarum; k++)
    {
        l = &c->laminae[k];
        d = curriculi_circulus(c, p.s - l->s);
        si (d < l->longitudo && _abs(p.latus - l->latus) < l->dimidium)
        {
            tactus->solum = l->solum;
        }
    }
    redde VERUM;
}

interior b32
_murus (
         constans vacuum* datum,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  radius,
                     s32* vestigium,
      StereometriaVector* normalis,
                     f32* profunditas)
{
           constans Curriculum* c = (constans Curriculum*)datum;
    constans CurriculiExemplum* e;
                CurriculiLocus  p;
                           f32  limes;
                           f32  signum;

    curriculum_quaerere(c, x, y, z, vestigium, &p);
    e       = &c->exempla[p.index];
    signum  = p.latus > 0.0f ? 1.0f : -1.0f;
    limes   = p.dimidium + p.limbus - radius;
    si (   (p.latus > 0.0f ? e->dextra : e->sinistra) != CURRICULI_MURUS
        || e->hiatus || _abs(p.latus) <= limes
        || y < p.altitudo - MURI_PROFUNDUM)
    {
        redde FALSUM;
    }
    *normalis     = stereometria_vector(-p.dextra_x * signum, 0.0f,
        -p.dextra_z * signum);
    *profunditas  = _abs(p.latus) - limes;
    redde VERUM;
}

VehiculiCampus
curriculum_campus (
    constans Curriculum* c)
{
    VehiculiCampus campus;

    campus.terra = _terra;
    campus.murus = _murus;
    campus.datum = c;
    redde campus;
}


/* ==================================================
 * Dux
 * ================================================== */

/* curvatura media inter @s et @s + @longum */
interior f32
_curvatura (
    constans Curriculum* c,
                    f32  s,
                    f32  longum)
{
    f32 summa  = 0.0f;
    i32 quot   = (i32)(longum / c->gradus) + I;
    i32 k0     = (i32)(curriculi_circulus(c, s) / c->gradus);
    i32 k;

    per (k = ZEPHYRUM; k < quot; k++)
    {
        summa += c->exempla[(k0 + k) % c->numerus].curvatura;
    }
    redde summa / (f32)quot;
}

VehiculiVoluntas
curriculum_ducere (
          constans Curriculum* c,
           constans Vehiculum* v,
       constans VehiculiMores* mores,
                 CurriculiDux* dux,
                          b32  vitat,
                          f32  vitandum,
                          f32  dt)
{
      VehiculiVoluntas w;
        CurriculiLocus l;
    StereometriaVector finis;
                   f32 celeritas = vehiculi_celeritas(v);
                   f32 prospectus;
                   f32 curva;
                   f32 proxima;
                   f32 latus;
                   f32 liberum;
                   f32 angulus;
                   f32 poscit;
                   s32 vestigium = v->vestigium;

    memset(&w, ZEPHYRUM, magnitudo(w));
    curriculum_quaerere(c, v->locus.x, v->locus.y, v->locus.z,
        &vestigium, &l);
    prospectus  = 5.0f + 0.38f * _abs(celeritas);
    curva       = _curvatura(c, l.s + prospectus * 0.5f, 14.0f);
    proxima     = _curvatura(c, l.s, 6.0f);
    /* introrsus secat, quo peritior eo magis */
    curriculum_ad(c, l.s + prospectus, 0.0f, &l, NIHIL);
    liberum = l.dimidium - mores->radius - 0.4f;
    latus = _inter(curva * 28.0f, -1.0f, 1.0f) * (0.25f + 0.45f
        * dux->peritia) + dux->latus * 0.35f;
    latus *= liberum;
    si (vitat)
    {
        latus = vitandum > 0.0f ? vitandum - 2.6f : vitandum + 2.6f;
    }
    latus = _inter(latus, -liberum, liberum);
    curriculum_ad(c, l.s, latus, NIHIL, &finis);

    angulus = (f32)mathematica_arcus_tangens(
        (f64)(finis.x - v->locus.x), (f64)(finis.z - v->locus.z))
        - v->gyrus;
    dum (angulus > 3.14159265f)
    {
        angulus -= 6.2831853f;
    }
    dum (angulus < -3.14159265f)
    {
        angulus += 6.2831853f;
    }
    w.pedale = 1.0f;
    si (dux->retro > 0.0f)
    {
        dux->retro    -= dt;
        w.pedale      = 0.0f;
        w.frenum      = 1.0f;
        w.directio    = angulus > 0.0f ? 1.0f : -1.0f;
        dux->labitur  = FALSUM;
        redde w;
    }
    dux->haeret = v->contorsio <= 0.0f && v->tactae > ZEPHYRUM
        && _abs(celeritas) < 1.5f ? dux->haeret + dt : 0.0f;
    si (dux->haeret > 1.2f)
    {
        dux->haeret  = 0.0f;
        dux->retro   = 0.9f;
    }
    w.directio = _inter(-angulus * 2.8f, -1.0f, 1.0f);

    /* lapsus: si curva longa et arta est */
    poscit = celeritas * _abs(curva);
    si (!dux->labitur)
    {
        dux->labitur = dux->peritia > 0.35f && poscit > 0.75f
            && celeritas > mores->lapsus_minimum + 4.0f
            && proxima * curva > 0.0f && w.directio * curva > 0.0f
            && _abs(w.directio) > 0.25f;
    }
    alioquin si (   poscit < 0.35f || (v->lapsus != ZEPHYRUM
                 && (f32)v->lapsus * curva < 0.0f)
                 || celeritas < mores->lapsus_minimum)
    {
        dux->labitur = FALSUM;
    }
    w.lapsus = dux->labitur;
    si (v->lapsus != ZEPHYRUM)
    {
        /* clavus id quod lapsus ipse non dat */
        poscit      = -angulus * 3.2f - (f32)v->lapsus
            * mores->lapsus_gyrus * 0.45f;
        w.directio  = _inter(poscit, -1.0f, 1.0f);
    }
    si (_abs(angulus) > 0.9f && celeritas > 12.0f)
    {
        w.pedale = 0.2f;
    }
    redde w;
}
