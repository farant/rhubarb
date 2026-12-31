/* gressus.h - GRESSUS EX MENSURIS: ambulatio et cursus ex longitudine
 * crurum et celeritate, sine tabulis
 *
 * Crura longa lente et late, brevia celeriter gradiuntur: passus et
 * numerus graduum ex numero Froude (v v / g L) sequuntur, ut in
 * animalibus. Idem codex ergo vulpi, puero, giganti servit; ambulatio
 * paulatim cursus fit.
 *
 * PES STANS NON LABITUR: calx aut digiti cum solo eunt, exacte; planta
 * a calce ad digitos volvitur. Pes volans solum numquam secat. Genua
 * per artus.h solvuntur.
 *
 * Figura in loco manet, solum sub ea currit; ludus figuram eadem
 * celeritate movet. Genua necessaria sunt (tibia).
 *
 * USUS:
 *   gressum_parare(&g, &sceletus, celeritas, NIHIL);
 *   phasis += dt / g.duratio;
 *   statua_positura(statua, -1, 0, matrices);    aut positura quieta
 *   gressum_ponere(&g, matrices, phasis);
 */
#ifndef GRESSUS_H
#define GRESSUS_H

/* <aedilis corpus="lib/gressus.c"/> */

#include "latina.h"
#include "sceletus.h"
#include "stereometria.h"

/* mores figurae: I ubique = ordinarius */
nomen structura {
    f32 passus;        /* longitudo passus */
    f32 altitudo;      /* quam alte pedes tollantur */
    f32 saltus;        /* quantum corpus ascendat et descendat */
    f32 inclinatio;    /* corporis ante */
    f32 bracchia;      /* quantum oscillent */
    f32 nutatio;       /* corporis in latera */
} GressusMos;

nomen structura {
    constans Sceletus* sceletus;
           GressusMos  mos;
                  f32  celeritas;    /* unitates per secundam */
                  f32  duratio;      /* passuum duorum, secundae */
                  f32  cursus;       /* 0 ambulat .. 1 currit */
                  f32  onus;         /* pars temporis qua pes stat */
                  f32  crus;         /* longitudo coxa - talus */
                  f32  demissio;     /* pelvis infra quietem */
   StereometriaVector  tali[SCELETUS_LATERA];      /* in quiete */
   StereometriaVector  calces[SCELETUS_LATERA];    /* puncta plantae */
   StereometriaVector  digiti[SCELETUS_LATERA];
} Gressus;

/* @celeritas > 0. @mos: NIHIL = ordinarius. FALSUM: genua aut plantae
 * desunt */
b32
gressum_parare (
                Gressus* g,
      constans Sceletus* s,
                    f32  celeritas,
    constans GressusMos* mos);

/* @matrices: positura stans, mutantur. @phasis: 0..1, pars fracta
 * valet; 0 = calx sinistra solum tangit */
vacuum
gressum_ponere (
          constans Gressus* g,
        StereometriaMatrix* matrices,
                       f32  phasis);

#endif /* GRESSUS_H */
