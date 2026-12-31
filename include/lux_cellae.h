/* lux_cellae.h - scaena parva in CELLAS cubicas versa, ut lux in ea
 * reflexa computetur: quae cella plena sit et cuius coloris
 *
 * Statuae ipsae (triangula) leguntur, ergo vocans nihil iterum
 * describit: quod pingitur, id lucem reddit. CORTEX conclavis
 * (umbra_sola) quoque legitur: ille parietes veros agit. Quod ipsum
 * lucet aut umbram non iacit praeteritur, et res cella multo minores
 * (candela) cellam non implent.
 *
 * Quod ab intimo per cellas liberas attingi non potest (interius
 * mensae, furni) plenum et nigrum fit.
 *
 * Purum: nulla machina graphica. Numeri tantum ex argumentis.
 *
 * USUS:
 *   c = lux_cellas_struere(piscina, locatae, numerus, &arca);
 *   genus = lux_cellas_radius(c, locus, directio, longitudo, &ictus);
 */
#ifndef LUX_CELLAE_H
#define LUX_CELLAE_H

/* <aedilis corpus="lib/lux_cellae.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua_pictura.h"

#define LUX_CELLARUM_MAXIMUM  262144u

/* quid struendum: arca mundi, latus cellae, punctum in aere intimo */
nomen structura {
    f32 minimum[III];
    f32 maximum[III];
    f32 latus;
    f32 intimum[III];
    /* color (linearis) parietum non visorum (StatuaMateria.umbra_sola):
     * tectum et parietes domus sectae, quae tamen lucem reddunt */
    f32 cortex[III];
} LuxArca;

nomen structura {
     i32  numeri[III];
     f32  origo[III];      /* angulus minimus cellae primae */
     f32  latus;
      i8* plenae;          /* index x + nx * (y + ny * z) */
     f32* albedo;          /* III per cellam, linearis */
     i32  plenarum;
} LuxCellae;

enumeratio {
    LUX_RADIUS_LIBER = 0,   /* longitudo finita, nihil tactum */
    LUX_RADIUS_ICTUS,       /* cella plena */
    LUX_RADIUS_FORAS        /* arcam egressus est */
};

/* ictus: cella et facies per quam radius intravit (0 .. 5: +x -x +y -y
 * +z -z, normalis facei contra radium) */
nomen structura {
    i32 cella;
    i32 facies;
    f32 via;
} LuxIctus;

/* Redde: NIHIL si argumentum NIHIL, arca vacua aut nimia, aut memoria
 * deficit */
LuxCellae*
lux_cellas_struere (
                  Piscina* piscina,
    constans StatuaLocata* locatae,
                      i32  numerus,
         constans LuxArca* arca);

/* Radius a loco. @directio: longitudinis unius. Cella in qua incipit
 * numquam obstat. Redde: LUX_RADIUS_* */
s32
lux_cellas_radius (
    constans LuxCellae* c,
          constans f32* locus,
          constans f32* directio,
                   f32  longitudo,
              LuxIctus* ictus);

/* cella plena ad locum? extra arcam: FALSUM */
b32
lux_cella_plena (
    constans LuxCellae* c,
          constans f32* locus);

/* normalis faciei 0 .. 5 */
constans f32*
lux_facies_normalis (
    i32 facies);

#endif /* LUX_CELLAE_H */
