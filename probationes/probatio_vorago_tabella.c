/* probatio_vorago_tabella.c - electio campi: bullae magnae, digitus,
 * cursor */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "vorago_campi.h"
#include "vorago_campus.h"
#include "vorago_tabella.h"
#include <stdio.h>
#include <string.h>

hic_manens constans character* constans TITULI[] = {
    "The meadow", "The orchard", "The sheepfold", "The market",
    "The quarry", "f", "g", "h", "i"
};
hic_manens constans i32 OPTIMA[] = { 6943u, 0u, 60u, 0u, 0u, 0u, 0u, 0u,
    0u };

/* omnes intra tabulam, nulla alteram tangit, textus intra bullam;
 * latitudo et altitudo minima (CCCXX = fenestra tota) */
interior vacuum
_bullae_sanae (
    constans VoragoTabella* t,
                       s32  latitudo,
                       s32  altitudo)
{
    b32 bene = VERUM;
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < t->numerus; k++)
    {
        constans VoragoBulla* b = &t->bullae[k];

        bene = bene && b->x >= 0 && b->y >= 0 && b->x + b->latitudo
            <= VORAGO_TABELLAE_LATITUDO && b->y + b->altitudo
            <= VORAGO_TABELLAE_ALTITUDO && b->latitudo >= latitudo
            && b->altitudo >= altitudo
            && (s32)strlen(b->textus) * 6 < b->latitudo - 4
            && (s32)strlen(b->nota) * 6 < b->latitudo - 4;
        per (j = ZEPHYRUM; j < k; j++)
        {
            constans VoragoBulla* c = &t->bullae[j];

            bene = bene && (b->x >= c->x + c->latitudo
                || c->x >= b->x + b->latitudo
                || b->y >= c->y + c->altitudo
                || c->y >= b->y + b->altitudo);
        }
    }
    CREDO_VERUM (bene);
}

