/* ambulator_nexus_aliger.c - vide ambulator_nexus_aliger.h */

#include "ambulator_nexus_aliger.h"
#include "ambulator_cursus.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-aliger", OPTIO_LONGUS,
      offsetof(OptionesAligeri, aliger),
      "0", "1", "0", "0/1",
      "start in the flying machine" }
};

OptionesPars
ambulator_nexus_aliger_optiones (
    OptionesAligeri* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Flying machine";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_aliger_licet (
    constans Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    redde cursus->aliger_valet && ambulator_in_terra(cursus)
        && !mundus_latus_intus(m) && !cursus->saltus_pendet
        && cursus->veli_status != VELUM_CLAUDITUR
        && m->iactor.tormentum.status == TORMENTUM_QUIES
        && !ambulator_unda_tenet(&cursus->unda)
        && !ambulator_scansio_tenet(&cursus->scansio);
}

vacuum
ambulator_nexus_aliger_vocare (
    Cursus* cursus)
{
    MundusLusor* lusor = &cursus->ambulator.latus.lusor;

    si (   !ambulator_nexus_aliger_licet(cursus)
        || ambulator_aliger_tenet(&cursus->aliger)
        || ambulator_aliger_propinquus(&cursus->aliger, lusor))
    {
        redde;
    }
    si (ambulator_aligerum_vocare(&cursus->aliger, lusor))
    {
        ambulator_notare(cursus, "machina volans venit");
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

b32
ambulator_nexus_aliger_agere (
    Cursus* cursus)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (   !ambulator_nexus_aliger_licet(cursus)
        || (!ambulator_aliger_tenet(&cursus->aliger)
            && m->ostium_propinquum >= ZEPHYRUM))
    {
        redde FALSUM;
    }
    redde ambulator_aligerum_agere(&cursus->aliger, &m->lusor);
}

i32
ambulator_nexus_aliger_bullas (
    Cursus* cursus,
       i32  bullae,
       i32  pressae)
{
    b32 vehitur = cursus->aliger_valet
        && ambulator_aliger_tenet(&cursus->aliger);

    cursus->aligeri_bullae  &= bullae;
    pressae                 ^= pressae & cursus->aligeri_bullae;
    si (   !vehitur && (pressae & BITUM(INFERA))
        && ambulator_nexus_aliger_agere(cursus))
    {
        cursus->aligeri_bullae |= BITUM(INFERA);
    }
    si (vehitur && (bullae & BITUM(DEXTRA)))
    {
        si (pressae & BITUM(DEXTRA))
        {
            (vacuum)ambulator_nexus_aliger_agere(cursus);
        }
        cursus->aligeri_bullae |= BITUM(DEXTRA);
    }
    si (cursus->aliger_valet)
    {
        si (pressae & BITUM(CRUX_DEXTRA))
        {
            ambulator_nexus_aliger_vocare(cursus);
        }
        bullae ^= bullae & BITUM(CRUX_DEXTRA);
    }
    redde bullae ^ (bullae & cursus->aligeri_bullae);
}

b32
ambulator_nexus_aliger_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    i32 runa;
    b32 nova;

    si (   !cursus->aliger_valet || !ambulator_in_terra(cursus)
        || mundus_latus_intus(&cursus->ambulator.latus)
        || e->genus != EVENTUS_CLAVIS_DEPRESSUS
        || (e->datum.clavis.modificantes
            & (MOD_SUPER | MOD_IMPERIUM | MOD_ALT)))
    {
        redde FALSUM;
    }
    runa = (i32)e->datum.clavis.runa;
    nova = e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA;
    si (runa == 'e' || runa == 'E')
    {
        /* in aere E tacet: ante descendendum est */
        redde (nova && ambulator_nexus_aliger_agere(cursus))
            || ambulator_aliger_tenet(&cursus->aliger);
    }
    si (runa != 'g' && runa != 'G')
    {
        redde FALSUM;
    }
    si (nova)
    {
        ambulator_nexus_aliger_vocare(cursus);
    }
    redde VERUM;
}

b32
ambulator_nexus_aliger_curare (
    Cursus* cursus,
       s64  ms)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (!cursus->aliger_valet)
    {
        redde FALSUM;
    }
    si (!ambulator_in_terra(cursus) || mundus_latus_intus(m))
    {
        ambulator_aligerum_purgare(&cursus->aliger, &m->lusor);
        redde FALSUM;
    }
    ambulator_aligerum_personae(&cursus->aliger, m->persona,
        m->tituli_personae, m->generatio_statuarum);
    si (   cursus->aliger_vocandus && m->lusor.positum
        && !cursus->saltus_pendet && !cursus->in_electione)
    {
        si (ambulator_nexus_aliger_licet(cursus))
        {
            ambulator_aligerum_evocare(&cursus->aliger, &m->lusor);
        }
        cursus->aliger_vocandus =
            !ambulator_aliger_tenet(&cursus->aliger);
    }
    si (!ambulator_aligerum_curare(&cursus->aliger, &m->lusor,
            &cursus->constitutio.aliger, (f32)ms / 1000.0f))
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}
