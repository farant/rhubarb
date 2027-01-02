/* ambulator_nexus_servata.c - vide ambulator_nexus_servata.h */

#include "ambulator_nexus_servata.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include "lectiones.h"
#include "ambulator_nexus_stelae.h"
#include "ambulator_nexus_scidulae.h"
#include "ambulator_nexus_memoriale.h"
#include "hora_hybrida.h"
#include "pictrix.h"
#include "tabula_pixelorum.h"
#include "ambulator_nexus_charta.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define DEFECTUS_LATITUDO  CCCXX
#define DEFECTUS_ALTITUDO  CLXXX

hic_manens constans OptioLudi OPTIONES[] = {
    { "-possessiones", OPTIO_TEXTUS,
      offsetof(OptionesServatorum, possessiones),
      NIHIL, NIHIL, NIHIL, "FILE",
      "the save to use" }
};

OptionesPars
ambulator_nexus_servata_optiones (
    OptionesServatorum* o)
{
    OptionesPars pars;

    memset(o, ZEPHYRUM, magnitudo(*o));
    pars.titulus  = "Saves";
    pars.tabula   = OPTIONES;
    pars.numerus  = OPTIONES_NUMERUS(OPTIONES);
    pars.sedes    = o;
    redde pars;
}

vacuum
ambulator_nexus_servata_condere (
    Cursus* cursus)
{
    ChartaMemoria* charta = ambulator_nexus_charta_memoria(cursus);

    si (charta && cursus->servatae)
    {
        ambulator_chartam_condere(&cursus->charta_insulae, charta);
    }
    si (!possessiones_servare(cursus->servatae, &cursus->possessiones,
        (s64)hora_hybrida_physica()))
    {
        ambulator_notare(cursus, "possessiones scribi non potuerunt");
        cursus->servati_defectus = "the save cannot be written";
    }
    alioquin si (cursus->servatae)
    {
        cursus->servati_defectus = NIHIL;
    }
}

vacuum
ambulator_nexus_servata_locum_notare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (!cursus->mundus_communis || !cursus->servatae)
    {
        redde;
    }
    ambulator_mundi_locum_notare(cursus->mundus_communis,
        &cursus->possessiones, x, z, (s32)m->lusor.oculi_gyrus,
        cursus->oppidi_onus.locus && ambulator_oppidum_distantia(
            &cursus->oppidi_onus, x, z) <= 0.0f);
}

interior constans character*
_servati_causa (
    LudusServatusStatus status)
{
    commutatio (status)
    {
        casus LUDUS_SERVATUS_OCCUPATUS:
            redde "alius ambulator tenet";
        casus LUDUS_SERVATUS_NOVIOR:
            redde "a versione noviore scripta";
        casus LUDUS_SERVATUS_LAESUS:
        casus LUDUS_SERVATUS_ALIENUS:
            redde "laesa aut aliena est";
        casus LUDUS_SERVATUS_VACUUS:
        casus LUDUS_SERVATUS_BONUS:
        casus LUDUS_SERVATUS_INACCESSUS:
        ordinarius:
            redde "legi aut scribi non potest";
    }
}

/* eadem homini in schirmo */
interior constans character*
_defectus_verba (
    LudusServatusStatus status)
{
    redde status == LUDUS_SERVATUS_OCCUPATUS
        ? "another running game has the save"
        : status == LUDUS_SERVATUS_NOVIOR
        ? "the save is from a newer version"
        : status == LUDUS_SERVATUS_LAESUS ? "the save is damaged"
        : status == LUDUS_SERVATUS_ALIENUS
        ? "the save is from another game"
        : "the save cannot be opened";
}

vacuum
ambulator_nexus_servata_claudere (
    Cursus* cursus)
{
    /* scidulae quae adhuc volant servantur */
    ambulator_nexus_scidulae_colligere(cursus);
    si (cursus->undae_valet)
    {
        (vacuum)circuli_undae_finire(&cursus->circuli.circuli,
            &cursus->possessiones.circuli);
        ambulator_circulos_purgare(&cursus->circuli);
    }
    ambulator_nexus_servata_condere(cursus);
    ambulator_nexus_memoriale_finire(cursus);
    possessiones_claudere(cursus->servatae);
    ambulator_nexus_scidulae_oblivisci(cursus);
    cursus->servatae          = NIHIL;
    cursus->servati_defectus  = NIHIL;
    si (cursus->piscina_servati)
    {
        piscina_destruere(cursus->piscina_servati);
        cursus->piscina_servati = NIHIL;
    }
    possessiones_incipere(&cursus->possessiones);
    ambulator_nexus_charta_reddere(cursus);
    cursus->dies_redditus = FALSUM;
}

