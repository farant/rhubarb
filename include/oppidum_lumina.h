/* oppidum_lumina.h - UBI OPPIDUM NOCTE LUCEAT, ut data: lucernae in
 * locis publicis, lucerna tabernae, ignes pistrini et ferrariae, et
 * fenestrae quae intus lucernam habent. Pictura et lux aliunde
 * (ambulator_lumina.h).
 *
 * Semen idem: loca eadem. Loca in axibus oppidi (OPPIDUM_UNITAS).
 *
 * USUS:
 *   n = oppidum_lumina_legere(o, munia, lumina, MAXIMAE);
 *   v = oppidum_vitra_legere(o, vitra, MAXIMA);
 *   si (oppidum_vitrum_lucet(vitra[k].grex, minuta)) ...
 */
#ifndef OPPIDUM_LUMINA_H
#define OPPIDUM_LUMINA_H

/* <aedilis corpus="lib/oppidum_lumina.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "oppidum_munia.h"

#define OPPIDUM_LUMINA_MAXIMA     XCVI
#define OPPIDUM_VITRA_MAXIMA      M
#define OPPIDUM_VITRORUM_GREGES   XVI
#define OPPIDUM_LUMINIS_DIRECTIO  1024
#define OPPIDUM_LUCERNAE_FORAS    XX         /* a pariete: 0.31 */

enumeratio {
    OPPIDUM_LUMEN_LUCERNA = 0,   /* in pariete, ab hoc modulo posita */
    OPPIDUM_LUMEN_TABERNAE,      /* lucerna quam munia iam suspenderunt */
    OPPIDUM_LUMEN_FURNUS,        /* ignes: ardent dum locus laborat */
    OPPIDUM_LUMEN_FORNAX
};

nomen structura {
    s32 genus;
    s32 locus;       /* in munia->loci; -I: nullus */
    s32 x;           /* flamma */
    s32 y;
    s32 z;
    s32 d_x;         /* a pariete foras, OPPIDUM_LUMINIS_DIRECTIO */
    s32 d_z;
} OppidumLumen;

/* fenestra quae vesperi lucet: medium in pariete */
nomen structura {
    s32 x;
    s32 z;
    s32 imum;
    s32 altitudo;
    s32 d_x;
    s32 d_z;
    s32 grex;        /* 0 .. OPPIDUM_VITRORUM_GREGES - I */
} OppidumVitrum;

/*
 * oppidum_lumina_legere
 *
 * @m: NIHIL licet: ignes et puteus absunt. Post oppidum_munia_occupare,
 *     ne lucerna in officina pendeat
 *
 * Ordo: ignes et taberna; portae, puteus, scalarum capita, arcus, area;
 * ianuae solum ubi via longe obscura est. Lucernae nec intra aedificium
 * nec sub arcu nec ante fenestram stant.
 *
 * Redde: numerus
 */
s32
oppidum_lumina_legere (
         constans Oppidum* o,
    constans OppidumMunia* m,
             OppidumLumen* lumina,
                      s32  maxima);

/* Redde: numerus fenestrarum quae umquam lucent (pars earum quarum domus
 * focum habet) */
s32
oppidum_vitra_legere (
    constans Oppidum* o,
       OppidumVitrum* vitra,
                 s32  maxima);

/* an in grege vigiletur: vesperi usque ad horam gregis suam, quidam
 * mane. Crepusculum non spectat. @minuta: diei */
b32
oppidum_vitrum_lucet (
    s32 grex,
    s32 minuta);

/* quando grex crepusculo accendatur: 0 primus .. FIXUS_UNUM ultimus */
s32
oppidum_vitrorum_mora (
    s32 grex);

#endif /* OPPIDUM_LUMINA_H */
