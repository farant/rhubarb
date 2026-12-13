/* probatio_auris_pictura.c - pictura auris (auris_pictura.h; planum
 * auris T9)
 *
 * Sinus 1 kHz, secunda una, MCC x DC: mandata (imago una cum fonte
 * "auris:spectrogramma", tituli axium, omnia intra fines etiam fine
 * translatis et minimis), pixela (ordo clarissimus ad 1 kHz in axe
 * LOGARITHMICO, unda in medio, scala colorum luminositate stricte
 * crescente, textus vere pictus sine vico - spec AUDIENDA III),
 * PNG relectum; praeparatum 'radius' in area membri scriptum.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "internamentum.h"
#include "mandatum.h"
#include "delineare_mandata.h"
#include "tabula_pixelorum.h"
#include "color.h"
#include "imago.h"
#include "sonitus.h"
#include "auris.h"
#include "auris_pictura.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI_DUPLEX    3.14159265358979323846

/* sinus mono: amplitudo, frequentia, quadra */
interior f32*
_sinus (
         f64  amplitudo,
         f64  frequentia_soni,
         i32  quadra,
         i32  frequentia,
     Piscina* p)
{
    f32* x = (f32*)piscina_allocare(p, (memoriae_index)(quadra + I)
                                       * magnitudo(f32));
    i32 t;

    per (t = ZEPHYRUM; t < quadra; t++)
    {
        x[t] = (f32)(amplitudo * sin(II * PI_DUPLEX * frequentia_soni
                                     * (f64)t / (f64)frequentia));
    }
    redde x;
}

interior AurisAnalysis*
_analysis_soni (
    Piscina* p)
{
    redde auris_metiri(_sinus(0.5, 1000.0, 48000, 48000, p), 48000, I,
                       48000, NIHIL, p);
}

/* fines absoluti primitivi (coetus translationem addunt) */
nomen structura {
    Fines fines;
      b32 intra;      /* omnia primitiva intra fines quaesitos */
      s32 imaginis;   /* imagines cum fonte spectrogrammatis */
    Fines imago;
    Fines unda;       /* coetus "auris:unda" */
    Fines scala;      /* coetus "auris:scala" */
      b32 unda_inventa;
      b32 scala_inventa;
} Ambulatio;

interior b32
_chorda_est (
                chorda  c,
    constans character* s)
{
    redde c.mensura == (i32)strlen(s)
        && (c.mensura == ZEPHYRUM
            || memcmp(c.datum, s, c.mensura) == ZEPHYRUM);
}

interior Fines
_fines_primitivi (
    constans Mandatum* x,
                  s32  origo_x,
                  s32  origo_y)
{
    Fines f;
      i32 k;
      i32 lat;
      i32 alt;
      s32 x0;
      s32 y0;
      s32 x1;
      s32 y1;

    f = x->fines;
    si (   x->genus == MANDATUM_LINEA
        || x->genus == MANDATUM_POLYGONUM)
    {
        x0 = x1 = x->puncta[ZEPHYRUM].x;
        y0 = y1 = x->puncta[ZEPHYRUM].y;
        per (k = I; k < x->numerus_punctorum; k++)
        {
            x0 = x->puncta[k].x < x0 ? x->puncta[k].x : x0;
            y0 = x->puncta[k].y < y0 ? x->puncta[k].y : y0;
            x1 = x->puncta[k].x > x1 ? x->puncta[k].x : x1;
            y1 = x->puncta[k].y > y1 ? x->puncta[k].y : y1;
        }
        f.x         = x0;
        f.y         = y0;
        f.latitudo  = x1 - x0 + I;
        f.altitudo  = y1 - y0 + I;
    }
    alioquin si (x->genus == MANDATUM_TEXTUS)
    {
        tabula_pixelorum_cellula_textus(&lat, &alt);
        f.latitudo = (s32)(x->textus.mensura * lat);
        f.altitudo = (s32)alt;
    }
    f.x += origo_x;
    f.y += origo_y;
    redde f;
}

interior b32
_intra (
    Fines f,
    Fines limes)
{
    redde f.x >= limes.x && f.y >= limes.y
        && f.x + f.latitudo <= limes.x + limes.latitudo
        && f.y + f.altitudo <= limes.y + limes.altitudo;
}

