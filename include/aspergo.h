/* <aedilis corpus="lib/aspergo.c"/> */
/* aspergo.h - ASPERGO LAPSUUM: nebula et guttae ubi aqua cadit
 *
 * Quisque FONS lapsus unus est: linea ad pedem, versus fluxus,
 * latitudo, altitudo. Ad pedem nebula surgit et guttae resiliunt; a
 * labro guttae cum aqua cadunt. Copia ex latitudine et altitudine.
 * Unde fontes veniant bibliotheca nescit (flumina generata:
 * orbis_lapsus_legere in orbis_taenia.h; ludus alius suos scribit).
 *
 * PROPINQUI soli spirant (ASPERGO_PROCUL), longiores minus; si omnes
 * simul copiam excederent, omnes pari parte minuuntur.
 *
 * DETERMINATA: eaedem vocationes easdem particulas dant.
 *
 * USUS:
 *   aspergo_initiare(&a, piscina);
 *   aspergo_fontes_ponere(&a, fontes, numerus);
 *   quoque quadro:
 *     aspergo_curare(&a, x, z, ventus, ms);
 *     lux.vaporum = aspergo_vapores(&a, vapores, capacitas);
 */

#ifndef ASPERGO_H
#define ASPERGO_H

#include "latina.h"
#include "particulae.h"
#include "statua_pictrix.h"

/* particulae simul vivae */
#define ASPERGO_MAXIMA   STATUA_PICTRIX_VAPORES_MAXIMI
/* ultra hanc distantiam (in plano) fons silet */
#define ASPERGO_PROCUL   110.0f
/* lapsus humilior nihil spargit */
#define ASPERGO_ALTITUDO_MINIMA  0.7f

/* genera particularum */
#define ASPERGO_NEBULA   ZEPHYRUM    /* ad pedem, lente surgit */
#define ASPERGO_GUTTAE   I           /* ad pedem, resiliunt */
#define ASPERGO_LABRUM   II          /* a labro, cadunt */
#define ASPERGO_GENERA   III

nomen structura {
    f32 x;              /* medium PEDIS, ad superficiem aquae */
    f32 y;
    f32 z;
    f32 fluxus_x;       /* quo aqua fluit, longitudinis I */
    f32 fluxus_z;
    f32 latitudo;       /* a ripa ad ripam */
    f32 altitudo;       /* labrum supra pedem */
    f32 proiectum;      /* labrum tantum contra fluxum a pede */
    f32 raritas;        /* 0 nebula plena .. 1 nulla (guttae manent) */
} AspergoFons;

/* campi lecti a vocante, scripti a bibliotheca sola. @particulae
 * NIHIL: aspergo nulla (structura vacua valet, nihil facit) */
nomen structura {
              Particulae* particulae;
    constans AspergoFons* fontes;
                     i32  fontium;
                     i32  sors;
                     i32  picta;          /* quadro ultimo */
                     i32  maxima;
} Aspergo;

/* FALSUM si memoria deficit: aspergo nulla manet */
b32
aspergo_initiare (
    Aspergo* a,
    Piscina* piscina);

/* fontes NON transcribuntur: vivant dum ponuntur alii. NIHIL aut 0:
 * nulli (particulae vivae vitam suam finiunt) */
vacuum
aspergo_fontes_ponere (
                 Aspergo* a,
    constans AspergoFons* fontes,
                     i32  numerus);

/* quoque quadro: circa (@x, @z), locum spectatoris. @ventus: scaenae
 * (flexio herbae). VERUM si particulae vivunt */
b32
aspergo_curare (
    Aspergo* a,
        f32  x,
        f32  z,
        f32  ventus,
        s64  ms);

/* particulae vivae ut vapores pictricis. Redde: numerus scriptorum */
i32
aspergo_vapores (
        Aspergo* a,
    StatuaVapor* vapores,
            i32  capacitas);

#endif /* ASPERGO_H */
