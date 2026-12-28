/*
 * corpora_forma.h - corpora rigida: formae et moles earum
 *
 * Tres formae: sphaera, capsula (segmentum cum radio) et convexum
 * (solidum ex punctis). Forma in spatio SUO iacet; ubi in mundo sit
 * CorporaSitus dicit. Geometria sola: nihil de velocitate, tempore
 * aut pictura scit.
 *
 * CONVEXUM ex punctis quibuslibet struitur. Puncta duplicia aut
 * interiora abiciuntur, facies fere complanatae in polygonum unum
 * coeunt. Structura magnitudinis certae est, sine indicibus in
 * memoriam: ut octeti copiari potest.
 *
 * ARITHMETICA: + - * / sqrt fabs solum, ordine certo: eadem data
 * eadem bita in omni machina dant (stereometria.h). Nulla allocatio.
 *
 * USUS:
 *   si (corpora_convexum_struere(puncta, n, &saxum)
 *       == CORPORA_CONVEXUM_BONUM)
 *   {
 *       forma = corpora_forma_convexum(&saxum);
 *       corpora_moles_formae(&forma, 2.5f, &moles);
 *   }
 */

#ifndef CORPORA_FORMA_H
#define CORPORA_FORMA_H

/* <aedilis corpus="lib/corpora_forma.c"/> */

#include "latina.h"
#include "stereometria.h"

/* fines convexi finiti: V anguli, facies <= 2V - 4, costae <= 3V - 6 */
#define CORPORA_ANGULI_MAXIMI    XXXII
#define CORPORA_FACIES_MAXIMAE   LX
#define CORPORA_COSTAE_MAXIMAE   XC
#define CORPORA_ORAE_MAXIMAE     CLXXX   /* bis costae */
/* puncta data */
#define CORPORA_PUNCTA_MAXIMA    CCLVI

/* ubi forma sit: x mundi = vertere(versio, x formae) + positio */
nomen structura {
        StereometriaVector positio;
    StereometriaQuaternio  versio;    /* unitaria */
} CorporaSitus;

/* capsa axibus parallela */
nomen structura {
    StereometriaVector imum;
    StereometriaVector summum;
} CorporaCapsa;

/* planum faciei: normalis . x <= distantia intus */
nomen structura {
    StereometriaVector normalis;    /* unitaria, extra versa */
                   f32 distantia;
                    i8 initium;     /* index primus in orae[] */
                    i8 numerus;     /* anguli faciei, III aut plures */
} CorporaFacies;

/* costa inter duas facies; facies[ZEPHYRUM] eam ab a ad b percurrit,
 * facies[I] a b ad a; a < b */
nomen structura {
    i8 a;
    i8 b;
    i8 facies[II];
} CorporaCosta;

nomen structura {
    StereometriaVector anguli[CORPORA_ANGULI_MAXIMI];
         CorporaFacies facies[CORPORA_FACIES_MAXIMAE];
          CorporaCosta costae[CORPORA_COSTAE_MAXIMAE];
                    i8 orae[CORPORA_ORAE_MAXIMAE];   /* anguli facierum,
                                                        sinistrorsum ab
                                                        extra */
                   i32 angulorum;
                   i32 facierum;
                   i32 costarum;
                   i32 orarum;
    StereometriaVector medium;    /* medium angulorum: intus certe */
                   f32 mensura;   /* latus maximum capsae */
} CorporaConvexum;

/* cur convexum factum aut recusatum sit */
nomen enumeratio {
    CORPORA_CONVEXUM_BONUM = ZEPHYRUM,
    CORPORA_CONVEXUM_ARGUMENTUM,   /* NIHIL aut puncta nimis multa */
    CORPORA_CONVEXUM_NON_FINITUM,  /* coordinata infinita aut NaN */
    CORPORA_CONVEXUM_MENSURA,      /* latus maximum extra 1e-4 .. 1e6 */
    CORPORA_CONVEXUM_TENUE,        /* puncta pauca, in linea aut in
                                      plano: crassitudo minor quam
                                      millesima mensurae */
    CORPORA_CONVEXUM_ANGULI        /* plus quam CORPORA_ANGULI_MAXIMI
                                      anguli manent */
} CorporaConvexumExitus;

/* ordo numerorum ordinem tactus regit: noli mutare */
nomen enumeratio {
    CORPORA_SPHAERA = ZEPHYRUM,
    CORPORA_CAPSULA,
    CORPORA_CONVEXUM
} CorporaGenus;

