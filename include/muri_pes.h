/*
 * muri_pes.h - PES muri in clivo
 *
 * Ordines librati manent; lapis quisque ibi incipit ubi humus eum
 * tangit. Lapides imi ad clivum secantur, paulo infra humum
 * (MuriPes.mersio): nulla rima sub eis patet, nullus in aere pendet,
 * et infra eos nihil pingitur. Humus per murum quoque mutatur (domus
 * murus sustinens est): stratum quodque suam habet. Probatum ad
 * clivum 3.5 (altitudo per unitatem); in clivo arduo vocans ordines
 * tot det ut murus humum altissimam superet.
 *
 * Praecepta: MuriPraecepta.pes; omnia 0: murus ut sine his.
 */

#ifndef MURI_PES_H
#define MURI_PES_H

/* <aedilis corpus="lib/muri_pes.c"/> */

#include "latina.h"
#include "muri.h"
#include "muri_arcus.h"
#include "piscina.h"

/* humus sub linea @linea (0 facies exterior .. III interior), in s
 * viae totius; muri sine pede: imum infinitum */
f64
muri_humus (
    constans Murus* m,
               s32  linea,
               f64  s);

/* humus infima sub strato inter s0 et s1 */
f64
muri_humus_infima (
    constans Murus* m,
               s32  stratum,
               f64  s0,
               f64  s1);

/* a muri_struere: altitudines humi secundum viam legere. FALSUM si
 * memoria deficit aut humus non finita est */
b32
muri_humum_legere (
                   Piscina* piscina,
                     Murus* m,
    constans MuriPraecepta* praecepta,
              MuriAltitudo  altitudo,
                    vacuum* datum);

/* a muri_arcus_ponere, sectionibus iam positis: status et formae
 * lapidum qui humum tangunt */
vacuum
muri_pedem_ponere (
    Murus* m);

/* a muri_lapidis_partes: partem ad humum secare; vertices 0 si tota
 * infra iacet */
vacuum
muri_partem_ad_humum (
    constans Murus* m,
               s32  stratum,
          MuriPars* pars);

#endif /* MURI_PES_H */
