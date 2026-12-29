/*
 * corpora_articuli.h - articuli corporum: quae duo corpora coniungunt
 *
 * Articulus duo corpora coniungit, aut corpus unum mundo fixo. Genera:
 *   GLOBUS       punctum commune manet, rotatio libera (lucerna
 *                pendens, catena)
 *   INTERVALLUM  duo puncta semper aeque distant: virga sine pondere
 *   FERRUMEN     corpora ut unum manent
 *   CARDO        circa axem unum libere vertitur (porta, rota)
 *   SULCUS       secundum axem unum libere labitur, non vertitur
 *                (porta cadens)
 *
 * LOCI ET AXES in mundo dantur, ut corpora NUNC stant: ita manent.
 * In SULCO latus quod non est MOBILE semper a fit.
 *
 * RUPTURA: articulus cuius vis aut momentum per gradum finem datum
 * excedit rumpitur et abit; corpora_rupturae id nuntiat. Vis est
 * impulsus totius gradus per tempus gradus: ictus brevis ergo per
 * gradum totum dispergitur.
 *
 * COLLISIO: vocans eligit utrum duo corpora coniuncta se tangere
 * possint. Per articulum mundi cum solo semper se tangunt.
 *
 * QUIES: corpora coniuncta eiusdem insulae sunt; una dormiunt, una
 * excitantur. Corpore sublato articuli eius sine nuntio abeunt.
 *
 * CERTITUDO, SERVATIO: ut corpora.h. Articuli et impulsus eorum in
 * statu servato et in digesto sunt. Mundus sine articulis idem
 * digestum dat ac si haec non essent.
 *
 * FINES: rationem molis usque ad quam articulus tenet vide in
 * lib/corpora.worklog.md. Fines anguli aut viae, elastra, impulsores
 * nondum adsunt.
 *
 * USUS:
 *   corpora_articulos_parare(mundus, piscina, LXIV);
 *   mores        = corpora_articulus_ordinarius(
 *                      CORPORA_ARTICULUS_CARDO);
 *   mores.b      = porta;      (a nullum: mundus fixus)
 *   mores.locus  = cardinis;
 *   mores.axis   = sursum;
 *   articulus    = corpora_articulum_addere(mundus, &mores);
 */

#ifndef CORPORA_ARTICULI_H
#define CORPORA_ARTICULI_H

/* <aedilis corpus="lib/corpora.c"/> */

#include "latina.h"
#include "corpora.h"
#include "piscina.h"
#include "stereometria.h"

nomen enumeratio {
    CORPORA_ARTICULUS_GLOBUS = ZEPHYRUM,
    CORPORA_ARTICULUS_INTERVALLUM,
    CORPORA_ARTICULUS_FERRUMEN,
    CORPORA_ARTICULUS_CARDO,
    CORPORA_ARTICULUS_SULCUS
} CorporaArticulusGenus;

#define CORPORA_ARTICULI_GENERA  V

/* omnia ZEPHYRUM: manubrium nullum */
nomen structura {
    i32 index;
    i32 generatio;
} CorporaArticulusManubrium;

nomen structura {
    CorporaArticulusGenus genus;
         CorporaManubrium a;          /* nullum: mundus fixus */
         CorporaManubrium b;
       StereometriaVector locus;      /* in mundo; INTERVALLUM: in a */
       StereometriaVector locus_b;    /* INTERVALLUM solum: in b */
       StereometriaVector axis;       /* CARDO, SULCUS; longitudo
                                         quaelibet non nulla */
                      f32 longitudo;  /* INTERVALLUM; 0: ut nunc est */
                      b32 collidunt;  /* corpora se tangere possunt */
                      f32 vis_maxima;         /* newtonia; 0: numquam
                                                 rumpitur */
                      f32 momentum_maximum;   /* N m; 0: numquam */
} CorporaArticulusMores;

/* articulus nunc, vires gradus ultimi */
nomen structura {
    CorporaArticulusGenus genus;
         CorporaManubrium a;
         CorporaManubrium b;
       StereometriaVector locus_a;    /* in mundo; pares nisi
                                         INTERVALLUM aut SULCUS */
       StereometriaVector locus_b;
       StereometriaVector axis;       /* in a, in mundo */
                      f32 vis;
                      f32 momentum;
} CorporaArticulusStatus;

nomen structura {
                          i32 gradus;       /* numeri.gradus */
    CorporaArticulusManubrium articulus;    /* iam vetus */
             CorporaManubrium a;
             CorporaManubrium b;
           StereometriaVector locus;
                          f32 vis;          /* qua ruptus est */
                          f32 momentum;
} CorporaRuptura;

nomen structura {
    i32 capacitas;
    i32 articuli;    /* vivi */
    i32 recusati;    /* capacitas defuit: ab initio */
    i32 rupti;       /* ab initio */
} CorporaArticulorumNumeri;


/*
 * corpora_articulos_parare - mundo locum articulis dare
 *
 * Semel, post corpora_creare: capacitas deinde certa est. Magnitudo
 * status servati hic mutatur.
 *
 * Redde: FALSUM si iam datus est, argumenta prava, memoria deficit
 */
b32
corpora_articulos_parare (
    CorporaMundus* mundus,
          Piscina* piscina,
              i32  capacitas);

/* numquam rumpitur, corpora coniuncta se non tangunt, axis y */
CorporaArticulusMores
corpora_articulus_ordinarius (
    CorporaArticulusGenus genus);

/*
 * corpora_articulum_addere
 *
 * Corpora excitantur.
 *
 * Redde: manubrium nullum si plenum est (numeratur), si argumenta
 * prava sunt, si neutrum corpus MOBILE est aut idem bis datur
 */
CorporaArticulusManubrium
corpora_articulum_addere (
                     CorporaMundus* mundus,
    constans CorporaArticulusMores* mores);

/* FALSUM si manubrium vetus. Corpora excitantur */
b32
corpora_articulum_tollere (
                CorporaMundus* mundus,
    CorporaArticulusManubrium  articulus);

/* FALSUM si manubrium vetus */
b32
corpora_articulum_legere (
       constans CorporaMundus* mundus,
    CorporaArticulusManubrium  articulus,
       CorporaArticulusStatus* status);

/* rupturae gradus ultimi, ordine certo: ante gradum proximum legendae */
constans CorporaRuptura*
corpora_rupturae (
    constans CorporaMundus* mundus,
                       i32* numerus);

vacuum
corpora_articulorum_numeri (
        constans CorporaMundus* mundus,
      CorporaArticulorumNumeri* numeri);

#endif /* CORPORA_ARTICULI_H */
