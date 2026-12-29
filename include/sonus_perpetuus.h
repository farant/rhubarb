/* sonus_perpetuus.h - SONUS PERPETUUS: res quae sonat DUM fit (rota
 * volvitur, machina currit), lucro ab ipso ludo gradatim posito, per
 * exitum quem sonus_ambiens iam tenet
 *
 * Tabula iterans semel incipit et vivit; ludus quoque gradu dicit
 * quantum sonet. Ludus qui dicere desinit (pausa, locus relictus) sonum
 * tacet sine ullo iussu: lucrum sine alimento intra
 * SONUS_PERPETUUS_ALIMENTUM ms cadit.
 *
 * TABULA: plagula tituli eius si adest (forma.via); aliter sonitus
 * generati (sonitus.h), strata plura simul mixta.
 *
 * USUS:
 *   sonus_perpetuus_parare(&p, &s, "rotae", STRATA, II, I);
 *   quoque gradu:  sonus_perpetuus_ponere(&p, 0.5f, 0.0f);
 *   quoque quadro: sonus_perpetuus_curare(&p, ms);
 */
/* <aedilis corpus="lib/sonus_perpetuus.c"/> */
#ifndef SONUS_PERPETUUS_H
#define SONUS_PERPETUUS_H

#include "latina.h"
#include "mixtura.h"
#include "sonitus.h"
#include "sonus_ambiens.h"

#define SONUS_PERPETUUS_ALIMENTUM  CXX   /* ms sine ponere: tacet */

/* campi legi possunt; soli per functiones mutantur */
nomen structura {
     SonusAmbiens* ambiens;
     constans f32* exempla;       /* NIHIL: tacet */
              i32  longitudo;
      MixturaAnsa  ansa;
              f32  lucrum;        /* petitum */
              f32  positio;
              f32  missum;        /* mixturae iussum */
              f32  missa_positio;
              s64  alimentum;     /* ms restantia */
} SonusPerpetuus;

/* @strata: sonitus simul mixti (amplitudo cuiusque pondus est; mora,
 * impetus, remissio neglegitur). Exitum apertum non poscit; exempla in
 * piscina soni ambientis. FALSUM: nec plagula nec sonitus, tacebit */
b32
sonus_perpetuus_parare (
              SonusPerpetuus* p,
                SonusAmbiens* s,
          constans character* fons,
    constans SonitusParametra* strata,
                          i32  numerus,
                          i64  semen);

/* quantum nunc sonet, 0 .. 1 (volumen formae superadditur) */
vacuum
sonus_perpetuus_ponere (
    SonusPerpetuus* p,
               f32  lucrum,
               f32  positio);

/* quoque quadro, etiam in pausa */
vacuum
sonus_perpetuus_curare (
    SonusPerpetuus* p,
               s64  ms);

#endif /* SONUS_PERPETUUS_H */
