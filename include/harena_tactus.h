/* harena_tactus.h - harena SUB DIGITIS: quae bullae quo tempore in vitro
 * stent, et monita quae clavem nominant pro digitis versa
 *
 * Data mera: moderamen_tactile.h bullas ut moderamen verum reddit, ergo
 * ligamina harenae (harena_fenestra.c) eadem manent. Bullae
 * quas moderamen verum non habet: HARENA_TACTUS_ITERUM, _ABITUS.
 */
#ifndef HARENA_TACTUS_H
#define HARENA_TACTUS_H

/* <aedilis nexus="purus"/> - clausura sine regula nexus */
/* <aedilis corpus="lib/harena_tactus.c"/> */

#include "latina.h"
#include "moderamen_tactile.h"

/* ultimae extra: moderamen verum tot bullas non habet */
#define HARENA_TACTUS_ITERUM  (MODERAMEN_BULLAE_OMNES - I)
#define HARENA_TACTUS_ABITUS  (MODERAMEN_BULLAE_OMNES - II)
/* in antro ambulatoris solo, ubi "Characters" non est: eadem ac "Picture"
 * foris (ambulator_tactus.c), quae eam haurit */
#define HARENA_TACTUS_PICTURA (MODERAMEN_BULLAE_OMNES - II)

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
    /* antrum ambulatoris: figura foris electa est, et foras licet */
    HARENA_TACTUS_ANTRUM,        /* ut _LUDUS, sine "Figure" */
    HARENA_TACTUS_EXITUS,        /* idem ad scalam sursum: "Leave" */
    HARENA_TACTUS_PAUSA_ANTRI,
    HARENA_TACTUS_CERTUS,        /* "New run" tacta: cursus servatus
                                  * periret, ergo semel rogatur */
    HARENA_TACTUS_TABELLA,       /* numeri mutandi */
    /* ab hoc usque ad finem: index personarum (harena_electio.h), ubi
     * baculus non videtur */
    HARENA_TACTUS_PERSONAE,
    HARENA_TACTUS_PERSONA_NOVA,  /* linea "nova" electa */
    HARENA_TACTUS_CREATIO,
    HARENA_TACTUS_CREATIO_PRIMA, /* nulla adhuc est: non reditur */
    HARENA_TACTUS_SEPONENDA,
    HARENA_TACTUS_MODI
} HarenaTactusModus;

/* tabula manet; eadem semper eiusdem modi */
constans ModeramenTactileBulla*
harena_tactus_bullae (
    HarenaTactusModus  modus,
                  i32* numerus);

/* quid non videatur: "Throw" ubi nemo iacit (!@iacit), "Hole" dum res
 * empta non est (!@fauces), "Characters" sine indice personarum
 * (!@personae), "Picture" ubi pictura antri propria non est
 * (!@pictura); baculus super tabellas */
i32
harena_tactus_latentes (
    HarenaTactusModus modus,
                  b32 iacit,
                  b32 fauces,
                  b32 personae,
                  b32 pictura);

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
