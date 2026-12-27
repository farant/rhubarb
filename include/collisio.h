/* collisio.h - COLLISIO: capsa mobilis inter capsas cum signis
 *
 * Corpus (capsa axibus parallela) per capsas movetur et ab eis
 * sistitur. Geometria sola: neque gravitas, neque pictura, neque ludus
 * ullus. Vocans celeritatem tenet et motum gradus dat.
 *
 * AXES SINGULI, ordine x, z, y: in quoque spatium totum percurritur,
 * non finis solus, ergo corpus quamvis celere parietem quamvis tenuem
 * non transit. Ordo certus et arithmetica eadem: cursus iterum actus
 * eadem dat.
 *
 * GENERA:
 *   SOLIDA  undique sistit
 *   PERVIA  solum desuper cadentem sistit (tabulatum quod ab infra
 *           transitur)
 *   TACTUS  numquam sistit; collisio_tactum_quaerere eam invenit
 *
 * CAPSA MOBILIS (collisio_capsam_movere) corpora in se stantia vehit,
 * obstantia propellit; quod inter duas solidas premitur 'compressum'
 * fit, et vocans iudicat quid sequatur.
 *
 * TOLERANTIA: tactus intra COLLISIO_TOLERANTIA non est penetratio.
 * Corpus quod altius IAM in capsa est ab ea non sistitur: exire
 * potest, neque subito alio iactatur.
 */
#ifndef COLLISIO_H
#define COLLISIO_H

/* <aedilis corpus="lib/collisio.c"/> */

#include "latina.h"

#define COLLISIO_AXES        3u
#define COLLISIO_X           0u
#define COLLISIO_Y           1u          /* sursum positivum */
#define COLLISIO_Z           2u
#define COLLISIO_TOLERANTIA  (1.0f / 1024.0f)
#define COLLISIO_NULLA       0xFFFFFFFFu /* index: nulla capsa */

nomen enumeratio {
    COLLISIO_SOLIDA = ZEPHYRUM,
    COLLISIO_PERVIA,
    COLLISIO_TACTUS
} CollisioGenus;

nomen structura {
              i32 id;                     /* vocantis; hic non legitur */
    CollisioGenus genus;
              f32 minimum[COLLISIO_AXES];
              f32 maximum[COLLISIO_AXES];
} CollisioCapsa;

nomen structura {
    f32 minimum[COLLISIO_AXES];
    f32 mensura[COLLISIO_AXES];           /* supra 0 */
    b32 compressum;                       /* ponitur, numquam tollitur:
                                           * vocans tollit */
} CollisioCorpus;

/* quid motus effecerit. Indices in seriem capsarum datam, aut
 * COLLISIO_NULLA */
nomen structura {
    f32 motus[COLLISIO_AXES];             /* vere peractus */
    i32 ante[COLLISIO_AXES];              /* sistens versus + */
    i32 retro[COLLISIO_AXES];             /* versus -; retro[Y]:
                                           * solum */
} CollisioEffectus;

/* capsa ex centro et mensuris */
CollisioCapsa
collisio_capsa (
              i32 id,
    CollisioGenus genus,
              f32 x,
              f32 y,
              f32 z,
              f32 latitudo,
              f32 altitudo,
              f32 profunditas);

/*
 * collisio_movere - corpus per @motus movere
 *
 * @transit: VERUM: capsae PERVIAE hoc gradu non sistunt (lusor per
 *     tabulatum descendit)
 * @effectus: NIHIL licet
 *
 * Motus qui numerus non est pro 0 habetur. Capsae aequo intervallo:
 * prima seriei nominatur.
 */
vacuum
collisio_movere (
            CollisioCorpus* corpus,
    constans CollisioCapsa* capsae,
                       i32  numerus,
              constans f32* motus,
                       b32  transit,
          CollisioEffectus* effectus);

/*
 * collisio_capsam_movere - capsam @index seriei movere, corpora vehere
 * et propellere (ceterae capsae ea sistunt)
 *
 * Capsa ipsa semper totum motum peragit. TACTUS neminem movet; PERVIA
 * vehit et surgens tollit, numquam comprimit.
 *
 * Redde: quot corpora hoc motu compressa sint
 */
i32
collisio_capsam_movere (
     CollisioCapsa* capsae,
               i32  numerus,
               i32  index,
      constans f32* motus,
    CollisioCorpus* corpora,
               i32  corporum);

/* index capsae in qua corpus stat; COLLISIO_NULLA si nulla. Ex
 * pluribus: ea quae maximam partem corporis sustinet, deinde prima */
i32
collisio_solum (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsae,
                        i32  numerus);

/* corpus et capsa se intersecant (ultra tolerantiam)? */
b32
collisio_intersecat (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsa);

/* index primae capsae generis @genus quam corpus intersecat, ab @ab
 * incipiens; COLLISIO_NULLA si nulla. Ad omnes: iterum ab index + I */
i32
collisio_tactum_quaerere (
    constans CollisioCorpus* corpus,
     constans CollisioCapsa* capsae,
                        i32  numerus,
              CollisioGenus  genus,
                        i32  ab);

#endif /* COLLISIO_H */
