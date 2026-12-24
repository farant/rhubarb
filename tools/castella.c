/* castella.c - castellum dirutum pingere et enumerare (castella.h)
 *
 * Usus:
 *       castella pingere GENUS -o VIA.png [optiones]
 *       castella enumerare GENUS [optiones]
 *
 *   GENUS: ring | spur | crag | shore | watch | tower | any
 *
 *   pingere    imago plana: supra, situs desuper visus (humus per
 *              altitudinem colorata, lineae aequae altitudinis,
 *              muri per partem stantem colorati, porta cruce
 *              signata); infra, quisque murus EVOLUTUS a foris
 *              visus, cellula quaeque rectangulum (lapis, angulus,
 *              fascia, limen, nucleus nudatus, humus)
 *   enumerare  quisque murus: loci, ordines, cellulae structae, et
 *              per aetatem stantes, lapsae, ablatae
 *
 * Optiones:
 *       -semen N    semen (ordinarium I)
 *       -aetas T    aetas picta, 0 .. XVI (ordinarium X)
 *       -aqua N     tempestas 0 .. C
 *       -rapina N   rapina lapidum 0 .. C
 *       -ruinae N   ruinae magnae 0 .. VIII
 *       -ordines N  altitudo muri
 *       -amplitudo N  magnitudo situs
 */

#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_png.h"
#include "castella.h"
#include "muri.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABULA_LATITUDO   MXXIV
#define SITUS_ALTITUDO    DCXL
#define ORDO_PIXELA       VI
#define MARGO             XVI

nomen structura {
         constans character* genus;
         constans character* exitus;
          CastellaPraecepta  praecepta;
                        s32  aetas;
} Optiones;

nomen structura {
    i8 r;
    i8 g;
    i8 b;
} Color;

interior Color
_color (
    integer r,
    integer g,
    integer b)
{
    Color c;

    c.r = (i8)r;
    c.g = (i8)g;
    c.b = (i8)b;
    redde c;
}

interior vacuum
_pixelum (
    Imago* imago,
      s32  x,
      s32  y,
    Color  c)
{
    i8* p;

    si (   x < ZEPHYRUM || y < ZEPHYRUM || x >= (s32)imago->latitudo
        || y >= (s32)imago->altitudo)
    {
        redde;
    }
    p = imago->pixela
        + ((memoriae_index)y * imago->latitudo + (memoriae_index)x)
            * IV;
    p[ZEPHYRUM]  = c.r;
    p[I]         = c.g;
    p[II]        = c.b;
    p[III]       = 255;
}

interior vacuum
_rectangulum (
    Imago* imago,
      s32  x,
      s32  y,
      s32  latitudo,
      s32  altitudo,
    Color  c)
{
    s32 i;
    s32 j;

    per (j = ZEPHYRUM; j < altitudo; j++)
    {
        per (i = ZEPHYRUM; i < latitudo; i++)
        {
            _pixelum(imago, x + i, y + j, c);
        }
    }
}

/* color humi per altitudinem supra imum situs */
interior Color
_color_humi (
    constans CastellaSolum* g,
                       f64  y)
{
    f64 t;

    si (g->aqua_adest && y < g->aqua)
    {
        redde _color(96, 132, 168);
    }
    t = (y + 4.0) / (g->summum + 8.0);
    si (t < 0.0)
    {
        t = 0.0;
    }
    si (t > 1.0)
    {
        t = 1.0;
    }
    redde _color((integer)(86.0 + 96.0 * t), (integer)(122.0
        + 56.0 * t),
        (integer)(70.0 + 60.0 * t));
}

/* quanta pars columnae loci adhuc stat, 0 .. 1; -1 si nihil structum */
interior f64
_pars_stans (
    constans Murus* m,
               s32  k)
{
    s32 structae  = ZEPHYRUM;
    s32 stantes   = ZEPHYRUM;
    s32 h;
    s32 d;

    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            i8 s = m->status[muri_cellula(m, h, k, d)];

            si (s == MURI_STANS)
            {
                stantes++;
            }
            si (s == MURI_STANS || s == MURI_LAPSA || s == MURI_ABLATA)
            {
                structae++;
            }
        }
    }
    redde structae ? (f64)stantes / (f64)structae : -1.0;
}

