/* muri_arcus.c - arcus muri et formae lapidum: vide muri_arcus.h */
#include "muri_arcus.h"
#include "muri_anguli.h"
#include "muri_pes.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define PI_NUMERUS      3.141592653589793
#define TENUE           1e-9
/* residuum lapidis minus hac parte cellulae vicino datur */
#define PARS_MINIMA     0.35
#define CUNEI_MINIMI    III

interior s32
_cunei (
    constans MuriArcus* a)
{
    s32 n;

    si (a->cunei != ZEPHYRUM)
    {
        redde a->cunei;
    }
    /* cuneus fere bis tam altus quam latus */
    n = II * (s32)floor(PI_NUMERUS * (a->latitudo
        + a->crassitudo * 0.5) / (a->crassitudo * 0.62) * 0.5) + I;
    si (n < V)
    {
        n = V;
    }
    redde n > MURI_CUNEI_MAXIMI ? MURI_CUNEI_MAXIMI : n;
}

s32
muri_arcus_cuneos_numerare (
    constans MuriConsilium* c)
{
    s32 summa = ZEPHYRUM;
    s32 i;

    si (   !c || c->arcus_numerus < ZEPHYRUM
        || c->arcus_numerus > MURI_ARCUS_MAXIMI)
    {
        redde -I;
    }
    per (i = ZEPHYRUM; i < c->arcus_numerus; i++)
    {
        constans MuriArcus* a = &c->arcus[i];
                       s32  n;

        si (   !(a->latitudo > 0.0) || !(a->crassitudo > 0.0)
            || a->ortus <= a->imum)
        {
            redde -I;
        }
        n = _cunei(a);
        si (   n < CUNEI_MINIMI || n > MURI_CUNEI_MAXIMI
            || n % II == ZEPHYRUM)
        {
            redde -I;
        }
        summa += n;
    }
    redde summa;
}


/* ==================================================
 * Polygona
 * ================================================== */

/* semiplanum a * s + b * y <= c servare; latus novum @genus */
interior vacuum
_secare (
    MuriPars* p,
         f64  a,
         f64  b,
         f64  c,
          i8  genus)
{
    MuriPars e;
         s32 i;

    e           = *p;
    e.vertices  = ZEPHYRUM;
    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s32 j    = (i + I) % p->vertices;
        f64 u    = a * p->s[i] + b * p->y[i] - c;
        f64 v    = a * p->s[j] + b * p->y[j] - c;
        b32 hic  = u <= TENUE;
        b32 ibi  = v <= TENUE;

        si (e.vertices + II > MURI_PARS_VERTICES)
        {
            frange;
        }
        si (hic)
        {
            e.s[e.vertices]       = p->s[i];
            e.y[e.vertices]       = p->y[i];
            e.latera[e.vertices]  = p->latera[i];
            e.vertices++;
        }
        si (hic != ibi)
        {
            f64 t = u / (u - v);

            e.s[e.vertices]       = p->s[i] + (p->s[j] - p->s[i]) * t;
            e.y[e.vertices]       = p->y[i] + (p->y[j] - p->y[i]) * t;
            e.latera[e.vertices]  = hic ? genus : p->latera[i];
            e.vertices++;
        }
    }
    *p = e;
    si (p->vertices < III || muri_partis_area(p) < 1e-7)
    {
        p->vertices = ZEPHYRUM;
    }
}

f64
muri_partis_area (
    constans MuriPars* p)
{
    f64 bis = 0.0;
    s32 i;

    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s32 j = (i + I) % p->vertices;

        bis += p->s[i] * p->y[j] - p->s[j] * p->y[i];
    }
    redde bis * 0.5;
}

