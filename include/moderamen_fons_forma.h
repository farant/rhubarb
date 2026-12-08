/*
 * moderamen_fons_forma.h - valores platformae in formam lectionis
 *
 * Functiones PURAE quas corpus fontis cuiusque platformae vocat
 * (lib/moderamen_fons_macos.m; postea Windows): numeri fluitantes in
 * integros lectionis, bullae trahentium ex limine NOSTRO, familia ex
 * nomine generis, titulus in mensuram identitatis. Hic sunt ut
 * probentur sine moderamine et ut omnis platforma idem faciat
 * (project-specs/moderamen-spec.md, decreta 10, 11, 14).
 */

#ifndef MODERAMEN_FONS_FORMA_H
#define MODERAMEN_FONS_FORMA_H

/* <aedilis corpus="lib/moderamen_fons_forma.c"/> */

#include "latina.h"
#include "moderamen.h"

/*
 * moderamen_forma_axis - axis baculi: -1 .. 1 in -32767 .. 32767
 *
 * Ad proximum rotundatur; extra fines cogitur; non-numerus et -0
 * nihil dant
 */
s16
moderamen_forma_axis (
    f32 valor);

/*
 * moderamen_forma_trahens - trahens: 0 .. 1 in 0 .. 255
 *
 * Ad proximum rotundatur; extra fines cogitur; non-numerus nihil dat
 */
i8
moderamen_forma_trahens (
    f32 valor);

/*
 * moderamen_forma_bullae - bullas trahentium ex valoribus ponere
 *
 * Bulla trahentis posita est si et solum si valor eius >=
 * MODERAMEN_LIMEN_TRAHENTIS: quod platforma de his duabus bullis
 * dixit deletur (macOS trahentem "pressum" ad 0.005 nuntiat).
 * Bullae ceterae non mutantur.
 *
 * Redde: bullae correctae
 */
i32
moderamen_forma_bullae (
    i32 bullae,
     i8 trahens_sinister,
     i8 trahens_dexter);

/*
 * moderamen_forma_familia - familia ex nomine generis platformae
 *
 * @genus: chorda C ut platforma dat ("Xbox One", "DualSense",
 *         "Switch Pro Controller"); litterae magnae et parvae idem
 *
 * Redde: XBOX si "xbox" continet; PLAYSTATION si "dualshock",
 * "dualsense" aut "playstation"; NINTENDO si "switch", "joy-con" aut
 * "nintendo"; IGNOTA si NIHIL aut vacuum; aliter ALIA
 */
ModeramenFamilia
moderamen_forma_familia (
    constans character* genus);

/*
 * moderamen_forma_titulus - titulum in mensuram identitatis ponere
 *
 * @fons:    chorda C (UTF-8) ut platforma dat; NIHIL = vacuus
 * @titulus: MODERAMEN_TITULI_MAXIMI octeti; toti scribuntur (reliqui
 *           nihil)
 *
 * Titulus longior truncatur, numquam in media littera UTF-8.
 *
 * Redde: longitudo tituli in octetis
 */
i32
moderamen_forma_titulus (
    constans character* fons,
             character* titulus);

#endif /* MODERAMEN_FONS_FORMA_H */
