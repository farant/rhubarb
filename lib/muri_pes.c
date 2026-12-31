/* muri_pes.c - vide muri_pes.h */

#include "muri_pes.h"
#include <math.h>
#include <string.h>

#define TENUE               1e-6
/* puncta lecta per locum */
#define PUNCTA_PER_LOCUM    IV
#define LINEAE              (MURI_STRATA + I)
/* pes infra humum, si vocans non dicit: pars ordinis */
#define MERSIO_ORDINARIA    0.5
#define INFINITUM           1e9

interior f64
_altum (
    constans MuriSegmentum* g,
                       s32  linea)
{
    hic_manens constans f64 PARTES[LINEAE] = { 0.0, 0.2, 0.8, 1.0 };

    redde g->crassitudo * PARTES[linea];
}

/* index primus ad vel ante s, et pars ad proximum. Puncta segmenti
 * eiusdem solum: ad angulum lineae interiores saliunt, et trans eum
 * media nihil significant */
interior s32
_punctum_ad (
    constans Murus* m,
               f64  s,
               f64* pars)
{
                 f64  summa  = m->via->summa;
    constans MuriVia* via    = m->via;
                 f64  passus  = summa / (f64)(m->humi_puncta
                     - I);
                 f64 t;
                 s32 i;
                 s32 j;

    si (m->clausus)
    {
        s -= summa * floor(s / summa);
    }
    t = s / summa * (f64)(m->humi_puncta - I);
    i = (s32)floor(t);
    i      = i < ZEPHYRUM ? ZEPHYRUM
        : (i > m->humi_puncta - II ? m->humi_puncta - II : i);
    per (j = ZEPHYRUM; j < via->numerus; j++)
    {
        constans MuriSegmentum* g = &via->segmenta[j];

        si (s >= g->s1 && j + I < via->numerus)
        {
            perge;
        }
        si (   (f64)i * passus < g->s0 - TENUE
            && (f64)(i + II) * passus < g->s1 + TENUE
            && i + II < m->humi_puncta)
        {
            i++;
        }
        /* punctum in fine ipso iam segmenti proximi est */
        alioquin si (   (f64)(i + I) * passus > g->s1 - TENUE
                     && (f64)(i - I) * passus > g->s0 - TENUE
                     && i > ZEPHYRUM && j + I < via->numerus)
        {
            i--;
        }
        frange;
    }
    *pars = t - (f64)i;
    redde i;
}

f64
muri_humus (
    constans Murus* m,
               s32  linea,
               f64  s)
{
    constans f64* y;
             f64  pars;
             s32  i;

    si (!m || !m->humi || linea < ZEPHYRUM || linea >= LINEAE)
    {
        redde -INFINITUM;
    }
    i = _punctum_ad(m, s, &pars);
    y = &m->humi[linea * m->humi_puncta + i];
    redde y[ZEPHYRUM] + (y[I] - y[ZEPHYRUM]) * pars;
}

interior f64
_minima (
    constans Murus* m,
               s32  stratum,
               f64  s)
{
    f64 a = muri_humus(m, stratum, s);
    f64 b = muri_humus(m, stratum + I, s);

    redde a < b ? a : b;
}

f64
muri_humus_infima (
    constans Murus* m,
               s32  stratum,
               f64  s0,
               f64  s1)
{
    f64 infima = INFINITUM;
    f64 passus;
    s32 linea;
    s32 i;

    si (!m || !m->humi || stratum < ZEPHYRUM || stratum >= MURI_STRATA)
    {
        redde -INFINITUM;
    }
    passus = m->via->summa / (f64)(m->humi_puncta - I);
    per (linea = stratum; linea <= stratum + I; linea++)
    {
        f64 y = muri_humus(m, linea, s0 + TENUE);
        f64 z = muri_humus(m, linea, s1 - TENUE);

        infima = y < infima ? y : infima;
        infima = z < infima ? z : infima;
        per (i = (s32)ceil(s0 / passus); (f64)i * passus < s1; i++)
        {
            y       = muri_humus(m, linea, (f64)i * passus);
            infima  = y < infima ? y : infima;
        }
        /* ad angulos: utrimque */
        per (i = ZEPHYRUM; i < m->via->numerus; i++)
        {
            f64 finis = m->via->segmenta[i].s1;

            si (finis > s0 && finis < s1)
            {
                y       = muri_humus(m, linea, finis - TENUE);
                z       = muri_humus(m, linea, finis + TENUE);
                infima  = y < infima ? y : infima;
                infima  = z < infima ? z : infima;
            }
        }
    }
    redde infima;
}

