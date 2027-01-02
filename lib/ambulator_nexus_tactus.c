/* ambulator_nexus_tactus.c - vide ambulator_nexus_tactus.h */

#include "ambulator_nexus_tactus.h"
#include "ambulator_hypogeum.h"
#include <math.h>
#include <stddef.h>
#include <string.h>

/* secundae post iactum ultimum: deinde oculus a umero redit */
#define TELI_MORA  2.5f

hic_manens constans OptioLudi OPTIONES[] = {
    { "-tactus", OPTIO_VEXILLUM,
      offsetof(OptionesTactus, tactus),
      NIHIL, NIHIL, NIHIL, NIHIL,
      "buttons on the screen, and a log of speed and memory" }
};

OptionesPars
ambulator_nexus_tactus_optiones (
    OptionesTactus* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Touch";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_tactus_incipere (
                     Cursus* cursus,
    constans OptionesTactus* o)
{
    si (o->tactus)
    {
        cursus->tactus.activus = VERUM;
        ambulator_mensuram_initiare(&cursus->mensura,
            cursus->initium_ms, fenestra_tempus_ms());
    }
}

b32
ambulator_nexus_tactus_eventum (
              Cursus* cursus,
    constans Eventus* e)
{
    Eventus suus;
        i32 latitudo = ZEPHYRUM;
        i32 altitudo = ZEPHYRUM;
        i32 lata;
        i32 alta;

    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    si (ambulator_tactus_eventum(&cursus->tactus, e, latitudo,
        altitudo))
    {
        redde VERUM;
    }
    si (   cursus->tactus.modus != AMBULATOR_TACTUS_LAPIS
        || (e->genus != EVENTUS_MUS_DEPRESSUS
            && e->genus != EVENTUS_MUS_MOTUS
            && e->genus != EVENTUS_MUS_LIBERATUS)
        || e->datum.mus.indicator_genus != EVENTUS_INDICATOR_TACTUS
        || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || !cursus->pro.pictrix)
    {
        redde FALSUM;
    }
    /* puncta fenestrae -> pixela metae, in quibus lapis pictus est */
    pictrix_magnitudo(cursus->pro.pictrix, &lata, &alta);
    suus = *e;
    suus.datum.mus.x = (s32)((f32)e->datum.mus.x * (f32)lata
        / (f32)latitudo);
    suus.datum.mus.y = (s32)((f32)e->datum.mus.y * (f32)alta
        / (f32)altitudo);
    ambulator_stelae_eventum(&cursus->stelae, &suus);
    redde VERUM;
}

b32
ambulator_nexus_tactus_haurire (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    /* sine vitro tacet: lectio aliena bullas moderaminis veri solveret */
    si (   cursus->tactus.activus
        && ambulator_tactum_haurire(&cursus->tactus,
               fenestra_tempus_ms(), notitia))
    {
        redde VERUM;
    }
    si (!proscaenium_notitiam_haurire(&cursus->pro, notitia))
    {
        redde FALSUM;
    }
    moderamen_tactile_cedere(&cursus->tactus.tactile);
    redde VERUM;
}