/* situs desuper: humus, lineae altitudinis, muri */
interior vacuum
_situm_pingere (
                 Imago* imago,
    constans Castellum* castellum,
                   f64  radius)
{
    CastellaSolum solum  = castellum->solum;
              f64 scala  = (f64)SITUS_ALTITUDO / (2.0 * radius);
              s32 x0     = (TABULA_LATITUDO - SITUS_ALTITUDO) / II;
              s32 px;
              s32 py;
              s32 w;

    per (py = ZEPHYRUM; py < SITUS_ALTITUDO; py++)
    {
        per (px = ZEPHYRUM; px < SITUS_ALTITUDO; px++)
        {
            f64 x       = ((f64)px + 0.5) / scala - radius;
            f64 z       = ((f64)py + 0.5) / scala - radius;
            f64 y       = castella_altitudo(&solum, x, z);
            f64 dexter  = castella_altitudo(&solum, x + 1.0 / scala, z);
            f64 infra   = castella_altitudo(&solum, x, z + 1.0 / scala);
            Color c     = _color_humi(&solum, y);

            si (   floor(y / 2.0) != floor(dexter / 2.0)
                || floor(y / 2.0) != floor(infra / 2.0))
            {
                c = _color(c.r * III / IV, c.g * III / IV,
                    c.b * III / IV);
            }
            _pixelum(imago, x0 + px, py, c);
        }
    }
    per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
    {
        constans Murus* m = castellum->opera[w].murus;
                   s32  k;

        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriLocus* l = &m->locus[ZEPHYRUM][k];
            f64 crassitudo = m->via->segmenta[l->segmentum].crassitudo;
            f64 pars = _pars_stans(m, k);
            Color c;
            f64 a;
            f64 b;

            si (pars < 0.0)
            {
                perge;
            }
            /* stans obscurus, dirutus pallidus */
            c = _color((integer)(232.0 - 180.0 * pars),
                (integer)(214.0 - 166.0 * pars),
                (integer)(196.0 - 150.0 * pars));
            per (a = 0.0; a <= crassitudo; a += 0.5 / scala)
            {
                per (b = -m->passus / 2.0; b <= m->passus / 2.0;
                     b += 0.5 / scala)
                {
                    /* tangens = (n_z, -n_x) */
                    f64 x = l->x + l->n_x * a + l->n_z * b;
                    f64 z = l->z + l->n_z * a - l->n_x * b;

                    _pixelum(imago, x0 + (s32)floor((x + radius)
                        * scala), (s32)floor((z + radius) * scala), c);
                }
            }
        }
    }
    si (castellum->porta)
    {
        s32 cx = x0 + (s32)floor((castellum->porta_x + radius) * scala);
        s32 cy = (s32)floor((castellum->porta_z + radius) * scala);
        s32 i;

        per (i = -VI; i <= VI; i++)
        {
            _pixelum(imago, cx + i, cy + i, _color(200, 30, 30));
            _pixelum(imago, cx + i, cy - i, _color(200, 30, 30));
            _pixelum(imago, cx + i + I, cy + i, _color(200, 30, 30));
            _pixelum(imago, cx + i + I, cy - i, _color(200, 30, 30));
        }
    }
}

/* color cellulae a foris visae */
interior Color
_color_cellulae (
    constans Murus* m,
               s32  h,
               s32  k)
{
    i8 facies           = m->status[muri_cellula(m, h, k, ZEPHYRUM)];
    i8 nucleus          = m->status[muri_cellula(m, h, k, I)];
    i8 interior_facies  = m->status[muri_cellula(m, h, k, II)];
    i8 genus            = m->genera[muri_cellula(m, h, k, ZEPHYRUM)];

    si (facies == MURI_SEPULTA)
    {
        redde _color(104, 84, 56);
    }
    si (facies == MURI_STANS)
    {
        si (genus == MURI_FASCIA)
        {
            redde m->lateres ? _color(170, 96, 72)
                : _color(150, 146, 138);
        }
        si (genus == MURI_ANGULUS)
        {
            redde _color(218, 214, 204);
        }
        si (genus == MURI_LIMEN_SUPERUM)
        {
            redde _color(112, 106, 98);
        }
        redde _color(190, 186, 176);
    }
    si (nucleus == MURI_STANS)
    {
        redde _color(128, 110, 88);     /* nucleus nudatus */
    }
    si (interior_facies == MURI_STANS)
    {
        redde _color(158, 156, 152);    /* facies interior per hiatum */
    }
    redde _color(226, 234, 244);        /* caelum */
}

