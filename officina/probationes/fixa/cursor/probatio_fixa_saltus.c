/* probatio_fixa_saltus.c - fixtura cursoris (M5b I.4)
 *
 * Suita credo v2 quae sub machinula ut nativa currere debet:
 * sectio prima per CREDO_NECESSE sex vocationes profunde abrumpitur
 * (longjmp credonis trans tabulata interpretis), fractura
 * EXSPECTATA - suita transit; sectio secunda CREDO_NON_RUIT habet
 * (fork interpretatum). Effusio nativa: probatio_fixa_saltus.stdout
 * iuxta (./officina/captare.sh -fixa eam figit).
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include <stdio.h>

interior s32
_descendere (
    s32 gradus)
{
    si (gradus == ZEPHYRUM)
    {
        CREDO_NECESSE (gradus != ZEPHYRUM);
        imprimere("post necesse (numquam)\n");
        redde ZEPHYRUM;
    }
    redde _descendere(gradus - I) + I;
}

interior vacuum
_sectio_abrupta (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_AEQUALIS_S32 (I, I);
    (vacuum)_descendere(VI);
    imprimere("post descensum (numquam)\n");
    CREDO_VERUM (FALSUM);
}

interior vacuum
_sectio_sequens (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("fixa_saltus", CCLVI);

    (vacuum)c;
    CREDO_NON_NIHIL (p);
    CREDO_NON_RUIT (imprimere(""));
    CREDO_AEQUALIS_S32 (II, II);
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "abrupta", _sectio_abrupta, NIHIL, NIHIL, NIHIL,
        "fixtura: NECESSE consulto fractum" },
    { "sequens", _sectio_sequens, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fixa_saltus", SECTIONES);
}