interior vacuum
_statum_legere (
           constans Cursus* cursus,
    AmbulatorTactusStatus* s)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->sine_charta = !cursus->chartae_visus.ligatus
        || !ambulator_charta_potest(&cursus->charta_insulae)
        || cursus->in_hypogeo || cursus->in_conclavi;
    si (cursus->in_hypogeo || cursus->in_conclavi)
    {
        redde;
    }
    s->lapis     = ambulator_stelae_tenet(&cursus->stelae);
    s->ad_mercem = ambulator_castra_ad_mercem(&cursus->castra);
    s->ad_lapidem = cursus->lapis_licet;
    s->pugna      = cursus->pugna_valet && ambulator_in_terra(cursus)
        && !mundus_latus_intus(&cursus->ambulator.latus);
    s->promptum   = cursus->visor.promptum;
    s->rota      = rota_patet(&cursus->rota.rota);
    s->quaestio  = cursus->pernox.pernox.status == PERNOX_ROGAT;
    s->castra    = !s->quaestio
        && ambulator_pernox_tenet(&cursus->pernox);
    s->charta    = cursus->chartae_visus.patet;
    s->artes     = cursus->artium.arbor.patet;
    s->tabella   = cursus->in_horto || ambulator_index_patet(cursus);
    s->in_unda   = ambulator_unda_tenet(&cursus->unda);
    s->scandit   = cursus->scansio_valet
        && ambulator_scansio_tenet(&cursus->scansio);
    si (cursus->in_electione && !cursus->in_horto && cursus->electio)
    {
        constans AmbulatorElectio* e = cursus->electio;

        s->personae   = VERUM;
        s->creatio    = e->modus == AMBULATOR_ELECTIO_CREATIO;
        s->prima      = e->servata.numerus == ZEPHYRUM;
        s->seponenda  = e->modus == AMBULATOR_ELECTIO_SEPONENDA
            || e->modus == AMBULATOR_ELECTIO_REDDENDA;
    }
    si (cursus->aliger_valet)
    {
        s->volat           = ambulator_aliger_tenet(&cursus->aliger);
        s->in_solo         = !cursus->aliger.lusor.machina.volat;
        s->iuxta_aligerum  = ambulator_aliger_propinquus(
            &cursus->aliger, &cursus->ambulator.latus.lusor);
    }
}

