/* oppidum_substructio.c - vide oppidum_substructio.h */
#include "oppidum_substructio.h"
#include "fixus.h"
#include "oppidum_materia.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define U                 OPPIDUM_UNITAS
#define NORMA             1024
#define INCLINATIO        VIII
#define FRONTIS_MARGO     (U * III / V)       /* tergum a domo */
#define PROMINENTIA       (U * VIII / V)      /* frons a tergo */
#define PILAE_PROMINENTIA (U * II / V)        /* pila a fronte */
#define PILAE_SEMI        (U)
#define CAMPI_LONGITUDO   (U * VII)
#define CASUS_PENDENTIS   (U * VIII)
#define CASUS_ANTE        (U * II)
#define IUNCTURA          (U * III)
#define MERSIO            (U * III / II)
#define ALTITUDO_SUMMA    (U * XC)
#define SUPER_ARCUM       (U * II)
#define SUB_ARCU          (U * VI)
#define SUB_ARCU_ANGULARI (U * III)     /* crura arcum ferunt */
#define ARCUS_PARTES      XII
#define ANGULI_SINUS      320     /* partes ex NORMA */
/* ordo arcuum inferior ubi murus altus est: tot infra summum infimum */
#define ZONA_INFERIOR     (U * XVIII)
#define ZONA_ALTITUDO     (U * XII)

/* ad dimidiam unitatem deorsum: ordines cuneorum (muri.h) ibi iacent */
interior s32
_ad_semissem (
    s32 y)
{
    s32 k = y % (U / II);

    redde y - (k < ZEPHYRUM ? k + U / II : k);
}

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
_longitudo (
    s32 x,
    s32 z)
{
    redde (s32)fixus_radix((i64)((s64)x * x + (s64)z * z));
}

s32
oppidum_campi_ortus_inferior (
    constans OppidumSubstructio* m,
         constans OppidumCampus* c)
{
    redde _ad_semissem(m->zona - SUPER_ARCUM - c->radius);
}

s32
oppidum_substructionis_foras (
    s32 summum,
    s32 y,
    s32 facies)
{
    s32 e = FRONTIS_MARGO + (summum - y) / INCLINATIO;

    e += facies >= OPPIDUM_SUBSTRUCTIO_FRONS ? PROMINENTIA : ZEPHYRUM;
    e += facies == OPPIDUM_SUBSTRUCTIO_PILA ? PILAE_PROMINENTIA
        : ZEPHYRUM;
    redde e;
}

/* ubi facies in solum descendit, MERSIO infra */
interior s32
_pes (
    constans Oppidum* o,
                 s32  x,
                 s32  z,
                 s32  n_x,
                 s32  n_z,
                 s32  summum,
                 s32  facies)
{
    s32 y;

    per (y = summum; y > summum - ALTITUDO_SUMMA; y -= U / IV)
    {
        s32 e = oppidum_substructionis_foras(summum, y, facies);

        si (oppidum_solum(o, x + n_x * e / NORMA, z + n_z * e / NORMA)
            >= y)
        {
            frange;
        }
    }
    redde y - MERSIO;
}

/* normalis frontis inferioris, foras; FALSUM: frons nimis angusta */
interior b32
_normalis (
    constans OppidumAedificium* a,
                           s32* n_x,
                           s32* n_z)
{
    s32 d_x  = a->x[II] - a->x[III];
    s32 d_z  = a->z[II] - a->z[III];
    s32 l    = _longitudo(d_x, d_z);

    si (l < U * III)
    {
        redde FALSUM;
    }
    *n_x = -d_z * NORMA / l;
    *n_z = d_x * NORMA / l;
    /* a pariete superiore */
    si (  (s64)*n_x * (a->x[III] - a->x[ZEPHYRUM]) + (s64)*n_z
            * (a->z[III] - a->z[ZEPHYRUM])
        < ZEPHYRUM)
    {
        *n_x = -*n_x;
        *n_z = -*n_z;
    }
    redde VERUM;
}

