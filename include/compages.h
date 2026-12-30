/* compages.h - COMPAGES: res ex partibus, pictura et solida simul
 *
 * Res composita (arbor: truncus et coma) semel describitur, pars post
 * partem. Quaeque pars aut utrumque est aut alterum: triangula statuae
 * (statua.h) quae videntur, et solidum convexum (corpora_forma.h) quod
 * tangitur. Ambo ex EISDEM punctis fiunt, ergo quod videtur id
 * tangitur.
 *
 * Corpus cavum (cista aperta, corbis) ex parietibus suis fit. Partes se
 * penetrare licet, sed volumen communis loci bis numeratur.
 *
 * ORIGO rei: medium imi; y sursum. CERTITUDO: puncta sine <math.h>
 * fiunt, bita eadem in omni machina.
 *
 * USUS:
 *   compages_incipere(&s, piscina);
 *   cortex = compages_materia(&s, 104.0f, 74.0f, 50.0f);
 *   compages_conum(&s, COMPAGES_UTRUMQUE, cortex, imum, 0.2f, summum,
 *       0.15f, VIII);
 *   si (!compages_finire(&s, &compages)) ...
 *   quaeque pars in corpus:
 *     compages_pars_forma(&compages.partes[k], mensura, &convexum,
 *         &forma);
 *     corpora_formam_addere(mundus, corpus, &forma, NIHIL, &materia);
 */

#ifndef COMPAGES_H
#define COMPAGES_H

/* <aedilis corpus="lib/compages.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "piscina.h"
#include "statua.h"
#include "statua_structor.h"
#include "stereometria.h"

#define COMPAGES_PARTES_MAXIMAE  XXIV
#define COMPAGES_LATERA_MAXIMA   XVI

nomen enumeratio {
    COMPAGES_UTRUMQUE = ZEPHYRUM,
    COMPAGES_PICTA,         /* videtur, non tangitur */
    COMPAGES_OCCULTA        /* tangitur, non videtur */
} CompagesModus;

nomen structura {
          CorporaGenus genus;    /* CORPORA_SPHAERA aut _CONVEXUM */
    StereometriaVector puncta[CORPORA_ANGULI_MAXIMI];   /* sphaerae:
                                                         * centrum */
                   i32 numerus;
                   f32 radius;     /* sphaerae */
                   f32 densitas;   /* pars densitatis rei: coma levior
                                    * quam truncus */
} CompagesPars;

nomen structura {
          Statua* statua;
    CompagesPars* partes;
             i32  partium;
             f32  latitudo;    /* radius circuli circa originem qui
                                * solida desuper tegit */
             f32 extensio;    /* punctum solidum ab origine
                                * remotissimum */
                   f32 altitudo;    /* solidi summum */
    StereometriaVector medium; /* sphaerae minimae quae solida tegit:
                                * res iacens circa hoc quaeritur */
             f32 ambitus;     /* radius eius, a parte maiore */
} Compages;

nomen structura {
    StatuaStructor* structor;
           Piscina* piscina;
      CompagesPars  partes[COMPAGES_PARTES_MAXIMAE];
               i32  partium;
               f32  densitas;
               b32  fracta;
} CompagesStructor;

/* FALSUM si memoria deficit */
b32
compages_incipere (
    CompagesStructor* s,
             Piscina* piscina);

/* color 0 .. 255 */
s32
compages_materia (
    CompagesStructor* s,
                 f32  rubrum,
                 f32  viride,
                 f32  caeruleum);

/* partes deinde additae hanc densitatis rei partem habent; initio I */
vacuum
compages_densitatem (
    CompagesStructor* s,
                 f32  densitas);

/* capsa recta: @imum medium faciei imae, @mensura latera tota */
vacuum
compages_capsam (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  imum,
    StereometriaVector  mensura);

/* trabs ab @a ad @b: @latitudo secundum @latus (ad axem recte
 * redditur), @crassitudo trans utrumque */
vacuum
compages_trabem (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  latus,
                   f32  latitudo,
                   f32  crassitudo);

/* moles octo angulorum convexa, faciebus planis. @puncta k: I latus
 * alterum primi axis, II secundi, IV tertii; angulus VII primo
 * oppositus est */
vacuum
compages_molem (
               CompagesStructor* s,
                  CompagesModus  modus,
                            s32  materia,
    constans StereometriaVector* puncta);

/* conus truncatus utrimque clausus; radius ZEPHYRUM: cuspis. @latera
 * III .. COMPAGES_LATERA_MAXIMA */
vacuum
compages_conum (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  a,
                   f32  radius_a,
    StereometriaVector  b,
                   f32  radius_b,
                   i32  latera);

/* icosaedron cuius anguli per @asperitatem (0 .. 1) moventur */
vacuum
compages_glebam (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  centrum,
    StereometriaVector  radii,
                   f32  asperitas,
                   i32  semen);

/* solidum sphaera vera est, pictura LXXX facierum */
vacuum
compages_sphaeram (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  centrum,
                   f32  radius);

/* triangulum pictum solum, ab @intus aversum */
vacuum
compages_triangulum (
      CompagesStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus);

/* FALSUM si pars recusata est, partes nullae aut memoria deficit */
b32
compages_finire (
    CompagesStructor* s,
            Compages* compages);

/* pars @mensura aucta ut forma corporis. @convexum vocantis est et dum
 * forma vivat; sphaera id non tangit */
CorporaConvexumExitus
compages_pars_forma (
    constans CompagesPars* pars,
                      f32  mensura,
          CorporaConvexum* convexum,
             CorporaForma* forma);

#endif /* COMPAGES_H */
