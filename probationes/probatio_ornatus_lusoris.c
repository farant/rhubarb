/* probatio_ornatus_lusoris.c - ornatus: mutatio, reditus, nullus */
#include "latina.h"
#include "credo.h"
#include "ornatus_lusoris.h"
#include <string.h>

hic_manens constans OrnatusForma FORMA = {
    "ficta", { "Sursum", "Deorsum" }, NIHIL, 400
};

interior vacuum
_sectio_mutatio (
    CredoContextus* c)
{
    OrnatusLusoris o;

    (vacuum)c;
    CREDO_GRADUS("persona intrat: nihil movetur");
    ornatus_ponere(&o, &FORMA, FALSUM);
    CREDO_FALSUM(ornatus_mutatur(&o));
    CREDO_FALSUM(ornatus_gradui(&o, 100));
    CREDO_VERUM(strcmp(ornatus_iussum(&o), "Sursum") == ZEPHYRUM);

    CREDO_GRADUS("mutatur leniter, nec ultra finem");
    CREDO_VERUM(ornatus_mutare(&o));
    CREDO_VERUM(o.alter);
    CREDO_VERUM(strcmp(ornatus_iussum(&o), "Deorsum") == ZEPHYRUM);
    CREDO_VERUM(ornatus_gradui(&o, 100));
    CREDO_AEQUALIS_S32((s32)(o.pars * 100.0f + 0.5f), 25);
    CREDO_VERUM(ornatus_gradui(&o, 5000));
    CREDO_VERUM(o.pars == 1.0f);
    CREDO_FALSUM(ornatus_gradui(&o, 100));

    CREDO_GRADUS("media mutatione iterum pressa: unde est, redit");
    CREDO_VERUM(ornatus_mutare(&o));
    CREDO_VERUM(ornatus_gradui(&o, 200));
    CREDO_VERUM(ornatus_mutare(&o));
    CREDO_VERUM(ornatus_gradui(&o, 100));
    CREDO_AEQUALIS_S32((s32)(o.pars * 100.0f + 0.5f), 75);
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
            OrnatusLusoris  o;
    constans OrnatusForma*  f;
                       i32  k;

    (vacuum)c;
    CREDO_GRADUS("sine linea nihil fit");
    CREDO_NIHIL(ornatus_forma("nemo"));
    CREDO_NIHIL(ornatus_forma(NIHIL));
    ornatus_ponere(&o, NIHIL, VERUM);
    CREDO_FALSUM(ornatus_mutare(&o));
    CREDO_FALSUM(ornatus_gradui(&o, 100));
    CREDO_NIHIL(ornatus_iussum(&o));
    CREDO_VERUM(o.pars == 0.0f);

    CREDO_GRADUS("servatum mutatum statim mutatum intrat");
    f = ornatus_forma("arctic-fox");
    CREDO_NON_NIHIL(f);
    ornatus_ponere(&o, f, VERUM);
    CREDO_VERUM(o.pars == 1.0f);
    CREDO_FALSUM(ornatus_mutatur(&o));

    CREDO_GRADUS("icon integra est");
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        CREDO_VERUM(strlen(f->icon[k]) == XVI);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mutatio", _sectio_mutatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ornatus_lusoris", SECTIONES);
}
