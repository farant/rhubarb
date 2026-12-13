/* auris_pictura.c - pictura auris: unda, spectrogramma, axes
 * (auris_pictura.h; spec IV.4; planum T9)
 *
 * DISPOSITIO (coordinatae locales coetus "auris:pictura" sectionis):
 *   margo sinister  tituli frequentiae ("100" "1k" "10k") cum notis
 *   supra           coetus "auris:unda": unda minima/maxima per
 *                   columnam, involucrum rms superpositum, initia ut
 *                   notae in margine summo et imo
 *   infra           imago spectrogrammatis (pixellum per pixellum
 *                   areae: rasterizator imagines NON extendit), lineae
 *                   interruptae ad 100, 1k, 10k, via altitudinis ubi
 *                   vocalis
 *   margo dexter    coetus "auris:scala": scala colorum, ordo per
 *                   pixellum
 *   ima             axis temporis in s, fons 6x8
 *
 * SCALA dB: summum = maximum spectrogrammatis (non infra silentium
 * -60, ne silentium clarum fiat), ambitus XC dB. Colores per puncta
 * scalae quorum luminositas STRICTE crescit; interpolatio linearis in
 * RGB luminositatem linearem servat, ergo scala tota monotona.
 */
#include "auris_pictura.h"
#include "delineare_mandata.h"
#include "tabula_pixelorum.h"
#include "imago_png.h"
#include "internamentum.h"
#include "color.h"
#include "fons.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define MARGO_SINISTER    XXX
#define MARGO_DEXTER      XVI
#define MARGO_SUPERIOR    IV
#define MARGO_INFERIOR    XIV
#define INTERVALLUM       IV
#define LATITUDO_SCALAE   VI
#define AMBITUS_DB        90.0
#define SPATIUM_TITULORUM LXX

/* puncta scalae colorum: luminositas (0.2126 R + 0.7152 G + 0.0722 B)
 * 0, 22, 53, 108, 184, 252 - stricte crescens */
#define PUNCTA_SCALAE VI
hic_manens constans f64 SCALA_COLORUM[PUNCTA_SCALAE][III] = {
    {   0.0,   0.0,   0.0 },
    {  40.0,  10.0,  90.0 },
    { 150.0,  20.0, 100.0 },
    { 230.0,  80.0,  20.0 },
    { 250.0, 180.0,  30.0 },
    { 255.0, 255.0, 220.0 }
};

/* gradus temporis (s) inter titulos */
#define GRADUS_NUMERUS XV
hic_manens constans f64 GRADUS_TEMPORIS[GRADUS_NUMERUS] = {
    0.01, 0.02, 0.05, 0.1, 0.2, 0.5, 1.0, 2.0, 5.0, 10.0, 15.0, 30.0,
    60.0, 120.0, 300.0 };

hic_manens constans f64 FREQUENTIAE_LINEARUM[III] = {
    100.0, 1000.0, 10000.0 };
hic_manens constans character* TITULI_LINEARUM[III] = {
    "100", "1k", "10k" };


/* ==================================================
 * Auxilia
 * ================================================== */

interior ColorMandati
_color (
    i32 r,
    i32 g,
    i32 b)
{
    ColorMandati c;

    c.genus = COLOR_MANDATI_RGBA;
    c.valor = (i32)color_ad_pixelum(color_ex_rgba((i8)r, (i8)g, (i8)b,
                                                  (i8)CCLV));
    redde c;
}

interior Fines
_fines (
    s32 x,
    s32 y,
    s32 latitudo,
    s32 altitudo)
{
    Fines f;

    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo;
    f.altitudo  = altitudo;
    redde f;
}

interior vacuum
_linea (
         Mandata* m,
             s32  x0,
             s32  y0,
             s32  x1,
             s32  y1,
    ColorMandati  color)
{
    Punctum a;
    Punctum b;

    a.x = x0;
    a.y = y0;
    b.x = x1;
    b.y = y1;
    mandata_linea(m, a, b, I, color);
}

/* textus ex buffer (mandata_textus copiat) */
interior vacuum
_textus (
                Mandata* m,
                    s32  x,
                    s32  y,
     constans character* s,
           ColorMandati  color)
{
    chorda c;

    c.mensura  = (i32)strlen(s);
    c.datum    = (i8*)(memoriae_index)s;
    mandata_textus(m, x, y, c, FONS_PARVUS, color);
}

