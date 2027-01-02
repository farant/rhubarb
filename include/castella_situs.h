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
#include "opifices.h"
#include "castella_herbae.h"
#include "muri_materia.h"
#include "muri_statua.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "piscina.h"
#include "terrenum.h"

#define CASTELLA_SITUS_CELLA   512.0f
/* centrum situs non propius margini cellae */
#define CASTELLA_SITUS_ORA     130.0f
/* quantum forma humi ultra murum extremum teneatur, et margo per
 * quem in terram nudam redit */
#define CASTELLA_SITUS_ULTRA   12.0f
#define CASTELLA_SITUS_MARGO   40.0f
/* loci indicis: cellae prope duo puncta et dimissae; index
 * longinquus (fenestra maxima) sexies sex cellas tenet */
#define CASTELLA_SITUS_LOCI    LXIV
/* fenestra indicis maxima (index longinquus: longinqua-spec gradus
 * IV) */
#define CASTELLA_SITUS_FENESTRA_MAXIMA  1280.0f

nomen structura {
    f32 pars;          /* 0 .. 1: quota pars cellarum temptetur */
    f32 limen;         /* discrepantia maxima accepta */
    s32 aetas_minima;  /* 0 .. MURI_AETATES */
    s32 aetas_maxima;
    f32 fenestra;      /* index: cellae intra tot unitates a puncto
                        * (index propinquus: minus quam dimidia
                        * cella, ne formae regionis plures quam
                        * TERRENUM_FORMAE_MAXIMAE fiant; non ultra
                        * CASTELLA_SITUS_FENESTRA_MAXIMA) */
    s32 novae_maximae; /* index: cellae novae plurimae per vocatum
                        * curare (0: omnes statim). Ceterae in
                        * vocatibus sequentibus onerantur
                        * (castella_situs_index_absentes) */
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
/* quid statuae murorum gerant (castella_terra.h) */
nomen structura {
                 MuriColores  colores;   /* lapidis */
                         s32  rudera;    /* 0 .. C */
        constans MuriMateria* texturae;  /* aut NIHIL; vivant dum
                                          * statuae */
    /* VERUM: FORMA LONGINQUA sola (castella_terra.h): statua una
     * (numerus I, muri I), sine superficie ambulanda, sine plantis
     * et betulis */
                         b32 longinqua;
} CastellaSitusStatuaePraecepta;

/* STATUAE situs unius: pro quoque muro pictura et superficies
 * ambulanda (utraque NIHIL esse potest: murus totus lapsus), positura
 * et sphaerae picturae paratae, locatio communis (statua -> mundus).
 * Post muros, si ullae sunt, HERBAE summorum fractorum,
 * SCANDENTES et DUMI acervorum (castella_herbae.h): picturae solae, sine superficie
 * ambulanda; 'muri' numerus murorum est, 'numerus' plantas
 * includit, 'genera' dicit quid quaeque statua sit. Colores
 * plantarum per tempus anni vocans ponit (castella_herbae_tempus). */
#define CASTELLA_SITUS_STATUAE_MAXIMAE (CASTELLA_OPERA_MAXIMA + III)
#define CASTELLA_SITUS_GENUS_MURUS       ZEPHYRUM
#define CASTELLA_SITUS_GENUS_HERBAE      I
#define CASTELLA_SITUS_GENUS_SCANDENTES  II
#define CASTELLA_SITUS_GENUS_DUMI        III

nomen structura {
                    s32  numerus;
                    s32  muri;
                 Statua* picturae[CASTELLA_SITUS_STATUAE_MAXIMAE];
                 Statua* gressus[CASTELLA_SITUS_STATUAE_MAXIMAE];
     StereometriaMatrix* matrices[CASTELLA_SITUS_STATUAE_MAXIMAE];
          StatuaSphaera* sphaerae[CASTELLA_SITUS_STATUAE_MAXIMAE];
                    s32  genera[CASTELLA_SITUS_STATUAE_MAXIMAE];
    /* loca betularum in muris et acervis (castella_herbae_arbores),
     * in spatio castelli: vocans formas arborum ibi ponit */
    CastellaHerbaeArbor arbores[CASTELLA_HERBAE_ARBORES_MAXIMAE];
                    s32 arborum_numerus;
     StereometriaMatrix locatio;
} CastellaSitusStatuae;

nomen structura {
         CastellaSitus  situs;
    constans Castellum* castellum;
         TerrenumForma  forma;
    /* statuae murorum, aut NIHIL (nondum structae, aut index sine
     * statuis) */
    constans CastellaSitusStatuae* statuae;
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

/*
 * castella_situs_statuas_struere - muros situs ad aetatem eius ruere
 * et statuas facere. PURA situs et praeceptorum (castellum ex genere
 * et semine DENUO struitur: nihil cum indice communicat); in filo
 * operarii vocari licet.
 *
 * Redde: NIHIL si argumentum pravum aut memoria deficit
 */
CastellaSitusStatuae*
castella_situs_statuas_struere (
                                    Piscina* piscina,
                     constans CastellaSitus* situs,
     constans CastellaSitusStatuaePraecepta* praecepta);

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

/* cellae fenestrae quae in vocatu curare proximo oneratae non sunt
 * (novae_maximae, aut loci deficiunt) */
s32
castella_situs_index_absentes (
    constans CastellaSitusIndex* index);

/* formae positae situum praesentium OMNIUM (index longinquus: plures
 * quam regio capit; terrenum_longinqua_formas_ponere).
 * Redde: numerus scriptarum (non plus quam capacitas) */
s32
castella_situs_index_formas_omnes (
    constans CastellaSitusIndex* index,
                  TerrenumForma* formae,
                            s32  capacitas);

/* formas positas situum praesentium in regionem scribere (formae
 * priores regionis tolluntur, perpetuae manent). Redde: numerus formarum */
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

/*
 * STATUAE IN INDICE (castella-spec C17: opus unum per situm).
 *
 * castella_situs_index_statuas_parare: ab hoc vocatu quaeque cella
 * nova cum situ OPUS mittit (opifices.h) quod statuas eius struit;
 * castella_situs_index_metere finita recipit et in locum ponit
 * (CastellaSitusLocus.statuae).
 *
 * @operarii: ut opifices_creare (0: opus in filo vocantis, statim)
 * @piscina:  ordo operariorum in ea vivit
 * Semel vocetur, ante primum curare. Redde: FALSUM si argumentum
 * pravum, iam paratum aut ordo creari non potest
 */
b32
castella_situs_index_statuas_parare (
                        CastellaSitusIndex* index,
    constans CastellaSitusStatuaePraecepta* praecepta,
                                       s32  operarii,
                                   Piscina* piscina);

/* opera finita recipere (et quae mitti non potuerunt denuo mittere).
 * Redde: VERUM si situs PRAESENS statuas novas accepit */
b32
castella_situs_index_metere (
    CastellaSitusIndex* index);

/* DORMIRE donec statuae situum praesentium adsint quorum centrum
 * minus quam @spatium + radius formae a puncto abest (utroque axe):
 * hospes id vocat antequam tesseras prope situm struat, ut muri in
 * tabula gressus sint. Redde: ut metere */
b32
castella_situs_index_exspectare (
    CastellaSitusIndex* index,
                   f32  x,
                   f32  z,
                   f32  spatium);

/* situs (praesentes aut dimissi) quorum opus adhuc pendet */
s32
castella_situs_index_pendentia (
    constans CastellaSitusIndex* index);

/* ante quam statua picta situs deletur (purgare, destruere) vocatur:
 * hospes res eius in machina graphica solvat. NIHIL: nemo audit */
nomen vacuum (*CastellaSitusDimissio) (
             vacuum* contextus,
    constans Statua* statua);

vacuum
castella_situs_index_dimissionem_ponere (
       CastellaSitusIndex* index,
    CastellaSitusDimissio  dimissio,
                   vacuum* contextus);

/* opera statuarum in commentario (commentarius.h) notare; @titulus
 * lineas operariorum nominat. Post castella_situs_index_statuas_parare */
vacuum
castella_situs_index_commentarium_ponere (
     CastellaSitusIndex* index,
           Commentarius* commentarius,
     constans character* titulus);

/* ordo operum indicis, ut messes eius notentur (memoriale.h). NIHIL
 * sine statuis */
Opifices*
castella_situs_index_opifices (
    constans CastellaSitusIndex* index);

#endif /* CASTELLA_SITUS_H */
