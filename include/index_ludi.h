/* index_ludi.h - INDICES LUDI: titulus, pausa, mores, servata ut
 * paginae linearum
 *
 * Pagina una = series linearum: bulla (agit), valor (sinistrorsum et
 * dextrorsum mutatur), scriptum (legitur solum). Claves, moderamen et
 * mus eadem reddunt: IUSSUM, numerus quem ludus ipse lineae dedit.
 * Quid iussum faciat ludus dicit; pagina altera eadem structura denuo
 * impleta est.
 *
 * PURUM: nec fenestram nec pictricem tangit. Mus in pixelis TABULAE
 * exspectatur (cursus_ludi_punctum_tabulae vertit).
 *
 * LIGAMINA in tabula ludi ipsius stant, per INDEX_LUDI_LIGAMINA; ludus
 * actionibus INDEX_ACTIONES locum relinquit. Eadem clavis et ludo et
 * indici servire potest: transitu quoque index_ludi_ictus_devorare
 * vocetur, ne ictus unus bis agat.
 *
 * USUS:
 *   enumeratio { ACTIO_SALIT, ACTIO_INDICIS,
 *                ACTIONES = ACTIO_INDICIS + INDEX_ACTIONES };
 *   Ligamen T[] = { ..., INDEX_LUDI_LIGAMINA(ACTIO_INDICIS) };
 *   index_ludi_incipere(&p, "Paused", IUSSUM_PERGE);
 *   (vacuum)index_ludi_bullam(&p, IUSSUM_PERGE, "Go on");
 *   quoque quadro:  e = index_ludi_curare(&p, &ligamina,
 *                       ACTIO_INDICIS, ms);
 *                   si (e.iussum == IUSSUM_PERGE) ...
 *   in pictura:     index_ludi_pingere(&p, tabula, piscina);
 */

#ifndef INDEX_LUDI_H
#define INDEX_LUDI_H

/* <aedilis corpus="lib/index_ludi.c"/> */

#include "latina.h"
#include "ligamina.h"
#include "piscina.h"
#include "tabula_pixelorum.h"

#define INDEX_LUDI_LATITUDO  320u     /* tabula in quam pingitur */
#define INDEX_LUDI_ALTITUDO  180u
#define INDEX_LUDI_LINEAE    XXXII
#define INDEX_LUDI_VISAE     VIII     /* ceterae volvendo */
#define INDEX_LUDI_TEXTUS    LXIV

/* actiones indicis, numeratae ab actione prima quam ludus dat */
#define INDEX_SURSUM        ZEPHYRUM
#define INDEX_DEORSUM       I
#define INDEX_SINISTRORSUM  II
#define INDEX_DEXTRORSUM    III
#define INDEX_ELIGERE       IV
#define INDEX_REDIRE        V
#define INDEX_ACTIONES      VI

/* claves, crux et baculus moderaminis, bullae A et B */
#define INDEX_LUDI_LIGAMINA(p) \
    { (p) + INDEX_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM }, \
    { (p) + INDEX_SURSUM, LIGAMEN_RUNA, 'w' }, \
    { (p) + INDEX_SURSUM, LIGAMEN_BULLA, \
      MODERAMEN_BULLA_CRUX_SURSUM }, \
    { (p) + INDEX_SURSUM, LIGAMEN_BACULUS_SURSUM, 50u }, \
    { (p) + INDEX_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM }, \
    { (p) + INDEX_DEORSUM, LIGAMEN_RUNA, 's' }, \
    { (p) + INDEX_DEORSUM, LIGAMEN_BULLA, \
      MODERAMEN_BULLA_CRUX_DEORSUM }, \
    { (p) + INDEX_DEORSUM, LIGAMEN_BACULUS_DEORSUM, 50u }, \
    { (p) + INDEX_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER }, \
    { (p) + INDEX_SINISTRORSUM, LIGAMEN_RUNA, 'a' }, \
    { (p) + INDEX_SINISTRORSUM, LIGAMEN_BULLA, \
      MODERAMEN_BULLA_CRUX_SINISTRA }, \
    { (p) + INDEX_SINISTRORSUM, LIGAMEN_BACULUS_SINISTRORSUM, 50u }, \
    { (p) + INDEX_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER }, \
    { (p) + INDEX_DEXTRORSUM, LIGAMEN_RUNA, 'd' }, \
    { (p) + INDEX_DEXTRORSUM, LIGAMEN_BULLA, \
      MODERAMEN_BULLA_CRUX_DEXTRA }, \
    { (p) + INDEX_DEXTRORSUM, LIGAMEN_BACULUS_DEXTRORSUM, 50u }, \
    { (p) + INDEX_ELIGERE, LIGAMEN_CLAVIS, CLAVIS_REDITUS }, \
    { (p) + INDEX_ELIGERE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM }, \
    { (p) + INDEX_ELIGERE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA }, \
    { (p) + INDEX_REDIRE, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM }, \
    { (p) + INDEX_REDIRE, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA }

