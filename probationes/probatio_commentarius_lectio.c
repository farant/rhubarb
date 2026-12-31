/* probatio_commentarius_lectio.c - plagula commentarii lecta: causae,
 * quadra tarda, spatia quadri unius, cursus sine summa, pagina
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "commentarius_lectio.h"
#include "commentarius_pagina.h"
#include "filum.h"
#include <string.h>

#define VIA       "build/probatio_commentarius_lectio.txt"
#define VIA_ALIA  "build/probatio_commentarius_alia.txt"

hic_manens constans character CORPUS[] =
    "commentarius 1 ludus 20260101-101010 nota brevis\n"
    "l 0 ludus\n"
    "l 1 terra 1\n"
    "t 5 gradus\n"
    "t 6 antra quaerere\n"
    "t 7 schirmum\n"
    "c 1000 90000 quadrum tardum\n"
    "q 0 2000 10\n"
    "i 0 2000 5\n"
    "i 0 2100 6\n"
    "f 0 2200 6\n"
    "f 0 3000 5\n"
    "q 0 18000 11\n"
    "i 0 18000 5\n"
    "i 0 18100 6\n"
    "f 0 58100 6\n"
    "f 0 58300 5\n"
    "e 0 58400 7\n"
    "f 0 60000 7\n"
    "i 1 10000 6\n"
    "f 1 20000 6\n"
    "k\n"
    "d 11 18000 42000 16000 6 26000 9000 125 300 2048 7500 |"
    " 6 25900 40000 5 100 300\n"
    "d 40 500000 30000 16000 7 14000 9000 125 300 0 | 7 14000 20000\n"
    "d 41 530000 31000 16000 7 15000 9000 125 300 0 |\n";

hic_manens constans character SUMMA[] =
    "s quadra 900 3 3 0 42000 16000 0 15000\n"
    "s titulus 6 900 90000 40000\n";

interior vacuum
_sectio_lectionis (
    CredoContextus* credo_contextus)
{
              Piscina* piscina = piscina_generare_dynamicum(
                  "commentarius_lectio", 1u << 20);
    CommentariiLectio* l;
        LectioSpatium  spatia[XVI];
            character  plena[2048];
                  i32  n;
                  i32  k;

    (vacuum)credo_contextus;
    strcpy(plena, CORPUS);
    strcat(plena, SUMMA);
    CREDO_VERUM (filum_scribere_literis(VIA, plena));
    l = commentarius_legere(VIA, piscina);
    CREDO_NON_NIHIL (l);
    CREDO_AEQUALIS_S32 (strcmp(l->caput,
        "ludus 20260101-101010 nota brevis"), ZEPHYRUM);

    CREDO_GRADUS("summa et tituli");
    CREDO_VERUM (l->finita);
    CREDO_AEQUALIS_I32 (l->summa.quadra, 900u);
    CREDO_VERUM (l->totum == 15000.0);
    CREDO_VERUM (l->partes[VI].propria == 90.0);
    CREDO_AEQUALIS_S32 (strcmp(l->lineae[I], "terra 1"), ZEPHYRUM);

    CREDO_GRADUS("quadra tarda cum culpis");
    CREDO_AEQUALIS_I32 (l->tardorum, III);
    CREDO_AEQUALIS_I32 (l->tarda[ZEPHYRUM].quadrum, XI);
    CREDO_VERUM (l->tarda[ZEPHYRUM].ms == 42.0);
    CREDO_VERUM (l->tarda[ZEPHYRUM].alienum == 12.5);
    CREDO_VERUM (l->tarda[ZEPHYRUM].stetit == 7.5);
    CREDO_VERUM (l->tarda[II].stetit == 0.0);
    CREDO_AEQUALIS_I32 (l->tarda[ZEPHYRUM].culparum, II);
    CREDO_AEQUALIS_I32 (l->tarda[II].culparum, ZEPHYRUM);

    CREDO_GRADUS("causae: excessus maximus primus, non numerus");
    CREDO_AEQUALIS_I32 (l->causarum, II);
    CREDO_AEQUALIS_I32 (l->causae[ZEPHYRUM].titulus, VII);
    CREDO_AEQUALIS_I32 (l->causae[ZEPHYRUM].tarda, II);
    CREDO_VERUM (l->causae[ZEPHYRUM].excessus == 29.0);
    CREDO_VERUM (l->causae[I].excessus == 26.0);

    CREDO_GRADUS("spatia quadri: priora absunt, fila omnia adsunt");
    n = commentarius_spatia_legere(l, 18000, 60000, spatia, XVI);
    CREDO_AEQUALIS_I32 (n, IV);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_VERUM (spatia[k].finis >= 18000);
    }
    CREDO_AEQUALIS_I32 (spatia[I].titulus, VI);
    CREDO_AEQUALIS_I32 (spatia[I].altitudo, I);
    CREDO_VERUM (spatia[I].finis - spatia[I].initium == 40000);
    CREDO_VERUM (spatia[II].exspectatio);
    CREDO_AEQUALIS_I32 (spatia[III].linea, I);

    CREDO_GRADUS("secundae non servatae; capacitas parva");
    CREDO_AEQUALIS_I32 (commentarius_spatia_legere(l, 500000, 530000,
        spatia, XVI), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (commentarius_spatia_legere(l, 18000, 60000,
        spatia, II), II);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_finium (
    CredoContextus* credo_contextus)
{
              Piscina* piscina = piscina_generare_dynamicum(
                  "commentarius_lectio", 1u << 20);
    CommentariiLectio* l;
                  i32  locus = ZEPHYRUM;
                  i32  k;

    (vacuum)credo_contextus;
    CREDO_GRADUS("ruina: sine summa causae tamen adsunt");
    CREDO_VERUM (filum_scribere_literis(VIA, CORPUS));
    l = commentarius_legere(VIA, piscina);
    CREDO_NON_NIHIL (l);
    CREDO_FALSUM (l->finita);
    CREDO_AEQUALIS_I32 (l->causarum, II);

    CREDO_GRADUS("aliena et absens");
    CREDO_VERUM (filum_scribere_literis(VIA_ALIA, "aliud quid\n"));
    CREDO_NIHIL (commentarius_legere(VIA_ALIA, piscina));
    CREDO_NIHIL (commentarius_legere("build/nusquam.txt", piscina));

    CREDO_GRADUS("pagina locum plagulae semel habet");
    per (k = ZEPHYRUM; COMMENTARII_PAGINA[k]; k++)
    {
        locus += strcmp(COMMENTARII_PAGINA[k],
            COMMENTARII_PAGINAE_LOCUS) == ZEPHYRUM ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (locus, I);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lectio", _sectio_lectionis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_finium, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("commentarius_lectio", SECTIONES);
}
