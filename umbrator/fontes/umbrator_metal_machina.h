/* umbrator_metal_machina.h - textus Metal per compilatorem SYSTEMATIS
 * probatus (porta umbrator; project-specs/umbrator-spec.md VII)
 *
 * Emissor Metal (umbrator_metal.h) textum scribit; hic textus ille
 * machinae vero datur: compilatur et, si introitus nominantur, par
 * vertex + pixelum in apparatum picturae ligatur (attributa verticum
 * ex ipsa functione lecta, data verticum in sede IV: vide
 * umbrator_metal.h). NIHIL pingitur.
 *
 * Compilator in Mac solo est (Metal.framework, compilator temporis
 * cursus: instrumentum 'xcrun metal' NON requiritur). Alibi
 * umbrator_metal_machina_adest FALSUM reddit et probare semper
 * FALSUM cum nuntio.
 *
 * Variantes: _macos.m, _posix.c, _windows.c.
 */

#ifndef UMBRATOR_METAL_MACHINA_H
#define UMBRATOR_METAL_MACHINA_H

#include "latina.h"

/* VERUM = compilator Metal et machina graphica adsunt */
b32
umbrator_metal_machina_adest (vacuum);

/* textus (octeto nullo terminatus) compilatur; monita ut errores.
 * vertex et pixelum non NIHIL: introitus illi in apparatum picturae
 * ligantur (meta coloris RGBA16F, profunditas D32F). Ambo NIHIL:
 * compilatio sola.
 *
 * VERUM = bene. Aliter in 'nuntius' textus compilatoris (truncatus
 * ad nuntii_mensura - I; locos fontis NOSTRI nominat ubi '#line'
 * adest). nuntius NIHIL licet. */
b32
umbrator_metal_machina_probare (
    constans character* textus,
    constans character* vertex,
    constans character* pixelum,
             character* nuntius,
                   i32  nuntii_mensura);

#endif /* UMBRATOR_METAL_MACHINA_H */
