/* ambulator_deversoria.c - vide ambulator_deversoria.h
 *
 * Omnia in axibus oppidi et partibus integris (OPPIDUM_UNITAS)
 * quaeruntur; in mundum solum exitus vertitur. */
#include "ambulator_deversoria.h"
#include "apparatus.h"
#include "oppidum_apparatus.h"
#include "oppidum_rete.h"
#include <math.h>
#include <string.h>

#define U              OPPIDUM_UNITAS
#define LONGINQUUM     1000000000
#define ANGUSTUM       (U * 13 / X)     /* angustius: non ambulatur */
#define CORPUS         (U * 11 / XX)    /* stanti a muro */
#define TRANSITUS      (U * IV / X)     /* eunti a muro */
#define A_STATIONE     (U * 11 / X)
#define A_VIA          (U * IX / X)     /* media via, vicanorum */
#define INTER_SE       (U * 12 / X)
#define AMBITUS        (U * V)  /* a re circa quam quies */
#define AMBITUS_MINIMUS (U * 13 / X)
#define PASSUS         (U / II)
#define GRADUS_SUMMUS  (U * 3 / II)     /* altitudinis inter vicina */
#define GRADUS_PASSUS  (U * 3 / X)      /* per quartam unitatis */
#define MURO           0.55f            /* unitates a margine viae */

nomen structura {
                  constans Oppidum* o;
             constans OppidumMunia* munia;
              constans OppidumRete* rete;
      constans ApparatusPositiones* supellex;
                               s32* distantiae;
                               s32* priora;
                               s32  lecta[DEVERSORIA_MAXIMA][II];
                               s32  lectorum;
                               s32  finis_x;     /* viae insulae */
                               s32  finis_z;
} Inquisitio;

nomen structura {
    s32 x;
    s32 y;
    s32 z;
} Ancora;


/* ==================================================
 * Spatium
 * ================================================== */

interior s32
_longitudo (
    s32 a,
    s32 b)
{
    redde (s32)sqrt((f64)a * (f64)a + (f64)b * (f64)b);
}

/* a muris, supellectile, rebus munium; 0: intra */
interior s32
_spatium (
    constans Inquisitio* q,
                    s32  x,
                    s32  z)
{
    s32 optima  = oppidum_obstaculum(q->o, x, z);
    s32 d       = apparatus_obstat(q->supellex, x, z);
    s32 k;

    optima = d < optima ? d : optima;
    per (k = ZEPHYRUM; q->munia && k < q->munia->rerum; k++)
    {
        constans OppidumMuniaRes* r = &q->munia->res[k];
                             s32  a;
                             s32  b;

        /* secundum parietem et foras */
        a = (x - r->x) * r->d_z - (z - r->z) * r->d_x;
        b = (x - r->x) * r->d_x + (z - r->z) * r->d_z;
        a = (a < ZEPHYRUM ? -a : a) / MUNIA_DIRECTIO
            - r->positura.semi;
        b = (b < ZEPHYRUM ? -b : b) / MUNIA_DIRECTIO
            - r->positura.profunditas / II;
        d = _longitudo(a > ZEPHYRUM ? a : ZEPHYRUM, b > ZEPHYRUM ? b
            : ZEPHYRUM);
        optima = d < optima ? d : optima;
    }
    redde optima;
}

/* pavimentum ad @y proximum sub (x, z), non plus @summum remotum.
 * FALSUM: nullum, aut gradus interest */
interior b32
_pavimentum (
    constans Inquisitio* q,
                    s32  x,
                    s32  z,
                    s32  summum,
                    s32* y)
{
    constans OppidumArea* a         = &q->o->area;
                     s32  minima    = summum + I;
                     s32  optimum   = ZEPHYRUM;
                     s32  positiva  = ZEPHYRUM;
                     s32  negativa  = ZEPHYRUM;
                     s32  k;
                     s32  h;

    per (k = ZEPHYRUM; a->adest && k < IV; k++)
    {
        s32 j  = (k + I) % IV;
        f64 c  = (f64)(a->x[j] - a->x[k]) * (f64)(z - a->z[k])
            - (f64)(a->z[j] - a->z[k]) * (f64)(x - a->x[k]);

        positiva += c >= 0.0 ? I : ZEPHYRUM;
        negativa += c <= 0.0 ? I : ZEPHYRUM;
    }
    si (positiva == IV || negativa == IV)
    {
        h = a->y - *y;
        h = h < ZEPHYRUM ? -h : h;
        si (h < minima)
        {
            minima   = h;
            optimum  = a->y;
        }
    }
    per (k = ZEPHYRUM; k < q->o->taeniarum; k++)
    {
        s32 d;

        si (!oppidum_viam_legere(q->o, k, x, z, &h))
        {
            perge;
        }
        d = h < *y ? *y - h : h - *y;
        si (d < minima)
        {
            minima   = d;
            optimum  = h;
        }
    }
    si (minima > summum)
    {
        redde FALSUM;
    }
    *y = optimum;
    redde VERUM;
}

