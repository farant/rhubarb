/* ambulator_nexus_scansio.c - vide ambulator_nexus_scansio.h */

#include "ambulator_nexus_scansio.h"
#include "ambulator_cursus.h"
#include <stdio.h>
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-scansio", OPTIO_LONGUS,
      offsetof(OptionesScansionis, scansio),
      "0", "1", "0", "0/1",
      "climb houses and cliffs by hand" }
};

OptionesPars
ambulator_nexus_scansio_optiones (
    OptionesScansionis* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Climbing";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_scansio_curare (
    Cursus* cursus,
       s64  ms)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;
                    b32  tenuit;
                    b32  actum;

    si (!cursus->scansio_valet)
    {
        redde FALSUM;
    }
    si (   !ambulator_in_terra(cursus) || mundus_latus_intus(m)
        || cursus->saltus_pendet
        || ambulator_pernox_tenet(&cursus->pernox)
        || m->iactor.tormentum.status != TORMENTUM_QUIES)
    {
        ambulator_scansionem_purgare(&cursus->scansio, &m->lusor);
        redde FALSUM;
    }
    ambulator_scansionem_personae(&cursus->scansio, m->persona,
        m->tituli_personae, m->generatio_statuarum);
    tenuit  = ambulator_scansio_tenet(&cursus->scansio);
    actum   = ambulator_scansionem_curare(&cursus->scansio, &m->lusor,
        (f32)ms / 1000.0f);
    si (   cursus->fictum.series
        && tenuit != ambulator_scansio_tenet(&cursus->scansio))
    {
        imprimere("scansio: %s %.2f %.2f %.2f quadro %lu\n", tenuit
            ? cursus->scansio.scansor.status == SCANSOR_STAT
            ? "stat" : "solvit" : "prehendit",
            (duplex)m->lusor.corpus.x, (duplex)m->lusor.corpus.y,
            (duplex)m->lusor.corpus.z,
            (insignatus longus)cursus->census.quadra);
    }
    si (!actum)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}
