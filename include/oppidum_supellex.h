/* oppidum_supellex.h - RES MINORES vitae cotidianae: ollae, scamna,
 * strues lignorum, lintea, puteus, plantae
 *
 * E consilio et rete viarum (oppidum_rete.h): res ad parietes stant,
 * viam, ianuam, stationem nullam claudunt. Numeri integri, unitates ut
 * in oppidum.h. Semen idem, res eaedem. Homines hic non sunt.
 */
#ifndef OPPIDUM_SUPELLEX_H
#define OPPIDUM_SUPELLEX_H

/* <aedilis corpus="lib/oppidum_supellex.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "oppidum_rete.h"
#include "piscina.h"

/* semilatitudo viae quae ubique libera manet: duo praetereunt */
#define OPPIDUM_VIA_LIBERA   LXXVII

enumeratio {
    OPPIDUM_RES_OLLA = 0,       /* cum planta */
    OPPIDUM_RES_SCAMNUM,
    OPPIDUM_RES_STRUES,         /* ligna secta */
    OPPIDUM_RES_HEDERA,         /* in pariete */
    OPPIDUM_RES_CUPRESSUS,
    OPPIDUM_RES_PUTEUS,
    OPPIDUM_RES_LINTEA,         /* funis trans viam; (x, y, z) et
                                 * (finis_*) in parietibus */
    OPPIDUM_RERUM_GENERA
};

nomen structura {
    i32 genus;
    s32 x;                      /* vestigium medium, pes */
    s32 y;
    s32 z;
    s32 d_x;                    /* a pariete aversa */
    s32 d_z;
    s32 semi;                   /* dimidia longitudo secundum parietem */
    s32 radius;                 /* dimidia profunditas */
    s32 altitudo;
    s32 finis_x;
    s32 finis_y;
    s32 finis_z;
    i32 semen;
} OppidumRes;

nomen structura {
           s32  rerum;
    OppidumRes* res;
} OppidumSupellex;

/*
 * oppidum_supellectilem_struere
 *
 * @rete: viae sine rebus (oppidum_rete_nudum_struere)
 *
 * Redde: NIHIL si argumentum NIHIL aut memoria deficit
 */
OppidumSupellex*
oppidum_supellectilem_struere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete);

/* distantia ab ora rei proximae in solo stantis (lintea supra capita
 * pendent, hedera in pariete haeret: non numerantur) */
s32
oppidum_supellex_obstat (
    constans OppidumSupellex* s,
                         s32  x,
                         s32  z);

/* res quae viam, ianuam aut stationem angustat; 0 esse debet */
s32
oppidum_supellectilem_iudicare (
        constans OppidumRete* rete,
    constans OppidumSupellex* s);

#endif /* OPPIDUM_SUPELLEX_H */