/* murus evolutus; reddit altitudinem tabulae suae in pixelis */
interior s32
_murum_pingere (
             Imago* imago,
    constans Murus* m,
               s32  y0)
{
    s32 lata = (TABULA_LATITUDO - II * MARGO) / (m->loci + I);
    s32 x0;
    s32 h;
    s32 k;

    si (lata < II)
    {
        lata = II;
    }
    si (lata > XII)
    {
        lata = XII;
    }
    x0 = (TABULA_LATITUDO - lata * (m->loci + I)) / II;
    _rectangulum(imago, x0 - II, y0, lata * (m->loci + I) + IV,
        m->ordines * ORDO_PIXELA, _color(226, 234, 244));
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            Color c  = _color_cellulae(m, h, k);
            s32 x    = x0 + k * lata + ((h & I) ? lata / II : ZEPHYRUM);
            s32 y    = y0 + (m->ordines - I - h) * ORDO_PIXELA;

            _rectangulum(imago, x, y, lata, ORDO_PIXELA, c);
            /* iunctura: linea tenuis sinistra et infera */
            si (lata >= IV && (c.r != 226 || c.b != 244))
            {
                Color iunctura = _color(c.r * V / VI, c.g * V / VI,
                    c.b * V / VI);

                _rectangulum(imago, x, y, I, ORDO_PIXELA, iunctura);
                _rectangulum(imago, x, y + ORDO_PIXELA - I, lata, I,
                    iunctura);
            }
        }
    }
    /* sub muro: turres et vicinia portae signatae */
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        constans MuriLocus* l = &m->locus[ZEPHYRUM][k];
                     Color  c = l->turris ? _color(60, 60, 60)
                         : _color(170, 170, 170);

        si (l->porta_distantia < 5.2)
        {
            c = _color(200, 30, 30);
        }
        _rectangulum(imago, x0 + k * lata, y0 + m->ordines * ORDO_PIXELA
            + II, lata, III, c);
    }
    redde m->ordines * ORDO_PIXELA + MARGO;
}

interior b32
_aetatem_agere (
    Castellum* castellum,
          s32  aetas)
{
    s32 w;
    s32 t;

    per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
    {
        Murus* m = castellum->opera[w].murus;

        si (!muri_incipere(m))
        {
            redde FALSUM;
        }
        per (t = I; t <= aetas; t++)
        {
            si (!muri_aetatem_agere(m))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* radius situs picti: murus remotissimus et margo */
interior f64
_radius (
    constans Castellum* castellum)
{
    f64 radius = 24.0;
    s32 w;
    s32 k;

    per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
    {
        constans Murus* m = castellum->opera[w].murus;

        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriLocus* l  = &m->locus[ZEPHYRUM][k];
                           f64  r   = sqrt(l->x * l->x
                               + l->z * l->z);

            si (r > radius)
            {
                radius = r;
            }
        }
    }
    redde radius + 14.0;
}

interior vacuum
_enumerare (
    constans Castellum* castellum,
                   s32  aetas)
{
    s32 w;

    fprintf(stdout, "%s: %d opera, aetas %d\n",
        castella_genus_titulus(castellum->genus),
        (integer)castellum->opera_numerus, (integer)aetas);
    per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
    {
        constans CastellaOpus* opus = &castellum->opera[w];
                    MuriSumma  summa;

        muri_numerare(opus->murus, &summa);
        fprintf(stdout, "  %-10s loci %3d ordines %2d segmenta %2d"
            " longitudo %6.1f | stantes %5u lapsae %5u ablatae %5u\n",
            opus->titulus, (integer)opus->murus->loci,
            (integer)opus->murus->ordines,
            (integer)opus->murus->via->numerus,
            (duplex)opus->murus->via->summa, (insignatus)summa.stantes,
            (insignatus)summa.lapsae, (insignatus)summa.ablatae);
    }
}

interior b32
_pingere (
     constans Castellum* castellum,
     constans character* via,
                Piscina* piscina)
{
         Imago imago;
    PngFructus png;
           s32 altitudo = SITUS_ALTITUDO + MARGO;
           s32 y;
           s32 w;

    per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
    {
        altitudo += castellum->opera[w].murus->ordines * ORDO_PIXELA
            + MARGO;
    }
    imago.latitudo = TABULA_LATITUDO;
    imago.altitudo = (i32)altitudo;
    imago.pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)TABULA_LATITUDO * (memoriae_index)altitudo
            * IV);
    _rectangulum(&imago, ZEPHYRUM, ZEPHYRUM, TABULA_LATITUDO, altitudo,
        _color(250, 248, 244));
    _situm_pingere(&imago, castellum, _radius(castellum));
    y = SITUS_ALTITUDO + MARGO;
    per (w = ZEPHYRUM; w < castellum->opera_numerus; w++)
    {
        y += _murum_pingere(&imago, castellum->opera[w].murus, y);
    }
    png = imago_png_scribere(&imago, via, piscina);
    si (!png.successus)
    {
        fprintf(stderr, "castella: %s scribi non potuit\n", via);
        redde FALSUM;
    }
    redde VERUM;
}

