/* harena_furti_campus.h - CAMPUS FURTI: aula ex mappa litterarum,
 * viae, visus, corpora in cellis
 *
 * Cella una = unitas una. Ordo ZEPHYRUM longissime ab oculo est.
 *
 *   .  solum          #  murus humilis      b  dolium, cista
 *   t  mensa: rapulum subit, custos non     v  hortus raporum
 *   S  armarium ante transitum              c  corvus
 *   k  loci tapeti    @  initium            1 2 3  res et custodes
 *   m  machina (furti_machinam_ponere): obstat, visum non tegit
 *
 * ANGULUS CORVI custodibus clausus est.
 */
#ifndef HARENA_FURTI_CAMPUS_H
#define HARENA_FURTI_CAMPUS_H

/* <aedilis corpus="lib/harena_furti_campus.c"/> */

#include "latina.h"

#define FURTI_COLUMNAE   30
#define FURTI_ORDINES    20
#define FURTI_CELLAE     600
#define FURTI_RES        III
#define FURTI_LOCI       IV      /* itineris custodis; primus domus */
#define FURTI_MAPPAE     II
#define FURTI_SEDES      V       /* ubi machinae stare possint */
#define FURTI_INVIA      0xFFFFu

nomen structura {
    f32 x;
    f32 z;
} FurtiPunctum;

nomen structura {
       character cellae[FURTI_ORDINES][FURTI_COLUMNAE];
             b32 patet;                    /* armarium amotum */
             b32 inversus;                 /* laeva pro dextra */
    FurtiPunctum tapetum[FURTI_RES];
    FurtiPunctum corvus;
    FurtiPunctum initium;
    FurtiPunctum armarium;                 /* medium, clausum */
             f32 armarii_iter;             /* x: quo pellitur */
    /* III custodes rerum, deinde circumitor */
    FurtiPunctum itinera[FURTI_RES + I][FURTI_LOCI];
    FurtiPunctum sedes[FURTI_SEDES];
} FurtiCampus;

/* distantiae omnium cellarum a meta una */
nomen structura {
    b32 valet;
    i32 meta;                    /* cella */
    i16 distantiae[FURTI_CELLAE];
} FurtiVia;

vacuum
furti_campum_facere (
    FurtiCampus* c,
            i32  mappa,
            b32  inversus);

/* cella sedis machina clauditur. Redde: medium eius */
FurtiPunctum
furti_machinam_ponere (
    FurtiCampus* c,
            i32  sedes);

/* extra aulam: '#' */
character
furti_campi_littera (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z);

b32
furti_campus_impedit (
    constans FurtiCampus* c,
                     s32  columna,
                     s32  ordo,
                     b32  custos);

b32
furti_in_angulo (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z);

b32
furti_in_tapeto (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z);

/* nihil inter puncta duo visum tegit */
b32
furti_campus_videt (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z,
                     f32  ad_x,
                     f32  ad_z);

/* corpus rotundum e cellis clausis et intra aulam pellere */
vacuum
furti_corpus_coercere (
    constans FurtiCampus* c,
                     b32  custos,
                     f32  radius,
                     f32* x,
                     f32* z);

/* quo nunc eundum sit ut ad metam perveniatur. @via vocantis est et ad
 * metam eandem manet. FALSUM: nulla via */
b32
furti_viam_petere (
    constans FurtiCampus* c,
                FurtiVia* via,
                     b32  custos,
                     f32  x,
                     f32  z,
                     f32  meta_x,
                     f32  meta_z,
                     f32* ad_x,
                     f32* ad_z);

#endif /* HARENA_FURTI_CAMPUS_H */
