/* eruditio.h - quae lusor didicit: litterae et verba cuiusque linguae
 *
 * INDEX UNUS ludi: lapides scripti litteras addunt, res inventae verba,
 * personae (sermo_mercatoris.h) ex eo sciunt quid explicandum sit. Cum
 * possessionibus lusoris servatur (possessiones.h).
 *
 * LITTERAE numeris notantur, qui in plagulis hominum sunt et numquam
 * mutantur: Iaponice signa ex kana.h; numerus intra linguam suam valet.
 * Ordo quo inventae sint et quotiens exercitae manent (hortus
 * lapidum). VERBA per id sarcinae linguae ("glans"); id quod sarcina
 * non iam habet manet. Structurae octetis conferuntur: quod vacat
 * zephyri sunt.
 */

#ifndef ERUDITIO_H
#define ERUDITIO_H

/* <aedilis corpus="lib/eruditio.c"/> */

#include "latina.h"
#include "chorda.h"
#include "kana.h"

#define ERUDITIO_SIGNA    256u
#define ERUDITIO_NULLUM   ERUDITIO_SIGNA  /* signum nullum */
#define ERUDITIO_EXERCITIA_MAXIMA  255u
#define ERUDITIO_VERBA    4096      /* octeti cum fine */
#define ERUDITIO_ID       48u       /* octeti id longissimi */
/* signa ut textus: "255:255," cuique, et finis */
#define ERUDITIO_LITTERAE (ERUDITIO_SIGNA * 8u + 1u)

/* additur solum in fine: numeri in tabulis possessionum sunt */
nomen enumeratio {
    LINGUA_IAPONICA = ZEPHYRUM,
    LINGUA_LATINA,
    LINGUA_HEBRAICA,
    LINGUA_GRAECA,
    LINGUA_CAMBRICA,
    LINGUAE
} Lingua;

nomen structura {
          i32 signorum;
           i8 ordo[ERUDITIO_SIGNA];       /* signa ut inventa sunt */
           i8 exercitia[ERUDITIO_SIGNA];  /* per signum, non per
                                           * ordinem */
    character verba[ERUDITIO_VERBA];   /* "emere,glans": ordine
                                        * octetorum; post finem
                                        * zephyri */
} EruditioLinguae;

nomen structura {
    EruditioLinguae linguae[LINGUAE];
} Eruditio;

vacuum
eruditio_incipere (
    Eruditio* e);

/* VERUM: novum est */
b32
eruditio_signum_discere (
    Eruditio* e,
      Lingua  lingua,
         i32  signum);

b32
eruditio_signum_notum (
    constans Eruditio* e,
               Lingua  lingua,
                  i32  signum);

i32
eruditio_signa_numerare (
    constans Eruditio* e,
               Lingua  lingua);

/* signum k-tum inventum (ab ZEPHYRO); ultra finem ERUDITIO_NULLUM */
i32
eruditio_signum_ordine (
    constans Eruditio* e,
               Lingua  lingua,
                  i32  k);

/* signum notum iterum ductum est; discere ipsum non numeratur.
 * FALSUM: ignotum. Numerus in EXERCITIA_MAXIMA sistit */
b32
eruditio_signum_exercere (
    Eruditio* e,
      Lingua  lingua,
         i32  signum);

i32
eruditio_signi_exercitia (
    constans Eruditio* e,
               Lingua  lingua,
                  i32  signum);

/* VERUM: novum est. FALSUM et si id pravum (a-z, 0-9, '-', '_') aut
 * locus deest */
b32
eruditio_verbum_discere (
    Eruditio* e,
      Lingua  lingua,
      chorda  id);

b32
eruditio_verbum_notum (
    constans Eruditio* e,
               Lingua  lingua,
               chorda  id);

i32
eruditio_verba_numerare (
    constans Eruditio* e,
               Lingua  lingua);

/* quidquid @alia novit addere; exercitia maiora manent */
vacuum
eruditio_unire (
             Eruditio* e,
    constans Eruditio* alia);

/* litterae Iaponicae ut dictum.h eas poscit */
KanaScita
eruditio_kana (
    constans Eruditio* e);

/* ad servandum: "5:3,17", signum et exercitia si qua. Legere: quod
 * pravum est praeteritur, cetera manent */
vacuum
eruditio_signa_scribere (
    constans Eruditio* e,
               Lingua  lingua,
            character  textus[ERUDITIO_LITTERAE]);

vacuum
eruditio_signa_legere (
    Eruditio* e,
      Lingua  lingua,
      chorda  textus);

/* verba ut textus: e->linguae[lingua].verba ipsa */
vacuum
eruditio_verba_legere (
    Eruditio* e,
      Lingua  lingua,
      chorda  textus);

#endif /* ERUDITIO_H */
