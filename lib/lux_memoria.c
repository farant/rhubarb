/* lux_memoria.c - vide lux_memoria.h */

#include "lux_memoria.h"
#include <math.h>
#include <string.h>

#define RADII          128u
#define REPERCUSSIONES III
#define FORAS          0xFFFFFFFFu      /* radius caelum videt */
#define SOL            LUX_MEMORIAE_FOCI
#define CAELUM         (LUX_MEMORIAE_FOCI + I)
#define FONTIUM        (LUX_MEMORIAE_FOCI + II)
/* lucerna in cella sua et vicina stare potest (candelabrum, os furni) */
#define PROPE_FOCUM    1.8f

nomen structura {
    f32 locus[III];       /* medium faciei, paulum ante eam */
    f32 albedo[III];
    i32 facies;
} Facies;

structura LuxMemoria {
     constans LuxCellae* cellae;
           LuxReticulum  reticulum;
                    i32  explorantes;
                    i32  faciarum;
                 Facies* facies;
                    i32* ictus;        /* RADII per explorantem: index
                                        * faciei aut FORAS */
                    i8*  valet;        /* explorans in aere */
                    f32  directiones[RADII][III];
                    f32* lux;          /* III per faciem: exiens */
                    f32* directa;      /* I per faciem */
                    f32* fontes[FONTIUM];    /* XII per explorantem;
                                              * NIHIL: abest */
};

vacuum
lux_reticulum_ponere (
    constans f32* minimum,
    constans f32* maximum,
             f32  spatium,
    LuxReticulum* exitus)
{
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 via = maximum[j] - minimum[j];
        i32 n   = (i32)(via / spatium + 0.5f);

        n                  = n < II ? II : n;
        exitus->numeri[j]  = n;
        exitus->origo[j]   = minimum[j] + (via - (f32)(n - I) * spatium)
            * 0.5f;
    }
    exitus->spatium = spatium;
}

interior vacuum
_locus_explorantis (
    constans LuxReticulum* r,
                      i32  k,
                      f32* p)
{
    p[ZEPHYRUM]  = r->origo[ZEPHYRUM] + r->spatium
        * (f32)(k % r->numeri[ZEPHYRUM]);
    p[I]         = r->origo[I] + r->spatium
        * (f32)(k / r->numeri[ZEPHYRUM] % r->numeri[I]);
    p[II]        = r->origo[II] + r->spatium
        * (f32)(k / (r->numeri[ZEPHYRUM] * r->numeri[I]));
}

vacuum
lux_reticulum_legere (
    constans LuxReticulum* r,
             constans f32* numeri,
             constans f32* locus,
             constans f32* n,
                      f32* color)
{
    i32 basis[III];
    f32 f[III];
    f32 summa[LUX_MEMORIAE_NUMERI];
    i32 k;
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 g   = (locus[j] - r->origo[j]) / r->spatium + n[j] * 0.5f;
        f32 fin = (f32)(r->numeri[j] - I);

        g         = g > 0.0f ? (g < fin ? g : fin) : 0.0f;
        basis[j]  = (i32)g;
        basis[j]  = basis[j] < r->numeri[j] - II ? basis[j]
            : r->numeri[j] - II;
        f[j]      = g - (f32)basis[j];
    }
    memset(summa, ZEPHYRUM, magnitudo(summa));
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f32 pondus = (k & I ? f[ZEPHYRUM] : 1.0f - f[ZEPHYRUM])
            * (k & II ? f[I] : 1.0f - f[I])
            * (k & IV ? f[II] : 1.0f - f[II]);
        constans f32* q = numeri + LUX_MEMORIAE_NUMERI
            * (basis[ZEPHYRUM] + (k & I)
                + r->numeri[ZEPHYRUM] * (basis[I] + ((k >> I) & I)
                    + r->numeri[I] * (basis[II] + (k >> II))));

        per (j = ZEPHYRUM; j < LUX_MEMORIAE_NUMERI; j++)
        {
            summa[j] += q[j] * pondus;
        }
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 v = summa[j * IV] + summa[j * IV + I] * n[ZEPHYRUM]
            + summa[j * IV + II] * n[I] + summa[j * IV + III] * n[II];

        color[j] = v > 0.0f ? v : 0.0f;
    }
}