interior Ambulatio
_ambulare (
    constans Mandata* m,
               Fines  limes)
{
    Ambulatio r;
          s32 origo_x[XVI];
          s32 origo_y[XVI];
          i32 finis[XVI];
          i32 altitudo = ZEPHYRUM;
          i32 i;
          s32 basis_x;
          s32 basis_y;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.intra = VERUM;
    per (i = ZEPHYRUM; i < mandata_numerus(m); i++)
    {
        constans Mandatum* x = mandata_obtinere(m, i);
                    Fines  f;

        dum (altitudo > ZEPHYRUM && i >= finis[altitudo - I])
        {
            altitudo--;
        }
        basis_x = altitudo > ZEPHYRUM ? origo_x[altitudo
            - I] : ZEPHYRUM;
        basis_y = altitudo > ZEPHYRUM ? origo_y[altitudo
            - I] : ZEPHYRUM;
        si (x->genus == MANDATUM_COETUS)
        {
            f.x         = basis_x + x->fines.x;
            f.y         = basis_y + x->fines.y;
            f.latitudo  = x->fines.latitudo;
            f.altitudo  = x->fines.altitudo;
            si (!_intra(f, limes) || x->scala != I || altitudo >= XVI)
            {
                r.intra = FALSUM;
            }
            si (_chorda_est(x->provenientia, "auris:unda"))
            {
                r.unda          = f;
                r.unda_inventa  = VERUM;
            }
            si (_chorda_est(x->provenientia, "auris:scala"))
            {
                r.scala          = f;
                r.scala_inventa  = VERUM;
            }
            si (altitudo < XVI)
            {
                origo_x[altitudo]  = f.x + x->translatio.x;
                origo_y[altitudo]  = f.y + x->translatio.y;
                finis[altitudo]    = i + x->magnitudo_arboris;
                altitudo++;
            }
            perge;
        }
        f = _fines_primitivi(x, basis_x, basis_y);
        si (!_intra(f, limes))
        {
            imprimere("  extra fines: genus %u (%d,%d %dx%d)\n",
                      (unsigned)x->genus, (int)f.x, (int)f.y,
                      (int)f.latitudo, (int)f.altitudo);
            r.intra = FALSUM;
        }
        si (   x->genus == MANDATUM_IMAGO
            && _chorda_est(x->textus, AURIS_FONS_SPECTROGRAMMATIS))
        {
            r.imaginis++;
            r.imago = f;
        }
    }
    redde r;
}

