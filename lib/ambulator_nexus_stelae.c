/* ambulator_nexus_stelae.c - vide ambulator_nexus_stelae.h */

#include "ambulator_nexus_stelae.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include <stdio.h>
#include "ambulator_nexus_terrenum.h"
#include "ambulator_nexus_servata.h"
#include "ambulator_nexus_pugna.h"
#include <stddef.h>
#include <string.h>

hic_manens constans OptioLudi OPTIONES[] = {
    { "-stelae", OPTIO_LONGUS,
      offsetof(OptionesStelarum, stelae),
      "0", "1", NIHIL, "0/1",
      "carved stones in the land" },
    { "-stelarum-manus", OPTIO_LONGUS,
      offsetof(OptionesStelarum, manus),
      "0", "1", "0", "0/1",
      "test: a hand that traces by itself" },
    { "-verba", OPTIO_TEXTUS,
      offsetof(OptionesStelarum, verba),
      NIHIL, NIHIL, NIHIL, "LIST",
      "words already found, or \"all\"" },
    { "-kana", OPTIO_TEXTUS,
      offsetof(OptionesStelarum, kana),
      NIHIL, NIHIL, NIHIL, "LIST",
      "letters already known, or \"all\"" }
};

OptionesPars
ambulator_nexus_stelae_optiones (
    OptionesStelarum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->stelae     = -I;
    pars.titulus  = "Carved stones and words";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

/* persona in solo quieto stat, nemo eam petit */
interior b32
_lapis_licet (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* c = &m->lusor.corpus;
                             i32  k;

    si (   !ambulator_stelae_ad_lapidem(&cursus->stelae)
        || !ambulator_in_terra(cursus) || mundus_latus_intus(m)
        || c->in_aere
        || cursus->saltus_pendet
        || ambulator_vehitur(cursus)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; cursus->pugna_valet && k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* h =
            &cursus->pugna.pugna.creaturae[k];
                           f32 d_x = h->x - c->x;
                           f32 d_z = h->z - c->z;

        si (   h->id != ZEPHYRUM && h->vita > ZEPHYRUM && h->vidit
            && d_x * d_x + d_z * d_z < HOSTIS_PROPE * HOSTIS_PROPE)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

vacuum
ambulator_nexus_stelae_incipere (
    Cursus* cursus)
{
    ambulator_nexus_pugna_telum_solvere(cursus);
    mundus_latus_focus_amissus(&cursus->ambulator.latus);
    cursus->longe_tenta = FALSUM;
    ambulator_nexus_servata_condere(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

b32
ambulator_nexus_stelae_clavem (
              Cursus* cursus,
    constans Eventus* e)
{
    si (!ambulator_stelae_tenet(&cursus->stelae))
    {
        redde FALSUM;
    }
    ambulator_stelae_eventum(&cursus->stelae, e);
    redde VERUM;
}

b32
ambulator_nexus_stelae_notitiam (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    si (!ambulator_stelae_tenet(&cursus->stelae))
    {
        redde FALSUM;
    }
    ambulator_stelae_notitia(&cursus->stelae, notitia);
    /* A quae ultima lapidem clausit foris tacet donec solvitur */
    cursus->bulla_intus      = VERUM;
    cursus->bullae_temporis  = notitia->lectio.bullae;
    memset(&notitia->lectio, ZEPHYRUM, magnitudo(notitia->lectio));
    ambulator_notitiam_accipere(&cursus->ambulator, notitia);
    redde VERUM;
}

vacuum
ambulator_nexus_stelae_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    constans Stela* proxima;

    si (!ambulator_stelas_incipere(&cursus->stelae, cursus->piscina,
        (s32)optiones->terrenum.semen, stelae_orbis_clavis(
            (s32)optiones->terrenum.orbis,
            optiones->terrenum.insula > ZEPHYRUM)))
    {
        redde;
    }
    stelae_mores_ponere(&cursus->stelae.index,
        &cursus->constitutio.stelae);
    ambulator_stelae_automaton_ponere(&cursus->stelae,
        optiones->stelae.manus > ZEPHYRUM);
    ambulator_stelae_omnes(&cursus->stelae, &cursus->regio_limacum,
        cursus->castra.valet ? &cursus->castra.index : NIHIL,
        (f32)optiones->terrenum.initium_x,
        (f32)optiones->terrenum.initium_z);
    proxima = stela_proxima(&cursus->stelae.index,
        (f32)optiones->terrenum.initium_x,
        (f32)optiones->terrenum.initium_z);
    si (proxima)
    {
        imprimere("ambulator: lapis scriptus proximus: %.1f %.1f"
            " (locus %u)\n", (f64)proxima->x, (f64)proxima->z,
            (insignatus integer)proxima->locus);
    }
    ambulator_nexus_terrenum_aliena_tradere(cursus);
}

vacuum
ambulator_nexus_stelae_agere (
    Cursus* cursus,
       s64  ms)
{
    constans MundusCorpus* c = &cursus->ambulator.latus.lusor.corpus;
                      b32  tenuit = ambulator_stelae_tenet(
                          &cursus->stelae);
                      b32 tenet;
    AmbulatorStelaeExitus exitus = ambulator_stelae_agere(
        &cursus->stelae, &cursus->possessiones.stelae,
        &cursus->possessiones.eruditio, c->x, c->z, ms);

    si (exitus == AMBULATOR_STELAE_GLANS)
    {
        peculium_nummos_addere(&cursus->possessiones.peculium, I);
        cursus->nummi_conspicui = NUMMI_CONSPICUI;
    }
    cursus->lapis_licet = _lapis_licet(cursus);   /* bulla vitri */
    tenet = ambulator_stelae_tenet(&cursus->stelae);
    si (tenet && !tenuit)              /* manus ficta aperuit */
    {
        ambulator_nexus_stelae_incipere(cursus);
    }
    alioquin si (exitus != AMBULATOR_STELAE_NIHIL)
    {
        ambulator_nexus_servata_condere(cursus);
    }
    ambulator_cursorem_ponere(cursus,
        tenet || cursus->chartae_visus.patet);
    si (   cursus->stelae.modus != AMBULATOR_STELAE_QUIES
        || ambulator_stelae_ad_lapidem(&cursus->stelae))
    {
        ambulator_pingendum_ponere(&cursus->ambulator);
    }
}

vacuum
ambulator_nexus_stelae_pingere (
                   Cursus* cursus,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo)
{
    si (!ambulator_in_terra(cursus))
    {
        redde;
    }
    ambulator_stelas_pingere(&cursus->stelae, oculus,
        &cursus->possessiones.eruditio, x, y, latitudo, altitudo,
        cursus->ambulator.per_moderamen ? "[X]" : "[J]");
    si (cursus->undae_valet)
    {
        ambulator_circulos_pingere(&cursus->circuli, x, y, latitudo,
            altitudo);
    }
}

vacuum
ambulator_nexus_stelae_kana_addere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    KanaScita scita;
          i32 k;

    memset(&scita, ZEPHYRUM, magnitudo(scita));
    si (optiones->stelae.kana)
    {
        kana_textum_discere(&scita,
            chorda_ex_literis(optiones->stelae.kana,
            cursus->piscina));
    }
    per (k = ZEPHYRUM; k < KANA_SIGNA; k++)
    {
        si (kana_scita(&scita, k))
        {
            (vacuum)eruditio_signum_discere(&cursus->eruditio_addita,
                LINGUA_IAPONICA, k);
        }
    }
}

vacuum
ambulator_nexus_stelae_eruditionem_addere (
               Cursus* cursus,
    constans Optiones* optiones)
{
     DictaTabula* dicta = &cursus->sermo.dicta;
          chorda  malum;
             i32  k;

    si (   optiones->stelae.verba
        && !dicta_verba_discere(dicta, optiones->stelae.verba, &malum))
    {
        fprintf(stderr, "ambulator: -verba: unknown word %.*s\n",
            (integer)malum.mensura, (constans character*)malum.datum);
    }
    per (k = ZEPHYRUM; k < dicta->verborum; k++)
    {
        si (dicta->verba[k].inventum)
        {
            (vacuum)eruditio_verbum_discere(&cursus->eruditio_addita,
                LINGUA_IAPONICA, dicta->verba[k].id);
        }
    }
}

vacuum
ambulator_nexus_stelae_eruditionem_dare (
    Cursus* cursus)
{
    Eruditio e;

    si (!cursus->sermo.valet)
    {
        redde;
    }
    e = cursus->possessiones.eruditio;
    eruditio_unire(&e, &cursus->eruditio_addita);
    sermo_eruditionem_ponere(&cursus->sermo, &e);
}

b32
ambulator_nexus_stelae_aperire (
    Cursus* cursus)
{
    si (   !_lapis_licet(cursus)
        || !ambulator_stelam_aperire(&cursus->stelae,
            &cursus->possessiones.stelae,
            &cursus->possessiones.eruditio))
    {
        redde FALSUM;
    }
    ambulator_nexus_stelae_incipere(cursus);
    redde VERUM;
}
