/* ambulator_nexus_servata.c - vide ambulator_nexus_servata.h */

#include "ambulator_nexus_servata.h"
#include "ambulator_cursus.h"
#include "hora_hybrida.h"
#include "ambulator_nexus_charta.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-possessiones", OPTIO_TEXTUS,
      offsetof(OptionesServatorum, possessiones),
      NIHIL, NIHIL, NIHIL, "FILE",
      "the save to use" }
};

OptionesPars
ambulator_nexus_servata_optiones (
    OptionesServatorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Saves";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_servata_condere (
    Cursus* cursus)
{
    ChartaMemoria* charta = ambulator_nexus_charta_memoria(cursus);

    si (charta && cursus->servatae)
    {
        ambulator_chartam_condere(&cursus->charta_insulae, charta);
    }
    si (!possessiones_servare(cursus->servatae, &cursus->possessiones,
        (s64)hora_hybrida_physica()))
    {
        ambulator_notare(cursus, "possessiones scribi non potuerunt");
    }
}

vacuum
ambulator_nexus_servata_locum_notare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (!cursus->mundus_communis || !cursus->servatae)
    {
        redde;
    }
    ambulator_mundi_locum_notare(cursus->mundus_communis,
        &cursus->possessiones, x, z, (s32)m->lusor.oculi_gyrus,
        cursus->oppidi_onus.locus && ambulator_oppidum_distantia(
            &cursus->oppidi_onus, x, z) <= 0.0f);
}