b32
muri_partem_contrahere (
    constans MuriPars* p,
                  f64  q,
             MuriPars* exitus)
{
    s32 i;

    *exitus = *p;
    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s32 a    = (i + p->vertices - I) % p->vertices;
        s32 b    = (i + I) % p->vertices;
        f64 u_s  = p->s[i] - p->s[a];
        f64 u_y  = p->y[i] - p->y[a];
        f64 v_s  = p->s[b] - p->s[i];
        f64 v_y  = p->y[b] - p->y[i];
        f64 l    = sqrt(u_s * u_s + u_y * u_y);
        f64 k    = sqrt(v_s * v_s + v_y * v_y);
        f64 crux;

        si (l < 1e-6 || k < 1e-6)
        {
            redde FALSUM;
        }
        u_s   /= l;
        u_y   /= l;
        v_s   /= k;
        v_y   /= k;
        crux  = u_s * v_y - u_y * v_s;
        si (crux < 0.1)
        {
            redde FALSUM;
        }
        exitus->s[i] = p->s[i] + (v_s - u_s) * q / crux;
        exitus->y[i] = p->y[i] + (v_y - u_y) * q / crux;
    }
    redde muri_partis_area(exitus) > 0.0;
}

interior vacuum
_rectangulum (
    MuriPars* p,
         f64  s0,
         f64  s1,
         f64  y0,
         f64  y1)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->vertices          = IV;
    p->cuneus            = -I;
    p->s[ZEPHYRUM]       = p->s[III] = s0;
    p->s[I]              = p->s[II] = s1;
    p->y[ZEPHYRUM]       = p->y[I] = y0;
    p->y[II]             = p->y[III] = y1;
    p->latera[ZEPHYRUM]  = MURI_LATUS_IMUM;
    p->latera[I]         = MURI_LATUS_POSTERIUS;
    p->latera[II]        = MURI_LATUS_SUMMUM;
    p->latera[III]       = MURI_LATUS_PRIUS;
}

/* punctum iuncturae i in radio r */
interior vacuum
_in_arcu (
    constans MuriArcusPositus* a,
                          s32  i,
                          f64  r,
                          f64* s,
                          f64* y)
{
    *s = a->s - r * a->cosinus[i];
    *y = a->y + r * a->sinus[i];
}

/* partem in sectorem cunei i et extra anulum secare */
interior vacuum
_extra_cuneum (
                     MuriPars* p,
    constans MuriArcusPositus* a,
                          s32  i)
{
    f64 s0;
    f64 y0;
    f64 s1;
    f64 y1;
    f64 n_s;
    f64 n_y;

    /* post iuncturam i: (s - a.s) sin + (y - a.y) cos >= 0 */
    _secare(p, -a->sinus[i], -a->cosinus[i],
        -(a->s * a->sinus[i] + a->y * a->cosinus[i]),
        MURI_LATUS_INTERNUM);
    si (p->vertices == ZEPHYRUM)
    {
        redde;
    }
    _secare(p, a->sinus[i + I], a->cosinus[i + I],
        a->s * a->sinus[i + I] + a->y * a->cosinus[i + I],
        MURI_LATUS_INTERNUM);
    si (p->vertices == ZEPHYRUM)
    {
        redde;
    }
    _in_arcu(a, i, a->extra, &s0, &y0);
    _in_arcu(a, i + I, a->extra, &s1, &y1);
    n_s = -(y1 - y0);
    n_y = s1 - s0;
    _secare(p, -n_s, -n_y, -(n_s * s0 + n_y * y0), MURI_LATUS_ANULI);
    p->cuneus = a->primus + i;
}

/* rectangulum ad anulum secare: partes per sectores. Redde: quot */
interior s32
_ad_anulum (
    constans MuriArcusPositus* a,
                          f64  s0,
                          f64  s1,
                          f64  y0,
                          f64  y1,
                     MuriPars* partes,
                          s32  maximum)
{
    s32 numerus = ZEPHYRUM;
    s32 i;

    per (i = ZEPHYRUM; i < a->cunei && numerus < maximum; i++)
    {
        _rectangulum(&partes[numerus], s0, s1, y0, y1);
        _extra_cuneum(&partes[numerus], a, i);
        si (partes[numerus].vertices > ZEPHYRUM)
        {
            numerus++;
        }
    }
    redde numerus;
}


/* ==================================================
 * Sectiones
 * ================================================== */

interior MuriSectio*
_sectio (
    constans Murus* m,
               s32  h,
               s32  k)
{
    redde &m->sectiones[h * m->loci + k];
}