interior vacuum
_sectio_locorum (vacuum)
{
    VoragoTabella t;
              i32 k;

    imprimere("--- loca ---\n");
    per (k = I; k <= VORAGO_BULLAE_MAXIMAE; k++)
    {
        vorago_tabellam_electionis(&t, TITULI, OPTIMA, k, ZEPHYRUM);
        CREDO_AEQUALIS_I32 (t.numerus, k);
        _bullae_sanae(&t, 90, 40);
    }
    vorago_tabellam_pausae(&t, VERUM, II);
    CREDO_AEQUALIS_I32 (t.numerus, V);
    _bullae_sanae(&t, 90, 24);
    CREDO_AEQUALIS_S32 (strcmp(t.bullae[III].textus, "Ghost: on"),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (strcmp(t.bullae[IV].textus, "Sound: middle"),
        ZEPHYRUM);
    vorago_tabellam_movere(&t, 0, 1);
    CREDO_VERUM (vorago_tabellae_electa(&t)->iussum
        == VORAGO_IUSSUM_UMBRA);
    vorago_tabellam_movere(&t, 1, 0);
    CREDO_VERUM (vorago_tabellae_electa(&t)->iussum
        == VORAGO_IUSSUM_SONUS);
    vorago_tabellam_movere(&t, -1, 0);
    vorago_tabellam_movere(&t, 0, -1);
    CREDO_VERUM (vorago_tabellae_electa(&t)->iussum
        == VORAGO_IUSSUM_PERGE);
    vorago_tabellam_victoriae(&t, VERUM);
    CREDO_AEQUALIS_I32 (t.numerus, III);
    CREDO_VERUM (vorago_tabellae_electa(&t)->iussum
        == VORAGO_IUSSUM_PROXIMUS);
    _bullae_sanae(&t, 90, 40);
    vorago_tabellam_victoriae(&t, FALSUM);
    CREDO_AEQUALIS_I32 (t.numerus, II);
    CREDO_VERUM (vorago_tabellae_electa(&t)->iussum
        == VORAGO_IUSSUM_ITERUM);
    vorago_tabellam_reddendi(&t);
    CREDO_AEQUALIS_I32 (t.numerus, II);
    _bullae_sanae(&t, 90, 40);
    CREDO_VERUM (vorago_tabellae_electa(&t)->iussum
        == VORAGO_IUSSUM_REDDE);
    vorago_tabellam_movere(&t, 1, 0);
    CREDO_VERUM (vorago_tabellae_electa(&t)->iussum
        == VORAGO_IUSSUM_NEGA);
    vorago_tabellam_ludi(&t);
    _bullae_sanae(&t, 32, 24);
}

interior vacuum
_sectio_digiti (vacuum)
{
           VoragoTabella  t;
    constans VoragoBulla* b;

    imprimere("--- digitus ---\n");
    vorago_tabellam_electionis(&t, TITULI, OPTIMA, V, II);
    CREDO_AEQUALIS_I32 (t.cursor, II);
    CREDO_AEQUALIS_S32 (strcmp(t.bullae[ZEPHYRUM].nota, "Best 1:55.7"),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32 (strcmp(t.bullae[I].nota, "Not done yet"),
        ZEPHYRUM);
    b = &t.bullae[III];
    vorago_tabellam_premere(&t, b->x + 1, b->y + 1);
    CREDO_AEQUALIS_I32 (t.cursor, III);
    b = vorago_tabellam_solvere(&t, b->x + 40, b->y + 20);
    CREDO_NECESSE (b != NIHIL);
    CREDO_VERUM (b->iussum == VORAGO_IUSSUM_CAMPUS);
    CREDO_AEQUALIS_I32 (b->campus, III);
    /* solutio sine pressione, alibi, extra: nihil */
    CREDO_VERUM (!vorago_tabellam_solvere(&t, b->x + 1, b->y + 1));
    vorago_tabellam_premere(&t, b->x + 1, b->y + 1);
    CREDO_VERUM (!vorago_tabellam_solvere(&t, t.bullae[I].x + 1,
        t.bullae[I].y + 1));
    vorago_tabellam_premere(&t, 0, 0);
    CREDO_VERUM (!vorago_tabellam_solvere(&t, 0, 0));
    vorago_tabellam_premere(&t, -1, -1);
    CREDO_VERUM (!vorago_tabellam_solvere(&t, -1, -1));
    /* dum luditur claves nihil eligunt, digitus pausam */
    vorago_tabellam_ludi(&t);
    vorago_tabellam_movere(&t, 1, 1);
    CREDO_VERUM (!vorago_tabellae_electa(&t));
    vorago_tabellam_premere(&t, 300, 10);
    CREDO_VERUM (!vorago_tabellae_electa(&t));
    b = vorago_tabellam_solvere(&t, 300, 10);
    CREDO_VERUM (b && b->iussum == VORAGO_IUSSUM_PAUSA);
}

interior vacuum
_sectio_cursoris (vacuum)
{
    VoragoTabella t;

    imprimere("--- cursor ---\n");
    vorago_tabellam_electionis(&t, TITULI, OPTIMA, V, ZEPHYRUM);
    vorago_tabellam_movere(&t, -1, 0);
    CREDO_AEQUALIS_I32 (t.cursor, ZEPHYRUM);
    vorago_tabellam_movere(&t, 1, 0);
    vorago_tabellam_movere(&t, 1, 0);
    vorago_tabellam_movere(&t, 1, 0);
    CREDO_AEQUALIS_I32 (t.cursor, II);
    /* infra nulla tertia: ultima */
    vorago_tabellam_movere(&t, 0, 1);
    CREDO_AEQUALIS_I32 (t.cursor, IV);
    vorago_tabellam_movere(&t, 1, 1);
    CREDO_AEQUALIS_I32 (t.cursor, IV);
    vorago_tabellam_movere(&t, -1, 0);
    vorago_tabellam_movere(&t, 0, -1);
    CREDO_AEQUALIS_I32 (t.cursor, ZEPHYRUM);
}

/* tituli camporum infixorum leguntur et in bullas eunt */
interior vacuum
_sectio_titulorum (
    Piscina* piscina)
{
    character literae[VORAGO_BULLAE_MAXIMAE]
        [VORAGO_TITULUS_MAXIMUS];
     constans character* tituli[VORAGO_BULLAE_MAXIMAE];
          VoragoTabella  t;
                    i32  k;

    imprimere("--- tituli ---\n");
    CREDO_NECESSE (vorago_campi_numerus() <= VORAGO_BULLAE_MAXIMAE);
    per (k = ZEPHYRUM; k < vorago_campi_numerus(); k++)
    {
        CREDO_VERUM (vorago_campus_inscriptio(vorago_campi_textus(k),
            literae[k], piscina));
        tituli[k] = literae[k];
    }
    vorago_tabellam_electionis(&t, tituli, OPTIMA,
        vorago_campi_numerus(), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (strcmp(t.bullae[ZEPHYRUM].textus,
        "The meadow"), ZEPHYRUM);
    _bullae_sanae(&t, 90, 40);
    CREDO_FALSUM (vorago_campus_inscriptio(vorago_campi_textus(
        vorago_campi_numerus()), literae[ZEPHYRUM], piscina));
}

s32
principale (vacuum)
{
    Piscina* piscina;
        b32  praeteritus;

    piscina = piscina_generare_dynamicum("probatio_vorago_tabella",
        M * M);
    credo_aperire(piscina);
    _sectio_locorum();
    _sectio_digiti();
    _sectio_cursoris();
    _sectio_titulorum(piscina);
    credo_imprimere_compendium();
    praeteritus = credo_omnia_praeterierunt();
    credo_claudere();
    piscina_destruere(piscina);
    redde praeteritus ? ZEPHYRUM : I;
}
