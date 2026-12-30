/* aliger_constitutio.c - vide aliger_constitutio.h */

#include "aliger_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

/* campus morum motus in moribus lusoris */
#define MOTUS(campus) (offsetof(AligerLusorMores, motus) \
    + offsetof(AligerMores, campus))

hic_manens constans ConstitutioMos MORES[] = {
    { "aliger.celeritas", CONSTITUTIO_FRACTUS,
      MOTUS(celeritas),
      "8", "30", "1",
      "Flying machine: speed it settles at when gliding, "
      "units per second (running is 9)" },
    { "aliger.gravitas", CONSTITUTIO_FRACTUS,
      MOTUS(gravitas),
      "4", "40", "1",
      "Flying machine: how much a dive speeds it up and a "
      "climb slows it down" },
    { "aliger.lapsus", CONSTITUTIO_FRACTUS,
      MOTUS(lapsus),
      "2", "20", "1",
      "Flying machine: glide angle with the stick at rest, "
      "degrees below level" },
    { "aliger.ascensus", CONSTITUTIO_FRACTUS,
      MOTUS(ascensus),
      "15", "80", "5",
      "Flying machine: steepest climb, degrees" },
    { "aliger.descensus", CONSTITUTIO_FRACTUS,
      MOTUS(descensus),
      "15", "80", "5",
      "Flying machine: steepest dive, degrees" },
    { "aliger.alacritas", CONSTITUTIO_FRACTUS,
      MOTUS(alacritas),
      "0.5", "10", "0.2",
      "Flying machine: how quickly the nose answers the stick" },
    { "aliger.volutatio", CONSTITUTIO_FRACTUS,
      MOTUS(volutatio),
      "10", "80", "2",
      "Flying machine: how far it leans into a turn, degrees" },
    { "aliger.volutatio.alacritas", CONSTITUTIO_FRACTUS,
      MOTUS(volutationis_alacritas),
      "0.5", "12", "0.5",
      "Flying machine: how quickly it leans" },
    { "aliger.versura", CONSTITUTIO_FRACTUS,
      MOTUS(versura),
      "20", "200", "5",
      "Flying machine: how fast it turns when fully leaned, "
      "degrees per second" },
    { "aliger.versura.tractus", CONSTITUTIO_FRACTUS,
      MOTUS(versurae_tractus),
      "0", "4", "0.1",
      "Flying machine: how much a tight turn slows it down" },
    { "aliger.tarditas", CONSTITUTIO_FRACTUS,
      MOTUS(tarditas),
      "3", "14", "0.5",
      "Flying machine: below this speed the nose drops by "
      "itself" },
    { "aliger.impulsus", CONSTITUTIO_FRACTUS,
      MOTUS(impulsus),
      "0", "15", "0.2",
      "Flying machine: push of the flapping wings" },
    { "aliger.pedalis.ascensus", CONSTITUTIO_FRACTUS,
      MOTUS(pedalis_ascensus),
      "-5", "40", "1",
      "Flying machine: climb angle while pedalling with the "
      "stick at rest, degrees" },
    { "aliger.ictus", CONSTITUTIO_FRACTUS,
      MOTUS(ictus),
      "0.5", "4", "0.1",
      "Flying machine: wing beats per second" },
    { "aliger.vigor.tempus", CONSTITUTIO_FRACTUS,
      MOTUS(vigoris_tempus),
      "0", "60", "0.5",
      "Flying machine: seconds of pedalling in the air until "
      "the rider is tired (0: never)" },
    { "aliger.vigor.reditus", CONSTITUTIO_FRACTUS,
      MOTUS(vigoris_reditus),
      "1", "60", "0.5",
      "Flying machine: seconds of gliding until the rider is "
      "fully rested" },
    { "aliger.lenitas", CONSTITUTIO_FRACTUS,
      MOTUS(lenitas),
      "0", "1", "0.1",
      "Flying machine: how much the nose lifts by itself "
      "close to the ground, 0 = not at all" },
    { "aliger.solum.celeritas", CONSTITUTIO_FRACTUS,
      MOTUS(soli_celeritas),
      "8", "30", "1",
      "Flying machine: fastest pedalling on the ground" },
    { "aliger.solum.acceleratio", CONSTITUTIO_FRACTUS,
      MOTUS(soli_acceleratio),
      "2", "30", "1",
      "Flying machine: how quickly it speeds up on the ground" },
    { "aliger.levatio", CONSTITUTIO_FRACTUS,
      MOTUS(levatio),
      "5", "20", "0.5",
      "Flying machine: speed at which it takes off" },
    { "aliger.inversus", CONSTITUTIO_VERITAS,
      offsetof(AligerLusorMores, inversus),
      NIHIL, NIHIL, NIHIL,
      "Flying machine: pulling the stick back lifts the nose; off = "
      "pushing it forward does" },
    { "aliger.oculus.recessus", CONSTITUTIO_FRACTUS,
      offsetof(AligerLusorMores, oculi_recessus),
      "1", "3", "0.05",
      "Flying machine camera: how much further back it goes" },
    { "aliger.oculus.sequela", CONSTITUTIO_FRACTUS,
      offsetof(AligerLusorMores, oculi_sequela),
      "0", "10", "0.2",
      "Flying machine camera: how fast it swings behind the machine, "
      "0 = never" }
};

b32
aliger_constitutio_instituere (
         Constitutio* tabula,
    AligerLusorMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "aliger", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