/* solum ante frontem domus abrupte cadit? */
interior b32
_pendet (
              constans Oppidum* o,
    constans OppidumAedificium* a)
{
    s32 n_x;
    s32 n_z;
    s32 k;

    si (   (a->genus != OPPIDUM_DOMUS && a->genus != OPPIDUM_SPECULA)
        || !_normalis(a, &n_x, &n_z))
    {
        redde FALSUM;
    }

    per (k = ZEPHYRUM; k <= IV; k++)
    {
        s32 x = a->x[III] + (a->x[II] - a->x[III]) * k / IV;
        s32 z = a->z[III] + (a->z[II] - a->z[III]) * k / IV;

        si (  oppidum_solum(o, x + n_x * CASUS_ANTE / NORMA, z + n_z
                * CASUS_ANTE / NORMA)
            < a->limen_inferum - CASUS_PENDENTIS)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* pila nova, aut vicina quae iam ibi stat (normales mediae) */
interior s32
_pilam_addere (
    OppidumSubstructio* m,
                   s32  x,
                   s32  z,
                   s32  n_x,
                   s32  n_z,
                   s32  summum)
{
    OppidumPila* p;

    si (m->pilarum > ZEPHYRUM)
    {
        p = &m->pilae[m->pilarum - I];
        si (_longitudo(p->x - x, p->z - z) < IUNCTURA)
        {
            s32 l;

            p->x       = (p->x + x) / II;
            p->z       = (p->z + z) / II;
            p->n_x     += n_x;
            p->n_z     += n_z;
            l          = _maior(I, _longitudo(p->n_x, p->n_z));
            p->n_x     = p->n_x * NORMA / l;
            p->n_z     = p->n_z * NORMA / l;
            p->summum  = _minor(p->summum, summum);
            redde m->pilarum - I;
        }
    }
    si (m->pilarum >= OPPIDUM_SUBSTRUCTIONIS_PILAE)
    {
        redde -I;
    }
    p          = &m->pilae[m->pilarum];
    p->x       = x;
    p->z       = z;
    p->n_x     = n_x;
    p->n_z     = n_z;
    p->summum  = summum;
    p->imum    = summum;
    redde m->pilarum++;
}

/* latus speculae eminentis: campus brevis inter frontem vicinae et
 * angulum. Redde: index pilae in fine, -I si locus deest */
interior s32
_latus_fulcire (
     constans Oppidum* o,
                  s32  index,
                  s32  dextrum,
   OppidumSubstructio* m)
{
    constans OppidumAedificium* a = &o->aedificia[index];
       constans OppidumSpecula* q = &o->specula;
                           s32  e = III - dextrum;
                           s32  d_x = a->x[e]
                               - q->angulus_x[dextrum];
                           s32 d_z = a->z[e]
                               - q->angulus_z[dextrum];
                           s32 l = _maior(I, _longitudo(d_x,
                               d_z));
                           s32 signum = dextrum ? I : -I;
                         /* foras: a sinistra sinistrorsum */
                         s32 n_x = signum * d_z * NORMA / l;
                         s32 n_z = -signum * d_x * NORMA / l;
                         s32 limen = o->aedificia[q->vicina[
                             dextrum]].limen_inferum;
                         s32  summum;
               OppidumCampus* c;
                         s32  pila;
                         s32  b;

    /* summum vicinae sequitur, ne in angulo cavo gradus stet */
    si (   limen > a->limen_inferum + U / II
        || limen < a->limen_inferum - U * III)
    {
        limen = a->limen_inferum;
    }
    summum = limen - U * II;
    si (!dextrum)
    {
        pila = _pilam_addere(m, q->angulus_x[ZEPHYRUM],
            q->angulus_z[ZEPHYRUM], n_x, n_z, summum);
        b = _pilam_addere(m, a->x[e], a->z[e], n_x, n_z, summum);
    }
    alioquin
    {
        pila = _pilam_addere(m, a->x[e], a->z[e], n_x, n_z, summum);
        b = _pilam_addere(m, q->angulus_x[I], q->angulus_z[I], n_x, n_z,
            summum);
    }
    si (   pila < ZEPHYRUM || b < ZEPHYRUM || pila == b
        || m->camporum >= OPPIDUM_SUBSTRUCTIONIS_CAMPI)
    {
        redde b;
    }
    c              = &m->campi[m->camporum++];
    c->a           = pila;
    c->b           = b;
    c->aedificium  = index;
    c->summum      = limen - U;
    redde b;
}

interior vacuum
_domum_fulcire (
              constans Oppidum* o,
                           s32  index,
            OppidumSubstructio* m)
{
    constans OppidumAedificium* a    = &o->aedificia[index];
                           s32  d_x  = a->x[II] - a->x[III];
                           s32  d_z  = a->z[II] - a->z[III];
                           s32  l    = _longitudo(d_x, d_z);
                           s32  n_x;
                           s32  n_z;
                           s32  n;
                           s32  k;
                           s32  pila;

    si (!_normalis(a, &n_x, &n_z))
    {
        redde;
    }
    si (a->genus == OPPIDUM_SPECULA)
    {
        (vacuum)_latus_fulcire(o, index, ZEPHYRUM, m);
    }
    n     = _maior(I, (l + CAMPI_LONGITUDO / II) / CAMPI_LONGITUDO);
    pila  = _pilam_addere(m, a->x[III], a->z[III], n_x, n_z,
        a->limen_inferum - U * II);
    per (k = I; k <= n && pila >= ZEPHYRUM; k++)
    {
        OppidumCampus* c;
                  s32  b = _pilam_addere(m, a->x[III] + d_x * k / n,
                      a->z[III] + d_z * k / n, n_x, n_z,
                      a->limen_inferum - U
                      * II);

        si (   b < ZEPHYRUM || m->camporum
            >= OPPIDUM_SUBSTRUCTIONIS_CAMPI)
        {
            redde;
        }
        c              = &m->campi[m->camporum++];
        c->a           = pila;
        c->b           = b;
        c->aedificium  = index;
        c->summum      = a->limen_inferum - U;
        pila           = b;
    }
    si (a->genus == OPPIDUM_SPECULA)
    {
        (vacuum)_latus_fulcire(o, index, I, m);
    }
}

/* norma pilae a recta campi declinat? */
interior b32
_declinat (
    constans OppidumPila* p,
                     s32  d_x,
                     s32  d_z,
                     s32  l)
{
    s32 s = (d_x * p->n_x + d_z * p->n_z) / _maior(I, l);

    redde s > ANGULI_SINUS || s < -ANGULI_SINUS;
}

s32
oppidum_campi_frons (
    constans OppidumSubstructio* m,
         constans OppidumCampus* c,
                            s32  y,
                            s32* medium,
                            s32* directio)
{
    constans OppidumPila* a = &m->pilae[c->a];
    constans OppidumPila* b = &m->pilae[c->b];
    s32 foras  = oppidum_substructionis_foras(c->summum, y,
        OPPIDUM_SUBSTRUCTIO_FRONS);
    s32 a_x  = a->x + a->n_x * foras / NORMA;
    s32 a_z  = a->z + a->n_z * foras / NORMA;
    s32 b_x  = b->x + b->n_x * foras / NORMA;
    s32 b_z  = b->z + b->n_z * foras / NORMA;
    s32 l    = _maior(I, _longitudo(b_x - a_x, b_z - a_z));

    medium[ZEPHYRUM]    = (a_x + b_x) / II;
    medium[I]           = (a_z + b_z) / II;
    directio[ZEPHYRUM]  = (b_x - a_x) * NORMA / l;
    directio[I]         = (b_z - a_z) * NORMA / l;
    redde l;
}

/* Redde: pes altissimus */
interior s32
_campum_finire (
       constans Oppidum* o,
     OppidumSubstructio* m,
          OppidumCampus* c)
{
    constans OppidumPila* a = &m->pilae[c->a];
    constans OppidumPila* b = &m->pilae[c->b];
                     s32  l = _longitudo(b->x - a->x, b->z - a->z);
                     s32  altissimum = -ALTITUDO_SUMMA * II;
                     s32  k;

    c->imum = c->summum;
    per (k = ZEPHYRUM; k <= IV; k++)
    {
        s32 y = _pes(o, a->x + (b->x - a->x) * k / IV, a->z + (b->z
                - a->z) * k / IV, a->n_x + (b->n_x - a->n_x) * k / IV,
            a->n_z + (b->n_z - a->n_z) * k / IV, c->summum,
            OPPIDUM_SUBSTRUCTIO_FRONS);

        c->imum     = _minor(c->imum, y);
        altissimum  = _maior(altissimum, y);
    }
    c->radius  = _maior(ZEPHYRUM, l / II - PILAE_SEMI);
    c->angularis = _declinat(a, b->x - a->x, b->z - a->z, l)
        || _declinat(b, b->x - a->x, b->z - a->z, l);
    /* ortus ex radio pendet, latitudo ex ortu */
    per (k = ZEPHYRUM; c->angularis && k < III; k++)
    {
        s32 medium[II];
        s32 directio[II];
        s32 latitudo = oppidum_campi_frons(m, c, c->summum
            - SUPER_ARCUM - c->radius, medium, directio);

        c->radius = _maior(ZEPHYRUM, latitudo / II - PILAE_SEMI
            * latitudo / _maior(I, l));
    }
    c->ortus   = _ad_semissem(c->summum - SUPER_ARCUM - c->radius);
    c->arcus   = c->radius >= U
        && c->ortus - altissimum >= (c->angularis
        ? SUB_ARCU_ANGULARI : SUB_ARCU);
    redde altissimum;
}

/* zona infra summum infimum murorum altorum; ordo inferior ubi sub ea
 * arcus capit */
interior vacuum
_zonam_ponere (
    OppidumSubstructio* m,
          constans s32* pedes)
{
    b32 adest = FALSUM;
    s32 k;

    per (k = ZEPHYRUM; k < m->camporum; k++)
    {
        constans OppidumCampus* c = &m->campi[k];

        si (   c->arcus && c->summum - pedes[k] >= ZONA_INFERIOR
            + ZONA_ALTITUDO)
        {
            m->zona  = adest ? _minor(m->zona, c->summum) : c->summum;
            adest    = VERUM;
        }
    }
    m->zona -= ZONA_INFERIOR;
    per (k = ZEPHYRUM; adest && k < m->camporum; k++)
    {
        OppidumCampus* c = &m->campi[k];

        c->inferior = c->arcus && !c->angularis && m->zona
            - SUPER_ARCUM - c->radius - pedes[k] >= SUB_ARCU;
    }
}

OppidumSubstructio*
oppidum_substruere (
             Piscina* piscina,
    constans Oppidum* o)
{
                   s32  pedes[OPPIDUM_SUBSTRUCTIONIS_CAMPI];
    OppidumSubstructio* m;
                   s32  k;

    si (!piscina || !o)
    {
        redde NIHIL;
    }
    m = (OppidumSubstructio*)piscina_conari_allocare(piscina,
        magnitudo(OppidumSubstructio));
    si (!m)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        /* domus sola in rupe inter duas pendentes: murus continuatur */
        si (   _pendet(o, &o->aedificia[k])
            || (k > ZEPHYRUM && k + I < o->aedificiorum
                && (o->aedificia[k].genus == OPPIDUM_DOMUS
                    || o->aedificia[k].genus == OPPIDUM_SPECULA)
                && _pendet(o, &o->aedificia[k - I])
                && _pendet(o, &o->aedificia[k + I])))
        {
            _domum_fulcire(o, k, m);
        }
    }
    per (k = ZEPHYRUM; k < m->pilarum; k++)
    {
        OppidumPila* p = &m->pilae[k];
                s32  i;

        per (i = -I; i <= I; i++)
        {
            p->imum = _minor(p->imum, _pes(o, p->x + p->n_z * i
                    * PILAE_SEMI / NORMA, p->z - p->n_x * i
                    * PILAE_SEMI / NORMA, p->n_x, p->n_z, p->summum,
                    OPPIDUM_SUBSTRUCTIO_PILA));
        }
    }
    per (k = ZEPHYRUM; k < m->camporum; k++)
    {
        pedes[k] = _campum_finire(o, m, &m->campi[k]);
    }
    _zonam_ponere(m, pedes);
    redde m;
}


/* ==================================================
 * Pictura
 * ================================================== */

nomen structura {
    StatuaStructor* s;
               s32  materia;
} Penicillus;

/* s secus, t deorsum */
nomen structura {
    StereometriaVector v;
                   f32 s;
} Punctum;

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)U;
}