/* ictus: puncta fenestrae -> pixela metae -> pixela @tabulae */
interior b32
_in_tabulam (
              constans Cursus* cursus,
    constans TabulaPixelorum* tabula,
                         f32* x,
                         f32* y)
{
                         i32  latitudo;
                         i32  altitudo;
                         i32  lata;
                         i32  alta;
                         i32  sedes[IV];

    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    pictrix_magnitudo(cursus->pro.pictrix, &lata, &alta);
    si (   !tabula || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || !pictrix_tabulae_locus(cursus->pro.pictrix, tabula,
               ZEPHYRUM, ZEPHYRUM, (i32)tabula->latitudo,
               (i32)tabula->altitudo, &sedes[ZEPHYRUM], &sedes[I],
               &sedes[II], &sedes[III])
        || sedes[II] == ZEPHYRUM || sedes[III] == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *x = (*x * (f32)lata / (f32)latitudo - (f32)sedes[ZEPHYRUM])
        * (f32)tabula->latitudo / (f32)sedes[II];
    *y = (*y * (f32)alta / (f32)altitudo - (f32)sedes[I])
        * (f32)tabula->altitudo / (f32)sedes[III];
    redde VERUM;
}

/* hypogeum bullas suas et ictus suos habet */
interior vacuum
_hypogeum_curare (
    Cursus* cursus)
{
    f32 x;
    f32 y;

    si (   moderamen_tactile_ictum(&cursus->tactus.tactile, &x, &y)
        && cursus->pro.pictrix && _in_tabulam(cursus,
            ambulator_hypogeum_scriptura(cursus->hypogeum), &x, &y))
    {
        ambulator_hypogeum_tangere(cursus->hypogeum,
            (s32)floor((f64)x), (s32)floor((f64)y));
    }
    ambulator_tactum_alienum_ponere(&cursus->tactus);
    ambulator_hypogeum_tactum_ponere(cursus->hypogeum,
        &cursus->tactus.tactile, cursus->tactus.activus,
        cursus->antrum_plenum);
}

/* digitus indicem personarum volvit */
interior vacuum
_electionem_trahere (
    Cursus* cursus)
{
    f32 ab_x;
    f32 ab_y;
    f32 x;
    f32 y;
    b32 tentus;

    tentus = moderamen_tactile_tractum(&cursus->tactus.tactile, &ab_x,
            &ab_y, &x, &y)
        && cursus->pro.pictrix
        && _in_tabulam(cursus, cursus->artium.scriptura, &ab_x, &ab_y)
        && _in_tabulam(cursus, cursus->artium.scriptura, &x, &y);
    si (!tentus && !cursus->electio->trahitur)
    {
        redde;
    }
    ambulator_electio_trahere(cursus->electio, tentus,
        tentus ? (s32)ab_x : ZEPHYRUM, tentus ? (s32)ab_y : ZEPHYRUM,
        tentus ? (s32)(y - ab_y) : ZEPHYRUM);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

vacuum
ambulator_nexus_tactus_curare (
    Cursus* cursus)
{
    AmbulatorTactusStatus status;
                      f32 x;
                      f32 y;

    si (cursus->in_hypogeo && !cursus->in_electione)
    {
        _hypogeum_curare(cursus);
        redde;
    }
    _statum_legere(cursus, &status);
    /* ictus semper hauritur: vetus rotam postea apertam non tangit */
    si (   moderamen_tactile_ictum(&cursus->tactus.tactile, &x, &y)
        && (status.rota || status.personae) && cursus->pro.pictrix
        && _in_tabulam(cursus, status.rota ? cursus->rota.tabula
            : cursus->artium.scriptura, &x, &y))
    {
        si (status.rota)
        {
            ambulator_rotam_tangere(&cursus->rota, (s32)x, (s32)y);
        }
        alioquin
        {
            ambulator_electio_tangere(cursus->electio, (s32)x, (s32)y);
            _statum_legere(cursus, &status);
        }
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
    si (status.personae && !status.rota)
    {
        _electionem_trahere(cursus);
    }
    si (status.rota)
    {
        cursus->rota.per_digitum = cursus->tactus.activus;
    }
    si (cursus->electio)
    {
        cursus->electio->per_digitum = cursus->tactus.activus;
    }
    cursus->pernox.per_digitum = cursus->tactus.activus;
    cursus->stelae.per_digitum = cursus->tactus.activus;
    si (   status.charta && cursus->tactus.activus
        && cursus->tactus.modus != AMBULATOR_TACTUS_CHARTA)
    {
        cursus->chartae_visus.per_digitum = VERUM;
    }
    ambulator_tactum_modum_ponere(&cursus->tactus, &status);
}

b32
ambulator_nexus_tactus_telum (
    Cursus* cursus,
       b32  licet,
       f32  secundae)
{
    b32 iacit = cursus->tactus.iacit && licet;

    si (!cursus->visor.promptum)
    {
        cursus->telum_digiti = 0.0f;
    }
    /* telum mutatum videri debet */
    si (iacit || (cursus->tactus.mutat && licet))
    {
        si (!cursus->visor.promptum)
        {
            ambulator_visor_commutare(&cursus->visor);
            ambulator_pingendum_ponere(&cursus->ambulator);
        }
        cursus->telum_digiti = TELI_MORA;
    }
    alioquin si (cursus->telum_digiti > 0.0f)
    {
        cursus->telum_digiti -= secundae;
        si (cursus->telum_digiti <= 0.0f)
        {
            ambulator_visor_commutare(&cursus->visor);
            ambulator_pingendum_ponere(&cursus->ambulator);
        }
    }
    redde iacit;
}

vacuum
ambulator_nexus_tactus_pingere (
    Cursus* cursus)
{
    i32 latitudo = ZEPHYRUM;
    i32 altitudo = ZEPHYRUM;

    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    ambulator_tactum_pingere(&cursus->tactus, latitudo, altitudo,
        cursus->piscina);
}

vacuum
ambulator_nexus_tactus_mensurare (
    Cursus* cursus)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
      constans character* pictura = cursus->in_hypogeo
        ? (cursus->tuber ? "cave-simple" : cursus->media ? "cave-medium"
            : "cave-full")
        : cursus->tuber ? "simple" : cursus->media ? "medium" : "full";

    ambulator_mensuram_addere(&cursus->mensura, fenestra_tempus_ms(),
        cursus->quadri_tempus ? pictrix_horologium_ms(
            cursus->pro.pictrix, HOROLOGIUM_QUADRI) : -1.0,
        pictura, c->x, c->z);
}
