/* probatio_stml_stricte.c - lectio stricta: quod ignotum est
 * recusatur, linea et causa nominatis */
#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "internamentum.h"
#include "stml_stricte.h"
#include <string.h>

hic_manens constans character* constans LICITA[] = {
    "id", "x", NIHIL
};

interior StmlNodus*
_radix (
         CredoContextus* c,
     constans character* textus)
{
    StmlResultus r = stml_legere_ex_literis(textus, c->piscina,
        internamentum_creare(c->piscina));

    redde r.successus ? r.elementum_radix : NIHIL;
}

interior vacuum
_sectio_stricte (
    CredoContextus* c)
{
     StmlNodus* n = _radix(c, "<res id=\"turris\" x=\"2.5\"/>");
     character  causa[STML_STRICTE_CAUSA];
     character  alveus[VI];
           f32  x;

    CREDO_NECESSE(n != NIHIL);
    CREDO_VERUM(stml_stricte_elementum_est(n, "res"));
    CREDO_FALSUM(stml_stricte_elementum_est(n, "re"));
    CREDO_FALSUM(stml_stricte_elementum_est(NIHIL, "res"));
    CREDO_VERUM(stml_stricte_attributa_licita(causa, n, LICITA));

    CREDO_GRADUS("numerus: fines, absens, causa");
    CREDO_VERUM(stml_stricte_numerus(causa, n, "x", 0.0f, 0.0f, 3.0f,
        &x));
    CREDO_F32_PROXIMUS(x, 2.5f, 0.0f);
    CREDO_VERUM(stml_stricte_numerus(causa, n, "y", 7.0f, 0.0f, 3.0f,
        &x));
    CREDO_F32_PROXIMUS(x, 7.0f, 0.0f);
    CREDO_FALSUM(stml_stricte_numerus(causa, n, "x", 0.0f, 0.0f, 2.0f,
        &x));
    CREDO_AEQUALIS_I32((i32)strcmp(causa, "line 1: <res> has a value"
        " that is not a number in range, attribute 'x'"), ZEPHYRUM);
    CREDO_FALSUM(stml_stricte_numerus(causa, n, "id", 0.0f, 0.0f,
        2.0f, &x));

    CREDO_GRADUS("textus truncatur; integer recusat");
    CREDO_VERUM(stml_stricte_textus(n, "id", alveus, VI));
    CREDO_AEQUALIS_I32((i32)strcmp(alveus, "turri"), ZEPHYRUM);
    CREDO_FALSUM(stml_stricte_textus_integer(n, "id", alveus, VI));
    CREDO_AEQUALIS_I32((i32)alveus[ZEPHYRUM], ZEPHYRUM);
    CREDO_VERUM(stml_stricte_textus_integer(n, "x", alveus, VI));
    CREDO_FALSUM(stml_stricte_textus(n, "nusquam", alveus, VI));

    CREDO_GRADUS("attributum ignotum nominatur");
    n = _radix(c, "<res id=\"a\" z=\"1\"/>");
    CREDO_NECESSE(n != NIHIL);
    CREDO_FALSUM(stml_stricte_attributa_licita(causa, n, LICITA));
    CREDO_AEQUALIS_I32((i32)strcmp(causa,
        "line 1: <res> has an unknown attribute 'z'"), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "stricte", _sectio_stricte, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("stml_stricte", SECTIONES);
}
