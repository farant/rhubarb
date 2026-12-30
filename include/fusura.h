/* fusura.h - lector plagularum fontium (acervus textus, stratum II)
 *
 * Fusura = opus fusoris litterarum. Plagula fontis (TrueType,
 * OpenType, collectio) SEMEL aperitur et probatur: tabulae intra
 * plagulam, mensurae tabularum numeris suis sufficientes. Postea
 * octeti IN LOCO leguntur: nulla copia, nulla allocatio. Octeti
 * vocantis sunt et diutius quam Fusura vivere debent.
 *
 * QUAE HIC PROBANTUR: directorium, head, maxp, hhea, hmtx, cmap, et
 * loca/glyf aut caput CFF. Lineamenta glypharum singularum
 * (lineamenta.h) ipsa fines suos probant: plagula mala vitium reddit,
 * numquam extra octetos legit.
 *
 * UNITATES: omnia in unitatibus fontis (unitates per quadratum).
 * Nullus fluitans.
 *
 * NONDUM: GSUB, GPOS, fvar (fons variabilis forma ordinaria legitur),
 * metricae verticales, WOFF.
 */

#ifndef FUSURA_H
#define FUSURA_H

/* <aedilis corpus="lib/fusura.c"/> */

#include "latina.h"

nomen enumeratio {
    FUSURA_BONA = ZEPHYRUM,
    FUSURA_TRUNCATA,           /* octeti ante finem desinunt */
    FUSURA_FORMA_IGNOTA,       /* nec TrueType nec OpenType nec TTC */
    FUSURA_TABULA_DEEST,       /* tabula necessaria abest */
    FUSURA_TABULA_MALA,        /* tabula numeris suis non sufficit */
    FUSURA_CMAP_DEEST,         /* nullus index Unicode quem legimus */
    FUSURA_STATUS_NUMERUS
} FusuraStatus;

/* Pars octetorum plagulae; mensura ZEPHYRUM = abest */
nomen structura {
    constans i8* datum;
            i32  mensura;
} FusuraTabula;

nomen enumeratio {
    FUSURA_LINEAMENTA_GLYF = I,   /* curvae quadraticae */
    FUSURA_LINEAMENTA_CFF         /* curvae cubicae */
} FusuraLineamenta;

/* Index CFF: series rerum. 'positiones' ad seriem numerorum monstrat */
nomen structura {
    FusuraTabula octeti;        /* index totus */
             i32 numerus;
             i32 latus;         /* octeti cuiusque positionis: I-IV */
             i32 datum_initium; /* ubi res prima incipit */
} FusuraIndexCff;

nomen structura {
      FusuraTabula  tabula;
    FusuraIndexCff  litterae;       /* CharStrings */
    FusuraIndexCff  communes;       /* subroutinae globales */
    FusuraIndexCff  propriae;       /* fons sine CID: subroutinae */
    FusuraIndexCff  partes;         /* CID: FDArray */
      FusuraTabula  electio;        /* CID: FDSelect ad finem tabulae */
               b32  cid;
} FusuraCff;

/* Omnia aperta: instrumenta sequentia intus legere licet */
nomen structura {
      FusuraTabula  plagula;
               i32  glyphae;        /* numerus glypharum */
               i32  unitates;       /* unitates per quadratum */
               s32  ascensus;       /* supra lineam basis, positivus */
               s32  descensus;      /* infra, NEGATIVUS (ut hhea) */
               s32  intervallum;    /* inter lineas additum */
               i32  metricae;       /* paria in hmtx */
  FusuraLineamenta  genus;
               b32  loca_longa;
      FusuraTabula  hmtx;
      FusuraTabula  loca;
      FusuraTabula  glyf;
      FusuraTabula  cmap;           /* subtabula electa */
               i32  cmap_forma;     /* IV, VI aut XII */
         FusuraCff  cff;
} Fusura;

/* Quot fontes in plagula: TTC > I, plagula simplex I, mala ZEPHYRUM */
i32
fusura_numerus (
    constans i8* octeti,
            i32  mensura);

/* Aperire et probare. ordo: qui fons collectionis (simplex: 0).
 * Si non FUSURA_BONA, *f vacua est. */
FusuraStatus
fusura_aperire (
          Fusura* f,
     constans i8* octeti,
             i32  mensura,
             i32  ordo);

/* causa vitii, Anglice (utenti monstranda) */
constans character*
fusura_status_nomen (
    FusuraStatus status);

/* Tabula per signum IV litterarum; mensura ZEPHYRUM si abest */
FusuraTabula
fusura_tabula (
      constans Fusura* f,
                  i32  ordo,
    constans character* signum);

/* Glypha runae; ZEPHYRUM (.notdef) si fons eam non habet */
i32
fusura_glypha (
    constans Fusura* f,
                s32  runa);

/* Progressus horizontalis glyphae, unitates fontis */
s32
fusura_progressus (
    constans Fusura* f,
                i32  glypha);

/* Margo sinister: ab origine ad xMin glyphae, unitates fontis */
s32
fusura_margo (
    constans Fusura* f,
                i32  glypha);

/* Res indicis CFF; mensura ZEPHYRUM si extra indicem aut mala */
FusuraTabula
fusura_index_res (
    constans FusuraIndexCff* ix,
                        i32  ordo);

/* Subroutinae propriae glyphae (CID: per FDSelect partis suae) */
FusuraIndexCff
fusura_cff_propriae (
    constans Fusura* f,
                i32  glypha);

#endif /* FUSURA_H */