interior b32
_adest (
    constans Murus* m,
               s32  h,
               s32  k)
{
    constans MuriSectio* q;

    si (   h < ZEPHYRUM || h >= m->ordines || k < ZEPHYRUM
        || k >= m->loci)
    {
        redde FALSUM;
    }
    q = _sectio(m, h, k);
    redde q->s1 > q->s0 && !q->absumpta;
}

interior f64
_altitudo (
    constans Murus* m,
               s32  h)
{
    redde (f64)(m->basis + h) * m->ordo_altitudo;
}

interior vacuum
_tollere (
    Murus* m,
      s32  h,
      s32  k)
{
    s32 d;

    per (d = ZEPHYRUM; d < MURI_STRATA; d++)
    {
        s32 c = muri_cellula(m, h, k, d);

        si (m->status[c] == MURI_STANS)
        {
            m->status[c] = MURI_NULLA;
        }
    }
}

/* cellula structa et supra humum: sola secatur */
interior b32
_secanda (
    constans Murus* m,
               s32  h,
               s32  k)
{
    constans MuriLocus* l = &m->locus[h & I][k];

    redde h >= l->humus && h < l->summum;
}

/* latera aperturae recta: cellula ad ea secatur, residuum minimum
 * vicino datur */
interior vacuum
_latera_secare (
                        Murus* m,
    constans MuriArcusPositus* a)
{
    b32 pendet  = a->fultus[ZEPHYRUM] || a->fultus[I];
    f64 laeva   = a->fultus[ZEPHYRUM] ? -1.0 : a->s - a->intus;
    f64 dextra  = a->fultus[I] ? m->via->summa + 1.0
        : a->s + a->intus;
    s32 h;
    s32 k;
    s32 d;

    /* pes ab altera re fultus: sub eo murus noster nullus est */
    per (h = !pendet && a->imum > ZEPHYRUM ? a->imum : ZEPHYRUM;
         h < a->ortus && h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            MuriSectio* q     = _sectio(m, h, k);
                   f64  pars  = m->passus * PARS_MINIMA;

            si (   h >= m->locus[h & I][k].humus
                && (   fabs(q->s1 - laeva) <= TENUE
                    || fabs(q->s0 - dextra) <= TENUE))
            {
                q->mutata = VERUM;      /* latus aperturae praebet */
            }
            si (   pendet && h < m->locus[h & I][k].humus
                && q->s0 >= laeva && q->s1 <= dextra)
            {
                per (d = ZEPHYRUM; d < MURI_STRATA; d++)
                {
                    m->status[muri_cellula(m, h, k, d)] = MURI_NULLA;
                }
                perge;
            }
            si (   !_secanda(m, h, k) || q->s1 <= laeva + TENUE
                || q->s0 >= dextra - TENUE || q->s1 <= q->s0)
            {
                perge;
            }
            q->mutata = VERUM;
            si (q->s0 < laeva - TENUE && q->s1 > dextra + TENUE)
            {
                /* apertura cellula non angustior est (probatum):
                 * hic numquam */
                perge;
            }
            si (q->s0 < laeva - TENUE)
            {
                q->s1 = laeva;
                si (q->s1 - q->s0 < pars && _adest(m, h, k - I))
                {
                    _sectio(m, h, k - I)->s1      = laeva;
                    _sectio(m, h, k - I)->mutata  = VERUM;
                    q->s1                         = q->s0;
                }
            }
            alioquin si (q->s1 > dextra + TENUE)
            {
                q->s0 = dextra;
                si (q->s1 - q->s0 < pars && _adest(m, h, k + I))
                {
                    _sectio(m, h, k + I)->s0      = dextra;
                    _sectio(m, h, k + I)->mutata  = VERUM;
                    q->s0                         = q->s1;
                }
            }
            alioquin
            {
                q->s1 = q->s0;
            }
            si (q->s1 <= q->s0)
            {
                _tollere(m, h, k);
            }
        }
    }
}

