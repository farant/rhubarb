/* probatio_ambulator_unda.c - bulla exitus: undam finit, deinde tacet
 * donec solvatur
 */
#include "latina.h"
#include "ambulator_unda.h"
#include "credo.h"

#include <string.h>

interior vacuum
_sectio_exitus (
    CredoContextus* c)
{
    AmbulatorUnda a;

    (vacuum)c;
    memset(&a, ZEPHYRUM, magnitudo(a));

    CREDO_GRADUS("in pedibus bulla ambulatoris est");
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, VERUM, VERUM));
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, VERUM, FALSUM));
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, FALSUM, FALSUM));

    CREDO_GRADUS("in unda finem petit et ambulatori non traditur");
    a.lusor.vehitur = VERUM;
    CREDO_VERUM(ambulator_undam_exitum_capere(&a, VERUM, VERUM));
    CREDO_VERUM(a.lusor.finienda);

    CREDO_GRADUS("adhuc tenta post finem: tacet donec solvatur");
    a.lusor.vehitur   = FALSUM;
    a.lusor.finienda  = FALSUM;
    CREDO_VERUM(ambulator_undam_exitum_capere(&a, VERUM, FALSUM));
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, FALSUM, FALSUM));
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, VERUM, VERUM));
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, FALSUM, FALSUM));

    CREDO_GRADUS("ante undam tenta eam non finit");
    a.lusor.vehitur = VERUM;
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, VERUM, FALSUM));
    CREDO_FALSUM(a.lusor.finienda);
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, FALSUM, FALSUM));

    CREDO_GRADUS("in tabella pressa undam non finit");
    ambulator_undam_exitum_tacere(&a, VERUM);
    CREDO_VERUM(ambulator_undam_exitum_capere(&a, VERUM, VERUM));
    CREDO_FALSUM(a.lusor.finienda);
    CREDO_FALSUM(ambulator_undam_exitum_capere(&a, FALSUM, FALSUM));
    CREDO_VERUM(ambulator_undam_exitum_capere(&a, VERUM, VERUM));
    CREDO_VERUM(a.lusor.finienda);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exitus", _sectio_exitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_unda", SECTIONES);
}
