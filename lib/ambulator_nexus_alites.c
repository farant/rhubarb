/* ambulator_nexus_alites.c - vide ambulator_nexus_alites.h */

#include "ambulator_nexus_alites.h"
#include "ambulator_cursus.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-aves", OPTIO_LONGUS,
      offsetof(OptionesAlitum, aves),
      "0", "1", NIHIL, "0/1",
      "small birds" },
    { "-corvi", OPTIO_LONGUS,
      offsetof(OptionesAlitum, corvi),
      "0", "1", NIHIL, "0/1",
      "crows above the cave mouths" },
    { "-lampyrides", OPTIO_LONGUS,
      offsetof(OptionesAlitum, lampyrides),
      "0", "2", NIHIL, "N",
      "fireflies; 2 is a test" }
};

OptionesPars
ambulator_nexus_alites_optiones (
    OptionesAlitum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->aves        = -I;
    o->corvi       = -I;
    o->lampyrides  = -I;
    pars.titulus   = "Birds and fireflies";
    pars.tabula    = OPTIONES;
    pars.numerus   = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes     = o;
    redde pars;
}

vacuum
ambulator_nexus_alites_corvos_parare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    si (!ambulator_corvi_incipere(&cursus->corvi, cursus->piscina,
        cursus->antra.antra.semen))
    {
        redde;
    }
    cursus->corvi.sedes = cursus->castella_loca;
    dum (ambulator_corvi_curare(&cursus->corvi, &cursus->regio_limacum,
        &cursus->antra.antra, x, z, C))
    {
        /* pars cellae per vocatum */
    }
}

vacuum
ambulator_nexus_alites_in_lucem (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
         StatuaPictrixLux* lux)
{
    constans MundusCorpus* q = ambulator_corpus_foris(cursus);
         LampyridumCaelum  caelum;
      LampyridumSpectator  spectator;
             AuraEffectus  aura;

    si (!cursus->horologium || !ambulator_in_terra(cursus) || !q)
    {
        redde;
    }
    aura = aura_effectus(cursus->aura_valet ? &cursus->aura : NIHIL);
    caelum.hora = cursus->hora;
    caelum.tempus_anni = (s32)cursus->tempus_anni;
    caelum.pluvia = aura.pluvia + aura.nix;
    caelum.ventus = aura.ventus;
    spectator.x = q->x;
    spectator.y = q->y;
    spectator.z = q->z;
    spectator.oculus_x = oculus->locus.x;
    spectator.oculus_z = oculus->locus.z;
    ambulator_lampyrides_in_lucem(&cursus->lampyrides,
        &cursus->regio_limacum, &caelum, &spectator,
        (f64)(ambulator_nunc(cursus) - cursus->tempus.ludi_initium)
            / 1000.0,
        lux);
}

b32
ambulator_nexus_alites_corvos_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;

    si (   !ambulator_in_terra(cursus)
        || !ambulator_corvi_gradui(&cursus->corvi,
               &cursus->constitutio.corvi, c->x, c->z,
               cursus->horologium ? cursus->hora : -1.0f,
               (f32)ms / 1000.0f))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

b32
ambulator_nexus_alites_aves_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
      AmbulatorAvesTempus  tempus;

    tempus.tempus_anni  = cursus->tempus_anni;
    tempus.hora         = cursus->horologium ? cursus->hora : -1.0f;
    tempus.umor         = cursus->aura_valet
        ? cursus->aura.status.umor : 0.0f;
    tempus.pluvia       = cursus->aura_valet
        ? aura_effectus(&cursus->aura).pluvia : 0.0f;
    si (   !ambulator_in_terra(cursus)
        || !ambulator_aves_gradui(&cursus->aves,
               &cursus->constitutio.aves, &tempus,
               &cursus->regio_limacum, c->x, c->y, c->z,
               (f32)ms / 1000.0f))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}
