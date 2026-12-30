/* fauces.h - FAUCES: foramen in solo quod ducitur, res devorat, crescit
 *
 * Regulae solae: quo foramen eat et quam celeriter, quantum cum
 * volumine devorato crescat, quid devoratum sit, quando tollatur.
 * Quis ducat, quid vincat, quid videatur, ludus scit. Solum mundi
 * (corpora.h) cuiusvis altitudinis est.
 *
 * CIBI: tabula vocantis, corpora quae devorari possunt. Corpora fixa
 * (muri) et cetera extra tabulam numquam devorantur: FIXUM foramen non
 * sentit.
 *
 * APERIRE, CLAUDERE quovis tempore licet: radius leniter it. Clausae
 * fauces nihil tangunt et statim alio transferuntur. Dum cibus per os
 * cadit, os nondum clauditur; quod infra iam est, tollitur.
 *
 * PERSONA quae suo motore ambulat corpus non est: quoque gradu
 * fauces_solum_deest rogatur; si deest, fauces_personam_tradere eam
 * corpus facit quod cadit.
 *
 * USUS:
 *   mores = fauces_mores_ordinarii();
 *   solum = fauces_solum(altitudo);
 *   corpora_solum_ponere(mundus, &solum);
 *   fauces_incipere(&fauces, &mores, altitudo, x, z);
 *   fauces_aperire(&fauces);
 *   quoque gradu:
 *     fauces_ducere(&fauces, dextrorsum, versus_spectatorem, dt);
 *     (hic ludus fauces.x, fauces.z intra fines suos retinet)
 *     fauces_petere(&fauces, mundus, dt);
 *     corpora_gradi(mundus, NIHIL);
 *     n = fauces_devorare(&fauces, mundus, cibi, numerus, indices);
 */

#ifndef FAUCES_H
#define FAUCES_H

/* <aedilis corpus="lib/fauces.c"/> */

#include "latina.h"
#include "corpora.h"
#include "stereometria.h"

/* metra, secundae */
nomen structura {
    f32 radius_initialis;
    f32 incrementum;        /* area addita per volumen devoratum:
                             * metra quadrata per cubicum */
    f32 radii_celeritas;    /* pars differentiae per secundam qua
                             * radius ad petitum it */
    f32 celeritas;          /* summa */
    f32 celeritas_radii;    /* insuper, per metrum radii */
    f32 acceleratio;
    f32 profunditas;        /* infra solum: corpus tollitur */
} FaucesMores;

nomen structura {
    CorporaManubrium corpus;
                 f32 extensio;    /* ab origine corporis ad punctum
                                   * remotissimum */
                 f32 volumen;
                 b32 devoratus;
} FaucesCibus;

nomen structura {
    FaucesMores mores;
            f32 altitudo;    /* soli */
            f32 x;
            f32 z;
            f32 vx;
            f32 vz;
            f32 radius;
            f32 volumen;     /* devoratum */
            b32 apertae;     /* aut aperiuntur; FALSUM: clauduntur */
            i32 morae;       /* gradus clausurae ob cibum dilatae */
            b32 plenae;      /* cibus nunc per os cadit */
} Fauces;

FaucesMores
fauces_mores_ordinarii (vacuum);

/* solum mundi quod fauces sequi potest, foramine clauso */
CorporaSoliMores
fauces_solum (
    f32 altitudo);

/* clausae, nihil devoratum. @mores: NIHIL = ordinarii */
vacuum
fauces_incipere (
                  Fauces* fauces,
    constans FaucesMores* mores,
                     f32  altitudo,
                     f32  x,
                     f32  z);

vacuum
fauces_aperire (
    Fauces* fauces);

vacuum
fauces_claudere (
    Fauces* fauces);

/* nihil iam patet */
b32
fauces_clausae (
    constans Fauces* fauces);

/* radius ad quem apertae crescunt */
f32
fauces_radius_petitus (
    constans Fauces* fauces);

/* @x, @z: quo ducantur, -1 .. 1; longius quam I ad I redigitur */
vacuum
fauces_ducere (
    Fauces* fauces,
       f32  x,
       f32  z,
       f32  dt);

/* radium promovere et mundum rogare. FALSUM si solum deest */
b32
fauces_petere (
           Fauces* fauces,
    CorporaMundus* mundus,
              f32  dt);

/* post gradum mundi. Devoratum est quod totum infra solum est; semel
 * nuntiatur. Quae infra profunditatem sunt e mundo tolluntur, et
 * quae devorata per os redire incipiunt: nihil bis apparet.
 *
 * @devorati: indices in @cibi, tot quot @numerus; NIHIL licet
 *
 * Redde: quot hoc gradu devorati sint */
i32
fauces_devorare (
           Fauces* fauces,
    CorporaMundus* mundus,
      FaucesCibus* cibi,
              i32  numerus,
              i32* devorati);

/* persona, pedibus in @pedes stans, iam cadit? */
b32
fauces_solum_deest (
       constans Fauces* fauces,
    StereometriaVector  pedes,
                   f32  radius);

/* corpus capsulae quod personae locum tenet, velocitate eius data;
 * @cibus: NIHIL aut impletur, in tabulam addendus. Manubrium nullum si
 * mundus plenus */
CorporaManubrium
fauces_personam_tradere (
         CorporaMundus* mundus,
    StereometriaVector  pedes,
    StereometriaVector  velocitas,
                   f32  radius,
                   f32  altitudo,
           FaucesCibus* cibus);

#endif /* FAUCES_H */