interior s32
_genus_ex_titulo (
    constans character* titulus)
{
    s32 g;

    si (!strcmp(titulus, "any"))
    {
        redde CASTELLA_QUODLIBET;
    }
    per (g = CASTELLA_ANULUS; g <= CASTELLA_PROBA; g++)
    {
        si (!strcmp(titulus, castella_genus_titulus(g)))
        {
            redde g;
        }
    }
    redde -II;
}

interior integer
_usus (
    vacuum)
{
    fprintf(stderr,
        "usus: castella pingere GENUS -o VIA.png [optiones]\n"
        "      castella enumerare GENUS [optiones]\n"
        "  GENUS: ring | spur | crag | shore | watch | tower | any\n"
        "  optiones: -semen N  -aetas 0..16  -aqua N  -rapina N\n"
        "            -ruinae N  -ordines N  -amplitudo N\n");
    redde II;
}

integer
principale (
      integer   argc,
    character** argv)
{
     Optiones  o;
      Piscina* piscina;
    Castellum* castellum;
      integer  i;
          b32  pingit;

    si (argc < III)
    {
        redde _usus();
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.praecepta        = castella_praecepta_ordinaria();
    o.praecepta.semen  = I;
    o.aetas            = X;
    o.genus            = argv[II];
    pingit             = !strcmp(argv[I], "pingere");
    si (!pingit && strcmp(argv[I], "enumerare"))
    {
        redde _usus();
    }
    o.praecepta.genus = _genus_ex_titulo(o.genus);
    si (o.praecepta.genus == -II)
    {
        fprintf(stderr, "castella: genus ignotum: %s\n", o.genus);
        redde _usus();
    }
    per (i = III; i + I < argc; i += II)
    {
        constans character* clavis  = argv[i];
        constans character* valor   = argv[i + I];

        si (!strcmp(clavis, "-o"))
        {
            o.exitus = valor;
        }
        alioquin si (!strcmp(clavis, "-semen"))
        {
            o.praecepta.semen = (i32)strtoul(valor, NIHIL, X);
        }
        alioquin si (!strcmp(clavis, "-aetas"))
        {
            o.aetas = (s32)atoi(valor);
        }
        alioquin si (!strcmp(clavis, "-aqua"))
        {
            o.praecepta.muri.aqua = (s32)atoi(valor);
        }
        alioquin si (!strcmp(clavis, "-rapina"))
        {
            o.praecepta.muri.rapina = (s32)atoi(valor);
        }
        alioquin si (!strcmp(clavis, "-ruinae"))
        {
            o.praecepta.muri.ruinae = (s32)atoi(valor);
        }
        alioquin si (!strcmp(clavis, "-ordines"))
        {
            o.praecepta.muri.ordines = (s32)atoi(valor);
        }
        alioquin si (!strcmp(clavis, "-amplitudo"))
        {
            o.praecepta.amplitudo = atof(valor);
        }
        alioquin
        {
            fprintf(stderr, "castella: optio ignota: %s\n", clavis);
            redde _usus();
        }
    }
    si (   o.aetas < ZEPHYRUM || o.aetas > MURI_AETATES
        || (pingit && !o.exitus))
    {
        redde _usus();
    }
    piscina = piscina_generare_dynamicum("castella",
        (memoriae_index)XVI * MXXIV * MXXIV);
    castellum = castella_struere(piscina, &o.praecepta);
    si (!castellum || !_aetatem_agere(castellum, o.aetas))
    {
        fprintf(stderr, "castella: castellum strui non potuit\n");
        piscina_destruere(piscina);
        redde I;
    }
    _enumerare(castellum, o.aetas);
    si (pingit && !_pingere(castellum, o.exitus, piscina))
    {
        piscina_destruere(piscina);
        redde I;
    }
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}