b32
ambulator_nexus_servata_aperire (
                Cursus* cursus,
    constans character* via)
{
    LudusServatusStatus status = LUDUS_SERVATUS_INACCESSUS;

    ambulator_nexus_servata_claudere(cursus);
    ambulator_nexus_memoriale_incipere(cursus, via);
    cursus->piscina_servati = piscina_generare_dynamicum("servatum",
        LXIV * M);
    cursus->servatae = cursus->piscina_servati
        ? possessiones_aperire(via, cursus->piscina_servati,
              &cursus->possessiones, &status) : NIHIL;
    si (!cursus->servatae)
    {
        cursus->servati_defectus = _defectus_verba(status);
        fprintf(stderr, "ambulator: %s: %s; hoc cursu nihil servatur\n",
            via, _servati_causa(status));
    }
    si (possessiones_exemplar_conditio(cursus->servatae)
        == LUDUS_EXEMPLAR_FRACTUM)
    {
        fprintf(stderr, "ambulator: %s: exemplar fieri non potuit"
            " (discus plenus?); servatum ipsum sanum est\n", via);
    }
    si (possessiones_artes_ignotae(cursus->servatae))
    {
        fprintf(stderr, "ambulator: %s: artes legi non possunt (laesae"
            " aut versionis novioris): manent ut sunt, exemplar iuxta"
            " est; hoc cursu artes novae non servantur\n", via);
    }
    ambulator_nexus_charta_reddere(cursus);
    ornatus_ponere(&cursus->ornatus, cursus->ornatus.forma,
        cursus->possessiones.ornatus != ZEPHYRUM);
    redde cursus->servatae != NIHIL;
}

vacuum
ambulator_nexus_servata_defectum_pingere (
    Cursus* cursus)
{
    PiscinaNotatio nota;
         character linea[LXXX];
            chorda textus;
               i32 latitudo;
               i32 x;
               i32 y;

    si (!cursus->servati_defectus || !cursus->pro.pictrix)
    {
        redde;
    }
    si (!cursus->defectus_tabula)
    {
        cursus->defectus_tabula = tabula_pixelorum_creare_nuda(
            cursus->piscina, DEFECTUS_LATITUDO, DEFECTUS_ALTITUDO);
    }
    si (!cursus->defectus_tabula)
    {
        redde;
    }
    nota = piscina_notare(cursus->piscina);
    sprintf(linea, "Not saving: %.60s", cursus->servati_defectus);
    textus    = chorda_ex_literis(linea, cursus->piscina);
    latitudo  = textus.mensura * VI + VIII;
    tabula_pixelorum_vacare(cursus->defectus_tabula, ZEPHYRUM);
    per (y = ZEPHYRUM; y < XIII; y++)
    {
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            tabula_pixelorum_ponere_pixelum(cursus->defectus_tabula,
                (DEFECTUS_LATITUDO - latitudo) / II + x, y,
                RGBA(12, 16, 24, 200));
        }
    }
    tabula_pixelorum_pingere_chordam(cursus->defectus_tabula,
        (DEFECTUS_LATITUDO - latitudo) / II + IV, III, textus,
        RGB(255, 130, 110));
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix,
        cursus->defectus_tabula, VERUM);
    piscina_reficere(cursus->piscina, nota);
}

