/* possessiones.h - POSSESSIONES: quidquid lusor secum fert, in omni
 * parte ludi idem
 *
 * Mundus ambulatoris possessor est; hypogeum ad introitum exemplar
 * accipit et ad exitum reddit. Structura plana sine indicibus:
 * assignatione transcribitur.
 *
 * SERVATUR in plagula sua (ludus_servatus.h): campus quisque valor
 * tabulae propriae est, ergo campus postea additus plagulas veteres
 * non frangit. Plagula laesa aut ab alio ludo tenta non tangitur:
 * NIHIL redditur et ludus sine servando currit. Plagula sana,
 * antequam aperitur, transcribitur (ludus_exemplaria.h).
 *
 * PARS NOVA: membrum in Possessiones, valor in
 * VALORES, linea in _legere et in possessiones_servare; deinde
 * POSSESSIONES_GRADUS augetur. Valor qui iam est formam NON mutat: pars
 * nova valorem suum habet, quem aedificatio vetus nescit nec tangit.
 *
 * USUS:
 *   s = possessiones_aperire(via, piscina, &p, &status);
 *   cum quid mutatum sit: possessiones_servare(s, &p, tempus);
 *   possessiones_claudere(s);
 */
#ifndef POSSESSIONES_H
#define POSSESSIONES_H

/* <aedilis corpus="lib/possessiones.c"/> */

#include "artes.h"
#include "charta_notitia.h"
#include "circuli_nota.h"
#include "eruditio.h"
#include "latina.h"
#include "ludus_exemplaria.h"
#include "ludus_servatus.h"
#include "peculium.h"
#include "piscina.h"
#include "stelae_notae.h"

#define POSSESSIONES_PERSONA_MENSURA  XLVIII  /* cum fine */
#define POSSESSIONES_TITULUS_MENSURA  XXXII

/* additamenta quae aedificatio haec novit. Plagula gradus minoris,
 * antequam aperiatur, iuxta se transcribitur: "VIA.ante-N"; quod si
 * fieri non potuit, possessiones_aperire NIHIL reddit.
 * I: arcus (possessiones.arcus); II: persona et titulus; III: ictus
 * (ramo solo, ante iunctionem); IV: locus; V: ictus
 * (possessiones.ictus) iuncti: plagula IV sine ictu esse potest; VI:
 * tempus; VII: eruditio; VIII: lapides scripti mundi
 * (possessiones.stelae); IX: locus in insula nova
 * (possessiones.locus_insulae); X: quid in charta notum sit
 * (possessiones.charta, possessiones.charta_insulae); XI: optima in
 * circulis undae (possessiones.circuli); XII: experientia in gradum
 * proximum (possessiones.experientia; gradus ipse in
 * possessiones.artes est); XIII: ornatus personae
 * (possessiones.ornatus) */
#define POSSESSIONES_GRADUS  XIII

/* ubi lusor in mundo ultimum stetit. Centesimae et gradus integri: idem
 * locus eandem lineam dat */
nomen structura {
    s32 notus;       /* ZEPHYRUM: nullus, cetera nihil valent */
    s32 terrenum;    /* semen mundi */
    s32 orbis;       /* latus insulae (stelae_orbis_clavis) */
    s32 x;           /* centesimae */
    s32 z;
    s32 gyrus;       /* oculi, gradus 0..359 */
    s32 oppidum;     /* I: oppidum iam stabat cum locus notatus est;
                      * ZEPHYRUM: servatum prius, aut extra oppidum */
} PossessionesLocus;

#define POSSESSIONES_DIEI_MINUTAE  1440u
#define POSSESSIONES_DIES_MAXIMI   1000000u

/* quota hora et quod tempus anni personae sit */
nomen structura {
    s32 notus;       /* ZEPHYRUM: nullum, cetera nihil valent */
    s32 minuta;      /* diei, 0 .. 1439 */
    s32 anni;        /* 0 ver .. III hiems */
    s32 dies;        /* in tempore anni praesenti acti */
} PossessionesTempus;

/* textus post finem zephyris impletur (possessiones_nominare):
 * structurae octetis conferuntur */
nomen structura {
    Peculium peculium;
       Artes artes;
   character persona[POSSESSIONES_PERSONA_MENSURA];  /* figura lusoris
                            * (PersonaLudi.titulus); vacua: servatum
                            * vetus, nondum electa */
   character titulus[POSSESSIONES_TITULUS_MENSURA];  /* nomen lusoris;
                            * vacuum licet */
    PossessionesLocus locus;
   PossessionesTempus tempus;
             Eruditio eruditio;    /* litterae et verba linguarum */
          StelaeNotae stelae;      /* quae littera in quo lapide */
    PossessionesLocus locus_insulae;   /* in insula nova; locus: in
                            * vetere (ambulator_mundi.h) */
        ChartaMemoria charta;          /* quid in insula vetere notum */
        ChartaMemoria charta_insulae;  /* et in nova */
          CirculiNota circuli;         /* optima in circulis undae */
                  s32 ornatus;         /* I: ornatus personae mutatus
                            * (ornatus_lusoris.h); ZEPHYRUM: ut facta */
} Possessiones;