interior vacuum
_quadrangulum (
      constans Penicillus* p,
                  Punctum  a,
                  Punctum  b,
                  Punctum  c,
                  Punctum  d,
       StereometriaVector  intus)
{
    Punctum q[IV];
        f32 st[IV][II];
        f32 c_i[VI];
        s32 k;

    q[ZEPHYRUM]  = a;
    q[I]         = b;
    q[II]        = c;
    q[III]       = d;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        st[k][ZEPHYRUM]  = q[k].s / OPPIDUM_OPERIS_TEGULA_S;
        st[k][I]         = -q[k].v.y / OPPIDUM_OPERIS_TEGULA_T;
    }
    /* facies declivis (summum muri): t secundum clivum, ne lapides
     * extendantur */
    {
        StereometriaVector v      = stereometria_subtrahere(d.v, a.v);
                       f32 alta   = v.y < 0.0f ? -v.y : v.y;
                       f32 longa  = stereometria_longitudo(v);

        si (alta < longa * 0.7f)
        {
            st[II][I] = st[III][I] = st[ZEPHYRUM][I] - longa
                / OPPIDUM_OPERIS_TEGULA_T;
            st[I][I] = st[ZEPHYRUM][I];
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        c_i[k]       = st[ZEPHYRUM][k];
        c_i[II + k]  = st[I][k];
        c_i[IV + k]  = st[II][k];
    }
    statua_structor_triangulum(p->s, p->materia, a.v, b.v, c.v, intus,
        c_i);
    per (k = ZEPHYRUM; k < II; k++)
    {
        c_i[II + k] = st[II][k];
        c_i[IV + k] = st[III][k];
    }
    statua_structor_triangulum(p->s, p->materia, a.v, c.v, d.v, intus,
        c_i);
}

