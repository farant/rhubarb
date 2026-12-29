/* harena_fauces.h - LUSOR FORAMEN FIT: in solo hypogei ad tempus breve
 * fauces.h pro persona ducuntur, et quod super eas stat cadit
 *
 * Lusor celatur et tangi non potest (alienus, tutus), in medio
 * foraminis; creaturae eum adhuc petunt et ita incidunt. Creatura cuius
 * solum deest corpus fit et cadit; in imo per
 * pugna_creaturam_percutere moritur, ut ab ictu quolibet: praeda,
 * corda, cubicula vacata ut solent. Ingentes (aliena) numquam. Dolia
 * quoque cadunt, sine explosione.
 *
 * QUO NON EAT. Foramen numquam murum, rem altam, hiatum, scalas tangit;
 * per ostium se contrahit. SACELLUM et CASTRA non intrat nec ibi
 * aperitur: quod sacrum est in tabula ciborum numquam est. Ergo medium
 * semper locus est ubi lusor emergere possit.
 *
 * UNUM IN MUNDO: dum alter foramen est, petitio negatur nec quicquam
 * consumitur. Scalae et exitus id ante finiunt.
 *
 * QUOTIENS: @licita vicibus per solum lusor QUISQUE (res empta:
 * PECULIUM_FAUCES). Solum novum usus delet.
 *
 * Mundus corporum suus est (solum planum cum foramine; muri fixi), in
 * aperiendo ex capsis soli impletur. Memoria semel petitur.
 *
 * USUS:
 *   f = harena_fauces_creare(piscina);
 *   solo novo: harena_fauces_vacare(f);
 *   quoque gradu:
 *     f->petunt[k] = bulla;
 *     harena_fauces_ante(f, &mores, &h, &pugna, &pugnae, licita,
 *                        voluntates);      (voluntates lusoris haurit)
 *     harena_hypogeum_gradi(...);
 *     harena_fauces_post(f, &mores, &h, &pugna, &pugnae, PUGNA_DT);
 */
#ifndef HARENA_FAUCES_H
#define HARENA_FAUCES_H

/* <aedilis corpus="lib/harena_fauces.c"/> */

#include "latina.h"
#include "corpora.h"
#include "fauces.h"
#include "harena_hypogeum.h"
#include "piscina.h"
#include "pugna.h"

#define HARENA_FAUCES_CADENTES  \
    (PUGNA_CREATURAE + HARENA_HYPOGEUM_DOLIA)
#define HARENA_FAUCES_NEMO      0xFFFFFFFFu

nomen structura {
            f32 tempus;            /* secundae ab aperto */
            f32 radius_maximus;
            f32 radius_ostii;      /* ad hunc se contrahit */
            f32 contractio;        /* metra per secundam */
            f32 emergit;           /* celeritas sursum in fine */
            f32 tutum;             /* secundae post finem */
    FaucesMores fauces;
} HarenaFaucesMores;

nomen enumeratio {
    HARENA_FAUCES_NULLAE = ZEPHYRUM,
    HARENA_FAUCES_PATENT,
    HARENA_FAUCES_CLAUDUNTUR
} HarenaFaucesPhasis;

nomen structura {
    b32 adest;
    b32 dolium;                    /* aut creatura */
    i32 index;                     /* in dolia aut creaturae */
    i32 id;                        /* creaturae */
    i32 gradus;                    /* ex quo cadit */
    f32 ad_x;                      /* a medio foraminis, unitas */
    f32 ad_z;
} HarenaFaucesCadens;

nomen structura {
         CorporaMundus* mundus;
    HarenaFaucesPhasis  phasis;
                   i32  lusor;
                   i32  usus[PUGNA_ATHLETAE];     /* in hoc solo */
                   b32  petunt[PUGNA_ATHLETAE];   /* vocans ponit */
                   b32  priora[PUGNA_ATHLETAE];
                   f32  tempus;    /* residuum */
                Fauces  fauces;
                   f32  volumen;   /* devoratum */
                   f32  voluntas_x;
                   f32  voluntas_z;
           FaucesCibus  cibi[HARENA_FAUCES_CADENTES];
    HarenaFaucesCadens  cadentes[HARENA_FAUCES_CADENTES];
      CorporaManubrium  capsae[HARENA_HYPOGEUM_CAPSAE];
                   i32  devorati;  /* ab aperto */
                   i32  modo;      /* hoc gradu; sonis */
                   b32  negatum;   /* hoc gradu; sonis */
} HarenaFauces;

HarenaFaucesMores
harena_fauces_mores_ordinarii (vacuum);

/* NIHIL si memoria deficit */
HarenaFauces*
harena_fauces_creare (
    Piscina* piscina);

/* solum novum: pugna quoque nova est, et usus iterum omnes restant */
vacuum
harena_fauces_vacare (
    HarenaFauces* f);

/* lusor qui foramen est; HARENA_FAUCES_NEMO */
i32
harena_fauces_lusor (
    constans HarenaFauces* f);

/* quotiens @lusor in hoc solo adhuc possit */
i32
harena_fauces_residui (
    constans HarenaFauces* f,
                      s32  licita,
                      i32  lusor);

/* circulus totus in solo plano et libero, extra loca vetita? */
b32
harena_fauces_licet (
    constans HarenaHypogeum* h,
                        f32  x,
                        f32  z,
                        f32  radius);

/* pro 'ante' et 'post' in locis ubi foramen numquam aperitur: petitio
 * recusatur (negatum), nihil consumitur */
vacuum
harena_fauces_recusare (
    HarenaFauces* f,
             i32  athletarum);

vacuum
harena_fauces_ante (
                 HarenaFauces* f,
   constans HarenaFaucesMores* mores,
               HarenaHypogeum* h,
                        Pugna* pugna,
          constans PugnaMores* pugnae,
                          s32  licita,
                PugnaVoluntas* voluntates);

vacuum
harena_fauces_post (
                 HarenaFauces* f,
   constans HarenaFaucesMores* mores,
               HarenaHypogeum* h,
                        Pugna* pugna,
          constans PugnaMores* pugnae,
                          f32  dt);

/* statim: devorata moriuntur, cetera redeunt, lusor emergit */
vacuum
harena_fauces_finire (
                 HarenaFauces* f,
   constans HarenaFaucesMores* mores,
               HarenaHypogeum* h,
                        Pugna* pugna,
          constans PugnaMores* pugnae);

/* machina: ad cibum proximum. Pro probationibus et spectaculo */
PugnaVoluntas
harena_fauces_automaton (
      constans HarenaFauces* f,
    constans HarenaHypogeum* h,
             constans Pugna* pugna);

#endif /* HARENA_FAUCES_H */
