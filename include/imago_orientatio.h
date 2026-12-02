/* imago_orientatio.h - octo orientationes EXIF ut copiae pixelorum
 * exactae (imago_photographica pars II)
 *
 * Grex dihedralis rectanguli (valores EXIF Orientation):
 *   I    identitas
 *   II   speculum horizontale
 *   III  rotatio CLXXX
 *   IV   speculum verticale
 *   V    transpositio
 *   VI   rotatio XC dextrorsum ad videndum
 *   VII  transversio
 *   VIII rotatio XC sinistrorsum ad videndum
 * V-VIII latitudinem et altitudinem permutant. Copiae solae, nullum
 * resamplum.
 *
 * SEDES: non in imago_opus, cuius caput imago.h includit
 * (decodificatores trahit); hic solum imago_typus.h - orientare volens
 * decodificatorem non trahit (spec III).
 *
 * USUS:
 *   Imago erecta = imago_orientare(&imago, exif.orientatio, piscina);
 */
#ifndef IMAGO_ORIENTATIO_H
#define IMAGO_ORIENTATIO_H

#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"

/* <aedilis corpus="lib/imago_orientatio.c"/> */

/*
 * imago_orientare - imaginem novam erectam reddere
 *
 * orientatio extra I..VIII ut I (copia). Pixela in piscina. Latus 0:
 * magnitudo permutata, pixela NIHIL. Memoria deficiens (aut fons sine
 * pixelis): 0x0, pixela NIHIL.
 */
Imago
imago_orientare (
    constans Imago* fons,
               i32  orientatio,
           Piscina* piscina);

/*
 * imago_orientationes_componere - orientatio aequalis 'prima' deinde
 * 'secunda' applicatis: orientare(orientare(I, prima), secunda) ==
 * orientare(I, componere(prima, secunda)).
 */
i32
imago_orientationes_componere (
    i32 prima,
    i32 secunda);

#endif /* IMAGO_ORIENTATIO_H */
