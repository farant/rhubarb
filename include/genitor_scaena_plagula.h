/*
 * genitor_scaena_plagula.h - scaena probationis ex plagula STML
 * (praescriptum mundi probationis: quid ubi stet)
 *
 *   <mundus titulus="birch grove" latus="64" tumuli="1.6" semen="1"
 *           tempus="1">
 *     <vacuum x="0" z="7" radius="4"/>
 *     <res genitor="betula" x="0" z="0" obstaculum="0.35"/>
 *     <sparsio genitor="betula" numerus="28" formae="16" x="0"
 *              z="-14" radius="17" spatium="4.5" semen="7"
 *              obstaculum="0.35" forma="1">
 *       <par titulus="altitudo" valor="12" dispersio="2"/>
 *     </sparsio>
 *   </mundus>
 *
 * <res>: res una in loco dato. <sparsio>: res multae in disco sparsae.
 * 'forma' semini petitionis additur (formae regulae diversae sint).
 * 'electum' (clavis: genitor_electa.h) OMNIA parametra ex
 * configuratione electa figit, et semen: <res> rem illam ipsam
 * dat, <sparsio> populum
 * cum dispersionibus electi. <par> post electum singula superscribit.
 * <par> valorem (et, in sparsione, dispersionem) parametri FIGIT;
 * parametra non fixa ex tabella veniunt
 * (genitor_scaena_plagula_applicare): sic tabella mundum lectum quoque
 * regit, et plagula silvam hiemalem aut ordinem arborum altarum tenere
 * potest.
 *
 * Omnia attributa praeter 'titulus' et 'genitor' numeri sunt; absentia
 * valores ordinarios habent (ut genitor_scaena_descriptio_ordinaria).
 * Attributum ignotum, genitor ignotus, parametrum ignotum, numerus
 * extra fines: plagula recusatur et causa Anglice nominatur.
 */

#ifndef GENITOR_SCAENA_PLAGULA_H
#define GENITOR_SCAENA_PLAGULA_H

/* <aedilis corpus="lib/genitor_scaena_plagula.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "genitor.h"
#include "genitor_scaena.h"
#include "genitor_electum.h"

#define GENITOR_SCAENA_PLAGULA_TITULUS  LXIV
#define GENITOR_SCAENA_PLAGULA_CAUSA    CC

nomen structura {
                  character titulus[GENITOR_SCAENA_PLAGULA_TITULUS];
    GenitorScaenaDescriptio descriptio;
    /* parametrum regulae in plagula fixum (valor et dispersio) */
                        b32 fixa[GENITOR_SCAENA_REGULAE_MAXIMAE]
        [GENITOR_PARAMETRA_MAXIMA];
    /* 'forma' regulae */
                        i32 formae_semen[
        GENITOR_SCAENA_REGULAE_MAXIMAE];
    /* regula electum nominat: semen eius tabella non mutat */
                        b32 semen_fixum[
        GENITOR_SCAENA_REGULAE_MAXIMAE];
                  character causa[GENITOR_SCAENA_PLAGULA_CAUSA];
} GenitorScaenaPlagula;

/* electum clavis datae genitoris dati quaerere (genitor_electa.h:
 * genitor_electa_quaerere). FALSUM: ignotum aut illegibile */
nomen b32 (*GenitorElectumQuaesitor) (
                vacuum* ctx,
    constans Genitores* genitores,
      constans Genitor* g,
    constans character* clavis,
        GenitorElectum* e);

/*
 * genitor_scaena_plagula_legere - plagulam legere
 *
 * @genitores: genitores quos plagula nominare potest
 * @piscina: pro arbore STML (plagula lecta nihil in ea tenet)
 * @quaesitor, @ctx: unde electa veniant; NIHIL: plagula quae electum
 *     nominat recusatur
 *
 * Redde: FALSUM si recusata (causa plena; descriptio non adhibenda)
 */
b32
genitor_scaena_plagula_legere (
         constans Genitores* genitores,
                     chorda  textus,
                    Piscina* piscina,
    GenitorElectumQuaesitor  quaesitor,
                     vacuum* ctx,
       GenitorScaenaPlagula* plagula);

/*
 * genitor_scaena_plagula_applicare - descriptionem ex plagula et statu
 * tabellae componere
 *
 * Regulae genitoris @g: parametra non fixa valorem petitionis
 * sumunt, et in sparsionibus dispersionem datam; semen petitionis
 * regulae = semen petitionis datae + 'forma'. Regulae aliorum
 * genitorum ut in plagula manent. Tempus anni: petitionis datae.
 * @petitio NIHIL: descriptio plagulae ipsa.
 */
vacuum
genitor_scaena_plagula_applicare (
    constans GenitorScaenaPlagula* plagula,
                 constans Genitor* g,
          constans GenitorPetitio* petitio,
                     constans f32* dispersiones,
          GenitorScaenaDescriptio* descriptio);

/*
 * genitor_scaena_plagula_fixa - quae parametra genitoris @g tabella
 * mutare NON potest, quia omnis regula eius ea figit
 *
 * @fixa: GENITOR_PARAMETRA_MAXIMA loci, omnes scribuntur. Plagula
 *        NIHIL aut sine regulis genitoris: omnia FALSUM
 */
vacuum
genitor_scaena_plagula_fixa (
    constans GenitorScaenaPlagula* plagula,
                 constans Genitor* g,
                              b32* fixa);

#endif /* GENITOR_SCAENA_PLAGULA_H */
