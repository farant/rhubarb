/* probatio_ansae.c - ansae cum generatione: capere, solvere, ansa
 * vetus negata, tabula plena, tituli, relatio vivarum */
#include "latina.h"
#include "piscina.h"
#include "ansae.h"
#include "credo.h"
#include <string.h>

interior vacuum
_sectio_cyclus (
    CredoContextus* c)
{
    Ansae a;
      i32 prima;
      i32 secunda;
      i32 tertia;

    CREDO_GRADUS("initium");
    CREDO_NECESSE(ansae_initiare(&a, c->piscina, IV));
    CREDO_AEQUALIS_I32(ansae_vivae(&a), ZEPHYRUM);
    CREDO_AEQUALIS_S32(ansae_index(&a, ZEPHYRUM), -1);

    CREDO_GRADUS("ansae captae inter se differunt et vivunt");
    prima    = ansae_capere(&a, "prima");
    secunda  = ansae_capere(&a, "secunda");
    CREDO_INAEQUALITAS_I32(prima, ZEPHYRUM);
    CREDO_INAEQUALITAS_I32(secunda, ZEPHYRUM);
    CREDO_INAEQUALITAS_I32(prima, secunda);
    CREDO_AEQUALIS_S32(ansae_index(&a, prima), ZEPHYRUM);
    CREDO_AEQUALIS_S32(ansae_index(&a, secunda), I);
    CREDO_AEQUALIS_I32(ansae_vivae(&a), II);

    CREDO_GRADUS("ansa soluta non iam valet, nec bis solvitur");
    CREDO_VERUM(ansae_solvere(&a, prima));
    CREDO_AEQUALIS_S32(ansae_index(&a, prima), -1);
    CREDO_FALSUM(ansae_solvere(&a, prima));
    CREDO_AEQUALIS_I32(ansae_vivae(&a), I);
    CREDO_AEQUALIS_S32(ansae_index(&a, secunda), I);

    CREDO_GRADUS("locus iterum datus: ansa vetus adhuc negatur");
    tertia = ansae_capere(&a, "tertia");
    CREDO_AEQUALIS_S32(ansae_index(&a, tertia), ZEPHYRUM);
    CREDO_INAEQUALITAS_I32(tertia, prima);
    CREDO_AEQUALIS_S32(ansae_index(&a, prima), -1);
    CREDO_FALSUM(ansae_solvere(&a, prima));
    CREDO_AEQUALIS_I32(ansae_vivae(&a), II);

    CREDO_GRADUS("ansae falsae negantur");
    CREDO_AEQUALIS_S32(ansae_index(&a, 0x00010009u), -1);
    CREDO_AEQUALIS_S32(ansae_index(&a, 0xFFFFFFFFu), -1);
    CREDO_AEQUALIS_S32(ansae_index(&a, III), -1);
    CREDO_AEQUALIS_S32(ansae_index(NIHIL, secunda), -1);
    CREDO_FALSUM(ansae_solvere(NIHIL, secunda));
}

interior vacuum
_sectio_plena (
    CredoContextus* c)
{
    Ansae a;
      i32 ansae[III];
      i32 k;

    CREDO_GRADUS("tabula plena ZEPHYRUM reddit; locus solutus redit");
    CREDO_NECESSE(ansae_initiare(&a, c->piscina, III));
    per (k = ZEPHYRUM; k < III; k++)
    {
        ansae[k] = ansae_capere(&a, "res");
        CREDO_INAEQUALITAS_I32(ansae[k], ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(ansae_capere(&a, "nimia"), ZEPHYRUM);
    CREDO_AEQUALIS_I32(ansae_vivae(&a), III);
    CREDO_VERUM(ansae_solvere(&a, ansae[I]));
    CREDO_INAEQUALITAS_I32(ansae_capere(&a, "nova"), ZEPHYRUM);
    CREDO_AEQUALIS_I32(ansae_capere(&a, "nimia"), ZEPHYRUM);

    CREDO_GRADUS("multi cycli unius loci: omnes veteres negantur");
    CREDO_NECESSE(ansae_initiare(&a, c->piscina, I));
    ansae[ZEPHYRUM] = ansae_capere(&a, "res");
    per (k = ZEPHYRUM; k < M; k++)
    {
        i32 vetus = ansae[ZEPHYRUM];

        CREDO_NECESSE(ansae_solvere(&a, vetus));
        ansae[ZEPHYRUM] = ansae_capere(&a, "res");
        CREDO_NECESSE(ansae[ZEPHYRUM] != ZEPHYRUM);
        CREDO_NECESSE(ansae_index(&a, vetus) == -1);
    }
    CREDO_AEQUALIS_I32(ansae_vivae(&a), I);

    CREDO_GRADUS("initium pravum negatur");
    CREDO_FALSUM(ansae_initiare(&a, c->piscina, ZEPHYRUM));
    CREDO_FALSUM(ansae_initiare(&a, c->piscina,
        ANSAE_CAPACITAS_MAXIMA + I));
    CREDO_FALSUM(ansae_initiare(&a, NIHIL, IV));
    CREDO_FALSUM(ansae_initiare(NIHIL, c->piscina, IV));
    CREDO_AEQUALIS_I32(ansae_capere(&a, "res"), ZEPHYRUM);
}

interior vacuum
_sectio_tituli (
    CredoContextus* c)
{
        Ansae a;
    character longus_titulus[C];
          i32 prima;
          i32 secunda;
          i32 tertia;

    CREDO_NECESSE(ansae_initiare(&a, c->piscina, VIII));
    memset(longus_titulus, 'x', magnitudo(longus_titulus) - I);
    longus_titulus[magnitudo(longus_titulus) - I] = '\0';

    CREDO_GRADUS("titulus servatur, NIHIL nominatur, longus truncatur");
    prima    = ansae_capere(&a, "textura fungi");
    secunda  = ansae_capere(&a, NIHIL);
    tertia   = ansae_capere(&a, longus_titulus);
    CREDO_LITERAE_AEQUALES(ansae_titulus(&a, prima), "textura fungi");
    CREDO_LITERAE_AEQUALES(ansae_titulus(&a, secunda),
        "(sine titulo)");
    CREDO_AEQUALIS_I32((i32)strlen(ansae_titulus(&a, tertia)),
        ANSAE_TITULUS_MAXIMUS - I);

    CREDO_GRADUS("relatio vivarum ordine loci");
    CREDO_AEQUALIS_I32(ansae_viva(&a, ZEPHYRUM), prima);
    CREDO_AEQUALIS_I32(ansae_viva(&a, I), secunda);
    CREDO_AEQUALIS_I32(ansae_viva(&a, II), tertia);
    CREDO_AEQUALIS_I32(ansae_viva(&a, III), ZEPHYRUM);
    CREDO_VERUM(ansae_solvere(&a, prima));
    CREDO_AEQUALIS_I32(ansae_viva(&a, ZEPHYRUM), secunda);
    CREDO_LITERAE_AEQUALES(ansae_titulus(&a, prima), "");
    CREDO_AEQUALIS_I32(ansae_viva(NIHIL, ZEPHYRUM), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "cyclus", _sectio_cyclus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plena", _sectio_plena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tituli", _sectio_tituli, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ansae", SECTIONES);
}
