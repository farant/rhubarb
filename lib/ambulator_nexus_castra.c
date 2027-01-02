/* ambulator_nexus_castra.c - vide ambulator_nexus_castra.h */

#include "ambulator_nexus_castra.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_stelae.h"
#include <stddef.h>
#include <string.h>

#define CASTRORUM_HOSTIS  12.0f  /* propior: castra non ponuntur */

hic_manens constans OptioLudi OPTIONES[] = {
    { "-castra", OPTIO_LONGUS,
      offsetof(OptionesCastrorum, castra),
      "0", "1", NIHIL, "0/1",
      "travelling merchants and their camps" }
};

OptionesPars
ambulator_nexus_castra_optiones (
    OptionesCastrorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->castra     = -I;
    pars.titulus  = "Camps";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

/* hostis tam prope est ut nemo dormiat */
interior b32
_hostis_prope (
    constans Cursus* cursus)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
                      i32  k;

    si (!cursus->pugna_valet)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* h   = &cursus->pugna.pugna.creaturae[k];
                           f32  dx  = h->x - c->x;
                           f32  dz  = h->z - c->z;

        si (   h->adest && h->vita > 0
            && dx * dx + dz * dz < CASTRORUM_HOSTIS * CASTRORUM_HOSTIS)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

constans character*
ambulator_nexus_castra_negatio (
    Cursus* cursus)
{
     constans MundusSolum* solum =
         cursus->ambulator.latus.lusor.mundus.solum;
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
       constans character* causa = ambulator_occupatio(cursus);

    si (causa)
    {
        redde causa;
    }
    si (ambulator_unda_tenet(&cursus->unda))
    {
        redde "Stop surfing first";
    }
    si (cursus->aliger_valet && ambulator_aliger_tenet(&cursus->aliger))
    {
        redde "Land first";
    }
    si (   c->status == MUNDUS_STATUS_NATAT
        || c->status == MUNDUS_STATUS_FLUITAT
        || (solum && solum->fundi && c->y < solum->aquae_altitudo))
    {
        redde "Not in the water";
    }
    si (c->scandit)
    {
        redde "Not on a wall";
    }
    si (c->in_aere)
    {
        redde "Stand on the ground first";
    }
    si (_hostis_prope(cursus))
    {
        redde "Enemies are too close";
    }
    redde ambulator_pernoctis_locum_quaerere(&cursus->pernox,
        solum, c->x, c->y, c->z, c->facies) ? NIHIL
        : "No level ground for a fire here";
}

b32
ambulator_nexus_castra_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
              SermoStatus  status;
                      b32  adsunt;

    memset(&status, ZEPHYRUM, magnitudo(status));
    adsunt = ambulator_in_terra(cursus)
        && ambulator_castra_gradui(&cursus->castra,
               &cursus->possessiones.peculium,
               &cursus->constitutio.mercium.peculium, c->x, c->z,
               (f32)ms / 1000.0f);
    si (adsunt)
    {
        ambulator_castra_sermo(&cursus->castra,
            &cursus->possessiones.peculium,
            &cursus->constitutio.mercium.peculium, &status);
        status.pluit = cursus->aura_valet
            && aura_effectus(&cursus->aura).pluvia > PLUVIA_SERMONIS;
    }
    cursus->mercatoris_oculi    = status.caput;
    cursus->mercatoris_oculi.y  -= MERCATORIS_OCULI;
    ambulator_nexus_stelae_eruditionem_dare(cursus);
    sermo_mercatoris_gradui(&cursus->sermo, &status, (i32)ms);
    si (!adsunt)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}
