/* tools/typarium.c - bin/typarium: pictura linearum -> typarium aureum
 * tegumenti (lib/typarium.h)
 *
 * Usus: bin/typarium PICTURA [-o EXITUS] [-height N] [-line N]
 *                            [-clean N] [-ink N]
 */

/* <aedilis obiectum="build/fabrica/provenientia/typarium.c"/> */

#include "latina.h"
#include "filum.h"
#include "imago.h"
#include "imago_png.h"
#include "piscina.h"
#include "provenientia.h"
#include "typarium.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_typarium;

#define VIA_MAXIMA  M

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: typarium DRAWING [-o OUT.png] [-height N] [-line N]\n"
        "                [-clean N] [-ink N]\n\n"
        "Turns a line drawing (dark ink on pale paper) into a stamp\n"
        "that bin/scidularium presses into a cover in gold.\n\n"
        "  -o OUT      default: NAME.typarium.png beside the drawing\n"
        "  -height N   height of the stamp in pixels (1536)\n"
        "  -line N     width of the outline of large black areas, in\n"
        "              pixels of the stamp (4.5)\n"
        "  -clean N    how hard specks are removed: 0 not, 1 normal\n"
        "  -ink N      -0.45 to 0.45: more also counts paler lines\n");
    redde II;
}

/* "a/roma.png" -> "a/roma.typarium.png" */
interior b32
_viam_exitus (
    constans character* fons,
             character* via)
{
    constans character* punctum = strrchr(fons, '.');
        memoriae_index  n       = punctum
            ? (memoriae_index)(punctum - fons) : strlen(fons);

    si (n + XXXII > VIA_MAXIMA)
    {
        redde FALSUM;
    }
    memcpy(via, fons, n);
    strcpy(via + n, ".typarium.png");
    redde VERUM;
}

interior integer
_agere (
           constans character* fons,
           constans character* exitus,
    constans TypariumOptiones* o,
                      Piscina* piscina)
{
          chorda octeti = filum_legere_totum(fons, piscina);
    ImagoFructus fructus;
        Typarium t;
      PngFructus png;

    si (octeti.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "typarium: cannot read %s\n", fons);
        redde I;
    }
    fructus = imago_caricare_ex_memoria(octeti.datum, octeti.mensura,
        piscina);
    si (!fructus.successus)
    {
        fprintf(stderr, "typarium: %s is not a picture I can read\n",
            fons);
        redde I;
    }
    si (!typarium_facere(&fructus.imago, o, piscina, &t))
    {
        fprintf(stderr, "typarium: %s: %s\n", fons, t.causa);
        redde I;
    }
    png = imago_png_scribere(&t.imago, exitus, piscina);
    si (!png.successus)
    {
        fprintf(stderr, "typarium: cannot write %s\n", exitus);
        redde I;
    }
    imprimere("%s: %ux%u, drawing %ux%u inside %ux%u\n"
        "  specks removed %u, pinholes filled %u, large areas hollowed"
        " %u\n  gold covers %.0f%%\n", exitus, t.imago.latitudo,
        t.imago.altitudo, t.secta_latitudo, t.secta_altitudo,
        fructus.imago.latitudo, fructus.imago.altitudo, t.maculae,
        t.foramina, t.areae, (f64)t.auri_pars * 100.0);
    redde ZEPHYRUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
    constans character* fons    = NIHIL;
    constans character* exitus  = NIHIL;
             character  via[VIA_MAXIMA];
      TypariumOptiones  o;
               Piscina* piscina;
               integer  codex;
               integer  k;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_typarium))
    {
        redde ZEPHYRUM;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.grana = 1.0f;
    per (k = 1; k < argc; k++)
    {
        si (argv[k][ZEPHYRUM] != '-')
        {
            si (fons)
            {
                redde _usus();
            }
            fons = argv[k];
            perge;
        }
        si (k + 1 >= argc)
        {
            redde _usus();
        }
        k++;
        si (strcmp(argv[k - 1], "-o") == ZEPHYRUM)
        {
            exitus = argv[k];
        }
        alioquin si (strcmp(argv[k - 1], "-height") == ZEPHYRUM)
        {
            o.altitudo = (i32)atoi(argv[k]);
            si (o.altitudo < LXIV || o.altitudo > IV * M)
            {
                redde _usus();
            }
        }
        alioquin si (strcmp(argv[k - 1], "-line") == ZEPHYRUM)
        {
            o.linea = (f32)atof(argv[k]);
        }
        alioquin si (strcmp(argv[k - 1], "-ink") == ZEPHYRUM)
        {
            o.atramentum = (f32)atof(argv[k]);
        }
        alioquin si (strcmp(argv[k - 1], "-clean") == ZEPHYRUM)
        {
            o.grana = (f32)atof(argv[k]);
        }
        alioquin
        {
            redde _usus();
        }
    }
    si (!fons || (!exitus && !_viam_exitus(fons, via)))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("typarium", M * M);
    codex    = _agere(fons, exitus ? exitus : via, &o, piscina);
    piscina_destruere(piscina);
    redde codex;
}