/* v in [0, 1] -> r, g, b per puncta scalae */
interior vacuum
_colorem_scalae (
    f64  v,
     i8* rgb)
{
    f64 s;
    s32 k;
    f64 u;
    s32 j;

    si (v < 0.0 || v != v)
    {
        v = 0.0;
    }
    si (v > 1.0)
    {
        v = 1.0;
    }
    s = v * (f64)(PUNCTA_SCALAE - I);
    k = (s32)s;
    si (k >= PUNCTA_SCALAE - I)
    {
        k = PUNCTA_SCALAE - II;
    }
    u = s - (f64)k;
    per (j = ZEPHYRUM; j < III; j++)
    {
        rgb[j] = (i8)(SCALA_COLORUM[k][j] * (1.0 - u)
                      + SCALA_COLORUM[k + I][j] * u + 0.5);
    }
}

/* y locale frequentiae in axe log (0 = summum areae) */
interior f64
_y_frequentiae (
    constans AurisAnalysis* a,
                       f64  frequentia,
                       s32  altitudo)
{
    f64 u = log(frequentia / (f64)a->frequentia_infima)
        / log((f64)a->frequentia_suprema / (f64)a->frequentia_infima);

    redde (f64)altitudo * (1.0 - u);
}

/* tabulae [t0, t1) columnae px ex latitudine */
interior vacuum
_tabulae_columnae (
    s32  px,
    s32  latitudo,
    s32  tabulae,
    s32* t0,
    s32* t1)
{
    *t0 = (s32)((f64)px * (f64)tabulae / (f64)latitudo);
    *t1 = (s32)((f64)(px + I) * (f64)tabulae / (f64)latitudo);
    si (*t0 >= tabulae)
    {
        *t0 = tabulae - I;
    }
    si (*t1 <= *t0)
    {
        *t1 = *t0 + I;
    }
}


/* ==================================================
 * Spectrogramma ut imago
 * ================================================== */

interior f64
_summum_db (
    constans AurisAnalysis* a)
{
    f64 summum = (f64)AURIS_SILENTIUM_DBFS;
    i32 k;
    i32 n = a->tabularum_numerus * a->ordines;

    si (a->spectrogramma == NIHIL)
    {
        redde summum;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        f64 v = (f64)a->spectrogramma[k];

        si (v == v && v > summum)
        {
            summum = v;
        }
    }
    redde summum;
}

/* valor ordinis interpolatus ad u (0 = infima, 1 = suprema) */
interior f64
_valor_ordinis (
    constans AurisAnalysis* a,
                       s32  tabula,
                       f64  u)
{
             f64  rf = u * (f64)a->ordines - 0.5;
             s32  r0;
             f64  w;
             f64  v0;
             f64  v1;
    constans f32* ordo = a->spectrogramma
        + (memoriae_index)tabula * a->ordines;

    si (rf <= 0.0)
    {
        redde (f64)ordo[ZEPHYRUM];
    }
    r0 = (s32)rf;
    si (r0 >= (s32)a->ordines - I)
    {
        redde (f64)ordo[a->ordines - I];
    }
    w   = rf - (f64)r0;
    v0  = (f64)ordo[r0];
    v1  = (f64)ordo[r0 + I];
    redde v0 * (1.0 - w) + v1 * w;
}

interior Imago*
_spectrogramma_pingere (
    constans AurisAnalysis* a,
                       s32  latitudo,
                       s32  altitudo,
                   Piscina* piscina)
{
    Imago* s;
      f64  summum;
      f64  fundum;
      s32  px;
      s32  py;
      s32  t;
      s32  t0;
      s32  t1;
      s32  tabulae = (s32)a->tabularum_numerus;
       i8* p;

    s = (Imago*)piscina_allocare(piscina, magnitudo(Imago));
    si (s == NIHIL)
    {
        redde NIHIL;
    }
    s->latitudo = (i32)latitudo;
    s->altitudo = (i32)altitudo;
    s->pixela   = (i8*)piscina_allocare(piscina,
        (memoriae_index)latitudo
                      * (memoriae_index)altitudo * IV);
    si (s->pixela == NIHIL)
    {
        redde NIHIL;
    }
    summum = _summum_db(a);
    fundum = summum - AMBITUS_DB;
    per (px = ZEPHYRUM; px < latitudo; px++)
    {
        si (tabulae > ZEPHYRUM && a->spectrogramma != NIHIL)
        {
            _tabulae_columnae(px, latitudo, tabulae, &t0, &t1);
        }
        alioquin
        {
            t0 = t1 = ZEPHYRUM;
        }
        per (py = ZEPHYRUM; py < altitudo; py++)
        {
            f64 u = ((f64)(altitudo - py) - 0.5) / (f64)altitudo;
            f64 v = fundum;

            /* tabulae plures in columna: maximum (transientes) */
            per (t = t0; t < t1; t++)
            {
                f64 w = _valor_ordinis(a, t, u);

                si (w > v)
                {
                    v = w;
                }
            }
            p = s->pixela
                + ((memoriae_index)py * (memoriae_index)latitudo
                             + (memoriae_index)px) * IV;
            _colorem_scalae((v - fundum) / AMBITUS_DB, p);
            p[III] = (i8)CCLV;
        }
    }
    redde s;
}


