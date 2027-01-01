/* <aedilis corpus="lib/sonus_brevis.c"/> */
/* sonus_brevis.h - SONUS BREVIS: res quae semel sonat (saltus, nummus,
 * casus) per exitum quem sonus_ambiens iam tenet
 *
 * Exitus UNUS per processum est (auditus.h): effectus ergo mixturam
 * soni ambientis communicant. Ludus sine fundo sonoro sonum ambientem
 * cum strato quolibet aperit.
 *
 * USUS:
 *   sonus_brevis_parare(&s, "nummus", &NUMMUS, I, &nummus);
 *   sonus_brevis_sonare(&s, &nummus, 1.0f, 0.0f);
 *
 * PLAGULA tituli eius si adest (forma.via) anteponitur; aliter sonitus
 * generatus (sonitus.h) sonat: ludus sine ulla plagula sonat, et
 * plagula postea addita codicem non mutat. */

#ifndef SONUS_BREVIS_H
#define SONUS_BREVIS_H

#include "latina.h"
#include "sonitus.h"
#include "sonus_ambiens.h"

/* exempla in piscina soni ambientis; nullata: tacet */
nomen structura {
    constans f32* exempla;
             i32  longitudo;
} SonusBrevis;

/* @fons: titulus plagulae (NIHIL: nulla quaeritur). @parametra:
 * sonitus si plagula deest (NIHIL: nullus). Exitum apertum non poscit.
 * FALSUM: nec plagula nec sonitus, tacebit */
b32
sonus_brevis_parare (
                 SonusAmbiens* s,
           constans character* fons,
    constans SonitusParametra* parametra,
                          i64  semen,
                  SonusBrevis* sonus);

/* nunc sonare. @lucrum 0 .. 1 (volumen formae superadditur); @positio
 * -1 sinistra .. 1 dextra. FALSUM si exitus clausus, sonus vacuus aut
 * sedes nulla: ludus nihil curat */
b32
sonus_brevis_sonare (
            SonusAmbiens* s,
    constans SonusBrevis* sonus,
                     f32  lucrum,
                     f32  positio);


/* ==================================================
 * CONCURSUS: soni multi simul
 * ==================================================
 *
 * Ictus unus plene sonat; ubi multi eiusdem generis concurrunt,
 * quisque proximus lenior fit et idem sonus statim iteratus tacet, ne
 * turba clamor fiat. Tempus in exemplis (auditus_momentum).
 *
 * USUS:
 *   f32 lucrum = sonus_concursus_lucrum(&c, &licet, momentum, 1.0f);
 *   (vacuum)sonus_brevis_sonare(&s, &sonus, lucrum, 0.0f);
 */

/* nullatus: silentium fuit */
nomen structura {
    s64 momentum;      /* soni proximi */
    f32 congeries;     /* sonorum recentium pondera, evanescentia */
} SonusConcursus;

/* lucrum 0 .. 1 soni qui @momentum sonare vult; 0: taceat. @licet: soni
 * huius proprium, quando iterari possit (initio 0). @pondus: quantum
 * concursui addat, 1 solitum. Horologium retro actum: denuo incipit */
f32
sonus_concursus_lucrum (
    SonusConcursus* concursus,
               s64* licet,
               s64  momentum,
               f32  pondus);

#endif /* SONUS_BREVIS_H */
