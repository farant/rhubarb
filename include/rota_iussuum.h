/* rota_iussuum.h - ROTA IUSSUUM: iussa rara in orbe, uno digito electa
 *
 * Homo bullam tenet, baculo (aut mure, aut sagittis) ad iussum
 * inclinat, bullam solvit: iussum fit. In medio solvere nihil facit.
 * Bulla breviter tacta rotam FIXAM relinquit: tum inclinare et
 * confirmare oportet (qui tenere non potest, sic ludit).
 *
 * Iussa a vocante dantur, quotiens aperitur: titulus, icon, causa cur
 * nunc non liceat (NIHIL: licet) et numerus actionis. Quid actio
 * faciat rota nescit; nec claves nec bullas nec picturam tangit
 * (rota_iussuum_pictura.h pingit).
 *
 * Primum iussum sursum stat, cetera secundum horologium.
 *
 * USUS:
 *   rota_vacare(&r);
 *   rota_addere(&r, "Camp", ICON, NIHIL, ACTIO_CASTRA);
 *   rota_addere(&r, "Map", ICON, "Only on the island", ACTIO_CHARTA);
 *   rota_aperire(&r);
 *   quoque quadro: rota_dirigere(&r, x, y); rota_promovere(&r, ms);
 *   bulla soluta: actio = rota_solvere(&r);  ROTA_NULLA: nihil fit
 */
#ifndef ROTA_IUSSUUM_H
#define ROTA_IUSSUUM_H

/* <aedilis corpus="lib/rota_iussuum.c"/> */

#include "latina.h"

#define ROTAE_IUSSA_MAXIMA  VIII
#define ROTAE_ICONIS_LATUS  XVI
#define ROTA_NULLA          (-1)

nomen structura {
    constans character*           titulus;
    /* XVI lineae XVI litterarum: '#' lucet, 'o' dimidia, cetera
     * vacant; NIHIL: sine icone */
    constans character* constans* icon;
    constans character*           negatio;   /* cur non liceat; NIHIL:
                                              * licet */
                              s32 actio;     /* vocantis, non negativa */
} RotaIussum;

nomen enumeratio {
    ROTA_CLAUSA = ZEPHYRUM,
    ROTA_TENTA,                              /* bulla premitur */
    ROTA_FIXA                                /* bulla iam soluta */
} RotaStatus;

nomen structura {
             RotaIussum  iussa[ROTAE_IUSSA_MAXIMA];
                    i32  numerus;
             RotaStatus  status;
                    s32  electum;            /* index; ROTA_NULLA */
                    s64  ms;                 /* ex quo aperta est */
                    s64  medii_ms;           /* baculus in medio stat */
                    b32  inclinatus;         /* baculus nunc */
                    f32  mus_x;              /* manus fictae muris */
                    f32  mus_y;
    constans character*  monitum;            /* recusatio; NIHIL */
                    s64  moniti_ms;          /* quamdiu adhuc videtur */
} RotaIussuum;

/* rota clausa, sine iussis et sine monito */
vacuum
rota_vacare (
    RotaIussuum* r);

/* FALSUM: plena, aut titulus deest, aut actio negativa */
b32
rota_addere (
                      RotaIussuum* r,
              constans character*  titulus,
    constans character* constans*  icon,
              constans character*  negatio,
                              s32  actio);

/* FALSUM: sine iussis non patet */
b32
rota_aperire (
    RotaIussuum* r);

b32
rota_patet (
    constans RotaIussuum* r);

/* baculus: x dextrorsum, y sursum, -1 .. 1. In medium rediens
 * electionem paulisper servat: pollex et bulla numquam simul
 * solvuntur */
vacuum
rota_dirigere (
    RotaIussuum* r,
            f32  x,
            f32  y);

/* motus muris in partibus radii rotae (x dextrorsum, y sursum) */
vacuum
rota_murem_movere (
    RotaIussuum* r,
            f32  dx,
            f32  dy);

/* iussum numero electum (claves 1 .. 8); extra fines: nullum */
vacuum
rota_eligere (
    RotaIussuum* r,
            s32  index);

/* tempus transit: electio in medio obliviscitur, monitum evanescit
 * (monitum etiam post rotam clausam) */
vacuum
rota_promovere (
    RotaIussuum* r,
            s64  ms);

/* bulla soluta. Redde: actio, aut ROTA_NULLA (in medio, recusata, aut
 * tactus brevis qui rotam fixam relinquit) */
s32
rota_solvere (
    RotaIussuum* r);

/* confirmatio (A, Reditus, mus): ut rota_solvere, sed sine electione
 * rota manet */
s32
rota_confirmare (
    RotaIussuum* r);

vacuum
rota_claudere (
    RotaIussuum* r);

#endif /* ROTA_IUSSUUM_H */
