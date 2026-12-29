/* <aedilis corpus="lib/constitutio_acta.c"/> */
/* constitutio_acta.h - acta editionum tabulae communis
 *
 * Stratum editionum (MANUS aut PROGRESSUS) actis volumini commissis
 * iungitur. Post aperturam constitutio_gregem_committere scribit
 * priusquam applicat; ludus aliter nihil mutat. MANUS et PROGRESSUS
 * plagulas SUAS habent (progressus unam per ludum servatum): ergo
 * editionem revocare progressum numquam revocat.
 *
 * GREX UNUS = ACTUM UNUM = GRADUS REVOCANDI UNUS:
 *
 *   <actum versio="1" tempus="1798293600000" auctor="Fran">
 *     <pone titulus="aura.vis" valor="0.6" prius="0.35"/>
 *   </actum>
 *
 * (in linea una). prius = quod ante videbatur; infra = quod strata
 * inferiora dicebant, omissum si idem; v = versio declarationis si non
 * I. Textus: '%', '"', '<', '>', '&' et signa occulta ut %XX, textus
 * vacuus ut "%_" - nam STML spatia attributorum non semper servat.
 *
 * ORDO: moduli et additamenta primum instituuntur, deinde acta
 * aperiuntur. Quod non intellegitur - operatio aut versio nova, actum
 * nomine additamenti absentis, valor non iam declaratus - SUSPENDITUR:
 * in actis manet, numeratur, enumeratur, et constitutio_acta_renovare
 * (additamento reverso) iterum temptat.
 *
 * USUS:
 *   acta = constitutio_acta_aperire(tabula, CONSTITUTIO_MANUS,
 *       volumen, NIHIL, piscina, &causa);
 *   constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
 *       "aura.vis", valor, &causa);      et scribit et applicat
 *   constitutio_acta_revocare(acta);     gradum unum retro
 *   constitutio_acta_reficere(acta);     et iterum ante
 *   constitutio_acta_claudere(acta);
 */

#ifndef CONSTITUTIO_ACTA_H
#define CONSTITUTIO_ACTA_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "volumen.h"
#include "xar.h"
#include "constitutio.h"

nomen structura ConstitutioActa ConstitutioActa;   /* opacum */

/* actum totum versionis datae in versionem proximam vertere */
nomen structura {
                     i32 versio;
    ConstitutioRenovatio renovatio;
} ConstitutioActiRenovatio;

nomen structura {
                                  i32 intervallum;  /* checkpoint;
                                                      * 0 = DXII */
    constans ConstitutioActiRenovatio* renovationes;
                                  i32  renovationum;
} ConstitutioActaOptiones;


/* ==================================================
 * Vita
 * ================================================== */

/* acta legere et in tabulam proicere, deinde scribere incipere.
 * NIHIL: stratum iam editiones aut acta alia fert, aut memoria deest.
 * optiones NIHIL licet; volumen vocantis manet */
ConstitutioActa*
constitutio_acta_aperire (
                           Constitutio* tabula,
                                   i32  stratum,
                               Volumen* volumen,
      constans ConstitutioActaOptiones* optiones,
                               Piscina* piscina,
                      ConstitutioCausa* causa);

/* stratum vacatur (ludus servatus alius aperiri potest); volumen
 * apertum manet */
vacuum
constitutio_acta_claudere (
    ConstitutioActa* acta);


/* ==================================================
 * Revocare, reficere, renovare
 * ================================================== */

/* gradum unum retro; FALSUM ad initium. Mutationes ut semper
 * nuntiantur */
b32
constitutio_acta_revocare (
    ConstitutioActa* acta);

b32
constitutio_acta_reficere (
    ConstitutioActa* acta);

/* post additamenta aut declarationes mutatas: acta denuo legere, ut
 * suspensa quae nunc intelleguntur valeant */
b32
constitutio_acta_renovare (
    ConstitutioActa* acta);

/* acta ex nihilo proicere: tabula eadem sit oportet, digesta quoque */
b32
constitutio_acta_probare (
     ConstitutioActa* acta,
    ConstitutioCausa* causa);


/* ==================================================
 * Lectio
 * ================================================== */

/* acta viva ad cursorem */
i32
constitutio_acta_numerus (
    constans ConstitutioActa* acta);

b32
constitutio_acta_refici_possunt (
    constans ConstitutioActa* acta);

nomen structura {
       i32 ordinale;    /* inter acta viva, ab I */
       i32 operatio;    /* intra actum, ab I; ZEPHYRUM = totum */
    chorda causa;
    chorda actum;       /* textus integer */
} ConstitutioSuspensum;

/* Xar de ConstitutioSuspensum */
Xar*
constitutio_acta_suspensa (
    constans ConstitutioActa* acta,
                     Piscina* piscina);

nomen enumeratio {
    CONSTITUTIO_ACTUM_VIVUM = I,
    CONSTITUTIO_ACTUM_REVOCATUM,   /* refici potest */
    CONSTITUTIO_ACTUM_RELICTUM     /* post revocationem aliter actum */
} ConstitutioActiStatus;

nomen structura {
                      s64 seq;
    ConstitutioActiStatus status;
                   chorda auctor;
                   chorda additamentum;
                      s64 tempus;
                   chorda textus;   /* actum integrum */
} ConstitutioActumNotum;

/* acta omnia ordine temporis, etiam relicta. Xar de
 * ConstitutioActumNotum */
Xar*
constitutio_acta_enumerare (
    ConstitutioActa* acta,
            Piscina* piscina);

nomen structura {
       ConstitutioActumNotum actum;
    ConstitutioOperatioGenus genus;
                      chorda valor;   /* textus; vacuus si tollitur */
                      chorda prius;
} ConstitutioMutatioNota;

/* historia loci unius (campo: vita recordi eius quoque). Xar de
 * ConstitutioMutatioNota */
Xar*
constitutio_acta_loci (
    ConstitutioActa* acta,
                i32  ansa,
            Piscina* piscina);

#endif /* CONSTITUTIO_ACTA_H */
