/* harena_mores.c - vide harena_mores.h */

#include "harena_mores.h"
#include "constitutio_mores.h"
#include <stddef.h>

#define PORTATA(persona)                                             \
    (offsetof(HarenaMores, portata)                                    \
        + (memoriae_index)(persona) * magnitudo(f32))

hic_manens constans ConstitutioMos MORES[] = {
    { "harena.oculus.altitudo", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_altitudo),
      "4", "30", "0.5",
      "Camera: how much of the room you see, top to bottom" },
    { "harena.oculus.campus", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_campus),
      "4", "70", "1",
      "Camera: view angle; small is flatter" },
    { "harena.oculus.inclinatio", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_inclinatio),
      "15", "80", "1",
      "Camera: degrees it looks down" },
    { "harena.oculus.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_celeritas),
      "0.5", "30", "0.5",
      "Camera: how quickly it follows" },
    { "harena.oculus.sequela", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, oculi_sequela),
      "0", "1", "0.05",
      "Camera: 0 stays on the room, 1 stays on you" },
    { "harena.quassatio", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, quassatio),
      "0", "4", "0.1",
      "Screen shake; 0 is none" },
    { "harena.spora_altitudo", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, spora_altitudo),
      "0.3", "3", "0.05",
      "Sporeling: height; you are 2" },
    { "harena.portata.vulpis", CONSTITUTIO_FRACTUS,
      PORTATA(ZEPHYRUM), "-1.5", "1.5", "0.05",
      "Reach of the fox, added to the strike" },
    { "harena.portata.cuniculae", CONSTITUTIO_FRACTUS,
      PORTATA(I), "-1.5", "1.5", "0.05",
      "Reach of the rabbit, added to the strike" },
    { "harena.portata.golem", CONSTITUTIO_FRACTUS,
      PORTATA(II), "-1.5", "1.5", "0.05",
      "Reach of the stone golem, added to the strike" },
    { "harena.portata.procyonis", CONSTITUTIO_FRACTUS,
      PORTATA(III), "-1.5", "1.5", "0.05",
      "Reach of the raccoon, added to the strike" },
    { "harena.portata.camelopardalis", CONSTITUTIO_FRACTUS,
      PORTATA(IV), "-1.5", "1.5", "0.05",
      "Reach of the giraffe, added to the strike" },
    { "harena.portata.fungi", CONSTITUTIO_FRACTUS,
      PORTATA(V), "-1.5", "1.5", "0.05",
      "Reach of the mushroom, added to the strike" },
    { "harena.portata.aviatoris", CONSTITUTIO_FRACTUS,
      PORTATA(VI), "-1.5", "1.5", "0.05",
      "Reach of the aviator, added to the strike" },
    { "harena.vestigium", CONSTITUTIO_VERITAS,
      offsetof(HarenaMores, vestigium),
      NIHIL, NIHIL, NIHIL,
      "Show the trail of the weapon" },
    { "harena.candor", CONSTITUTIO_VERITAS,
      offsetof(HarenaMores, candor),
      NIHIL, NIHIL, NIHIL,
      "Flash white when hit" },
    { "harena.elastica", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, elastica),
      "0", "2", "0.1",
      "How much a figure stretches when it jumps and squashes when it"
      " lands" },
    { "harena.admonitio", CONSTITUTIO_VERITAS,
      offsetof(HarenaMores, admonitio),
      NIHIL, NIHIL, NIHIL,
      "Creatures turn red before they attack" },
    { "harena.saltus.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, saltus_per),
      "0", "9", "1",
      "Dungeon: about one side-scrolling floor in this many (0: none)" },
    { "harena.carrus.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, carrus_per),
      "0", "9", "1",
      "Dungeon: one in this many of those is a minecart (0: none)" },
    { "harena.vorago.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, vorago_per),
      "0", "9", "1",
      "Dungeon: about one hole floor in this many (0: none)" },
    { "harena.bellum.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, bellum_per),
      "0", "9", "1",
      "Dungeon: about one war floor in this many, from floor 7 (0: none)" },
    { "harena.turba.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, turba_per),
      "0", "30", "1",
      "Dungeon: about one swarm floor in this many, from floor 2"
      " (0: none)" },
    { "harena.turba.puncta", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, turba_puncta),
      "0", "60", "1",
      "Dungeon: swarm floors come once this many skill points are used"
      " (0: always)" },
    { "harena.circus.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, circus_per),
      "0", "9", "1",
      "Dungeon: about one kart race in this many side-scrollers (0: none)" },
    { "harena.furtum.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, furtum_per),
      "0", "30", "1",
      "Dungeon: about one stealing floor in this many, once you"
      " own a seedling (0: none)" },
    { "harena.ludicrum.per", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, ludicrum_per),
      "0", "30", "1",
      "Dungeon: about one toy castle in this many floors, in turns with"
      " the other hole floors (0: none)" },
    { "harena.machinae", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, machinae),
      "0", "100", "5",
      "Dungeon: percent of doors, lifts and mills (0: no machines)" },
    { "harena.musica", CONSTITUTIO_FRACTUS,
      offsetof(HarenaMores, musica),
      "0", "1", "0.05",
      "Dungeon: volume of the music (0: none)" },
    { "harena.carrus.illisus", CONSTITUTIO_NUMERUS,
      offsetof(HarenaMores, carri_illisus),
      "1", "3", "1",
      "Minecart landing sound: 1 soft wood, 2 wood and wheels, 3 with iron ring" }
};

HarenaMores
harena_mores_ordinarii (vacuum)
{
    HarenaMores m;
            i32 k;

    m.oculi_altitudo    = 9.5f;
    m.oculi_campus      = 16.0f;
    m.oculi_inclinatio  = 35.0f;
    m.oculi_celeritas   = 5.0f;
    m.oculi_sequela     = 0.7f;
    m.quassatio         = 1.0f;
    m.spora_altitudo    = 1.1f;
    m.vestigium         = VERUM;
    m.candor            = VERUM;
    m.elastica          = 1.0f;
    m.admonitio         = VERUM;
    m.saltus_per        = III;
    m.carrus_per        = II;
    m.vorago_per        = VI;
    m.bellum_per        = VI;
    m.circus_per        = II;
    m.turba_per         = IX;
    m.turba_puncta      = ZEPHYRUM;
    m.furtum_per        = IX;
    m.ludicrum_per      = VI;
    m.machinae          = LX;
    m.musica            = 0.7f;
    m.carri_illisus     = I;
    per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
    {
        m.portata[k] = persona_ludi(k)->portata;
    }
    redde m;
}

b32
harena_mores_instituere (
         Constitutio* tabula,
         HarenaMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "harena", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
