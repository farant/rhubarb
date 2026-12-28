/* <aedilis corpus="lib/arboretum.c"/> */
/* arboretum.h - ARBORETUM: formae arborum omnium et saxorum quae terra
 * generata ponit, per tempora anni
 *
 * SPECIES a ludo dantur (ArboretumSpecies): linea una tabulae et ubi
 * species crescat dicit et quomodo formae eius gignantur.
 *
 * Formae SEMEL gignuntur (genitores), in quoque genere ordine aetatis:
 * iuvenes humiles et tenues primum. Numerus formarum generis per
 * tempora idem est, ergo arbores stantes tempore mutato formam novam
 * statim induunt. Statuae in piscina vocantis vivunt.
 *
 * Structura magna est: intra aliam aut in piscina teneatur.
 *
 * USUS:
 *   regio = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
 *   (vacuum)arboretum_regioni_dare(SPECIES, N, &regio);
 *   arboretum_initiare(&a, SPECIES, N);
 *   per (k = ZEPHYRUM; k < N; k++)
 *       (vacuum)arboretum_genus_gignere(&a, piscina, k, I);
 *   arboretum_tesseris_dare(&a, I, tesserae);
 *
 * SPECIEM NOVAM ADDERE (exemplum: tabula ambulatoris,
 * lib/ambulator_silva.c):
 *   1. Genitor plantae adsit (genitor_acer.h exemplum est). Si
 *      parametra "aetas" et "apertura" habet, nihil ultra poscitur.
 *   2. Lineam in FINE tabulae specierum adde: numerus speciei locus
 *      eius in tabula est, priores ergo manent.
 *   3. sedes: quota pars arborum speciei 'ex' in quaque formula nova
 *      fiat (TERRENUM_CRESCIT_PARS), aut ubi ipsa silvam teneat
 *      (TERRENUM_CRESCIT_DOMINANS), aut quam densa extra silvam
 *      crescat (TERRENUM_CRESCIT_COPIA: frutex, gramen altum).
 * Nihil aliud mutatur: terra, tesserae, arbores longinquae, sonus
 * frondium, tempora anni tabulam legunt. */

#ifndef ARBORETUM_H
#define ARBORETUM_H

#include "latina.h"
#include "genitor.h"
#include "piscina.h"
#include "statua.h"
#include "terrenum.h"
#include "terrenum_longinqua.h"
#include "terrenum_tesserae.h"

#define ARBORETUM_TEMPORA  IV     /* ver, aestas, autumnus, hiems */
#define ARBORETUM_SAXA     VIII   /* formae saxorum graniti */

/* forma una dum paratur: 'aptare' petitionem mutat (et genitorem, si
 * forma alium poscit) */
nomen structura {
    constans Genitor* genitor;
      GenitorPetitio  petitio;    /* semen et tempus iam posita */
                 i32  index;      /* formae inter omnes speciei */
                 f32  aetas;      /* 0 iuvenis .. 1 vetus */
                 f32  apertura;   /* 0 silvae .. 1 campi */
                 b32  ventosa;    /* FALSUM datur; VERUM: a vento
                                   * figurata, omnes in partem unam */
} ArboretumForma;

/* Redde: radius trunci ad pedem (corpus in tabula gressus); 0: corpus
 * plantam transit */
nomen f32 (*ArboretumAptare) (
    ArboretumForma* forma);

/* SPECIES una: terra quid de ea sciat, et quomodo formae gignantur.
 * Tabula ludi viva maneat quamdiu Arboretum et regio vivunt */
nomen structura {
       TerrenumSpecies terra;
    constans Genitor* (*genitor)(vacuum);    /* genitor_acer */
    /* aetates * gradus formae, summum
     * TERRENUM_TESSERAE_ARBORES_MAXIMAE. Gradus aperturae: I (aetas
     * sola) aut plures, ab arbore silvae ad arborem campi */
                   i32 aetates;
                   i32 gradus;
    /* semen formae k: k * semen_passus + semen */
                   i32 semen_passus;
                   i32 semen;
    /* radius trunci iuvenis et veteris, si 'aptare' NIHIL est */
                   f32 truncus[II];
    /* NIHIL: parametra "aetas" et "apertura" ponuntur */
       ArboretumAptare aptare;
} ArboretumSpecies;

/* campi lecti a vocante, scripti a bibliotheca sola */
nomen structura {
    constans ArboretumSpecies* species;
                          i32  specierum;
         TerrenumArborisForma  formae[ARBORETUM_TEMPORA]
                             [TERRENUM_ARBORES_MAXIMAE]
                             [TERRENUM_TESSERAE_ARBORES_MAXIMAE];
                    i32 numeri[ARBORETUM_TEMPORA]
                             [TERRENUM_ARBORES_MAXIMAE];
        constans Statua* saxa[ARBORETUM_SAXA];
                    i32  saxorum;
} Arboretum;

/* species omnes tabulae regioni addere, ordine suo, ut numeri
 * specierum in regione et in arboreto congruant: regio species alias
 * nondum habeat. Redde: FALSUM si aliqua recusata est
 * (terrenum_speciem_addere) */
b32
arboretum_regioni_dare (
    constans ArboretumSpecies* species,
                          i32  numerus,
                TerrenumRegio* regio);

/* tabula NIHIL aut vacua: saxa sola. Species ultra
 * TERRENUM_ARBORES_MAXIMAE omittuntur */
vacuum
arboretum_initiare (
                    Arboretum* a,
    constans ArboretumSpecies* species,
                          i32  numerus);

/* formas speciei @genus (numerus eius in tabula) in @tempus anni
 * gignere. Redde: numerus earum; 0 si genus ignotum est aut nulla
 * nata, aut si forma una deest et gradus plures sunt */
i32
arboretum_genus_gignere (
    Arboretum* a,
      Piscina* piscina,
          i32  genus,
          i32  tempus);

/* formas saxorum gignere, semine et parametris variatas. Redde:
 * numerus earum */
i32
arboretum_saxa_gignere (
    Arboretum* a,
      Piscina* piscina);

/* formas @temporis tesseris dare (genus sine formis ut antea manet) */
vacuum
arboretum_tesseris_dare (
    constans Arboretum* a,
                   i32  tempus,
      TerrenumTesserae* tesserae);

/* tabulam arborum longinquarum ex formis veris facere: mensurae ex
 * formis AESTATIS (ne tesserae longinquae cum tempore anni
 * restruantur), color ex forma vetere @temporis. Species 'nuda_hieme'
 * hieme non pingitur: rami tenues procul vix apparent. Species sine
 * 'procul' numquam pingitur */
vacuum
arboretum_longinquas_legere (
           constans Arboretum* a,
                          i32  tempus,
    TerrenumArboresLonginquae* tabula);

#endif /* ARBORETUM_H */
