/*
 * schistus_moles.h - moles schisti ex tabulis: petra tota in tabulas
 * secatur (laminae, iuncturae, iuncturae transversae), et tabulae
 * quarum medium intra CORPUS datum iacet manent
 *
 * Corpus vocans per functionem 'extra' dat: rupes, pinnae, iugum. Ora
 * ergo semper finis tabulae est, numquam sectio per petram. Solidum in
 * axibus petrae sculpitur; tabulae quas nihil tenet cadunt.
 *
 *     SchistusMoles m;
 *     memset(&m, ZEPHYRUM, magnitudo(m));
 *     schistus_petram_parare(valores, semen, &m.petra);
 *     m.foras = ...; m.extra = corpus; m.contextus = &meum;
 *     schistus_molem_sculpere(&m, labor, &anguli, &triangula);
 *     schistus_petram_pingere(&m.petra, ..., m.primus, m.ultimus);
 */

#ifndef SCHISTUS_MOLES_H
#define SCHISTUS_MOLES_H

/* <aedilis corpus="lib/schistus_moles.c"/> */

#include "latina.h"
#include "piscina.h"
#include "polyhedrum.h"
#include "schistus_petra.h"
#include "stereometria.h"

#define SCHISTUS_SECTIONES_MAXIMAE  IV

/* quantum @punctum mundi EXTRA corpus sit, unitates (negativum:
 * intus); fasciculus: cuius tabula rogatur */
nomen f32 (*SchistusCorpus)(
       constans vacuum* contextus,
    StereometriaVector  punctum,
                   s32  fasciculus);

/* plana quibus tabula insuper secatur, in axibus MUNDI: 'plana'
 * locum SCHISTUS_SECTIONES_MAXIMAE habent. Redde: numerus */
nomen i32 (*SchistusSectio)(
     constans vacuum* contextus,
                 s32  fasciculus,
                 s32  iunctura,
    PolyhedrumPlanum* plana);

/* LIMA: aqua petram finxit. @extra: quantum @punctum mundi extra formam
 * limatam sit (illic nihil manet); @intus: negativum ubi petra sine cavo
 * esse debet. Redde: FALSUM si hic nihil limatur */
nomen b32 (*SchistusLima)(
       constans vacuum* contextus,
    StereometriaVector  punctum,
                   f32* extra,
                   f32* intus);

nomen structura {
    /* a vocante ponuntur */
         SchistusPetra petra;
    StereometriaVector foras;       /* unitarius, iacens */
    StereometriaVector secundum;    /* unitarius, iacens */
                   f32 fines[II];   /* capsae secundum 'foras' */
                   f32 longa;       /* dimidia, per 'secundum' */
                   f32 alta;
                   f32 transversa;  /* spatium iuncturarum per
                                      * ascensum */
                   f32 fractura;    /* 0 .. 1: ora inaequalis */
                   f32 folia;       /* 0 .. 1: margines soluti */
                   f32 commissurae; /* pars commissurarum aperta */
                   f32 cella;       /* 0 .. 3 */
                   f32 solae_supra; /* tabula SOLA (nulla vicina in
                                      * fasciculo suo) altior quam
                                      * hoc cadit; 0: nulla */
        SchistusCorpus  extra;
        SchistusSectio  sectio;      /* aut NIHIL: tabulae integrae */
          SchistusLima  lima;        /* aut NIHIL */
                   f32  fundus;      /* y ubi petra incipit */
       constans vacuum* contextus;
    /* a bibliotheca ponuntur */
                   s32  primus;      /* fasciculi */
                   s32  ultimus;
                   s32  iunctura;
                   s32  iuncturae;
                   s32  ordo;
                   s32  ordines;
                    i8* adsunt;      /* in 'labor' */
} SchistusMoles;

/*
 * @anguli: tres per triangulum, in axibus PETRAE, in @labor
 *
 * Redde: FALSUM si argumenta prava, memoria deficit aut nihil manet
 */
b32
schistus_molem_sculpere (
          SchistusMoles*  m,
                Piscina*  labor,
     StereometriaVector** anguli,
                    i32*  triangula);

#endif /* SCHISTUS_MOLES_H */
