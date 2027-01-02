/* ambulator_memoriale.h - quid ambulator ad memoriale suum addat:
 * baculi duo simul pressi (signum hominis), et quod gradus prior
 * vidit, ut momenta ex mutatione cognoscantur
 *
 * BACULI: baculus sinister pressus undam incipit, dexter arborem
 * artium aperit; AMBO SIMUL signum in memoriale ponunt. Homo duos
 * numquam eodem momento premit, ergo primus pressus tenetur donec
 * (a) alter quoque premitur: signum, neuter ludo traditur;
 * (b) solvitur: pressus ludo nunc traditur, solutus gradu proximo;
 * (c) AMBULATOR_BACULI_MORA ms transeunt: pressus traditur.
 *     et saltem AMBULATOR_BACULI_GRADUS gradus acti sunt: gradus
 *     unus tardus moram totam consumit, et alter baculus, interim
 *     pressus, nondum lectus est. Homo autem signum ponit cum ludus
 *     haesit.
 * Tempus ex gradibus ludi numeratur, non ex muro: cursus denuo actus
 * eadem tradit. Notitia cruda ante colum scribitur.
 *
 * USUS (ambulator_nexus_memoriale.c):
 *   notitia quaeque:  si (ambulator_baculos_colare(&b, &n, ms)) signum;
 *   nulla restat:     dum (ambulator_baculos_solvere(&b, &n, ms)) ...
 */
#ifndef AMBULATOR_MEMORIALE_H
#define AMBULATOR_MEMORIALE_H

/* <aedilis corpus="lib/ambulator_memoriale.c"/> */

#include "latina.h"
#include "memoriale.h"
#include "moderamen.h"
#include "tabula_pixelorum.h"

#define AMBULATOR_BACULI_MORA  90     /* ms */
#define AMBULATOR_BACULI_GRADUS 3
#define AMBULATOR_SIGNI_MS     1500   /* titulus "signum" in schirmo */

nomen enumeratio {
    BACULUS_LIBER = ZEPHYRUM,
    BACULUS_PENDET,              /* pressus, ludo nondum traditus */
    BACULUS_TRADITUS,
    BACULUS_SOLVENDUS,           /* solutus; ludo adhuc pressus */
    BACULUS_TACITUS              /* signi pars: tacet donec ambo
                                  * soluti sunt */
} BaculiStatus;

nomen structura {
        BaculiStatus status[II];     /* sinister, dexter */
                 s64 ab[II];         /* ms quo status incepit */
                 i32 gradus[II];     /* acti dum pendet */
                 s64 gradus_ms;      /* ultimus numeratus */
    ModeramenNotitia ultima;         /* cruda */
                 i32 tradita;        /* bullae quas ludus videt */
                 b32 conexa;
} BaculiSedis;

nomen structura {
    BaculiSedis sedes[MODERAMEN_SEDES_MAXIMAE];
} AmbulatorBaculi;

/* @notitia in id mutatur quod ludus videat. @ms: ludi, per gradus.
 * Redde: VERUM si homo nunc signum posuit */
b32
ambulator_baculos_colare (
     AmbulatorBaculi* b,
    ModeramenNotitia* notitia,
                 s64  ms);

/* semel aut saepius per gradum, post notitias omnes: quod mora
 * transacta aut gradus novus ludo tradit. FALSUM: nihil */
b32
ambulator_baculos_solvere (
     AmbulatorBaculi* b,
    ModeramenNotitia* notitia,
                 s64  ms);

/* quod gradus prior vidit */
nomen structura {
    b32 valet;
    f32 x;
    f32 z;
    s32 status;              /* MUNDUS_STATUS_* */
    b32 in_aere;
    b32 in_hypogeo;
    s32 vita;
    s32 nummi;
    s32 hostes;
    i32 sectiones;           /* oculi */
} AmbulatorMemorialeVisum;

structura Optiones;

nomen structura {
                 Memoriale* memoriale;     /* NIHIL: nihil scribitur */
         constans structura Optiones* optiones; /* vivunt per cursum */
        constans character* commissum;
           AmbulatorBaculi  baculi;
   AmbulatorMemorialeVisum  visum;
                       b32  capita_scripta;
                       s64  ms_viae;       /* via ultima scripta */
                       s64  ms_rerum;      /* res tardae et friatio */
                       b32  sine_servato;  /* iam temptatum */
                       s64  signum_ms;     /* quamdiu titulus signi
                                            * adhuc videtur */
           TabulaPixelorum* tabula;        /* tituli; primo usu */
} AmbulatorMemoriale;

#endif /* AMBULATOR_MEMORIALE_H */