/* facies liberae cellarum plenarum. Redde: numerus */
interior i32
_facies_numerare (
    constans LuxCellae* c,
                Facies* facies,
                   i32* indices)
{
    i32 n = ZEPHYRUM;
    i32 cella;
    i32 k;
    i32 j;

    per (cella = ZEPHYRUM; cella < c->numeri[ZEPHYRUM] * c->numeri[I]
         * c->numeri[II]; cella++)
    {
        i32 q[III];

        si (!c->plenae[cella])
        {
            perge;
        }
        q[ZEPHYRUM]  = cella % c->numeri[ZEPHYRUM];
        q[I]         = cella / c->numeri[ZEPHYRUM] % c->numeri[I];
        q[II]        = cella / (c->numeri[ZEPHYRUM] * c->numeri[I]);
        per (k = ZEPHYRUM; k < VI; k++)
        {
            constans f32* normalis = lux_facies_normalis(k);
                     f32  p[III];
                     b32  intra = VERUM;

            per (j = ZEPHYRUM; j < III; j++)
            {
                s32 v = (s32)q[j] + (s32)normalis[j];

                intra  = intra && v >= ZEPHYRUM
                    && v < (s32)c->numeri[j];
                p[j]   = c->origo[j] + c->latus * ((f32)q[j] + 0.5f
                    + normalis[j] * 0.52f);
            }
            si (!intra || lux_cella_plena(c, p))
            {
                perge;
            }
            si (facies)
            {
                memcpy(facies[n].locus, p, magnitudo(p));
                memcpy(facies[n].albedo, c->albedo + cella * III,
                    III * magnitudo(f32));
                facies[n].facies           = k;
                indices[cella * VI + k]    = n;
            }
            n++;
        }
    }
    redde n;
}

/* lux directa faciei (cum luce alba) ex foco */
interior f32
_ex_foco (
    constans LuxCellae* c,
       constans Facies* f,
     constans LuxFocus* focus)
{
    constans f32* n = lux_facies_normalis(f->facies);
             f32  ad[III];
             f32  d = 0.0f;
             f32  cosinus = 0.0f;
             f32  q;
             f32  via;
             i32  j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        ad[j]    = focus->locus[j] - f->locus[j];
        d        += ad[j] * ad[j];
        cosinus  += ad[j] * n[j];
    }
    q = 1.0f - d / (focus->radius * focus->radius);
    si (q <= 0.0f || cosinus <= 0.0f)
    {
        redde 0.0f;
    }
    via = (f32)sqrt((f64)(d + 0.0001f));
    per (j = ZEPHYRUM; j < III; j++)
    {
        ad[j] /= via;
    }
    si (   via > PROPE_FOCUM * c->latus
        && lux_cellas_radius(c, f->locus, ad, via - PROPE_FOCUM
               * c->latus, NIHIL) == LUX_RADIUS_ICTUS)
    {
        redde 0.0f;
    }
    redde q * q / (0.35f + d) * (cosinus / via * 0.85f + 0.15f);
}

/* explorantes in solido lucem a vicinis validis sumunt, ne parietes
 * nigro misceantur */