interior vacuum
_ad_anulum_secare (
                        Murus* m,
    constans MuriArcusPositus* a,
                          s32  index)
{
    MuriPars partes[MURI_PARTES_MAXIMAE];
         s32 h;
         s32 k;

    per (h = a->ortus; h < m->ordines; h++)
    {
        f64 imum = _altitudo(m, h) - a->y;

        si (imum >= a->extra)
        {
            frange;
        }
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            MuriSectio* q = _sectio(m, h, k);
                   f64  longe;
                   f64  area = 0.0;
                   s32  n;
                   s32  i;

            si (!_secanda(m, h, k) || q->s1 <= q->s0)
            {
                perge;
            }
            longe = q->s0 > a->s ? q->s0 - a->s
                : (q->s1 < a->s ? a->s - q->s1 : 0.0);
            si (longe * longe + imum * imum
                >= a->extra * a->extra - TENUE)
            {
                perge;
            }
            n = _ad_anulum(a, q->s0, q->s1, _altitudo(m, h),
                _altitudo(m, h + I), partes, MURI_PARTES_MAXIMAE);
            per (i = ZEPHYRUM; i < n; i++)
            {
                area += muri_partis_area(&partes[i]);
            }
            q->mutata  = VERUM;
            q->arcus   = index;
            si (area < PARS_MINIMA * m->passus * m->ordo_altitudo)
            {
                q->absumpta = VERUM;
                _tollere(m, h, k);
            }
        }
    }
}


/* ==================================================
 * Dominus et fulcra
 * ================================================== */

/* sector in quo punctum supra ortum iacet */
interior s32
_sector (
    constans MuriArcusPositus* a,
                          f64  s,
                          f64  y)
{
    s32 i;

    per (i = ZEPHYRUM; i + I < a->cunei; i++)
    {
        si ((s - a->s) * a->sinus[i + I]
            + (y - a->y) * a->cosinus[i + I] < 0.0)
        {
            redde i;
        }
    }
    redde a->cunei - I;
}

/* estne punctum intra chordam cunei i in radio r? */
interior b32
_intra_chordam (
    constans MuriArcusPositus* a,
                          s32  i,
                          f64  r,
                          f64  s,
                          f64  y)
{
    f64 s0;
    f64 y0;
    f64 s1;
    f64 y1;

    _in_arcu(a, i, r, &s0, &y0);
    _in_arcu(a, i + I, r, &s1, &y1);
    redde (s1 - s0) * (y - y0) - (y1 - y0) * (s - s0) < 0.0;
}

s32
muri_dominus (
    constans Murus* m,
               f64  s,
               f64  y,
               s32  stratum)
{
    s32 h = (s32)floor(y / m->ordo_altitudo) - m->basis;
    s32 k;
    s32 i;

    per (i = ZEPHYRUM; i < m->arcus_numerus; i++)
    {
        constans MuriArcusPositus* a = &m->arcus[i];
                              s32  j;

        si (   y < a->y || y > a->y + a->extra
            || s < a->s - a->extra || s > a->s + a->extra)
        {
            perge;
        }
        j = _sector(a, s, y);
        si (_intra_chordam(a, j, a->intus, s, y))
        {
            redde -I;
        }
        si (_intra_chordam(a, j, a->extra, s, y))
        {
            redde muri_cuneus(m, a->primus + j, stratum);
        }
    }
    si (h < ZEPHYRUM || h >= m->ordines || s < 0.0 || s > m->via->summa)
    {
        redde -I;
    }
    si (!m->sectiones)
    {
        f64 locus = s / m->passus - ((h & I) ? 0.5 : 0.0);

        k = (s32)floor(locus);
        si (k < ZEPHYRUM)
        {
            si (!m->clausus)
            {
                redde -I;
            }
            k += m->loci;
        }
        si (k >= m->loci)
        {
            k = m->loci - I;
        }
        redde h < m->locus[h & I][k].summum
            ? muri_cellula(m, h, k, stratum) : -I;
    }
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        constans MuriSectio* q = _sectio(m, h, k);
                        f64  t = s;

        /* anulus: cellula ultima ordinis imparis initium transit */
        si (m->clausus && q->s1 > m->via->summa && s < q->s0)
        {
            t += m->via->summa;
        }
        si (t >= q->s0 && t < q->s1)
        {
            si (h >= m->locus[h & I][k].summum)
            {
                redde -I;
            }
            si (q->absumpta)
            {
                constans MuriArcusPositus* a = &m->arcus[q->arcus];

                redde muri_cuneus(m, a->primus + _sector(a, s, y),
                    stratum);
            }
            redde muri_cellula(m, h, k, stratum);
        }
    }
    redde -I;
}

