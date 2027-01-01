/* ORBIS_TERRENUM - mundus latus (orbis) terram generatam regit
 *
 * Orbis dicit ubi montes, mare, lacus et plagae sint; terrenum ex
 * his solum subtile, saxa, plantas facit. Hic campi eorum iunguntur:
 * altitudo lata fit fundamentum regionis (alveis fluminum fossis),
 * libra cuiusque lacus et fluminis fit aqua loci, plagae orbis fiunt
 * loca quibus formulae minores respondent. Ludus alius terram sine orbe habere potest
 * (TerrenumFundamentum, TerrenumLoca ipse implet).
 *
 * USUS:
 *      OrbisMundus    mundus = orbis_mundus(VII);
 *      TerrenumRegio  regio  = terrenum_regio(VII, plaga);
 *      OrbisTerrenum* o;
 *
 *      mundus.formula.insulae_latus = CXXVIII;
 *      o = orbis_terrenum_parare(piscina, &mundus, CXXVIII, &regio,
 *          &vitium);
 *      si (!o) { ... vitium imprimatur ... }
 *      (regio nunc tesseris detur)
 *
 * VITA: regio puncta ad piscinam tenet; piscina ergo vivat quamdiu
 * regio et transcripta eius (etiam in operariis) leguntur. */

#ifndef ORBIS_TERRENUM_H
#define ORBIS_TERRENUM_H

#include "latina.h"
#include "orbis.h"
#include "orbis_alveus.h"
#include "orbis_cataractae.h"
#include "orbis_flumen.h"
#include "orbis_insula.h"
#include "orbis_insulae_loca.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_petra.h"
#include "terrenum_tofus.h"

nomen structura {
     constans OrbisAqua* aqua;
    constans OrbisLibra* libra;
    constans OrbisSolum* solum;   /* NIHIL: plagae non computatae;
                                   * regio tunc loca nulla habet */
  constans OrbisFlumina* flumina;
    constans OrbisAlvei* alvei;   /* flumina in solo: alvei, ripae */
    /* insula ex ordine saxorum (orbis_insula.h): faucium parietes hic;
     * NIHIL: altitudo ex formula mundi, ut initio */
    constans OrbisInsula* insula;
    /* loca formarum insulae (orbis_insulae_loca.h): circi et
     * graniti, deinde schisti. Sine insula NIHIL */
    constans OrbisInsulaLocus* loca;
                          s32  locorum;
    /* ubi flumen insulae per petram gradatam cadit; sine insula
     * NIHIL */
    constans OrbisCataractae* cataractae;
} OrbisTerrenum;

/* fenestram 'latus' x 'latus' cellarum circa initium computare et
 * regioni dare. regio.aqua fit 0 (mare).
 * Redde: NIHIL si deest aliquid; *vitium (si non NIHIL) causam
 * dicit et regio intacta manet. */
OrbisTerrenum*
orbis_terrenum_parare (
                 Piscina*  piscina,
    constans OrbisMundus*  mundus,
                     s32   latus,
           TerrenumRegio*  regio,
      constans character** vitium);

/* idem, sed altitudo ex INSULA quam semen mundi facit (orbis_insula.h);
 * mundus->campus neglegitur. 'latus' non minor quam insulae_latus */
OrbisTerrenum*
orbis_terrenum_insulam_parare (
                 Piscina*  piscina,
    constans OrbisMundus*  mundus,
                     s32   latus,
           TerrenumRegio*  regio,
      constans character** vitium);

/* SAXA insulae: schistus et tofus ubi insula ea ponit, laminae schisti
 * secundum iugum medium, a iugo ad meridiem cadentes; saxum nudum
 * regionis colorem petrae suae habet, etiam procul. Redde: FALSUM
 * (nihil mutatum) si insula deest */
b32
orbis_terrenum_saxa_dare (
    constans OrbisTerrenum* o,
            TerrenumPetrae* petrae,
             TerrenumTofus* tofus,
             TerrenumRegio* regio);

/* superficies aquae in puncto: lacus, maris aut fluminis (quae
 * altior); infra -100: nulla. Eadem quam regio terreno dicit */
f32
orbis_terrenum_aqua_in (
    constans OrbisTerrenum* o,
                       f32  x,
                       f32  z);

/* ubi plaga (ORBIS_PLAGA_*) LATISSIMA sit: medium cellae cuius
 * vicinia (7 x 7) plurimas eiusdem plagae tenet. Redde: quot ex 49;
 * 0 si plaga nusquam est (x et z tunc non scribuntur) */
s32
orbis_terrenum_plagam_quaerere (
    constans OrbisTerrenum* o,
                       s32  plaga,
                       f32* x,
                       f32* z);

/* CLIMA insulae: meridies (z plus) calida, septentrio frigidum, et
 * altum frigidius, ut calor orbis ipse (OrbisFormula). Insula tam
 * parva est ut latitudo vera nihil mutet: hic ergo tota a frigido ad
 * calidum transit. */
nomen structura {
    constans OrbisAqua* aqua;
                   f32  semilatus;   /* unitates a medio ad oram */
                   f32  quota;       /* 0 frigida tota; 0.5 finis per
                                      * medium; I tota praeter montes */
                   f32 altitudinis; /* tot unitates calorem totum
                                      * tollunt */
} OrbisClima;

/* clima regioni dare. 'clima' vivat quamdiu regio et transcripta. */
vacuum
orbis_terrenum_clima_dare (
    constans OrbisTerrenum* o,
      constans OrbisMundus* mundus,
                       f32  quota,
                OrbisClima* clima,
             TerrenumRegio* regio);

/* calor 0 .. 1 in puncto; datum: OrbisClima */
f32
orbis_terrenum_calor (
    constans vacuum* datum,
                f32  x,
                f32  z);

#endif /* ORBIS_TERRENUM_H */
