/* probatio_clavis_brevitatis.c - Cmd aut Ctrl, uterque mos ubique */
#include "latina.h"
#include "eventus.h"
#include "clavis_brevitatis.h"
#include "credo.h"

interior vacuum
_sectio_mores (
    CredoContextus* c)
{
    i32 imperium = MOD_IMPERIUM | MOD_IMPERIUM_SINISTER;

    (vacuum)c;
    CREDO_GRADUS("macOS: Cmd solum");
    CREDO_VERUM(clavis_brevitatis_more(MOD_SUPER, BREVITAS_PER_SUPER));
    CREDO_VERUM(clavis_brevitatis_more(MOD_SUPER | MOD_SHIFT,
        BREVITAS_PER_SUPER));
    CREDO_FALSUM(clavis_brevitatis_more(imperium, BREVITAS_PER_SUPER));
    CREDO_FALSUM(clavis_brevitatis_more(ZEPHYRUM, BREVITAS_PER_SUPER));

    CREDO_GRADUS("Windows: Ctrl, etiam cum Shift; Cmd manet");
    CREDO_VERUM(clavis_brevitatis_more(imperium,
        BREVITAS_PER_IMPERIUM));
    CREDO_VERUM(clavis_brevitatis_more(imperium | MOD_SHIFT,
        BREVITAS_PER_IMPERIUM));
    CREDO_VERUM(clavis_brevitatis_more(MOD_SUPER,
        BREVITAS_PER_IMPERIUM));

    CREDO_GRADUS("Windows: AltGr et Shift solum brevitas non sunt");
    CREDO_FALSUM(clavis_brevitatis_more(imperium | MOD_ALT,
        BREVITAS_PER_IMPERIUM));
    CREDO_FALSUM(clavis_brevitatis_more(MOD_SHIFT,
        BREVITAS_PER_IMPERIUM));

    CREDO_GRADUS("mos systematis huius");
    CREDO_VERUM(clavis_brevitatis_tenta(imperium)
        == (clavis_brevitatis_mos() == BREVITAS_PER_IMPERIUM));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("clavis_brevitatis", SECTIONES);
}
