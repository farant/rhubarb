/* ambulator_nexus_persona.c - vide ambulator_nexus_persona.h */

#include "ambulator_nexus_persona.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_servata.h"
#include "ambulator_nexus_pugna.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-pedes", OPTIO_LONGUS,
      offsetof(OptionesPersonae, pedes),
      "0", "1", NIHIL, "0/1",
      "feet follow the ground" },
    { "-pannus", OPTIO_LONGUS,
      offsetof(OptionesPersonae, pannus),
      "0", "1", NIHIL, "0/1",
      "loose cloth" }
};

OptionesPars
ambulator_nexus_persona_optiones (
    OptionesPersonae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->pedes      = -I;
    o->pannus     = -I;
    pars.titulus  = "Character";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_persona_sistere (
    Cursus* cursus)
{
    ambulator_nexus_pugna_telum_solvere(cursus);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    cursus->longe_tenta = FALSUM;
    ambulator_pingendum_ponere(&cursus->ambulator);
}

vacuum
ambulator_nexus_persona_ornatum_mutare (
    Cursus* cursus)
{
    si (!ornatus_mutare(&cursus->ornatus))
    {
        redde;
    }
    cursus->possessiones.ornatus = cursus->ornatus.alter ? I : ZEPHYRUM;
    ambulator_nexus_servata_condere(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
    ambulator_notare(cursus, cursus->ornatus.alter ? "ornatus: alter"
        : "ornatus: primus");
}
