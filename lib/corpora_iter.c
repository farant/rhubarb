/* corpora_iter.c - vide corpora_iter.h */

#include "corpora_iter.h"
#include "corpora_interna.h"
#include "corpora_tactus.h"
#include "corpora_vector_interna.h"
#include <math.h>
#include <string.h>

/* sphaera pro puncto: tactus radium poscit */
#define RADIUS_PUNCTI  0.001f
/* propius hoc tangere dicitur */
#define TOLERANTIA     0.001f
#define ITERATIONES    LXIV
#define FINITUM        1.0e12f

interior b32
_finitus (
    StereometriaVector v)
{
    redde v.x >= -FINITUM && v.x <= FINITUM && v.y >= -FINITUM
        && v.y <= FINITUM && v.z >= -FINITUM && v.z <= FINITUM;
}

interior f32
_longitudo (
    StereometriaVector v)
{
    redde (f32)sqrt((f64)_productum(v, v));
}

/* spatium inter sphaeram et formam; normalis a sphaera ad formam.
 * FALSUM si longius quam @margo */
interior b32
_spatium (
      StereometriaVector  centrum,
                     f32  radius,
   constans CorporaForma* forma,
   constans CorporaSitus* situs,
                     f32  margo,
                     f32* spatium,
      StereometriaVector* normalis,
      StereometriaVector* locus)
{
     CorporaForma sphaera  = corpora_forma_sphaera(centrum, radius);
     CorporaSitus nullus   = corpora_situs_identitas();
    CorporaTactus tactus;

    si (!corpora_tactus_quaerere(&sphaera, &nullus, forma, situs, margo,
        NIHIL, &tactus))
    {
        redde FALSUM;
    }
    *spatium   = -tactus.puncta[ZEPHYRUM].profunditas;
    *normalis  = tactus.normalis;
    *locus     = tactus.puncta[ZEPHYRUM].locus;
    redde VERUM;
}

f32
corpora_proximum (
    constans CorporaForma* forma,
    constans CorporaSitus* situs,
       StereometriaVector  punctum,
                      f32  distantia_maxima,
       StereometriaVector* proximum)
{
    StereometriaVector n;
    StereometriaVector locus;
                   f32 spatium;

    si (   !forma || !situs || !proximum
        || !(distantia_maxima >= 0.0f)
        || !_spatium(punctum, RADIUS_PUNCTI, forma, situs,
            distantia_maxima, &spatium, &n, &locus))
    {
        redde -1.0f;
    }
    spatium += RADIUS_PUNCTI;
    si (!(spatium > 0.0f))
    {
        *proximum = punctum;
        redde 0.0f;
    }
    *proximum = _secundum(punctum, n, spatium);
    redde spatium;
}


/* ==================================================
 * LINEA
 * ================================================== */

/* linea a + d * t, t in [0, 1], sphaeram (c, r) intrat? */
interior b32
_linea_sphaeram (
    StereometriaVector a,
    StereometriaVector d,
    StereometriaVector c,
                   f32 r)
{
    StereometriaVector o   = _subtrahere(a, c);
                   f32 dd  = _productum(d, d);
                   f32 b   = _productum(o, d);
                   f32 q   = _productum(o, o) - r * r;
                   f32 s;

    /* intus incipit, aut recedit */
    si (!(q > 0.0f) || !(b < 0.0f) || !(dd > 0.0f))
    {
        redde FALSUM;
    }
    s = b * b - dd * q;
    redde s > 0.0f && -b - (f32)sqrt((f64)s) < dd;
}