/* punctum retis unde @x, @z recta attingatur; -I nullum */
interior s32
_punctum_vicinum (
    constans Inquisitio* q,
                    s32  x,
                    s32  y,
                    s32  z)
{
    s32 optimum  = -I;
    s32 minima   = AMBITUS;
    s32 k;

    per (k = ZEPHYRUM; k < q->rete->punctorum; k++)
    {
        constans OppidumRetisPunctum* p = &q->rete->puncta[k];
                                 s32  d = _longitudo(p->x - x, p->z
                                     - z);
                                 s32 h = p->y - y;
                                 s32 n = d / (U / IV) + I;
                                 s32 i;
                                 s32 pes = p->y;

        si (   d >= minima || q->distantiae[k] >= LONGINQUUM
            || (h < ZEPHYRUM ? -h : h) > GRADUS_SUMMUS)
        {
            perge;
        }
        per (i = ZEPHYRUM; i <= n; i++)
        {
            si (_spatium(q, p->x + (x - p->x) * i / n, p->z + (z - p->z)
                * i / n) < TRANSITUS
                || !_pavimentum(q, p->x + (x - p->x) * i / n, p->z
                    + (z - p->z) * i / n, GRADUS_PASSUS, &pes))
            {
                frange;
            }
        }
        si (i > n)
        {
            minima   = d;
            optimum  = k;
        }
    }
    redde optimum;
}

/* in via recta a puncto retis ad stationem */
interior b32
_in_accessu (
    constans Inquisitio* q,
                    s32  punctum,
                    s32  statio_x,
                    s32  statio_z,
                    s32  x,
                    s32  z)
{
    redde punctum >= ZEPHYRUM && oppidum_a_segmento(x, z,
        q->rete->puncta[punctum].x, q->rete->puncta[punctum].z,
        statio_x, statio_z) < A_VIA;
}