/* cunei altitudo summa super locum s: chorda anuli */
interior f64
_super_anulum (
    constans MuriArcusPositus* a,
                          f64  s)
{
    s32 i;

    per (i = ZEPHYRUM; i < a->cunei; i++)
    {
        f64 s0;
        f64 y0;
        f64 s1;
        f64 y1;

        _in_arcu(a, i, a->extra, &s0, &y0);
        _in_arcu(a, i + I, a->extra, &s1, &y1);
        si (s >= s0 && s <= s1 && s1 > s0)
        {
            redde y0 + (y1 - y0) * (s - s0) / (s1 - s0);
        }
    }
    redde a->y;
}

interior vacuum
_fulcra_ponere (
    Murus* m)
{
    s32 h;
    s32 k;
    s32 q;

    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriSectio* p = _sectio(m, h, k);
             constans MuriLocus* l = &m->locus[h & I][k];
                            s32* duo    = &m->fulcra[(h * m->loci + k)
                                * II];
                           b32 simplex = h == ZEPHYRUM || !p->mutata;
                           f64 medium  = ((f64)k + 0.5
                               + ((h & I) ? 0.5 : 0.0)) * m->passus;
                           f64 y       = _altitudo(m, h);

            per (q = ZEPHYRUM; q < II; q++)
            {
                s32 sub = l->sub[q];

                duo[q] = (h == ZEPHYRUM || sub < ZEPHYRUM) ? -I
                    : muri_cellula(m, h - I, sub, ZEPHYRUM);
                si (   h > ZEPHYRUM && sub >= ZEPHYRUM
                    && _sectio(m, h - I, sub)->mutata)
                {
                    simplex = FALSUM;
                }
            }
            si (simplex)
            {
                perge;
            }
            si (!_adest(m, h, k))
            {
                duo[ZEPHYRUM] = duo[I] = -I;
                perge;
            }
            si (p->angularis)
            {
                medium = (p->s0 + p->s1) * 0.5;
            }
            per (q = ZEPHYRUM; q < II; q++)
            {
                f64 s0 = q ? (medium > p->s0 ? medium : p->s0) : p->s0;
                f64 s1 = q ? p->s1 : (medium < p->s1 ? medium : p->s1);
                f64 s = (s0 + s1) * 0.5;
                f64 imum = y;

                si (p->trabs)
                {
                    /* finis uterque, non medium quod super aperturam
                     * est */
                    s = q ? p->s1 - m->passus * 0.1
                        : p->s0 + m->passus * 0.1;
                }

                si (!p->trabs && s1 - s0 < m->passus * 0.1)
                {
                    duo[q] = -II;       /* hoc dimidium deest */
                    perge;
                }
                si (p->arcus >= ZEPHYRUM)
                {
                    f64 anulus = _super_anulum(&m->arcus[p->arcus], s);

                    imum = anulus > imum ? anulus : imum;
                }
                duo[q] = muri_dominus(m, s < m->via->summa ? s
                    : s - m->via->summa,
                    imum - m->ordo_altitudo * 0.01, ZEPHYRUM);
            }
        }
    }
}


/* ==================================================
 * Positio
 * ================================================== */

