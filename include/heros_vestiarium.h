/* heros_vestiarium.h - VESTIARIUM: vestis quaevis in corpore quovis
 *
 * Vestis quaeque ad truncum generis sui secta est ("procyon.vestis" ad
 * "procyon.truncus" et "procyon.crura"). Cum animal alterum eam induit,
 * AMBITUS amborum per altitudines metimur (latus, frons, tergum) et
 * vestem tantum laxamus aut stringimus quantum corpora differunt:
 * spatium inter cutem et pannum idem manet. Truncus idem: vestis
 * octetum pro octeto eadem.
 *
 * Res rigidae (sarcina, pera, focale) non trahuntur sed moventur.
 */
#ifndef HEROS_VESTIARIUM_H
#define HEROS_VESTIARIUM_H

/* <aedilis corpus="lib/heros_vestiarium.c"/> */

#include "latina.h"
#include "heros_corpus.h"
#include "statua.h"
#include "stereometria.h"

/* a 0.2 ad 2.6, quaeque 0.1 (unitates fabricae) */
#define HEROS_FASCIAE  XXV

nomen structura {
    f32 latus[HEROS_FASCIAE];      /* maximum |x|; 0: nihil ibi */
    f32 ante[HEROS_FASCIAE];       /* maximum z */
    f32 retro[HEROS_FASCIAE];      /* maximum -z */
} HerosAmbitus;

/* caput: ubi oculi sint, quam latum supra eos */
#define HEROS_FRONTIS_GRADUS  III

nomen structura {
    b32 adest;
    f32 oculi_y;
    f32 oculi_z;                       /* ante extremi */
    f32 frons[HEROS_FRONTIS_GRADUS];   /* radii, oculis +0.15, +0.25,
                                        * +0.35 */
} HerosVultus;

/* deformatoris contextus; @corpus NIHIL: commune */
nomen structura {
            HerosAmbitus  ratio;
    constans HerosCorpus* corpus;
                     f32  vultus_y;      /* pilleus et perspicilla */
                     f32  vultus_z;
                     f32  capitis;       /* pillei latitudo */
} HerosAptatio;

/* @statua: in unitatibus fabricae (scala I), corpore communi. @vestis:
 * truncus et laciniae; aliter truncus et crura */
vacuum
heros_ambitum_metiri (
       HerosAmbitus* a,
    constans Statua* statua,
                b32  vestis);

/* @scissa: corpus ad quod vestis facta est; @nova: quod eam induit */
vacuum
heros_vestem_aptare (
              HerosAptatio* a,
     constans HerosAmbitus* vestis,
     constans HerosAmbitus* scissa,
     constans HerosAmbitus* nova,
      constans HerosCorpus* corpus);

/* idem de capite: @statua caput solum */
vacuum
heros_vultum_metiri (
        HerosVultus* v,
    constans Statua* statua);

/* pilleus et perspicilla ad oculos novos moventur, pilleus laxatur */
vacuum
heros_pilleum_aptare (
             HerosAptatio* a,
     constans HerosVultus* scissus,
     constans HerosVultus* novus,
     constans HerosCorpus* corpus);

/* IncolaDeformator (incola_fabrica.h): @ctx HerosAptatio */
StereometriaVector
heros_aptatio_deformator (
        constans vacuum* ctx,
                    s32  articulus,
     StereometriaVector  punctum);

/* quantum latior vestis ad coxas facta sit */
f32
heros_aptatio_coxarum (
    constans HerosAptatio* a);

/* partes quae aptantur: "vestis", "tunica", "sarcina" ... */
b32
heros_vestis_est (
    constans character* titulus);

/* "pilleus", "perspicilla" */
b32
heros_capitis_est (
    constans character* titulus);

nomen structura {
    b32 adest;       /* laciniae aut stola pinguntur */
    b32 stola;       /* partes quattuor circumquaque */
    b32 clausa;      /* ante sine fissura, aut tota simul mota */
    b32 longa;       /* infra genua descendit */
    b32 bracae;      /* non vestis sed crura duo tubis clausis tegunt;
                      * cetera tum FALSUM */
    f32 latitudo;    /* dimidia, ad summas lacinias; unitates fabricae */
} HerosVestisForma;

/* qualem vestem figura facta ferat, ex ipsis laciniis */
vacuum
heros_vestem_agnoscere (
        HerosVestisForma* v,
         constans Statua* statua,
    constans HerosCorpus* corpus);

#endif /* HEROS_VESTIARIUM_H */
