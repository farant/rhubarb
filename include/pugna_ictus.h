/* pugna_ictus.h - quid artes ictuum (ictus.h) in pugna faciant
 *
 * Partes duae. ANTE gradum pugnae auctus in athletam scribuntur
 * (distantia, catena longior ...): pugna ipsa eos legit. POST gradum
 * cetera fiunt: falces volantes, turbo, anulus gelidus, linea ignis, et
 * elementa in percussos.
 *
 * Regulae solae, eadem lege ac pugna.h: sola + - * / et radix quadrata.
 * Modis nullis pugna ad bitum eadem manet.
 *
 * CONCURSUS sua sponte fiunt: falx elementa omnia fert; orbis cum falce
 * octo falces mittit; tremor impressio est, ergo tonitrum vocat et per
 * impressionem auctam crescit; catena perpetua omnia iterat.
 *
 * USUS, quoque gradu:
 *   pugna_ictus_ante(&i, &pugna);
 *   pugna_gradi(&pugna, ...);
 *   pugna_ictus_gradi(&i, &pugna, &mores, &elementa, PUGNA_DT);
 *   pugna_elementa_gradi(&elementa, ...);
 */
#ifndef PUGNA_ICTUS_H
#define PUGNA_ICTUS_H

/* <aedilis corpus="lib/pugna_ictus.c"/> */

#include "latina.h"
#include "ictus.h"
#include "pugna.h"
#include "pugna_elementa.h"

#define PUGNA_ICTUS_FALCES     XXIV
#define PUGNA_ICTUS_EVENTUS    XXXII
#define PUGNA_ICTUS_ANULI_TEMPUS   0.35f
#define PUGNA_ICTUS_GYRI_TEMPUS    0.16f
#define PUGNA_ICTUS_CONCUSSIO      0.28f   /* secundae: solum quassum */

nomen structura {
    b32 adest;
    i32 lusor;
    f32 x;
    f32 y;
    f32 z;
    f32 prior_x;                 /* gradu priore: pictor miscet */
    f32 prior_y;
    f32 prior_z;
    f32 ante_x;
    f32 ante_z;
    f32 scala;
    f32 restat;                  /* unitates viae */
    i32 modi;                    /* quibus missa est */
    i32 tactae[PUGNA_VEXILLA];   /* quas iam secuit */
} PugnaIctusFalx;

nomen structura {
    i32 modi;                    /* vocans ponit: vexilla IctusModus */
    b32 percussit;               /* gradu priore */
    i32 ordo;
    i32 gyri;                    /* turbinis residui */
    f32 gyri_tempus;             /* in gyro */
    b32 anulus;
    f32 anuli_tempus;
    f32 anulus_x;
    f32 anulus_y;
    f32 anulus_z;
    i32 anulo_tactae[PUGNA_VEXILLA];
    i32 ignes;                   /* lineae ignis maculae residuae */
    i32 ignis_mora;              /* gradus */
    f32 ignis_x;
    f32 ignis_z;
    f32 ignis_ante_x;
    f32 ignis_ante_z;
    i32 fugae_gradus;
                                 /* pictori sola: */
    f32 vibrat;                  /* secundae ab ictu ipso; ante: < 0 */
    f32 longe;                   /* quousque ictus aut turbo */
    b32 concussio;               /* solum artibus auctum quatitur */
    f32 concussionis_tempus;
    f32 concussionis_radius;
    f32 concussio_x;
    f32 concussio_y;
    f32 concussio_z;
} PugnaIctusLusor;

nomen enumeratio {
    PUGNA_ICTUS_EVENTUS_FALX = I,       /* missa */
    PUGNA_ICTUS_EVENTUS_FALX_SECAT,
    PUGNA_ICTUS_EVENTUS_FALX_FRANGITUR, /* in muro */
    PUGNA_ICTUS_EVENTUS_GYRUS,
    PUGNA_ICTUS_EVENTUS_ANULUS,
    PUGNA_ICTUS_EVENTUS_TONITRUS
} PugnaIctusEventusGenus;

nomen structura {
    PugnaIctusEventusGenus genus;
                       i32 lusor;
                       f32 x;
                       f32 y;
                       f32 z;
} PugnaIctusEventus;

nomen structura {
      PugnaIctusLusor lusores[PUGNA_ATHLETAE];
       PugnaIctusFalx falces[PUGNA_ICTUS_FALCES];
    PugnaIctusEventus eventus[PUGNA_ICTUS_EVENTUS];
                  i32 eventuum;
} PugnaIctus;

/* omnia vacua, etiam modi */
vacuum
pugna_ictus_incipere (
    PugnaIctus* ictus);

/* locus novus: quod volat aut crescit tollitur, modi manent */
vacuum
pugna_ictus_purgare (
    PugnaIctus* ictus);

/* auctus in athletas; elementa non tangit */
vacuum
pugna_ictus_ante (
    constans PugnaIctus* ictus,
                  Pugna* pugna);

/* post pugna_gradi, ante pugna_elementa_gradi. @elementa: NIHIL licet,
 * tunc elementa quiescunt */
vacuum
pugna_ictus_gradi (
              PugnaIctus* ictus,
                   Pugna* pugna,
     constans PugnaMores* mores,
           PugnaElementa* elementa,
                     f32  dt);

/* radius anuli gelidi nunc; 0: nullus */
f32
pugna_ictus_anuli_radius (
    constans PugnaIctusLusor* lusor);

/* volat, crescit aut gyrat aliquid? */
b32
pugna_ictus_vivit (
    constans PugnaIctus* ictus);

#endif /* PUGNA_ICTUS_H */