b32
muri_humum_legere (
                   Piscina* piscina,
                     Murus* m,
    constans MuriPraecepta* praecepta,
              MuriAltitudo  altitudo,
                    vacuum* datum)
{
    constans MuriVia* via;
                 s32  linea;
                 s32  i;
                 s32  j;

    si (!piscina || !m || !m->via || !praecepta || !altitudo)
    {
        redde FALSUM;
    }
    via             = m->via;
    m->humi_puncta  = m->loci * PUNCTA_PER_LOCUM + I;
    m->humi         = (f64*)piscina_conari_allocare(piscina,
        (memoriae_index)(m->humi_puncta * LINEAE) * magnitudo(f64));
    m->mersio       = praecepta->pes.mersio > 0.0
        ? praecepta->pes.mersio : m->ordo_altitudo * MERSIO_ORDINARIA;
    si (!m->humi)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < m->humi_puncta; i++)
    {
                           f64 s = via->summa * (f64)i
                               / (f64)(m->humi_puncta - I);
        constans MuriSegmentum* g = &via->segmenta[via->numerus - I];
                           f64  x;
                           f64  z;
                           f64  n_x;
                           f64  n_z;

        per (j = ZEPHYRUM; j < via->numerus; j++)
        {
            si (s < via->segmenta[j].s1)
            {
                g = &via->segmenta[j];
                frange;
            }
        }
        muri_in_via(g, s - g->s0, &x, &z, &n_x, &n_z);
        per (linea = ZEPHYRUM; linea < LINEAE; linea++)
        {
            f64 q = _altum(g, linea);
            f64 y = altitudo(datum, x + n_x * q, z + n_z * q);

            si (!(y > -INFINITUM && y < INFINITUM))
            {
                redde FALSUM;
            }
            m->humi[linea * m->humi_puncta + i] = y;
        }
    }
    redde VERUM;
}

vacuum
muri_pedem_ponere (
    Murus* m)
{
    s32 h;
    s32 k;
    s32 d;

    si (!m || !m->humi || !m->sectiones)
    {
        redde;
    }
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        f64 y0 = (f64)(m->basis + h) * m->ordo_altitudo;
        f64 y1 = y0 + m->ordo_altitudo;

        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            MuriSectio* q = &m->sectiones[h * m->loci + k];

            si (q->s1 <= q->s0)
            {
                perge;
            }
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                s32 c      = muri_cellula(m, h, k, d);
                f64 humus  = muri_humus_infima(m, d, q->s0, q->s1);

                si (m->status[c] == MURI_NULLA)
                {
                    perge;
                }
                m->status[c] = (i8)(y1 > humus + TENUE ? MURI_STANS
                    : MURI_SEPULTA);
                si (   humus - m->mersio > y0 || m->status[c]
                        == MURI_SEPULTA
                    || muri_humus(m, d, q->s0) - m->mersio > y0
                    || muri_humus(m, d, q->s1) - m->mersio > y0
                    || muri_humus(m, d + I, q->s0) - m->mersio > y0
                    || muri_humus(m, d + I, q->s1) - m->mersio > y0)
                {
                    q->mutata = VERUM;
                }
            }
        }
    }
}

vacuum
muri_partem_ad_humum (
    constans Murus* m,
               s32  stratum,
          MuriPars* pars)
{
    MuriPars r;
         f64 s0 = INFINITUM;
         f64 s1 = -INFINITUM;
         f64 a;
         f64 b;
         f64 infra = 0.0;
         f64 passus;
         s32 i;

    si (!m || !m->humi || !pars || pars->vertices < III)
    {
        redde;
    }
    per (i = ZEPHYRUM; i < pars->vertices; i++)
    {
        s0 = pars->s[i] < s0 ? pars->s[i] : s0;
        s1 = pars->s[i] > s1 ? pars->s[i] : s1;
    }
    /* recta inter fines, deorsum mota donec humum utriusque lineae
     * nusquam transeat */
    a       = _minima(m, stratum, s0 + TENUE);
    b       = _minima(m, stratum, s1 - TENUE);
    passus  = m->via->summa / (f64)(m->humi_puncta - I);
    per (i = (s32)ceil(s0 / passus); (f64)i * passus < s1; i++)
    {
        f64 s = (f64)i * passus;
        f64 y = _minima(m, stratum, s) - (a + (b - a) * (s - s0)
            / (s1 - s0));

        infra = y < infra ? y : infra;
    }
    a += infra - m->mersio;
    b += infra - m->mersio;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.cuneus    = pars->cuneus;
    r.residuum  = pars->residuum;
    per (i = ZEPHYRUM; i < pars->vertices; i++)
    {
        s32 j   = (i + I) % pars->vertices;
        f64 d0  = pars->y[i] - (a + (b - a) * (pars->s[i] - s0)
            / (s1 - s0));
        f64 d1  = pars->y[j] - (a + (b - a) * (pars->s[j] - s0)
            / (s1 - s0));

        si (d0 >= 0.0 && r.vertices < MURI_PARS_VERTICES)
        {
            r.s[r.vertices] = pars->s[i];
            r.y[r.vertices] = pars->y[i];
            /* latus a vertice hoc: aut idem, aut in humo est */
            r.latera[r.vertices]  = d0 > 0.0 || d1 > 0.0
                ? pars->latera[i] : (i8)MURI_LATUS_HUMI;
            r.vertices++;
        }
        si (   ((d0 > 0.0 && d1 < 0.0) || (d0 < 0.0 && d1 > 0.0))
            && r.vertices < MURI_PARS_VERTICES)
        {
            f64 t = d0 / (d0 - d1);

            r.s[r.vertices] = pars->s[i]
                + (pars->s[j] - pars->s[i]) * t;
            r.y[r.vertices] = pars->y[i]
                + (pars->y[j] - pars->y[i]) * t;
            /* exiens: sequitur latus humi */
            r.latera[r.vertices] = d0 > 0.0 ? (i8)MURI_LATUS_HUMI
                : pars->latera[i];
            r.vertices++;
        }
    }
    si (r.vertices < III)
    {
        r.vertices = ZEPHYRUM;
    }
    *pars = r;
}
