/* sermo_bulla.h - bulla loquentis in mundo: linea una super caput eius
 *
 * Bulla in tabula parva pingitur cum mutatur; dum oculus aut loquens
 * movetur, lamina sola locum mutat, nihil denuo pingitur. Quis quid
 * quando dicat vocans scit (sermo_mercatoris.h, sermo_vicanorum.h).
 *
 * EVANESCERE: sermo_bullam_solvere lineam non statim delet; bulla per
 * SERMO_BULLAE_EVANESCENS ms pallescit. sermo_bullam_vacare statim.
 *
 * PLURES simul: areae schirmi iam occupatae (SermoAreae) bullam
 * proximam sursum aut deorsum pellunt, ne altera alteram tegat.
 *
 * USUS:
 *   sermo_bullam_incipere(&b, fons_octeti, piscina);
 *   sermo_bullam_ligare(&b, pictrix);          (sine ea: nihil pingit)
 *   sermo_bullam_dicere(&b, textus, numerus);
 *   quoque gradu: sermo_bullam_gradui(&b, ms);
 *   post scaenam: sermo_bullam_pingere(&b, verba, verborum, &oculus,
 *       caput, x, y, latitudo, altitudo, &areae);
 *   sermo_bullam_claudere(&b);                 (ante pictricem)
 */

#ifndef SERMO_BULLA_H
#define SERMO_BULLA_H

/* <aedilis corpus="lib/sermo_bulla.c"/> */

#include "latina.h"
#include "chorda.h"
#include "dictum.h"
#include "lamina.h"
#include "loquela.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua_pictura.h"
#include "stereometria.h"
#include "tabula_pixelorum.h"

#define SERMONIS_LITTERAE        256
#define SERMO_AREAE_MAXIMAE      VIII
#define SERMO_BULLAE_EVANESCENS  280      /* ms */
#define SERMO_BULLAE_PLENA       VIII     /* gradus palloris */
#define SERMO_BULLAE_MAGNITUDO   XVI      /* partes litterae solitae */

nomen structura {
    s32 x;
    s32 y;
    i32 latitudo;
    i32 altitudo;
} SermoArea;

nomen structura {
          i32 numerus;
    SermoArea areae[SERMO_AREAE_MAXIMAE];
} SermoAreae;

nomen structura {
                b32  valet;
            Piscina* tabulae;        /* picturae; cum linea vacatur */
            Piscina* officina;
            Loquela  loquela;
             Lamina  lamina;
                b32  machina;
    /* linea */
                b32 patet;
          character textus[II][SERMONIS_LITTERAE];
                i32 textus_currens;
                i32 evanescit;      /* ms restantes; ZEPHYRUM: non */
    /* pictura */
                i32 modulus;        /* in SERMO_BULLAE_MAGNITUDO; vocans
                                      * post initium mutet */
    TabulaPixelorum* tabula;
                b32  componenda;
                i32  gradus;         /* palloris, ut in lamina */
                i32  altitudo;       /* schirmi compositi */
                i32  latitudo;
                s32  os_x;           /* caput in tabula */
                s32  os_y;
                s32  area_x;         /* bulla in tabula */
                s32  area_y;
} SermoBulla;

/* @fons: octeti plagulae litterarum, vivant dum bulla. FALSUM: legi non
 * possunt aut memoria deest */
b32
sermo_bullam_incipere (
    SermoBulla* b,
        chorda  fons,
       Piscina* piscina);

/* FALSUM: umbrator non vertitur */
b32
sermo_bullam_ligare (
    SermoBulla* b,
       Pictrix* pictrix);

/* post pictrix_restituere: linea quae dicitur manet et denuo
 * mittitur */
b32
sermo_bullam_restituere (
    SermoBulla* b);

vacuum
sermo_bullam_claudere (
    SermoBulla* b);

/* linea nova (exemplum servatur); '@' in ea @numerus fit */
vacuum
sermo_bullam_dicere (
    SermoBulla* b,
        chorda  textus,
           s32  numerus);

/* pallescit, deinde abest */
vacuum
sermo_bullam_solvere (
    SermoBulla* b);

/* statim abest */
vacuum
sermo_bullam_vacare (
    SermoBulla* b);

vacuum
sermo_bullam_gradui (
    SermoBulla* b,
           i32  ms);

/* linea patet, non pallescit, et tota dicta est */
b32
sermo_bulla_finita (
    constans SermoBulla* b);

/* quod nunc dicitur, cum notis; "" si nihil */
constans character*
sermo_bullae_textus (
    constans SermoBulla* b);

/* lineam praesentem schirmo (@latitudo, @altitudo) aptare.
 * sermo_bullam_pingere ipsa vocat cum opus est. FALSUM: textus male
 * notatus aut memoria deest */
b32
sermo_bullam_componere (
               SermoBulla* b,
    constans DictumVerbum* verba,
                      i32  verborum,
                      i32  latitudo,
                      i32  altitudo);

/* @x, @y, @latitudo, @altitudo: rectangulum scaenae in schirmo; meta
 * postea fenestra est. @areae: NIHIL, aut occupatae, cui haec additur.
 * Extra schirmum nihil pingit. FALSUM: pingi non potest, vacata est */
b32
sermo_bullam_pingere (
               SermoBulla* b,
    constans DictumVerbum* verba,
                      i32  verborum,
    constans StatuaOculus* oculus,
       StereometriaVector  caput,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae);

/* ubi angulus bullae @latae, @altae stet ut (caput_x, caput_y) in
 * (os_x, os_y) bullae cadat et bulla tota in schirmo maneat */
vacuum
sermo_bullam_locare (
    s32  caput_x,
    s32  caput_y,
    s32  os_x,
    s32  os_y,
    i32  lata,
    i32  alta,
    i32  latitudo,
    i32  altitudo,
    s32* x,
    s32* y);

/* @y mutatur donec bulla nullam aream tegit: sursum, aut si locus
 * deest deorsum. FALSUM: nusquam locus est, @y idem manet */
b32
sermo_bullam_pellere (
    constans SermoAreae* areae,
                    s32  x,
                    s32* y,
                    i32  lata,
                    i32  alta,
                    i32  altitudo);

/* punctum mundi in rectangulo picturae. FALSUM: post oculum */
b32
sermo_in_schirmum (
    constans StatuaOculus* oculus,
       StereometriaVector  punctum,
                      i32  latitudo,
                      i32  altitudo,
                      s32* x,
                      s32* y);

/* ubi sarcina linguae (@sarcina, ut "linguae/iaponica") iaceat: hic;
 * iuxta programma (@programma: argv[0], NIHIL licet); supra id. Ludus
 * ergo e quovis directorio currit. NIHIL: nusquam verba eius sunt */
constans character*
sermo_sarcinam_invenire (
    constans character* sarcina,
    constans character* programma,
               Piscina* piscina);

/* plagula @titulus sarcinae; datum NIHIL si deest */
chorda
sermo_plagulam_legere (
    constans character* sarcina,
    constans character* titulus,
               Piscina* piscina);

#endif /* SERMO_BULLA_H */
