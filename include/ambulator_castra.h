/* ambulator_castra.h - CASTRA MERCATORUM IN LUDO AMBULATORIS:
 * tentorium quodque suum, mercator, focus, cista
 *
 * castra.h dicit ubi; genitor_tentorium.h qualia tentoria;
 * mercator_pictura.h quis ibi sedeat. Tentorium cum corporibus omnium
 * rerum operibus tesserarum traditur (ambulator_castella_aliena_ponere,
 * ut portae antrorum); quae moventur quoque quadro in indicem scaenae
 * veniunt.
 *
 * Nihil adhuc venit nec emitur: mercator salutat solum.
 *
 * USUS:
 *   ambulator_castra_incipere(&a, piscina, semen, statua_mercatoris);
 *   ambulator_castra_omnia(&a, &regio, x, z);   ante tesseras primas
 *   quoque quadro:
 *       si (ambulator_castra_curare(&a, &regio, x, z)) opera denuo
 *           danda;
 *       agitur = ambulator_castra_gradui(&a, x, z, secundae);
 *       ambulator_castra_locare(&a, index);
 */
#ifndef AMBULATOR_CASTRA_H
#define AMBULATOR_CASTRA_H

/* <aedilis corpus="lib/ambulator_castra.c"/> */

#include "latina.h"
#include "castra.h"
#include "constitutio.h"
#include "forma_locanda.h"
#include "mercator_pictura.h"
#include "piscina.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_pictura.h"
#include "terrenum.h"

/* tentoria diversa: struuntur cum primum opus est, deinde manent */
#define AMBULATOR_CASTRA_TENTORIA  XX

nomen structura {
              b32  structum;
     FormaLocanda  forma;
    StatuaSphaera* sphaerae;
           Statua* solidum;       /* tentorium cum rebus ceteris */
} AmbulatorTentorium;

nomen structura {
                    b32  valet;
                Piscina* piscina;
            CastraIndex  index;
     AmbulatorTentorium  tentoria[AMBULATOR_CASTRA_TENTORIA];
        MercatorPictura  mercator;
    /* castra quae nunc prope sunt */
           StatuaLocata  picturae[CASTRA_VICINA];
        constans Statua* gressus[CASTRA_VICINA];
                    i32  numerus;
    /* ultimus gradus */
 constans TerrenumRegio* regio;
                    f32  mundi;
                    f32  persona_x;
                    f32  persona_z;
                    i64  proxima;        /* semen castrorum; 0 nulla */
} AmbulatorCastra;

/* modulum "castra" instituere et @mores (ordinarios) ligare. Mutati
 * per castra_mores_ponere in a->index ponuntur */
b32
ambulator_castra_constitutio_instituere (
         Constitutio* tabula,
         CastraMores* mores,
    ConstitutioCausa* causa);

/* @mercator: statua ex plagula aut NIHIL (forma ex codice). FALSUM:
 * memoria deest, castra nulla */
b32
ambulator_castra_incipere (
    AmbulatorCastra* a,
            Piscina* piscina,
                i64  semen,
             Statua* mercator);

/* cellas omnes circa (x, z) statim examinare */
vacuum
ambulator_castra_omnia (
           AmbulatorCastra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* gradus unus quaestionis. VERUM: opera denuo danda */
b32
ambulator_castra_curare (
           AmbulatorCastra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* mercatorem proximum movere: personam ad (x, z) spectat, salutat.
 * @secundae: ab ultimo gradu. VERUM: aliquid videtur
 * quod movetur (quadrum pingendum) */
b32
ambulator_castra_gradui (
    AmbulatorCastra* a,
                f32  x,
                f32  z,
                f32  secundae);

/* mercatores, foci, cistae in conspectu */
vacuum
ambulator_castra_locare (
    constans AmbulatorCastra* a,
               StatuaLocatae* index);

#endif /* AMBULATOR_CASTRA_H */