interior vacuum
_solidos_implere (
    constans LuxMemoria* m,
                    f32* numeri)
{
    constans i32* n = m->reticulum.numeri;
             i32  k;

    per (k = ZEPHYRUM; k < m->explorantes; k++)
    {
        s32 q[III];
        s32 d[III];
        f32 pondera = 0.0f;
        f32* scopus = numeri + k * LUX_MEMORIAE_NUMERI;
        i32 j;

        si (m->valet[k])
        {
            perge;
        }
        q[ZEPHYRUM]  = (s32)(k % n[ZEPHYRUM]);
        q[I]         = (s32)(k / n[ZEPHYRUM] % n[I]);
        q[II]        = (s32)(k / (n[ZEPHYRUM] * n[I]));
        memset(scopus, ZEPHYRUM, LUX_MEMORIAE_NUMERI * magnitudo(f32));
        per (d[II] = -I; d[II] <= I; d[II]++)
        {
            per (d[I] = -I; d[I] <= I; d[I]++)
            {
                per (d[ZEPHYRUM] = -I; d[ZEPHYRUM] <= I; d[ZEPHYRUM]++)
                {
                    b32 intra = VERUM;
                    i32 vicinus;
                    f32 pondus;

                    per (j = ZEPHYRUM; j < III; j++)
                    {
                        intra = intra && q[j] + d[j] >= ZEPHYRUM
                            && q[j] + d[j] < (s32)n[j];
                    }
                    si (!intra)
                    {
                        perge;
                    }
                    vicinus = (i32)(q[ZEPHYRUM] + d[ZEPHYRUM])
                        + n[ZEPHYRUM] * ((i32)(q[I] + d[I])
                            + n[I] * (i32)(q[II] + d[II]));
                    si (!m->valet[vicinus])
                    {
                        perge;
                    }
                    pondus = 1.0f / (f32)(d[ZEPHYRUM] * d[ZEPHYRUM]
                        + d[I] * d[I] + d[II] * d[II]);
                    pondera += pondus;
                    per (j = ZEPHYRUM; j < LUX_MEMORIAE_NUMERI; j++)
                    {
                        scopus[j] += pondus
                            * numeri[vicinus * LUX_MEMORIAE_NUMERI + j];
                    }
                }
            }
        }
        si (pondera > 0.0f)
        {
            per (j = ZEPHYRUM; j < LUX_MEMORIAE_NUMERI; j++)
            {
                scopus[j] /= pondera;
            }
        }
    }
}

/* m->lux facierum (et caelum) in explorantes */
interior vacuum
_colligere (
    constans LuxMemoria* m,
                    f32  caelum,
                    f32* numeri)
{
    i32 k;
    i32 i;
    i32 j;

    per (k = ZEPHYRUM; k < m->explorantes; k++)
    {
        constans i32* ictus = m->ictus + k * RADII;
                 f32  s[LUX_MEMORIAE_NUMERI];

        si (!m->valet[k])
        {
            perge;
        }
        memset(s, ZEPHYRUM, magnitudo(s));
        per (i = ZEPHYRUM; i < RADII; i++)
        {
            constans f32* w = m->directiones[i];
                     f32  l[III];

            si (ictus[i] == FORAS)
            {
                si (caelum <= 0.0f)
                {
                    perge;
                }
                l[ZEPHYRUM] = l[I] = l[II] = caelum;
            }
            alioquin
            {
                memcpy(l, m->lux + ictus[i] * III, magnitudo(l));
            }
            per (j = ZEPHYRUM; j < III; j++)
            {
                s[j * IV]        += l[j];
                s[j * IV + I]    += l[j] * w[ZEPHYRUM];
                s[j * IV + II]   += l[j] * w[I];
                s[j * IV + III]  += l[j] * w[II];
            }
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            f32* q = s + j * IV;
            f32  v;

            q[ZEPHYRUM]  /= (f32)RADII;
            q[I]         *= 2.0f / (f32)RADII;
            q[II]        *= 2.0f / (f32)RADII;
            q[III]       *= 2.0f / (f32)RADII;
            /* ordo primus lucem negativam dare non debet */
            v = (f32)sqrt((f64)(q[I] * q[I] + q[II] * q[II]
                + q[III] * q[III]));
            si (v > q[ZEPHYRUM] && v > 0.0f)
            {
                v       = q[ZEPHYRUM] / v;
                q[I]    *= v;
                q[II]   *= v;
                q[III]  *= v;
            }
        }
        memcpy(numeri + k * LUX_MEMORIAE_NUMERI, s, magnitudo(s));
    }
    _solidos_implere(m, numeri);
}

/* m->directa et caelum per repercussiones in fontem */
interior b32
_fontem_computare (
    LuxMemoria* m,
           i32  fons,
           f32  caelum,
           i32  repercussiones)
{
    f32* numeri = m->fontes[fons];
    i32  k;
    i32  b;
    i32  j;

    si (!numeri)
    {
        redde FALSUM;
    }
    memset(numeri, ZEPHYRUM, m->explorantes * LUX_MEMORIAE_NUMERI
        * magnitudo(f32));
    per (b = ZEPHYRUM; b < repercussiones; b++)
    {
        per (k = ZEPHYRUM; k < m->faciarum; k++)
        {
            constans Facies* f = &m->facies[k];
                       f32  e[III];

            e[ZEPHYRUM] = e[I] = e[II] = 0.0f;
            si (b > ZEPHYRUM)
            {
                lux_reticulum_legere(&m->reticulum, numeri, f->locus,
                    lux_facies_normalis(f->facies), e);
            }
            per (j = ZEPHYRUM; j < III; j++)
            {
                m->lux[k * III + j] = f->albedo[j]
                    * (m->directa[k] + e[j]);
            }
        }
        _colligere(m, caelum, numeri);
    }
    redde VERUM;
}

