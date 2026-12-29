/* vorago_oculus.h - OCULUS VORAGINIS: unde pratum spectetur
 *
 * Quo spectet et quam longe ludus tenet (VoragoLudus.oculus_*);
 * inclinatio et campus in moribus sunt. Pictura et sagitta eundem
 * oculum adhibent.
 */

#ifndef VORAGO_OCULUS_H
#define VORAGO_OCULUS_H

/* <aedilis corpus="lib/vorago_oculus.c"/> */

#include "latina.h"
#include "statua_pictura.h"
#include "vorago_mores.h"

/* oculus qui punctum (x, 0, z) ex @distantia spectat */
StatuaOculus
vorago_oculus (
    constans VoragoMores* mores,
                     f32  x,
                     f32  z,
                     f32  distantia);

#endif /* VORAGO_OCULUS_H */
