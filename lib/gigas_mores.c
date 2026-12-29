/* gigas_mores.c - vide gigas_mores.h */

#include "gigas_mores.h"
#include "constitutio_mores.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

hic_manens constans ConstitutioMos MORES[] = {
    { "gigas.altitudo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, altitudo),
      "2", "8", "0.2",
      "Height of the boss; you are 1.6" },
    { "gigas.vita", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, vita),
      "5", "500", "5",
      "Health of the boss" },
    { "gigas.vita.duorum", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, vita_duorum),
      "1", "4", "0.1",
      "Health is multiplied by this when two play" },
    { "gigas.gradus.ii", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, gradus_ii),
      "0", "1", "0.05",
      "Second stage starts at this part of its health" },
    { "gigas.gradus.iii", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, gradus_iii),
      "0", "1", "0.05",
      "Third stage starts at this part of its health" },
    { "gigas.festinatio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, festinatio),
      "0.4", "1.2", "0.02",
      "Each stage: warnings and rests get this much shorter" },
    { "gigas.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, celeritas),
      "0", "10", "0.2",
      "Walking speed" },
    { "gigas.gyrus", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, gyrus),
      "0.2", "12", "0.2",
      "How fast it turns to face you" },
    { "gigas.quies", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, quies),
      "0", "6", "0.1",
      "Seconds between attacks" },
    { "gigas.damnum.clausi", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, damnum_clausi),
      "0", "10", "1",
      "Most one hit can do while it is not worn out" },
    { "gigas.damnum.aperti", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, damnum_aperti),
      "0.5", "10", "0.25",
      "Hits while it is worn out are multiplied by this" },
    { "gigas.iactus.admonitio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, iactus_admonitio),
      "0.3", "4", "0.05",
      "Boulder: seconds of warning" },
    { "gigas.iactus.volatus", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, iactus_volatus),
      "0.2", "3", "0.05",
      "Boulder: seconds in the air" },
    { "gigas.iactus.radius", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, iactus_radius),
      "0.3", "5", "0.1",
      "Boulder: size of the place it hits" },
    { "gigas.quassus.admonitio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, quassus_admonitio),
      "0.3", "4", "0.05",
      "Ground slam: seconds of warning" },
    { "gigas.quassus.radius", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, quassus_radius),
      "0.3", "6", "0.1",
      "Ground slam: size of the place the fists hit" },
    { "gigas.undae.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, undae_celeritas),
      "1", "25", "0.5",
      "Ground slam: speed of the wave" },
    { "gigas.undae.altitudo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, undae_altitudo),
      "0.1", "2", "0.05",
      "Ground slam: how high you must be to clear the wave" },
    { "gigas.undae.mora", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, undae_mora),
      "0.2", "3", "0.05",
      "Ground slam: seconds between waves" },
    { "gigas.haeret", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, haeret),
      "0", "10", "0.1",
      "Ground slam: seconds its fists stay stuck" },
    { "gigas.saxa.cadentia", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, saxa_cadentia),
      "0", "8", "1",
      "Third stage: rocks that fall after a slam" },
    { "gigas.verrendi.admonitio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, verrendi_admonitio),
      "0.2", "4", "0.05",
      "Sweep: seconds of warning" },
    { "gigas.verrendi.radius", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, verrendi_radius),
      "1", "8", "0.1",
      "Sweep: how far it reaches" },
    { "gigas.verrendi.quies", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, verrendi_quies),
      "0", "5", "0.1",
      "Sweep: seconds it rests afterwards" },
    { "gigas.damnum", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, damnum),
      "0", "10", "1",
      "Hearts you lose to any of its attacks" },
    { "gigas.corda", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, corda),
      "0", "6", "1",
      "Hearts it drops when a new stage starts" }
};

