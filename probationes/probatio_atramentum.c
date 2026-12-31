/* probatio_atramentum.c - rasterizator integer et pagina exemplaris
 *
 * Exacta: rectangula ad partes pixeli, area trianguli, foramen, partes
 * superpositae. Contra oraculum lentum: glypha quaeque fixarum per
 * CCLVI puncta in pixelo quoque, regula non-nulla, in f64 (modus alius,
 * codex alius). Denique digestum paginae totius: idem in omni machina
 * et compilatore, quia integra sola pixela faciunt.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "fusura.h"
#include "lineamenta.h"
#include "atramentum.h"
#include "pagina_exemplaris.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define DIRECTORIUM       "probationes/fixa/fusura"
#define DIGESTUM_PAGINAE  0x6737C842u

/* unitates sic electae ut unitas una = pixelum unum: mensura = unitates
 * pixela per quadratum */
#define U LINEAMENTA_UNITAS

interior vacuum
_rectangulum (
    Lineamenta* l,
           s32  xa,
           s32  y_a,
           s32  xb,
           s32  y_b)
{
    lineamenta_movere(l, xa, y_a);
    lineamenta_rectam(l, xb, y_a);
    lineamenta_rectam(l, xb, y_b);
    lineamenta_rectam(l, xa, y_b);
}

interior s32
_summa (
    constans Atramentum* a)
{
    s32 s = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < a->latitudo * a->altitudo; k++)
    {
        s += (s32)a->tectura[k];
    }
    redde s;
}

interior vacuum
_probare_exacta (
    CredoContextus* c)
{
    Lineamenta l;
    Atramentum a;

    lineamenta_initiare(&l, c->piscina);

    /* pixela plena III x II, origo in linea basis */
    _rectangulum(&l, I * U, ZEPHYRUM, IV * U, II * U);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
    CREDO_AEQUALIS_S32(a.x, I);
    CREDO_AEQUALIS_S32(a.y, II);
    CREDO_AEQUALIS_I32(a.altitudo, II);
    CREDO_AEQUALIS_S32(_summa(&a), VI * CCLV);

    /* dimidium et quarta pars pixeli */
    lineamenta_vacare(&l);
    _rectangulum(&l, U / II, U / II, U, U);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
    CREDO_AEQUALIS_S32((s32)a.tectura[ZEPHYRUM], LXIV);

    /* sensus contrarius idem pingit */
    lineamenta_vacare(&l);
    _rectangulum(&l, U, U / II, U / II, U);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
    CREDO_AEQUALIS_S32((s32)a.tectura[ZEPHYRUM], LXIV);

    /* fractio calami: dimidium pixeli dextrorsum */
    lineamenta_vacare(&l);
    _rectangulum(&l, ZEPHYRUM, ZEPHYRUM, U, U);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ATRAMENTUM_PIXELUM / II, c->piscina));
    CREDO_AEQUALIS_S32((s32)a.tectura[ZEPHYRUM], CXXVIII);
    CREDO_AEQUALIS_S32((s32)a.tectura[I], CXXVIII);

    /* eiusdem sensus superposita: semel */
    lineamenta_vacare(&l);
    _rectangulum(&l, ZEPHYRUM, ZEPHYRUM, IV * U, IV * U);
    _rectangulum(&l, II * U, II * U, VI * U, VI * U);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
    CREDO_AEQUALIS_S32(_summa(&a), XXVIII * CCLV);

    /* contrarii sensus: foramen */
    lineamenta_vacare(&l);
    _rectangulum(&l, ZEPHYRUM, ZEPHYRUM, IV * U, IV * U);
    _rectangulum(&l, III * U, I * U, I * U, III * U);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
    CREDO_AEQUALIS_S32(_summa(&a), XII * CCLV);

    /* triangulum LX x XL: area MCC, error rotundationis exiguus */
    lineamenta_vacare(&l);
    lineamenta_movere(&l, ZEPHYRUM, ZEPHYRUM);
    lineamenta_rectam(&l, LX * U, ZEPHYRUM);
    lineamenta_rectam(&l, XVII * U, XL * U);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
    CREDO_MINOR_S32(_summa(&a) - MCC * CCLV, C);
    CREDO_MAIOR_S32(_summa(&a) - MCC * CCLV, -C);

    /* vacua, et nimis magna */
    lineamenta_vacare(&l);
    CREDO_VERUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
    CREDO_AEQUALIS_I32(a.latitudo, ZEPHYRUM);
    _rectangulum(&l, ZEPHYRUM, ZEPHYRUM, 5000 * U, U);
    CREDO_FALSUM(atramentum_pingere(&a, &l, C, C * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, c->piscina));
}


