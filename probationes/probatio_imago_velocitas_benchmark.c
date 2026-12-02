/* probatio_imago_velocitas_benchmark.c - velocitas decodificatoris JPEG
 * domus contra stb_image (spec D12, V.4; imago T10)
 *
 * EXTRA PORTAS: suffixum _benchmark (compile_tests.sh, aedilis_porta
 * et fontes generati id praetereunt, ut probatio_flatura_benchmark).
 * Tempus strepit; porta numquam ob machinam occupatam rubescat.
 * Cursus:
 *
 *   ./bin/aedilis probationes/probatio_imago_velocitas_benchmark.c
 *   D=build/aedilis/probatio_imago_velocitas_benchmark
 *   bash $D/struere.sh && $D/probatio_imago_velocitas_benchmark
 *
 * IMAGO: 4032 x 3024 (12 MP, ut telephonum) textura ex probatione
 * scripta (gradus, margines, strepitus sors seminis fixi), per cjpeg
 * -quality 90 (4:2:0) in area credo compressa - nullum fixum magnum in
 * repositorio. cjpeg absens -> "omissum", exitus 0.
 *
 * MENSURA: clock() (tempus CPU processus), minimum trium cursuum,
 * piscina recens per cursum (allocatio inclusa; stb malloc suum habet).
 * Nostrum <= 1.5 x stb ad scalam plenam asseritur (D12); 1/8
 * refertur.
 *
 * T12: stb deletur - collatio tunc numerum stb ultimum hic mensuratum
 * (worklog imago_jpeg, T10) fixum adhibet aut tollitur.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "sors.h"
#include "processus.h"
#include "imago.h"
#include "imago_jpeg.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#define LATITUDO 4032
#define ALTITUDO 3024
#define CURSUS   III

/* textura photographica similis: gradus lenti, tegulae cum marginibus
 * acutis, strepitus - ut entropia ad imaginem veram accedat */
interior chorda
_ppm_scribere (
    Piscina* piscina)
{
    character  caput[XXXII];
          i32  longitudo_capitis;
          i32  mensura;
           i8* d;
         Sors  s;
          i32  x;
          i32  y;
       chorda  fructus;

    sprintf(caput, "P6\n%u %u\n255\n", (insignatus integer)LATITUDO,
        (insignatus integer)ALTITUDO);
    longitudo_capitis = (i32)strlen(caput);
    mensura = longitudo_capitis + LATITUDO * ALTITUDO * III;
    d = (i8*)piscina_allocare(piscina, (memoriae_index)mensura);
    memcpy(d, caput, (size_t)longitudo_capitis);
    sors_seminare(&s, 0x56454C4F, 0);
    per (y = 0; y < ALTITUDO; y++)
    {
        per (x = 0; x < LATITUDO; x++)
        {
             i8* px = d + longitudo_capitis + (y * LATITUDO + x) * III;
            i32  tegula = ((x / LXXIII) + (y / XLVII)) % V;
            i32  r = x * CC / LATITUDO + tegula * VIII;
            i32  g = y * CC / ALTITUDO + (tegula == II ? XL : 0);
            i32  b = (x + y) * C / (LATITUDO + ALTITUDO) + tegula * XII;
            i32  n = sors_intra(&s, XXIV);

            px[0]   = (i8)(r + n > CCLV ? CCLV : r + n);
            px[I]   = (i8)(g + n > CCLV ? CCLV : g + n);
            px[II]  = (i8)(b + n > CCLV ? CCLV : b + n);
        }
    }
    fructus.datum    = d;
    fructus.mensura  = mensura;
    redde fructus;
}

interior f64
_secundae (
    clock_t initium,
    clock_t finis)
{
    redde (f64)(finis - initium) / (f64)CLOCKS_PER_SEC;
}

