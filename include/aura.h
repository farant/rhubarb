/*
 * aura.h - aura: status caeli (nubes, pluvia aut nix, umor, ventus)
 * qui lente mutatur, et effectus eius in lucem
 *
 * Bibliotheca NUMEROS tantum tenet: nihil pingit, nihil sonat, mundum
 * non novit. Vocans effectus legit (aura_effectus) et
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
 * MORES (AuraMores): numeri quos homo temperat - metae, pondera,
 * tempora, vires effectuum. aura_mores_ordinarii eos dat quos
 * functiones sine moribus adhibent; functiones "..._morum" mores
 * vocantis accipiunt, et Aura per aura_initiare_morum eos secum fert.
 * NIHIL ubique: ordinarii. Unde mores veniant bibliotheca nescit
 * (aura_constitutio.h eos in tabulam communem ponit).
 *
 * DETERMINATA: nulla series fortuita interna; idem status et idem
 * gradus eundem exitum dant.
 *
 * USUS:
 *   aura_initiare(&aura, AURA_SERENA);
 *   aura_metam_ponere(&aura, AURA_PLUVIA);
 *   quoque quadro:
 *     aura_gradi(&aura, secundae);
 *     effectus = aura_effectus(&aura);    sol, ventus, pluvia ...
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

/* genera quae sorte eliguntur (serena .. imber): hieme pluvia et imber
 * nix fiunt */
#define AURA_SORTIUM       IV

/* numeri status; omnes 0 .. 1 praeter ventum */
nomen structura {
    f32 nubes;          /* pars caeli tecta */
    f32 praecipitatio;  /* vis pluviae aut nivis */
    f32 umor;           /* quam madidum solum sit */
    f32 ventus;         /* factor venti vocantis (1: ut est) */
} AuraNumeri;

/* mores: quidquid homo temperat. Tempora in secundis (supra 0) */
nomen structura {
    AuraNumeri metae[AURA_GENERA];       /* quo genus tendit */
           f32 pondera[AURA_TEMPORA_ANNI][AURA_SORTIUM];
                                         /* quam saepe genus, loco
                                          * medio; summa quaelibet */
           f32 tempus_nubium;            /* quibus numerus ad metam
                                          * accedit */
           f32 tempus_pluviae;
           f32 tempus_venti;
           f32 tempus_madescendi;
           f32 tempus_siccandi;
           f32 nubes_pluviae;   /* pluvia non cadit donec nubes
                                 * hanc partem tegunt */
           f32 serena_minima;   /* dies serenus: copia nubium minima, */
           f32 serena_spatium;  /* spatium supra eam in loco medio, */
           f32 serena_maxima;   /* et finis quem numquam excedit */
           f32 tectum_initium;  /* sub hac copia nubes sparsae sunt; */
           f32 tectum_spatium;  /* per hoc spatium caelum clauditur */
           f32 sol_tecti;       /* pars solis quam tectum tollit */
           f32 sol_pluviae;     /* ... quam pluvia plena tollit */
           f32 caelum_tecti;    /* quantum tectum lucem caeli auget */
           f32 caelum_pluviae;  /* quantum pluvia eam minuit */
           f32 pictum_tecti;    /* quantum caelum pictum obscurent */
           f32 pictum_pluviae;
           f32 nebula_tecti;    /* quantum nebulam addant */
           f32 nebula_pluviae;
           f32 discus_initium;  /* a qua copia nubium discus et */
           f32 discus_spatium;  /* stellae evanescant, per quantum */
} AuraMores;

nomen structura {
             AuraNumeri status;    /* nunc */
             AuraNumeri meta;      /* quo tendit */
                    s32 genus;     /* genus metae */
                    b32 nivalis;   /* praecipitatio nix est, non
                                     * pluvia */
    constans AuraMores* mores;     /* vocantis; NIHIL: ordinarii */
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

/* mores ordinarii */
AuraMores
aura_mores_ordinarii (vacuum);

/* numeri ad quos genus tendit. Genus ignotum: serena */
AuraNumeri
aura_meta (
    s32 genus);

AuraNumeri
aura_meta_morum (
    constans AuraMores* mores,
                   s32  genus);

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

/* pondera omnia nulla: serena */
s32
aura_genus_partis_morum (
    constans AuraMores* mores,
                   i32  semen,
                   s32  tempus_anni,
                   f32  locus,
                   i32  dies,
                   i32  pars);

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

AuraNumeri
aura_meta_partis_morum (
    constans AuraMores* mores,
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

/* idem moribus vocantis, qui vivere debent dum aura: aura eos legit,
 * non copiat, ergo mutatio eorum statim valet */
vacuum
aura_initiare_morum (
                  Aura* aura,
    constans AuraMores* mores,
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
