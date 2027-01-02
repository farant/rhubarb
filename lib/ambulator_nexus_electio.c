/* ambulator_nexus_electio.c - vide ambulator_nexus_electio.h */

#include "ambulator_nexus_electio.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include "ambulator_initium.h"
#include "harena_fenestra.h"
#include "hora_hybrida.h"
#include "ambulator_nexus_servata.h"
#include "ambulator_nexus_pugna.h"
#include "ambulator_nexus_persona.h"
#include "personae_ludi.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-electio", OPTIO_LONGUS,
      offsetof(OptionesElectionis, electio),
      "0", "1", NIHIL, "0/1",
      "the character menu before the world" },
    { "-persona", OPTIO_TEXTUS,
      offsetof(OptionesElectionis, persona),
      NIHIL, NIHIL, NIHIL, "NAME",
      "the character to look like" },
    { "-figura", OPTIO_TEXTUS,
      offsetof(OptionesElectionis, figura),
      NIHIL, NIHIL, NIHIL, "FILE",
      "wear the character in heroes/NAME.stml; saved changes show at"
      " once" }
};

OptionesPars
ambulator_nexus_electio_optiones (
    OptionesElectionis* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->electio    = -I;
    pars.titulus  = "Start menu";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

b32
ambulator_nexus_electio_perficere (
    OptionesElectionis* o,
         OptionesCausa* causa)
{
    si (   o->persona && personam_ludi_invenire(o->persona)
        >= PERSONAE_LUDI)
    {
        sprintf(causa->textus, "-persona: no such character: %.80s",
            o->persona);
        redde FALSUM;
    }
    redde VERUM;
}

b32
ambulator_nexus_electio_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    si (cursus->in_horto)
    {
        hortus_eventum(cursus->hortus, e);
        redde VERUM;
    }
    si (!cursus->in_electione)
    {
        redde FALSUM;
    }
    si (e->genus == EVENTUS_CLAVIS_DEPRESSUS)
    {
        cursus->electio->per_moderamen = FALSUM;
    }
    (vacuum)ligamina_eventum_accipere(&cursus->artium.ligamina, e);
    redde VERUM;
}

b32
ambulator_nexus_electio_notitiam (
                       Cursus* cursus,
    constans ModeramenNotitia* n)
{
    si (cursus->in_horto)
    {
        hortus_notitia(cursus->hortus, n);
        cursus->bulla_intus      = VERUM;
        cursus->bullae_temporis  = n->lectio.bullae;
        redde VERUM;
    }
    si (!cursus->in_electione)
    {
        redde FALSUM;
    }
    si (   n->genus         == MODERAMEN_NOTITIA_MUTATA
        && n->lectio.bullae != ZEPHYRUM)
    {
        cursus->electio->per_moderamen = VERUM;
    }
    ligamina_notitiam_accipere(&cursus->artium.ligamina, n);
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = n->lectio.bullae;
    redde VERUM;
}

b32
ambulator_nexus_electio_clavem_tacere (
     constans Cursus* cursus,
    constans Eventus* e)
{
    redde cursus->electio && e->genus == EVENTUS_CLAVIS_DEPRESSUS
        && (e->datum.clavis.runa == '[' || e->datum.clavis.runa == ']');
}

vacuum
ambulator_nexus_electio_personam_ponere (
                Cursus* cursus,
    constans character* titulus)
{
    constans PersonaLudi* p = persona_ludi(personam_ludi_invenire(
        titulus));

    si (   p && !mundus_latus_personam_ponere(&cursus->ambulator.latus,
        p->statua))
    {
        fprintf(stderr, "ambulator: persona '%s' in volumine deest\n",
            p->statua);
    }
    cursus->persona_titulus = p ? p->titulus : NIHIL;
    ornatus_ponere(&cursus->ornatus, ornatus_forma(p ? p->titulus
        : NIHIL), cursus->possessiones.ornatus != ZEPHYRUM);
}

vacuum
ambulator_nexus_electio_mundum_renovare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    si (!cursus->terra.tesserae)
    {
        redde;
    }
    si (cursus->pugna_valet)
    {
        ambulator_nexus_pugna_incipere(cursus, optiones);
    }
    memset(cursus->castra.tabernae, ZEPHYRUM,
        magnitudo(cursus->castra.tabernae));
    cursus->castra.tabernarum = ZEPHYRUM;
}

