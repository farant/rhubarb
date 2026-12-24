/*
 * castella_situs.h - ubi castella in terra infinita stent
 *
 * Mundus in CELLAS SITUUM dividitur (CASTELLA_SITUS_CELLA unitatum,
 * castella-spec C15). Cella ex semine regionis et loco suo aut situm
 * unum habet aut nullum; situs TOTUS intra cellam suam iacet (forma
 * humi cum margine).
 *
 * SITUS TERRAE APTATUR: in cella terra NUDA metitur (craticula
 * altitudinum), et pro quoque genere castelli locus et semen
 * quaeruntur quorum forma humi terram MINIME mutat (discrepantia:
 * differentia media inter terram nudam et formam positam, per
 * differentiam mediam formae ipsius a plano divisa: in campo plano I,
 * in colle qui formae par est 0). Collis naturalis ergo anulum aut
 * speculam invitat, ripa lacus castrum litoris; in campo plano nihil
 * satis convenit. Genus optimum vincit, si discrepantia eius sub
 * limine est.
 *
 * castella_situs_quaerere PURA est (eadem regio, eadem cella, idem
 * responsum) et formas positas regionis NEGLEGIT (terra nuda).
 *
 * INDEX situs prope ambulantem tenet: castellum cuiusque structum
 * (consilium et muri, sine ruina) et formam positam eius, quas hospes
 * in regionem suam transcribit (castella_situs_index_formas) et inde
 * in tesseras (terrenum_tesserae_formas_ponere). Numeri fluitantes:
 * situs inter machinas paulum differre potest.
 */

#ifndef CASTELLA_SITUS_H
#define CASTELLA_SITUS_H

/* <aedilis corpus="lib/castella_situs.c"/> */

#include "latina.h"
#include "castella.h"
#include "piscina.h"
#include "terrenum.h"

#define CASTELLA_SITUS_CELLA   512.0f
/* centrum situs non propius margini cellae */
#define CASTELLA_SITUS_ORA     130.0f
/* quantum forma humi ultra murum extremum teneatur, et margo per
 * quem in terram nudam redit */
#define CASTELLA_SITUS_ULTRA   12.0f
#define CASTELLA_SITUS_MARGO   40.0f
/* loci indicis: cellae prope duo puncta (bis IV) et dimissae */
#define CASTELLA_SITUS_LOCI    XVI

nomen structura {
    f32 pars;          /* 0 .. 1: quota pars cellarum temptetur */
    f32 limen;         /* discrepantia maxima accepta */
    s32 aetas_minima;  /* 0 .. MURI_AETATES */
    s32 aetas_maxima;
    f32 fenestra;      /* index: cellae intra tot unitates a puncto
                        * (minus quam dimidia cella) */
} CastellaSitusPraecepta;

nomen structura {
    b32 adest;
    s32 cella_x;
    s32 cella_z;
    f32 x;             /* centrum in mundo */
    f32 z;
    f32 basis;         /* y plani formae in mundo */
    s32 genus;         /* CASTELLA_ANULUS .. CASTELLA_SPECULA */
    i32 semen;         /* castelli */
    s32 aetas;
    f32 discrepantia;  /* quanto minor, tanto aptior terra */
} CastellaSitus;

/* locus indicis: situs cum castello structo et forma posita */
nomen structura {
         CastellaSitus  situs;
    constans Castellum* castellum;
         TerrenumForma  forma;
} CastellaSitusLocus;

nomen structura CastellaSitusIndex CastellaSitusIndex;

/* pars I (terra sola decernit), limen 0.58, aetates VI .. XVI,
 * fenestra CC */
CastellaSitusPraecepta
castella_situs_praecepta_ordinaria (
    vacuum);

/* cella quae punctum tenet */
vacuum
castella_situs_cellam (
    f32  x,
    f32  z,
    s32* cella_x,
    s32* cella_z);

/*
 * castella_situs_quaerere - situs cellae, si quem habet
 *
 * @praecepta: aut NIHIL (ordinaria)
 * @exitus:    semper scribitur (adest FALSUM si nullus)
 *
 * Redde: VERUM si cella situm habet; FALSUM si nullum aut argumentum
 *        NIHIL
 */
b32
castella_situs_quaerere (
             constans TerrenumRegio* regio,
    constans CastellaSitusPraecepta* praecepta,
                                s32  cella_x,
                                s32  cella_z,
                      CastellaSitus* exitus);

/*
 * castella_situs_struere - situs cellae cum castello structo
 * (consilium et muri, sine ruina) et forma posita eius. Castellum in
 * piscina vivit; forma ad id monstrat. Situs cuius forma (radius et
 * margo) cellam suam excederet abicitur.
 *
 * Redde: VERUM si cella situm habet (exitus plenus); aliter FALSUM
 *        et exitus->situs.adest FALSUM
 */
b32
castella_situs_struere (
                            Piscina* piscina,
             constans TerrenumRegio* regio,
    constans CastellaSitusPraecepta* praecepta,
                                s32  cella_x,
                                s32  cella_z,
                 CastellaSitusLocus* exitus);

/* index creare; regio transcribitur (formae eius neglectae). NIHIL si
 * argumentum NIHIL aut memoria deficit */
CastellaSitusIndex*
castella_situs_index_creare (
                            Piscina* piscina,
             constans TerrenumRegio* regio,
    constans CastellaSitusPraecepta* praecepta);

/* castella omnia dimittere (index ipse in piscina sua manet) */
vacuum
castella_situs_index_destruere (
    CastellaSitusIndex* index);

/*
 * castella_situs_index_curare - cellas prope duo puncta parare
 * (ambulans et, si alio spectat, locus alter: idem punctum bis
 * licet). Cellae novae quaeruntur et castella earum struuntur;
 * cellae remotae DIMITTUNTUR sed vivunt donec
 * castella_situs_index_purgare vocetur.
 *
 * Redde: VERUM si copia formarum mutata est (hospes tunc
 *        castella_situs_index_formas vocet)
 */
b32
castella_situs_index_curare (
    CastellaSitusIndex* index,
                   f32  x,
                   f32  z,
                   f32  alter_x,
                   f32  alter_z);

/* formas positas situum praesentium in regionem scribere (formae
 * priores regionis tolluntur). Redde: numerus formarum */
s32
castella_situs_index_formas (
    constans CastellaSitusIndex* index,
                  TerrenumRegio* regio);

/* situs praesentes: numerus, et locus k (NIHIL extra fines) */
s32
castella_situs_index_numerus (
    constans CastellaSitusIndex* index);

constans CastellaSitusLocus*
castella_situs_index_locus (
    constans CastellaSitusIndex* index,
                            s32  k);

/* cellas dimissas delere. Vocetur solum cum nemo formas earum iam
 * tenet (nulla opera pendentia quae regionem priorem transcripserunt).
 * Redde: numerus deletarum */
s32
castella_situs_index_purgare (
    CastellaSitusIndex* index);

#endif /* CASTELLA_SITUS_H */