/* ==================================================
 * Partes picturae
 * ================================================== */

interior vacuum
_undam_pingere (
    constans AurisAnalysis* a,
                   Mandata* m,
                     Fines  f)
{
    s32 medium    = f.altitudo / II;
    f64 dimidium  = (f64)(f.altitudo / II - I);
    s32 tabulae   = (s32)a->tabularum_numerus;
    s32 px;
    s32 t;
    s32 t0;
    s32 t1;
    s32 prior_y = ZEPHYRUM;
    s32 k;
    i32 c;

    c = mandata_coetus_incipere(m, f, VERUM, ZEPHYRUM, ZEPHYRUM, I,
                                chorda_ex_literis("auris:unda",
                                                  m->piscina));
    mandata_rectangulum(m, _fines(ZEPHYRUM, ZEPHYRUM, f.latitudo,
                                  f.altitudo),
                        _color(XXIV, XXIV, XXX), VERUM);
    _linea(m, ZEPHYRUM, medium, f.latitudo - I, medium,
           _color(LX, LX, LXX));
    si (   tabulae > ZEPHYRUM && a->unda_minima != NIHIL
        && a->unda_maxima != NIHIL)
    {
        per (px = ZEPHYRUM; px < f.latitudo; px++)
        {
            f64 imum    = 1.0;
            f64 summum  = -1.0;
            f64 rms     = 0.0;
            s32 y_rms;

            _tabulae_columnae(px, f.latitudo, tabulae, &t0, &t1);
            per (t = t0; t < t1; t++)
            {
                f64 r = pow(10.0, (f64)a->tabulae[t].rms_dbfs / 20.0);

                imum   = (f64)a->unda_minima[t] < imum
                       ? (f64)a->unda_minima[t] : imum;
                summum = (f64)a->unda_maxima[t] > summum
                       ? (f64)a->unda_maxima[t] : summum;
                rms    = r > rms ? r : rms;
            }
            imum    = imum < -1.0 ? -1.0 : imum;
            summum  = summum > 1.0 ? 1.0 : summum;
            si (summum < imum)
            {
                summum = imum = 0.0;
            }
            _linea(m, px, medium - (s32)(summum * dimidium + 0.5), px,
                   medium - (s32)(imum * dimidium - 0.5),
                   _color(LXXX, CXL, CCX));
            rms    = rms > 1.0 ? 1.0 : rms;
            y_rms  = (s32)(rms * dimidium + 0.5);
            si (px > ZEPHYRUM)
            {
                _linea(m, px - I, medium - prior_y, px, medium - y_rms,
                       _color(CCXXX, CCXX, CL));
                _linea(m, px - I, medium + prior_y, px, medium + y_rms,
                       _color(CCXXX, CCXX, CL));
            }
            prior_y = y_rms;
        }
    }
    /* initia: notae in margine summo et imo */
    si (a->duratio > 0.0f)
    {
        per (k = ZEPHYRUM; k < (s32)a->initiorum_numerus; k++)
        {
            s32 x = (s32)((f64)f.latitudo * (f64)a->initia[k]
                          / (f64)a->duratio);

            x = x >= f.latitudo ? f.latitudo - I : (x < 0 ? 0 : x);
            _linea(m, x, ZEPHYRUM, x, V, _color(CCLV, CXL, XL));
            _linea(m, x, f.altitudo - VI, x, f.altitudo - I,
                   _color(CCLV, CXL, XL));
        }
    }
    mandata_coetus_finire(m, c);
}

interior vacuum
_scalam_pingere (
    Mandata* m,
      Fines  f)
{
    s32 y;
    i32 c;
     i8 rgb[III];

    c = mandata_coetus_incipere(m, f, FALSUM, ZEPHYRUM, ZEPHYRUM, I,
                                chorda_ex_literis("auris:scala",
                                                  m->piscina));
    per (y = ZEPHYRUM; y < f.altitudo; y++)
    {
        f64 v = f.altitudo > I
              ? (f64)(f.altitudo - I - y) / (f64)(f.altitudo - I) : 1.0;

        _colorem_scalae(v, rgb);
        mandata_rectangulum(m, _fines(ZEPHYRUM, y, f.latitudo, I),
                            _color((i32)rgb[ZEPHYRUM], (i32)rgb[I],
                                   (i32)rgb[II]),
                            VERUM);
    }
    mandata_coetus_finire(m, c);
}

