/* dictum.h - dictum personae: verba quae sciuntur glossam habent
 *
 * Linea colloquii in lingua aliena. Verba manu notata sunt:
 *
 *   [corvus|カラス]の下に、[antrum|洞窟|どうくつ]がありますよ。
 *
 * [id|scriptura|lectio]: lectio (furigana) supra scripturam, glossa
 * infra SI verbum inventum est. Lectio abesse potest; id vacuum: lectio
 * sola, verbum quod colligi non potest. Kana communia in initio et fine
 * scripturae et lectionis sublata sunt:
 *   [emere|買います|かいます]
 * か super 買 solum ponit.
 *
 * SONI (kana.h): super kana quae lusor didicit sonus stat, ubi lectio
 * super kanji: eadem zona, numquam eodem loco, ergo cum glossa quae
 * infra est non concurrunt. Particulam aliter lectam scriptor notat:
 *   ここは{wa}
 * dat sonum "wa" unitati priori (は didicisse satis est).
 *
 * LINEA NON MOVETUR cum verbum aut littera discitur: spatium glossae
 * et soni semper servatur.
 *
 * Quid verbum significet et an inventum sit vocans dicit
 * (DictumVerbum): hic nihil servatur. Linea rumpitur ubi Unicode
 * permittit (runae_linea.h), numquam intra verbum notatum, et si fieri
 * potest ubi locutio finitur: post interpunctum aut ante verbum
 * notatum.
 *
 * Positiones in LXIV partibus pixeli, integrae: dispositio eadem in
 * omni machina. NONDUM: conformatio (accentus separati, ligaturae) et
 * textus mixtus bidirectionalis; sinistrorsum lineam TOTAM vertit.
 */

#ifndef DICTUM_H
#define DICTUM_H

/* <aedilis corpus="lib/dictum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "fusura.h"
#include "glyphotheca.h"
#include "kana.h"

nomen structura {
    chorda id;
    chorda sensus;       /* glossa */
       b32 inventum;
} DictumVerbum;

nomen structura {
    constans Fusura* fons;
    constans Fusura* fons_glossae;
                i32  pixela;           /* per quadratum: scriptura */
                i32  pixela_lectionis;
                i32  pixela_glossae;
                i32  latitudo;         /* maxima, pixela */
                b32  sinistrorsum;     /* sine sonis */
  constans KanaScita* kana;            /* NIHIL: soni nulli */
                i32  pixela_soni;
                b32  soni_lectionis;   /* et super lectiones, minores */
} DictumForma;

nomen enumeratio {
    DICTUM_SCRIPTURA = ZEPHYRUM,
    DICTUM_LECTIO,
    DICTUM_GLOSSA,
    DICTUM_SONUS,
    DICTUM_SONUS_LECTIONIS,
    DICTUM_GENERUM
} DictumGenus;

nomen structura {
    i32 genus;           /* DictumGenus */
    i32 glypha;
    s32 x;               /* LXIV partes pixeli */
    s32 y;               /* linea basis, pixela */
    i32 finis;           /* octeti textus nudi post quos apparet */
} DictumGlypha;

/* ubi verbum notatum iacet: ad monstrandum, tangendum */
nomen structura {
    chorda id;
       s32 verbum;       /* index in verbis vocantis; -I ignotum */
       b32 inventum;
       i32 linea;
       s32 x;            /* pixela, scriptura cum lectione */
       s32 y;
       i32 latitudo;
       i32 altitudo;
} DictumLocus;

/* unitas kana (kana.h), scita an non */
nomen structura {
       i32 initium;      /* in textu nudo, aut in lectione */
       i32 mensura;
       i32 signa[KANA_UNITATIS_SIGNA];
       i32 signorum;
       s32 ignotum;      /* signum primum discendum; -I nullum */
    chorda sonus;        /* qui apparet; vacuus si nullus */
       b32 lectionis;
       i32 linea;
       s32 x;            /* pixela, littera ipsa cum sono */
       s32 y;
       i32 latitudo;
       i32 altitudo;
} DictumSonus;

nomen structura {
            chorda  nudus;             /* textus sine notis */
      DictumGlypha* glyphae;
               i32  glypharum;
       DictumLocus* loci;
               i32  locorum;
       DictumSonus* soni;              /* ordine lectionis */
               i32  sonorum;
               i32  linearum;
               i32  latitudo;          /* pixela vere occupata */
               i32  altitudo;
               b32  totum_notum;       /* verba (cum id) inventa */
       DictumForma  forma;
} Dictum;

/* Omnia in piscinam. FALSUM: nota non clauditur ('[' sine ']', '{'
 * sine '}') */
b32
dictum_componere (
                   Dictum* d,
                   chorda  textus,
    constans DictumVerbum* verba,
                      i32  verborum,
     constans DictumForma* forma,
                  Piscina* piscina);

/* In imaginem RGBA, (x, y) = angulus sinister summus. colores[genus]:
 * 0x00RRGGBB. usque: octeti textus nudi iam dicti (textus gradatim
 * apparet); d->nudus.mensura = totum. */
vacuum
dictum_pingere (
    constans Dictum* d,
        Glyphotheca* g,
                 i8* pixela,
                i32  latitudo,
                i32  altitudo,
                s32  x,
                s32  y,
       constans i32* colores,
                i32  usque);

#endif /* DICTUM_H */
