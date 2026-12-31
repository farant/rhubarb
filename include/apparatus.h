/* apparatus.h - REGULAE rerum cotidianarum: quid ubi CUR stet
 *
 * Regulae formas ignorant et oppidum ignorant. Locum planum legunt
 * (parietes, aperturae, domus, viae, sol) et POSITIONES reddunt: usus,
 * locus, directio, spatium, causa. Formam STILUS dat: usui sine forma
 * nihil respondetur, et locus vacuus manet.
 *
 * Unitates: LXIV partes = I; directiones 1024 = I. y sursum. Locus
 * idem, positiones eaedem.
 *
 * USUS:
 *   positiones = apparatus_struere(piscina, &locus);
 *   apparatus_causam_scribere(&positiones->res[k], linea);
 *   apparatus_pingere(&stilus, positiones, pictura, gressus);
 */
#ifndef APPARATUS_H
#define APPARATUS_H

/* <aedilis corpus="lib/apparatus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua_structor.h"

#define APPARATUS_UNITAS      LXIV
#define APPARATUS_DIRECTIO    1024
#define APPARATUS_SOLES       III      /* mane, meridie, post meridiem */


/* ==================================================
 * Locus
 * ================================================== */

/* @x, @z, @y: pes, finis sinister et dexter extrinsecus visi non
 * requiruntur: ordo liber, d foras spectat */
nomen structura {
    s32 x[II];
    s32 z[II];
    s32 y[II];
    s32 d_x;
    s32 d_z;
    s32 summum;          /* altitudo cornicis */
    s32 subgrunda;       /* quantum tectum procedat; 0: nihil */
    s32 domus;           /* -I: nullius (moenia); solum umbram dat */
} ApparatusParies;

enumeratio {
    APPARATUS_IANUA = 0,
    APPARATUS_FENESTRA
};

nomen structura {
    s32 paries;
    s32 x;               /* medium limen aut labrum imum */
    s32 y;
    s32 z;
    s32 latitudo;
    s32 altitudo;
    i32 genus;
} ApparatusApertura;

nomen structura {
    i32 semen;
    b32 caminus;
    b32 habitata;        /* FALSUM: officina; res domesticae absunt */
} ApparatusDomus;

/* segmentum ambulatum; @libera: semilatitudo quae vacua manet */
nomen structura {
    s32 a_x;
    s32 a_z;
    s32 b_x;
    s32 b_z;
    s32 libera;
    s32 semi;            /* semilatitudo strati */
    b32 rustica;         /* arbores iuxta eam stare possunt */
} ApparatusVia;

nomen structura {
    s32 x;
    s32 z;
    s32 radius;
} ApparatusCirculus;

/* pars parietis ab alio occupata: t a puncto 0 parietis */
nomen structura {
    s32 paries;
    s32 t0;
    s32 t1;
    s32 altitudo;
    s32 profunditas;
} ApparatusOccupatum;

nomen structura {
                           i32 semen;
    /* AD solem; y sursum */
                           s32  soles[APPARATUS_SOLES][III];
                           s32  parietum;
      constans ApparatusParies* parietes;
                           s32  aperturarum;
    constans ApparatusApertura* aperturae;
                           s32  domuum;
       constans ApparatusDomus* domus;
                           s32  viarum;
         constans ApparatusVia* viae;
                           s32  circulorum;
    constans ApparatusCirculus* circuli;
                           s32  occupatorum;
   constans ApparatusOccupatum* occupata;
    /* superficies quae calcatur, et spatium ad obstaculum proximum
     * (0: intra). PURAE sint */
               constans vacuum* datum;
    s32 (*solum)(
        constans vacuum* datum,
                    s32  x,
                    s32  z);
    s32 (*spatium)(
        constans vacuum* datum,
                    s32  x,
                    s32  z);
} ApparatusLocus;


/* ==================================================
 * Positiones
 * ================================================== */

