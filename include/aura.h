/*
 * aura.h - aura: status caeli (nubes, pluvia aut nix, umor, ventus)
 * qui lente mutatur, et effectus eius in lucem
 *
 * Bibliotheca NUMEROS tantum tenet: nihil pingit, nihil sonat, mundum
 * non novit. Vocans (ambulator) effectus legit (aura_effectus) et
 * lucem, nebulam, ventum, particulas, sonos suos iis mutat.
 *
 * GENUS aurae (serena, nubila, pluvia, imber, nix) METAM dat: quattuor
 * numeros ad quos status lente tendit. Mutatio ergo advenit, non
 * saltat: nubes primum crescunt, pluvia sequitur cum nubes densae
 * sunt; umor soli pluvia crescit et lente siccatur.
 *
 * QUOD GENUS QUANDO: functio pura temporis anni, loci (quam umidus,
 * 0 .. 1) et seminis (aura_genus_partis): idem semen, idem dies,
 * eadem pars diei idem genus semper dant. Dies in partes dividitur
 * (AURA_PARTES_DIEI); aura per partem manet.
 *
 * DETERMINATA: nulla series fortuita interna; idem status et idem
 * gradus eundem exitum dant.
 */

#ifndef AURA_H
#define AURA_H

/* <aedilis corpus="lib/aura.c"/> */

#include "latina.h"

/* genera aurae */
#define AURA_SERENA   ZEPHYRUM   /* caelum apertum */
#define AURA_NUBILA   I          /* nubes sine pluvia */
#define AURA_PLUVIA   II         /* pluvia lenis */
#define AURA_IMBER    III        /* pluvia gravis, ventus fortis */
#define AURA_NIX      IV         /* nix cadens */
#define AURA_GENERA   V

/* tempora anni, ut alibi: 0 ver, 1 aestas, 2 autumnus, 3 hiems */
#define AURA_TEMPORA_ANNI  IV

/* partes diei per quas aura manet */
#define AURA_PARTES_DIEI   III

/* numeri status; omnes 0 .. 1 praeter ventum */
nomen structura {
    f32 nubes;          /* pars caeli tecta */
    f32 praecipitatio;  /* vis pluviae aut nivis */
    f32 umor;           /* quam madidum solum sit */
    f32 ventus;         /* factor venti vocantis (1: ut est) */
} AuraNumeri;

nomen structura {
    AuraNumeri status;      /* nunc */
    AuraNumeri meta;        /* quo tendit */
           s32 genus;       /* genus metae */
           b32 nivalis;     /* praecipitatio nix est, non pluvia */
} Aura;

/* effectus status in res vocantis. Factores multiplicant; partes
 * (0 .. 1) miscent */
nomen structura {
    f32 sol;            /* factor lucis solis directae */
    f32 caelum;         /* factor lucis caeli et humi; sub nubibus
                         * SUPRA 1: lux diffusa pro sole venit */
    f32 pictum;         /* factor claritatis caeli picti et nebulae */
    f32 griseum;        /* pars qua color caeli picti et nebulae ad
                         * griseum tendit */
    f32 discus;         /* factor disci solis aut lunae et stellarum */
    f32 nebula;         /* factor densitatis nebulae */
    f32 ventus;         /* factor venti */
    f32 pluvia;         /* vis pluviae cadentis, 0 .. 1 */
    f32 nix;            /* vis nivis cadentis, 0 .. 1 */
    f32 umor;           /* umor soli, 0 .. 1 */
} AuraEffectus;

/* numeri ad quos genus tendit. Genus ignotum: serena */
AuraNumeri
aura_meta (
    s32 genus);

/* genus partis diei: functio pura. tempus_anni 0 .. 3 (aliud:
 * aestas); locus 0 (aridus) .. 1 (umidus), extra limites truncatur;
 * dies et pars quaelibet. Hieme pluvia nix fit */
s32
aura_genus_partis (
    i32 semen,
    s32 tempus_anni,
    f32 locus,
    i32 dies,
    i32 pars);

/* numeri ad quos pars diei tendit: meta generis partis
 * (aura_genus_partis), sed in parte SERENA copia nubium variat (a
 * caelo fere vacuo ad nubes sparsas, saepius pauciores; locus umidus
 * plures habet). Functio pura, ut aura_genus_partis; genus partis
 * in *genus scribitur (NIHIL licet) */
AuraNumeri
aura_meta_partis (
    i32  semen,
    s32  tempus_anni,
    f32  locus,
    i32  dies,
    i32  pars,
    s32* genus);

/* statum STATIM ad metam generis ponere (initium, aut aura coacta).
 * nivalis: praecipitatio nix est */
vacuum
aura_initiare (
    Aura* aura,
     s32  genus);

/* metam mutare; status manet et lente sequitur */
vacuum
aura_metam_ponere (
    Aura* aura,
     s32  genus);

/* metam NUMERIS PROPRIIS mutare (ex aura_meta_partis); numeri intra
 * limites truncantur; status manet et lente sequitur */
vacuum
aura_metam_propriam_ponere (
          Aura* aura,
           s32  genus,
    AuraNumeri  meta);

/* statum per dt secundas ad metam promovere. dt non positivum nihil
 * agit; dt longum in partes dividitur */
vacuum
aura_gradi (
    Aura* aura,
     f32  dt);

/* effectus status praesentis. aura NIHIL: effectus neutri (omnes
 * factores 1, partes 0) */
AuraEffectus
aura_effectus (
    constans Aura* aura);

/* nomen generis (Latine, sine spatiis); ignotum: "ignota" */
constans character*
aura_generis_titulus (
    s32 genus);

#endif /* AURA_H */