/* punctum campi: t inter pilas (0 .. 1), altitudo, distantia a fronte
 * domorum */
interior Punctum
_in_campo (
    constans OppidumPila* a,
    constans OppidumPila* b,
                     f32  t,
                     f32  y,
                     f32  foras)
{
    Punctum p;
        f32 n_x  = ((f32)a->n_x * (1.0f - t) + (f32)b->n_x * t)
            / (f32)NORMA;
        f32 n_z  = ((f32)a->n_z * (1.0f - t) + (f32)b->n_z * t)
            / (f32)NORMA;
        f32 x = _f(a->x) * (1.0f - t) + _f(b->x) * t;
        f32 z = _f(a->z) * (1.0f - t) + _f(b->z) * t;

    p.v = stereometria_vector(x + n_x * foras, y, z + n_z * foras);
    p.s = x * (f32)a->n_z / (f32)NORMA - z * (f32)a->n_x / (f32)NORMA;
    {
        /* angulus: norma pilae a fronte campi declinat; lapides per
         * frontem ipsam metiendi sunt, ne extendantur */
        s32 d_x  = b->x - a->x;
        s32 d_z  = b->z - a->z;
        s32 l    = _maior(I, _longitudo(d_x, d_z));

        si (_declinat(a, d_x, d_z, l) || _declinat(b, d_x, d_z, l))
        {
            f32 f_x = _f(d_x) + (f32)(b->n_x - a->n_x) / (f32)NORMA
                * foras;
            f32 f_z = _f(d_z) + (f32)(b->n_z - a->n_z) / (f32)NORMA
                * foras;

            p.s = (t - 0.5f) * (f32)sqrt((f64)(f_x * f_x + f_z * f_z));
        }
    }
    redde p;
}