enumeratio {
    APPARATUS_LIGNA = 0,     /* iuxta ianuam domus cum camino */
    APPARATUS_SEDES,         /* scamnum: umbra aut prospectus */
    APPARATUS_OLLA,          /* planta in limine aprico */
    APPARATUS_LABRUM,        /* flores in fenestra aprica */
    APPARATUS_LINTEA,        /* funis a fenestra trans viam apricam */
    APPARATUS_HEDERA,        /* scandens in pariete umbroso */
    APPARATUS_CAPPARIS,      /* in iunctura parietis aprici */
    APPARATUS_ARBOR,         /* iuxta viam rusticam */
    APPARATUS_PUTEUS,        /* regula hic nulla: vocans addit */
    APPARATUS_USUUM,
    /* officinae (munia.h) usus suos hinc numerant */
    APPARATUS_USUS_ALIENI = C
};

enumeratio {
    APPARATUS_CAUSA_IANUA = 0,
    APPARATUS_CAUSA_FENESTRA,
    APPARATUS_CAUSA_PARIES,
    APPARATUS_CAUSA_VIA,
    APPARATUS_CAUSA_AREA
};

nomen structura {
    i32 usus;
    s32 x;               /* medium spatii, pes */
    s32 y;
    s32 z;
    s32 d_x;             /* a pariete aversa */
    s32 d_z;
    /* SPATIUM: forma minor esse potest, maior numquam */
    s32 semi;
    s32 radius;
    s32 altitudo;
    s32 finis_x;         /* funis: finis alter */
    s32 finis_y;
    s32 finis_z;
    i32 causa;
    s32 causa_index;     /* in aperturis, parietibus aut viis */
    s32 sol;             /* 0 .. 1024: pars diei et vis */
    b32 sicca;           /* sub subgrunda */
    b32 umbra_serotina;  /* post meridiem umbrosa */
    b32 prospectus;      /* nihil ante eam prope */
    i32 semen;
} ApparatusPositio;

nomen structura {
                 s32  numerus;
                 s32  capacitas;
    ApparatusPositio* res;
} ApparatusPositiones;

/* Redde: NIHIL si argumentum NIHIL aut memoria deficit */
ApparatusPositiones*
apparatus_struere (
                    Piscina* piscina,
    constans ApparatusLocus* locus);

/* vocantis positio ultra regulas; FALSUM si plenum */
b32
apparatus_addere (
          ApparatusPositiones* p,
    constans ApparatusPositio* e);

/* quantum sol punctum parietis tangat (0 .. 1024 utrumque); @horae:
 * aut NIHIL, per solem */
s32
apparatus_sol (
    constans ApparatusLocus* locus,
                        s32  x,
                        s32  y,
                        s32  z,
                        s32  d_x,
                        s32  d_z,
                        s32* horae);

/* distantia ab ora rei proximae in solo stantis */
s32
apparatus_obstat (
    constans ApparatusPositiones* p,
                             s32  x,
                             s32  z);

/* quot positiones viam, ianuam aut circulum angustent: 0 */
s32
apparatus_iudicare (
         constans ApparatusLocus* locus,
    constans ApparatusPositiones* p);

/* titulus usus Anglice ("firewood"); numquam NIHIL */
constans character*
apparatus_usus_titulus (
    i32 usus);

/* linea una Anglica: quid, ubi, cur */
#define APPARATUS_LINEA  256

vacuum
apparatus_causam_scribere (
    constans ApparatusPositio* e,
                    character* linea);


/* ==================================================
 * Stilus
 * ================================================== */

/* FALSUM: nulla forma, locus vacuus manet. @gressus: aut NIHIL */
nomen b32 (*ApparatusResponsum)(
              constans vacuum* datum,
    constans ApparatusPositio* e,
               StatuaStructor* pictura,
               StatuaStructor* gressus);

nomen structura {
        constans vacuum* datum;
     ApparatusResponsum  responsa[APPARATUS_USUUM];
} ApparatusStilus;

/* Redde: quot positionibus responsum sit */
s32
apparatus_pingere (
            constans ApparatusStilus* stilus,
           constans ApparatusPositio* e,
                                 s32  numerus,
                      StatuaStructor* pictura,
                      StatuaStructor* gressus);

#endif /* APPARATUS_H */
