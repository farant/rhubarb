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
/* explorantes per axem (lineae in acervo transcribuntur) */
#define LINEA_MAXIMA   512u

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
                    i32* proximi;      /* lux_reticulum_proximos */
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
        f32 via  = maximum[j] - minimum[j];
        i32 n    = (i32)(via / spatium + 0.5f);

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

/* idem ac ordo.umbrator: ordo primus non linearis (Geomerics), qui
 * lucem negativam numquam dat et directam fere veram */
interior f32
_ordinem_legere (
    constans f32* q,
    constans f32* n)
{
    f32 r = (f32)sqrt((f64)(q[I] * q[I] + q[II] * q[II]
        + q[III] * q[III]));
    f32 k;
    f32 a;
    f32 u;

    si (!(q[ZEPHYRUM] > 1.0e-8f))
    {
        redde 0.0f;
    }
    k = r / q[ZEPHYRUM];
    k = k < 1.0f ? k : 1.0f;
    a = (1.0f - k) / (1.0f + k);
    u  = r > 1.0e-9f ? 0.5f + 0.5f * (q[I] * n[ZEPHYRUM] + q[II] * n[I]
        + q[III] * n[II]) / r : 0.5f;
    u  = u > 0.0f ? u : 0.0f;
    redde q[ZEPHYRUM] * (a + (1.0f - a) * (2.0f + 2.0f * k)
        * (f32)pow((f64)u, (f64)(1.0f + 2.0f * k)));
}