/* arcum locare; FALSUM si hic stare non potest */
interior b32
_locare (
                         Murus* m,
            constans MuriArcus* a,
              MuriArcusPositus* p,
                           s32  primus)
{
    constans MuriVia* via = m->via;
                 s32  i;
                 s32  k;
                 f64  s;
                 b32  ab_initio;
                 b32  ad_finem;

    memset(p, ZEPHYRUM, magnitudo(*p));
    p->segmentum = -I;
    per (i = ZEPHYRUM; i < via->numerus; i++)
    {
        si (via->segmenta[i].cursus == a->cursus)
        {
            p->segmentum = i;
            frange;
        }
    }
    si (p->segmentum < ZEPHYRUM || II * a->latitudo < m->passus)
    {
        redde FALSUM;
    }
    p->intus = a->latitudo;
    p->extra = a->latitudo + a->crassitudo;
    p->cunei = _cunei(a);
    p->primus = primus;
    p->fultus[ZEPHYRUM] = a->fultus[ZEPHYRUM];
    p->fultus[I] = a->fultus[I];
    s = a->s - via->segmenta[p->segmentum].origo;
    ab_initio = !m->clausus && p->segmentum == ZEPHYRUM;
    ad_finem = !m->clausus && p->segmentum == via->numerus - I;
    si (   s - p->extra < (ab_initio ? -TENUE : m->passus)
        || via->segmenta[p->segmentum].longitudo - s - p->extra
            < (ad_finem ? -TENUE : m->passus)
        || (a->fultus[ZEPHYRUM] && !ab_initio)
        || (a->fultus[I] && !ad_finem))
    {
        redde FALSUM;
    }
    p->s      = via->segmenta[p->segmentum].s0 + s;
    k         = (s32)(p->s / m->passus);
    k         = k >= m->loci ? m->loci - I : k;
    p->imum   = m->locus[ZEPHYRUM][k].ordo_cursus + a->imum;
    p->ortus  = m->locus[ZEPHYRUM][k].ordo_cursus + a->ortus;
    p->y      = _altitudo(m, p->ortus);
    per (i = ZEPHYRUM; i <= p->cunei; i++)
    {
        mathematica_sinus_cosinus(PI_NUMERUS * (f64)i / (f64)p->cunei,
            &p->sinus[i], &p->cosinus[i]);
    }
    p->sinus[ZEPHYRUM] = p->sinus[p->cunei] = 0.0;
    redde VERUM;
}

/* cellula nulla ab anulis duobus tangatur */
interior b32
_disiuncti (
               constans Murus* m,
    constans MuriArcusPositus* a,
    constans MuriArcusPositus* b)
{
    f64 inter = m->ordo_altitudo;

    redde a->segmentum != b->segmentum
        || fabs(a->s - b->s) >= a->extra + b->extra + m->passus
        || a->y + a->extra + inter <= _altitudo(m, b->imum)
        || b->y + b->extra + inter <= _altitudo(m, a->imum);
}