b32
lux_memoriam_focum_renovare (
           LuxMemoria* m,
                  i32  index,
    constans LuxFocus* focus,
                  i32  repercussiones)
{
    i32 k;

    si (!m || !focus || index >= LUX_MEMORIAE_FOCI || !m->fontes[index])
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < m->faciarum; k++)
    {
        m->directa[k] = _ex_foco(m->cellae, &m->facies[k], focus);
    }
    redde _fontem_computare(m, index, 0.0f, repercussiones);
}

b32
lux_memoriam_solem_renovare (
      LuxMemoria* m,
    constans f32* ad_solem,
             i32  repercussiones)
{
    i32 k;

    si (!m || !ad_solem)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < m->faciarum; k++)
    {
        constans Facies* f = &m->facies[k];
          constans f32* n = lux_facies_normalis(f->facies);
                   f32  cosinus = n[ZEPHYRUM] * ad_solem[ZEPHYRUM]
                       + n[I] * ad_solem[I] + n[II] * ad_solem[II];

        m->directa[k] = cosinus > 0.0f && lux_cellas_radius(m->cellae,
            f->locus, ad_solem, 1.0e6f, NIHIL) == LUX_RADIUS_FORAS
            ? cosinus : 0.0f;
    }
    redde _fontem_computare(m, SOL, 0.0f, repercussiones);
}

/* radii cuiusque explorantis, semel */
interior vacuum
_radios_iacere (
      LuxMemoria* m,
    constans i32* indices)
{
    i32 k;
    i32 i;

    per (i = ZEPHYRUM; i < RADII; i++)
    {
        f64 y      = 1.0 - (2.0 * (f64)i + 1.0) / (f64)RADII;
        f64 r      = sqrt(1.0 - y * y);
        f64 angulus = 2.399963229728653 * (f64)i;

        m->directiones[i][ZEPHYRUM]  = (f32)(r * cos(angulus));
        m->directiones[i][I]         = (f32)y;
        m->directiones[i][II]        = (f32)(r * sin(angulus));
    }
    per (k = ZEPHYRUM; k < m->explorantes; k++)
    {
        f32 p[III];

        _locus_explorantis(&m->reticulum, k, p);
        m->valet[k] = (i8)(lux_cella_plena(m->cellae, p) ? ZEPHYRUM : I);
        per (i = ZEPHYRUM; i < RADII && m->valet[k]; i++)
        {
            LuxIctus ictus;

            m->ictus[k * RADII + i] = lux_cellas_radius(m->cellae, p,
                m->directiones[i], 1.0e6f, &ictus) == LUX_RADIUS_ICTUS
                ? indices[ictus.cella * VI + ictus.facies] : FORAS;
        }
    }
}

