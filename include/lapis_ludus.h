/* lapis_ludus.h - LUDUS LAPIDIS SCRIPTI: muscum tergere, litteram
 * videre, eam sequi, discere
 *
 * Quattuor gradus, et nemo cadit:
 *   MUSCUS      lusor tergit; cum LAPIS_LUDI_NUDUM pars nuda est,
 *               ceterum sponte cadit
 *   MONSTRATUR  scintilla tractus omnes ordine percurrit (lusor
 *               statim incipiens eam interrumpit)
 *   DUCITUR     lusor tractus sequitur (scalprum.h); tractus male
 *               ductus evanescit; lusori otioso scintilla iterum
 *               monstrat
 *   DISCITUR    littera didicta est, et manet
 *
 * EXERCITIUM (lapis_ludum_exercere): lapis iam didictus; a tertio
 * gradu incipit, et scintilla solum otioso monstrat.
 *
 * MANUS: indicator (mus: pressus trahitur; aut ICTU BREVI in initio
 * incipit et sine pressione ducitur, ut tabella tactilis facile
 * sit) aut baculus (dum bulla tenetur).
 *
 * Mensurae in UNITATIBUS ductus. Fenestram, sonum, mundum non novit:
 * quod videndum aut audiendum est in EVENTIBUS et in campis infra
 * notatis dicit. Facies (lapis_facies.h) hinc mutatur.
 *
 * USUS quoque quadro:
 *   lapis_ludi_indicator(&l, x, y, pressus, solutus);
 *   lapis_ludi_baculus(&l, dx, dy, tenet, secundae);
 *   lapis_ludum_gradi(&l, secundae);
 *   per eventus: l.eventus[0 .. l.eventuum); l.eventuum = 0;
 */

#ifndef LAPIS_LUDUS_H
#define LAPIS_LUDUS_H

/* <aedilis corpus="lib/lapis_ludus.c"/> */

#include "latina.h"
#include "ductus.h"
#include "lapis_facies.h"
#include "scalprum.h"

#define LAPIS_LUDI_NUDUM      0.80f
#define LAPIS_LUDI_RADIUS     11.0f    /* manus tergens */
#define LAPIS_EVENTUS_MAXIMI  XCVI

nomen enumeratio {
    LAPIS_MUSCUS = ZEPHYRUM,
    LAPIS_MONSTRATUR,
    LAPIS_DUCITUR,
    LAPIS_DISCITUR
} LapisGradus;

nomen enumeratio {
    LAPIS_EVENTUS_TERSIT = ZEPHYRUM,  /* vis: cellae ablatae */
    LAPIS_EVENTUS_CADIT,       /* muscus sponte */
    LAPIS_EVENTUS_NUDUS,       /* littera tota apparet */
    LAPIS_EVENTUS_MONSTRAT,    /* scintilla tractum incipit */
    LAPIS_EVENTUS_COEPIT,
    LAPIS_EVENTUS_INCIDIT,     /* mucro it; vis: unitates */
    LAPIS_EVENTUS_LONGE,       /* pressum procul ab initio */
    LAPIS_EVENTUS_ERRAVIT,
    LAPIS_EVENTUS_TRACTUS,     /* index: tractus perfectus */
    LAPIS_EVENTUS_LITTERA      /* index: notae I .. III */
} LapisEventusGenus;

nomen structura {
    LapisEventusGenus genus;
                  f32 x;
                  f32 y;
                  f32 vis;
                  i32 index;
} LapisEventus;

/* campi legi possunt; per functiones solas mutantur (eventuum a
 * vocante vacatur) */
nomen structura {
              LapisFacies* facies;
    constans DuctusLittera* littera;
                 Scalprum  scalprum;
              LapisGradus  gradus;
                      f32  tempus;       /* in gradu currente */
    /* scintilla monstrans */
                      b32  scintilla;
                      i32  scintillae_tractus;
                      f32  scintillae_via;
                      f32  otium;        /* secundae sine manu */
    /* initium tractus proximi pulset: 1 post pressum longinquum */
                      f32  admonitio;
    /* tergens */
                      b32  tersit;       /* indicator iam visus */
                      f32  manus_x;
                      f32  manus_y;
                      f32  baculi_x;
                      f32  baculi_y;
                      b32  baculo;       /* manus ultima baculus */
                      f32  cadendum;     /* musci sponte cadentis */
                      i32  sors;
    /* incidens */
                      b32  suspensa;     /* ictu brevi incepta */
                      f32  pressa;       /* secundae a pressione */
                      i32  picta;        /* incisa in facie */
                      f32  evanescit;    /* 1 .. 0; 0: nihil */
                      f32  mora;         /* evanescentis */
             LapisEventus  eventus[LAPIS_EVENTUS_MAXIMI];
                      i32  eventuum;
} LapisLudus;

/* FALSUM: runa ductus non habet (ductus.h) */
b32
lapis_ludum_incipere (
     LapisLudus* l,
    LapisFacies* facies,
            i32  runa);

/* littera iam didicta iterum ducenda: sine musco, sine monstratione */
b32
lapis_ludum_exercere (
     LapisLudus* l,
    LapisFacies* facies,
            i32  runa);

/* @pressus, @solutus: hoc quadro factum. Movere sine pressione licet */
vacuum
lapis_ludi_indicator (
    LapisLudus* l,
           f32  x,
           f32  y,
           b32  pressus,
           b32  solutus);

/* indicator faciem reliquit: tergendi linea rumpitur */
vacuum
lapis_ludi_indicator_abest (
    LapisLudus* l);

/* (dx, dy) baculus, y DEORSUM; @tenet: bulla incidendi */
vacuum
lapis_ludi_baculus (
    LapisLudus* l,
           f32  dx,
           f32  dy,
           b32  tenet,
           f32  secundae);

vacuum
lapis_ludum_gradi (
    LapisLudus* l,
           f32  secundae);

/* ubi mucro sit: FALSUM si nihil inciditur */
b32
lapis_ludi_mucro (
    constans LapisLudus* l,
                    f32* x,
                    f32* y);

/* MANUS FICTA: ludum ipsa agit, ut homo mediocris (probationes,
 * imagines). Memset ZEPHYRUM = initium */
nomen structura {
    f32 tempus;
    f32 via;
    b32 premit;
    i32 tractus;
} LapisManus;

vacuum
lapis_manum_gradi (
    LapisManus* m,
    LapisLudus* l,
           f32  secundae);

#endif /* LAPIS_LUDUS_H */
