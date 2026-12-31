/* <aedilis corpus="lib/fumarium.c"/> */
/* fumarium.h - FUMUS E FUMARIIS: nebulae lentae quae surgunt et cum
 * vento abeunt
 *
 * Quisque FONS os fumarii unum est, cum vi ignis quam vocans quolibet
 * tempore mutat (0: nihil exit; fumus iam natus vitam suam finit). Quis
 * quando ardeat bibliotheca nescit (munia.h: munia_ignis).
 *
 * PROPINQUI soli fumant (FUMARIUM_PROCUL); si omnes simul copiam
 * excederent, omnes pari parte minuuntur.
 *
 * DETERMINATUM: eaedem vocationes easdem particulas dant.
 *
 * USUS:
 *   fumarium_initiare(&f, piscina);
 *   fumarium_fontes_ponere(&f, fontes, numerus);
 *   quoque quadro:
 *     fontes[k].vis = ...;
 *     fumarium_curare(&f, x, z, ventus, ms);
 *     lux.vaporum = fumarium_vapores(&f, vapores, capacitas);
 */

#ifndef FUMARIUM_H
#define FUMARIUM_H

#include "latina.h"
#include "particulae.h"
#include "statua_pictrix.h"

/* particulae simul vivae */
#define FUMARIUM_MAXIMA  1024
/* ultra hanc distantiam (in plano) fumarium silet */
#define FUMARIUM_PROCUL  420.0f

nomen structura {
    f32 x;              /* os fumarii */
    f32 y;
    f32 z;
    f32 vis;            /* 0 frigidum .. 1 ignis plenus */
} FumariumFons;

/* campi lecti a vocante, scripti a bibliotheca sola. @particulae
 * NIHIL: fumus nullus (structura vacua valet, nihil facit) */
nomen structura {
               Particulae* particulae;
    constans FumariumFons* fontes;
                      i32  fontium;
                      i32  sors;
                      i32  ardentes;       /* quadro ultimo */
                      i32  picta;
                      i32  maxima;
} Fumarium;

/* FALSUM si memoria deficit: fumus nullus manet */
b32
fumarium_initiare (
    Fumarium* f,
     Piscina* piscina);

/* fontes NON transcribuntur: vivant dum ponuntur alii */
vacuum
fumarium_fontes_ponere (
                 Fumarium* f,
    constans FumariumFons* fontes,
                      i32  numerus);

/* quoque quadro: circa (@x, @z), locum spectatoris. @ventus: scaenae
 * (flexio herbae). VERUM si particulae vivunt */
b32
fumarium_curare (
    Fumarium* f,
         f32  x,
         f32  z,
         f32  ventus,
         s64  ms);

/* particulae vivae ut vapores pictricis. Redde: numerus scriptorum */
i32
fumarium_vapores (
       Fumarium* f,
    StatuaVapor* vapores,
            i32  capacitas);

#endif /* FUMARIUM_H */
