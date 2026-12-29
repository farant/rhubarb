/* corvi.h - CORVI: aves quae supra locum gyrant et iuxta eum sedent
 *
 * Grex unus ad locum unum pertinet. Pars in COLUMNA gyrat: omnes in
 * eandem partem, quisque radio et altitudine sua, nunc alis
 * extentis labens, nunc eas quatiens. Pars in PERTICIS sedet (loca
 * quae vocans dat) et vices interdum mutat. Persona propius veniente
 * sedentes surgunt; cum diu abfuit, redeunt. Nocte omnes sedent.
 *
 * SIMULATIO PURA: terram, muros, picturam nescit. Vocans dicit ubi
 * locus sit, quo a rupe pateat (foras), quam alte columna incipiat.
 * Descendentes et surgentes a parte patente manent, ne per rupem
 * volent.
 *
 * DETERMINATA: semen, mores, vocatus eidem statum eundem dant.
 *
 * USUS:
 *   corvi_incipere(&g, semen, &mores, &sedes, nox);
 *   quoque gradu: corvi_gradi(&g, &mores, dt, nox, x, z);
 *   per (k = 0; k < g.numerus; k++) ... g.aves[k] ...
 *   si (corvi_vocem_haurire(&g, &x, &z)) sonus;
 */
#ifndef CORVI_H
#define CORVI_H

/* <aedilis corpus="lib/corvi.c"/> */

#include "latina.h"
#include "sors.h"

#define CORVI_MAXIMI      XX
#define CORVI_PERTICAE    XX
#define CORVI_AB_OCULO    5.0f    /* avis volans oculo propior numquam */

nomen enumeratio {
    CORVUS_GYRAT = ZEPHYRUM,
    CORVUS_DESCENDIT,
    CORVUS_SEDET,
    CORVUS_SURGIT
} CorvusStatus;

nomen structura {
    i32 numerus;       /* aves in grege, ad CORVI_MAXIMI */
    i32 sedentes;      /* quot interdiu fere sedeant */
    f32 altum;         /* a cacumine ad imam columnam */
    f32 crassum;       /* altitudo columnae */
    f32 radius;        /* gyri medii */
    f32 celeritas;     /* unitates per secundam */
    f32 metus;         /* persona propius: sedentes surgunt */
} CorviMores;

nomen structura {
    f32 x;
    f32 y;
    f32 z;
} CorviLocus;

nomen structura {
    CorviLocus medium;
           f32 foras_x;     /* quo locus patet, longitudo I */
           f32 foras_z;
           f32 cacumen;     /* y: summum terrae et arborum circa */
    CorviLocus perticae[CORVI_PERTICAE];
           i32 perticarum;
} CorviSedes;

nomen structura {
             f32 x;
             f32 y;
             f32 z;
             f32 vx;
             f32 vy;
             f32 vz;
             f32 angulus;     /* frons ad (sin, cos), radiani */
             f32 inclinatio;  /* ala dextra infra: positiva */
             f32 ala;         /* phasis ictus alarum, 0 .. 1 */
             b32 quatit;      /* FALSUM: alis extentis labitur */
             b32 pronus;      /* sedens rostro humum petit */
    CorvusStatus status;
             i32 pertica;     /* petita aut occupata */
             f32 mora;        /* usque ad consilium proximum */
    /* indoles, semel ex sorte */
             f32 gradus;      /* locus in columna, 0 imus .. 1 */
             f32 radius;      /* pars radii medii */
             f32 celeritas;   /* pars celeritatis */
             f32 aetas;
} Corvus;

nomen structura {
          Sors sors;
    CorviSedes sedes;
        Corvus aves[CORVI_MAXIMI];
           i32 numerus;
           b32 occupatae[CORVI_PERTICAE];
           f32 gyrus;         /* I aut -I: quo omnes gyrant */
           f32 consilium;     /* ad vices mutandas */
           f32 pavor;         /* secundae donec redire audent */
           f32 vocis_mora;
           b32 vox;           /* vox nondum hausta */
           i32 vocans;
} Corvi;

CorviMores
corvi_mores_ordinarii (vacuum);

vacuum
corvi_incipere (
                  Corvi* g,
                    i64  semen,
    constans CorviMores* mores,
    constans CorviSedes* sedes,
                    b32  nox);

/* @dt: ad 0.1 cogitur. @persona_x, @persona_z: quem timent */
vacuum
corvi_gradi (
                  Corvi* g,
    constans CorviMores* mores,
                    f32  dt,
                    b32  nox,
                    f32  persona_x,
                    f32  persona_z);

/* Avis volans OCULUM spectantis vitat: in cursu eius sita mature a
 * latere declinat, et intra CORVI_AB_OCULO numquam manet (sic nec
 * oculus subito motus in eam incidit). @dt ZEPHYRUM: expellitur
 * solum. Sedentem aut descendentem non movet */
vacuum
corvi_oculum_vitare (
                 Corvus* a,
    constans CorviLocus* oculus,
                    f32  dt);

/* VERUM: avis quaedam vocavit, et ubi */
b32
corvi_vocem_haurire (
    Corvi* g,
      f32* x,
      f32* z);

i32
corvi_sedentes (
    constans Corvi* g);

#endif /* CORVI_H */