interior f32
_foras (
    s32 summum,
    f32 y,
    s32 facies)
{
    redde _f(oppidum_substructionis_foras(summum, (s32)(y * (f32)U),
            facies));
}

/* punctum in facie campi c inter pilas a, b */
#define P(t, y, f)  _in_campo(a, b, (t), (y), _foras(c->summum, (y), \
        (f)))

interior vacuum
_arcum_pingere (
          constans Penicillus* p,
         constans OppidumPila* a,
         constans OppidumPila* b,
       constans OppidumCampus* c,
                          f32  h,
                          f32  y1,
                          f32  t0,
           StereometriaVector  intus)
{
        f32 r       = _f(c->radius);
        s32 tergum  = OPPIDUM_SUBSTRUCTIO_TERGUM;
        s32 frons   = OPPIDUM_SUBSTRUCTIO_FRONS;
    Punctum supra   = P(0.5f, y1 + 50.0f, frons);
        s32 k;

    /* super pilas ipsas */
    _quadrangulum(p, P(0.0f, h, frons), P(t0, h, frons), P(t0, y1,
            frons), P(0.0f, y1, frons), intus);
    _quadrangulum(p, P(1.0f - t0, h, frons), P(1.0f, h, frons), P(1.0f,
            y1, frons), P(1.0f - t0, y1, frons), intus);
    per (k = ZEPHYRUM; k < ARCUS_PARTES; k++)
    {
        f64 w0 = 3.14159265 * (f64)k / (f64)ARCUS_PARTES;
        f64 w1 = 3.14159265 * (f64)(k + I) / (f64)ARCUS_PARTES;
        f32 u0 = 0.5f - (0.5f - t0) * (f32)cos(w0);
        f32 u1 = 0.5f - (0.5f - t0) * (f32)cos(w1);
        f32 h0 = h + r * (f32)sin(w0);
        f32 h1 = h + r * (f32)sin(w1);

        _quadrangulum(p, P(u0, h0, frons), P(u1, h1, frons), P(u1, y1,
                frons), P(u0, y1, frons), intus);
        /* intrados: a centro aversus */
        _quadrangulum(p, P(u0, h0, tergum), P(u1, h1, tergum), P(u1, h1,
                frons), P(u0, h0, frons), supra.v);
    }
}

