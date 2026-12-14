/* probatio_secretum.c - Probationes plagularum secretarum */
#include "latina.h"
#include "secretum.h"
#include "filum.h"
#include "chorda.h"
#include "piscina.h"
#include "credo.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* via in area sectionis (credo_area) */
interior constans character*
_in_area (
         CredoContextus* c,
     constans character* titulus)
{
    redde chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        credo_area(c), c->piscina), chorda_ex_literis(titulus,
        c->piscina), c->piscina), c->piscina);
}

/* plagulam ALIIS aperire: sub POSIX modus 0644; in Windows introitus
 * "omnes legunt" (SID S-1-1-0, nomen a lingua systematis liberum) */
interior b32
_aliis_aperire (
    constans character* via)
{
#ifdef _WIN32
    character iussum[DCC];

    si (strlen(via) > D)
    {
        redde FALSUM;
    }
    sprintf(iussum, "icacls \"%s\" /grant *S-1-1-0:R >nul 2>&1", via);
    redde system(iussum) == ZEPHYRUM;
#else
    redde filum_modum_ponere(via, 0644);
#endif
}


    /* ==================================================
     * PROBARE: scripta legitur; supra exsistentem non scribitur
     * ================================================== */

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    constans character* via;
                    i8  datum[XVI];
                    i8  alveus[XXXII];
                   i32  lecta;
                   i32  i;

    CREDO_NECESSE(filum_directorium_creare_cum_parentibus(
        credo_area(c)));
    via = _in_area(c, "/secretum");
    (vacuum)filum_delere(via);
    per (i = ZEPHYRUM; i < XVI; i++)
    {
        datum[i] = (i8)(i * VII + III);
    }
    CREDO_AEQUALIS_I32((i32)secretum_scribere_novum(via, datum, XVI),
        (i32)SECRETUM_BENE);
    lecta = ZEPHYRUM;
    CREDO_AEQUALIS_I32((i32)secretum_legere(via, alveus, XXXII, &lecta),
        (i32)SECRETUM_BENE);
    CREDO_AEQUALIS_I32(lecta, XVI);
    CREDO_VERUM(memcmp(alveus, datum, (size_t)XVI) == ZEPHYRUM);

    /* iterum: recusatur, contentum manet */
    memset(datum, 0x5A, magnitudo(datum));
    CREDO_AEQUALIS_I32((i32)secretum_scribere_novum(via, datum, XVI),
        (i32)SECRETUM_EXSTAT);
    CREDO_AEQUALIS_I32((i32)secretum_legere(via, alveus, XXXII, &lecta),
        (i32)SECRETUM_BENE);
    CREDO_AEQUALIS_I32((i32)alveus[ZEPHYRUM], III);

    /* plagula longior quam capacitas: lecta == capacitas */
    CREDO_AEQUALIS_I32((i32)secretum_legere(via, alveus, VIII, &lecta),
        (i32)SECRETUM_BENE);
    CREDO_AEQUALIS_I32(lecta, VIII);
    (vacuum)filum_delere(via);
}


    /* ==================================================
     * PROBARE: plagula aliis patens RECUSATUR
     * ================================================== */

interior vacuum
_sectio_patet (
    CredoContextus* c)
{
    constans character* via;
                    i8  datum[VIII];
                    i8  alveus[XVI];
                   i32  lecta;
                   i32  i;

    CREDO_NECESSE(filum_directorium_creare_cum_parentibus(
        credo_area(c)));
    via = _in_area(c, "/patens");
    (vacuum)filum_delere(via);
    memset(datum, 0x33, magnitudo(datum));
    CREDO_NECESSE((i32)secretum_scribere_novum(via, datum, VIII)
        == (i32)SECRETUM_BENE);
    CREDO_NECESSE(_aliis_aperire(via));

    memset(alveus, 0x7F, magnitudo(alveus));
    lecta = V;
    CREDO_AEQUALIS_I32((i32)secretum_legere(via, alveus, XVI, &lecta),
        (i32)SECRETUM_PATET);
    /* nihil secreti redditur */
    CREDO_AEQUALIS_I32(lecta, ZEPHYRUM);
    per (i = ZEPHYRUM; i < XVI; i++)
    {
        CREDO_AEQUALIS_I32((i32)alveus[i], ZEPHYRUM);
    }
    (vacuum)filum_delere(via);
}


    /* ==================================================
     * PROBARE: absens, directorium, argumenta mala
     * ================================================== */

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
    constans character* via;
                    i8  alveus[XVI];
                   i32  lecta;

    CREDO_NECESSE(filum_directorium_creare_cum_parentibus(
        credo_area(c)));
    via = _in_area(c, "/nulla");
    (vacuum)filum_delere(via);
    lecta = V;
    CREDO_AEQUALIS_I32((i32)secretum_legere(via, alveus, XVI, &lecta),
        (i32)SECRETUM_ABEST);
    CREDO_AEQUALIS_I32(lecta, ZEPHYRUM);

    /* directorium plagula secreta non est */
    CREDO_VERUM((i32)secretum_legere(credo_area(c), alveus, XVI, &lecta)
        != (i32)SECRETUM_BENE);

    CREDO_AEQUALIS_I32((i32)secretum_legere(NIHIL, alveus, XVI, &lecta),
        (i32)SECRETUM_ERROR);
    CREDO_AEQUALIS_I32((i32)secretum_legere(via, NIHIL, XVI, &lecta),
        (i32)SECRETUM_ERROR);
    CREDO_AEQUALIS_I32((i32)secretum_legere(via, alveus, ZEPHYRUM,
        &lecta), (i32)SECRETUM_ERROR);
    CREDO_AEQUALIS_I32((i32)secretum_scribere_novum(NIHIL, alveus, XVI),
        (i32)SECRETUM_ERROR);
    CREDO_AEQUALIS_I32((i32)secretum_scribere_novum(via, NIHIL, XVI),
        (i32)SECRETUM_ERROR);
    CREDO_FALSUM(filum_existit(via));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aliis patens", _sectio_patet, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("secretum", SECTIONES);
}