/* textus titulus inter mandata? */
interior b32
_titulus (
    constans Mandata* m,
  constans character* s)
{
    i32 i;

    per (i = ZEPHYRUM; i < mandata_numerus(m); i++)
    {
        constans Mandatum* x = mandata_obtinere(m, i);

        si (x->genus == MANDATUM_TEXTUS && _chorda_est(x->textus, s))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior f64
_luminositas (
    i32 pixelum)
{
    redde 0.2126 * (f64)(pixelum & 0xFF)
         + 0.7152 * (f64)((pixelum >> VIII) & 0xFF)
         + 0.0722 * (f64)((pixelum >> XVI) & 0xFF);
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


    /* ==================================================
     * COMPONERE: mandata, tituli, fines
     * ================================================== */

interior vacuum
_componere_probare (
    CredoContextus* c)
{
             Piscina* p;
       AurisAnalysis* a;
       AurisAnalysis* tacitum;
             Mandata* m;
               Imago* s;
           Ambulatio  r;
               Fines  f;
                 f32  nullum[I];

    (vacuum)c;
    p = piscina_generare_dynamicum("pictura_componere", 16777216);
    a = _analysis_soni(p);
    CREDO_NECESSE(a != NIHIL);

    f = _fines(ZEPHYRUM, ZEPHYRUM, MCC, DC);
    m = mandata_creare(p, internamentum_creare(p));
    s = auris_picturam_componere(a, f, m, p);
    CREDO_NECESSE(s != NIHIL);
    r = _ambulare(m, f);
    CREDO_AEQUALIS_I32((i32)r.imaginis, I);
    CREDO_VERUM(r.intra);
    CREDO_AEQUALIS_I32(s->latitudo, (i32)r.imago.latitudo);
    CREDO_AEQUALIS_I32(s->altitudo, (i32)r.imago.altitudo);
    CREDO_VERUM(s->latitudo > DCCC && s->altitudo > CCC);
    CREDO_VERUM(auris_imago_fons(chorda_ex_literis(
        AURIS_FONS_SPECTROGRAMMATIS, p), (vacuum*)s) == s);
    CREDO_VERUM(auris_imago_fons(chorda_ex_literis("alia", p),
                                 (vacuum*)s) == NIHIL);
    CREDO_VERUM(_titulus(m, "100"));
    CREDO_VERUM(_titulus(m, "1k"));
    CREDO_VERUM(_titulus(m, "10k"));
    CREDO_VERUM(_titulus(m, "1.0"));
    CREDO_VERUM(r.unda_inventa && r.scala_inventa);

    /* fines translati: omnia intra */
    f = _fines(L, XXX, DCCC, CD);
    m = mandata_creare(p, internamentum_creare(p));
    CREDO_VERUM(auris_picturam_componere(a, f, m, p) != NIHIL);
    CREDO_VERUM(_ambulare(m, f).intra);

    /* fines minimi: fundum solum, nihil extra, nulla ruina */
    f = _fines(V, V, XX, X);
    m = mandata_creare(p, internamentum_creare(p));
    CREDO_VERUM(auris_picturam_componere(a, f, m, p) != NIHIL);
    CREDO_VERUM(_ambulare(m, f).intra);

    /* sonus vacuus (tabulae nullae) */
    nullum[ZEPHYRUM] = 0.0f;
    tacitum = auris_metiri(nullum, ZEPHYRUM, I, 48000, NIHIL, p);
    CREDO_NECESSE(tacitum != NIHIL);
    f = _fines(ZEPHYRUM, ZEPHYRUM, MCC, DC);
    m = mandata_creare(p, internamentum_creare(p));
    CREDO_VERUM(auris_picturam_componere(tacitum, f, m, p) != NIHIL);
    CREDO_VERUM(_ambulare(m, f).intra);
    piscina_destruere(p);
}


    /* ==================================================
     * PIXELA: 1 kHz in axe log, unda, scala, textus
     * ================================================== */

interior vacuum
_pixela_probare (
    CredoContextus* c)
{
              Piscina* p;
        AurisAnalysis* a;
              Mandata* m;
                Imago* s;
      TabulaPixelorum* tp;
            Ambulatio  r;
                Fines  f;
                  i32  fundum;
                  i32  i;
                  i32  y;
                  s32  x;
                  s32  ordo_clarissimus  = -I;
                  f64  maxima            = -1.0;
                  f64  prior;
                  f64  y_mille;
                  b32  unda_picta     = FALSUM;
                  b32  crescit        = VERUM;
                  b32  textus_pictus  = FALSUM;

    (vacuum)c;
    p = piscina_generare_dynamicum("pictura_pixela", 16777216);
    a = _analysis_soni(p);
    CREDO_NECESSE(a != NIHIL);
    f = _fines(ZEPHYRUM, ZEPHYRUM, MCC, DC);
    m = mandata_creare(p, internamentum_creare(p));
    s = auris_picturam_componere(a, f, m, p);
    CREDO_NECESSE(s != NIHIL);
    tp = tabula_pixelorum_creare_nuda(p, MCC, DC);
    CREDO_NECESSE(tp != NIHIL);
    delineare_mandata(m, tp, auris_imago_fons, (vacuum*)s);
    r = _ambulare(m, f);
    CREDO_NECESSE(r.imaginis == I && r.unda_inventa
                  && r.scala_inventa);

    /* ordo clarissimus in medio temporis ad 1 kHz (axis log) */
    x = r.imago.x + r.imago.latitudo / II;
    per (y = ZEPHYRUM; y < (i32)r.imago.altitudo; y++)
    {
        f64 l = _luminositas(tabula_pixelorum_obtinere_pixelum(tp,
                    (i32)x, (i32)r.imago.y + y));

        si (l > maxima)
        {
            maxima            = l;
            ordo_clarissimus  = (s32)y;
        }
    }
    y_mille = (f64)r.imago.altitudo
        * (1.0 - log(1000.0 / (f64)a->frequentia_infima)
                 / log((f64)a->frequentia_suprema
                       / (f64)a->frequentia_infima));
    imprimere("  1 kHz: ordo %d, exspectatus %.1f\n",
              (int)ordo_clarissimus, y_mille);
    CREDO_VERUM(fabs((f64)ordo_clarissimus - y_mille) <= 3.0);

    /* unda: columna media non fundum */
    fundum  = tabula_pixelorum_obtinere_pixelum(tp, I, I);
    x       = r.unda.x + r.unda.latitudo / II;
    per (y = ZEPHYRUM; y < (i32)r.unda.altitudo; y++)
    {
        si (tabula_pixelorum_obtinere_pixelum(tp, (i32)x,
                (i32)r.unda.y + y) != fundum)
        {
            unda_picta = VERUM;
        }
    }
    CREDO_VERUM(unda_picta);

    /* scala colorum: XVI puncta ab imo ad summum, luminositas
     * stricte crescens */
    x      = r.scala.x + r.scala.latitudo / II;
    prior  = -1.0;
    per (i = ZEPHYRUM; i < XVI; i++)
    {
        s32 y_scalae = r.scala.y + r.scala.altitudo - I
            - (s32)((r.scala.altitudo - I) * (s32)i / XV);
        f64 l  = _luminositas(tabula_pixelorum_obtinere_pixelum(tp,
                     (i32)x, (i32)y_scalae));

        si (l <= prior)
        {
            crescit = FALSUM;
        }
        prior = l;
    }
    CREDO_VERUM(crescit);

    /* textus sine vico pictus: titulus "1k" pixela coloris sui */
    per (i = ZEPHYRUM; i < mandata_numerus(m); i++)
    {
        constans Mandatum* t = mandata_obtinere(m, i);
                      i32  color;
                      s32  dx;
                      s32  dy;
                    Fines  ft;

        si (   t->genus != MANDATUM_TEXTUS
            || !_chorda_est(t->textus, "1k"))
        {
            perge;
        }
        color  = color_ad_pixelum(color_ex_mandato(t->color));
        ft     = _fines_primitivi(t, ZEPHYRUM, ZEPHYRUM);
        per (dy = ZEPHYRUM; dy < ft.altitudo; dy++)
        {
            per (dx = ZEPHYRUM; dx < ft.latitudo; dx++)
            {
                si (tabula_pixelorum_obtinere_pixelum(tp,
                        (i32)(ft.x + dx), (i32)(ft.y + dy)) == color)
                {
                    textus_pictus = VERUM;
                }
            }
        }
    }
    CREDO_VERUM(textus_pictus);
    piscina_destruere(p);
}


    /* ==================================================
     * SCRIBERE: PNG relectum; 'radius' in area
     * ================================================== */

interior vacuum
_scribere_probare (
    CredoContextus* c)
{
                      Piscina* p;
                AurisAnalysis* a;
           constans character* area;
                    character* via;
                 ImagoFructus  lecta;
    constans SonitusParametra* radius = sonitus_praeparatum("radius");
                          f32* x;
                          i32  n;

    p = piscina_generare_dynamicum("pictura_scribere", 33554432);
    a = _analysis_soni(p);
    CREDO_NECESSE(a != NIHIL);
    area = credo_area(c);
    CREDO_NECESSE(area != NIHIL);
    via = (character*)piscina_allocare(p, (memoriae_index)strlen(area)
                                          + XXXII);
    sprintf(via, "%s/auris.png", area);
    CREDO_VERUM(auris_picturam_scribere(a, MCC, DC, via, p));
    lecta = imago_caricare_ex_file(via, p);
    CREDO_VERUM(lecta.successus);
    CREDO_AEQUALIS_I32(lecta.imago.latitudo, MCC);
    CREDO_AEQUALIS_I32(lecta.imago.altitudo, DC);
    CREDO_VERUM(!auris_picturam_scribere(a, ZEPHYRUM, DC, via, p));
    CREDO_VERUM(!auris_picturam_scribere(a, MCC, ZEPHYRUM, via, p));
    CREDO_VERUM(!auris_picturam_scribere(a, MCC, DC,
                                         "/nusquam/omnino/x.png", p));

    /* praeparatum verum 'radius' (oculis: auditio radius -inspicere
     * -imago VIA); in area, non in build/ - vestigium membri */
    CREDO_NECESSE(radius != NIHIL);
    n = sonitus_longitudo(radius, I);
    x = (f32*)piscina_allocare(p, (memoriae_index)n * magnitudo(f32));
    n = sonitus_reddere(radius, I, x, n);
    a = auris_metiri(x, n, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    sprintf(via, "%s/radius.png", area);
    CREDO_VERUM(auris_picturam_scribere(a, MCC, DC, via, p));
    CREDO_VERUM(imago_caricare_ex_file(via, p).successus);
    piscina_destruere(p);
}


hic_manens constans CredoSectio SECTIONES[] = {
    { "componere", _componere_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pixela", _pixela_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scribere", _scribere_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("auris_pictura", SECTIONES);
}
