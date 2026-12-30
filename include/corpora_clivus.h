/*
 * corpora_clivus.h - corpora rigida: solum inaequale ex altitudinibus
 *
 * Reticulum aequum: cuique nodo (columna, ordo) altitudo una. Nodus in
 * (x + columna * latus, z + ordo * latus) stat. Cella quaeque in duo
 * triangula secatur per diagonalem cuius termini altitudine minus
 * differunt (pares: a minimo ad maximum) - eadem regula ac
 * terrenum_faciei_diagonalis. Sub superficie omnia solida sunt.
 *
 * ALTITUDINES ex functione vocantis, quae nodum integris nominat, aut
 * ex tabula (corpora_clivus_tabulae). Fons reticuli finem non habet:
 * tesserae XVI x XVI cellarum ubi corpora sunt implentur et in numero
 * certo locorum manent; quae diu non petita est, loco cedit. Id celer-
 * itatem mutat, numquam bita.
 *
 * CERTITUDO. Ipse modulus: + - * / sqrt solum. Functio vocantis quae
 * sin, cos, exp, pow adhibet IN ALIA MACHINA ALIA BITA dare potest
 * (bibliothecae mathematicae differunt): tum mundi quoque different.
 * Remedium: altitudines semel ad numeros integros redige et numeros
 * serva aut mitte (CorporaClivusTabula.numeri cum scala), vel functio
 * ipsa ad gradum fixum rotundet, ut saltem fere semper conveniant.
 * Eodem nodo eadem altitudo semper reddenda est, quotiens petitur.
 *
 * TACTUS: angulus solidi contra triangulum sub quo aut super quod est;
 * costa et cacumen soli solum si vere eminent. Commissurae in plano
 * aut in valle ergo nihil offendunt.
 *
 * FILUM: tesserae in quaerendo implentur, etiam ex quaestionibus: unus
 * clivus uno filo simul quaeritur (corpora_gradi ipsa hoc curat).
 */

#ifndef CORPORA_CLIVUS_H
#define CORPORA_CLIVUS_H

/* <aedilis corpus="lib/corpora_clivus.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "corpora_solum.h"
#include "piscina.h"
#include "stereometria.h"

#define CORPORA_CLIVI_TESSERA             XVI    /* cellae per latus */
#define CORPORA_CLIVI_TESSERAE_ORDINARIAE CCLVI
/* nodi ultra hoc non petuntur: corpus tam procul nihil tangit */
#define CORPORA_CLIVI_NODUS_MAXIMUS       0x00FFFFFF

nomen f32 (*CorporaClivusAltitudo)(
    vacuum* datum,
       s32  columna,
       s32  ordo);

/* cella inter nodos (columna, ordo) et (columna + I, ordo + I) */
nomen i8 (*CorporaClivusGenus)(
    vacuum* datum,
       s32  columna,
       s32  ordo);

nomen structura {
                     f32  x;           /* nodi (0, 0) */
                     f32  z;
                     f32  latus;       /* cellae, metra */
   CorporaClivusAltitudo  altitudo;
      CorporaClivusGenus  genus;       /* NIHIL: ubique ZEPHYRUM */
                  vacuum* datum;       /* functionum */
} CorporaClivusFons;

/* Ultra tabulae oram solum ad altitudinem orae planum pergit. Tabulae
 * vocantis sunt, et maneant */
nomen structura {
             i32  columnae;            /* nodi, II aut plures */
             i32  ordines;
    constans f32* altitudines;         /* columnae * ordines; aut NIHIL
                                        * et numeri */
    constans s16* numeri;              /* altitudo = imum + n * scala */
             f32  scala;
             f32  imum;
     constans i8* genera;              /* cellarum: (columnae - I) *
                                        * (ordines - I); NIHIL licet */
} CorporaClivusTabula;

nomen structura CorporaClivus CorporaClivus;

/* @tesserae: quot simul maneant (ZEPHYRUM: ordinariae).
 * Redde: NIHIL si argumenta prava aut memoria deficit */
CorporaClivus*
corpora_clivus_creare (
                       Piscina* piscina,
    constans CorporaClivusFons* fons,
                           i32  tesserae);

CorporaClivus*
corpora_clivus_tabulae (
                         Piscina* piscina,
                             f32  x,
                             f32  z,
                             f32  latus,
    constans CorporaClivusTabula* tabula);

/* altitudines mutatae sunt: tesserae iterum implebuntur. Corpora quae
 * ibi quiescunt vocans excitet (corpora_excitare) */
vacuum
corpora_clivus_oblivisci (
    CorporaClivus* clivus);

/* quot tesserae ab initio impletae sint (mensurae) */
i32
corpora_clivus_impletae (
    constans CorporaClivus* clivus);

/*
 * corpora_clivus_summa - summa probatoria soli, ad statum servatum
 *
 * Tabula: omnes altitudines et genera, forma reticuli (semel numerata,
 * donec corpora_clivus_oblivisci). Functio finem non habet: locus et
 * latus reticuli sola; cetera corpora_clivus_summam_augere probat.
 */
i32
corpora_clivus_summa (
    CorporaClivus* clivus);

/* functionis cellam sub (x, z) summae addit: altitudines quattuor et
 * genus. Tabulae nihil addit, quae tota iam numerata est */
i32
corpora_clivus_summam_augere (
    CorporaClivus* clivus,
              i32  summa,
              f32  x,
              f32  z);

/* altitudo superficiei; @normalis: trianguli, NIHIL licet */
f32
corpora_clivus_altitudo (
         CorporaClivus* clivus,
                   f32  x,
                   f32  z,
    StereometriaVector* normalis);

i32
corpora_clivus_genus (
    CorporaClivus* clivus,
              f32  x,
              f32  z);

/* ut corpora_solum_quaerere: omnia puncta CORPORA_SOLI_CLIVUS, quae
 * normalem eandem habent contigua */
b32
corpora_clivus_quaerere (
               CorporaClivus* clivus,
       constans CorporaForma* forma,
       constans CorporaSitus* situs,
   constans CorporaSoliMotus* motus,
                         f32  margo,
           CorporaSoliTactus* tactus);

/* capsa superficiem fortasse attingit? (cito; numquam falso negat) */
b32
corpora_clivus_attingit (
            CorporaClivus* clivus,
    constans CorporaCapsa* capsa);

/*
 * corpora_clivus_iter - sphaera ab @a per @motum: ubi primum tangat
 *
 * @radius: ZEPHYRUM = linea
 * @pars, @normalis: NIHIL licet; pars motus 0 .. 1
 *
 * Redde: FALSUM si nihil tangit. Centrum sub superficie: tangit iam
 */
b32
corpora_clivus_iter (
         CorporaClivus* clivus,
    StereometriaVector  a,
    StereometriaVector  motus,
                   f32  radius,
                   f32* pars,
    StereometriaVector* normalis);

#endif /* CORPORA_CLIVUS_H */
