/* <aedilis corpus="lib/cadentia_constitutio.c"/> */
/* cadentia_constitutio.h - mores rerum cadentium in tabula communi:
 * nomina, fines, descriptiones, et nexus ad CadentiaMores (exemplum:
 * aura_constitutio.h)
 *
 * Quantum cadat aura decernit ("aura.nix.praecipitatio"); hic dicitur
 * quomodo cadat ("cadentia.nix.casus").
 *
 * USUS:
 *   mores = cadentia_mores_ordinarii();
 *   cadentia_constitutio_instituere(tabula, &mores, &causa);
 *   inter passus: constitutio_ligata_scribere(tabula, FALSUM);
 */

#ifndef CADENTIA_CONSTITUTIO_H
#define CADENTIA_CONSTITUTIO_H

#include "latina.h"
#include "cadentia.h"
#include "constitutio.h"

/* modulum "cadentia" instituere et @mores ligare. @mores ordinarii
 * sint (cadentia_mores_ordinarii): valores praestituti inde leguntur;
 * vivant dum tabula */
b32
cadentia_constitutio_instituere (
         Constitutio* tabula,
       CadentiaMores* mores,
    ConstitutioCausa* causa);

#endif /* CADENTIA_CONSTITUTIO_H */
