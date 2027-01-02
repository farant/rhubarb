/* sermo_vicanorum.h - vicani loquuntur: quis prope lusorem quid dicat,
 * et bullae super capita eorum
 *
 * Oppidum ignorat: vocans quoque quadro dicit qui adsint, quam artem
 * exerceant, ubi stent, quam longe absint. Genti cuique lingua una est
 * (meles Iaponice, corvi Latine, salamandrae Cambrice); textus et
 * litterae ex sarcina linguae leguntur (linguae/iaponica/vicani.tsv,
 * linguae/latina/vicani.tsv, linguae/cambrica/vicani.tsv).
 *
 * LEGES:
 *   - Unus tantum lusorem alloquitur: proximus qui nuper non dixit;
 *     primum salutat, deinde de arte, loco, tempore narrat.
 *   - Bini inter se loquentes simul audiri possunt: colloquium in tribus
 *     partibus, quisque lingua sua (partes eaedem in omni sarcina).
 *   - Linea minime nuper dicta eligitur; inter pares propria communi
 *     praefertur.
 *   - Recedente lusore bulla pallescit.
 *
 * PLAGULA vicani.tsv, campi quinque: quis, ubi, quando, textus (notis
 * dicti, dictum.h), sensus Anglice.
 *   quis:    ars aut "omnes"; "salus:ARS"; "colloquium:TITULUS:PARS".
 *            Ars "viator-it" et ei convenit qui "viator-it-ad" est
 *   ubi:     - area ianua ecclesia specula puteus porta
 *   quando:  - aut mane dies nox pluvia serenum hiems, per '+' iuncta
 *
 * USUS:
 *   sermo_vicanorum_incipere(&s, semen);
 *   sermo_vicanorum_linguam_addere(&s, LINGUA_LATINA, "linguae/latina",
 *       "latina.ttf", piscina);
 *   sermo_vicanorum_ligare(&s, pictrix);
 *   quoque gradu: sermo_vicanorum_eruditionem_ponere(&s, &eruditio);
 *       sermo_vicanorum_gradui(&s, vicani, numerus, tempora, FALSUM, ms);
 *   post scaenam: sermo_vicanorum_pingere(&s, &oculus, x, y, latitudo,
 *       altitudo, &areae);
 *   sermo_vicanorum_claudere(&s);              (ante pictricem)
 */

#ifndef SERMO_VICANORUM_H
#define SERMO_VICANORUM_H

/* <aedilis corpus="lib/sermo_vicanorum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "dicta_tabula.h"
#include "eruditio.h"
#include "kana.h"
#include "pictrix.h"
#include "piscina.h"
#include "sermo_bulla.h"
#include "sors.h"
#include "statua_pictura.h"
#include "stereometria.h"

#define SERMO_VICANI_MAXIMI   CXXVIII
#define SERMO_VOCES           III     /* bullae linguae cuiusque */
#define SERMO_LINGUAE         III
#define SERMO_PARTES          III     /* colloquii */

nomen enumeratio {
    SERMO_LOCUS_NULLUS = ZEPHYRUM,
    SERMO_LOCUS_AREA,
    SERMO_LOCUS_IANUA,
    SERMO_LOCUS_ECCLESIA,
    SERMO_LOCUS_SPECULA,
    SERMO_LOCUS_PUTEUS,
    SERMO_LOCUS_PORTA,
    SERMO_LOCI
} SermoLocus;

/* tempora: signa iuncta */
#define SERMO_TEMPUS_MANE     I
#define SERMO_TEMPUS_DIES     II      /* neque mane neque nox */
#define SERMO_TEMPUS_NOX      IV
#define SERMO_TEMPUS_PLUVIA   VIII
#define SERMO_TEMPUS_SERENUM  XVI
#define SERMO_TEMPUS_HIEMS    XXXII

/* unus eorum qui adsunt; index in serie quadro in quadrum idem maneat */
nomen structura {
    constans character* ars;         /* "pistor" ... */
                Lingua  lingua;
            SermoLocus  locus;
    StereometriaVector  caput;       /* punctum super caput */
                   f32  distantia;   /* a lusore */
                   s32  socius;      /* cum quo loquitur; -I nullus */
                   b32  dicit;       /* gestus: nunc ipse loquitur */
                   b32  tacet;       /* bucina in ore */
                   b32  latet;       /* paries inter eum et lusorem */
                   b32  peregrinus;  /* viator: salutat ut omnes, sed
                                      * quae de oppido dicunt tacet */
} SermoVicanus;

