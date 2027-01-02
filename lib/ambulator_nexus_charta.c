/* ambulator_nexus_charta.c - vide ambulator_nexus_charta.h */

#include "ambulator_nexus_charta.h"
#include "ambulator_cursus.h"
#include "ambulator_nexus_stelae.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-mappa", OPTIO_LONGUS,
      offsetof(OptionesChartae, mappa),
      "0", "4", NIHIL, "N",
      "the map and how fine it is; 0: none" }
};

OptionesPars
ambulator_nexus_charta_optiones (
    OptionesChartae* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->mappa      = -I;
    pars.titulus  = "Map";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

ChartaMemoria*
ambulator_nexus_charta_memoria (
    Cursus* cursus)
{
    redde cursus->mundus_communis == AMBULATOR_MUNDUS_NOVUS
        ? &cursus->possessiones.charta_insulae
        : cursus->mundus_communis == AMBULATOR_MUNDUS_VETUS
        ? &cursus->possessiones.charta : NIHIL;
}

/* mus et digiti punctis fenestrae loquuntur, charta pixelis metae */
interior Eventus
_eventum_chartae (
              Cursus* cursus,
    constans Eventus* e)
{
    Eventus fructus   = *e;
        i32 latitudo  = ZEPHYRUM;
        i32 altitudo  = ZEPHYRUM;
        i32 lata      = ZEPHYRUM;
        i32 alta      = ZEPHYRUM;

    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    pictrix_magnitudo(cursus->pro.pictrix, &lata, &alta);
    si (   latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || (lata == latitudo && alta == altitudo))
    {
        redde fructus;
    }
    si (e->genus == EVENTUS_MUS_ROTULA)
    {
        fructus.datum.rotula.x = e->datum.rotula.x * (s32)lata
            / (s32)latitudo;
        fructus.datum.rotula.y = e->datum.rotula.y * (s32)alta
            / (s32)altitudo;
    }
    alioquin si (   e->genus == EVENTUS_MUS_DEPRESSUS
                 || e->genus == EVENTUS_MUS_LIBERATUS
                 || e->genus == EVENTUS_MUS_MOTUS)
    {
        fructus.datum.mus.x = e->datum.mus.x * (s32)lata
            / (s32)latitudo;
        fructus.datum.mus.y = e->datum.mus.y * (s32)alta
            / (s32)altitudo;
    }
    redde fructus;
}

b32
ambulator_nexus_charta_licet (
    constans Cursus* cursus)
{
    redde cursus->chartae_visus.ligatus
        && !cursus->chartae_visus.patet
        && !cursus->scidulae.patet
        && ambulator_charta_potest(&cursus->charta_insulae)
        && ambulator_in_terra(cursus) && !cursus->in_electione
        && !cursus->in_hypogeo && !cursus->in_horto
        && !cursus->saltus_pendet
        && !cursus->officina.tabella.aperta
        && !cursus->officina.index.apertus
        && !cursus->artium.arbor.patet
        && !rota_patet(&cursus->rota.rota)
        && cursus->pernox.pernox.status == PERNOX_ABEST
        && !ambulator_stelae_tenet(&cursus->stelae)
        && cursus->veli_status == VELUM_NULLUM;
}

b32
ambulator_nexus_charta_aperire (
    Cursus* cursus)
{
    si (   !ambulator_nexus_charta_licet(cursus)
        || !charta_visum_aperire(&cursus->chartae_visus))
    {
        redde FALSUM;
    }
    ambulator_nexus_stelae_incipere(cursus);
    ambulator_cursorem_ponere(cursus, VERUM);
    redde VERUM;
}

b32
ambulator_nexus_charta_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    si (cursus->chartae_visus.patet)
    {
        Eventus chartae = _eventum_chartae(cursus, e);

        charta_visus_eventum(&cursus->chartae_visus, &chartae);
        /* magnitudo fenestrae et focus etiam ceteris nuntiantur */
        redde e->genus == EVENTUS_CLAVIS_DEPRESSUS
            || e->genus == EVENTUS_CLAVIS_LIBERATUS
            || e->genus == EVENTUS_TEXTUS
            || (e->genus >= EVENTUS_MUS_DEPRESSUS
                && e->genus <= EVENTUS_MUS_DUPLEX);
    }
    redde e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && e->datum.clavis.runa == 'm'
        && !ambulator_maiuscula(e)
        && e->datum.clavis.actio != EVENTUS_ACTIO_ITERATA
        && ambulator_nexus_charta_aperire(cursus);
}

b32
ambulator_nexus_charta_notitiam (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    i32 signum  = (i32)I << MODERAMEN_BULLA_SELECTIO;
    i32 bullae  = notitia->genus == MODERAMEN_NOTITIA_MUTATA
        ? notitia->lectio.bullae : ZEPHYRUM;
    b32 pressa  = (bullae & signum) != ZEPHYRUM
        && !(cursus->chartae_bullae & signum);

    cursus->chartae_bullae = bullae;
    si (cursus->chartae_visus.patet)
    {
        charta_visus_notitia(&cursus->chartae_visus, notitia);
    }
    alioquin si (!pressa || !ambulator_nexus_charta_aperire(cursus))
    {
        /* bulla quae chartam clausit tabellam officinae non aperit */
        cursus->charta_tacet = cursus->charta_tacet
            && (bullae & signum);
        si (cursus->charta_tacet)
        {
            notitia->lectio.bullae ^= signum;
        }
        redde FALSUM;
    }
    /* bulla quae chartam claudit foris tacet donec solvitur */
    cursus->charta_tacet     = VERUM;
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = bullae;
    ambulator_undam_exitum_tacere(&cursus->unda, (bullae
        & ((i32)I << MODERAMEN_BULLA_DEXTRA)) != ZEPHYRUM);
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}

vacuum
ambulator_nexus_charta_agere (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (cursus->charta_insulae.locus_notus)
    {
        charta_visum_viatoris_ponere(&cursus->chartae_visus,
            cursus->charta_insulae.x, cursus->charta_insulae.z,
            m->lusor.oculi_gyrus);
    }
    si (charta_visum_agere(&cursus->chartae_visus,
        cursus->charta_insulae.viva, ms))
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
}

vacuum
ambulator_nexus_charta_reddere (
    Cursus* cursus)
{
    constans ChartaMemoria* m = ambulator_nexus_charta_memoria(cursus);
             ChartaMemoria  nulla;

    memset(&nulla, ZEPHYRUM, magnitudo(nulla));
    ambulator_chartam_reddere(&cursus->charta_insulae, m ? m : &nulla);
}
