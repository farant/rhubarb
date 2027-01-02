/* ambulator_constitutio.c - tabula communis ambulatoris; caput
 * include/ambulator_constitutio.h
 */

#include "ambulator_constitutio.h"
#include "acies_visus_constitutio.h"
#include "ambulator_initium.h"
#include "aura_constitutio.h"
#include "cadentia_constitutio.h"
#include "circuli_undae_constitutio.h"
#include "grex_constitutio.h"
#include "hypogeum_constitutio.h"
#include "mundus_lusor_constitutio.h"
#include "pugna_constitutio.h"
#include "tormentum_lusor_constitutio.h"
#include "aliger_constitutio.h"
#include "unda_lusor_constitutio.h"
#include "constitutio_additamenta.h"

#include <string.h>

/* acta deesse possunt: ludus sine editionibus currit, causa dicitur */
interior vacuum
_acta_aperire (
     AmbulatorConstitutio* a,
       constans character* via,
                      Xar* vitia)
{
    ConstitutioCausa causa;

    si (!via)
    {
        redde;
    }
    strcpy(causa.textus, "volumen aperiri non potest");
    a->volumen = volumen_aperire_aut_creare(a->piscina, via);
    si (a->volumen)
    {
        a->acta = constitutio_acta_aperire(a->tabula,
            CONSTITUTIO_MANUS, a->volumen, NIHIL, a->piscina, &causa);
    }
    si (!a->acta)
    {
        constitutio_vitium_addere(vitia, a->piscina, via, causa.textus);
    }
}

/* moduli quos hypogea soli legunt, iidem qui in tools/harena.c */
interior b32
_hypogea_instituere (
    AmbulatorConstitutio* a,
        ConstitutioCausa* causa)
{
    redde harena_mores_instituere(a->tabula, &a->visus, causa)
        && hypogeum_constitutio_instituere(a->tabula, &a->incolarum,
               causa)
        && trux_mores_instituere(a->tabula, &a->truces, causa)
        && harena_merces_mores_instituere(a->tabula, &a->mercium, causa)
        && harena_iactus_mores_instituere(a->tabula, &a->iactuum, causa)
        && harena_elementa_mores_instituere(a->tabula, &a->elementorum,
               causa);
}

