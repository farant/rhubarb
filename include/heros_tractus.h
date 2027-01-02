/* heros_tractus.h - TRACTUS ARCUS EX CORPORE: ubi haec figura arcum
 * teneat, quantum nervum trahat, quantum truncum vertat
 *
 * Nihil hic de figura scitur nisi quod in ea metimur: umeri, longitudo
 * bracchiorum, pectus, caput cum petaso. Ex multis habitibus is
 * eligitur in quo bracchia, nervus, sagitta et cornua extra corpus et
 * petasum manent dum nervus trahitur; inter eos qui bene habent is qui
 * longius trahit et a tergo melius videtur. Figura nova igitur nihil
 * praescribere debet.
 *
 * Sola pictura: quo sagitta volet, quam cito, quam graviter alibi
 * statuitur.
 *
 * USUS (semel cuique figurae, ad decimam fere secundae: figura in
 * ludo manente numquam iterum):
 *   heros_tractum_metiri(&t, statua, scala);
 *   heros_tractus_gradum(&t, tensio, &gradus);
 */
#ifndef HEROS_TRACTUS_H
#define HEROS_TRACTUS_H

/* <aedilis corpus="lib/heros_tractus.c"/> */

#include "latina.h"
#include "statua.h"
#include "stereometria.h"

/* arcus ipse, scala I: manubrium in origine, frons +z */
#define HEROS_ARCUS_CORNU    0.68f      /* cornu supra manubrium */
#define HEROS_ARCUS_NERVUS   (-0.14f)   /* nervus laxus */

/* unitates mundi; linea sagittae ab ante recta, a pedibus lusoris
 * numerata */
nomen structura {
                   b32 valet;       /* FALSUM: figura ossa heros.h non
                                     * habet */
                   f32 dextra;      /* linea sagittae a medio corpore */
                   f32 altum;       /* supra solum */
                   f32 ante[II];    /* manubrium: arcu laxo, pleno */
                   f32 via;         /* quantum nervus pleno retro it */
                   f32 versio[II];  /* trunci, radiantes: laxo, pleno */
                   f32 inclinatio[II];  /* radiantes, cornu summum
                                     * dextrorsum: laxo, pleno */
                   f32 arcus;       /* scala arcus picti, ad I */
    StereometriaVector poli[II];    /* quo cubiti spectent: sinister,
                                     * dexter */
    StereometriaVector sursum[II];  /* trunci et capitis stantis: */
    StereometriaVector frons[II];   /* quo axes eorum spectent */
                   f32 vitium;      /* 0: nihil corpus tangit; aliter
                                     * summa altitudinum */
} HerosTractus;

nomen structura {
    f32 ante;       /* manubrium */
    f32 nervus;     /* a manubrio, negativus */
    f32 versio;     /* radiantes */
    f32 inclinatio;
} HerosTractusGradus;

/* @scala: ab unitatibus statuae ad mundum. FALSUM, et @t->valet
 * FALSUM: figura aliena aut memoria deest */
b32
heros_tractum_metiri (
        HerosTractus* t,
     constans Statua* statua,
                 f32  scala);

/* @tensio 0 .. 1 */
vacuum
heros_tractus_gradum (
    constans HerosTractus* t,
                      f32  tensio,
       HerosTractusGradus* gradus);

/* post emissionem arcus paulum manet ubi fuit, tum redit: tensio qua
 * manubrium locandum est (nervus interim laxus). @ultima: tensio cum
 * sagitta abiret */
f32
heros_tractus_emissio (
    f32 ultima,
    f32 secundae);

#endif /* HEROS_TRACTUS_H */
