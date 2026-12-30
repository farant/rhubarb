/* vorago_umbra.h - UMBRA: foramen alterum, quod cursum optimum iterat
 *
 * Umbra ex ACTIS cursus fit (vorago_acta.h): ludus alter, campi
 * eiusdem, ea ANTE iterat et viam foraminis notat; in ludo ipso nihil
 * currit, nihil tangitur, nihil devoratur.
 *
 * FIDES: acta cum sigillo campi, numero graduum et sigillo status
 * ultimi servantur. Umbra PARATA est solum si iteratio tota eodem loco
 * eisdemque bitis finita est. Acta campi mutati, aut versionis ludi
 * quae ea aliter ageret, ergo ALIENA sunt et numquam videntur; versio
 * nova quae idem agit ea retinet.
 *
 * USUS:
 *   vorago_umbra_creare(&umbra, &campus, textus, sigillum, piscina);
 *   dum (vorago_umbra_parare(&umbra, 600) == VORAGO_UMBRA_PARATUR);
 *   quoque quadro: vorago_umbra_locus(&umbra, ludus.gradus_ludi, pars,
 *       &locus)
 */

#ifndef VORAGO_UMBRA_H
#define VORAGO_UMBRA_H

/* <aedilis corpus="lib/vorago_umbra.c"/> */

#include "latina.h"
#include "acta_ludi.h"
#include "chorda.h"
#include "piscina.h"
#include "vorago_campus.h"
#include "vorago_ludus.h"

/* cursus longior non servatur: hora una */
#define VORAGO_UMBRAE_GRADUS_MAXIMI  216000u
#define VORAGO_UMBRAE_OCTETI_MAXIMI  600000u

nomen enumeratio {
    VORAGO_UMBRA_NULLA = ZEPHYRUM,    /* nihil datum aut memoria
                                       * deest */
    VORAGO_UMBRA_PARATUR,
    VORAGO_UMBRA_PARATA,
    VORAGO_UMBRA_ALIENA
} VoragoUmbraStatus;

nomen structura {
    f32 x;
    f32 z;
    f32 radius;
} VoragoUmbraLocus;

nomen structura {
     VoragoUmbraStatus  status;
              ActaLudi  acta;
           VoragoLudus* ludus;
      VoragoUmbraLocus* via;            /* index: gradus ludi */
                   i32  gradus_ludi;    /* in fine */
                   i32  finis;          /* sigillum status ultimi */
} VoragoUmbra;

/* textus servandus cursus modo finiti; @campi_sigillum sine spatiis.
 * Vacuus si ludus non vicit aut cursus nimis longus est */
chorda
vorago_umbra_scribere (
       constans ActaLudi* acta,
    constans VoragoLudus* ludus,
                  chorda  campi_sigillum,
                 Piscina* piscina);

/* gradus ludi cursus servati; ZEPHYRUM: acta umbrae non sunt */
i32
vorago_umbra_gradus (
    chorda textus);

/* acta legere, ludum alterum struere; @campus et @piscina vivant dum
 * umbra. Status PARATUR, aut quare nulla sit */
VoragoUmbraStatus
vorago_umbra_creare (
              VoragoUmbra* umbra,
    constans VoragoCampus* campus,
                   chorda  textus,
                   chorda  campi_sigillum,
                  Piscina* piscina);

/* non plus quam @gradus iterare */
VoragoUmbraStatus
vorago_umbra_parare (
    VoragoUmbra* umbra,
            i32  gradus);

/* ubi umbra sit, tot gradibus post motum primum (@pars: inter priorem
 * et hunc). FALSUM si nulla est, ante motum, aut cursus eius iam
 * finitus */
b32
vorago_umbra_locus (
    constans VoragoUmbra* umbra,
                     i32  gradus_ludi,
                     f32  pars,
        VoragoUmbraLocus* locus);

/* circulos umbrae ita minuit ut foramen lusoris (@x, @z, @radius)
 * numquam tegant: prope id crescunt dum recedit. Ad picturam solam;
 * FALSUM si nihil videndum restat */
b32
vorago_umbra_cedere (
    VoragoUmbraLocus* locus,
                 f32  x,
                 f32  z,
                 f32  radius);

#endif /* VORAGO_UMBRA_H */
