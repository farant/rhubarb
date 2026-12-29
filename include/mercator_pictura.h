/* mercator_pictura.h - PICTURA MERCATORIS: mercator ipse, focus eius,
 * cista glandium; ubicumque castra ponit (hypogeum, mundus)
 *
 * Mercator plagulam GLB accipere potest (mercator_picturam_vestire):
 * tum spirat, accedentem semel salutat, re vendita pilleum levat, et
 * proximum spectat. Sine ea forma ex codice leniter nutat.
 *
 * Hic nihil de mercibus nec de loco scitur: vocans distantiam et
 * angulum lusoris dat. Actus unus est: plura castra simul visa
 * posituram unam habent, ergo vocans proximum mercatorem movet.
 *
 * USUS:
 *   (vacuum)mercator_picturam_struere(&p, piscina);
 *   (vacuum)mercator_picturam_vestire(&p, piscina, statua);
 *   castra nova:   mercator_actum_renovare(&p, venditae, mundi);
 *   quoque quadro: mercator_actum_gradui(&p, d, angulus, venditae,
 *                      mundi);
 *                  mercator_locare(&p, index, x, y, z, basis, mundi);
 */
#ifndef MERCATOR_PICTURA_H
#define MERCATOR_PICTURA_H

/* <aedilis corpus="lib/mercator_pictura.c"/> */

#include "latina.h"
#include "forma_locanda.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_structor.h"

#define MERCATORIS_FLAMMAE  III

nomen enumeratio {
    NEGOTIUM_QUIES = ZEPHYRUM,
    NEGOTIUM_SALUS,
    NEGOTIUM_VENDITIO,
    NEGOTIORUM
} MercatorNegotium;

nomen structura {
    i32 negotium;
    f32 ab;                        /* mundi: negotium incepit */
    i32 prius;
    f32 tempus_prius;              /* in cyclo priore, ubi desiit */
    f32 tempus;
    f32 mundi;                     /* quadri ultimi */
    f32 gyrus;                     /* a basi: lusorem spectat */
    b32 salutatum;
    i32 venditae;
} MercatorActus;

nomen structura {
     FormaLocanda mercator;
     FormaLocanda focus;
     FormaLocanda flammae[MERCATORIS_FLAMMAE];
     FormaLocanda cista;
              b32 vivit;           /* cyclos habet */
              s32 cycli[NEGOTIORUM];
    MercatorActus actus;
} MercatorPictura;

/* formae ex codice. FALSUM: memoria deest */
b32
mercator_picturam_struere (
    MercatorPictura* p,
            Piscina* piscina);

/* via plagulae, quae abesse potest */
constans character*
mercator_statuae_via (vacuum);

/* cyclis ("idle", "greet", "sale") deficientibus stat. FALSUM:
 * pristinus manet */
b32
mercator_picturam_vestire (
    MercatorPictura* p,
            Piscina* piscina,
             Statua* statua);

/* castra nova: nihil adhuc actum */
vacuum
mercator_actum_renovare (
    MercatorPictura* p,
                i32  venditae,
                f32  mundi);

/* @distantia: ad lusorem proximum. @angulus: quo is stet, a basi
 * mercatoris (radiani, -PI .. PI). @venditae: quot res iam vendiderit.
 * @mundi: secundae crescentes. Sine cyclis nihil fit */
vacuum
mercator_actum_gradui (
    MercatorPictura* p,
                f32  distantia,
                f32  angulus,
                i32  venditae,
                f32  mundi);

/* @basis: quo mercator otiosus spectet */
vacuum
mercator_locare (
    constans MercatorPictura* p,
               StatuaLocatae* index,
                         f32  x,
                         f32  y,
                         f32  z,
                         f32  basis,
                         f32  mundi);

/* focus et flamma quae nunc ardet */
vacuum
mercator_focum_locare (
    constans MercatorPictura* p,
               StatuaLocatae* index,
                         f32  x,
                         f32  y,
                         f32  z,
                         f32  angulus,
                         f32  mundi);

/* glans (nummus mundi) structori addita; medium in @y, @k moles */
vacuum
mercator_glandem_addere (
    StatuaStructor* s,
               f32  y,
               f32  k);

#endif /* MERCATOR_PICTURA_H */
