/* pannus.h - PANNUS: vestis laxa (lacinia, pallium, stola) quae motum
 * sequitur et membra non penetrat. Sola pictura: ludus de hoc nihil scit
 *
 * RETE punctorum (plagae x ordines x columnae) filis iunctorum. Ordo
 * primus cuiusque plagae affixus est, ceteri pendent. FORMA QUIETIS
 * pondus iam continet: figura stante recta sine vento rete omnino non
 * movetur. Fila non extenduntur; membra (PannusMembrum, capsulae
 * coniformes) puncta foras pellunt; punctum quodque a loco suo quietis
 * non ultra terminum vagatur, ergo rete numquam explicatur nec
 * implicatur. Pannus se ipsum non tangit.
 *
 * SPATIA: puncta quietis et membra in spatio figurae stantis; matrices
 * ex eo in mundum. Puncta nunc: axes mundi, origo in figura
 * (pannus_origo), ne in mundo magno accuratio pereat.
 *
 * Tempus in gradus fere aequos (CXX per secundam) secatur. Solae + - *
 * / sqrt in gradu.
 *
 * USUS:
 *   p = pannus_creare(piscina, &forma);
 *   quoque quadro, post posituram:
 *     pannus_gradi(p, sedes, matrices_membrorum, ventus, dt);
 *     puncta = pannus_puncta(p);
 *   post translationem subitam: pannus_quiescere(p);
 */
#ifndef PANNUS_H
#define PANNUS_H

/* <aedilis corpus="lib/pannus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "stereometria.h"

#define PANNUS_MEMBRA_MAXIMA  XII

/* capsula coniformis: radii secundum z; @latus: radius secundum x per
 * radium secundum z (femur ellipsis esse solet) */
nomen structura {
    StereometriaVector a;
    StereometriaVector b;
                   f32 radius_a;
                   f32 radius_b;
                   f32 latus;
} PannusMembrum;

nomen structura {
    f32 rigor;      /* quam firme forma quietis petatur, per s^2; in ora
                     * ima quarta pars */
    f32 mora;       /* resistentia, per s */
    f32 gravitas;   /* unitates per s^2 */
    f32 inertia;    /* 0 .. 1: quantum itus figurae acceleratus trahat */
    f32 aer;        /* per s: quantum aer (ventus et cursus) trahat */
    f32 vagatio;    /* unitates: distantia maxima orae imae a quiete */
    f32 recessus;   /* item, intro */
    f32 margo;      /* spatium inter membrum et rete */
} PannusMores;

/* ORDO ossa sequitur: meta eius inter duo membra miscetur (braca quae
 * femur, deinde tibiam sequitur) */
nomen structura {
    i32 a;          /* index membri */
    i32 b;
    f32 pondus;     /* quantum b valeat, 0 .. 1 */
} PannusDuctus;

nomen structura {
    constans StereometriaVector* puncta;   /* plaga post plagam, ordo
                                            * post ordinem, a summo */
                            i32 plagae;
                            i32 ordines;  /* >= II */
                            i32 columnae; /* >= II */
             StereometriaVector medium;   /* axis corporis: 'foras' ab
                                            * eo spectat (y neglegitur) */
                            f32 sutura;   /* puncta plagarum diversarum
                                            * propiora quam hoc
                                            * consuuntur; 0: nulla */
         constans PannusMembrum* membra;
                            i32  membrorum;
          constans PannusDuctus* ductus;     /* plagae x ordines; NIHIL:
                                            * omnia sedem sequuntur; index
                                            * membrorum: sedes */
     constans StereometriaVector* media;   /* item per plagam quamque
                                            * suum; NIHIL: medium */
                   constans i32* solis;    /* per membrum: I + index
                                            * plagae quam solam tangit;
                                            * 0 aut NIHIL: omnes */
                            b32 tubi;     /* columna ultima cuiusque
                                            * plagae in prima iacet */
                   constans f32* vagationes;   /* per plagam: quoties
                                            * vagatio et recessus; NIHIL:
                                            * I */
                   constans f32* iacentes;     /* plagae x ordines: quanta
                                            * pars ponderis in solo iaceat
                                            * (syrma); solo absente cadit;
                                            * NIHIL: 0 */
     constans StereometriaVector* pendentia;   /* quies altera, punctis
                                            * ut @puncta: syrma a solo
                                            * sublatum; NIHIL: nulla.
                                            * Vide pannus_suspendere */
                            b32 consuta;  /* puncta plagarum quae in quiete
                                            * coincidunt unum sunt: sutura
                                            * numquam hiat */
                    PannusMores mores;
} PannusForma;

nomen structura Pannus Pannus;

/* pannus lacernae mediocris figurae II unitates altae */
PannusMores
pannus_mores_ordinarii (vacuum);

/* Redde: NIHIL si forma prava aut memoria deficit */
Pannus*
pannus_creare (
                 Piscina* piscina,
    constans PannusForma* forma);

/* @sedes: spatium figurae stantis -> mundus, ut corpus nunc id fert.
 * @membra: item per membrum quodque, ordine formae. @ventus: velocitas
 * aeris in mundo. Prima vocatio aut saltus figurae (translatio subita):
 * rete in quiete ponitur */
vacuum
pannus_gradi (
                         Pannus* p,
             StereometriaMatrix  sedes,
    constans StereometriaMatrix* membra,
             StereometriaVector  ventus,
                            f32  dt);

/* pannus infra planum horizontale @altitudo (in mundo) non cadit; ante
 * pannus_gradi, quoque quadro quo solum mutatur */
vacuum
pannus_solum_ponere (
    Pannus* p,
       f32  altitudo);

/* @quantum 0 .. 1: quies inter @puncta et @pendentia formae; ante
 * pannus_gradi. Sine pendentibus nihil */
vacuum
pannus_suspendere (
    Pannus* p,
       f32  quantum);

/* proxima vocatio rete in quiete ponit */
vacuum
pannus_quiescere (
    Pannus* p);

i32
pannus_punctorum (
    constans Pannus* p);

/* axes mundi, ab origine */
constans StereometriaVector*
pannus_puncta (
    constans Pannus* p);

/* normales foras, longitudo I */
constans StereometriaVector*
pannus_normales (
    constans Pannus* p);

StereometriaVector
pannus_origo (
    constans Pannus* p);

/* quam alte punctum altissimum intra membrum ullum sit (margine
 * neglecto, contra quietem); 0: nullum. Probationibus */
f32
pannus_penetratio (
                constans Pannus* p,
    constans StereometriaMatrix* membra);

#endif /* PANNUS_H */
