/* aves_pictura.h - AVES PARVAE PICTAE: turdus migratorius, garrulus
 * caeruleus, cardinalis, carduelis, parus, larus, picus, ex triangulis
 * in codice facti, positura quaeque statua una
 *
 * Omnes colores in tabula una parva stant (aves_picturam_struere eam
 * facit), ergo avis tota materia una est: pictio una per avem, et aves
 * eiusdem positurae idem rete habent. Vermis et glans partes
 * proprias habent.
 *
 * MENSURA: structae veri modi FERE duplo maiores sunt (persona II
 * alta): turdus circa 0.6 a rostro ad caudam, garrulus 0.75. Vocans
 * scalam dat.
 *
 * Origo: stantis sub pedibus, volantis in medio corpore; frons +z,
 * ala sinistra +x.
 *
 * USUS:
 *   aves_picturam_struere(&p, piscina);
 *   aves_picturam_locare(&p, AVIS_TURDUS, AVIS_STANS, aves_locatio(x,
 *       y, z, angulus, 0.0f, 0.0f, 1.0f), FALSUM, index);
 */
#ifndef AVES_PICTURA_H
#define AVES_PICTURA_H

/* <aedilis corpus="lib/aves_pictura.c"/> */

#include "latina.h"
#include "aves.h"
#include "forma_locanda.h"
#include "imago_typus.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictura.h"
#include "stereometria.h"

#define AVIS_ICTUS  VIII   /* positurae ictus alarum unius */

nomen enumeratio {
    /* ZEPHYRUM .. AVIS_ICTUS - I: ictus alarum, phasis 0 summae */
    AVIS_LABENS = AVIS_ICTUS,
    AVIS_STANS,
    AVIS_STANS_SINISTRORSUM,  /* caput versum */
    AVIS_STANS_DEXTRORSUM,
    AVIS_CURRENS_SINISTRO,
    AVIS_CURRENS_DEXTRO,
    AVIS_PRONA,               /* rostrum in humo */
    AVIS_TRAHENS,             /* retro nititur; turdus vermem tenet */
    AVIS_CANTANS,             /* rostrum patet; crista stat */
    AVIS_HAERENS,             /* in trunco; picus solus */
    AVIS_TUNDENS,             /* rostrum in ligno; picus solus */
    AVIUM_FORMAE
} AvisForma;

nomen structura {
     FormaLocanda  formae[AVIUM_GENERA][AVIUM_FORMAE];
    StatuaSphaera* sphaerae[AVIUM_GENERA][AVIUM_FORMAE];
    /* apex rostri in quaque positura: ubi glans tenetur */
    StereometriaVector  rostra[AVIUM_GENERA][AVIUM_FORMAE];
          FormaLocanda  glans;
         StatuaSphaera* glandis_sphaera;
                 Imago  colores;
} AvesPictura;

/* FALSUM: memoria deest */
b32
aves_picturam_struere (
    AvesPictura* p,
        Piscina* piscina);

/* locatio avis: @angulus circa y (frons ad (sin, cos)), @elatio
 * rostrum sursum, @inclinatio ala dextra infra; radiani */
StereometriaMatrix
aves_locatio (
    f32 x,
    f32 y,
    f32 z,
    f32 angulus,
    f32 elatio,
    f32 inclinatio,
    f32 scala);

/* positura quam avis nunc habet */
i32
aves_forma (
    constans Avis* a);

/* @glans: VERUM si avis glandem in rostro fert */
vacuum
aves_picturam_locare (
      constans AvesPictura* p,
                 AvisGenus  genus,
                       i32  forma,
        StereometriaMatrix  locatio,
                       b32  glans,
             StatuaLocatae* index);

#endif /* AVES_PICTURA_H */
