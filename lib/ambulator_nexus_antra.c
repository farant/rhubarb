/* ambulator_nexus_antra.c - vide ambulator_nexus_antra.h */

#include "ambulator_nexus_antra.h"
#include "ambulator_cursus.h"
#include "pictura_constitutio.h"
#include "ambulator_nexus_pugna.h"
#include "ambulator_nexus_stelae.h"
#include "ambulator_nexus_servata.h"
#include "ambulator_nexus_pictura.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define VELI_ANTRI_MS       CL           /* antrum exeunti nigrescit */
#define FORAS_LONGE         3.4f         /* a limine, post hypogeum */

hic_manens constans OptioLudi OPTIONES[] = {
    { "-antra", OPTIO_LONGUS,
      offsetof(OptionesAntrorum, antra),
      "0", "3", NIHIL, "N",
      "cave mouths; 2 and 3 are tests" }
};

OptionesPars
ambulator_nexus_antra_optiones (
    OptionesAntrorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->antra      = -I;
    pars.titulus  = "Caves";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

/* ante os ponitur, tergo ad portam: gradus proximus non statim iterum
 * introit */
interior vacuum
_ante_os_ponere (
    Cursus* cursus)
{
    constans Antrum* os  = &cursus->intrandi_os;
        MundusLusor* l   = &cursus->ambulator.latus.lusor;
                f32  longe;

    per (longe = FORAS_LONGE; longe > 1.0f; longe -= 0.4f)
    {
        si (mundus_corpus_ponere(&l->mundus, &l->corpus,
            os->x + os->foras_x * longe, os->z + os->foras_z * longe))
        {
            l->corpus.facies = (f32)(atan2((f64)os->foras_x,
                (f64)os->foras_z) * 180.0 / 3.14159265358979);
            si (l->corpus.facies < 0.0f)
            {
                l->corpus.facies += 360.0f;
            }
            redde;
        }
    }
}

vacuum
ambulator_nexus_antra_lumen_curare (
    Cursus* cursus)
{
    StatuaPictrixQualitas qualitas;
                      i32 latitudo;
                      i32 altitudo;
                      f32 claritas;
                      f32 scala  = 1.0f;
                      s32 via    =
                          ambulator_nexus_pictura_lumen_electum(
                          cursus, &claritas);
                      b32 valet  = cursus->in_hypogeo
                          && ambulator_hypogeum_lumen_ponere(
                          cursus->hypogeum, cursus->pro.pictrix,
                          cursus->terra.opifices,
                          via == CONCLAVE_LUMEN_CASCADAE, claritas);

    si (cursus->qualitas_data || !cursus->pro.sp)
    {
        redde;
    }
    si (valet)
    {
        pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
        scala = pictura_acuminis_scala(&cursus->constitutio.pictura,
            latitudo, altitudo);
    }
    si (scala == cursus->acuminis_scala)
    {
        redde;
    }
    cursus->acuminis_scala  = scala;
    qualitas                = ambulator_nexus_pictura_qualitas(cursus);
    si (!cursus->tuber && scala < qualitas.scala)
    {
        qualitas.scala = scala;
    }
    statua_pictrix_qualitatem_ponere(cursus->pro.sp, &qualitas);
}

b32
ambulator_nexus_antra_os_curare (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* c = &m->lusor.corpus;
                 constans Antrum* os;

    si (   !ambulator_in_terra(cursus) || mundus_latus_intus(m)
        || cursus->saltus_pendet
        || ambulator_unda_tenet(&cursus->unda)
        || ambulator_aliger_tenet(&cursus->aliger)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde FALSUM;
    }
    os = cursus->antrorum_modus > I && cursus->census.quadra > XXX
        ? ambulator_antra_propinquum(&cursus->antra, c->x, c->y, c->z)
        : ambulator_antra_transitum(&cursus->antra, c->x, c->y, c->z);
    si (!os)
    {
        redde FALSUM;
    }
    cursus->intrandi_os  = *os;
    cursus->intrandum    = VERUM;
    cursus->veli_status  = VELUM_CLAUDITUR;
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

vacuum
ambulator_nexus_antra_intrare (
    Cursus* cursus)
{
    AmbulatorHypogeumMores mores;

    mores.pugna        = &cursus->constitutio.pugna;
    mores.visus        = &cursus->constitutio.visus;
    mores.incolarum    = &cursus->constitutio.incolarum;
    mores.gigantis     = &cursus->constitutio.gigantis;
    mores.truces       = &cursus->constitutio.truces;
    mores.mercium      = &cursus->constitutio.mercium;
    mores.iactuum      = &cursus->constitutio.iactuum;
    mores.elementorum  = &cursus->constitutio.elementorum;
    mores.artium       = &cursus->constitutio.artes;
    si (!cursus->hypogeum && cursus->pro.pictrix)
    {
        cursus->hypogeum = ambulator_hypogeum_creare(cursus->piscina,
            cursus->pro.sp, &cursus->bibliotheca,
            cursus->sonus.apertus ? &cursus->sonus : NIHIL);
        si (cursus->hypogeum)
        {
            ambulator_hypogeum_automaton_ponere(cursus->hypogeum,
                cursus->antrorum_modus == II);
            ambulator_hypogeum_sermonem_ponere(cursus->hypogeum,
                &cursus->sermo);
            ambulator_nexus_scidulae_hypogeo_ligare(cursus);
        }
    }
    si (   !cursus->hypogeum
        || !ambulator_hypogeum_intrare(cursus->hypogeum,
               cursus->intrandi_os.semen,
               ambulator_index_personae(cursus), &cursus->possessiones,
               &mores))
    {
        ambulator_notare(cursus, "hypogeum parari non potest");
        redde;
    }
    ambulator_nexus_stelae_eruditionem_dare(cursus);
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
    cursus->longe_tenta  = FALSUM;
    /* qui intus desinit ante os incipit, non in ipso ore */
    _ante_os_ponere(cursus);
    ambulator_nexus_servata_locum_notare(cursus,
        cursus->ambulator.latus.lusor.corpus.x,
        cursus->ambulator.latus.lusor.corpus.z);
    cursus->in_hypogeo   = VERUM;
    ambulator_nexus_antra_lumen_curare(cursus);  /* ante primum */
    cursus->velum        = 0.0f;       /* hypogeum ex tenebris venit */
    cursus->veli_status  = VELUM_NULLUM;
    ambulator_notare(cursus, "hypogeum: intus");
}

/* ex hypogeo in terram: velum nigrum inde aperitur */
interior vacuum
_foras (
    Cursus* cursus)
{
    constans HarenaLuminisNumeri* lumen;

    lumen                = ambulator_hypogeum_luminis_numeri(
        cursus->hypogeum);
    si (lumen)
    {
        imprimere("ambulator: hypogeum: lumen fontes %u electi %u"
            " cellae %u structurae %u scala %.2f\n",
            (insignatus integer)lumen->fontes,
            (insignatus integer)lumen->electi,
            (insignatus integer)lumen->cellarum,
            (insignatus integer)lumen->structurae,
            (duplex)cursus->acuminis_scala);
    }
    ambulator_nexus_scidulae_colligere(cursus);
    cursus->in_hypogeo      = FALSUM;
    cursus->exeundum_antro  = FALSUM;
    ambulator_hypogeum_relinquere(cursus->hypogeum);
    ambulator_nexus_servata_condere(cursus);
    _ante_os_ponere(cursus);
    cursus->velum        = 1.0f;
    cursus->veli_status  = VELUM_APERITUR;
    si (cursus->antrorum_modus > I)
    {
        cursus->antrorum_modus = I;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    ambulator_notare(cursus, "hypogeum: foras");
}

vacuum
ambulator_nexus_antra_agere (
    Cursus* cursus,
       s64  ms)
{
                             i32  latitudo;
                             i32  altitudo;
                             b32  intus;

    si (cursus->exeundum_antro)
    {
        /* quadrum longum velum non transilit */
        cursus->velum += ms > VELI_ANTRI_MS / III ? 1.0f / 3.0f
            : (f32)ms / (f32)VELI_ANTRI_MS;
        si (cursus->velum < 1.0f)
        {
            redde;
        }
        cursus->velum = 1.0f;
        si (cursus->veli_status == VELUM_CLAUDITUR)
        {
            /* quadrum unum omnino nigrum monstratur, deinde mora */
            cursus->veli_status = VELUM_APERITUR;
            redde;
        }
        _foras(cursus);
        redde;
    }
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    intus = ambulator_hypogeum_agere(cursus->hypogeum, ms, latitudo,
        altitudo);
    si (harena_descensus_profunditas(ambulator_hypogeum_descensus(
        cursus->hypogeum)) != cursus->servata_profunditas)
    {
        /* solum novum: quadrum hoc iam longum est */
        cursus->servata_profunditas = harena_descensus_profunditas(
            ambulator_hypogeum_descensus(cursus->hypogeum));
        ambulator_nexus_servata_condere(cursus);
    }
    si (ambulator_hypogeum_artes_mutatae(cursus->hypogeum))
    {
        ambulator_nexus_servata_condere(cursus);
    }
    si (   cursus->antrorum_modus == III
        && ambulator_hypogeum_pugna(cursus->hypogeum)->passus > CXX)
    {
        intus = FALSUM;
    }
    si (intus)
    {
        redde;
    }
    si (cursus->antrum_plenum)
    {
        cursus->exeundum_antro  = VERUM;
        cursus->velum           = 0.0f;
        cursus->veli_status     = VELUM_CLAUDITUR;
        redde;
    }
    _foras(cursus);
}
