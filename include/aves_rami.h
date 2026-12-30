/* aves_rami.h - RAMI UBI AVES SEDEANT, ex statuis arborum ipsis
 *
 * Forma arboris semel percurritur: facies sursum spectantes in margine
 * comae eliguntur, una per sectorem et tabulatum - frondes aut, in
 * arbore nuda, lignum. In ligno sub frondibus avis lateret: ergo
 * foris sedet, ubi videtur. Nihil de speciebus novit.
 *
 * TRUNCI: facies corticis paene erectae, ad altitudinem oculi et
 * paulo supra, in quattuor partes; ibi picus haeret.
 *
 * Una forma nova per vocatum mensuratur: opus per quadra dividitur, et
 * rami paulatim veniunt.
 *
 * USUS:
 *   aves_ramos_initiare(&r);
 *   aliquando: aves_ramos_colligere(&r, arbores, n, x, z, 50.0f);
 *   locus.rami = r.rami; locus.ramorum = r.numerus;
 *   locus.trunci = r.trunci; locus.truncorum = r.truncorum;
 */
#ifndef AVES_RAMI_H
#define AVES_RAMI_H

/* <aedilis corpus="lib/aves_rami.c"/> */

#include "latina.h"
#include "aves.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"

#define AVIUM_RAMI_FORMAE   CLXXX
#define AVIUM_RAMI_PER      X
#define AVIUM_RAMI_MAXIMI   MMXLVIII
#define AVIUM_TRUNCI_PER    IV
#define AVIUM_TRUNCI_MAXIMI MMXLVIII

nomen structura {
       constans Statua* statua;
    StereometriaVector  loca[AVIUM_RAMI_PER];
                   i32  numerus;
    /* loca in cortice, et directio foras */
    StereometriaVector  trunci[AVIUM_TRUNCI_PER];
    StereometriaVector  foras[AVIUM_TRUNCI_PER];
                   i32  truncorum;
} AvesRamiForma;

nomen structura {
    AvesRamiForma formae[AVIUM_RAMI_FORMAE];
              i32 formarum;
              i32 proxima;      /* plenis: vetustissima cedit */
              b32 deest;        /* forma aliqua nondum mensurata est */
        AvisLocus rami[AVIUM_RAMI_MAXIMI];
              i32 numerus;
      AvisTruncus trunci[AVIUM_TRUNCI_MAXIMI];
              i32 truncorum;
} AvesRami;

vacuum
aves_ramos_initiare (
    AvesRami* r);

/* @matrices: statua_positura. FALSUM: nulli rami idonei */
b32
aves_ramos_metiri (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
                  AvesRamiForma* forma);

/* rami arborum intra @radius a (x, z), in mundo */
vacuum
aves_ramos_colligere (
                 AvesRami* r,
    constans StatuaLocata* arbores,
                      i32  numerus,
                      f32  x,
                      f32  z,
                      f32  radius);

#endif /* AVES_RAMI_H */
