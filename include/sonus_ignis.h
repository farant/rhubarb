/* sonus_ignis.h - SONUS IGNIS: focus ardens per exitum quem
 * sonus_ambiens iam tenet: murmur flammae sine fine (sonus_perpetuus)
 * et crepitus lignorum intervallis fortuitis (sonus_brevis)
 *
 * PLAGULAE "ignis" et "ignis_crepitus" si adsunt (forma.via)
 * anteponuntur; aliter sonitus generati (sonitus.h) sonant.
 *
 * Ludus quoque quadro dicit quantum ignis sonet; qui dicere desinit,
 * ignem tacet sine ullo iussu.
 *
 * USUS:
 *   sonus_ignis_parare(&ignis, &ambiens, semen);
 *   dum ardet, quoque quadro:  sonus_ignis_ponere(&ignis, 0.8f, 0.0f);
 *   quoque quadro, semper:     sonus_ignis_curare(&ignis, ms);
 */
/* <aedilis corpus="lib/sonus_ignis.c"/> */
#ifndef SONUS_IGNIS_H
#define SONUS_IGNIS_H

#include "latina.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "sonus_perpetuus.h"
#include "sors.h"

#define SONUS_IGNIS_CREPITUS  VI

nomen structura {
    SonusAmbiens* ambiens;
  SonusPerpetuus  murmur;
     SonusBrevis  crepitus[SONUS_IGNIS_CREPITUS];
            Sors  sors;
             f32  lucrum;     /* petitum */
             f32  positio;
             s64  alimentum;  /* ms restantia: sine ponere tacet */
             s64  mora;       /* ms ante crepitum proximum */
             i32  crepuit;    /* crepitus adhuc petiti */
} SonusIgnis;

/* @ambiens iam initiatus; exitum apertum non poscit. FALSUM: murmur
 * deest, ignis tacebit */
b32
sonus_ignis_parare (
      SonusIgnis* s,
    SonusAmbiens* ambiens,
             i64  semen);

/* quantum nunc sonet, 0 .. 1; @positio -1 sinistra .. 1 dextra */
vacuum
sonus_ignis_ponere (
    SonusIgnis* s,
           f32  lucrum,
           f32  positio);

/* quoque quadro, etiam cum ignis abest. Structura nullata: nihil */
vacuum
sonus_ignis_curare (
    SonusIgnis* s,
           s64  ms);

/* sine sono: transactis 'ms' crepitus unus si tempus eius venit (quis
 * crepitus, quantum). FALSUM: nullus adhuc */
b32
sonus_ignis_crepitum_sortiri (
    SonusIgnis* s,
           s64  ms,
           i32* index,
           f32* lucrum);

#endif /* SONUS_IGNIS_H */