nomen structura PossessionesServatae PossessionesServatae;   /* opacum */

/* nihil habetur praeter puncta artium prima */
vacuum
possessiones_incipere (
    Possessiones* p);

/* NIHIL: textus ille manet. Textus nimis longus deciditur */
vacuum
possessiones_nominare (
           Possessiones* p,
     constans character* persona,
     constans character* titulus);

nomen structura {
    LudusServatusStatus status;   /* VACUUS: nulla, aut nihil umquam in
                                   * ea scriptum est */
           Possessiones p;        /* solum si BONUS */
                    s64 tempus;   /* scriptionis ultimae, ms */
} PossessionesConspectus;

/* quid in plagula sit, neque eam creans neque tenens. Quae ab alio
 * ludo tenetur OCCUPATA est: contentum nescitur */
vacuum
possessiones_inspicere (
        constans character* via,
    PossessionesConspectus* conspectus);

nomen structura {
     LudusExemplarInventio inventio;
                 character via[LUDUS_SERVATUS_VIA_MAXIMA + LXIV];
    PossessionesConspectus visum;      /* solum si INVENTUM */
} PossessionesExemplar;

/* servatum laesum: exemplar novissimum quod totum legitur
 * (ludus_exemplaria.h). Nihil mutatur */
vacuum
possessiones_exemplar_quaerere (
      constans character* via,
    PossessionesExemplar* exemplar);

/* exemplar quod homo accepit servatum fit; laesum iuxta manet */
LudusRestitutio
possessiones_restituere (
               constans character* via,
    constans PossessionesExemplar* exemplar);

/* plagulam aperire, aut creare, et in @p legere. NIHIL: @p vacuum est
 * et @status causam dicit */
PossessionesServatae*
possessiones_aperire (
    constans character* via,
               Piscina* piscina,
          Possessiones* p,
   LudusServatusStatus* status);

/* exemplar quod ante aperturam factum est (ludus_exemplar_condere):
 * FRACTUM homini in actis dicendum est, ludus tamen pergit. NIHIL
 * tolerat */
LudusExemplarConditio
possessiones_exemplar_conditio (
    constans PossessionesServatae* s);

/* VERUM: linea artium, arcus aut ictuum in plagula laesa est aut
 * versionis novioris.
 * Lusor cum arbore nova ludit; linea ipsa in plagula manet, nec artes
 * hoc cursu servantur. Exemplar plagulae iuxta iacet,
 * "VIA.artes-HEX", semel per lineam quamque; quod si fieri non potuit,
 * possessiones_aperire NIHIL reddit. NIHIL tolerat */
b32
possessiones_artes_ignotae (
    constans PossessionesServatae* s);

nomen enumeratio {
    POSSESSIONES_NIHIL_TRANSFERENDUM = ZEPHYRUM,  /* @nova iam est aut
                                                   * @vetus nulla vel
                                                   * vacua */
    POSSESSIONES_TRANSLATAE,
    POSSESSIONES_TRANSLATIO_FRACTA                /* iterum temptandum;
                                                   * @nova non est aut
                                                   * numquam scripta */
} PossessionesTranslatio;

/* plagula @vetus in @nova, si @nova nondum est; @vetus manet. @nova
 * quae creata est sed numquam scripta (translatio olim omissa) pro nulla
 * habetur: seponitur ("NOVA.prior-N"), non deletur. Sub
 * nomine "NOVA.transitus" perficitur et relegitur, deinde nominatur:
 * @nova semifacta aut vacua numquam relinquitur. @status (NIHIL licet)
 * causam FRACTAE dicit */
PossessionesTranslatio
possessiones_transferre (
    constans character* vetus,
    constans character* nova,
               Piscina* piscina,
                   s64  tempus,
   LudusServatusStatus* status);

/* scribitur solum quod mutatum est; nihil mutatum: statim redit.
 * @s NIHIL: VERUM. FALSUM: servatum prius manet, iterum temptari
 * licet */
b32
possessiones_servare (
     PossessionesServatae* s,
    constans Possessiones* p,
                      s64  tempus);

/* NIHIL tolerat; non servat */
vacuum
possessiones_claudere (
    PossessionesServatae* s);

#endif /* POSSESSIONES_H */