LuxMemoria*
lux_memoriam_creare (
                  Piscina* piscina,
       constans LuxCellae* cellae,
    constans LuxReticulum* reticulum,
      constans LuxPetitio* petitio)
{
    LuxMemoria* m;
           i32* indices;
           i32  omnes;
           i32  repercussiones;
           i32  k;
           b32  sol;

    si (   !piscina || !cellae || !reticulum || !petitio
        || petitio->focorum > LUX_MEMORIAE_FOCI)
    {
        redde NIHIL;
    }
    m = (LuxMemoria*)piscina_allocare_ordinatum(piscina, magnitudo(*m),
        VIII);
    si (!m)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->cellae       = cellae;
    m->reticulum    = *reticulum;
    m->explorantes  = reticulum->numeri[ZEPHYRUM] * reticulum->numeri[I]
        * reticulum->numeri[II];
    m->faciarum     = _facies_numerare(cellae, NIHIL, NIHIL);
    omnes           = cellae->numeri[ZEPHYRUM] * cellae->numeri[I]
        * cellae->numeri[II];
    m->facies  = (Facies*)piscina_allocare_ordinatum(piscina,
        (m->faciarum + I) * magnitudo(Facies), IV);
    indices    = (i32*)piscina_allocare_ordinatum(piscina,
        omnes * VI * magnitudo(i32), IV);
    m->ictus   = (i32*)piscina_allocare_ordinatum(piscina,
        m->explorantes * RADII * magnitudo(i32), IV);
    m->valet   = (i8*)piscina_allocare(piscina, m->explorantes);
    m->lux     = (f32*)piscina_allocare_ordinatum(piscina,
        (m->faciarum + I) * III * magnitudo(f32), IV);
    m->directa = (f32*)piscina_allocare_ordinatum(piscina,
        (m->faciarum + I) * magnitudo(f32), IV);
    si (   !m->facies || !indices || !m->ictus || !m->valet || !m->lux
        || !m->directa)
    {
        redde NIHIL;
    }
    sol = petitio->ad_solem[ZEPHYRUM] != 0.0f
        || petitio->ad_solem[I] != 0.0f || petitio->ad_solem[II] != 0.0f;
    per (k = ZEPHYRUM; k < FONTIUM; k++)
    {
        si (k < petitio->focorum || (k == SOL && sol) || k == CAELUM)
        {
            m->fontes[k] = (f32*)piscina_allocare_ordinatum(piscina,
                m->explorantes * LUX_MEMORIAE_NUMERI * magnitudo(f32),
                VIII);
            si (!m->fontes[k])
            {
                redde NIHIL;
            }
        }
    }
    (vacuum)_facies_numerare(cellae, m->facies, indices);
    _radios_iacere(m, indices);
    repercussiones = petitio->repercussiones ? petitio->repercussiones
        : REPERCUSSIONES;
    per (k = ZEPHYRUM; k < petitio->focorum; k++)
    {
        (vacuum)lux_memoriam_focum_renovare(m, k, &petitio->foci[k],
            repercussiones);
    }
    si (sol)
    {
        (vacuum)lux_memoriam_solem_renovare(m, petitio->ad_solem,
            repercussiones);
    }
    memset(m->directa, ZEPHYRUM, m->faciarum * magnitudo(f32));
    (vacuum)_fontem_computare(m, CAELUM, 1.0f, repercussiones);
    redde m;
}

vacuum
lux_memoriam_summare (
    constans LuxMemoria* m,
    constans LuxColores* colores,
                    f32* exitus)
{
    i32 fons;
    i32 k;

    si (!m || !colores || !exitus)
    {
        redde;
    }
    memset(exitus, ZEPHYRUM, m->explorantes * LUX_MEMORIAE_NUMERI
        * magnitudo(f32));
    per (fons = ZEPHYRUM; fons < FONTIUM; fons++)
    {
        constans f32* color = fons == SOL ? colores->sol
            : fons == CAELUM ? colores->caelum : colores->foci[fons];
        constans f32* q = m->fontes[fons];
                 f32  r = color[ZEPHYRUM];
                 f32  g = color[I];
                 f32  b = color[II];

        si (!q || (r == 0.0f && g == 0.0f && b == 0.0f))
        {
            perge;
        }
        per (k = ZEPHYRUM; k < m->explorantes * LUX_MEMORIAE_NUMERI;
             k += LUX_MEMORIAE_NUMERI)
        {
            exitus[k]         += r * q[k];
            exitus[k + I]     += r * q[k + I];
            exitus[k + II]    += r * q[k + II];
            exitus[k + III]   += r * q[k + III];
            exitus[k + IV]    += g * q[k + IV];
            exitus[k + V]     += g * q[k + V];
            exitus[k + VI]    += g * q[k + VI];
            exitus[k + VII]   += g * q[k + VII];
            exitus[k + VIII]  += b * q[k + VIII];
            exitus[k + IX]    += b * q[k + IX];
            exitus[k + X]     += b * q[k + X];
            exitus[k + XI]    += b * q[k + XI];
        }
    }
}

i32
lux_memoriae_explorantes (
    constans LuxMemoria* m)
{
    redde m ? m->explorantes : ZEPHYRUM;
}

i32
lux_memoriae_facies (
    constans LuxMemoria* m)
{
    redde m ? m->faciarum : ZEPHYRUM;
}
