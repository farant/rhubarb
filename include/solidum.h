/*
 * solidum.h - solidum ut campus distantiae in craticula: additur,
 * demitur, atteritur, et semel in reticulum unum vertitur
 *
 * Craticula punctorum (lata x alta x longa, gradu aequali) valorem
 * per punctum tenet: distantiam signatam a superficie, NEGATIVAM
 * intus. Solidum initio vacuum est (omnia SOLIDUM_EXTRA).
 *
 *     solidum_addere    unio cum solido convexo (planis dato)
 *     solidum_demere    solidum convexum auferre; 'profundum'
 *                       positivum sulcum facit: nihil aufertur
 *                       profundius quam tantum sub superficie
 *     solidum_sulcare   rima secundum planum: in ore lata, deorsum
 *                       in nihil coit, latitudine secundum longum
 *                       varia (alibi aperta, alibi clausa)
 *     solidum_atterere  tempestas: anguli maxime, costae minus,
 *                       facies planae nihil recedunt; numquam addit
 *                       (sulci et cava manent). Radius alius ad imum
 *                       craticulae, alius ad summum
 *     solidum_purgare   quod humo non cohaeret (micae et moles in
 *                       aere pendentes) tollitur
 *     solidum_reticulum superficies ut triangula (vertex unus per
 *                       cellam superficiei, 'surface nets'):
 *                       reticulum UNUM, clausum ubi solidum margines
 *                       craticulae non tangit
 *
 * Distantia solidi convexi maximum distantiarum a planis est: intus
 * exacta, extra prope angulos minor vera. Post attritionem valores
 * prope superficiem soli fidem habent. Duo solida quae facie
 * communi se tangunt ibi valorem 0 relinquunt (rima): quae unum
 * corpus esse debent se invicem SUPERENT.
 *
 * Axis y sursum. Valor puncti (i, j, k): valores[(k * alta + j)
 * * lata + i]; locus eius origo + (i, j, k) * gradus.
 */

#ifndef SOLIDUM_H
#define SOLIDUM_H

/* <aedilis corpus="lib/solidum.c"/> */

#include "latina.h"
#include "piscina.h"
#include "polyhedrum.h"
#include "fixus.h"

#define SOLIDUM_EXTRA           1000000.0f
#define SOLIDUM_PUNCTA_MAXIMA   4000000

nomen structura {
               Piscina* piscina;
                   s32  lata;     /* puncta secundum x */
                   s32  alta;     /* secundum y */
                   s32  longa;    /* secundum z */
                   f32  gradus;
    StereometriaVector  origo;
                   f32* valores;
} Solidum;

/*
 * solidum_creare - craticulam vacuam creare
 *
 * Redde: NIHIL si piscina NIHIL, latus infra II, gradus non
 * positivus, aut puncta plura quam SOLIDUM_PUNCTA_MAXIMA
 */
Solidum*
solidum_creare (
               Piscina* piscina,
                   s32  lata,
                   s32  alta,
                   s32  longa,
                   f32  gradus,
    StereometriaVector  origo);

/* exemplar solidi in piscina data (valores transcripti); NIHIL si
 * argumenta NIHIL aut memoria deficit */
Solidum*
solidum_duplicare (
    constans Solidum* s,
             Piscina* piscina);

/* valor puncti; extra craticulam aut NIHIL: SOLIDUM_EXTRA */
f32
solidum_valor (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k);

/* locus puncti (i, j, k) in spatio */
StereometriaVector
solidum_locus (
    constans Solidum* s,
                 s32  i,
                 s32  j,
                 s32  k);

/* valor in loco quolibet (interpolatio trilinearis; extra
 * craticulam ad marginem cogitur). NIHIL: SOLIDUM_EXTRA */
f32
solidum_legere (
      constans Solidum* s,
    StereometriaVector  punctum);

/*
 * solidum_addere - unio cum solido convexo
 *
 * @plana: normales unitariae extra versae; intus n . p <= distantia
 * @radius: positivus: puncta sola intra radium a centro mutantur
 *          (solidum totum intra eum iacere debet); aliter omnia
 *
 * Argumenta prava (NIHIL, numerus 0): nihil fit.
 */
vacuum
solidum_addere (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  centrum,
                          f32  radius);

/*
 * solidum_addere_in_capsa - unio cum solido convexo, in capsa data
 *
 * Idem ac solidum_addere, sed puncta craticulae SOLA quae intra
 * capsam [imum, summum] iacent mutantur (fines inclusi). Vocans
 * capsam dat quae solidum totum ET marginem circa superficiem eius
 * tenet (duo gradus craticulae sufficiunt reticulo): capsa arta
 * multo vilior est quam cubus radii. Capsa minor quam solidum
 * partem eius omittit.
 *
 * Argumenta prava (NIHIL, numerus 0), capsa vacua aut extra
 * craticulam: nihil fit.
 */
