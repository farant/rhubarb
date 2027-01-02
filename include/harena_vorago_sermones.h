/* harena_vorago_sermones.h - QUID CREATURAE IN SOLO VORAGINIS DICANT:
 * tabula sola
 *
 * Sententiam addere: linea una in lib/harena_vorago_sermones.c. '|'
 * lineam bullae dividit, linea quaeque litterarum
 * HARENA_SERMONIS_LITTERAE ad summum. Iocosa et mitia: pueri legunt.
 */
#ifndef HARENA_VORAGO_SERMONES_H
#define HARENA_VORAGO_SERMONES_H

/* <aedilis corpus="lib/harena_vorago_sermones.c"/> */

#include "latina.h"
#include "sermones.h"

#define HARENA_SERMONIS_LITTERAE  XVI

/* quis */
#define HARENA_LOQUITUR_SPORA     0x01u
#define HARENA_LOQUITUR_LIMAX     0x02u
#define HARENA_LOQUITUR_LAPIDEUS  0x04u
#define HARENA_LOQUITUR_TRUX      0x08u

/* quando */
#define HARENA_QUANDO_CONVIVIUM   0x01u    /* cenaculum et aula eius */
#define HARENA_QUANDO_OFFICINA    0x02u    /* alchemistae */
#define HARENA_QUANDO_CAMERA      0x04u
#define HARENA_QUANDO_AULA        0x08u
#define HARENA_QUANDO_MENSA       0x10u    /* foramen adhuc in mensa */
#define HARENA_QUANDO_PARVUM      0x20u
#define HARENA_QUANDO_INGENS      0x40u
#define HARENA_QUANDO_SOLUS       0x80u    /* nemo parvus superest */

#define HARENA_QUANDO_LUDUS       0x100u   /* castellum in mensa */

/* causae: HarenaVoxCausa; res: HarenaResGenus */
constans Sermo*
harena_vorago_sermones (
    i32* numerus);

#endif /* HARENA_VORAGO_SERMONES_H */
