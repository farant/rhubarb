/*
 * moderamen_stml.h - ModeramenCaptum[] <-> STML: plagulae inscriptae
 *
 * Plagula tenet quod fons tradidit, ANTE sedes et ante zonam mortuam
 * (project-specs/moderamen-spec.md, decretum 19): lecta et per
 * moderamen_accipere ducta, sedes, anulum et zonam exercet sine
 * moderamine ullo.
 *
 *   <moderamen_index>
 *     <captum genus="conexa" tempus="0" manubrium="0" familia="xbox"
 *             titulus="Xbox Wireless Controller" bullae="0"
 *             sinister_x="0" sinister_y="0" dexter_x="0" dexter_y="0"
 *             trahens_sinister="0" trahens_dexter="0"/>
 *     <captum genus="mutata" tempus="16" manubrium="0" bullae="1"
 *             sinister_x="0" sinister_y="-1234" dexter_x="0"
 *             dexter_y="0" trahens_sinister="0" trahens_dexter="255"/>
 *     <captum genus="seiuncta" tempus="900" manubrium="0"/>
 *   </moderamen_index>
 *
 * genus: conexa, mutata, seiuncta. familia: ignota, xbox,
 * playstation, nintendo, alia. Lectio (VII attributa) in conexa et
 * mutata TOTA; in seiuncta nulla. signum (numerus LXIV bitorum
 * signatus) solum si moderamen signum stabile habet. titulus vacuus
 * omittitur (STML valorem vacuum non fert). In titulo '%', '"' et
 * octeti regiminis ut %XX scribuntur.
 *
 * SECRETUM: bibliotheca signum ut datum scribit. Numeri seriales et
 * inscriptiones Bluetooth numquam in plagulam eunt; instrumentum
 * quod inscribit signa numeris parvis (I, II ...) substituit.
 *
 * LECTOR RECUSAT TOTUM (NIHIL, numquam dimidia plagula): textum qui
 * STML non est; radicem aliam; elementum aliud quam <captum>; genus
 * aut familiam ignotam; attributum necessarium absens aut non
 * numericum; baculum extra -32767 .. 32767; trahentem extra 0 ..
 * 255; titulum longiorem quam MODERAMEN_TITULI_MAXIMI aut male
 * scriptum. Attributa ignota praetereuntur.
 */

#ifndef MODERAMEN_STML_H
#define MODERAMEN_STML_H

/* <aedilis corpus="lib/moderamen_stml.c"/> */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "internamentum.h"
#include "moderamen.h"
#include "moderamen_introitus.h"

/* Redde: plagula; chorda vacua si captum genus ignotum habet */
chorda
moderamen_scribere_stml (
           constans Xar* capta,   /* Xar de ModeramenCaptum */
                Piscina* piscina,
    InternamentumChorda* intern,
                    b32  pulchrum);

/* Redde: Xar de ModeramenCaptum (fortasse vacuum); NIHIL si plagula
 * recusata */
Xar*
moderamen_legere_stml (
     constans character* cstr,
                Piscina* piscina,
    InternamentumChorda* intern);

#endif /* MODERAMEN_STML_H */
