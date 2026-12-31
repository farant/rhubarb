/* ductus.h - DUCTUS LITTERARUM: quo ordine et qua via littera scribatur
 *
 * Quaeque littera tractus habet ordine scribendi, quisque tractus
 * puncta aequis fere intervallis ab initio ad finem. Mensurae:
 * reticulum KanjiVG, DUCTUS_LATUS unitates latum altumque, y DEORSUM;
 * puncta in centesimis unitatis, integra, ergo in omni machina eadem.
 *
 * DATA (lib/ductus_tabula.c) generata sunt ex KanjiVG
 * (./tools/ductus_generare.sh): (C) 2009-2011 Ulrich Apel, Creative
 * Commons Attribution-Share Alike 3.0, http://kanjivg.tagaini.net.
 * Plagula illa SOLA sub eadem licentia manet; ludus qui ea utitur
 * auctorem nominare debet (DUCTUS_AUCTOR).
 */

#ifndef DUCTUS_H
#define DUCTUS_H

/* <aedilis corpus="lib/ductus.c"/> */
/* <aedilis corpus="lib/ductus_tabula.c"/> */

#include "latina.h"
#include "chorda.h"

#define DUCTUS_LATUS       109
#define DUCTUS_CENTESIMAE  100
#define DUCTUS_AUCTOR \
    "Stroke data: KanjiVG, (C) Ulrich Apel, CC BY-SA 3.0"

nomen structura {
    i32 primum;          /* index puncti primi */
    i32 numerus;         /* punctorum, >= II */
} DuctusTractus;

nomen structura {
    i32 runa;            /* Unicode */
    i32 primus;          /* index tractus primi */
    i32 numerus;         /* tractuum */
} DuctusLittera;

/* x y x y ..., centesimae */
externus constans s16           ductus_puncta[];
externus constans DuctusTractus ductus_tractus[];
externus constans DuctusLittera ductus_litterae[];   /* per runam */
externus constans i32           ductus_litterarum;

/* NIHIL si littera deest */
constans DuctusLittera*
ductus_invenire (
    i32 runa);

/* littera prima textus UTF-8; NIHIL si deest */
constans DuctusLittera*
ductus_textus (
    chorda textus);

/* punctum @k tractus in unitatibus */
vacuum
ductus_punctum (
    constans DuctusTractus* tractus,
                       i32  k,
                       f32* x,
                       f32* y);

#endif /* DUCTUS_H */