/* lineae interruptae, notae, tituli frequentiae; via altitudinis */
interior vacuum
_frequentias_pingere (
    constans AurisAnalysis* a,
                   Mandata* m,
                     Fines  f)
{
    ColorMandati titulus  = _color(CC, CC, CC);
    ColorMandati linea    = _color(CXL, CXL, CXL);
    ColorMandati via      = _color(LX, CCXXX, CCXXX);
             s32 k;
             s32 x;
             s32 px;
             s32 t0;
             s32 t1;
             s32 prior_y = -I;
             s32 tabulae = (s32)a->tabularum_numerus;

    per (k = ZEPHYRUM; k < III; k++)
    {
        f64 fr = FREQUENTIAE_LINEARUM[k];
        s32 y;
        s32 ty;

        si (   fr < (f64)a->frequentia_infima
            || fr > (f64)a->frequentia_suprema)
        {
            perge;
        }
        y = f.y + (s32)_y_frequentiae(a, fr, f.altitudo);
        y = y >= f.y + f.altitudo ? f.y + f.altitudo - I : y;
        _linea(m, f.x - IV, y, f.x - I, y, titulus);
        per (x = ZEPHYRUM; x + I < f.latitudo; x += VIII)
        {
            _linea(m, f.x + x, y, f.x + x + I, y, linea);
        }
        ty = y - IV < ZEPHYRUM ? ZEPHYRUM : y - IV;
        _textus(m, f.x - VI - (s32)strlen(TITULI_LINEARUM[k]) * VI, ty,
                TITULI_LINEARUM[k], titulus);
    }
    /* via altitudinis ubi vocalis */
    per (px = ZEPHYRUM; px < f.latitudo && tabulae > ZEPHYRUM; px++)
    {
        constans AurisTabula* b;
                         f64  alt;
                         s32  y;

        _tabulae_columnae(px, f.latitudo, tabulae, &t0, &t1);
        b   = &a->tabulae[(t0 + t1) / II < tabulae ? (t0 + t1) / II
                                                    : t0];
        alt = (f64)b->altitudo;
        si (   !b->vocalis || alt < (f64)a->frequentia_infima
            || alt > (f64)a->frequentia_suprema)
        {
            prior_y = -I;
            perge;
        }
        y = f.y + (s32)_y_frequentiae(a, alt, f.altitudo);
        y = y >= f.y + f.altitudo ? f.y + f.altitudo - I : y;
        si (   prior_y >= ZEPHYRUM
            && (y - prior_y < XX && prior_y - y < XX))
        {
            _linea(m, f.x + px - I, prior_y, f.x + px, y, via);
        }
        alioquin
        {
            _linea(m, f.x + px, y, f.x + px, y, via);
        }
        prior_y = y;
    }
}

/* axis temporis sub area f, in latitudine tota w */
interior vacuum
_tempus_pingere (
    constans AurisAnalysis* a,
                   Mandata* m,
                     Fines  f,
                       s32  w)
{
    ColorMandati color   = _color(CC, CC, CC);
             f64 gradus  = GRADUS_TEMPORIS[GRADUS_NUMERUS - I];
             s32 k;
             s32 decimales;
             s32 y = f.y + f.altitudo;
       character titulus[XXXII];

    si (a->duratio <= 0.0f)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < GRADUS_NUMERUS; k++)
    {
        si ((f64)f.latitudo * GRADUS_TEMPORIS[k] / (f64)a->duratio
            >= (f64)SPATIUM_TITULORUM)
        {
            gradus = GRADUS_TEMPORIS[k];
            frange;
        }
    }
    decimales = gradus < 0.1 - 1e-9 ? II : (gradus < 1.0 - 1e-9 ? I
                                                                : 0);
    per (k = ZEPHYRUM; (f64)k * gradus <= (f64)a->duratio + gradus
                                          * 1e-3; k++)
    {
        f64 t = (f64)k * gradus;
        s32 x = f.x + (s32)((f64)f.latitudo * t / (f64)a->duratio);
        s32 lx;
        s32 lat;

        x = x >= f.x + f.latitudo ? f.x + f.latitudo - I : x;
        _linea(m, x, y, x, y + II, color);
        sprintf(titulus, "%.*f", (int)decimales, t);
        lat  = (s32)strlen(titulus) * VI;
        lx   = x - lat / II;
        lx   = lx + lat > w ? w - lat : lx;
        lx   = lx < ZEPHYRUM ? ZEPHYRUM : lx;
        _textus(m, lx, y + IV, titulus, color);
    }
}


