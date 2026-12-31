/* harena_hypogeum_pictura.h - PICTURA SOLI: cubicula, muri, porta,
 * clavis, scalae ex statu harena_hypogeum in indicem scaenae
 *
 * Formae paucae semel struuntur et quoque quadro per solum locantur:
 * solum novum nihil allocat. Sola cubicula quae patent (vide
 * harena_hypogeum_patet) pinguntur; ceterum obscurum est.
 *
 * MURI PROPINQUI. Murus inter oculum et cubiculum lusoris in solum
 * demittitur, ne quid celet; ceteri alti manent. Demissio per gradus
 * lenis est: harena_hypogeum_picturam_gradui post gradum quemque.
 *
 * USUS:
 *   hp = harena_hypogeum_pictura_creare(piscina);
 *   harena_picturam_locum_ponere(pictura, harena_hypogeum_locare, hp);
 *   solum novum: harena_hypogeum_picturam_incipere(hp, &h);
 *   quoque gradu: harena_hypogeum_picturam_gradui(hp, &h);
 */
#ifndef HARENA_HYPOGEUM_PICTURA_H
#define HARENA_HYPOGEUM_PICTURA_H

/* <aedilis corpus="lib/harena_hypogeum_pictura.c"/> */

#include "latina.h"
#include "harena_hypogeum.h"
#include "piscina.h"
#include "statua_locatae.h"

nomen structura HarenaHypogeumPictura HarenaHypogeumPictura;

/* NIHIL si memoria deest */
HarenaHypogeumPictura*
harena_hypogeum_pictura_creare (
    Piscina* piscina);

/* @h vivat dum pingitur; muri statim in locis suis stant */
vacuum
harena_hypogeum_picturam_incipere (
     HarenaHypogeumPictura* pictura,
   constans HarenaHypogeum* h);

vacuum
harena_hypogeum_picturam_gradui (
     HarenaHypogeumPictura* pictura,
   constans HarenaHypogeum* h);

/* anuli in aqua a (x, z) crescentes */
vacuum
harena_hypogeum_anulos_ponere (
    HarenaHypogeumPictura* pictura,
                      f32  x,
                      f32  z);

/* HarenaLocator (harena_pictura.h); @datum: HarenaHypogeumPictura* */
vacuum
harena_hypogeum_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi);

/* muri (omnes erecti) et partes sine doliis: quae lucem reddunt, luci
 * (harena_lumen.h) */
vacuum
harena_hypogeum_fixa_locare (
    HarenaHypogeumPictura* pictura,
            StatuaLocatae* index);

#endif /* HARENA_HYPOGEUM_PICTURA_H */
