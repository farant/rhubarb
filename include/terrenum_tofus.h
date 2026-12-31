/* terrenum_tofus.h - TOFUS in rupibus terrae (documentum Frani "Tuff
 * asset generation"): strata dura et mollia per totam regionem librata
 *
 * STRUES mundi est (1.3): stratum idem in omni rupe eandem altitudinem
 * tenet, ergo rupes alta plura strata monstrat, humilis pauca; nemo
 * per rupem iudicat. Murus, pileus, gradus ex altitudine rupis nati
 * sunt.
 *
 * FORMA campus distantiae est: ad quamque altitudinem y terra quae
 * supra y surgit planum tenet, et petra id planum DILATAT - durum
 * longe, molle parum. Quod dilatatur terrae cohaeret, ergo nihil in
 * aere pendet. Super pedem ARENA in clivo iacet, et moles delapsae.
 *
 * Omnia functiones purae loci mundi: tesserae vicinae congruunt.
 */
#ifndef TERRENUM_TOFUS_H
#define TERRENUM_TOFUS_H

/* <aedilis corpus="lib/terrenum_tofus.c"/> */

#include "latina.h"
#include "tofus.h"
#include "piscina.h"
#include "stereometria.h"
#include "terrenum.h"

nomen structura {
    i32 semen;
    f32 pars;      /* 0 .. 1: quota pars terrae tofus sit */
    f32 unda;      /* latitudo arearum, in unitatibus */
    f32 spatium;   /* inter iuncturas rectas, pedes (3.3.2) */
    f32 ruina;     /* 0 .. 1: arena et moles ad pedem */
    i32 color;     /* TOFUS_COLOR_* (tofus.h): lacteus aut aureus */
    /* TABULA tofi alibi facta: distantia signata in unitatibus, supra 0
     * tofus. Pro formula TOTA valet (pars, unda neglegitur); NIHIL:
     * formula. Leges eaedem ac TerrenumPetrae.tabula */
    TerrenumFormaAltitudo  tabula;
          constans vacuum* tabulae_datum;
} TerrenumTofus;

/* genera triangulorum */
#define TERRENUM_TOFUS_DURUS    ZEPHYRUM
#define TERRENUM_TOFUS_MOLLIS   I
#define TERRENUM_TOFUS_UMBRA    II    /* mollis sub margine */
#define TERRENUM_TOFUS_ARENA    III
#define TERRENUM_TOFUS_GENERA   IV

/* altitudines soli: n x n puncta, passu I, a puncto mundi (origo_x,
 * origo_z); marginem TERRENUM_TOFUS_MARGO circa tesseram tegant */
#define TERRENUM_TOFUS_MARGO    VIII

nomen structura {
    constans f32* altitudines;
             s32  n;
             s32  origo_x;
             s32  origo_z;
    /* n x n: I ubi petra abest (murus ibi stat), 0 ubi licet; NIHIL:
     * ubique licet */
    constans f32* vetita;
} TerrenumTofiCampus;

nomen structura {
    StereometriaVector* anguli;    /* tres per triangulum, mundi */
                    i8* genera;    /* TERRENUM_TOFUS_* */
                   f32* pondera;   /* VI per triangulum:
                                    * StatuaMateria.tempestas */
                   i32 triangula;
} TerrenumTofiReticulum;

/* semper eadem ex semine; dimidia pars terrae tofus */
TerrenumTofus
terrenum_tofus_ordinarius (
    i32 semen);

/* distantia fere a confinio, in unitatibus: supra 0 tofus */
f32
terrenum_tofus_confinium (
    constans TerrenumTofus* tofus,
        StereometriaVector  punctum);

/*
 * terrenum_tofus_stratum - stratum mundi ad altitudinem y
 *
 * @imum, @summum: fines eius (NIHIL licet)
 *
 * Redde: index; PAR durum est, impar molle
 */
s32
terrenum_tofus_stratum (
    constans TerrenumTofus* tofus,
                       f32  y,
                       f32* imum,
                       f32* summum);

/*
 * terrenum_tofum_struere - petram quadrati unius sculpere
 *
 * @aperturae: viae ostiorum (ora antrorum): ibi nec petra nec arena nec
 *         moles stat, usque ad caelum. NIHIL et 0: nullae
 * @labor: memoria temporaria (vocans eam reficit)
 * @piscina: reticulum in ea manet
 *
 * Triangula sola quorum medium in quadrato et in tofo iacet, et quae
 * sub solo non latent.
 *
 * Redde: FALSUM si argumenta prava aut memoria deficit. Quadratum sine
 * rupe: VERUM cum triangulis 0
 */
b32
terrenum_tofum_struere (
         constans TerrenumTofus* tofus,
    constans TerrenumTofiCampus* campus,
                            f32  x0,
                            f32  z0,
                            f32  latus,
      constans TerrenumApertura* aperturae,
                            i32  aperturarum,
                        Piscina* labor,
                        Piscina* piscina,
          TerrenumTofiReticulum* exitus);

#endif /* TERRENUM_TOFUS_H */