hic_manens constans ConstitutioMos TRUCIS[] = {
    { "trux.altitudo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, altitudo),
      "2", "8", "0.2",
      "Height of the troll; you are 1.6" },
    { "trux.vita", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, vita),
      "5", "500", "5",
      "Health of one troll alone" },
    { "trux.vita.duorum", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, vita_duorum),
      "1", "4", "0.1",
      "Health is multiplied by this when two play" },
    { "trux.vita.binorum", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, vita_binorum),
      "0.1", "2", "0.05",
      "Two trolls: the health of each is multiplied by this" },
    { "trux.vita.ternorum", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, vita_ternorum),
      "0.1", "2", "0.05",
      "Three trolls: the health of each is multiplied by this" },
    { "trux.gradus.ii", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, gradus_ii),
      "0", "1", "0.05",
      "Second stage starts at this part of its health" },
    { "trux.gradus.iii", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, gradus_iii),
      "0", "1", "0.05",
      "Third stage starts at this part of its health" },
    { "trux.festinatio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, festinatio),
      "0.4", "1.2", "0.02",
      "Each stage: warnings and rests get this much shorter" },
    { "trux.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, celeritas),
      "0", "10", "0.2",
      "Walking speed" },
    { "trux.gyrus", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, gyrus),
      "0.2", "12", "0.2",
      "How fast it turns to face you" },
    { "trux.quies", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, quies),
      "0", "6", "0.1",
      "Seconds between attacks" },
    { "trux.damnum.clausi", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, damnum_clausi),
      "0", "10", "1",
      "Most one hit can do while it is not worn out" },
    { "trux.damnum.aperti", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, damnum_aperti),
      "0.5", "10", "0.25",
      "Hits while it is worn out are multiplied by this" },
    { "trux.clavae.admonitio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, clavae_admonitio),
      "0.3", "4", "0.05",
      "Club: seconds of warning" },
    { "trux.clavae.longitudo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, clavae_longitudo),
      "1", "15", "0.2",
      "Club: length of the strip it hits" },
    { "trux.clavae.latitudo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, clavae_latitudo),
      "0.2", "4", "0.1",
      "Club: half the width of the strip" },
    { "trux.clavae.quies", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, clavae_quies),
      "0", "6", "0.1",
      "Club: seconds it rests afterwards" },
    { "trux.saltus.admonitio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, saltus_admonitio),
      "0.3", "4", "0.05",
      "Leap: seconds of warning" },
    { "trux.saltus.volatus", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, saltus_volatus),
      "0.2", "3", "0.05",
      "Leap: seconds in the air" },
    { "trux.saltus.radius", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, saltus_radius),
      "0.5", "6", "0.1",
      "Leap: size of the place it lands on" },
    { "trux.saltus.spatium", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, saltus_spatium),
      "2", "25", "0.5",
      "Leap: how far it can jump" },
    { "trux.saltus.quies", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, saltus_quies),
      "0", "6", "0.1",
      "Leap: seconds it rests afterwards" },
    { "trux.undae.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, undae_celeritas),
      "1", "25", "0.5",
      "Leap: speed of the wave" },
    { "trux.undae.altitudo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, undae_altitudo),
      "0.1", "2", "0.05",
      "Leap: how high you must be to clear the wave" },
    { "trux.rotatus.admonitio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, rotatus_admonitio),
      "0.3", "4", "0.05",
      "Whirl: seconds of warning" },
    { "trux.rotatus.tempus", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, rotatus_tempus),
      "0.3", "8", "0.1",
      "Whirl: how long it spins" },
    { "trux.rotatus.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, rotatus_celeritas),
      "0", "12", "0.2",
      "Whirl: how fast it comes after you" },
    { "trux.rotatus.radius", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, rotatus_radius),
      "1", "8", "0.1",
      "Whirl: how far the club reaches" },
    { "trux.vertigo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, vertigo),
      "0", "10", "0.1",
      "Whirl: seconds it is dizzy afterwards" },
    { "trux.cursus.admonitio", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, cursus_admonitio),
      "0.3", "4", "0.05",
      "Charge: seconds of warning" },
    { "trux.cursus.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, cursus_celeritas),
      "2", "30", "0.5",
      "Charge: speed" },
    { "trux.cursus.latitudo", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, cursus_latitudo),
      "0.3", "4", "0.1",
      "Charge: half the width of its path" },
    { "trux.cursus.spatium", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, cursus_spatium),
      "3", "40", "1",
      "Charge: longest run" },
    { "trux.stupor", CONSTITUTIO_FRACTUS,
      offsetof(GigasMores, stupor),
      "0", "10", "0.1",
      "Charge: seconds it is stunned by a wall" },
    { "trux.damnum", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, damnum),
      "0", "10", "1",
      "Hearts you lose to any of its attacks" },
    { "trux.corda", CONSTITUTIO_NUMERUS,
      offsetof(GigasMores, corda),
      "0", "6", "1",
      "Hearts it drops when a new stage starts" }
};

