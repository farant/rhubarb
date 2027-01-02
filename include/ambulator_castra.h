/* ambulator_castra.h - CASTRA MERCATORUM IN LUDO AMBULATORIS:
 * tentorium quodque suum, mercator, focus, cista
 *
 * castra.h dicit ubi; genitor_tentorium.h qualia tentoria;
 * mercator_pictura.h quis ibi sedeat. Tentorium cum corporibus omnium
 * rerum operibus tesserarum traditur (ambulator_castella_aliena_ponere,
 * ut portae antrorum); quae moventur quoque quadro in indicem scaenae
 * veniunt.
 *
 * TABERNA (mercatura.h) castrorum PROXIMORUM patet: tres merces in
 * mensis, ex semine castrorum. Quod venditum est venditum manet dum
 * ludus currit (AMBULATOR_CASTRA_TABERNAE castra ultima). Eaedem res et
 * pretia ac in hypogeo; peculium vocantis est.
 *
 * USUS:
 *   ambulator_castra_incipere(&a, piscina, semen, statua_mercatoris);
 *   ambulator_castra_omnia(&a, &regio, x, z);   ante tesseras primas
 *   quoque quadro:
 *       si (ambulator_castra_curare(&a, &regio, x, z)) opera denuo
 *           danda;
 *       agitur = ambulator_castra_gradui(&a, &peculium, &mores, x, z,
 *           secundae);
 *       ambulator_castra_locare(&a, index);
 */
#ifndef AMBULATOR_CASTRA_H
#define AMBULATOR_CASTRA_H

/* <aedilis corpus="lib/ambulator_castra.c"/> */

#include "latina.h"
#include "castella_loca.h"
#include "castra.h"
#include "constitutio.h"
#include "forma_locanda.h"
#include "mandatum.h"
#include "mercatura.h"
#include "merces_pictura.h"
#include "mercator_pictura.h"
#include "peculium.h"
#include "sermo_mercatoris.h"
#include "piscina.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_pictura.h"
#include "quaestio_operis.h"
#include "terrenum.h"

/* tentoria diversa: struuntur cum primum opus est, deinde manent */
#define AMBULATOR_CASTRA_TENTORIA  XX
/* tabernae quarum venditiones memoria tenentur */
#define AMBULATOR_CASTRA_TABERNAE  XVI
/* bullae vitri summum tenent: nummi tanto infra stant */
#define AMBULATOR_NUMMI_SUB_BULLIS XVI

nomen structura {
              b32  structum;
     FormaLocanda  forma;
    StatuaSphaera* sphaerae;
           Statua* solidum;       /* tentorium cum rebus ceteris */
} AmbulatorTentorium;

nomen structura {
         i64 semen;       /* castrorum; 0: locus vacuus */
     Taberna taberna;
} AmbulatorTaberna;

nomen structura {
                    b32  valet;
                Piscina* piscina;
            CastraIndex  index;
    /* castella ex semine: loca ab itinere non pendent (aut NIHIL:
     * regio data ipsa) */
           CastellaLoca* sedes;
         QuaestioOperis  opus;
     AmbulatorTentorium  tentoria[AMBULATOR_CASTRA_TENTORIA];
        MercatorPictura  mercator;
          MercesPictura  merces;
  /* simulacra bestiolarum venalium, ASSECLAE_FORMAE; NIHIL: non
   * pinguntur. @vivunt: stant, non pendent */
  constans FormaLocanda* bestiae;
           constans b32* vivunt;
              Mercatura  mercatura;      /* castrorum proximorum */
                    f32  loca[PECULIUM_MERCES][II];
       AmbulatorTaberna  tabernae[AMBULATOR_CASTRA_TABERNAE];
                    i32  tabernarum;     /* omnium umquam apertarum */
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
         constans Peculium* peculium,
    constans PeculiumMores* mores,
                       f32  x,
                       f32  z,
                       f32  secundae);

/* bulla ictus nova. Redde: bulla consumpta (apud mercem stat: vocans
 * non feriat). @emptum: res empta, peculium servandum. @vita: ut in
 * mercatura_emere */
b32
ambulator_castra_emere (
           AmbulatorCastra* a,
                  Peculium* peculium,
    constans PeculiumMores* mores,
                       s32* vita,
                       s32  plena,
                       b32* emptum);

/* ad mercem nondum venditam stat: bulla ictus emet */
b32
ambulator_castra_ad_mercem (
    constans AmbulatorCastra* a);

/* nummi peculii supra dextra */
vacuum
ambulator_nummos_pingere (
    constans Peculium* peculium,
              Mandata* md,
                  s32  x,
                  s32  y,
                  s32  latitudo);

/* prope castra: nummi, merx apud quam stat, nuntius. @bulla: qua
 * emitur, aut NIHIL (bulla in vitro ipsa dicit). VERUM: nummi picti */
b32
ambulator_castra_pingere (
    constans AmbulatorCastra* a,
           constans Peculium* peculium,
      constans PeculiumMores* mores,
                     Mandata* md,
                         s32  x,
                         s32  y,
                         s32  latitudo,
                         s32  altitudo,
          constans character* bulla);

/* quod mercator proximus de lusore videt, post ambulator_castra_gradui;
 * nullus prope: locus 0. pluit vocans addit */
vacuum
ambulator_castra_sermo (
    constans AmbulatorCastra* a,
           constans Peculium* peculium,
      constans PeculiumMores* mores,
                 SermoStatus* status);

/* mercatores, foci, cistae, mensae in conspectu */
vacuum
ambulator_castra_locare (
    constans AmbulatorCastra* a,
               StatuaLocatae* index);

/* foci qui nunc prope personam ardent (qui ab ambulator_castra_locare
 * pinguntur): locus foci in humo. Redde: quot, @maximum summum */
i32
ambulator_castra_foci (
    constans AmbulatorCastra* a,
                         f32  loci[][III],
                         i32  maximum);

#endif /* AMBULATOR_CASTRA_H */
