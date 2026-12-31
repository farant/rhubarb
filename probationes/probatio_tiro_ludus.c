/* probatio_tiro_ludus.c - regulae tironis sine fenestra: gyrus totus */
#include "latina.h"
#include "credo.h"
#include "tiro_ludus.h"
#include <string.h>

interior vacuum
_sectio_loca (
    CredoContextus* c)
{
    TiroLudus a;
    TiroLudus b;
          i32 gyrus;
          i32 k;

    (vacuum)c;
    per (gyrus = I; gyrus <= XL; gyrus++)
    {
        tiro_ludus_incipere(&a, VII, gyrus);
        tiro_ludus_incipere(&b, VII, gyrus);
        CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM);
        CREDO_AEQUALIS_I32(a.luminum, gyrus + III < TIRO_LUMINA ? gyrus
            + III : TIRO_LUMINA);
        per (k = ZEPHYRUM; k < a.luminum; k++)
        {
            CREDO_VERUM(a.lumina[k].x > -TIRO_AREA
                && a.lumina[k].x < TIRO_AREA
                && a.lumina[k].z > -TIRO_AREA
                && a.lumina[k].z < TIRO_AREA);
        }
    }
    CREDO_GRADUS("gyrus nullus primus est, nimius cohibetur");
    tiro_ludus_incipere(&a, I, ZEPHYRUM);
    CREDO_AEQUALIS_I32(a.gyrus, I);
    tiro_ludus_incipere(&a, I, 5000u);
    CREDO_AEQUALIS_I32(a.gyrus, TIRO_GYRUS_MAXIMUS);
}

interior vacuum
_sectio_gyrus (
    CredoContextus* c)
{
    TiroLudus l;
          i32 k;
          i32 tempus;

    (vacuum)c;
    tiro_ludus_incipere(&l, I, I);
    tempus = l.restat;
    CREDO_AEQUALIS_I32(tiro_ludus_gradi(&l, 0.0f, 0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32(l.restat, tempus - I);
    per (k = ZEPHYRUM; k < l.luminum; k++)
    {
        CREDO_AEQUALIS_I32(l.status, TIRO_LUDIT);
        CREDO_AEQUALIS_I32(tiro_ludus_gradi(&l, l.lumina[k].x,
            l.lumina[k].z), I);
        si (l.status == TIRO_LUDIT)
        {
            CREDO_GRADUS("idem lumen bis non capitur");
            CREDO_AEQUALIS_I32(tiro_ludus_gradi(&l, l.lumina[k].x,
                l.lumina[k].z), ZEPHYRUM);
        }
    }
    CREDO_AEQUALIS_I32(l.status, TIRO_PERFECIT);
    CREDO_GRADUS("gyrus finitus non movetur");
    tempus = l.restat;
    CREDO_AEQUALIS_I32(tiro_ludus_gradi(&l, 0.0f, 0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32(l.restat, tempus);
}

interior vacuum
_sectio_tempus (
    CredoContextus* c)
{
    TiroLudus l;
          i32 graduum = ZEPHYRUM;
          i32 tempus;

    (vacuum)c;
    tiro_ludus_incipere(&l, I, III);
    tempus = l.restat;
    CREDO_AEQUALIS_I32(tiro_ludus_secundae(&l),
        tempus / TIRO_GRADUS_PER_SECUNDAM);
    dum (l.status == TIRO_LUDIT && graduum < 100000u)
    {
        (vacuum)tiro_ludus_gradi(&l, 0.0f, 0.0f);
        graduum++;
    }
    CREDO_AEQUALIS_I32(l.status, TIRO_SERUS);
    CREDO_AEQUALIS_I32(graduum, tempus);
    CREDO_AEQUALIS_I32(tiro_ludus_secundae(&l), ZEPHYRUM);
    CREDO_GRADUS("lumen ultimum gradu ultimo valet");
    tiro_ludus_incipere(&l, I, I);
    l.luminum  = I;
    l.restat   = I;
    (vacuum)tiro_ludus_gradi(&l, l.lumina[ZEPHYRUM].x,
        l.lumina[ZEPHYRUM].z);
    CREDO_AEQUALIS_I32(l.status, TIRO_PERFECIT);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "loca", _sectio_loca, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gyrus", _sectio_gyrus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("tiro_ludus", SECTIONES);
}
