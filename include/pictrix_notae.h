/* pictrix_notae.h - quid pictrix in commentarium (commentarius.h)
 * notet, commune omnibus machinis
 *
 * Solum lib/pictrix_*.c et .m haec vocant; ludus
 * pictrix_commentarium_ponere et pictrix_horologium_nominare.
 *
 *   missa          octeti in chartam: magna (PICTRIX_NOTAE_MAGNUM)
 *                  spatium proprium habent, parva semel per quadrum
 *                  summantur, ne anulum impleant
 *   umbratores     versio umbratoris: spatium
 *   schirmum       praesentatio: exspectatio
 *   transitus      responsa horologiorum, ad quadrum suum
 */
/* <aedilis corpus="lib/pictrix_notae.c"/> */
#ifndef PICTRIX_NOTAE_H
#define PICTRIX_NOTAE_H

#include "latina.h"
#include "commentarius.h"

#define PICTRIX_NOTAE_MAGNUM  (LXIV * MXXIV)   /* octeti */
#define PICTRIX_NOTAE_LOCI    XVI

nomen structura {
             Commentarius* commentarius;    /* aut NIHIL */
         CommentariiLinea* linea;
                character  nomina[PICTRIX_NOTAE_LOCI][LXIV];
       constans character* tituli[PICTRIX_NOTAE_LOCI];
                      i32  parvorum;        /* hoc quadro */
                      i32  parvi_octeti;
     CommentariiTransitus  transitus[PICTRIX_NOTAE_LOCI];
                      i32  transituum;
} PictrixNotae;

vacuum
pictrix_notae_ponere (
    PictrixNotae* n,
    Commentarius* c);

/* ordo indifferens est: loci ante commentarium positum nominari
 * possunt */
vacuum
pictrix_notae_nominare (
          PictrixNotae* n,
                   i32  locus,
    constans character* titulus);

constans character*
pictrix_notae_titulus (
    constans PictrixNotae* n,
                      i32  locus);

/* circa missum unum; @titulus litterae constantes */
vacuum
pictrix_notae_mittere (
          PictrixNotae* n,
    constans character* titulus,
                   i32  octeti);

vacuum
pictrix_notae_missum (
    PictrixNotae* n,
             i32  octeti);

/* ante praesentationem: parva missa quadri huius */
vacuum
pictrix_notae_quadrum_finire (
    PictrixNotae* n);

/* responsa quadri unius: singula addere, deinde claudere. Tempora ut
 * in CommentariiTransitus */
vacuum
pictrix_notae_transitum_addere (
    PictrixNotae* n,
             i32  locus,
             i64  submissio,
             i64  initium,
             i64  finis);

vacuum
pictrix_notae_transitus_claudere (
    PictrixNotae* n,
             i32  quadrum);

#endif /* PICTRIX_NOTAE_H */
