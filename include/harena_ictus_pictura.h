/* harena_ictus_pictura.h - PICTURA ARTIUM ICTUUM: falces volantes,
 * turbo, anulus gelidus, solum quassum, color elementi in ictu
 *
 * Formae ex codice semel struuntur; ex PugnaIctus solo legit. Et
 * hypogeum et ambulator eam adhibent: ille etiam frusta et sonos hinc
 * habet, hic frusta sua ipse spargit.
 *
 * Quodque elementum colorem suum habet; qui plura habet, omnes simul
 * videt.
 */
#ifndef HARENA_ICTUS_PICTURA_H
#define HARENA_ICTUS_PICTURA_H

/* <aedilis corpus="lib/harena_ictus_pictura.c"/> */

#include "latina.h"
#include "harena_pictura.h"
#include "harena_sonus.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_ictus.h"
#include "statua_locatae.h"

nomen structura HarenaIctusPictura HarenaIctusPictura;

/* NIHIL si memoria deest */
HarenaIctusPictura*
harena_ictus_pictura_creare (
    Piscina* piscina);

/* @pars: quota pars gradus transierit, 0 .. 1 */
vacuum
harena_ictus_locare (
    HarenaIctusPictura* p,
   constans PugnaIctus* ictus,
        constans Pugna* pugna,
         StatuaLocatae* index,
                   f32  pars);

/* post gradum: frusta ex eventibus */
vacuum
harena_ictus_picturam_gradui (
    constans PugnaIctus* ictus,
          HarenaPictura* pictura);

vacuum
harena_ictus_sonare (
    constans PugnaIctus* ictus,
            HarenaSonus* sonus);

#endif /* HARENA_ICTUS_PICTURA_H */