/* nemo hic stat, nemo hac it */
interior b32
_vacat (
    constans Inquisitio* q,
                    s32  x,
                    s32  y,
                    s32  z)
{
    s32 k;

    si (_spatium(q, x, z) < CORPUS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < q->lectorum; k++)
    {
        si (_longitudo(q->lecta[k][ZEPHYRUM] - x, q->lecta[k][I] - z)
            < INTER_SE)
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < q->rete->stationum; k++)
    {
        constans OppidumRetisStatio* s = &q->rete->stationes[k];

        si (   _longitudo(s->x - x, s->z - z) < A_STATIONE
            || _in_accessu(q, s->punctum, s->x, s->z, x, z))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; q->munia && k < q->munia->stationum; k++)
    {
        constans MuniaStatio* s = &q->munia->stationes[k].statio;

        si (   _longitudo(s->x - x, s->z - z) < A_STATIONE
            || _in_accessu(q, q->munia->stationes[k].punctum, s->x,
                s->z, x, z))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < q->rete->iterum; k++)
    {
        constans OppidumRetisPunctum* a = &q->rete->puncta[
            q->rete->itinera[k].a];
        constans OppidumRetisPunctum* b = &q->rete->puncta[
            q->rete->itinera[k].b];
        s32 h = (a->y + b->y) / II - y;

        si (   (h < ZEPHYRUM ? -h : h) < II * U
            && oppidum_a_segmento(x, z, a->x, a->z, b->x, b->z) < A_VIA)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Viae
 * ================================================== */

/* distantiae omnium punctorum a @caput: pauca sunt, ergo laxatio */
interior vacuum
_distantias_computare (
    Inquisitio* q,
           s32  caput)
{
    b32 mutata = VERUM;
    s32 k;

    per (k = ZEPHYRUM; k < q->rete->punctorum; k++)
    {
        q->distantiae[k]  = k == caput ? ZEPHYRUM : LONGINQUUM;
        q->priora[k]      = -I;
    }
    dum (mutata)
    {
        mutata = FALSUM;
        per (k = ZEPHYRUM; k < q->rete->iterum; k++)
        {
            constans OppidumRetisIter* w = &q->rete->itinera[k];

            si (w->latitudo < ANGUSTUM)
            {
                perge;
            }
            si (q->distantiae[w->a] + w->longitudo < q->distantiae[
                w->b])
            {
                q->distantiae[w->b]  = q->distantiae[w->a]
                    + w->longitudo;
                q->priora[w->b]  = w->a;
                mutata           = VERUM;
            }
            si (q->distantiae[w->b] + w->longitudo < q->distantiae[
                w->a])
            {
                q->distantiae[w->a]  = q->distantiae[w->b]
                    + w->longitudo;
                q->priora[w->a]  = w->b;
                mutata           = VERUM;
            }
        }
    }
}

interior vacuum
_punctum_addere (
              Deversorium* d,
    constans OppidumLocus* locus,
                      s32  x,
                      s32  y,
                      s32  z,
                      s32  latitudo)
{
    DeversoriiPunctum* p = &d->puncta[d->punctorum];
                  f32  m = (f32)latitudo / (f32)(II * U);
                  f32  mundi[III];

    oppidum_retis_locus(locus, x, y, z, mundi);
    p->x      = mundi[ZEPHYRUM];
    p->y      = mundi[I];
    p->z      = mundi[II];
    p->latus  = m - MURO < m * 0.5f ? m - MURO : m * 0.5f;
    p->latus  = p->latus < 0.0f ? 0.0f : p->latus;
    p->iter   = 0.0f;
    si (d->punctorum > ZEPHYRUM)
    {
        f32 d_x = p->x - p[-1].x;
        f32 d_z = p->z - p[-1].z;

        p->iter = p[-1].iter + (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    }
    d->longitudo = p->iter;
    d->punctorum++;
}

/* via a capite ad punctum @finis, deinde ad locum. FALSUM: memoria */
interior b32
_viam_ducere (
      constans Inquisitio* q,
                  Piscina* piscina,
    constans OppidumLocus* locus,
              Deversorium* d,
                      s32  finis,
                      s32  x,
                      s32  y,
                      s32  z)
{
    s32 n = II;
    s32 k;
    s32 j;
    s32 i;

    per (k = finis; k >= ZEPHYRUM; k = q->priora[k])
    {
        n++;
    }
    d->punctorum  = ZEPHYRUM;
    d->puncta     = (DeversoriiPunctum*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)n * magnitudo(DeversoriiPunctum), IV);
    si (!d->puncta)
    {
        redde FALSUM;
    }
    per (i = n - III; i >= ZEPHYRUM; i--)
    {
        constans OppidumRetisPunctum* p;

        per (k = finis, j = ZEPHYRUM; j < i; j++)
        {
            k = q->priora[k];
        }
        p = &q->rete->puncta[k];
        si (i == n - III)
        {
            /* finis viae insulae ipse, ne quis ibi saliat */
            _punctum_addere(d, locus, q->finis_x, p->y, q->finis_z,
                p->latitudo);
        }
        _punctum_addere(d, locus, p->x, p->y, p->z, p->latitudo);
    }
    _punctum_addere(d, locus, x, y, z, ZEPHYRUM);
    redde VERUM;
}


/* ==================================================
 * Loca
 * ================================================== */

/* ancorae: res circa quas quiescitur */
interior s32
_ancoras_legere (
    constans Inquisitio* q,
                    s32  genus,
                 Ancora* ancorae,
                    s32  capacitas)
{
    s32 n = ZEPHYRUM;
    s32 k;

    si (genus == DEVERSORIUM_TABERNA)
    {
        per (k = ZEPHYRUM; q->munia && k < q->munia->stationum; k++)
        {
            constans OppidumMuniaStatio* s = &q->munia->stationes[k];

            si (   n < capacitas && q->munia->munia->loci[s->locus]
                .genus == MUNIA_TABERNA && s->statio.actio
                    == MUNIA_ACTIO_SEDET)
            {
                ancorae[n].x = s->statio.x;
                ancorae[n].y = s->statio.y;
                ancorae[n].z = s->statio.z;
                n++;
            }
        }
        redde n;
    }
    per (k = ZEPHYRUM; k < q->rete->stationum; k++)
    {
        constans OppidumRetisStatio* s = &q->rete->stationes[k];

        si (   n >= capacitas || s->genus != (genus == DEVERSORIUM_AREA
            ? (s32)OPPIDUM_STATIO_AREA : (s32)OPPIDUM_STATIO_PUTEUS))
        {
            perge;
        }
        ancorae[n].x = s->x;
        ancorae[n].y = s->y;
        ancorae[n].z = s->z;
        si (genus == DEVERSORIUM_PUTEUS && q->o->area.adest)
        {
            oppidum_puteum_locare(q->o, &ancorae[n].x, &ancorae[n].z);
        }
        n++;
    }
    redde n;
}

/* locus vacuus ancorae proximus. FALSUM: nullus */
interior b32
_locum_quaerere (
    constans Inquisitio* q,
                    s32  genus,
                    s32* exitus,      /* x, y, z, punctum */
                 Ancora* spectat)
{
    Ancora ancorae[VIII];
       s32 n       = _ancoras_legere(q, genus, ancorae, VIII);
       s32 minima  = AMBITUS;
       s32 k;
       s32 a;
       s32 b;

    per (k = ZEPHYRUM; k < n; k++)
    {
        per (b = -AMBITUS; b <= AMBITUS; b += PASSUS)
        {
            per (a = -AMBITUS; a <= AMBITUS; a += PASSUS)
            {
                s32 d = _longitudo(a, b);
                s32 x = ancorae[k].x + a;
                s32 z = ancorae[k].z + b;
                s32 y = ancorae[k].y;
                s32 p;

                si (   d < AMBITUS_MINIMUS || d >= minima
                    || !_pavimentum(q, x, z, GRADUS_SUMMUS, &y)
                    || !_vacat(q, x, y, z))
                {
                    perge;
                }
                p = _punctum_vicinum(q, x, y, z);
                si (p < ZEPHYRUM)
                {
                    perge;
                }
                minima            = d;
                exitus[ZEPHYRUM]  = x;
                exitus[I]         = y;
                exitus[II]        = z;
                exitus[III]       = p;
                *spectat          = ancorae[k];
            }
        }
    }
    redde minima < AMBITUS;
}

interior s32
_caput_quaerere (
    constans Inquisitio* q,
  constans OppidumLocus* locus,
                    f32  x,
                    f32  z)
{
    f32 minima   = DEVERSORIA_PORTAE * DEVERSORIA_PORTAE;
    s32 optimum  = -I;
    s32 k;

    per (k = ZEPHYRUM; k < q->rete->punctorum; k++)
    {
        constans OppidumRetisPunctum* p = &q->rete->puncta[k];
                                 f32  mundi[III];
                                 f32  d;

        oppidum_retis_locus(locus, p->x, p->y, p->z, mundi);
        d = (mundi[ZEPHYRUM] - x) * (mundi[ZEPHYRUM] - x)
            + (mundi[II] - z) * (mundi[II] - z);
        si (d < minima)
        {
            minima   = d;
            optimum  = k;
        }
    }
    redde optimum;
}

interior b32
_loca_legere (
      AmbulatorDeversoria* d,
                  Piscina* piscina,
               Inquisitio* q,
    constans OppidumLocus* locus,
                      f32  x,
                      f32  z,
                      s32  numerus)
{
                   s32 caput = _caput_quaerere(q, locus, x, z);
                   s32 genus;
                   s32 inania  = ZEPHYRUM;
    StereometriaVector porta;

    si (caput < ZEPHYRUM)
    {
        redde FALSUM;
    }
    _distantias_computare(q, caput);
    porta       = oppidum_loci_in_oppidum(locus, stereometria_vector(x,
        0.0f, z));
    q->finis_x = (s32)(porta.x * (f32)U);
    q->finis_z = (s32)(porta.z * (f32)U);
    per (genus = ZEPHYRUM; d->numerus < numerus && inania
        < DEVERSORIORUM_GENERA; genus = (genus + I)
            % DEVERSORIORUM_GENERA)
    {
        Deversorium* e = &d->loca[d->numerus];
             Ancora  spectat;
                s32  situs[IV];
                s32  d_x;
                s32  d_z;
                f32  l;

        si (!_locum_quaerere(q, genus, situs, &spectat))
        {
            inania++;
            perge;
        }
        inania    = ZEPHYRUM;
        e->genus  = genus;
        si (!_viam_ducere(q, piscina, locus, e, situs[III],
            situs[ZEPHYRUM], situs[I], situs[II]))
        {
            redde FALSUM;
        }
        d_x = (spectat.x - situs[ZEPHYRUM]) * U;
        d_z = (spectat.z - situs[II]) * U;
        oppidum_loci_directionem(locus, &d_x, &d_z);
        l = (f32)sqrt((f64)d_x * (f64)d_x + (f64)d_z * (f64)d_z);
        e->d_x = l > 0.0f ? (f32)d_x / l : 0.0f;
        e->d_z = l > 0.0f ? (f32)d_z / l : 1.0f;
        q->lecta[q->lectorum][ZEPHYRUM] = situs[ZEPHYRUM];
        q->lecta[q->lectorum][I] = situs[II];
        q->lectorum++;
        d->numerus++;
    }
    redde VERUM;
}

b32
ambulator_deversoria_parare (
      AmbulatorDeversoria* d,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia,
                      f32  x,
                      f32  z,
                      s32  numerus)
{
     Inquisitio  q;
    OppidumRete* rete;
        Piscina* opus;
            b32  bene = FALSUM;

    si (!d)
    {
        redde FALSUM;
    }
    memset(d, ZEPHYRUM, magnitudo(*d));
    si (!piscina || !locus || !locus->oppidum)
    {
        redde FALSUM;
    }
    opus = piscina_generare_dynamicum("deversoria", I << XX);
    si (!opus)
    {
        redde FALSUM;
    }
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.o      = locus->oppidum;
    q.munia  = munia;
    rete     = oppidum_rete_struere(opus, q.o);
    q.rete   = rete;
    q.supellex  = oppidum_apparatum_struere(opus, q.o,
        oppidum_rete_nudum_struere(opus, q.o), NIHIL);
    si (rete && q.supellex)
    {
        q.distantiae  = (s32*)piscina_allocare_ordinatum(opus,
            (memoriae_index)(rete->punctorum + I) * magnitudo(s32), IV);
        q.priora      = (s32*)piscina_allocare_ordinatum(opus,
            (memoriae_index)(rete->punctorum + I) * magnitudo(s32), IV);
        bene = q.distantiae && q.priora && _loca_legere(d, piscina, &q,
            locus, x, z, numerus > (s32)DEVERSORIA_MAXIMA
                ? (s32)DEVERSORIA_MAXIMA : numerus);
    }
    si (!bene)
    {
        d->numerus = ZEPHYRUM;
    }
    piscina_destruere(opus);
    redde bene;
}


/* ==================================================
 * Situs
 * ================================================== */

vacuum
ambulator_deversorii_locus (
    constans Deversorium* d,
                     f32  iter,
         DeversoriiSitus* situs)
{
    constans DeversoriiPunctum* p;
                           s32  a = ZEPHYRUM;
                           s32  b;
                           f32  t;

    si (!d || !situs || d->punctorum < II)
    {
        redde;
    }
    p = d->puncta;
    b = d->punctorum - I;
    dum (b - a > I)
    {
        s32 m = (a + b) / II;

        si (p[m].iter <= iter)
        {
            a = m;
        }
        alioquin
        {
            b = m;
        }
    }
    t = p[b].iter > p[a].iter ? (iter - p[a].iter) / (p[b].iter
        - p[a].iter) : 0.0f;
    t             = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    situs->x      = p[a].x + (p[b].x - p[a].x) * t;
    situs->y      = p[a].y + (p[b].y - p[a].y) * t;
    situs->z      = p[a].z + (p[b].z - p[a].z) * t;
    situs->latus  = p[a].latus + (p[b].latus - p[a].latus) * t;
}
