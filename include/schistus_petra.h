/*
 * schistus_petra.h - quod omnis genitor schisti cum aliis partitur:
 * axes petrae, unda laminarum, et vestis (materiae et coordinatae)
 *
 * Solidum in axibus PETRAE sculpitur (x ascensus, y normalis, z
 * directio): facies laminarum et iuncturae craticulam sequuntur.
 * Vertices demum in mundum vertuntur. Quia locus cuiusque anguli in
 * petra notus est, striae laminas sequuntur quaecumque inclinatio
 * est.
 */

#ifndef SCHISTUS_PETRA_H
#define SCHISTUS_PETRA_H

/* <aedilis corpus="lib/schistus_petra.c"/> */

#include "latina.h"
#include "piscina.h"
#include "schistus.h"
#include "schistus_superficies.h"
#include "statua_structor.h"
#include "stereometria.h"

#define SCHISTUS_PETRAE_FASCICULI  CCLVI
#define SCHISTUS_PETRAE_TABULAE    LXIV
#define SCHISTUS_PETRAE_TONI       III

nomen structura {
      constans f32* valores;      /* familiae */
    SchistusCampus  campus;
               i32  semen;
               s32  basis;        /* fasciculus campi in origine */
               f32  locus_basis;
               f32  gradus;       /* cella craticulae */
               f32  imum;         /* y infima quae pingitur */
               f32  longa;        /* dimidia secundum directionem */
               f32  cardo;        /* ascensus circa quem iuncturae
                                   * obliquae vertuntur */
} SchistusPetra;

/* materiae: TONI per faciem; fasciculus et tabula tonum suum habent */
nomen structura {
    s32 indices[SCHISTUS_FACIERUM][SCHISTUS_PETRAE_TONI];
    b32 plana;        /* sine textura: canus unus */
} SchistusVestis;

/*
 * schistus_petram_parare - campum et locum in petra ex semine
 *
 * gradus, imum, longa, cardo vocans ponit. FALSUM si argumenta NIHIL
 */
b32
schistus_petram_parare (
     constans f32* valores,
              i32  semen,
    SchistusPetra* petra);

/* fortuitum [0, 1) ex duobus indicibus et rivo */
f32
schistus_petrae_fortuna (
    constans SchistusPetra* petra,
                       s32  a,
                       s32  b,
                       i32  rivus);

/* facies ima fasciculi secundum normalem, ab origine petrae */
f32
schistus_petrae_locus (
    constans SchistusPetra* petra,
                       s32  fasciculus);

/* normalis iuncturae in axibus petrae: directio, paulum in lamina
 * gyrata (numquam recta: murus esse videretur, 10.1.5) */
StereometriaVector
schistus_petrae_iunctura (
    constans SchistusPetra* petra,
                       s32  fasciculus,
                       s32  iunctura);

/* punctum petrae in mundum versum, cum undis lenibus */
StereometriaVector
schistus_petrae_in_mundum (
    constans SchistusPetra* petra,
        StereometriaVector  punctum);

/*
 * schistus_vestem_parare - materias in structorem addere
 *
 * @plana: color canus unus sine textura (forma sola iudicanda)
 *
 * Redde: FALSUM si memoria deficit
 */
b32
schistus_vestem_parare (
    constans SchistusPetra* petra,
                       b32  plana,
            StatuaStructor* structor,
                   Piscina* labor,
            SchistusVestis* vestis);

/*
 * schistus_petram_pingere - reticulum petrae in statuam
 *
 * @anguli: tres per triangulum, in axibus petrae
 * @primus, @ultimus: fasciculi quos reticulum tangit
 *
 * Planum laminae (normalis prope normalem petrae) s directionem, t
 * ascensum habet; margo fractus s secundum faciem, t NORMALEM.
 * Quaeque tabula textura sua utitur: striae in iuncturis franguntur
 * (10.2.4). Triangula tota infra imum omittuntur.
 */
vacuum
schistus_petram_pingere (
         constans SchistusPetra* petra,
        constans SchistusVestis* vestis,
                 StatuaStructor* structor,
    constans StereometriaVector* anguli,
                            i32  triangula,
                            s32  primus,
                            s32  ultimus);

#endif /* SCHISTUS_PETRA_H */