nomen enumeratio {
    INDEX_LINEA_BULLA = ZEPHYRUM,
    INDEX_LINEA_VALOR,
    INDEX_LINEA_SCRIPTUM      /* cursor eam transit */
} IndexLineaGenus;

nomen structura {
    IndexLineaGenus genus;
                i32 iussum;
          character textus[INDEX_LUDI_TEXTUS];
          character valor[INDEX_LUDI_TEXTUS];
} IndexLinea;

/* campi legendi; per functiones mutantur */
nomen structura {
     character titulus[INDEX_LUDI_TEXTUS];
    IndexLinea lineae[INDEX_LUDI_LINEAE];
           i32 numerus;
           i32 electa;
           i32 prima;        /* linea summa visa */
           i32 pressa;       /* sub mure, + I; ZEPHYRUM: nulla */
           i32 redeundi;     /* iussum cum homo redire vult */
           i32 iterata;      /* actio tenta + I */
           s64 mora;         /* ms ad iterationem proximam */
} IndexLudi;

/* iussum ZEPHYRUM: nihil actum. directio: -1 aut 1 si valor mutetur */
nomen structura {
    i32 iussum;
    s32 directio;
} IndexEventus;

/* pagina nova et vacua. @redeundi: iussum cum homo redire vult
 * (Escape, B); ZEPHYRUM: redire non licet */
vacuum
index_ludi_incipere (
             IndexLudi* p,
    constans character* titulus,
                   i32  redeundi);

/* lineam addere; textus nimius praeciditur. FALSUM: pagina plena.
 * @iussum ab I */
b32
index_ludi_bullam (
             IndexLudi* p,
                   i32  iussum,
    constans character* textus);

b32
index_ludi_valorem (
             IndexLudi* p,
                   i32  iussum,
    constans character* textus,
    constans character* valor);

b32
index_ludi_scriptum (
             IndexLudi* p,
    constans character* textus);

/* cursorem in lineam @iussi ponere (pagina denuo impleta); ignotum:
 * manet */
vacuum
index_ludi_eligere (
    IndexLudi* p,
          i32  iussum);

/* claves et moderamen, semel per quadrum; @prima: actio ludi cui
 * INDEX_SURSUM respondet. Directio tenta iteratur */
IndexEventus
index_ludi_curare (
    IndexLudi* p,
     Ligamina* ligamina,
          i32  prima,
          s64  ms);

/* lineam cuius textus ab @textu incipit premere (probationes); valor
 * gradu uno crescit. iussum ZEPHYRUM: linea talis deest */
IndexEventus
index_ludi_petere (
             IndexLudi* p,
    constans character* textus);

/* mus in pixelis tabulae: motus eligit; bulla agit si in EADEM linea
 * premitur et solvitur */
vacuum
index_ludi_murem_movere (
    IndexLudi* p,
          s32  x,
          s32  y);

vacuum
index_ludi_murem_premere (
    IndexLudi* p,
          s32  x,
          s32  y);

IndexEventus
index_ludi_murem_solvere (
    IndexLudi* p,
          s32  x,
          s32  y);

/* inter indicem et ludum: ictus nondum lecti pereunt, claves tentae
 * manent */
vacuum
index_ludi_ictus_devorare (
    Ligamina* ligamina);

/* scena sub indice obscuratur; tabula INDEX_LUDI_LATITUDO x _ALTITUDO,
 * deinde pictrix_tabulam_pingere(.., VERUM) */
vacuum
index_ludi_pingere (
    constans IndexLudi* p,
       TabulaPixelorum* tabula,
               Piscina* piscina);

#endif /* INDEX_LUDI_H */