/* servatum hominis, solum si homo ludit. FALSUM: hoc cursu nullum */
interior b32
_possessionum_via (
               Cursus* cursus,
    constans Optiones* optiones,
            character  via[M])
{
    LudusServatusStatus status;

    /* servata ante domum: primum quod adest semel transfertur */
    hic_manens constans character* constans VETERA[] = {
        "build/ambulator/possessiones-plenae.volumen",
        "build/ambulator/possessiones.volumen"
    };
    constans character* domus;
                   i32  k;

    /* officina genitoris servatum lusoris non aperit nec mutat */
    si (   !ambulator_optiones_homo(optiones)
        || optiones->officina.genitor)
    {
        redde FALSUM;
    }
    domus = lectiones_ambitus("HOME");
    domus = domus && domus[ZEPHYRUM] ? domus
        : lectiones_ambitus("USERPROFILE");
    si (!domus || !domus[ZEPHYRUM])
    {
        cursus->servati_defectus = "there is no home folder";
        fprintf(stderr, "ambulator: domus ignota; nihil servatur\n");
        redde FALSUM;
    }
    sprintf(via, "%.800s/%s", domus, POSSESSIONUM_VIA);
    si (ambulator_servata_prima_seposita(via))
    {
        redde VERUM;         /* homo eam seposuit: vetera non redeunt */
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(VETERA)
        / magnitudo(VETERA[ZEPHYRUM])); k++)
    {
        /* translato uno cetera nihil agunt: 'via' iam est. Fracta
         * translatione plagula nova NON creatur, ne vetus relinquatur:
         * cursus proximus iterum temptat */
        commutatio (possessiones_transferre(VETERA[k], via,
            cursus->piscina, (s64)hora_hybrida_physica(), &status))
        {
            casus POSSESSIONES_TRANSLATAE:
                fprintf(stderr, "ambulator: %s in %s translatum\n",
                    VETERA[k], via);
                frange;
            casus POSSESSIONES_TRANSLATIO_FRACTA:
                fprintf(stderr, "ambulator: servata vetera (%s) in %s"
                    " transferri non possunt: %s; hoc cursu nihil"
                    " servatur, proximo iterum temptabitur\n",
                    VETERA[k], via, _servati_causa(status));
                cursus->servati_defectus
                    = "the old save could not be moved";
                redde FALSUM;
            casus POSSESSIONES_NIHIL_TRANSFERENDUM:
            ordinarius:
                frange;
        }
    }
    redde VERUM;
}

vacuum
ambulator_nexus_servata_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    constans character* via = optiones->servata.possessiones;
             character  ordinaria[M];

    possessiones_incipere(&cursus->possessiones);
    ambulator_nexus_stelae_kana_addere(cursus, optiones);
    (vacuum)ambulator_artes_creare(&cursus->artium, cursus->piscina);
    (vacuum)ambulator_rotam_creare(&cursus->rota, cursus->piscina);
    (vacuum)ambulator_pernoctem_creare(&cursus->pernox,
        cursus->piscina);
    si (via && optiones->electio.electio == ZEPHYRUM)
    {
        (vacuum)ambulator_nexus_servata_aperire(cursus, via);
        redde;
    }
    si (!via && _possessionum_via(cursus, optiones, ordinaria))
    {
        via = ordinaria;
    }
    si (!via)
    {
        redde;
    }
    cursus->electio = (AmbulatorElectio*)piscina_allocare_ordinatum(
        cursus->piscina, magnitudo(AmbulatorElectio), VIII);
    si (!cursus->electio)
    {
        redde;
    }
    memset(cursus->electio, ZEPHYRUM, magnitudo(*cursus->electio));
    (vacuum)ambulator_servata_legere(&cursus->electio->servata, via);
    si (optiones->electio.electio == ZEPHYRUM)
    {
        constans AmbulatorServata* s = &cursus->electio->servata;

        (vacuum)ambulator_nexus_servata_aperire(cursus,
            s->novissimum < s->numerus
            ? s->servata[s->novissimum].via : via);
        cursus->electio = NIHIL;
    }
}

vacuum
ambulator_nexus_servata_diem_curare (
    Cursus* cursus)
{
    PossessionesTempus* t = &cursus->possessiones.tempus;
    PossessionesTempus  prior;
         AmbulatorDies  dies;

    si (   !cursus->dies_redditus || !cursus->horologium
        || !cursus->servatae || !ambulator_in_terra(cursus)
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde;
    }
    prior             = *t;
    dies.hora         = cursus->hora;
    dies.tempus_anni  = cursus->tempus_anni;
    dies.dies_acti    = cursus->dies_acti;
    ambulator_diem_scribere(t, &dies);
    si (   prior.notus
        && (prior.dies != t->dies || prior.anni != t->anni))
    {
        ambulator_nexus_servata_condere(cursus);
    }
}

b32
ambulator_nexus_servata_locus_valet (
    constans Cursus* cursus)
{
    redde ambulator_mundi_locus_valet(cursus->mundus_communis,
        &cursus->possessiones);
}
