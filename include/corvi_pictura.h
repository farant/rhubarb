/* corvi_pictura.h - CORVI PICTI: corvus parvus ex triangulis in codice
 * factus, positurae eius, et avis gregis (corvi.h) in indicem scaenae
 *
 * Ictus alarum positurae XII sunt, non articuli: omnes corvi eiusdem
 * positurae una pictione fiunt, ergo greges multi parvo constant.
 *
 * AMPLIFICATIO: corvus veri modi e longinquo punctum est. Vocans
 * scalam dat; corvi_scala eam ex distantia oculi computat, ut avis
 * procul in pictura non infra modum quendam minuatur.
 *
 * USUS:
 *   corvi_picturam_struere(&p, piscina);
 *   corvi_picturam_locare(&p, &g.aves[k], scala, index);
 */
#ifndef CORVI_PICTURA_H
#define CORVI_PICTURA_H

/* <aedilis corpus="lib/corvi_pictura.c"/> */

#include "latina.h"
#include "corvi.h"
#include "forma_locanda.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictura.h"

#define CORVI_ICTUS  XII

nomen enumeratio {
    CORVI_LABENS = CORVI_ICTUS,
    CORVI_STANS,
    CORVI_PRONUS,
    CORVI_FORMAE
} CorviForma;

nomen structura {
     FormaLocanda  formae[CORVI_FORMAE];
    StatuaSphaera* sphaerae[CORVI_FORMAE];
} CorviPictura;

/* FALSUM: memoria deest */
b32
corvi_picturam_struere (
    CorviPictura* p,
         Piscina* piscina);

/* positura quam avis nunc habet: index in formas */
i32
corvi_forma (
    constans Corvus* a);

/* I usque ad @prope, inde cum distantia crescens usque ad @summa */
f32
corvi_scala (
    f32 distantia,
    f32 prope,
    f32 summa);

vacuum
corvi_picturam_locare (
    constans CorviPictura* p,
          constans Corvus* a,
                      f32  scala,
            StatuaLocatae* index);

#endif /* CORVI_PICTURA_H */
