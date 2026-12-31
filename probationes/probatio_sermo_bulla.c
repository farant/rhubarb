/* probatio_sermo_bulla.c - bullae plures in schirmo, pallor, vita
 * lineae (pictura ipsa: probatio_loquela, probatio_lamina) */
#include "latina.h"
#include "sermo_bulla.h"
#include "piscina.h"
#include "credo.h"
#include <string.h>

interior vacuum
_aream_addere (
    SermoAreae* a,
           s32  x,
           s32  y,
           i32  latitudo,
           i32  altitudo)
{
    a->areae[a->numerus].x         = x;
    a->areae[a->numerus].y         = y;
    a->areae[a->numerus].latitudo  = latitudo;
    a->areae[a->numerus].altitudo  = altitudo;
    a->numerus++;
}

interior vacuum
_sectio_pellere (
    CredoContextus* c)
{
    SermoAreae a;
           s32 y = 200;

    (vacuum)c;
    memset(&a, ZEPHYRUM, magnitudo(a));
    CREDO_GRADUS("locus vacuus: manet");
    CREDO_VERUM(sermo_bullam_pellere(&a, 100, &y, 200, 80, 720));
    CREDO_AEQUALIS_S32(y, 200);

    CREDO_GRADUS("occupatus: sursum, super ambas");
    _aream_addere(&a, 150, 220, 200, 80);
    CREDO_VERUM(sermo_bullam_pellere(&a, 100, &y, 200, 80, 720));
    CREDO_AEQUALIS_S32(y, 140);
    _aream_addere(&a, 90, 100, 50, 60);
    y = 200;
    CREDO_VERUM(sermo_bullam_pellere(&a, 100, &y, 200, 80, 720));
    CREDO_AEQUALIS_S32(y, 20);

    CREDO_GRADUS("iuxta: non tangitur");
    y = 200;
    CREDO_VERUM(sermo_bullam_pellere(&a, 350, &y, 200, 80, 720));
    CREDO_AEQUALIS_S32(y, 200);

    CREDO_GRADUS("supra locus deest: deorsum; nusquam: FALSUM");
    a.numerus = ZEPHYRUM;
    _aream_addere(&a, 0, 10, 500, 100);
    y = 30;
    CREDO_VERUM(sermo_bullam_pellere(&a, 100, &y, 200, 80, 720));
    CREDO_AEQUALIS_S32(y, 110);
    y = 30;
    CREDO_FALSUM(sermo_bullam_pellere(&a, 100, &y, 200, 80, 150));
    CREDO_AEQUALIS_S32(y, 30);
}

interior vacuum
_sectio_vita (
    CredoContextus* c)
{
    SermoBulla b;
        chorda fons = sermo_plagulam_legere("linguae/latina",
            "latina.ttf", c->piscina);
        chorda nulla;
           i32 k;

    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    CREDO_FALSUM(sermo_bullam_incipere(&b, nulla, c->piscina));
    CREDO_NECESSE(sermo_bullam_incipere(&b, fons, c->piscina));
    CREDO_LITERAE_AEQUALES(sermo_bullae_textus(&b), "");

    CREDO_GRADUS("numerus in lineam; finita postquam composita est");
    sermo_bullam_dicere(&b, chorda_ex_literis("Quinque: @.",
        c->piscina), V);
    CREDO_LITERAE_AEQUALES(sermo_bullae_textus(&b), "Quinque: 5.");
    sermo_bullam_gradui(&b, 5000);
    CREDO_FALSUM(sermo_bulla_finita(&b));
    CREDO_VERUM(sermo_bullam_componere(&b, NIHIL, ZEPHYRUM, 1280, 720));
    per (k = ZEPHYRUM; k < C; k++)
    {
        sermo_bullam_gradui(&b, L);
    }
    CREDO_VERUM(sermo_bulla_finita(&b));

    CREDO_GRADUS("pallescit, deinde abest; nova linea pallorem delet");
    sermo_bullam_solvere(&b);
    sermo_bullam_gradui(&b, C);
    CREDO_VERUM(b.patet);
    CREDO_FALSUM(sermo_bulla_finita(&b));
    sermo_bullam_dicere(&b, chorda_ex_literis("Iterum.", c->piscina),
        ZEPHYRUM);
    CREDO_VERUM(b.evanescit == ZEPHYRUM);
    CREDO_VERUM(sermo_bullam_componere(&b, NIHIL, ZEPHYRUM, 1280, 720));
    sermo_bullam_solvere(&b);
    sermo_bullam_gradui(&b, SERMO_BULLAE_EVANESCENS);
    CREDO_FALSUM(b.patet);

    CREDO_GRADUS("numquam picta: statim abest");
    sermo_bullam_dicere(&b, chorda_ex_literis("Nihil.", c->piscina),
        ZEPHYRUM);
    sermo_bullam_solvere(&b);
    CREDO_FALSUM(b.patet);
    sermo_bullam_claudere(&b);
    CREDO_FALSUM(b.valet);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "pellere", _sectio_pellere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vita", _sectio_vita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sermo_bulla", SECTIONES);
}