b32
muri_arcus_ponere (
                   Piscina* piscina,
                     Murus* m,
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta)
{
    memoriae_index n;
               s32 primus = ZEPHYRUM;
               s32 h;
               s32 k;
               s32 i;

    si (!piscina || !m || !m->via || !consilium || !praecepta)
    {
        redde FALSUM;
    }
    n = (memoriae_index)m->loci * (memoriae_index)m->ordines;
    m->sectiones = (MuriSectio*)piscina_conari_allocare(piscina,
        n * magnitudo(MuriSectio));
    m->fulcra = (s32*)piscina_conari_allocare(piscina,
        n * II * magnitudo(s32));
    si (!m->sectiones || !m->fulcra)
    {
        redde FALSUM;
    }
    si (consilium->arcus_numerus > ZEPHYRUM)
    {
        m->arcus = (MuriArcusPositus*)piscina_conari_allocare(piscina,
            (memoriae_index)consilium->arcus_numerus
                * magnitudo(MuriArcusPositus));
        m->cunei = (MuriCuneus*)piscina_conari_allocare(piscina,
            (memoriae_index)m->cunei_numerus * magnitudo(MuriCuneus));
        si (!m->arcus || !m->cunei)
        {
            redde FALSUM;
        }
    }
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            MuriSectio* q = _sectio(m, h, k);

            q->s0 = ((f64)k + ((h & I) ? 0.5 : 0.0)) * m->passus;
            q->s1 = q->s0 + m->passus;
            q->arcus = -I;
            q->mutata = FALSUM;
            q->absumpta = FALSUM;
            q->angularis = FALSUM;
            q->trabs = FALSUM;
            si (!m->clausus && (h & I))
            {
                si (praecepta->fines_recti && k == ZEPHYRUM)
                {
                    q->s0      = 0.0;
                    q->mutata  = VERUM;
                }
                si (k == m->loci - I)
                {
                    q->s1      = m->via->summa;
                    q->mutata  = VERUM;
                }
            }
        }
    }
    si (   praecepta->angulares.longior > 0.0
        && !muri_angulos_ponere(piscina, m, consilium,
               &praecepta->angulares))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < consilium->arcus_numerus; i++)
    {
        MuriArcusPositus* a = &m->arcus[i];
                     s32  j;

        si (!_locare(m, &consilium->arcus[i], a, primus))
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < i; j++)
        {
            si (!_disiuncti(m, a, &m->arcus[j]))
            {
                redde FALSUM;
            }
        }
        _latera_secare(m, a);
        _ad_anulum_secare(m, a, i);
        per (j = ZEPHYRUM; j < a->cunei; j++)
        {
            MuriCuneus* u       = &m->cunei[primus + j];
                   f64  medius  = (a->intus + a->extra) * 0.5;
                   f64  s      = a->s - medius * (a->cosinus[j]
                       + a->cosinus[j + I]) * 0.5;
                   f64 y      = a->y + medius * (a->sinus[j]
                       + a->sinus[j + I]) * 0.5;

            u->arcus    = i;
            u->numerus  = j;
            u->locus    = (s32)(s / m->passus);
            u->locus    = u->locus < ZEPHYRUM ? ZEPHYRUM
                : (u->locus >= m->loci ? m->loci - I : u->locus);
            u->ordo     = (s32)floor(y / m->ordo_altitudo) - m->basis;
            u->ordo     = u->ordo >= m->ordines ? m->ordines - I
                : u->ordo;
        }
        primus            += a->cunei;
        m->arcus_numerus  = i + I;
    }
    per (i = ZEPHYRUM; i < m->arcus_numerus; i++)
    {
        MuriArcusPositus* a       = &m->arcus[i];
                     f64  medius  = (a->intus + a->extra) * 0.5;
                     s32  q;

        per (q = ZEPHYRUM; q < II; q++)
        {
            a->pes[q] = muri_dominus(m, a->s
                + (q ? medius : -medius),
                a->y - m->ordo_altitudo * 0.5, ZEPHYRUM);
        }
    }
    muri_pedem_ponere(m);
    _fulcra_ponere(m);
    redde VERUM;
}


/* ==================================================
 * Partes
 * ================================================== */

