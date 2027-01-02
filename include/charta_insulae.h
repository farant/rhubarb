/*
 * charta_insulae.h - insula ambulatoris in charta manu ducta, per
 * TESSERAS quae sine sutura iunguntur
 *
 * Omnia ex eisdem functionibus leguntur quas ambulator legit: solum
 * latum, aqua, flumina, loca saxorum, arbores ipsae, castella, castra,
 * antra, viae cum pontibus et vadis (regio.via), oppidum, portus. Nihil
 * manu positum est.
 *
 * GRADUS IV, quisque functio PURA et opus unum (opifices.h, R8): fundus
 * et consilium semel, silva semel per tesseram, tessera ipsa quotiens
 * notitia prope eam mutatur.
 *
 *   ChartaFundus     campi altitudinis et aquae, opera hominum inventa
 *   ChartaConsilium  scala una: quid ubi ducatur (montes, saxa, rupes,
 *                    flumina), pro insula tota
 *   ChartaSilva      signa arborum tesserae unius (arbores numerantur:
 *                    pars tarda)
 *   tessera          atramentum et papyrus: Imago CHARTA_TESSERA lateris
 *
 * CUR SINE SUTURA: consilium insulae totius est; tessera in coordinatis
 * chartae totius ducitur (charta_fenestram_ponere); signum quod oram
 * transit ab utraque tessera integrum ducitur.
 *
 * NOTITIA: quid viator viderit. Loca et formae signorum ex ea non
 * pendent: charta impletur, numquam mutatur.
 *
 * USUS (omnia possunt in operario currere):
 *   fundus = charta_fundum_facere(p, &fons);
 *   charta_notitiam_vacare(&notitia);
 *   charta_notitia_videre(fundus, &notitia, x, z);
 *   consilium = charta_consilium_facere(p, fundus, III);
 *   silva = charta_silvam_facere(p, consilium, tx, ty);
 *   imago = charta_tesseram_facere(p, consilium, &notitia, silvae, tx,
 *       ty);
 */
#ifndef CHARTA_INSULAE_H
#define CHARTA_INSULAE_H

/* <aedilis corpus="lib/charta_insulae.c"/> */

#include "latina.h"
#include "charta_notitia.h"
#include "imago.h"
#include "orbis_terrenum.h"
#include "piscina.h"
#include "terrenum.h"

#define CHARTA_TESSERA           512    /* pixela per latus */
#define CHARTA_TESSERAE_LATUS    VII    /* tesserae per latus, gradu I */
#define CHARTA_ORA               256    /* pixela extra marginem ductum,
                                         * per gradum: ornamento */
#define CHARTA_GRADUS_MAXIMUS    IV
#define CHARTA_OPERA_MAXIMA      DC
#define CHARTA_VICINIA           IX     /* silvae circa tesseram */

/* omnia vivant quamdiu fundus et quae ex eo facta sunt */
nomen structura {
    constans TerrenumRegio* regio;   /* formae positae negleguntur */
    constans OrbisTerrenum* orbis;
                       s32  semen;
                       s32  latus;   /* insulae, cellae ORBIS_CELLA */
    /* VERUM: opus desinat (NIHIL redditur). Functio NIHIL licet */
                       b32 (*abruptum)(constans vacuum* datum);
           constans vacuum* datum;
} ChartaFons;

nomen structura ChartaTabula ChartaFundus;
nomen structura ChartaTabula ChartaConsilium;
nomen structura ChartaSilva ChartaSilva;

/* NIHIL si memoria deest. Tardus (castella et antra quaeruntur) */
ChartaFundus*
charta_fundum_facere (
                Piscina* piscina,
    constans ChartaFons* fons);

/* @gradus: 1 .. CHARTA_GRADUS_MAXIMUS; charta gradus x CHARTA_TESSERAE_
 * LATUS tesserae per latus. NIHIL si gradus pravus aut memoria deest */
ChartaConsilium*
charta_consilium_facere (
                  Piscina* piscina,
    constans ChartaFundus* fundus,
                      s32  gradus);

/* tesserae per latus */
s32
charta_consilii_latus (
    constans ChartaConsilium* consilium);

/* locus mundi in pixelis chartae totius */
vacuum
charta_consilii_locus (
    constans ChartaConsilium* consilium,
                         f32  x,
                         f32  z,
                         f32* px,
                         f32* py);

/* signa arborum tesserae: tot. Tessera extra insulam: 0 */
s32
charta_silvae_numerus (
    constans ChartaSilva* silva);

/* silvam in piscinam aliam transcribere, sine rebus faciendis */
ChartaSilva*
charta_silvam_transcribere (
                 Piscina* piscina,
    constans ChartaSilva* silva);

ChartaSilva*
charta_silvam_facere (
                     Piscina* piscina,
    constans ChartaConsilium* consilium,
                         s32  tx,
                         s32  ty);

/* @notitia: NIHIL = insula tota nota. @silvae: novem, versus a (tx - 1,
 * ty - 1) ad (tx + 1, ty + 1); extra chartam NIHIL. Pixela NIHIL si
 * memoria deest */
Imago
charta_tesseram_facere (
                      Piscina*  piscina,
     constans ChartaConsilium*  consilium,
       constans ChartaNotitia*  notitia,
constans ChartaSilva* constans* silvae,
                           s32  tx,
                           s32  ty);

/* idem, sed angulus fenestrae (px, py) ubique, numeri pares; tessera
 * circa quam @silvae sunt angulum continet. Tesserae vicinae et
 * fenestra media inter eas eosdem octetos dant: sic suturae
 * probantur */
Imago
charta_fenestram_facere (
                      Piscina*  piscina,
     constans ChartaConsilium*  consilium,
       constans ChartaNotitia*  notitia,
constans ChartaSilva* constans* silvae,
                           s32  px,
                           s32  py);

/* viator in (x, z) stat: vicinia visa, longinqua conspecta si terra
 * radium non secat, opera proxima inventa. Redde: aliquid novum */
b32
charta_notitia_videre (
    constans ChartaFundus* fundus,
            ChartaNotitia* notitia,
                      f32  x,
                      f32  z);

/* differuntne notitiae ubi tessera (tx, ty) id ostendat? */
b32
charta_tessera_mutata (
    constans ChartaConsilium* consilium,
      constans ChartaNotitia* vetus,
      constans ChartaNotitia* nova,
                         s32  tx,
                         s32  ty);

/* estne in tessera aliquid praeter papyrum? */
b32
charta_tessera_nota (
    constans ChartaConsilium* consilium,
      constans ChartaNotitia* notitia,
                         s32  tx,
                         s32  ty);

/* oportetne silvam tesserae facere? Arbores procul conspectae non
 * pinguntur: ubi nemo fuit silva abesse potest, imago eadem est */
b32
charta_tessera_silvosa (
    constans ChartaConsilium* consilium,
      constans ChartaNotitia* notitia,
                         s32  tx,
                         s32  ty);

#endif /* CHARTA_INSULAE_H */
