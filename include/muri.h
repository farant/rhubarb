/*
 * muri.h - murus aedificii ut cellulae, et ruina eius per aetates
 * (project-specs/castella-spec.md III, IV; aedificia-spec.md strata
 * 5 et 6)
 *
 * MURUS est via cum crassitudine. CELLULA eius: LOCUS secundum viam
 * (k), ORDO sursum (h), STRATUM per murum (d: 0 facies exterior,
 * I nucleus, II facies interior). Ordines impares dimidio loco moti
 * sunt (nexus currens): quaeque cellula in duabus inferioribus
 * iacet (MuriLocus.sub). Index cellulae: (h * loci + k) * III + d.
 *
 * RUINA: sedecim aetates, quaeque fere generatio. Aetas n + I est
 * aetas n pluribus amissis. In quaque aetate, hoc ordine, NUMERIS
 * INTEGRIS (fixus.h):
 *
 *   1. TEMPESTAS  damnum cuique stanti secundum quantum summum eius
 *                 apertum est; nucleus facie carens paulum plus
 *   2. RAPINA     damnum faciebus sex ordinum imorum (anguli plus,
 *                 lateres minus, prope portam plus); quae hic cedit
 *                 ABLATA est et rudera non relinquit. Deinde omnis
 *                 cuius damnum robur attigit LABITUR
 *   3. RUINA      in quibusdam aetatibus cuneus totus cadit ubi
 *                 murus iam infirmissimus est
 *   4. SUSTENTATIO donec nihil mutatur (muri_sustinere)
 *
 * Nihil perit: structae = stantes + lapsae + ablatae.
 *
 * Haec bibliotheca nec graphica nec terram novit. Gradus I operis
 * castellorum: cellulae PARATAE dantur (genera, status primus,
 * robur); via et consilium muri sequentur.
 *
 * Fons regularum: exemplaria/castella/fabrica/muri.js (quod Franus
 * vidit et probavit) et exemplaria/castella/decay.c.txt; L muri in
 * exemplaria/castella/aurea/ per omnes aetates octeto conveniunt
 * (probationes/probatio_muri.c).
 */

#ifndef MURI_H
#define MURI_H

/* <aedilis corpus="lib/muri.c"/> */

#include "latina.h"
#include "piscina.h"

#define MURI_AETATES  XVI
#define MURI_STRATA   III

/* status cellulae */
enumeratio {
    MURI_NULLA = 0,     /* numquam structa aut apertura */
    MURI_STANS,
    MURI_LAPSA,         /* rudera relinquit */
    MURI_ABLATA,        /* a vicinis ablata: nulla rudera */
    MURI_SEPULTA        /* sub humo: stat et sustinet, non perit */
};

/* genus cellulae */
enumeratio {
    MURI_FACIES = 0,
    MURI_NUCLEUS,
    MURI_ANGULUS,
    MURI_FASCIA,        /* ordo aequans (lateres aut tabulae) */
    MURI_LIMEN_SUPERUM     /* trabs super aperturam */
};

/* locus unus in ordinibus paribus aut imparibus */
nomen structura {
    s32 humus;          /* ordo primus supra humum */
    s32 summum;         /* ordo primus supra murum */
    b32 turris;         /* in muro rotundo */
    b32 prope_portam;
    s32 sub[II];        /* loci ordinis inferioris in quibus iacet;
                         * -I: nullus */
} MuriLocus;

nomen structura {
    /* vocans implet ante muri_incipere */
           s32 loci;
           s32 ordines;
           b32 clausus;        /* anulus: via in se redit */
           s32 pinnae;         /* ordines summi solius faciei
                                 * exterioris */
           s32 aqua;           /* tempestas, 0 .. C */
           s32 rapina;         /* 0 .. C */
           s32 ruinae;         /* quot cunei per historiam cadunt */
           b32 porta;          /* murus portam habet */
           b32 lateres;        /* fasciae latericiae (tardius
                                 * rapiuntur) */
           i32  semen;
     MuriLocus* locus[II];      /* [0] ordines pares, [I] impares */
            i8* genera;         /* per cellulam */
            i8* status;         /* per cellulam: status PRAESENS */
           s32* robur;          /* per cellulam */

    /* bibliothecae */
           s32  aetas;          /* -I ante muri_incipere */
           s32* damnum;         /* per cellulam */
            i8* gradus;         /* per cellulam: ordines dimidio
                                 * lecto continui */
           s32* umor;           /* per locum */
           s32* raptores;       /* per locum */
} Murus;

nomen structura {
    i32 stantes;
    i32 lapsae;
    i32 ablatae;
} MuriSumma;

/*
 * muri_creare - murum vacuum: series omnes allocatae et nullae,
 * aetas -I. Vocans deinde campos, locos, genera, status et robur
 * implet.
 *
 * Redde: NIHIL si piscina NIHIL, loci aut ordines non positivi, aut
 *        memoria deficit
 */
Murus*
muri_creare (
    Piscina* piscina,
        s32  loci,
        s32  ordines);

/* index cellulae; argumenta intra fines esse debent */
s32
muri_cellula (
    constans Murus* m,
               s32  ordo,
               s32  locus,
               s32  stratum);

/*
 * muri_incipere - aetas 0: lineae lentae umoris et raptorum ex
 * semine, damnum nullum. Status NON mutatur (quod stare numquam
 * potuit iam a vocante sublatum esse debet).
 *
 * Redde: FALSUM si m NIHIL
 */
b32
muri_incipere (
    Murus* m);

/*
 * muri_aetatem_agere - aetatem proximam agere (tempestas, rapina,
 * ruinae, sustentatio)
 *
 * Redde: FALSUM si m NIHIL, muri_incipere non vocatum, aut aetas iam
 *        MURI_AETATES
 */
b32
muri_aetatem_agere (
    Murus* m);

/*
 * muri_sustinere - regula sustentationis donec nihil mutatur.
 * Cellula stat si in stante aut sepulta iacet (sed dimidio lecto non
 * plus tribus ordinibus continuis), aut limen superum est utroque fine
 * cursus sui fultum, aut facies in nucleo stante pendens super non
 * plus duos ordines amissos.
 *
 * Redde: quot cellulae lapsae sint (0 si m NIHIL)
 */
i32
muri_sustinere (
    Murus* m);

/* stantes, lapsae, ablatae nunc; argumentum NIHIL: nihil fit */
vacuum
muri_numerare (
    constans Murus* m,
         MuriSumma* summa);

/* digestum statuum (FNV-1a XXXII bitorum); 0 si m NIHIL */
i32
muri_digestum (
    constans Murus* m);

#endif /* MURI_H */
