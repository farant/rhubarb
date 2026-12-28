/*
 * orbis_alveus.h - ALVEI: flumina (orbis_flumen.h) in solo subtili
 *                  (project-specs/orbis-spec.md, gradus IV e)
 *
 * orbis_flumen lineas dat; hic pro puncto quolibet dicitur quam longe
 * ripa absit, ad quam libram aqua stet, et quomodo solum ab alveo et
 * ripis formetur:
 *   - in alveo fundus sub libra, in medio altissimus;
 *   - in ripa solum = libra; a ripa solum nec citius surgit nec citius
 *     cadit quam clivus ripae sinit (rivus in clivo aggerem habet, per
 *     collem vallem);
 *   - ubi flumen corpus aquae transit (lacus, mare, stagnum) fundus
 *     tantum profundatur, agger nullus fit.
 *
 * Index per cellas: punctum longe a fluminibus nihil constat. Vocatio
 * PURA est post orbis_alveos_parare: operarii simul legere possunt.
 *
 * Exemplum:
 *   OrbisAlvei* a = orbis_alveos_parare(p, aqua, libra, flumina);
 *   OrbisRipa r;
 *   si (orbis_ripam_quaerere(a, x, z, &r))
 *       h = orbis_alvei_solum(&r, h, libra_lenis);
 */

#ifndef ORBIS_ALVEUS_H
#define ORBIS_ALVEUS_H

/* <aedilis corpus="lib/orbis_alveus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "orbis.h"
#include "orbis_flumen.h"

/* unitates a ripa ubi flumen solum adhuc format */
#define ORBIS_RIPAE_SPATIUM      12.0f
/* rivus angustior quam solum subtile ostendere potest hac dimidia
 * latitudine et foditur et pingitur */
#define ORBIS_ALVEI_DIMIDIUM 0.8f

nomen structura OrbisAlvei OrbisAlvei;

nomen structura {
    f32 ripa;           /* unitates a ripa: < 0 in aqua */
    f32 dimidium;       /* alvei */
    f32 libra;          /* superficies aquae ibi */
    b32 aperta;         /* flumen hic corpus aquae transit */
} OrbisRipa;

/* flumina et aqua tantum hic leguntur. In 'libra' aqua plana ex
 * cellis siccis tollitur quas flumen INFERIUS secat (aliter lacus
 * super alveum exitus sui pingeretur). NIHIL si argumentum aut
 * memoria deest */
OrbisAlvei*
orbis_alveos_parare (
                  Piscina* piscina,
       constans OrbisAqua* aqua,
               OrbisLibra* libra,
    constans OrbisFlumina* flumina);

/* ripa proxima puncti mundi; FALSUM (et *ripa intacta) si nullum
 * flumen intra ORBIS_RIPAE_SPATIUM. alvei NIHIL: FALSUM */
b32
orbis_ripam_quaerere (
    constans OrbisAlvei* alvei,
                    f32  x,
                    f32  z,
              OrbisRipa* ripa);

/* solum latum a flumine formatum. 'libra_lenis' (orbis_librae_in)
 * litus lacus vicini tuetur: ripa id non perrumpit */
f32
orbis_alvei_solum (
    constans OrbisRipa* ripa,
                   f32  solum,
                   f32  libra_lenis);

#endif /* ORBIS_ALVEUS_H */
