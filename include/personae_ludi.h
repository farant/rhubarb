/* personae_ludi.h - athletae qui eligi possunt: titulus optionis,
 * titulus legendus, statua, portata solita
 */
#ifndef PERSONAE_LUDI_H
#define PERSONAE_LUDI_H

/* <aedilis corpus="lib/personae_ludi.c"/> */

#include "latina.h"

#define PERSONAE_LUDI  VIII

nomen structura {
    constans character* titulus;       /* -persona fox */
    constans character* monstrandus;   /* in ludo, Anglice */
    constans character* via;           /* in collectione harenae */
                   f32  portata;       /* ad vulpem addita */
    constans character* statua;        /* in volumine mundi */
} PersonaLudi;

/* NIHIL si @index >= PERSONAE_LUDI */
constans PersonaLudi*
persona_ludi (
    i32 index);

/* index personae; PERSONAE_LUDI si titulus ignotus. Tituli "vulpes",
 * "procyon", "fungus" figuras domi factas nominabant dum iuxta emptas
 * probabantur: in servatis et actis manent, easdem figuras dant */
i32
personam_ludi_invenire (
    constans character* titulus);

/* nomina quae personae novae dari possunt, Anglice */
#define PERSONARUM_NOMINA  XXXIX

/* NIHIL si @index >= PERSONARUM_NOMINA */
constans character*
nomen_personae (
    i32 index);

#endif /* PERSONAE_LUDI_H */