vacuum
ambulator_nexus_electio_monstrare (
                Cursus* cursus,
    constans character* via)
{
    i32 k;

    cursus->in_electione = ambulator_electio_aperire(cursus->electio,
        cursus->electio->servata.prima, via);
    ligamina_liberare(&cursus->artium.ligamina);
    per (k = ZEPHYRUM; k < (i32)HARENA_ACTIONES; k++)
    {
        ligamina_bullam_tacere(&cursus->artium.ligamina, k);
    }
    gradus_aequi_initiare(&cursus->electionis_aequi, LX, V);
    cursus->hortus_petitur  = FALSUM;
    cursus->in_horto        = FALSUM;
    cursus->electio_intrat  = FALSUM;
    cursus->velum           = 0.0f;
    cursus->veli_status     = VELUM_NULLUM;
    cursus->intrandum       = FALSUM;
}

vacuum
ambulator_nexus_electio_redire (
    Cursus* cursus)
{
    ambulator_nexus_servata_claudere(cursus);
    ambulator_stelas_dimittere(&cursus->stelae);
    charta_visum_claudere(&cursus->chartae_visus);
    ambulator_cursorem_ponere(cursus, FALSUM);
    unda_lusor_purgare(&cursus->unda.lusor,
        &cursus->ambulator.latus.lusor);
    ambulator_aligerum_purgare(&cursus->aliger,
        &cursus->ambulator.latus.lusor);
    ambulator_scansionem_purgare(&cursus->scansio,
        &cursus->ambulator.latus.lusor);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    ambulator_visor_purgare(&cursus->visor);
    pugna_ictus_purgare(&cursus->ictus);
    ambulator_nexus_pugna_telum_solvere(cursus);
    cursus->longe_tenta = FALSUM;
    ambulator_nexus_electio_monstrare(cursus, cursus->electio->via);
    ambulator_notare(cursus, "initium ludi");
}

b32
ambulator_nexus_electio_mundum_mutare (
    Cursus* cursus)
{
    constans AmbulatorElectio* e = cursus->electio;

    si (e->mundorum == ZEPHYRUM || e->mundus == cursus->mundus_indicis)
    {
        redde FALSUM;
    }
    cursus->mundi_transitus->petitus  = VERUM;
    cursus->mundi_transitus->mundus   = e->mundus;
    strcpy(cursus->mundi_transitus->via, e->via);
    cursus->ambulator.exeundum = VERUM;
    ambulator_notare(cursus, "mundus mutatur");
    redde VERUM;
}

/* mundi qui in indice offeruntur, et persona ex mundo priore veniens */
interior vacuum
_mundos_offerre (
    Cursus* cursus)
{
    AmbulatorElectio* e = cursus->electio;
                 i32  n = ambulator_initii_mundorum();
                 i32  k;

    si (cursus->mundus_indicis < n && n <= AMBULATOR_ELECTIONIS_MUNDI)
    {
        per (k = ZEPHYRUM; k < n; k++)
        {
            e->mundi[k] = ambulator_initii_mundus(k)->titulus;
        }
        e->mundorum  = n;
        e->mundus    = cursus->mundus_indicis;
    }
    si (cursus->in_electione && cursus->mundi_transitus->via[ZEPHYRUM])
    {
        strcpy(e->via, cursus->mundi_transitus->via);
        cursus->mundi_transitus->via[ZEPHYRUM]  = '\0';
        cursus->electio_intrat                  = VERUM;
        cursus->velum                           = 1.0f;
    }
}

vacuum
ambulator_nexus_electio_incipere (
    Cursus* cursus)
{
    constans AmbulatorServata* s;

    si (!cursus->electio)
    {
        redde;
    }
    si (   cursus->pro.pictrix && cursus->pro.sp
        && cursus->artium.scriptura)
    {
        cursus->electionis_scaena = ambulator_electio_scaena_creare(
            cursus->piscina, &cursus->bibliotheca);
    }
    si (cursus->electionis_scaena)
    {
        si (!cursus->asseclarum_pictura)
        {
            ambulator_nexus_pugna_asseclas_parare(cursus);
        }
        ambulator_nexus_electio_monstrare(cursus,
            cursus->mundi_transitus->via[ZEPHYRUM]
                ? cursus->mundi_transitus->via : NIHIL);
        _mundos_offerre(cursus);
    }
    si (cursus->in_electione)
    {
        redde;
    }
    fprintf(stderr, "ambulator: index personarum pingi non potest\n");
    s = &cursus->electio->servata;
    (vacuum)ambulator_nexus_servata_aperire(cursus,
        s->novissimum < s->numerus
        ? s->servata[s->novissimum].via : s->prima);
    ambulator_nexus_electio_personam_ponere(cursus,
        cursus->possessiones.persona);
    cursus->electio = NIHIL;
}

