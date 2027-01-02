/* ambulator_nexus_unda.c - vide ambulator_nexus_unda.h */

#include "ambulator_nexus_unda.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_servata.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-circuli", OPTIO_LONGUS,
      offsetof(OptionesUndae, circuli),
      "0", "3", "1", "N",
      "rings for the earth wave; 2 and 3 are tests" }
};

OptionesPars
ambulator_nexus_unda_optiones (
    OptionesUndae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Surfing";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_unda_premere (
    Cursus* cursus)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (   !cursus->undae_valet || !ambulator_in_terra(cursus)
        || mundus_latus_intus(m) || cursus->saltus_pendet
        || cursus->veli_status        == VELUM_CLAUDITUR
        || m->iactor.tormentum.status != TORMENTUM_QUIES)
    {
        redde;
    }
    si (cursus->aliger_valet && ambulator_aliger_tenet(&cursus->aliger))
    {
        redde;
    }
    si (ambulator_scansio_tenet(&cursus->scansio))
    {
        redde;
    }
    ambulator_undam_premere(&cursus->unda, &m->lusor);
}

b32
ambulator_nexus_unda_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    si (   !cursus->undae_valet || !ambulator_in_terra(cursus)
        || mundus_latus_intus(&cursus->ambulator.latus)
        || e->genus != EVENTUS_CLAVIS_DEPRESSUS
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT))
        || (e->datum.clavis.runa != 'r' && e->datum.clavis.runa != 'R'))
    {
        redde FALSUM;
    }
    si (e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA)
    {
        ambulator_nexus_unda_premere(cursus);
    }
    redde VERUM;
}

/* circuli post undam. Redde: pingendum */
interior b32
_circulos_curare (
    Cursus* cursus,
       s64  ms)
{
    AmbulatorCirculorumQuadrum q;
                           b32 fit;

    q.mores     = &cursus->constitutio.circuli;
    q.unda      = &cursus->unda.lusor;
    q.lusor     = &cursus->ambulator.latus.lusor;
    q.nota      = &cursus->possessiones.circuli;
    q.secundae  = (f32)ms / 1000.0f;
    fit         = ambulator_circulos_curare(&cursus->circuli, &q);
    si (cursus->circuli.circuli.nota_mutata)
    {
        ambulator_nexus_servata_condere(cursus);
    }
    redde fit;
}

b32
ambulator_nexus_unda_curare (
    Cursus* cursus,
       s64  ms)
{
      MundusLatusMontatio* m = &cursus->ambulator.latus;
    AmbulatorUndaeQuadrum  q;
                      b32  fit;

    si (!cursus->undae_valet)
    {
        redde FALSUM;
    }
    si (!ambulator_in_terra(cursus) || mundus_latus_intus(m))
    {
        unda_lusor_purgare(&cursus->unda.lusor, &m->lusor);
        si (circuli_undae_finire(&cursus->circuli.circuli,
            &cursus->possessiones.circuli))
        {
            ambulator_nexus_servata_condere(cursus);
        }
        ambulator_circulos_purgare(&cursus->circuli);
        redde FALSUM;
    }
    q.mores         = &cursus->constitutio.unda;
    q.pugnae_mores  = &cursus->constitutio.pugna;
    q.pugna         = cursus->pugna_valet ? &cursus->pugna : NIHIL;
    q.nivalis       = ambulator_nix_adest(cursus);
    q.secundae      = (f32)ms / 1000.0f;
    ambulator_undam_personae(&cursus->unda, m->persona,
        m->tituli_personae, m->generatio_statuarum);
    ambulator_circulos_ducere(&cursus->circuli, &cursus->unda.lusor,
        &m->lusor);
    fit = ambulator_undam_curare(&cursus->unda, &m->lusor, &q);
    fit = _circulos_curare(cursus, ms) || fit;
    si (!fit)
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

vacuum
ambulator_nexus_unda_personam_inclinare (
          constans Cursus* cursus,
    constans StatuaLocata* origo,
             StatuaLocata* locata)
{
    si (   cursus->unda.positura
        && origo->statua == cursus->ambulator.latus.persona)
    {
        unda_posituram_locare(cursus->unda.positura,
            &cursus->unda.lusor, locata);
    }
    si (   cursus->aliger_valet
        && origo->statua == cursus->ambulator.latus.persona)
    {
        ambulator_aligeri_personam(&cursus->aliger,
            cursus->ambulator.latus.lusor.corpus.facies, locata);
    }
}
