/*
 * itinerarium.h - ITINERARIUM: ludus a machina luditur ut ab homine,
 * et quaeque statio itineris BENE aut FRACTA dicitur
 *
 * Plagula textus gradus enumerat, unum per lineam. Quoque quadro ludus
 * tempus suum dat et itinerarium dicit quid manus agant: lectionem
 * moderaminis, clavem, imaginem petitam. Ludus ea per vias easdem ac
 * veras ducit. Quid in ludo fiat itinerarium per duas functiones
 * vocantis rogat (valor, locus): nihil de ludo novit.
 *
 * TEMPUS est tempus ludi: cum passu fixo (passus_fixus.h) iter idem
 * semper idem facit.
 *
 * LINEAE ("#": commentarius usque ad finem lineae):
 *   0 1 0 0 0 2           segmentum ut in moderamen_fictum.h: baculus
 *                         sinister, dexter, bullae (hexad.), secundae
 *   statio TITULUS...     statio nova incipit
 *   preme BULLA [SEC]     A B X Y LB RB LT RT view menu L3 R3 sursum
 *                         deorsum sinistra dextra; deinde solvitur
 *   clavis CLAVIS [SEC]   littera, numerus, tabula, effugium, reditus,
 *                         spatium, f1 .. f12; deinde solvitur
 *   ambula META SEC [LONGE]  baculo sinistro ad metam ducit, donec
 *                         propior quam LONGE est (I) aut "scaena"
 *                         mutata est. META: titulus loci aut "X Z"
 *   exspecta V OP N SEC   donec valor V ita est; OP: = ! < >
 *   repete BULLA V OP N SEC  bulla quaque secunda premitur donec V ita
 *                         est; si iam est, numquam
 *   proba V OP N          valor V nunc ita sit
 *   nota V                valorem in effusionem scribit
 *   imago TITULUS         imago quadri petitur
 *   salta META            persona sine itinere ponitur
 *
 * STATIO FRACTA: gradus eius ceteri omittuntur, bullae solvuntur,
 * imago "fracta_N" petitur, iter a statione proxima pergit.
 *
 * USUS:
 *   it = itinerarium_legere(piscina, textus, &linea_prava);
 *   quoque quadro:
 *     itinerarium_gradi(it, &ludus, nunc, &iussum);
 *     iussum.lectio per moderamen; iussum.clavis ut eventus ...
 *   itinerarium_finitum(it); itinerarium_fractae(it)
 */

#ifndef ITINERARIUM_H
#define ITINERARIUM_H

/* <aedilis corpus="lib/itinerarium.c"/> */

#include "latina.h"
#include "chorda.h"
#include "eventus.h"
#include "moderamen.h"
#include "piscina.h"

#define ITINERARII_VALOR   LXIV    /* capacitas valoris textualis */

nomen structura Itinerarium Itinerarium;

/* ubi persona sit et quo baculus eam ducat */
nomen structura {
    f32 x;
    f32 z;
    f32 dextra_x;       /* directio mundi cum baculus dextrorsum it */
    f32 dextra_z;
    f32 sursum_x;       /* item, sursum */
    f32 sursum_z;
} ItinerariumPersona;

/* quae itinerarium de ludo rogat */
nomen structura {
    vacuum* datum;
    /* valor nominatus ut textus (ITINERARII_VALOR litterae cum NUL).
     * "scaena" semper notus sit. FALSUM: ignotus */
    b32 (*valor) (
                    vacuum* datum,
        constans character* titulus,
                 character* valor);
    /* locus nominatus. FALSUM: ignotus aut nunc nullus */
    b32 (*locus) (
                    vacuum* datum,
        constans character* titulus,
                       f32* x,
                       f32* z);
    /* FALSUM: persona nunc non ducitur */
    b32 (*persona) (
                    vacuum* datum,
        ItinerariumPersona* persona);
} ItinerariumLudus;

/* quid hoc quadro faciendum sit */
nomen structura {
        ModeramenLectio lectio;
                    b32 clavis_adest;
                Eventus clavis;
    constans character* imago;       /* titulus sine ".png" aut NIHIL */
                    b32 saltus;
                    f32 saltus_x;
                    f32 saltus_z;
} ItinerariumIussum;

/* @linea_prava: numerus lineae quae legi non potest, 0 nulla.
 * NIHIL: linea prava, nullus gradus, aut memoria deest */
Itinerarium*
itinerarium_legere (
    Piscina* piscina,
     chorda  textus,
        i32* linea_prava);

/* Exitus stationum et valores notatos in stdout scribit. @nunc: ms
 * ludi, crescens */
vacuum
itinerarium_gradi (
                    Itinerarium* it,
      constans ItinerariumLudus* ludus,
                            s64  nunc,
              ItinerariumIussum* iussum);

/* gradus omnes acti, statio ultima iudicata */
b32
itinerarium_finitum (
    constans Itinerarium* it);

/* ludus ante finem clausus est: statio currens fracta fit, ceterae
 * omissae numerantur. Post finem nihil */
vacuum
itinerarium_abrumpere (
           Itinerarium* it,
    constans character* causa);

i32
itinerarium_fractae (
    constans Itinerarium* it);

#endif /* ITINERARIUM_H */
