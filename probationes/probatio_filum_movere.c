/* probatio_filum_movere.c - filum in locum movere (filum.h): filum
 * vetus substituitur, ergo scribere in temporarium et movere iterum
 * iterumque valet. Seorsum a probatio_filum.c, quae in Windows non
 * aedificatur: ibi ipsum rename CRT recusabat. */
#include "latina.h"
#include "filum.h"
#include "credo.h"
#include <stdio.h>

interior vacuum
_sectio_substituere (
    CredoContextus* c)
{
    character via[MXXIV];
    character temporaria[MXXIV];

    CREDO_NECESSE_NON_NIHIL(credo_area(c));
    sprintf(via, "%.900s/index", credo_area(c));
    sprintf(temporaria, "%.900s/index.tmp", credo_area(c));

    CREDO_GRADUS("locus vacuus");
    CREDO_NECESSE(filum_scribere_literis(temporaria, "primum"));
    CREDO_VERUM(filum_movere(temporaria, via));
    CREDO_FALSUM(filum_existit(temporaria));
    CREDO_CHORDA_AEQUALIS_LITERIS(filum_legere_totum(via, c->piscina),
        "primum");

    CREDO_GRADUS("filum vetus substituitur");
    CREDO_NECESSE(filum_scribere_literis(temporaria, "alterum"));
    CREDO_VERUM(filum_movere(temporaria, via));
    CREDO_FALSUM(filum_existit(temporaria));
    CREDO_CHORDA_AEQUALIS_LITERIS(filum_legere_totum(via, c->piscina),
        "alterum");
}

/* fons absens: FALSUM, et quod in via est manet */
interior vacuum
_sectio_absens (
    CredoContextus* c)
{
    character via[MXXIV];
    character absens[MXXIV];

    CREDO_NECESSE_NON_NIHIL(credo_area(c));
    sprintf(via, "%.900s/index", credo_area(c));
    sprintf(absens, "%.900s/nusquam", credo_area(c));
    CREDO_NECESSE(filum_scribere_literis(via, "manet"));
    CREDO_FALSUM(filum_movere(absens, via));
    CREDO_CHORDA_AEQUALIS_LITERIS(filum_legere_totum(via, c->piscina),
        "manet");
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "substituere", _sectio_substituere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "absens", _sectio_absens, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("filum_movere", SECTIONES);
}
