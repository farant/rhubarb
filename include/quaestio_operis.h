/* quaestio_operis.h - QUAESTIO LOCI IN FILO OPERARIO: antrum, castra,
 * lapis, nidus cellae unius totus quaeritur dum quadra pinguntur
 *
 * Quaestio (antrum.h, castra.h, stelae.h) status est qui gradu quoque
 * promovetur; exitus e statu primo et regione sola pendet. Hic status
 * et regio transcribuntur, functio quaestionem ad finem ducit, status
 * finitus redditur. Responsum ergo idem est ac per gradus; cum paret
 * tantum differt.
 *
 * Castella regionis ex castella_loca: dum quaestio currit locus eorum
 * tenetur (castella_loca_tenere). Quidquid aliud regio monstrat vocans
 * vivum servat dum quaestio_operis_currit.
 *
 * Vocans statum interim mutavit (cella alia, mores novi): responsum
 * vetus abicitur et quaestio nova mittitur.
 *
 * USUS (quoque quadro, donec VERUM):
 *   si (quaestio_operis_gradui(&q, opifices, loca, _quaerere, &status,
 *       magnitudo(status), regio))  { status finitus est }
 */
#ifndef QUAESTIO_OPERIS_H
#define QUAESTIO_OPERIS_H

/* <aedilis corpus="lib/quaestio_operis.c"/> */

#include "latina.h"
#include "castella_loca.h"
#include "opifices.h"
#include "terrenum.h"

#define QUAESTIONIS_OCTETI  1024

/* statum ad finem ducere. In filo operario: nihil commune scribit */
nomen vacuum (*QuaestioFunctio) (
                    vacuum* status,
    constans TerrenumRegio* regio);

nomen structura {
           Opifices* opifices;
    OpificisTessera  tessera;      /* 0: nulla currit */
       CastellaLoca* loca;         /* quae tenentur, aut NIHIL */
     memoriae_index  octeti;
                 i8  missus[QUAESTIONIS_OCTETI];
} QuaestioOperis;

/*
 * quaestio_operis_gradui - mittere, aut num finita sit videre
 *
 * @status quaestio modo incepta; @octeti ad summum QUAESTIONIS_OCTETI.
 * @loca unde @regio venit, aut NIHIL.
 *
 * Redde: VERUM si @status nunc finitus est (sine filis aut si opus
 *        defecit: statim, in filo vocantis)
 */
b32
quaestio_operis_gradui (
            QuaestioOperis* q,
                  Opifices* opifices,
              CastellaLoca* loca,
           QuaestioFunctio  functio,
                    vacuum* status,
            memoriae_index  octeti,
    constans TerrenumRegio* regio);

/* opus missum nondum messum est: regio eius vivat */
b32
quaestio_operis_currit (
    constans QuaestioOperis* q);

#endif /* QUAESTIO_OPERIS_H */
