/* ludus_exemplaria.h - EXEMPLARIA SERVATI: copiae iuxta servatum, et
 * reditus ex iis cum servatum laesum est
 *
 * EXEMPLAR fit antequam ludus in servatum probatum quicquam scribit:
 * "VIA.tuta-N", N tempus scriptionis ultimae in ms. Manent tria
 * novissima et ultimum dierum duorum qui ante sunt: initia crebra
 * statum hesternum non extrudunt. Cetera eiusdem nominis, et ea sola,
 * delentur.
 *
 * REDITUS: novissimum quod TOTUM legitur ex "VIA.tuta-N" et
 * "VIA.ante-N" (quod ante gradum novum seponitur, possessiones.h)
 * quaeritur. "VIA.prior-N" numquam: illud homo ipse removit. Vocans
 * hominem rogat, deinde restituit.
 *
 * INTERITUS in medio reditu: plagula laesa primum "VIA.laesa-DIES-N"
 * transcribitur et octetis confertur, deinde exemplar probatum nomine
 * uno accipit. Quolibet momento plagula laesa integra alicubi est et
 * exemplar manet; rogatio iterum fit.
 *
 * USUS:
 *   ludus_exemplar_condere(via, &forma);
 *   s = ludus_servatus_aperire(via, ...);
 *   si (notitia.status == LUDUS_SERVATUS_LAESUS
 *       && ludus_exemplar_quaerere(via, &forma, piscina, &e)
 *           == LUDUS_EXEMPLAR_INVENTUM && homo vult)
 *       ludus_exemplar_restituere(via, e.via, &forma, piscina, &laesa);
 */
#ifndef LUDUS_EXEMPLARIA_H
#define LUDUS_EXEMPLARIA_H

/* <aedilis corpus="lib/ludus_exemplaria.c"/> */

#include "chorda.h"
#include "latina.h"
#include "ludus_servatus.h"
#include "piscina.h"

#define LUDUS_EXEMPLARIA_NOVISSIMA  III
#define LUDUS_EXEMPLARIA_DIES       II

nomen enumeratio {
    LUDUS_EXEMPLAR_CONDITUM = ZEPHYRUM,
    LUDUS_EXEMPLAR_IDEM,          /* novissimo par: nihil factum */
    LUDUS_EXEMPLAR_SUPERVACUUM,   /* servatum nullum, numquam scriptum,
                                   * tentum aut non sanum */
    LUDUS_EXEMPLAR_FRACTUM        /* scribi non potuit; servatum
                                   * intactum est */
} LudusExemplarConditio;

/* servatum SANUM transcribere, si opus est; antequam aperitur */
LudusExemplarConditio
ludus_exemplar_condere (
              constans character* via,
     constans LudusServatusForma* forma);

nomen enumeratio {
    LUDUS_EXEMPLAR_NULLUM = ZEPHYRUM,   /* nullum legitur, aut servatum
                                         * laesum non est */
    LUDUS_EXEMPLAR_INVENTUM,
    LUDUS_EXEMPLAR_IMPEDITUM            /* est, sed probari non potest:
                                         * discus plenus */
} LudusExemplarInventio;

nomen structura {
    constans character* via;
                chorda  summa;    /* index.summa */
                   s64  tempus;   /* scriptionis ultimae, ms */
} LudusExemplar;

/* exemplar novissimum quod totum legitur. Nec servatum nec exemplaria
 * mutantur: in copia probatur, quae deletur */
LudusExemplarInventio
ludus_exemplar_quaerere (
              constans character* via,
     constans LudusServatusForma* forma,
                         Piscina* piscina,
                   LudusExemplar* exemplar);

#define LUDUS_EXEMPLAR_TEMPUS_MENSURA  XLVIII

/* "Jan 2, 2027 at 02:34", hora loci, ut ludus hominem roget */
vacuum
ludus_exemplar_tempus_scribere (
          s64  tempus,
    character* textus);

nomen enumeratio {
    LUDUS_RESTITUTUS = ZEPHYRUM,
    LUDUS_RESTITUTIO_VETITA,      /* servatum laesum non est: tentum,
                                   * novius, aut interim sanatum */
    LUDUS_RESTITUTIO_FRACTA       /* exemplar non valet aut discus
                                   * plenus; servatum idem manet */
} LudusRestitutio;

/* @exemplar servatum fit, plagula laesa sub nomine novo manet (@laesa,
 * NIHIL licet). Exemplar ipsum manet */
LudusRestitutio
ludus_exemplar_restituere (
              constans character* via,
              constans character* exemplar,
     constans LudusServatusForma* forma,
                         Piscina* piscina,
                          chorda* laesa);

/* copia @exemplar in "VIA.probandum", ut legi possit sine ullo vestigio
 * iuxta exemplar. Redde viam copiae; NIHIL: scribi non potuit */
constans character*
ludus_exemplar_probandum_facere (
    constans character* via,
    constans character* exemplar,
               Piscina* piscina);

vacuum
ludus_exemplar_probandum_delere (
    constans character* via,
               Piscina* piscina);

#endif /* LUDUS_EXEMPLARIA_H */