vacuum
lux_reticulum_legere (
    constans LuxReticulum* r,
             constans i32* proximi,
             constans f32* numeri,
             constans f32* locus,
             constans f32* n,
                      f32* color)
{
    i32 basis[III];
    f32 f[III];
    f32 summa[LUX_MEMORIAE_NUMERI];
    f32 pondera = 0.0f;
    i32 k;
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 g    = (locus[j] - r->origo[j]) / r->spatium + n[j] * 0.5f;
        f32 fin  = (f32)(r->numeri[j] - I);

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
                 i32 e = basis[ZEPHYRUM] + (k & I)
                     + r->numeri[ZEPHYRUM] * (basis[I] + ((k >> I) & I)
                         + r->numeri[I] * (basis[II] + (k >> II)));
        constans f32* q = numeri + LUX_MEMORIAE_NUMERI * e;

        si (proximi && proximi[e] != e)
        {
            pondus *= LUX_PONDUS_SOLIDI;
        }
        pondera += pondus;
        per (j = ZEPHYRUM; j < LUX_MEMORIAE_NUMERI; j++)
        {
            summa[j] += q[j] * pondus;
        }
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        color[j] = _ordinem_legere(summa + j * IV, n)
            / (pondera > 0.001f ? pondera : 0.001f);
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
                facies[n].facies         = k;
                indices[cella * VI + k]  = n;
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
             f32  d        = 0.0f;
             f32  cosinus  = 0.0f;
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

/* quadratum distantiae inter locos reticuli, gressibus integris */
interior i32
_quadratum_viae (
    constans i32* n,
             i32  a,
             i32  b)
{
    s32 x = (s32)(a % n[ZEPHYRUM]) - (s32)(b % n[ZEPHYRUM]);
    s32 y = (s32)(a / n[ZEPHYRUM] % n[I]) - (s32)(b / n[ZEPHYRUM]
        % n[I]);
    s32 z = (s32)(a / (n[ZEPHYRUM] * n[I])) - (s32)(b / (n[ZEPHYRUM]
        * n[I]));

    redde (i32)(x * x + y * y + z * z);
}

/* AXIS UNUS: quisque explorans ex linea sua (@primus, @passus, @longa)
 * optimum legit inter eos quos axes priores ibi posuerunt. A medio
 * utrimque itur; desinitur cum sola via in linea iam longior est */
interior vacuum
_lineam_proximorum (
    constans i32* n,
             i32* proximi,
             i32  primus,
             i32  passus,
             i32  longa)
{
    i32 linea[LINEA_MAXIMA];
    i32 k;

    per (k = ZEPHYRUM; k < longa; k++)
    {
        linea[k] = proximi[primus + k * passus];
    }
    per (k = ZEPHYRUM; k < longa; k++)
    {
        i32 locus    = primus + k * passus;
        i32 optimus  = FORAS;
        i32 minima   = 0xFFFFFFFFu;
        i32 t;

        per (t = ZEPHYRUM; t < longa && t * t <= minima; t++)
        {
            i32 latus;

            per (latus = ZEPHYRUM; latus < (t ? II : I); latus++)
            {
                i32 q;
                i32 d;

                si (latus == ZEPHYRUM ? t > k : k + t >= longa)
                {
                    perge;
                }
                q = linea[latus == ZEPHYRUM ? k - t : k + t];
                si (q == FORAS)
                {
                    perge;
                }
                d = _quadratum_viae(n, locus, q);
                si (d < minima || (d == minima && q < optimus))
                {
                    minima   = d;
                    optimus  = q;
                }
            }
        }
        proximi[locus] = optimus;
    }
}

/* Axis post axem (x, y, z): quisque optimum lineae suae ex optimis axium
 * priorum eligit, ergo post ultimum verum proximum habet (par: index
 * minor). Labor fere linearis est etiam ubi collis totus solidus est:
 * per testas cubicas C ms et ultra petebat */
i32
lux_reticulum_proximos (
       constans LuxCellae* cellae,
    constans LuxReticulum* r,
                      i32* proximi)
{
    constans i32* n       = r->numeri;
             i32  omnes   = n[ZEPHYRUM] * n[I] * n[II];
             i32  validi  = ZEPHYRUM;
             i32  k;

    per (k = ZEPHYRUM; k < omnes; k++)
    {
        f32 p[III];

        _locus_explorantis(r, k, p);
        proximi[k]  = lux_cella_plena(cellae, p) ? FORAS : k;
        validi      += proximi[k] == k ? I : ZEPHYRUM;
    }
    si (   validi == ZEPHYRUM || n[ZEPHYRUM] > LINEA_MAXIMA
        || n[I] > LINEA_MAXIMA || n[II] > LINEA_MAXIMA)
    {
        per (k = ZEPHYRUM; k < omnes; k++)
        {
            proximi[k] = proximi[k] == k ? k : ZEPHYRUM;
        }
        redde validi;
    }
    per (k = ZEPHYRUM; k < n[I] * n[II]; k++)
    {
        _lineam_proximorum(n, proximi, k * n[ZEPHYRUM], I, n[ZEPHYRUM]);
    }
    per (k = ZEPHYRUM; k < n[ZEPHYRUM] * n[II]; k++)
    {
        _lineam_proximorum(n, proximi, k % n[ZEPHYRUM]
            + k / n[ZEPHYRUM] * n[ZEPHYRUM] * n[I], n[ZEPHYRUM], n[I]);
    }
    per (k = ZEPHYRUM; k < n[ZEPHYRUM] * n[I]; k++)
    {
        _lineam_proximorum(n, proximi, k, n[ZEPHYRUM] * n[I], n[II]);
    }
    redde validi;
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

        si (m->proximi[k] != k)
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
            s[j * IV]        /= (f32)RADII;
            s[j * IV + I]    /= (f32)RADII;
            s[j * IV + II]   /= (f32)RADII;
            s[j * IV + III]  /= (f32)RADII;
        }
        memcpy(numeri + k * LUX_MEMORIAE_NUMERI, s, magnitudo(s));
    }
    per (k = ZEPHYRUM; k < m->explorantes; k++)
    {
        si (m->proximi[k] != k)
        {
            memcpy(numeri + k * LUX_MEMORIAE_NUMERI, numeri
                + m->proximi[k] * LUX_MEMORIAE_NUMERI,
                LUX_MEMORIAE_NUMERI * magnitudo(f32));
        }
    }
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
                lux_reticulum_legere(&m->reticulum, m->proximi, numeri,
                    f->locus,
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
        f64 y        = 1.0 - (2.0 * (f64)i + 1.0) / (f64)RADII;
        f64 r        = sqrt(1.0 - y * y);
        f64 angulus  = 2.399963229728653 * (f64)i;

        m->directiones[i][ZEPHYRUM]  = (f32)(r * cos(angulus));
        m->directiones[i][I]         = (f32)y;
        m->directiones[i][II]        = (f32)(r * sin(angulus));
    }
    per (k = ZEPHYRUM; k < m->explorantes; k++)
    {
        f32 p[III];

        _locus_explorantis(&m->reticulum, k, p);
        per (i = ZEPHYRUM; i < RADII && m->proximi[k] == k; i++)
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
    m->cellae     = cellae;
    m->reticulum  = *reticulum;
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
    m->proximi = (i32*)piscina_allocare_ordinatum(piscina,
        m->explorantes * magnitudo(i32), IV);
    m->lux     = (f32*)piscina_allocare_ordinatum(piscina,
        (m->faciarum + I) * III * magnitudo(f32), IV);
    m->directa = (f32*)piscina_allocare_ordinatum(piscina,
        (m->faciarum + I) * magnitudo(f32), IV);
    si (   !m->facies || !indices || !m->ictus || !m->proximi || !m->lux
        || !m->directa)
    {
        redde NIHIL;
    }
    sol = petitio->ad_solem[ZEPHYRUM] != 0.0f
        || petitio->ad_solem[I] != 0.0f
        || petitio->ad_solem[II] != 0.0f;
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
    (vacuum)lux_reticulum_proximos(cellae, reticulum, m->proximi);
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
