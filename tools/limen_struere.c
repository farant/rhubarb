/* limen_struere.c - LIMEN TELEPHONI: pictura dum ludus paratur
 *
 * Usus:
 *   bin/limen_struere <x.png> <margo> <exitus.png>
 *
 * Ut limen ambulatoris in machina domestica (tools/ambulator.c,
 * _limen_parare): pars media, Atkinson in XVI colores domus, et
 * "loading..." infra. Tela LATA est ut telephono maximo sufficiat
 * (CMLVI x CDXL puncta, pixela tria): minora eam in medio secant
 * (tools/ios/Limen.storyboard), ergo puncta Atkinsonis numquam
 * scalantur. Pixelum picturae duo pixela telephoni tenet.
 *
 * @margo: pixela chartae albae a quoque latere tollenda.
 * Exitus: 0 factum; 1 plagula legi aut scribi nequit; 2 argumenta.
 */

#include "latina.h"
#include "chorda.h"
#include "dithering.h"
#include "imago.h"
#include "imago_opus.h"
#include "imago_png.h"
#include "piscina.h"
#include "tabula_pixelorum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIMINIS_LATITUDO  1434
#define LIMINIS_ALTITUDO  660
#define LIMINIS_SCALA     II
#define TEXTUS_SCALA      IV
#define TEXTUS_Y          530    /* infra secatur et linea domus stat */
#define TEXTUS            "loading..."

/* pars media formae telae, ad telam scalata */
interior Imago
_aptare (
    constans Imago* imago,
               i32  margo,
           Piscina* p)
{
      i32 latitudo         = imago->latitudo - II * margo;
      i32 altitudo         = imago->altitudo - II * margo;
      i32 partis_latitudo  = latitudo;
      i32 partis_altitudo  = latitudo * LIMINIS_ALTITUDO
          / LIMINIS_LATITUDO;
    Imago pars;

    si (partis_altitudo > altitudo)
    {
        partis_altitudo  = altitudo;
        partis_latitudo  = altitudo * LIMINIS_LATITUDO
            / LIMINIS_ALTITUDO;
    }
    pars = imago_extrahere_et_scalare(imago,
        margo + (latitudo - partis_latitudo) / II,
        margo + (altitudo - partis_altitudo) / II,
        partis_latitudo, partis_altitudo, partis_latitudo,
        partis_altitudo, IMAGO_SCALA_PROXIMUS, p);
    redde imago_scalare(&pars, LIMINIS_LATITUDO, LIMINIS_ALTITUDO,
        pars.latitudo >= LIMINIS_LATITUDO ? IMAGO_SCALA_AREA
        : IMAGO_SCALA_BILINEARIS, p);
}

/* textus clarus, umbra undique: in quavis pictura legitur */
interior vacuum
_inscribere (
      Imago* imago,
    Piscina* p)
{
    TabulaPixelorum t;
             chorda textus = chorda_ex_literis(TEXTUS, p);
                i32 x      = (LIMINIS_LATITUDO
                    - (i32)strlen(TEXTUS) * VI * TEXTUS_SCALA) / II;
                s32 dx;
                s32 dy;

    memset(&t, ZEPHYRUM, magnitudo(t));
    t.pixela             = (i32*)(vacuum*)imago->pixela;
    t.latitudo           = imago->latitudo;
    t.altitudo           = imago->altitudo;
    t.fenestra_latitudo  = imago->latitudo;
    t.fenestra_altitudo  = imago->altitudo;
    t.scala              = 1.0f;
    per (dy = -(s32)TEXTUS_SCALA; dy <= (s32)TEXTUS_SCALA; dy++)
    {
        per (dx = -(s32)TEXTUS_SCALA; dx <= (s32)TEXTUS_SCALA; dx++)
        {
            tabula_pixelorum_pingere_chordam_scalatam(&t,
                (i32)((s32)x + dx), (i32)((s32)TEXTUS_Y + dy), textus,
                RGBA(ZEPHYRUM, ZEPHYRUM, ZEPHYRUM, 255), TEXTUS_SCALA);
        }
    }
    tabula_pixelorum_pingere_chordam_scalatam(&t, x, TEXTUS_Y, textus,
        RGBA(255, 244, 214, 255), TEXTUS_SCALA);
}

s32
principale (
      integer   argc,
    character** argv)
{
             Piscina* p = piscina_generare_dynamicum("limen",
                 64U * 1024U * 1024U);
        ImagoFructus  lecta;
    DitheringFructus  tremula;
               Imago  tela;
               Imago  magna;
                 b32  activi[XVI];
                 i32  margo;
                 i32  k;
                 i32  c;

    si (!p || argc != IV)
    {
        fprintf(stderr,
            "usus: limen_struere <x.png> <margo> <exitus.png>\n");
        redde II;
    }
    margo  = (i32)strtoul(argv[II], NIHIL, X);
    lecta  = imago_caricare_ex_file(argv[I], p);
    si (   !lecta.successus || lecta.imago.latitudo <= II * margo + X
        || lecta.imago.altitudo <= II * margo + X)
    {
        fprintf(stderr, "limen_struere: %s legi nequit\n", argv[I]);
        redde I;
    }
    tela = _aptare(&lecta.imago, margo, p);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        activi[k] = VERUM;
    }
    si (   tela.latitudo != LIMINIS_LATITUDO
        || tela.altitudo != LIMINIS_ALTITUDO)
    {
        fprintf(stderr, "limen_struere: scalatio fracta\n");
        redde I;
    }
    tremula = dithering_atkinson_colorum(tela.pixela, tela.latitudo,
        tela.altitudo, activi, p);
    si (!tremula.successus)
    {
        fprintf(stderr, "limen_struere: Atkinson fractus\n");
        redde I;
    }
    per (k = ZEPHYRUM; k < tela.latitudo * tela.altitudo; k++)
    {
        per (c = ZEPHYRUM; c < III; c++)
        {
            tela.pixela[k * IV + c]
                = AQUINAS_PALETTE[tremula.indices[k] & 0xFU][c];
        }
        tela.pixela[k * IV + III] = 255;
    }
    _inscribere(&tela, p);
    magna = imago_scalare(&tela, tela.latitudo * LIMINIS_SCALA,
        tela.altitudo * LIMINIS_SCALA, IMAGO_SCALA_PROXIMUS, p);
    si (   !magna.pixela
        || !imago_png_scribere_rgb(&magna, argv[III], p).successus)
    {
        fprintf(stderr, "limen_struere: %s scribi nequit\n", argv[III]);
        redde I;
    }
    imprimere("%s: %u x %u\n", argv[III],
        (insignatus integer)magna.latitudo,
        (insignatus integer)magna.altitudo);
    piscina_destruere(p);
    redde ZEPHYRUM;
}