interior b32
_linea_capsulam (
          StereometriaVector  a,
          StereometriaVector  d,
       constans CorporaForma* f)
{
    StereometriaVector u          = _subtrahere(f->b, f->a);
    StereometriaVector o          = _subtrahere(a, f->a);
                   f32 quadratum  = _productum(u, u);
                   f32 d_in_u     = _productum(d, u);
                   f32 o_in_u     = _productum(o, u);
                   f32 rr         = f->radius * f->radius;
                   f32 t = quadratum > 0.0f ? o_in_u
                       / quadratum : 0.0f;
                   f32 p;
                   f32 q;
                   f32 s;
    StereometriaVector e;

    /* intus incipit: neglegitur */
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    e = _subtrahere(o, _scalare(u, t));
    si (!(_productum(e, e) > rr))
    {
        redde FALSUM;
    }
    si (   _linea_sphaeram(a, d, f->a, f->radius)
        || _linea_sphaeram(a, d, f->b, f->radius))
    {
        redde VERUM;
    }
    si (!(quadratum > 0.0f))
    {
        redde FALSUM;
    }
    /* latus cylindri */
    p = _productum(d, d) - d_in_u * d_in_u / quadratum;
    q = _productum(o, d) - o_in_u * d_in_u / quadratum;
    s = q * q - p * (_productum(o, o) - o_in_u * o_in_u / quadratum
        - rr);
    si (!(p > 0.0f) || !(s > 0.0f))
    {
        redde FALSUM;
    }
    t = (-q - (f32)sqrt((f64)s)) / p;
    s = o_in_u + d_in_u * t;
    redde t > 0.0f && t < 1.0f && s > 0.0f && s < quadratum;
}

interior b32
_linea_convexum (
          StereometriaVector  a,
          StereometriaVector  d,
    constans CorporaConvexum* c)
{
    f32 intrat  = 0.0f;
    f32 exit    = 1.0f;
    b32 extra   = FALSUM;
    i32 i;

    per (i = ZEPHYRUM; i < c->facierum; i++)
    {
        f32 h = _productum(c->facies[i].normalis, a)
            - c->facies[i].distantia;
        f32 v = _productum(c->facies[i].normalis, d);

        extra = extra || h > 0.0f;
        si (v == 0.0f)
        {
            si (h > 0.0f)
            {
                redde FALSUM;
            }
        }
        alioquin si (v < 0.0f)
        {
            intrat = -h / v > intrat ? -h / v : intrat;
        }
        alioquin
        {
            exit = -h / v < exit ? -h / v : exit;
        }
    }
    redde extra && intrat < exit;
}

/* linea per planum soli extra foramen transit? */
interior b32
_linea_solum (
    constans CorporaSolum* s,
       StereometriaVector  a,
       StereometriaVector  d)
{
    f32 h = a.y - s->altitudo;
    f32 t;
    f32 x;
    f32 z;

    si (h == 0.0f || (h > 0.0f) == (h + d.y > 0.0f) || d.y == 0.0f)
    {
        redde FALSUM;
    }
    t = -h / d.y;
    x = a.x + d.x * t - s->foramen.x;
    z = a.z + d.z * t - s->foramen.z;
    redde x * x + z * z >= s->foramen.radius * s->foramen.radius;
}

