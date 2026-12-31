/* vorago_caverna.h - CAVERNA: quo cadant quae foramen devoravit
 *
 * Campo perfecto res omnes, eo ordine quo devoratae sunt, in antrum
 * conicum cadunt et acervum faciunt. Mundus ALTER est (corpora.h, leges
 * eaedem), numquam structus antequam opus est; ludus finitus non
 * tangitur.
 *
 * Res paulatim cadunt: proxima cum locus eius liber est. Sic nec plures
 * simul vigilant quam necesse est, nec in eodem loco duae nascuntur.
 *
 * LAPIDES murorum plures sunt quam quos gradus celer ferat: ex eis
 * VORAGO_CAVERNAE_LAPIDES cadunt, per ordinem aequaliter electi. Res
 * ceterae omnes cadunt.
 *
 * USUS:
 *   vorago_caverna_creare(&caverna, &ludus, piscina);
 *   quoque gradu: vorago_caverna_gradi(&caverna, NIHIL);
 */

#ifndef VORAGO_CAVERNA_H
#define VORAGO_CAVERNA_H

/* <aedilis corpus="lib/vorago_caverna.c"/> */

#include "latina.h"
#include "corpora.h"
#include "opifices.h"
#include "piscina.h"
#include "sors.h"
#include "vorago_campus.h"
#include "vorago_ludus.h"

#define VORAGO_CAVERNAE_LATERA  XVI
#define VORAGO_CAVERNAE_LAPIDES 400u

nomen structura {
    constans VoragoCampus* campus;
            CorporaMundus* mundus;
         CorporaManubrium  corpora[VORAGO_RES_MAXIMAE];   /* index: res;
                                      * nondum missa: nullum */
                      i32 ordo[VORAGO_RES_MAXIMAE];
                      i32 numerus;
                      i32 missa;        /* ex ordine */
                      i32 morae;        /* gradus usque ad proximam */
                      i32 gradus;
                     Sors sors;
                      f32 radius;       /* fundi, in angulis */
                      f32 altitudo;     /* parietum */
                      f32 culmen;       /* acervi, circiter */
} VoragoCaverna;

/* @ludus: quae devoraverit; campus eius et @piscina vivant dum caverna.
 * FALSUM si memoria deficit */
b32
vorago_caverna_creare (
           VoragoCaverna* caverna,
    constans VoragoLudus* ludus,
                 Piscina* piscina);

vacuum
vorago_caverna_gradi (
    VoragoCaverna* caverna,
         Opifices* opifices);

/* omnia ceciderunt et iacent */
b32
vorago_caverna_quiescit (
    constans VoragoCaverna* caverna);

/* anguli parietis: @k-tus lateris, in altitudine @y */
StereometriaVector
vorago_cavernae_angulus (
    constans VoragoCaverna* caverna,
                       i32  k,
                       f32  y);

i32
vorago_caverna_sigillum (
    constans VoragoCaverna* caverna);

#endif /* VORAGO_CAVERNA_H */