GigasMores
gigas_mores_ordinarii (vacuum)
{
    GigasMores m;

    memset(&m, ZEPHYRUM, magnitudo(m));
    m.altitudo            = 4.6f;
    m.vita                = LXX;
    m.vita_duorum         = 1.6f;
    m.gradus_ii           = 0.66f;
    m.gradus_iii          = 0.33f;
    m.festinatio          = 0.86f;
    m.celeritas           = 1.8f;
    m.gyrus               = 2.6f;
    m.quies               = 1.1f;
    m.damnum_clausi       = I;
    m.damnum_aperti       = 2.5f;
    m.iactus_admonitio    = 1.15f;
    m.iactus_volatus      = 0.85f;
    m.iactus_radius       = 1.5f;
    m.quassus_admonitio   = 0.95f;
    m.quassus_radius      = 1.8f;
    m.undae_celeritas     = 7.0f;
    m.undae_altitudo      = 0.45f;
    m.undae_mora          = 0.75f;
    m.haeret              = 2.4f;
    m.saxa_cadentia       = IV;
    m.verrendi_admonitio  = 0.85f;
    m.verrendi_radius     = 3.6f;
    m.verrendi_quies      = 0.9f;
    m.damnum              = I;
    m.corda               = II;
    m.moles               = 1.0f;
    m.genus               = GIGAS_LAPIDEUS;
    m.vita_binorum        = 0.55f;
    m.vita_ternorum       = 0.4f;
    redde m;
}

GigasMores
trux_mores_ordinarii (vacuum)
{
    GigasMores m = gigas_mores_ordinarii();

    m.genus              = GIGAS_TRUX;
    m.altitudo           = 4.4f;
    m.vita               = CX;
    m.festinatio         = 0.84f;
    m.celeritas          = 2.4f;
    m.gyrus              = 3.4f;
    m.quies              = 0.55f;
    m.undae_celeritas    = 8.0f;
    m.saxa_cadentia      = ZEPHYRUM;
    m.verrendi_quies     = 0.7f;
    m.clavae_admonitio   = 0.8f;
    m.clavae_longitudo   = 5.2f;
    m.clavae_latitudo    = 1.0f;
    m.clavae_quies       = 1.2f;
    m.saltus_admonitio   = 0.75f;
    m.saltus_volatus     = 0.55f;
    m.saltus_radius      = 2.3f;
    m.saltus_spatium     = 9.0f;
    m.saltus_quies       = 1.25f;
    m.rotatus_admonitio  = 0.85f;
    m.rotatus_tempus     = 2.4f;
    m.rotatus_celeritas  = 3.6f;
    m.rotatus_radius     = 3.2f;
    m.vertigo            = 2.0f;
    m.cursus_admonitio   = 0.9f;
    m.cursus_celeritas   = 12.0f;
    m.cursus_latitudo    = 1.3f;
    m.cursus_spatium     = 16.0f;
    m.stupor             = 2.6f;
    redde m;
}

vacuum
gigas_mores_augere (
    constans GigasMores* mores,
                    f32  moles,
             GigasMores* exitus)
{
    f32 mora = (f32)sqrt((f64)moles);

    *exitus                      = *mores;
    exitus->altitudo            *= moles;
    exitus->iactus_radius       *= moles;
    exitus->quassus_radius      *= moles;
    exitus->verrendi_radius     *= moles;
    exitus->moles               *= moles;
    exitus->celeritas           *= mora;
    exitus->iactus_admonitio    *= mora;
    exitus->iactus_volatus      *= mora;
    exitus->quassus_admonitio   *= mora;
    exitus->verrendi_admonitio  *= mora;
    exitus->gyrus               /= mora;
    exitus->clavae_longitudo    *= moles;
    exitus->clavae_latitudo     *= moles;
    exitus->saltus_radius       *= moles;
    exitus->saltus_spatium      *= moles;
    exitus->rotatus_radius      *= moles;
    exitus->cursus_latitudo     *= moles;
    exitus->cursus_spatium      *= moles;
    exitus->clavae_admonitio    *= mora;
    exitus->saltus_admonitio    *= mora;
    exitus->saltus_volatus      *= mora;
    exitus->rotatus_admonitio   *= mora;
    exitus->rotatus_celeritas   *= mora;
    exitus->cursus_admonitio    *= mora;
    exitus->cursus_celeritas    *= mora;
}

b32
gigas_mores_instituere (
         Constitutio* tabula,
          GigasMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "gigas", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

b32
trux_mores_instituere (
         Constitutio* tabula,
          GigasMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "trux", I, TRUCIS,
        (i32)(magnitudo(TRUCIS) / magnitudo(TRUCIS[ZEPHYRUM])), mores,
        causa);
}
