/* harena_tactus.h - harena SUB DIGITIS: quae bullae quo tempore in vitro
 * stent, et monita quae clavem nominant pro digitis versa
 *
 * Data mera: moderamen_tactile.h bullas ut moderamen verum reddit, ergo
 * ligamina harenae (harena_fenestra.c) eadem manent. Bulla quam
 * moderamen verum non habet: HARENA_TACTUS_ITERUM.
 */
#ifndef HARENA_TACTUS_H
#define HARENA_TACTUS_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/harena_tactus.c"/> */

#include "latina.h"
#include "moderamen_tactile.h"

/* ultima extra: moderamen verum tot bullas non habet */
#define HARENA_TACTUS_ITERUM  (MODERAMEN_BULLAE_OMNES - I)

nomen enumeratio {
    HARENA_TACTUS_LUDUS = ZEPHYRUM,
    HARENA_TACTUS_CIRCUS,        /* agit, sistit, labitur */
    HARENA_TACTUS_SALTUS,        /* a latere: salit et fugit */
    HARENA_TACTUS_VIA,           /* in carro: salit solum */
    HARENA_TACTUS_FORAMEN,       /* foramen est: baculus solus */
    HARENA_TACTUS_FURTUM,        /* rapulum: capit, pipit, cantat */
    HARENA_TACTUS_MACHINA,       /* idem iuxta machinam: accendit */
    HARENA_TACTUS_ONUS,          /* idem rem trahens: deponit */
    HARENA_TACTUS_ELECTIO,       /* chartae ipsae tanguntur */
    HARENA_TACTUS_CASUS,         /* lusor cecidit: ictus solus pergit,
                                  * etiam ubi nemo ferit */
    HARENA_TACTUS_SERMO,         /* scaena loquitur */
    HARENA_TACTUS_ARBOR,         /* tabella artium */
    HARENA_TACTUS_PAUSA,
    HARENA_TACTUS_CERTUS,        /* "New run" tacta: cursus servatus
                                  * periret, ergo semel rogatur */
    HARENA_TACTUS_TABELLA,       /* numeri mutandi */
    HARENA_TACTUS_MODI
} HarenaTactusModus;

/* tabula manet; eadem semper eiusdem modi */
constans ModeramenTactileBulla*
harena_tactus_bullae (
    HarenaTactusModus  modus,
                  i32* numerus);

/* quid non videatur: "Throw" ubi nemo iacit (!@iacit), "Hole" dum res
 * empta non est (!@fauces); baculus super
 * tabellam artium */
i32
harena_tactus_latentes (
    HarenaTactusModus modus,
                  b32 iacit,
                  b32 fauces);

/* monitum pro digitis; @textus ipse si clavem non nominat. Vacuum: in
 * vitro nihil dicendum est */
constans character*
harena_tactus_textus (
    constans character* textus);

/* monitum @k quod vertitur; NIHIL post ultimum */
constans character*
harena_tactus_monitum (
    i32 k);

#endif /* HARENA_TACTUS_H */