nomen structura {
                CorporaGenus  genus;
          StereometriaVector  a;         /* centrum; caput capsulae */
          StereometriaVector  b;         /* caput alterum; sphaerae: a */
                         f32  radius;    /* convexi: ZEPHYRUM */
    constans CorporaConvexum* convexum;  /* vocantis; sphaerae et
                                            capsulae NIHIL */
} CorporaForma;

nomen structura {
                    f32 moles;
     StereometriaVector centrum;   /* punctum aequilibrii */
    StereometriaTernaria inertia;  /* circa centrum, axibus formae;
                                      symmetrica */
} CorporaMoles;


/* ========================================================================
 * SITUS
 * ======================================================================== */

CorporaSitus
corpora_situs_identitas (
    vacuum);

/* punctum formae in mundum */
StereometriaVector
corpora_situs_punctum (
      constans CorporaSitus* situs,
    StereometriaVector  punctum);

/* situs filii in parente: x = parens(filius(x)) */
CorporaSitus
corpora_situs_componere (
    constans CorporaSitus* parens,
    constans CorporaSitus* filius);

/* situs b ut ab a visus: a(relativus(x)) = b(x) */
CorporaSitus
corpora_situs_relativus (
    constans CorporaSitus* a,
    constans CorporaSitus* b);


/* ========================================================================
 * CONVEXUM
 * ======================================================================== */

/*
 * corpora_convexum_struere - solidum convexum punctorum
 *
 * Tolerantia est decies millesima mensurae: puncta propiora unum
 * sunt, et anguli minus a plano distantes in facie eius iacent. Omne
 * punctum datum intra omne planum manet (praeter rotundationem f32).
 *
 * Ordo punctorum figuram non mutat nisi intra tolerantiam; eadem
 * puncta eodem ordine eadem bita dant.
 *
 * Redde: CORPORA_CONVEXUM_BONUM, aut causa; tum *convexum nullatum
 */
CorporaConvexumExitus
corpora_convexum_struere (
    constans StereometriaVector* puncta,
                            i32  numerus,
                CorporaConvexum* convexum);

/* capsa: @dimidium latera dimidia, circa originem */
CorporaConvexumExitus
corpora_convexum_capsa (
    StereometriaVector  dimidium,
       CorporaConvexum* convexum);

/* causa ut textus, numquam NIHIL */
constans character*
corpora_convexum_causa (
    CorporaConvexumExitus exitus);

/* angulus remotissimus secundum @directionem; ex paribus primus */
i32
corpora_convexum_extremus (
    constans CorporaConvexum* convexum,
          StereometriaVector  directio);


/* ========================================================================
 * FORMAE
 * ======================================================================== */

CorporaForma
corpora_forma_sphaera (
    StereometriaVector centrum,
                   f32 radius);

CorporaForma
corpora_forma_capsula (
    StereometriaVector a,
    StereometriaVector b,
                   f32 radius);

/* convexum non copiatur: vivere debet dum forma vivit */
CorporaForma
corpora_forma_convexum (
    constans CorporaConvexum* convexum);

/* VERUM si forma adhiberi potest: numeri finiti, radius maior ZEPHYRO
 * (convexi: convexum structum) */
b32
corpora_forma_valida (
    constans CorporaForma* forma);

/* capsa formae in mundo, undique @margine aucta */
CorporaCapsa
corpora_forma_capsa (
    constans CorporaForma* forma,
    constans CorporaSitus* situs,
                      f32  margo);


/* ========================================================================
 * MOLES
 * ======================================================================== */

/*
 * corpora_moles_formae - moles, centrum, inertia ex densitate
 *
 * Redde: FALSUM (et *moles nullata) si forma invalida aut densitas
 * non finita aut non maior ZEPHYRO
 */
b32
corpora_moles_formae (
    constans CorporaForma* forma,
                      f32  densitas,
             CorporaMoles* moles);

/* moles eadem, forma per @situm mota */
CorporaMoles
corpora_moles_locare (
    constans CorporaMoles* moles,
    constans CorporaSitus* situs);

/*
 * corpora_moles_componere - partes in corpus unum
 *
 * Partes iam in eodem spatio sunt (corpora_moles_locare). Partes quae
 * se penetrant bis numerantur.
 *
 * Redde: FALSUM (et *tota nullata) si numerus ZEPHYRUM aut moles
 * tota non maior ZEPHYRO
 */
b32
corpora_moles_componere (
    constans CorporaMoles* partes,
                      i32  numerus,
             CorporaMoles* tota);

#endif /* CORPORA_FORMA_H */
