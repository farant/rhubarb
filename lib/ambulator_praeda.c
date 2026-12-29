/* ambulator_praeda.c - vide ambulator_praeda.h */

#include "ambulator_praeda.h"
#include "constitutio_mores.h"
#include <stddef.h>
#include <string.h>

#define RELICTA          60.0f     /* ultra hanc nummi pereunt */
#define ANTE_GIGANTEM    3.4f      /* extra cadaver, per molem */

hic_manens constans ConstitutioMos MORES[] = {
    { "praeda.pars", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorPraedaMores, praeda.pars), "0", "1", "0.05",
      "How often a beaten slime drops acorns; 0 is never" },
    { "praeda.minimum", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorPraedaMores, praeda.minimum), "1", "20", "1",
      "Fewest acorns in a slime's drop" },
    { "praeda.maximum", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorPraedaMores, praeda.maximum), "1", "20", "1",
      "Most acorns in a slime's drop" },
    { "praeda.gigantis", CONSTITUTIO_NUMERUS,
      offsetof(AmbulatorPraedaMores, gigantis), "0", "48", "1",
      "Acorns a beaten golem drops" },
    { "praeda.trahit", CONSTITUTIO_FRACTUS,
      offsetof(AmbulatorPraedaMores, praeda.trahit), "0.8", "12",
      "0.2",
      "From how far acorns fly to you" }
};

AmbulatorPraedaMores
ambulator_praedae_mores_ordinarii (vacuum)
{
    AmbulatorPraedaMores m;

    m.praeda    = praeda_mores_ordinarii();
    m.gigantis  = XXX;
    redde m;
}

b32
ambulator_praedae_constitutio_instituere (
             Constitutio* tabula,
    AmbulatorPraedaMores* mores,
        ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "praeda", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

vacuum
ambulator_praedam_incipere (
    AmbulatorPraeda* a,
                i64  semen)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    praeda_incipere(&a->praeda, semen);
    a->prior = a->praeda;
}

vacuum
ambulator_praedam_purgare (
    AmbulatorPraeda* a)
{
    memset(a->praeda.nummi, ZEPHYRUM, magnitudo(a->praeda.nummi));
    a->prior  = a->praeda;
    a->gigas  = FALSUM;
    a->capti  = ZEPHYRUM;
}

/* ante cadaver, ne sub saxis lateant */
interior vacuum
_gigantis_spargere (
            AmbulatorPraeda* a,
    constans AmbulatorGigas* gigas,
             constans Pugna* pugna,
                        s32  numerus)
{
    constans PugnaCreatura* c = &pugna->creaturae[gigas->gigas.index];
                       f32  l = ANTE_GIGANTEM * gigas->mores.moles;
                       f32  x = c->x + c->ante_x * l;
                       f32  z = c->z + c->ante_z * l;
                       f32  y = c->y;

    si (   pugna->terra
        && !pugna->terra->solum(pugna->terra->contextus, x, z, &y))
    {
        x  = c->x;
        z  = c->z;
        y  = c->y;
    }
    praeda_spargere(&a->praeda, x, y, z, numerus);
}

interior vacuum
_relictos_tollere (
    AmbulatorPraeda* a,
     constans Pugna* pugna)
{
    constans PugnaAthleta* p = &pugna->athletae[ZEPHYRUM];
                      i32  k;

    per (k = ZEPHYRUM; k < PRAEDA_NUMMI; k++)
    {
        PraedaNummus* n = &a->praeda.nummi[k];
                 f32  x = n->x - p->x;
                 f32  z = n->z - p->z;

        si (n->adest && x * x + z * z > RELICTA * RELICTA)
        {
            n->adest = FALSUM;
        }
    }
}

vacuum
ambulator_praedam_gradui (
                  AmbulatorPraeda* a,
    constans AmbulatorPraedaMores* mores,
          constans AmbulatorGigas* gigas,
                   constans Pugna* pugna,
                              f32  dt)
{
    a->prior = a->praeda;
    si (gigas && gigas->victus && !a->gigas)
    {
        _gigantis_spargere(a, gigas, pugna, mores->gigantis);
    }
    a->gigas     = gigas && gigas->victus;
    a->capti     = praeda_gradi(&a->praeda, &mores->praeda, pugna, dt);
    a->tradendi  += a->capti;
    _relictos_tollere(a, pugna);
}

s32
ambulator_praedam_tradere (
    AmbulatorPraeda* a)
{
    s32 numerus = a->tradendi;

    a->tradendi = ZEPHYRUM;
    redde numerus;
}