/* crura arcus a solo ad ortum: frons et latus ad vanum versum */
interior vacuum
_crura_pingere (
      constans Penicillus* p,
     constans OppidumPila* a,
     constans OppidumPila* b,
   constans OppidumCampus* c,
                      f32  t0,
       StereometriaVector  intus)
{
    f32 y0      = _f(c->imum);
    f32 h       = _f(c->ortus);
    s32 tergum  = OPPIDUM_SUBSTRUCTIO_TERGUM;
    s32 frons   = OPPIDUM_SUBSTRUCTIO_FRONS;
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 t_e     = (f32)k;
                       f32 t_i     = k == ZEPHYRUM ? t0 : 1.0f - t0;
        StereometriaVector medium  = P(t_e, (y0 + h) * 0.5f, tergum).v;

        _quadrangulum(p, P(t_e, y0, frons), P(t_i, y0, frons), P(t_i, h,
                frons), P(t_e, h, frons), intus);
        _quadrangulum(p, P(t_i, y0, tergum), P(t_i, y0, frons), P(t_i,
                h, frons), P(t_i, h, tergum), medium);
    }
}


interior vacuum
_campum_pingere (
             constans Penicillus* p,
    constans OppidumSubstructio* m,
         constans OppidumCampus* c)
{
    constans OppidumPila* a = &m->pilae[c->a];
    constans OppidumPila* b = &m->pilae[c->b];
       StereometriaVector intus;
                      f32 y0 = _f(c->imum);
                      f32 y1 = _f(c->summum);
                      f32 longa  = (f32)sqrt((f64)((_f(b->x) - _f(a->x))
                          * (_f(b->x) - _f(a->x)) + (_f(b->z)
                              - _f(a->z))
                          * (_f(b->z) - _f(a->z))));
                      f32 t0      = _f(PILAE_SEMI) / longa;
                      s32 tergum  = OPPIDUM_SUBSTRUCTIO_TERGUM;
                      s32 frons   = OPPIDUM_SUBSTRUCTIO_FRONS;
                      s32 k;

    intus = _in_campo(a, b, 0.5f, (y0 + y1) * 0.5f, -20.0f).v;
    si (!c->arcus)
    {
        _quadrangulum(p, P(0.0f, y0, frons), P(1.0f, y0, frons), P(1.0f,
                y1, frons), P(0.0f, y1, frons), intus);
    }
    alioquin
    {
        f32 h = _f(c->ortus);

        _quadrangulum(p, P(0.0f, y0, tergum), P(1.0f, y0, tergum),
            P(1.0f, y1, tergum), P(0.0f, y1, tergum), intus);
        _arcum_pingere(p, a, b, c, h, y1, t0, intus);
        si (c->angularis)
        {
            _crura_pingere(p, a, b, c, t0, intus);
        }
        si (c->inferior)
        {
            f32 z = _f(m->zona);

            _arcum_pingere(p, a, b, c, _f(oppidum_campi_ortus_inferior(
                m, c)), z, t0, intus);
            /* dorsum ordinis inferioris declive */
            _quadrangulum(p, P(0.0f, z, frons), P(1.0f, z, frons),
                P(1.0f, z + 1.0f, tergum), P(0.0f, z + 1.0f, tergum),
                intus);
        }
    }
    /* corona: labrum sub limine domus, summo ad parietem inclinato */
    {
        f32 e = _foras(c->summum, y1, frons) + 0.25f;
        f32 i = -0.4f;

        _quadrangulum(p, _in_campo(a, b, 0.0f, y1 - 0.5f, e),
            _in_campo(a, b, 1.0f, y1 - 0.5f, e), _in_campo(a, b, 1.0f,
                y1, e), _in_campo(a, b, 0.0f, y1, e), intus);
        _quadrangulum(p, _in_campo(a, b, 0.0f, y1 - 0.5f, e - 0.4f),
            _in_campo(a, b, 1.0f, y1 - 0.5f, e - 0.4f), _in_campo(a, b,
                1.0f, y1 - 0.5f, e), _in_campo(a, b, 0.0f, y1 - 0.5f,
                e), _in_campo(a, b, 0.5f, y1, e).v);
        _quadrangulum(p, _in_campo(a, b, 0.0f, y1, e), _in_campo(a, b,
                1.0f, y1, e), _in_campo(a, b, 1.0f, y1 + 0.7f, i),
            _in_campo(a, b, 0.0f, y1 + 0.7f, i), intus);
        /* latera, ubi nullus vicinus aeque altus est */
        per (k = ZEPHYRUM; k < II; k++)
        {
            f32 t = (f32)k;

            _quadrangulum(p, _in_campo(a, b, t, y1 - 0.5f, i),
                _in_campo(a, b, t, y1 - 0.5f, e), _in_campo(a, b, t, y1,
                    e), _in_campo(a, b, t, y1 + 0.7f, i), intus);
            _quadrangulum(p, _in_campo(a, b, t, c->arcus
                        ? _f(c->ortus) : y0, i), P(t, c->arcus
                        ? _f(c->ortus) : y0, frons), P(t, y1, frons),
                _in_campo(a, b, t, y1, i), intus);
        }
    }
#undef P
}

