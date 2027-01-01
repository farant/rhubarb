/* pernox.h - PERNOX AD FOCUM: "castra ponere vis?", nox, focus, mane
 *
 * Status purus scaenae qua nox transilitur: nec horologium ludi nec
 * servatum nec picturam tangit; dicit quid nunc sit, vocans facit.
 *
 *   ROGAT      quaestio patet; mundus stat
 *   CLAUDITUR  velum cadit super mundum qualis est
 *   SEDET      persona ad focum, hora pernoctis noctu lente currit;
 *              primum velum aperitur, in fine clauditur
 *   MANE       velum tollitur: ortus solis, mundus promotus
 *
 * MUNDUS SEMEL PROMOVETUR: pernox_promovere PERNOX_MANE_FIT semel
 * reddit, sub velo nigro, inter SEDET et MANE. Ludus ante id momentum
 * clausus nihil mutavit; post id totum factum est. Expergiscitur mane
 * PROXIMO: ab hora II eodem mane, a meridie postridie. Dies numeratur
 * (pernoctis_dies) ut si lusor exspectasset: cum hora V transit.
 *
 * USUS:
 *   pernoctem_rogare(&v);
 *   claves: pernoctem_eligere(&v, VERUM);
 *           pernoctem_confirmare(&v, hora) aut pernoctem_negare(&v);
 *           in scaena pernoctem_transilire(&v)
 *   quoque quadro: commutatio (pernox_promovere(&v, ms))
 *       casus PERNOX_SEDERE_INCIPIT: persona et oculus ad focum
 *       casus PERNOX_MANE_FIT:       hora, dies, servatum
 *       casus PERNOX_FINITA:         homo iterum ludit
 */
#ifndef PERNOX_H
#define PERNOX_H

/* <aedilis corpus="lib/pernox.c"/> */

#include "latina.h"

#define PERNOCTIS_MANE  7.0f       /* sol iam lucet, umbrae longae */
#define PERNOCTIS_DIES  5.0f       /* hac hora dies novus numeratur */

nomen enumeratio {
    PERNOX_ABEST = ZEPHYRUM,
    PERNOX_ROGAT,
    PERNOX_CLAUDITUR,
    PERNOX_SEDET,
    PERNOX_MANE
} PernoxStatus;

nomen enumeratio {
    PERNOX_NIHIL = ZEPHYRUM,
    PERNOX_SEDERE_INCIPIT,
    PERNOX_MANE_FIT,
    PERNOX_FINITA
} PernoxEventum;

nomen structura {
     PernoxStatus status;
              b32 ita;            /* responsum nunc electum */
              s64 ms;             /* in hoc statu */
              s64 finis_ms;       /* SEDET: quando finiatur */
              f32 hora_prima;     /* hora mundi cum confirmata est */
              f32 hora;           /* hora picta, dum SEDET */
              f32 velum;          /* 0 apertum .. 1 nigrum */
} Pernox;

/* quaestio patet; responsum primum "ita" */
vacuum
pernoctem_rogare (
    Pernox* v);

vacuum
pernoctem_eligere (
     Pernox* v,
        b32  ita);

/* responsum electum valet; @hora mundi, 0 .. XXIV. Redde: VERUM si
 * castra ponuntur */
b32
pernoctem_confirmare (
     Pernox* v,
        f32  hora);

vacuum
pernoctem_negare (
    Pernox* v);

/* homo exspectare non vult: scaena statim clauditur, nox tamen
 * transit */
vacuum
pernoctem_transilire (
    Pernox* v);

PernoxEventum
pernox_promovere (
     Pernox* v,
        s64  ms);

/* horae ab hora prima ad mane proximum, plus quam 0, summum XXIV */
f32
pernoctis_horae (
    constans Pernox* v);

/* dies interim numerati: I, aut ZEPHYRUM diluculo (inter PERNOCTIS_DIES
 * et PERNOCTIS_MANE), cum dies hic iam numeratus est */
i32
pernoctis_dies (
    constans Pernox* v);

#endif /* PERNOX_H */