nomen enumeratio {
    SERMO_GENUS_SOLUS = ZEPHYRUM,
    SERMO_GENUS_SALUS,
    SERMO_GENUS_COLLOQUIUM
} SermoGenus;

nomen structura {
    SermoGenus genus;
        chorda ars;                  /* vacua: omnes */
        chorda titulus;              /* colloquii */
           i32 pars;                 /* colloquii, ab I */
    SermoLocus locus;
           i32 tempora;              /* omnia adesse debent */
        chorda textus;
           i64 ultimum;              /* quando dicta; 0: numquam */
} SermoRegula;

nomen structura {
            SermoBulla bulla;
                   s32 quis;         /* index vicani */
    StereometriaVector caput;        /* ultimum notum */
} SermoVox;

nomen structura {
            b32  valet;
         Lingua  lingua;
    DictaTabula  dicta;               /* verba tantum */
      KanaScita  kana;
    SermoRegula* regulae;
            i32  regularum;
       SermoVox  voces[SERMO_VOCES];
} SermoLinguae;

/* linea quae nunc dicitur */
nomen structura {
    SermoVox* vox;                   /* NIHIL: nulla */
         i32  aetas;                 /* ms ex quo incepta est */
         i32  mora;                  /* ms ex quo finita est */
} SermoDictio;

nomen structura {
             b32 valet;
    SermoLinguae linguae[SERMO_LINGUAE];
             i32 linguarum;
        Eruditio eruditio;
             b32 eruditio_nota;
            Sors sors;
             i64 numerator;
    /* singuli */
             i32 requies[SERMO_VICANI_MAXIMI];   /* ms donec iterum */
             b32 salutatus[SERMO_VICANI_MAXIMI];
     SermoDictio solus;
             i32 pausa;
             b32 salus;      /* solus nunc salutat */
             s32 narraturus; /* peregrinus: salutavit, statim de se
                              * narrabit; -I nullus */
    /* colloquium */
     SermoDictio colloquium;
             s32 socii[II];          /* [0] incepit; -I: nullum */
          chorda titulus;
             i32 pars;
             i32 colloquii_pausa;
} SermoVicanorum;

vacuum
sermo_vicanorum_incipere (
    SermoVicanorum* s,
               i64  semen);

/* @sarcina: directorium cum verba.tsv, vicani.tsv, @litterae. FALSUM:
 * aliquid deest aut male scriptum est; gens ea tacet */
b32
sermo_vicanorum_linguam_addere (
         SermoVicanorum* s,
                 Lingua  lingua,
     constans character* sarcina,
     constans character* litterae,
                Piscina* piscina);

/* post linguas additas. FALSUM: umbrator non vertitur */
b32
sermo_vicanorum_ligare (
    SermoVicanorum* s,
           Pictrix* pictrix);

/* post pictrix_restituere */
b32
sermo_vicanorum_restituere (
    SermoVicanorum* s);

vacuum
sermo_vicanorum_claudere (
    SermoVicanorum* s);

/* ut sermo_eruditionem_ponere */
vacuum
sermo_vicanorum_eruditionem_ponere (
       SermoVicanorum* s,
    constans Eruditio* eruditio);

/* @tempora: SERMO_TEMPUS_*. @alius: mercator nunc loquitur, nemo novus
 * lusorem alloquitur. @numerus ZEPHYRUM: nemo adest, omnia pallescunt */
vacuum
sermo_vicanorum_gradui (
           SermoVicanorum* s,
    constans SermoVicanus* vicani,
                      i32  numerus,
                      i32  tempora,
                      b32  alius,
                      i32  ms);

vacuum
sermo_vicanorum_pingere (
           SermoVicanorum* s,
    constans StatuaOculus* oculus,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
               SermoAreae* areae);

/* quid vicanus @index nunc dicat, cum notis; "" si tacet */
constans character*
sermo_vicani_textus (
    constans SermoVicanorum* s,
                        s32  index);

/* peregrinus salutavit et post momentum narrabit: maneat */
b32
sermo_vicani_exspectat (
    constans SermoVicanorum* s,
                        s32  index);

#endif /* SERMO_VICANORUM_H */
