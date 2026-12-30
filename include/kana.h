/* kana.h - hiragana et katakana: quae una vox sint, quomodo sonent, et
 * quid lusor eorum iam sciat
 *
 * SIGNUM est quod seorsum discitur: littera nuda (か), parva (ゃ, っ),
 * duo puncta (が = か cum punctis), circulus (ぱ), productio (ー).
 * Hiragana et katakana signa DIVERSA habent, puncta quoque; vocans qui
 * puncta utrisque communia vult ambo simul discit.
 *
 * UNITAS est quod una voce legitur: littera cum parva sequente (きゃ) et
 * cum っ antecedente (って). Fines unitatis a scientia non pendent; sonus
 * pendet:
 *   きゃ   ambo scita "kya" super totam; き sola "ki" super き
 *   って   ambo scita "tte" super totam; て sola "te" super て
 *   が     か et puncta scita "ga"; aliter nihil
 *
 * Soni scriptura Hepburn. Particulae は へ aliter leguntur (wa, e): id
 * scriptor dicti dicit, hic numquam conicitur.
 */

#ifndef KANA_H
#define KANA_H

/* <aedilis corpus="lib/kana.c"/> */

#include "latina.h"
#include "chorda.h"

#define KANA_PER_SCRIPTURAM   96u
#define KANA_SIGNA            (II * KANA_PER_SCRIPTURAM)
/* numeri signorum in plagulis hominum servantur (eruditio.h): numquam
 * mutentur */
/* intra scripturam: 0 .. 85 litterae ab ぁ ordine Unicode */
#define KANA_PRODUCTIO        87u
#define KANA_PUNCTA           90u
#define KANA_CIRCULUS         91u
#define KANA_UNITATIS_SIGNA   IV     /* っ, littera, puncta, parva */
#define KANA_SONUS_MAXIMUS    V      /* octeti cum NUL */

/* signa quae lusor didicit. Memset ZEPHYRUM: nulla. Indices stabiles
 * sunt: servari possunt */
nomen structura {
    i32 partes[KANA_SIGNA / 32u];
} KanaScita;

nomen structura {
          i32 mensura;           /* octeti unitatis totius */
          i32 signa[KANA_UNITATIS_SIGNA];
          i32 signorum;
          s32 ignotum;           /* signum primum ignotum; -I nullum */
    /* sonus sciti; "" si nihil sonat. Super octetos [initium,
     * initium + sub) unitatis stat */
    character sonus[KANA_SONUS_MAXIMUS];
          i32 initium;
          i32 sub;
} KanaUnitas;

/* Unitas quae octeto @locus incipit; FALSUM si ibi kana non est.
 * @scita NIHIL: omnia sciuntur. ー vocalem priorem repetit, ergo textus
 * ante locum legitur. */
b32
kana_unitas (
                chorda  textus,
                   i32  locus,
    constans KanaScita* scita,
            KanaUnitas* u);

b32
kana_scita (
    constans KanaScita* s,
                   i32  signum);

vacuum
kana_discere (
    KanaScita* s,
          i32  signum);

/* signa omnia textus discere; "all": omnia quae sunt. Puncta et
 * circulus in utraque scriptura eadem notae sunt: semel discuntur */
vacuum
kana_textum_discere (
    KanaScita* s,
       chorda  textus);

/* signum idem alterius scripturae (か: カ) */
i32
kana_signum_alterum (
    i32 signum);

#endif /* KANA_H */