/* minimum trium: decodificator domus ad scalam */
interior f64
_nostrum (
    constans chorda jpeg,
                i32 scala,
             Imago* exemplum)
{
    f64 optimum = 1.0e9;
    i32 k;

    per (k = 0; k < CURSUS; k++)
    {
         Piscina* piscina = piscina_generare_dynamicum("nostrum",
                                MXXIV * MXXIV);
    ImagoOptiones optiones;
     ImagoRelatio relatio;
            Imago imago;
      ImagoStatus status;
          clock_t initium;
          clock_t finis;

        memset(&optiones, ZEPHYRUM, magnitudo(optiones));
        optiones.scala  = scala;
        initium         = clock();
        status = imago_jpeg_decodere(jpeg.datum, (i32)jpeg.mensura,
            &optiones, piscina, &imago, &relatio);
        finis = clock();
        CREDO_AEQUALIS_I32((i32)status, (i32)IMAGO_STATUS_BENE);
        si (_secundae(initium, finis) < optimum)
        {
            optimum = _secundae(initium, finis);
        }
        exemplum->latitudo = imago.latitudo;
        exemplum->altitudo = imago.altitudo;
        piscina_destruere(piscina);
    }
    redde optimum;
}

interior f64
_stb (
    constans chorda jpeg)
{
    f64 optimum = 1.0e9;
    i32 k;

    per (k = 0; k < CURSUS; k++)
    {
        Piscina* piscina = piscina_generare_dynamicum("stb",
                               MXXIV * MXXIV);
    ImagoFructus fructus;
         clock_t initium;
         clock_t finis;

        initium = clock();
        fructus = imago_caricare_ex_memoria(jpeg.datum,
            (i32)jpeg.mensura,
            piscina);
        finis = clock();
        CREDO_VERUM(fructus.successus);
        si (_secundae(initium, finis) < optimum)
        {
            optimum = _secundae(initium, finis);
        }
        piscina_destruere(piscina);
    }
    redde optimum;
}

interior vacuum
_velocitas_probare (
    CredoContextus* c)
{
    constans character* area = credo_area(c);
             character  via_ppm[DXII];
             character  via_jpeg[DXII];
                chorda  ppm;
                chorda  jpeg;
                 Imago  plena;
                 Imago  octava;
                   f64  nostrum;
                   f64  stb;
                   f64  nostrum_octava;
     ProcessusResultus  r;
    constans character* argumenta[VII];

    CREDO_NECESSE_NON_NIHIL(area);
    sprintf(via_ppm, "%s/textura.ppm", area);
    sprintf(via_jpeg, "%s/textura.jpg", area);
    ppm = _ppm_scribere(c->piscina);
    CREDO_NECESSE(filum_scribere(via_ppm, ppm));

    argumenta[0]    = "cjpeg";
    argumenta[I]    = "-quality";
    argumenta[II]   = "90";
    argumenta[III]  = "-outfile";
    argumenta[IV]   = via_jpeg;
    argumenta[V]    = via_ppm;
    argumenta[VI]   = NIHIL;
    r               = processus_exsequi(argumenta, LX * M, c->piscina);
    si (!r.successus || r.codex_exitus != 0)
    {
        imprimere("  omissum: cjpeg abest aut fefellit\n");
        redde;
    }
    jpeg = filum_legere_totum(via_jpeg, c->piscina);
    CREDO_NECESSE_NON_NIHIL(jpeg.datum);

    nostrum         = _nostrum(jpeg, I, &plena);
    stb             = _stb(jpeg);
    nostrum_octava  = _nostrum(jpeg, VIII, &octava);
    CREDO_AEQUALIS_I32(plena.latitudo, LATITUDO);
    CREDO_AEQUALIS_I32(octava.latitudo, LATITUDO / VIII);

    imprimere("  jpeg %ux%u: %u octeti (cjpeg -quality 90, 4:2:0)\n",
        (insignatus integer)LATITUDO, (insignatus integer)ALTITUDO,
        (insignatus integer)jpeg.mensura);
    imprimere("  nostrum 1/1: %.1f ms\n", nostrum * 1000.0);
    imprimere("  stb     1/1: %.1f ms\n", stb * 1000.0);
    imprimere("  nostrum 1/8: %.1f ms\n", nostrum_octava * 1000.0);
    imprimere("  ratio nostrum/stb: %.2f (D12: <= 1.50)\n", nostrum
        / stb);
    CREDO_VERUM(nostrum <= stb * 1.5);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "velocitas", _velocitas_probare, NIHIL, NIHIL, "lentus", NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("imago_velocitas", SECTIONES);
}
