/* kana.h - hiragana et katakana: quae una vox sint et quomodo sonent
 *
 * UNITAS: littera una (か) aut littera cum parva sequente (きゃ, ファ),
 * quae VOX UNA est. Sonus scriptura Hepburn: ka, kya, fa.
 *
 * Quod ex littera sola sciri potest hic est. Particulae は へ aliter
 * leguntur (wa, e): id scriptor dicti dicit, hic numquam conicitur.
 *
 * Hiragana et katakana eiusdem soni unitates DIVERSAE sunt: か scire
 * non est カ scire.
 */

#ifndef KANA_H
#define KANA_H

/* <aedilis corpus="lib/kana.c"/> */

#include "latina.h"
#include "chorda.h"

#define KANA_LITTERAE     88u    /* per scripturam, ab ぁ; ultima ー */
#define KANA_PARVAE       10u    /* 0: nulla; ぁぃぅぇぉゃゅょゎ */
#define KANA_NUMERUS      (II * KANA_LITTERAE * KANA_PARVAE)
#define KANA_SONUS_MAXIMUS  V    /* octeti cum NUL */

nomen structura {
          i32 index;             /* < KANA_NUMERUS; stabilis */
          i32 mensura;           /* octeti */
    character sonus[KANA_SONUS_MAXIMUS];
} KanaUnitas;

/* unitates quas lusor didicit. Memset ZEPHYRUM: nullae */
nomen structura {
    i32 partes[(KANA_NUMERUS + 31u) / 32u];
} KanaScita;

/* Unitas quae octeto @locus incipit; FALSUM si ibi kana non est.
 * Contextus textus legitur: っ consonantem sequentem duplicat (sonus
 * eius ea est), ー vocalem priorem producit. */
b32
kana_unitas (
        chorda  textus,
           i32  locus,
    KanaUnitas* u);

b32
kana_scita (
    constans KanaScita* s,
                   i32  index);

vacuum
kana_discere (
    KanaScita* s,
          i32  index);

#endif /* KANA_H */
