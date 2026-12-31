/* aves.h - AVES PARVAE circa personam: turdi in prato, garruli in
 * arboribus
 *
 * TURDUS paucos passus currit, stat, caput vertit, humum rostro petit;
 * interdum vermem trahit, saepius cum solum madet. Mane et vespere in
 * ramo cantat. Hieme pauci sunt.
 *
 * GARRULI grex unus parvus sunt: in ramis sedent, clamant, unus post
 * alium in arborem aliam transeunt; glandem ad humum ferunt et
 * defodiunt, autumno maxime.
 *
 * Ambo a persona currente mature, ab ambulante sero fugiunt, et
 * alibi considunt. Nemo gyrat: gyrare corvorum est (corvi.h), quia
 * ora antrorum significat. Nocte nullae novae veniunt.
 *
 * Aves circa personam nascuntur, non in mundo habitant: quae nimis
 * longe relinquitur dimittitur, et alia extra conspectum nascitur aut
 * advolat.
 *
 * SIMULATIO PURA: terram per AvesTerra rogat, ramos vocans dat;
 * picturam et sonum nescit. Terra solum rogatur cum avis locum eligit
 * aut currit, numquam in volatu.
 *
 * DETERMINATA: semen, mores, locus eadem statum eundem dant.
 *
 * USUS:
 *   aves_incipere(&a, semen);
 *   quoque gradu: aves_gradi(&a, &mores, &locus, dt);
 *   per (k = 0; k < AVIUM_MAXIMAE; k++) si (a.aves[k].vivit) ...
 *   dum (aves_vocem_haurire(&a, &vox)) sonus;
 */
#ifndef AVES_H
#define AVES_H

/* <aedilis corpus="lib/aves.c"/> */

#include "latina.h"
#include "sors.h"

#define AVIUM_MAXIMAE   XXIV
#define AVIUM_VOCES     VIII

nomen enumeratio {
    AVIS_TURDUS = ZEPHYRUM,   /* American robin */
    AVIS_GARRULUS,            /* blue jay */
    AVIUM_GENERA
} AvisGenus;

nomen enumeratio {
    AVIS_IN_HUMO = ZEPHYRUM,
    AVIS_IN_RAMO,
    AVIS_VOLAT
} AvisSedes;

nomen enumeratio {
    AVIS_QUIESCIT = ZEPHYRUM,
    AVIS_CURRIT,              /* turdus currit, garrulus salit */
    AVIS_PETIT,               /* rostrum in humo */
    AVIS_TRAHIT,              /* vermem */
    AVIS_CLAMAT
} AvisActus;

nomen enumeratio {
    VOX_TURDI_CANTUS = ZEPHYRUM,
    VOX_TURDI_METUS,
    VOX_GARRULI_CLAMOR,
    VOX_GARRULI_CAMPANA,
    VOCUM_AVIUM
} AvisVoxGenus;

nomen structura {
    f32 x;
    f32 y;
    f32 z;
} AvisLocus;

nomen structura {
     AvisVoxGenus genus;
        AvisLocus locus;
} AvisVox;

nomen structura {
       b32 vivit;
 AvisGenus genus;
 AvisSedes sedes;
 AvisActus actus;
       f32 x;
       f32 y;
       f32 z;
       f32 angulus;       /* frons ad (sin, cos), radiani */
       f32 elatio;        /* rostrum sursum, volans */
       f32 inclinatio;    /* ala dextra infra */
       f32 ala;           /* phasis ictus alarum, 0 .. 1 */
       b32 quatit;        /* FALSUM: alis extentis labitur */
       s32 caput;         /* -I dextrorsum, 0, I sinistrorsum */
       b32 glans;         /* in rostro */
       f32 aetas;
       f32 mora;          /* usque ad consilium proximum */
       f32 labor;         /* secundae quas in humo aut ramo manet */
       i32 morsus;        /* garrulus fodiens: quot restant */
       f32 pavor;         /* secundae ante fugam; 0: non timet */
       f32 iter_mora;     /* garrulus: ante transitum gregis */
    /* volatus: arcus ab, medium, ad */
 AvisLocus ab;
 AvisLocus medium;
 AvisLocus ad;
       f32 via;           /* longitudo */
       f32 emensa;
       f32 altum;         /* arcus supra lineam */
       b32 in_ramum;
       b32 abit;          /* in fine volatus dimittitur */
} Avis;

nomen structura {
    i32 turdi;            /* quot simul, vere et aestate */
    i32 garruli;
    f32 radius;           /* quam longe circa personam */
    f32 metus_turdi;      /* currente persona hinc fugiunt */
    f32 metus_garruli;
} AvesMores;

/* quid terra sit. bonitas: 0 aqua aut clivus arduus aut aedificium,
 * parum silva, I pratum apertum */
nomen structura {
    vacuum* contextus;
       f32 (*altitudo)(vacuum* contextus, f32 x, f32 z);
       f32 (*bonitas)(vacuum* contextus, f32 x, f32 z);
} AvesTerra;

nomen structura {
              AvisLocus  persona;
                    f32  celeritas;     /* personae, per secundam */
                    f32  ante_x;        /* quo oculus spectat, I */
                    f32  ante_z;
                    f32  hora;          /* 0 .. XXIV; negativa: dies */
                    i32  tempus_anni;   /* 0 ver .. III hiems */
                    f32  umor;          /* soli, 0 .. 1 */
                    b32  tempestas;     /* pluvia fortis: nemo cantat */
              AvesTerra  terra;
     constans AvisLocus* rami;          /* ubi in arboribus sedeant */
                    i32  ramorum;
} AvesLocus;

nomen structura {
       Sors sors;
       Avis aves[AVIUM_MAXIMAE];
        f32 nasci_mora;
        b32 inceptae;       /* primae sine volatu nascuntur */
    /* grex garrulorum */
  AvisLocus sedes;
        b32 sedes_nota;
        f32 iter;           /* secundae ante transitum */
    /* anulus vocum */
    AvisVox voces[AVIUM_VOCES];
        i32 vocis_prima;
        i32 vocum;
} Aves;

AvesMores
aves_mores_ordinarii (vacuum);

vacuum
aves_incipere (
    Aves* a,
     i64  semen);

/* @dt: ad 0.1 cogitur */
vacuum
aves_gradi (
                  Aves* a,
    constans AvesMores* mores,
    constans AvesLocus* locus,
                   f32  dt);

/* quot nunc adesse debeant, ex tempore anni et hora */
i32
aves_petitae (
    constans AvesMores* mores,
             AvisGenus  genus,
                   i32  tempus_anni,
                   f32  hora);

i32
aves_numerus (
    constans Aves* a,
        AvisGenus  genus);

b32
aves_vocem_haurire (
       Aves* a,
    AvisVox* vox);

#endif /* AVES_H */