b32
corpora_linea_patet (
    constans CorporaMundus* mundus,
        StereometriaVector  a,
        StereometriaVector  b)
{
    StereometriaVector  d = _subtrahere(b, a);
          CorporaCapsa  capsa;
          CorporaSolum  solum;
         CorporaClivus* clivus;
          constans i32* formae;
                   i32  numerus;
                   i32  i;

    si (!mundus || !_finitus(a) || !_finitus(b))
    {
        redde FALSUM;
    }
    si (   corpora_solum_legere(mundus, &solum)
        && _linea_solum(&solum, a, d))
    {
        redde FALSUM;
    }
    clivus = corpora_clivum_legere(mundus);
    si (clivus && corpora_clivus_iter(clivus, a, d, 0.0f, NIHIL, NIHIL))
    {
        redde FALSUM;
    }
    capsa.imum    = _vector(a.x < b.x ? a.x : b.x,
        a.y < b.y ? a.y : b.y, a.z < b.z ? a.z : b.z);
    capsa.summum  = _vector(a.x > b.x ? a.x : b.x,
        a.y > b.y ? a.y : b.y, a.z > b.z ? a.z : b.z);
    formae = corpora_fixa_quaerere(mundus, capsa, &numerus);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
             CorporaForma f;
             CorporaSitus s;
    StereometriaQuaternio versio;
       StereometriaVector p;
       StereometriaVector v;
                      b32 tangit;

        (vacuum)corpora_formam_legere(mundus, (s32)formae[i], &f, &s);
        versio  = stereometria_quaternio_coniugare(s.versio);
        p       = _vertere(versio, _subtrahere(a, s.positio));
        v       = _vertere(versio, d);
        tangit  = f.genus == CORPORA_CONVEXUM
            ? _linea_convexum(p, v, f.convexum)
            : f.genus == CORPORA_CAPSULA ? _linea_capsulam(p, v, &f)
            : _linea_sphaeram(p, v, f.a, f.radius);
        si (tangit)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * ITER
 * ================================================== */

nomen structura {
    StereometriaVector a;
                   f32 radius;
                   f32 tempus;
    StereometriaVector motus;       /* sphaerae */
       CorporaOffensio offensio;    /* prima adhuc */
                   b32 inventa;
} Cursus;

/* rei motae velocitas per tempus itineris ex sphaera subtrahitur: res
 * stat ubi NUNC est, sphaera ad eam relate movetur */
interior vacuum
_relativum (
           constans Cursus* c,
        StereometriaVector  velocitas,
        StereometriaVector* a,
        StereometriaVector* motus)
{
    StereometriaVector via = _scalare(velocitas, c->tempus);

    *a      = _addere(c->a, via);
    *motus  = _subtrahere(c->motus, via);
}

/* spatium per normalem quantum tuto ire liceat probat. Redde: VERUM si
 * ante partem primam adhuc inventam tangit */
interior b32
_formam_temptare (
                  Cursus* c,
      StereometriaVector  velocitas,
   constans CorporaForma* forma,
   constans CorporaSitus* situs)
{
    StereometriaVector a;
    StereometriaVector motus;
    StereometriaVector n;
    StereometriaVector locus;
                   f32 via;
                   f32 spatium;
                   f32 t = 0.0f;
                   i32 i;

    _relativum(c, velocitas, &a, &motus);
    via = _longitudo(motus);
    per (i = ZEPHYRUM; i < ITERATIONES; i++)
    {
        f32 accessus;

        si (!_spatium(_secundum(a, motus, t), c->radius, forma, situs,
            via * (1.0f - t) + TOLERANTIA, &spatium, &n, &locus))
        {
            redde FALSUM;
        }
        si (spatium < TOLERANTIA)
        {
            frange;
        }
        accessus = _productum(n, motus);
        si (!(accessus > 0.0f))
        {
            redde FALSUM;
        }
        t += (spatium - TOLERANTIA * 0.5f) / accessus;
        si (t > 1.0f || (c->inventa && t >= c->offensio.pars))
        {
            redde FALSUM;
        }
    }
    si (c->inventa && t >= c->offensio.pars)
    {
        redde FALSUM;
    }
    c->inventa            = VERUM;
    c->offensio.pars      = t;
    c->offensio.centrum   = _secundum(c->a, c->motus, t);
    c->offensio.normalis  = _scalare(n, -1.0f);
    redde VERUM;
}

interior vacuum
_solum_temptare (
                   Cursus* c,
    constans CorporaSolum* s)
{
    f32 spatium  = c->a.y - c->radius - s->altitudo;
    f32 t        = 0.0f;
    f32 x;
    f32 z;

    si (c->a.y < s->altitudo)
    {
        redde;    /* sub solo: in puteo */
    }
    si (spatium > 0.0f)
    {
        si (!(-c->motus.y > 0.0f) || spatium > -c->motus.y)
        {
            redde;
        }
        t = spatium / -c->motus.y;
    }
    x = c->a.x + c->motus.x * t - s->foramen.x;
    z = c->a.z + c->motus.z * t - s->foramen.z;
    si (   x * x + z * z < s->foramen.radius * s->foramen.radius
        || (c->inventa && t >= c->offensio.pars))
    {
        redde;
    }
    c->inventa            = VERUM;
    c->offensio.genus     = CORPORA_OFFENDIT_SOLUM;
    c->offensio.pars      = t;
    c->offensio.centrum   = _secundum(c->a, c->motus, t);
    c->offensio.normalis  = _vector(0.0f, 1.0f, 0.0f);
}

interior b32
_metam_bonam (
    constans CorporaMeta* m)
{
    redde _finitus(m->a) && _finitus(m->b) && _finitus(m->velocitas)
        && m->radius >= 0.0f && m->radius <= FINITUM;
}

interior vacuum
_corpora_temptare (
           constans Cursus* initium,
    constans CorporaMundus* mundus,
      constans CorporaIter* iter,
                    Cursus* c)
{
    f32 via   = _longitudo(initium->motus);
    i32 loci  = corpora_loci(mundus);
    i32 k;

    per (k = ZEPHYRUM; k < loci; k++)
    {
          CorporaLocus l;
                   f32 longe;
                   s32 f;
    StereometriaVector d;

        si (   !corpora_locum_legere(mundus, k, &l)
            || (l.manubrium.index == iter->auctor.index
                && l.manubrium.generatio == iter->auctor.generatio)
            || (l.genus == CORPORA_FIXUM && iter->sine_fixis))
        {
            perge;
        }
        /* sphaera ambiens: plerumque satis est */
        d      = _subtrahere(l.centrum, c->a);
        longe  = l.radius + c->radius + via
            + _longitudo(l.velocitas) * c->tempus + TOLERANTIA;
        si (_productum(d, d) > longe * longe)
        {
            perge;
        }
        per (f = l.forma_prima; f >= ZEPHYRUM; )
        {
            CorporaForma forma;
            CorporaSitus situs;

            f = corpora_formam_legere(mundus, f, &forma, &situs);
            si (_formam_temptare(c, l.velocitas, &forma, &situs))
            {
                c->offensio.genus   = CORPORA_OFFENDIT_CORPUS;
                c->offensio.corpus  = l.manubrium;
            }
        }
    }
}

b32
corpora_iter_quaerere (
    constans CorporaMundus* mundus,
      constans CorporaIter* iter,
      constans CorporaMeta* metae,
                       i32  metarum,
           CorporaOffensio* offensio)
{
          Cursus  c;
    CorporaSolum  solum;
   CorporaClivus* clivus;
             i32  k;

    si (   !mundus || !iter || !offensio || (metarum && !metae)
        || !_finitus(iter->a) || !_finitus(iter->b)
        || !(iter->radius > 0.0f) || !(iter->radius <= FINITUM)
        || !(iter->tempus >= 0.0f) || !(iter->tempus <= FINITUM))
    {
        redde FALSUM;
    }
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.a       = iter->a;
    c.radius  = iter->radius;
    c.tempus  = iter->tempus;
    c.motus   = _subtrahere(iter->b, iter->a);
    _corpora_temptare(&c, mundus, iter, &c);
    si (!iter->sine_fixis && corpora_solum_legere(mundus, &solum))
    {
        _solum_temptare(&c, &solum);
    }
    clivus = iter->sine_fixis ? NIHIL : corpora_clivum_legere(mundus);
    si (clivus)
    {
        StereometriaVector n;
                       f32 t;

        si (   corpora_clivus_iter(clivus, c.a, c.motus, c.radius, &t,
                &n) && (!c.inventa || t < c.offensio.pars))
        {
            c.inventa            = VERUM;
            c.offensio.genus     = CORPORA_OFFENDIT_SOLUM;
            c.offensio.pars      = t;
            c.offensio.centrum   = _secundum(c.a, c.motus, t);
            c.offensio.normalis  = n;
        }
    }
    per (k = ZEPHYRUM; k < metarum; k++)
    {
        CorporaForma forma;
        CorporaSitus nullus = corpora_situs_identitas();

        si (!_metam_bonam(&metae[k]))
        {
            perge;
        }
        forma = corpora_forma_capsula(metae[k].a, metae[k].b,
            metae[k].radius > RADIUS_PUNCTI ? metae[k].radius
            : RADIUS_PUNCTI);
        si (_formam_temptare(&c, metae[k].velocitas, &forma, &nullus))
        {
            memset(&c.offensio.corpus, ZEPHYRUM,
                magnitudo(c.offensio.corpus));
            c.offensio.genus  = CORPORA_OFFENDIT_METAM;
            c.offensio.meta   = k;
        }
    }
    si (c.inventa)
    {
        *offensio = c.offensio;
        si (offensio->genus == CORPORA_OFFENDIT_SOLUM)
        {
            memset(&offensio->corpus, ZEPHYRUM,
                magnitudo(offensio->corpus));
        }
    }
    redde c.inventa;
}