interior s32
_cunei_partes (
    constans Murus* m,
               s32  cuneus,
          MuriPars* partes,
               s32  maximum)
{
          constans MuriCuneus* u        = &m->cunei[cuneus];
    constans MuriArcusPositus* a        = &m->arcus[u->arcus];
                     MuriPars* p        = &partes[ZEPHYRUM];
                          s32  numerus  = I;
                          s32  h;
                          s32  k;

    si (maximum < I)
    {
        redde ZEPHYRUM;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->vertices  = IV;
    p->cuneus    = cuneus;
    /* initium intus, finis intus, finis extra, initium extra: contra
     * horologium */
    _in_arcu(a, u->numerus, a->intus, &p->s[ZEPHYRUM],
        &p->y[ZEPHYRUM]);
    _in_arcu(a, u->numerus + I, a->intus, &p->s[I], &p->y[I]);
    _in_arcu(a, u->numerus + I, a->extra, &p->s[II], &p->y[II]);
    _in_arcu(a, u->numerus, a->extra, &p->s[III], &p->y[III]);
    p->latera[ZEPHYRUM]  = MURI_LATUS_APERTURAE;
    p->latera[I]         = MURI_LATUS_POSTERIUS;
    p->latera[II]        = MURI_LATUS_ANULI;
    p->latera[III]       = MURI_LATUS_PRIUS;

    /* residua cellularum absumptarum in hoc sectore */
    per (h = a->ortus; h < m->ordines && numerus < maximum; h++)
    {
        si (_altitudo(m, h) - a->y >= a->extra)
        {
            frange;
        }
        per (k = ZEPHYRUM; k < m->loci && numerus < maximum; k++)
        {
            constans MuriSectio* q = _sectio(m, h, k);

            si (!q->absumpta || q->arcus != u->arcus)
            {
                perge;
            }
            _rectangulum(&partes[numerus], q->s0, q->s1,
                _altitudo(m, h), _altitudo(m, h + I));
            _extra_cuneum(&partes[numerus], a, u->numerus);
            si (partes[numerus].vertices > ZEPHYRUM)
            {
                partes[numerus].cuneus    = cuneus;
                partes[numerus].residuum  = VERUM;
                numerus++;
            }
        }
    }
    redde numerus;
}

/* rectangulum ubi via angulum facit divisum; s ultra summam viae
 * clausae ab initio redit */
interior s32
_per_segmenta (
    constans Murus* m,
               f64  s0,
               f64  s1,
               f64  y0,
               f64  y1,
          MuriPars* partes,
               s32  maximum)
{
    constans MuriVia* via      = m->via;
                 f64  s        = s0;
                 s32  numerus  = ZEPHYRUM;
                 s32  i;
                 s32  gyrus;

    per (gyrus = ZEPHYRUM; gyrus < II; gyrus++)
    {
        f64 origo = gyrus ? via->summa : 0.0;

        per (i = ZEPHYRUM; i < via->numerus && numerus < maximum; i++)
        {
            constans MuriSegmentum* g      = &via->segmenta[i];
                               f64  finis  = g->s1 + origo;
                          MuriPars* p;

            /* arcus turrium continui sunt: non dividuntur */
            si (s >= finis - TENUE || s1 <= s + TENUE)
            {
                perge;
            }
            si (   s1 > finis + TENUE
                && (g->arcus || via->segmenta[(i + I)
                       % via->numerus].arcus)
                && i + I < via->numerus)
            {
                finis = s1;
            }
            finis  = s1 < finis + TENUE ? s1 : finis;
            p      = &partes[numerus++];
            _rectangulum(p, s - origo, finis - origo, y0, y1);
            p->latera[III]  = (i8)(s > s0 + TENUE
                ? MURI_LATUS_INTERNUM : p->latera[III]);
            p->latera[I]    = (i8)(finis < s1 - TENUE
                ? MURI_LATUS_INTERNUM : p->latera[I]);
            s = finis;
        }
    }
    redde numerus;
}

interior s32
_partes_integrae (
    constans Murus* m,
               s32  cellula,
          MuriPars* partes,
               s32  maximum)
{
    s32 locus;
    s32 h;
    s32 k;
    f64 s0;
    f64 s1;

    si (   !m || !m->via || !partes || maximum < I || cellula < ZEPHYRUM
        || cellula >= muri_cellulae(m))
    {
        redde ZEPHYRUM;
    }
    locus = cellula / MURI_STRATA;
    si (locus >= m->ordines * m->loci)
    {
        redde _cunei_partes(m, locus - m->ordines * m->loci, partes,
            maximum);
    }
    h   = locus / m->loci;
    k   = locus % m->loci;
    s0  = ((f64)k + ((h & I) ? 0.5 : 0.0)) * m->passus;
    s1  = s0 + m->passus;
    si (m->sectiones)
    {
        constans MuriSectio* q = _sectio(m, h, k);

        si (!_adest(m, h, k))
        {
            redde ZEPHYRUM;
        }
        s0 = q->s0;
        s1 = q->s1;
        si (q->arcus >= ZEPHYRUM)
        {
            redde _ad_anulum(&m->arcus[q->arcus], s0, s1,
                _altitudo(m, h), _altitudo(m, h + I), partes, maximum);
        }
    }
    si (!m->clausus && s1 > m->via->summa)
    {
        s1 = m->via->summa;
    }
    redde _per_segmenta(m, s0, s1, _altitudo(m, h), _altitudo(m, h + I),
        partes, maximum);
}

s32
muri_lapidis_partes (
    constans Murus* m,
               s32  cellula,
          MuriPars* partes,
               s32  maximum)
{
    s32 n       = _partes_integrae(m, cellula, partes, maximum);
    s32 manent  = ZEPHYRUM;
    s32 i;

    si (n == ZEPHYRUM || !m->humi)
    {
        redde n;
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        muri_partem_ad_humum(m, cellula % MURI_STRATA, &partes[i]);
        si (partes[i].vertices > ZEPHYRUM)
        {
            partes[manent++] = partes[i];
        }
    }
    redde manent;
}