b32
ambulator_constitutionem_creare (
                          AmbulatorConstitutio*  a,
         constans AmbulatorConstitutioOptiones*  optiones,
                                       Piscina*  piscina,
                                           Xar** vitia)
{
    ConstitutioCausa causa;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->piscina      = piscina;
    a->aura         = aura_mores_ordinarii();
    a->oves         = grex_mores_ovium();
    a->cadentia     = cadentia_mores_ordinarii();
    a->lusor        = mundus_lusor_mores_ordinarii();
    a->tormentum    = tormentum_lusor_mores_ordinarii();
    a->unda         = unda_lusor_mores_ordinarii();
    a->circuli      = circuli_undae_mores_ordinarii();
    a->aliger       = aliger_lusor_mores_ordinarii();
    a->pugna        = pugna_mores_ordinarii();
    a->gigantis     = gigas_mores_ordinarii();
    a->gigantes     = ambulator_gigantes_mores_ordinarii();
    a->praeda       = ambulator_praedae_mores_ordinarii();
    a->scidulae     = scidulae_praedae_mores_ordinarii();
    a->castra       = castra_mores_ordinarii();
    a->stelae       = stelae_mores_ordinarii();
    a->corvi        = ambulator_corvi_mores_ordinarii();
    a->campana      = ambulator_campanae_mores_ordinarii();
    a->aves         = ambulator_aves_mores_ordinarii();
    a->dies         = ambulator_dies_mores_ordinarii();
    a->visor        = ambulator_visor_mores_ordinarii();
    a->acies        = acies_visus_mores_ordinarii();
    a->pictura      = pictura_mores_ordinarii();
    a->artes        = experientia_mores_ordinarii();
    a->visus        = harena_mores_ordinarii();
    a->incolarum    = hypogeum_mores_ordinarii();
    a->truces       = trux_mores_ordinarii();
    a->mercium      = harena_merces_mores_ordinarii();
    a->iactuum      = harena_iactus_mores_ordinarii();
    a->elementorum  = harena_elementa_mores_ordinarii();
    *vitia          = xar_creare(piscina, (i32)magnitudo(chorda));
    a->tabula       = constitutio_creare(piscina);
    si (!a->tabula)
    {
        constitutio_vitium_addere(*vitia, piscina, "tabula",
            "memoria deest");
        redde FALSUM;
    }
    si (!aura_constitutio_instituere(a->tabula, &a->aura, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "aura",
            causa.textus);
        redde FALSUM;
    }
    si (!grex_constitutio_instituere(a->tabula, &a->oves, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "grex",
            causa.textus);
        redde FALSUM;
    }
    si (!cadentia_constitutio_instituere(a->tabula, &a->cadentia,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "cadentia",
            causa.textus);
        redde FALSUM;
    }
    si (!mundus_lusor_constitutio_instituere(a->tabula, &a->lusor,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "lusor",
            causa.textus);
        redde FALSUM;
    }
    si (!tormentum_lusor_constitutio_instituere(a->tabula,
            &a->tormentum, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "tormentum",
            causa.textus);
        redde FALSUM;
    }
    si (!unda_lusor_constitutio_instituere(a->tabula, &a->unda,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "unda",
            causa.textus);
        redde FALSUM;
    }
    si (!circuli_undae_constitutio_instituere(a->tabula, &a->circuli,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "circuli",
            causa.textus);
        redde FALSUM;
    }
    si (!aliger_constitutio_instituere(a->tabula, &a->aliger, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "aliger",
            causa.textus);
        redde FALSUM;
    }
    si (!pugna_constitutio_instituere(a->tabula, &a->pugna, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "pugna",
            causa.textus);
        redde FALSUM;
    }
    si (!gigas_mores_instituere(a->tabula, &a->gigantis, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "gigas",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_gigantes_constitutio_instituere(a->tabula,
            &a->gigantes, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "gigantes",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_praedae_constitutio_instituere(a->tabula, &a->praeda,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "praeda",
            causa.textus);
        redde FALSUM;
    }
    si (!scidulae_praedae_constitutio_instituere(a->tabula,
            &a->scidulae, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "scidulae",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_castra_constitutio_instituere(a->tabula, &a->castra,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "castra",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_stelae_constitutio_instituere(a->tabula, &a->stelae,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "stelae",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_corvi_constitutio_instituere(a->tabula, &a->corvi,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "corvi",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_campanae_constitutio_instituere(a->tabula,
        &a->campana, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "campana",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_aves_constitutio_instituere(a->tabula, &a->aves,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "aves",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_dies_constitutio_instituere(a->tabula, &a->dies,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "dies",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_visor_constitutio_instituere(a->tabula, &a->visor,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "visor",
            causa.textus);
        redde FALSUM;
    }
    si (!acies_visus_constitutio_instituere(a->tabula, &a->acies,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "acies",
            causa.textus);
        redde FALSUM;
    }
    si (!pictura_constitutio_instituere(a->tabula, &a->pictura,
            &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "pictura",
            causa.textus);
        redde FALSUM;
    }
    si (!experientia_mores_instituere(a->tabula, &a->artes, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "artes",
            causa.textus);
        redde FALSUM;
    }
    si (!ambulator_initium_instituere(a->tabula, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "initium",
            causa.textus);
        redde FALSUM;
    }
    si (!_hypogea_instituere(a, &causa))
    {
        constitutio_vitium_addere(*vitia, piscina, "hypogea",
            causa.textus);
        redde FALSUM;
    }
    si (!constitutio_additamenta_onerare(a->tabula, optiones->viae,
            optiones->viarum, piscina, *vitia))
    {
        redde FALSUM;
    }
    _acta_aperire(a, optiones->via_editionum, *vitia);
    (vacuum)constitutio_ligata_scribere(a->tabula, VERUM);
    redde VERUM;
}

vacuum
ambulator_constitutionem_destruere (
    AmbulatorConstitutio* a)
{
    si (a->acta)
    {
        constitutio_acta_claudere(a->acta);
        a->acta = NIHIL;
    }
    si (a->volumen)
    {
        volumen_claudere(a->volumen);
        a->volumen = NIHIL;
    }
    si (a->tabula)
    {
        constitutio_destruere(a->tabula);
        a->tabula = NIHIL;
    }
}

i32
ambulator_constitutionem_applicare (
    AmbulatorConstitutio* a)
{
    AuraMores aura;
    GrexMores oves;
          i32 scripti;

    a->aura_mutata   = FALSUM;
    a->oves_mutatae  = FALSUM;
    si (!a->tabula)
    {
        redde ZEPHYRUM;
    }
    aura     = a->aura;
    oves     = a->oves;
    scripti  = constitutio_ligata_scribere(a->tabula, FALSUM);
    a->aura_mutata = memcmp(&aura, &a->aura, magnitudo(aura))
        != ZEPHYRUM;
    a->oves_mutatae = memcmp(&oves, &a->oves, magnitudo(oves))
        != ZEPHYRUM;
    redde scripti;
}


/* ==================================================
 * Rogationes
 * ================================================== */