/* ==================================================
 * Oraculum lentum
 * ================================================== */

#define SEGMENTA   XXIV
#define EXEMPLA    XVI
#define LINEAE_MAXIMAE  8192

nomen structura {
    f64 xa;
    f64 y_a;
    f64 xb;
    f64 y_b;
} Linea;

interior f64
_bezier (
    constans f64* p,
             i32  gradus,
             f64  t)
{
    f64 q[IV];
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k <= gradus; k++)
    {
        q[k] = p[k];
    }
    per (j = gradus; j > ZEPHYRUM; j--)
    {
        per (k = ZEPHYRUM; k < j; k++)
        {
            q[k] += (q[k + I] - q[k]) * t;
        }
    }
    redde q[ZEPHYRUM];
}

interior i32
_lineas_facere (
    constans Lineamenta* l,
                    f64  scala,
                  Linea* lineae)
{
    constans LineamentaPunctum* p        = l->puncta;
                           i32  numerus  = ZEPHYRUM;
                           f64  ix       = 0.0;
                           f64  iy       = 0.0;
                           f64  x        = 0.0;
                           f64  y        = 0.0;
                           i32  k;
                           i32  j;

    per (k = ZEPHYRUM; k <= l->iussa_numerus; k++)
    {
        i32 iussum = k < l->iussa_numerus ? (i32)l->iussa[k]
            : (i32)LINEAMENTA_MOTUS;
        i32 gradus = iussum == LINEAMENTA_CUBICA ? III
            : iussum == LINEAMENTA_QUADRATICA ? II : I;
        f64 px[IV];
        f64 py[IV];

        si (iussum == LINEAMENTA_MOTUS)
        {
            lineae[numerus].xa   = x;
            lineae[numerus].y_a  = y;
            lineae[numerus].xb   = ix;
            lineae[numerus].y_b  = iy;
            numerus++;
            si (k == l->iussa_numerus)
            {
                frange;
            }
            ix  = (f64)p->x * scala;
            iy  = -(f64)p->y * scala;
            x   = ix;
            y   = iy;
            p++;
            perge;
        }
        px[ZEPHYRUM] = x;
        py[ZEPHYRUM] = y;
        per (j = I; j <= gradus; j++)
        {
            px[j] = (f64)p->x * scala;
            py[j] = -(f64)p->y * scala;
            p++;
        }
        per (j = I; j <= SEGMENTA && numerus < LINEAE_MAXIMAE - I; j++)
        {
            f64 t = (f64)j / (f64)SEGMENTA;

            lineae[numerus].xa   = x;
            lineae[numerus].y_a  = y;
            x                    = _bezier(px, gradus, t);
            y                    = _bezier(py, gradus, t);
            lineae[numerus].xb   = x;
            lineae[numerus].y_b  = y;
            numerus++;
        }
    }
    redde numerus;
}

/* tectura versus unius per exempla */
interior vacuum
_versum_lente (
    constans Linea* lineae,
               i32  numerus,
               s32  x_picturae,
               s32  y_versus,
               i32  latitudo,
               s32* summae)
{
    i32 e;
    i32 k;
    i32 j;
    s32 flexus[4096];

    memset(summae, ZEPHYRUM, latitudo * magnitudo(s32));
    per (e = ZEPHYRUM; e < EXEMPLA; e++)
    {
        f64 y = (f64)y_versus + ((f64)e + 0.5) / (f64)EXEMPLA;
        s32 w = ZEPHYRUM;

        memset(flexus, ZEPHYRUM, magnitudo(flexus));
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            constans Linea* n = &lineae[k];
                       f64  x;
                       s32  locus;

            si ((n->y_a <= y) == (n->y_b <= y))
            {
                perge;
            }
            x = n->xa + (y - n->y_a) * (n->xb - n->xa) / (n->y_b
                - n->y_a);
            /* exemplum primum cuius centrum dextra lineae est */
            x      = (x - (f64)x_picturae) * (f64)EXEMPLA + 0.5;
            locus  = x < 0.0 ? ZEPHYRUM : (s32)x;
            si (locus < 4096)
            {
                flexus[locus] += n->y_b > n->y_a ? I : -I;
            }
        }
        per (j = ZEPHYRUM; j < latitudo * EXEMPLA && j < 4096; j++)
        {
            w += flexus[j];
            si (w != ZEPHYRUM)
            {
                summae[j / EXEMPLA]++;
            }
        }
    }
}