/* FALSUM: pictura aut fons deest */
interior b32
_hortum_parare (
    Cursus* cursus)
{
    si (!cursus->hortus && cursus->litterae)
    {
        cursus->hortus = hortus_picturam_creare(cursus->piscina,
            cursus->pro.pictrix, cursus->pro.sp, &cursus->bibliotheca,
            cursus->sonus.apertus ? &cursus->sonus : NIHIL,
            cursus->litterae);
    }
    si (!cursus->hortus)
    {
        fprintf(stderr, "ambulator: hortus parari non potest\n");
        redde FALSUM;
    }
    redde VERUM;
}

/* possessiones iam personae huius sunt */
interior vacuum
_hortum_incipere (
    Cursus* cursus,
       i32  persona)
{
    cursus->eruditio_horti = cursus->possessiones.eruditio;
    eruditio_unire(&cursus->eruditio_horti, &cursus->eruditio_addita);
    hortum_intrare(cursus->hortus,
        eruditio_signa_numerare(&cursus->eruditio_addita,
            LINGUA_IAPONICA) > ZEPHYRUM ? &cursus->eruditio_horti
            : &cursus->possessiones.eruditio, persona);
    cursus->hortus_petitur  = FALSUM;
    cursus->in_horto        = VERUM;
    cursus->velum           = 0.0f;    /* hortus velum suum habet */
    ambulator_notare(cursus, "hortus: intus");
}

vacuum
ambulator_nexus_electio_hortum_e_mundo (
    Cursus* cursus)
{
    si (!_hortum_parare(cursus))
    {
        redde;                         /* velum iterum aperitur */
    }
    ambulator_nexus_persona_sistere(cursus);
    _hortum_incipere(cursus, ambulator_index_personae(cursus));
    hortus_per_moderamen_ponere(cursus->hortus,
        cursus->rota.per_moderamen);
    cursus->veli_status = VELUM_NULLUM;
    ambulator_cursorem_ponere(cursus, VERUM);
}

vacuum
ambulator_nexus_electio_hortum_intrare (
    Cursus* cursus)
{
    character via[AMBULATOR_SERVATORUM_VIA];
          i32 persona;

    strcpy(via, cursus->electio->via);
    persona = ambulator_electio_persona(cursus->electio);
    si (   !_hortum_parare(cursus)
        || !ambulator_nexus_servata_aperire(cursus, via))
    {
        ambulator_nexus_servata_claudere(cursus);
        ambulator_nexus_electio_monstrare(cursus, via);
        redde;
    }
    cursus->electio_intrat = FALSUM;
    _hortum_incipere(cursus, persona);
}

vacuum
ambulator_nexus_electio_hortum_agere (
    Cursus* cursus,
       s64  ms)
{
    i32 latitudo;
    i32 altitudo;
    b32 intus;

    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    intus = hortum_agere(cursus->hortus, ms, latitudo, altitudo);
    si (hortum_mutatum(cursus->hortus))
    {
        ambulator_nexus_servata_condere(cursus);
    }
    si (intus)
    {
        redde;
    }
    ambulator_notare(cursus, "hortus: foras");
    si (!cursus->in_electione)
    {
        /* in mundum: persona ubi stetit adhuc stat */
        cursus->in_horto      = FALSUM;
        cursus->velum         = 1.0f;
        cursus->velum_celere  = VERUM;
        cursus->veli_status   = VELUM_APERITUR;
        ambulator_cursorem_ponere(cursus, FALSUM);
        ambulator_nexus_persona_sistere(cursus);
        redde;
    }
    ambulator_nexus_servata_claudere(cursus);
    ambulator_nexus_electio_monstrare(cursus, cursus->electio->via);
    cursus->velum = 1.0f;              /* _electionem_agere aperit */
}