interior vacuum
_pilam_pingere (
     constans Penicillus* p,
    constans OppidumPila* a)
{
    f32 n_x    = (f32)a->n_x / (f32)NORMA;
    f32 n_z    = (f32)a->n_z / (f32)NORMA;
    f32 semi   = _f(PILAE_SEMI);
    f32 y0     = _f(a->imum);
    f32 y1     = _f(a->summum);
    f32 e0     = _foras(a->summum, y0, OPPIDUM_SUBSTRUCTIO_PILA);
    f32 e1     = _foras(a->summum, y1, OPPIDUM_SUBSTRUCTIO_PILA);
    f32 secus  = _f(a->x) * n_z - _f(a->z) * n_x;
    Punctum q[II][VI];
    StereometriaVector intus;
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 d = k == ZEPHYRUM ? -semi : semi;
        f32 x = _f(a->x) + n_z * d;
        f32 z = _f(a->z) - n_x * d;
        s32 i;

        q[k][0].v = stereometria_vector(x + n_x * e0, y0, z + n_z * e0);
        q[k][1].v = stereometria_vector(x + n_x * e1, y1, z + n_z * e1);
        /* summum pilae: declive ad murum */
        q[k][2].v = stereometria_vector(x, y1 + 1.6f, z);
        q[k][3].v = stereometria_vector(x, y0, z);
        per (i = ZEPHYRUM; i < IV; i++)
        {
            q[k][i].s = secus + d;
        }
        /* latera: s per profunditatem */
        q[k][4]    = q[k][0];
        q[k][4].s  = e0;
        q[k][5]    = q[k][1];
        q[k][5].s  = e1;
    }
    intus = stereometria_vector(_f(a->x), (y0 + y1) * 0.5f, _f(a->z));
    _quadrangulum(p, q[0][0], q[1][0], q[1][1], q[0][1], intus);
    _quadrangulum(p, q[0][1], q[1][1], q[1][2], q[0][2], intus);
    per (k = ZEPHYRUM; k < II; k++)
    {
        q[k][2].s = q[k][3].s = 0.0f;
        _quadrangulum(p, q[k][3], q[k][4], q[k][5], q[k][2], intus);
    }
}

vacuum
oppidum_substructionem_pingere (
                 StatuaStructor* s,
                            s32  materia,
    constans OppidumSubstructio* m)
{
    Penicillus p;
           s32 k;

    si (!s || !m)
    {
        redde;
    }
    p.s        = s;
    p.materia  = materia;
    per (k = ZEPHYRUM; k < m->camporum; k++)
    {
        _campum_pingere(&p, m, &m->campi[k]);
    }
    per (k = ZEPHYRUM; k < m->pilarum; k++)
    {
        _pilam_pingere(&p, &m->pilae[k]);
    }
}