interior vacuum
_fontem_conferre (
    CredoContextus* c,
constans character* titulus,
               i32  pixela,
               s32  limen)
{
     character  via[CC];
        chorda  octeti;
        Fusura  f;
    Lineamenta  l;
         Linea* lineae = (Linea*)piscina_allocare(c->piscina,
             LINEAE_MAXIMAE * magnitudo(Linea));
           s32 summae[CCLVI];
           s32 pessimum  = ZEPHYRUM;
           s64 errores   = ZEPHYRUM;
           s64 numerata  = ZEPHYRUM;
           i32 g;

    sprintf(via, "%s/%s", DIRECTORIUM, titulus);
    octeti = filum_legere_totum(via, c->piscina);
    CREDO_VERUM(fusura_aperire(&f, octeti.datum, octeti.mensura,
        ZEPHYRUM) == FUSURA_BONA);
    lineamenta_initiare(&l, c->piscina);
    per (g = I; g < f.glyphae; g++)
    {
        Atramentum a;
               i32 numerus;
               i32 y;
               i32 x;

        CREDO_VERUM(lineamenta_glyphae(&l, &f, g));
        CREDO_VERUM(atramentum_pingere(&a, &l, f.unitates,
            pixela * ATRAMENTUM_PIXELUM, ZEPHYRUM, c->piscina));
        si (a.latitudo == ZEPHYRUM || a.latitudo > CCLVI)
        {
            perge;
        }
        numerus = _lineas_facere(&l, (f64)pixela
            / ((f64)f.unitates * (f64)U), lineae);
        per (y = ZEPHYRUM; y < a.altitudo; y++)
        {
            _versum_lente(lineae, numerus, a.x, (s32)y - a.y,
                a.latitudo, summae);
            per (x = ZEPHYRUM; x < a.latitudo; x++)
            {
                s32 d = (s32)a.tectura[y * a.latitudo + x]
                    - (summae[x] * CCLV + CXXVIII) / CCLVI;

                d         = d < ZEPHYRUM ? -d : d;
                pessimum  = d > pessimum ? d : pessimum;
                errores   += d;
                numerata  += summae[x] > ZEPHYRUM ? I : ZEPHYRUM;
            }
        }
    }
    imprimere("  %-20s %3u px: error maximus %d/255, medius %.2f\n",
        titulus, (insignatus integer)pixela, (integer)pessimum,
        (duplex)errores / (duplex)numerata);
    /* oraculum ipsum XVI gradus per latus habet: ora recta usque ad
     * 255/16 errare potest; limen eius errorem et nostrum tegit */
    CREDO_MINOR_S32(pessimum, limen);
    CREDO_MINOR_S64(errores, numerata * III);
}

interior vacuum
_probare_oraculum (
    CredoContextus* c)
{
    _fontem_conferre(c, "cardo.ttf", XLVIII, XXIV);
    /* fons variabilis litteras ex partibus SUPERPOSITIS facit. Ubi orae
     * duae in eodem pixelo se tegunt, area signata bis numerat: vitium
     * modi notum, FreeType idem habet (LXV in eadem glypha contra
     * lineamenta sine superpositis, 2026-12-30) */
    _fontem_conferre(c, "hebraica.ttf", XXIV, LXX);
    _fontem_conferre(c, "phoenicia.ttf", XXIV, XXIV);
    _fontem_conferre(c, "iaponica.otf", XVI, XXIV);
    _fontem_conferre(c, "iaponica.otf", XLVIII, XXIV);
    _fontem_conferre(c, "sinica-vetus.otf", XXIV, XXIV);
    _fontem_conferre(c, "coreana.otf", XXIV, XXIV);
}

/* FNV-1a */
interior i32
_digestum (
    constans i8* octeti,
            i32  mensura)
{
    i32 d = 2166136261u;
    i32 k;

    per (k = ZEPHYRUM; k < mensura; k++)
    {
        d = (d ^ (i32)octeti[k]) * 16777619u;
    }
    redde d;
}

interior vacuum
_probare_paginam (
    CredoContextus* c)
{
                  Imago  imago;
     constans character* causa = NIHIL;
                    i32  digestum;

    CREDO_VERUM(pagina_exemplaris_pingere(DIRECTORIUM, &imago, &causa,
        c->piscina));
    digestum = _digestum(imago.pixela, imago.latitudo * imago.altitudo
        * IV);
    imprimere("  pagina %ux%u: %08X\n",
        (insignatus integer)imago.latitudo,
        (insignatus integer)imago.altitudo,
        (insignatus integer)digestum);
    CREDO_AEQUALIS_I32(digestum, DIGESTUM_PAGINAE);
    CREDO_FALSUM(pagina_exemplaris_pingere(
        "probationes/fixa/nusquam", &imago, &causa, c->piscina));
    CREDO_NON_NIHIL(causa);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exacta", _probare_exacta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oraculum lentum", _probare_oraculum, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "pagina exemplaris", _probare_paginam, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("atramentum", SECTIONES);
}
