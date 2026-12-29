/* probatio_umbratores_conditi.c - umbratores versi in disco */
#include "latina.h"
#include "chorda.h"
#include "filum.h"
#include "piscina.h"
#include "umbratores_conditi.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

/* via sub area sectionis (credo_area), non in build/ arboris: fabrica
 * scripturam extra aream membri recusat ('scripsit extra vestigium') */
interior constans character*
_sub_radice (
        CredoContextus* c,
    constans character* suffixum)
{
    constans character* area = credo_area(c);
                chorda  via;

    si (area == NIHIL)
    {
        area = "build";
    }
    via = chorda_concatenare(chorda_ex_literis(area, c->piscina),
        chorda_ex_literis(suffixum, c->piscina), c->piscina);
    redde chorda_ut_cstr(via, c->piscina);
}

interior constans character*
_sedes (
    CredoContextus* c)
{
    redde _sub_radice(c, "/umbratores/intus/sedes");
}

interior i32
_partes_facere (
                chorda* partes,
               Piscina* piscina,
    constans character* compilator,
    constans character* fons)
{
    partes[0]   = chorda_ex_literis("Direct3D", piscina);
    partes[I]   = chorda_ex_literis(compilator, piscina);
    partes[II]  = chorda_ex_literis(fons, piscina);
    redde III;
}

/* plagula unica quam sedes habet: via eius per clavem eandem */
interior b32
_reddit (
        CredoContextus* c,
       constans chorda* partes,
    constans character* codex)
{
    chorda lectus;

    redde umbratores_conditi_legere(_sedes(c), partes, III, c->piscina,
        &lectus) && chorda_aequalis_literis(lectus, codex);
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    chorda p[III];
    chorda q[III];
    chorda lectus;

    (vacuum)filum_arborem_delere(_sub_radice(c, "/umbratores"));
    (vacuum)_partes_facere(p, c->piscina, "XLVII", "fons umbratoris");
    CREDO_GRADUS("frigidus: nihil; sedes quae deest creatur");
    CREDO_FALSUM(_reddit(c, p, "codex"));
    CREDO_VERUM(umbratores_conditi_scribere(_sedes(c), I, p, III,
        chorda_ex_literis("codex", c->piscina)));
    CREDO_VERUM(_reddit(c, p, "codex"));

    CREDO_GRADUS("pars quaelibet mutata: alia clavis");
    (vacuum)_partes_facere(q, c->piscina, "XLVIII", "fons umbratoris");
    CREDO_FALSUM(_reddit(c, q, "codex"));
    (vacuum)_partes_facere(q, c->piscina, "XLVII", "fons umbratoriS");
    CREDO_FALSUM(_reddit(c, q, "codex"));
    CREDO_GRADUS("fines partium ad clavem pertinent");
    (vacuum)_partes_facere(q, c->piscina, "XLVIIf", "ons umbratoris");
    CREDO_FALSUM(_reddit(c, q, "codex"));

    CREDO_GRADUS("iterum conditus: novus substituit");
    CREDO_VERUM(umbratores_conditi_scribere(_sedes(c), II, p, III,
        chorda_ex_literis("codex alter", c->piscina)));
    CREDO_VERUM(_reddit(c, p, "codex alter"));

    CREDO_GRADUS("thesaurus clausus; sedes quae creari non potest");
    CREDO_FALSUM(umbratores_conditi_legere(NIHIL, p, III, c->piscina,
        &lectus));
    CREDO_FALSUM(umbratores_conditi_scribere(NIHIL, I, p, III,
        chorda_ex_literis("codex", c->piscina)));
    CREDO_VERUM(filum_scribere_literis(_sub_radice(c,
        "/umbratores/plagula"), "x"));
    CREDO_FALSUM(umbratores_conditi_scribere(_sub_radice(c,
        "/umbratores/plagula/sedes"), I,
        p, III, chorda_ex_literis("codex", c->piscina)));
    CREDO_FALSUM(umbratores_conditi_legere(_sub_radice(c,
        "/umbratores/plagula/sedes"), p,
        III, c->piscina, &lectus));
}

/* plagulam in omni octeto laedere et in omni longitudine truncare */
interior vacuum
_sectio_laesa (
    CredoContextus* c)
{
    constans character* via = _sub_radice(c, "/umbratores/intus/sedes/"
        "d765d5e8526bf968452cdf624eeb2a9509e83609.umbra");
    chorda p[III];
    chorda sana;
    chorda laesa;
       i32 k;

    (vacuum)filum_arborem_delere(_sub_radice(c, "/umbratores"));
    (vacuum)_partes_facere(p, c->piscina, "XLVII", "f");
    CREDO_NECESSE(umbratores_conditi_scribere(_sedes(c), I, p, III,
        chorda_ex_literis("codex", c->piscina)));
    sana = filum_legere_totum(via, c->piscina);
    CREDO_NECESSE(sana.datum != NIHIL);
    per (k = ZEPHYRUM; k < sana.mensura; k++)
    {
        sana.datum[k] = (i8)(sana.datum[k] ^ 0x41u);
        CREDO_VERUM(filum_scribere(via, sana));
        CREDO_FALSUM(_reddit(c, p, "codex"));
        sana.datum[k]  = (i8)(sana.datum[k] ^ 0x41u);
        laesa          = sana;
        laesa.mensura  = k;
        CREDO_VERUM(filum_scribere(via, laesa));
        CREDO_FALSUM(_reddit(c, p, "codex"));
    }
    CREDO_GRADUS("post laesionem conditus iterum valet");
    CREDO_VERUM(umbratores_conditi_scribere(_sedes(c), I, p, III,
        chorda_ex_literis("codex", c->piscina)));
    CREDO_VERUM(_reddit(c, p, "codex"));
    (vacuum)filum_arborem_delere(_sub_radice(c, "/umbratores"));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "laesa", _sectio_laesa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbratores_conditi", SECTIONES);
}
