/* stelae_notae.h - QUAE LITTERA in quo lapide mundi sit, et quid lusor
 * ibi iam fecerit
 *
 * Lapis intactus litteram NON habet: cum primum aperitur ludus eam ex
 * eis eligit quae lusori adhuc desunt, et lapis eam in illo servato
 * semper tenet. Nullus ergo lapis geminus est, et servata duo in eodem
 * lapide litteras diversas habere possunt.
 *
 * ELECTIO: litterae ordine usus (quam saepe mercator eas dicat); ex VIII
 * primis quae desunt ea cuius VERBUM loco convenit (か kawa ad aquam),
 * aliter prima. Post decimam quartus quisque lapis katakana dat. Iuxta
 * castra semper utilissima. Omnibus notis: ea quae minime exercita est,
 * et lapis glandem dat.
 *
 * Index cum possessionibus servatur (possessiones.h). PURUM.
 */
#ifndef STELAE_NOTAE_H
#define STELAE_NOTAE_H

/* <aedilis corpus="lib/stelae_notae.c"/> */

#include "latina.h"
#include "chorda.h"
#include "eruditio.h"

#define STELAE_NOTARUM         512u
/* "-2147483648:-32768:-32768:-32768:1:255:1," cuique, et finis */
#define STELAE_NOTAE_LITTERAE  (STELAE_NOTARUM * 44u + 1u)
#define STELAE_PROPINQUAE      VIII    /* ex quot primis eligatur */

/* additur solum in fine */
nomen enumeratio {
    STELAE_AD_AQUAM = ZEPHYRUM,
    STELAE_IN_COLLE,
    STELAE_AD_SILVAM,
    STELAE_IN_PRATO,
    STELAE_AD_CASTELLUM,
    STELAE_AD_ANTRUM,
    STELAE_AD_CASTRA,
    STELAE_LOCI,
    STELAE_UBIQUE = STELAE_LOCI
} StelaeLocus;

/* quis lapis: mundus (semen et orbis), cella, suus an castrorum */
nomen structura {
    s32 terrenum;
    s32 orbis;                 /* stelae_orbis_clavis */
    s32 cella_x;
    s32 cella_z;
    i32 castrorum;             /* 0 aut I */
} StelaeId;

nomen structura {
    StelaeId id;
         i32 signum;           /* kana.h */
         i32 perfecta;         /* 0: aperta, nondum ducta; I */
} StelaeNota;

/* octetis confertur: post numerum zephyri */
nomen structura {
           i32 numerus;
    StelaeNota notae[STELAE_NOTARUM];
} StelaeNotae;

nomen enumeratio {
    STELAE_EXERCITA = ZEPHYRUM,    /* iam perfecta erat */
    STELAE_LITTERA_NOVA,
    STELAE_GLANS                   /* littera iam nota: glans debetur */
} StelaeFructus;

/* verbum quod a littera incipit */
nomen structura {
                    i32  runa;
            StelaeLocus  locus;
     constans character* verbum;       /* hiragana, UTF-8 */
     constans character* id;           /* in sarcina linguae */
     constans character* anglice;
} StelaeVerbum;

vacuum
stelae_notas_incipere (
    StelaeNotae* n);

constans StelaeNota*
stelae_nota (
    constans StelaeNotae* n,
       constans StelaeId* id);

/* littera lapidi intacto danda (signum kana) */
i32
stelae_signum_eligere (
    constans StelaeNotae* n,
       constans Eruditio* e,
             StelaeLocus  locus);

/* nota lapidis, si deest creata. Tabula plena: vetustissima perfecta
 * cedit. @locus: ubi stet */
constans StelaeNota*
stelam_aperire (
             StelaeNotae* n,
       constans Eruditio* e,
       constans StelaeId* id,
             StelaeLocus  locus);

/* littera tota ducta est: eruditio augetur. Lapis aperiri debet */
StelaeFructus
stelam_perficere (
          StelaeNotae* n,
             Eruditio* e,
    constans StelaeId* id);

/* NIHIL: nullum verbum ab ea incipit (を, ん, katakana) */
constans StelaeVerbum*
stelae_verbum (
    i32 runa);

/* runa signi si lapis eam ferre potest (ductus habet), aut 0 */
i32
stelae_runa_signi (
    i32 signum);

/* "7:256:-3:12:0:45:1," */
vacuum
stelae_notas_scribere (
    constans StelaeNotae* n,
               character* textus);     /* STELAE_NOTAE_LITTERAE */

/* quod pravum est praeteritur, cetera manent */
vacuum
stelae_notas_legere (
    StelaeNotae* n,
         chorda  textus);

/* StelaeId.orbis: insulae duae eodem semine et latere lapides alios
 * habent. Vetus (@ex_saxis FALSUM) latus ipsum fert, ut servata prima;
 * insula ex ordine saxorum (orbis_insula.h) latus NEGATIVUM */
s32
stelae_orbis_clavis (
    s32 latus,
    b32 ex_saxis);

#endif /* STELAE_NOTAE_H */
