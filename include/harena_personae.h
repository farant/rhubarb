/* harena_personae.h - athletae qui eligi possunt: titulus optionis,
 * titulus legendus, statua, portata solita
 */
#ifndef HARENA_PERSONAE_H
#define HARENA_PERSONAE_H

/* <aedilis corpus="lib/harena_personae.c"/> */

#include "latina.h"

#define HARENAE_PERSONAE  VII

nomen structura {
    constans character* titulus;       /* -persona fox */
    constans character* monstrandus;   /* in ludo, Anglice */
    constans character* via;           /* in collectione harenae */
                   f32  portata;       /* ad vulpem addita */
} HarenaPersona;

/* NIHIL si @index >= HARENAE_PERSONAE */
constans HarenaPersona*
harena_persona (
    i32 index);

/* index personae; HARENAE_PERSONAE si titulus ignotus */
i32
harena_personam_invenire (
    constans character* titulus);

#endif /* HARENA_PERSONAE_H */
