/* harena_iactus_pictura.h - PICTURA IACTUS: glandes volantes, turres,
 * via et locus casus ante iactum, copia supra caput
 *
 * Formae omnes ex codice semel struuntur (ut harena_merces_pictura.h);
 * ex HarenaIactus solo legit.
 *
 * COPIA: segmenta supra caput lusoris, plena quot glandes in manu; quod
 * redit crescit. Plena et otiosa evanescit, ne oculum teneat.
 */
#ifndef HARENA_IACTUS_PICTURA_H
#define HARENA_IACTUS_PICTURA_H

/* <aedilis corpus="lib/harena_iactus_pictura.c"/> */

#include "latina.h"
#include "harena_iactus.h"
#include "harena_pictura.h"
#include "harena_sonus.h"
#include "piscina.h"
#include "heros_sagittarius.h"
#include "statua_locatae.h"

nomen structura HarenaIactusPictura HarenaIactusPictura;

/* NIHIL si memoria deest */
HarenaIactusPictura*
harena_iactus_pictura_creare (
    Piscina* piscina);

/* @mundi: secundae, ut HarenaLocator */
vacuum
harena_iactus_locare (
    HarenaIactusPictura* p,
  constans HarenaIactus* iactus,
          StatuaLocatae* index,
                    f32  mundi);

/* persona lusoris ad unitates mundi: figura domi facta (heros.h) arcum
 * ibi tenet ubi corpus eius sinit (heros_tractus.h), mensura semel
 * capta dum forma eadem est (imago alba laesi non iterum metitur);
 * ceterae ubi semper */
vacuum
harena_iactus_picturam_figurae (
    HarenaIactusPictura* p,
                    i32  lusor,
        constans Statua* statua,
                    f32  scala);

/* ubi arcus lusoris nunc pingatur, ut manus eum sequantur
 * (heros_sagittarium_locare) */
HerosArcus
harena_iactus_arcum_invenire (
    constans HarenaIactusPictura* p,
           constans HarenaIactus* iactus,
                             i32  lusor,
                             f32  mundi);

/* quota pars gradus proximi tempore @mundi transierit, 0 .. 1 */
f32
harena_iactus_pars (
    constans HarenaIactus* iactus,
                      f32  mundi);

/* post gradum: scintillae et tremor ex eventibus */
vacuum
harena_iactus_picturam_gradui (
    constans HarenaIactus* iactus,
            HarenaPictura* pictura);

vacuum
harena_iactus_sonare (
    constans HarenaIactus* iactus,
              HarenaSonus* sonus);

#endif /* HARENA_IACTUS_PICTURA_H */
