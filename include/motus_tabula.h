/* motus_tabula.h - TABULA MOTUS: motus in pictura una, ut sine pagina
 * videatur
 *
 * Quadra aequa intervallo ab initio ad finem; ordo summus a latere
 * sinistro figurae, ordo secundus a fronte. Ossa supra corpus: sinistra
 * caerulea, dextra fulva. Linea imma solum est. Quadrum margine rubro
 * cinctum vitium iudicis continet.
 *
 * USUS:
 *   motus_tabulam_pingere(&imago, &acta, vitia, numerus, piscina);
 */
#ifndef MOTUS_TABULA_H
#define MOTUS_TABULA_H

/* <aedilis corpus="lib/motus_tabula.c"/> */

#include "latina.h"
#include "imago_typus.h"
#include "motus_acta.h"
#include "motus_iudex.h"
#include "piscina.h"

#define MOTUS_TABULAE_COLUMNAE   VIII
#define MOTUS_TABULAE_LATITUDO   CLX    /* cellae */
#define MOTUS_TABULAE_ALTITUDO   CC
#define MOTUS_TABULAE_ORDINES    II

/* tempus columnae, secundis */
f32
motus_tabulae_tempus (
    constans MotusActa* acta,
                   i32  columna);

/* pictura COLUMNAE * LATITUDO x ORDINES * ALTITUDO. FALSUM: memoria */
b32
motus_tabulam_pingere (
                   Imago* exitus,
      constans MotusActa* acta,
    constans MotusVitium* vitia,
                     i32  vitiorum,
                 Piscina* piscina);

#endif /* MOTUS_TABULA_H */
