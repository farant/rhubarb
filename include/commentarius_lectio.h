/* commentarius_lectio.h - plagulas commentarii (commentarius.h) legere
 *
 * Plagula cursus lecta causas quadrorum tardorum reddit, quadra ipsa, et
 * quid in quadro uno factum sit. Plagula cursus qui non finitus est
 * (ruina, occisus) sine summa est: cetera legi possunt.
 */
/* <aedilis corpus="lib/commentarius_lectio.c"/> */
#ifndef COMMENTARIUS_LECTIO_H
#define COMMENTARIUS_LECTIO_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "commentarius.h"

#define LECTIO_TITULUS   LXIV
#define LECTIO_CULPAE    IV

nomen structura {
    i32 titulus;
    f64 excessus;     /* ms supra solitum */
    f64 propria;      /* ms */
} LectioCulpa;

nomen structura {
            i32 quadrum;
            s64 initium;       /* microsecundae a creatione */
            f64 ms;
            f64 typicum;
            i32 causa;
            f64 excessus;
            f64 charta;        /* ms chartae graphicae */
            f64 alienum;       /* centesimae machinae */
            f64 proprium;
            i32 missa;         /* octeti */
            f64 stetit;        /* ms quibus filum principale stetit */
    LectioCulpa culpae[LECTIO_CULPAE];
            i32 culparum;
} LectioTardum;

nomen structura {
    i32 titulus;
    i32 tarda;
    f64 excessus;
    f64 longissimum;
} LectioCausa;

nomen structura {
    i32 vocationes;
    f64 propria;       /* ms */
    f64 maxima;
} LectioPars;

nomen structura {
          chorda  textus;
       character  caput[CXXVIII];     /* ludus, dies, nota */
       character  tituli[COMMENTARII_TITULI_MAXIMI][LECTIO_TITULUS];
             i32  titulorum;
       character  lineae[COMMENTARII_LINEAE_MAXIMAE][LECTIO_TITULUS];
             i32  linearum;
    LectioTardum* tarda;              /* ordine temporis */
             i32  tardorum;
     LectioCausa  causae[COMMENTARII_TITULI_MAXIMI]; /* gravissima
                                       * prima */
             i32 causarum;
      LectioPars partes[COMMENTARII_TITULI_MAXIMI];
             b32 finita;             /* summa adest */
CommentariiSumma summa;              /* sine medianis */
             f64 totum;              /* ms */
} CommentariiLectio;

/* NIHIL si plagula deest aut commentarius non est */
CommentariiLectio*
commentarius_legere (
    constans character* via,
               Piscina* piscina);

/* spatium unum in quadro */
nomen structura {
    i32 linea;
    i32 titulus;
    i32 altitudo;      /* nidus */
    s64 initium;       /* microsecundae */
    s64 finis;
    b32 exspectatio;
} LectioSpatium;

/* spatia omnia quae [ab, ad] tangunt, linea quaque ordine initii.
 * Redde: numerum (ad @capacitas); ZEPHYRUM si secundae hae non
 * servatae sunt */
i32
commentarius_spatia_legere (
    constans CommentariiLectio* lectio,
                           s64  ab,
                           s64  ad,
                 LectioSpatium* spatia,
                           i32  capacitas);

/* plagula novissima directorii in @via (COMMENTARII_VIA). FALSUM si
 * nulla */
b32
commentarius_novissimum (
    constans character* directorium,
             character* via,
               Piscina* piscina);

#endif /* COMMENTARIUS_LECTIO_H */