/* ==================================================
 * Publicae
 * ================================================== */

Imago*
auris_picturam_componere (
    constans AurisAnalysis* analysis,
                     Fines  fines,
                   Mandata* mandata,
                   Piscina* piscina)
{
      Imago* s;
        s32  w;
        s32  h;
        s32  unda_h;
      Fines  unda;
      Fines  area;
        i32  c;

    si (analysis == NIHIL || mandata == NIHIL || piscina == NIHIL)
    {
        redde NIHIL;
    }
    w = fines.latitudo;
    h = fines.altitudo;
    c = mandata_coetus_incipere(mandata, fines, VERUM, ZEPHYRUM,
                                ZEPHYRUM, I,
                                chorda_ex_literis("auris:pictura",
                                                  piscina));
    mandata_rectangulum(mandata, _fines(ZEPHYRUM, ZEPHYRUM, w, h),
                        _color(XIV, XIV, XVIII), VERUM);
    unda_h = (h - MARGO_SUPERIOR - MARGO_INFERIOR - INTERVALLUM) / V;
    unda   = _fines(MARGO_SINISTER, MARGO_SUPERIOR,
                    w - MARGO_SINISTER - MARGO_DEXTER, unda_h);
    area   = _fines(MARGO_SINISTER, unda.y + unda_h + INTERVALLUM,
                    unda.latitudo, ZEPHYRUM);
    area.altitudo = h - MARGO_INFERIOR - area.y;

    /* fines nimis parvi: fundum solum, imago vacua */
    si (area.latitudo < XVI || area.altitudo < XVI || unda_h < IV)
    {
        mandata_coetus_finire(mandata, c);
        s = (Imago*)piscina_allocare(piscina, magnitudo(Imago));
        si (s != NIHIL)
        {
            s->pixela    = NIHIL;
            s->latitudo  = ZEPHYRUM;
            s->altitudo  = ZEPHYRUM;
        }
        redde s;
    }
    s = _spectrogramma_pingere(analysis, area.latitudo, area.altitudo,
                               piscina);
    si (s == NIHIL)
    {
        mandata_coetus_finire(mandata, c);
        redde NIHIL;
    }
    _undam_pingere(analysis, mandata, unda);
    mandata_imago(mandata,
        chorda_ex_literis(AURIS_FONS_SPECTROGRAMMATIS,
                                             piscina),
                  area);
    _frequentias_pingere(analysis, mandata, area);
    _scalam_pingere(mandata, _fines(w - MARGO_DEXTER + V, area.y,
                                    LATITUDO_SCALAE, area.altitudo));
    _tempus_pingere(analysis, mandata, area, w);
    mandata_coetus_finire(mandata, c);
    redde s;
}

constans Imago*
auris_imago_fons (
    chorda  provenientia,
    vacuum* ctx)
{
    si (!chorda_aequalis_literis(provenientia,
                                 AURIS_FONS_SPECTROGRAMMATIS))
    {
        redde NIHIL;
    }
    redde (constans Imago*)ctx;
}

b32
auris_picturam_scribere (
    constans AurisAnalysis* analysis,
                       i32  latitudo,
                       i32  altitudo,
        constans character* via,
                   Piscina* piscina)
{
             Mandata* m;
               Imago* s;
     TabulaPixelorum* tp;
               Imago  imago;
          PngFructus  png;

    si (   analysis == NIHIL || via == NIHIL || piscina == NIHIL
        || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    m = mandata_creare(piscina, internamentum_creare(piscina));
    si (m == NIHIL)
    {
        redde FALSUM;
    }
    s = auris_picturam_componere(analysis, _fines(ZEPHYRUM, ZEPHYRUM,
                                                  (s32)latitudo,
                                                  (s32)altitudo),
                                 m, piscina);
    tp = tabula_pixelorum_creare_nuda(piscina, latitudo, altitudo);
    si (s == NIHIL || tp == NIHIL)
    {
        redde FALSUM;
    }
    delineare_mandata(m, tp, auris_imago_fons, (vacuum*)s);
    imago  = imago_ex_tabula(tp);
    png    = imago_png_scribere_rgb(&imago, via, piscina);
    redde png.successus;
}
