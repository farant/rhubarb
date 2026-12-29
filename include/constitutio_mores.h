/* <aedilis corpus="lib/constitutio_mores.c"/> */
/* constitutio_mores.h - mores moduli in tabulam communem: tabula una
 * et declarat et ligat
 *
 * MOS CUIUSQUE MODULI. Modulus X numeros quos homo temperat in
 * structura XMores tenet et x_mores_ordinarii eam implet; tabulam
 * communem nescit. Modulus alter parvus, x_constitutio, tabulam
 * CONSTANTEM de ConstitutioMos scribit (nomen, locus in structura,
 * fines, gradus, descriptio) et constitutio_mores_instituere semel
 * vocat.
 *
 * VALOR PRAESTITUTUS IN TABULA NON SCRIBITUR: ex structura ipsa
 * legitur, ergo numerus semel solum in codice stat
 * (x_mores_ordinarii) et discrepare non potest.
 *
 * Deinde ludus inter passus constitutio_ligata_scribere vocat: tunc
 * solum structura mutatur.
 *
 * USUS:
 *   hic constans ConstitutioMos MORES[] = {
 *       { "aura.vis", CONSTITUTIO_FRACTUS,
 *         offsetof(AuraMores, vis), "0", "1", "0.05",
 *         "How strong the weather is" } };
 *   constitutio_mores_instituere(tabula, "aura", I, MORES, I,
 *       &mores, &causa);
 *   inter passus: constitutio_ligata_scribere(tabula, FALSUM);
 */

#ifndef CONSTITUTIO_MORES_H
#define CONSTITUTIO_MORES_H

#include "latina.h"
#include "constitutio.h"

/* mos unus. Genera: VERITAS (b32), NUMERUS et FIXUS (s32; i32 quoque
 * si fines eius positivi sunt), FRACTUS
 * (f32) */
nomen structura {
    constans character* titulus;     /* "aura.imber.ventus" */
      ConstitutioGenus  genus;
        memoriae_index  locus;       /* offsetof in structura */
    constans character* minimum;     /* NIHIL: sine fine */
    constans character* maximum;
    constans character* gradus;      /* passus tabellae; NIHIL licet */
    constans character* descriptio;  /* Anglice, linea una */
} ConstitutioMos;

/* modulum instituere, mores declarare, locos structurae ligare.
 * @sedes: structura morum, iam ordinaria; vivat dum tabula. Hic
 * non mutatur.
 * Redde: FALSUM et causa si quid recusatur (genus alienum, valor
 * ordinarius extra fines, nomen pravum) */
b32
constitutio_mores_instituere (
                Constitutio* tabula,
         constans character* possessor,
                        i32  versio,
    constans ConstitutioMos* mores,
                        i32  numerus,
                     vacuum* sedes,
           ConstitutioCausa* causa);

#endif /* CONSTITUTIO_MORES_H */