vacuum
solidum_addere_in_capsa (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  imum,
           StereometriaVector  summum);

/*
 * solidum_demere - solidum convexum auferre
 *
 * @profundum: positivum: aufertur solum quod minus quam tantum sub
 *             superficie priore iacet (sulcus); aliter totum
 */
vacuum
solidum_demere (
                      Solidum* s,
    constans PolyhedrumPlanum* plana,
                          i32  numerus,
           StereometriaVector  centrum,
                          f32  radius,
                          f32  profundum);

/*
 * solidum_sulcare - rimam secundum planum n . p = locus incidere
 *
 * Latitudo rimae in superficie 'latitudo' est et ad profunditatem
 * 'profundum' in nihil coit. Profunditas a superficie CORPORIS
 * mensuratur: 'corpus' solidum eiusdem craticulae ante rimas
 * (solidum_duplicare), aut NIHIL = s ipsum (tum rima altera a
 * pariete prioris mensurat et secundum eam serpit). Variatio (0 .. 1)
 * latitudinem secundum longum per strepitum lenem (periodo data)
 * inter (1 - variatio) et (1 + variatio) partes ducit: variatione
 * plena rima alibi clausa est. Ubi dimidia latitudo infra tertiam
 * partem cellae cadit rima desinit.
 *
 * s NIHIL, latitudo aut profundum aut periodus non positiva, corpus
 * alterius mensurae: nihil fit.
 */
vacuum
solidum_sulcare (
               Solidum* s,
      constans Solidum* corpus,
    StereometriaVector  normalis,
                   f32  locus,
                   f32  latitudo,
                   f32  profundum,
                   f32  variatio,
                   f32  periodus,
                   i32  semen);

/*
 * solidum_atterere - tempestas
 *
 * @radius_imus, @radius_summus: latitudo (deviatio) nebulae qua aer
 *     circa quodque punctum quaeritur, ad imum et ad summum
 *     craticulae (inter ea miscentur). Costa recta circiter dimidio
 *     radii secundum utramque faciem recedit, angulus 0.8; facies
 *     plana quae plus quam III radios a costa abest nihil. Ambo
 *     infra gradum dimidium: nihil fit.
 *
 * Redde: FALSUM si s NIHIL aut memoria deficit
 */
b32
solidum_atterere (
    Solidum* s,
        f32  radius_imus,
        f32  radius_summus);

/*
 * solidum_purgare - partes quae humo non cohaerent tollere
 *
 * Puncta interiora servantur quae per vicina interiora (sex
 * directiones) ad punctum interius cuius y <= altitudo perveniunt;
 * cetera extra fiunt.
 *
 * Redde: numerus punctorum sublatorum; -I si s NIHIL aut memoria
 * deficit
 */
s32
solidum_purgare (
    Solidum* s,
        f32  altitudo);

/* solidum_purgare_ad_planum - ut solidum_purgare, humo plano quolibet
 * data: semina sunt puncta interiora ubi normalis . p <= distantia
 * (solidum cuius axes in mundo inclinati sunt) */
s32
solidum_purgare_ad_planum (
               Solidum* s,
    StereometriaVector  normalis,
                   f32  distantia);

/* maximum n . p super puncta interiora (fulcrum solidi in
 * directione data); solidum vacuum aut NIHIL: FALSUM */
b32
solidum_fulcrum (
      constans Solidum* s,
    StereometriaVector  directio,
                   f32* fulcrum);

/*
 * solidum_reticulum - superficiem in triangula vertere
 *
 * @anguli: tres anguli per triangulum, ordine quo normalis
 *          (b - a) x (c - a) EXTRA spectat; in piscina data
 * @triangula: numerus
 *
 * Redde: FALSUM si argumenta NIHIL aut memoria deficit. Solidum
 * vacuum: VERUM cum triangulis 0.
 */
b32
solidum_reticulum (
       constans Solidum*  s,
                Piscina*  piscina,
     StereometriaVector** anguli,
                    i32*  triangula);

/*
 * solidum_reticulum_acutum - ut solidum_reticulum, sed vertex
 * cuiusque cellae in ACIE solidi ponitur ubi una est: punctum quod
 * planis superficiei per cellam transeuntibus optime congruit
 * ('dual contouring'), non medium transituum. Costae et anguli
 * duri manent; facies planae et partes rotundae vix mutantur.
 * Topologia eadem (idem numerus triangulorum).
 *
 * @acies: 0 = idem ac solidum_reticulum; I = acies plena; extra
 *         [0, 1] cogitur
 */
b32
solidum_reticulum_acutum (
       constans Solidum*  s,
                Piscina*  piscina,
                    f32   acies,
     StereometriaVector** anguli,
                    i32*  triangula);

#endif /* SOLIDUM_H */
