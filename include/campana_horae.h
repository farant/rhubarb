/* campana_horae.h - HORAE PULSATAE: quando campana oppidi sonet
 *
 * Hora prima ictus unus, secunda duo, usque ad XII; deinde iterum ab
 * uno. Bibliotheca PURA: horologium ludi legit, ictus dat; quid sonet
 * nescit.
 *
 * HORA BREVIS: dies ludi minutis paucis transire potest. Ictus ergo
 * eo citius sequuntur quo hora brevior est, ut ultimus ante horam
 * proximam diu resonet; si ne sic quidem capiuntur, ictus unus sonat.
 *
 * SALTUS horae (clavis, somnus, persona alia) nihil pulsat.
 *
 * ANGELUS (si mores volunt; ordinarie volunt): hora sexta mane,
 * meridie, sexta vespere, campana minore: ter tres ictus, deinde novem.
 * Ictus horae praecedunt, deinde silentium; si horae proximae tacent,
 * in eas pergit. Numquam cum ictibus horae concurrit.
 *
 * USUS:
 *   campana_horae_parare(&h);
 *   quoque quadro:
 *     n = campana_horae_gradui(&h, &mores, hora, secundae_diei, dt,
 *         ictus);
 *     per (k = 0; k < n; k++)  sonare(ictus[k].campana, ictus[k].vis);
 */
#ifndef CAMPANA_HORAE_H
#define CAMPANA_HORAE_H

/* <aedilis corpus="lib/campana_horae.c"/> */

#include "latina.h"

/* ictus uno gradu dati: maior et minor simul cadere possunt */
#define CAMPANA_HORAE_ICTUS  II

nomen enumeratio {
    CAMPANA_HORARUM = 0,
    CAMPANA_PRECUM
} CampanaHoraeCampana;

nomen structura {
    b32 pulsat;
    s32 prima;           /* hora diei prima quae pulsatur, 0 .. XXIII */
    s32 ultima;          /* et ultima; prima > ultima: per noctem */
    s32 intervallum;     /* horae quas hic numerus dividit solae: III:
                          * VI, IX, XII ... */
    f32 passus;          /* secundae inter ictus, si hora capit */
    b32 angelus;
} CampanaHoraeMores;

nomen structura {
    CampanaHoraeCampana campana;
                    i32 ordo;       /* quotus in serie sua, a 0 */
                    f32 vis;
} CampanaHoraeIctus;

nomen structura {
    i32 numerus;         /* ictus totius seriei */
    i32 ordo;            /* proximus */
    f32 mora;            /* secundae usque ad eum */
    f32 passus;
} CampanaSeries;

nomen structura {
              f32 hora_prior;    /* negativa: nondum lecta */
    CampanaSeries horae;
    CampanaSeries preces;
} CampanaHorae;

/* ab hora VI ad XXI tertia quaeque, 2.4 secundae, cum Angelo */
CampanaHoraeMores
campana_horae_mores_ordinarii (vacuum);

vacuum
campana_horae_parare (
    CampanaHorae* h);

/* quot ictus hora diei (0 .. XXIII) poscat: I .. XII */
i32
campana_horae_numerus (
    s32 hora);

/* secundae inter ictus ut @numerus ictuum partem horae impleat, non
 * plus quam mores volunt; ZEPHYRUM: non capiuntur */
f32
campana_horae_passus (
    constans CampanaHoraeMores* mores,
                           i32  numerus,
                           f32  secundae_horae);

/*
 * campana_horae_gradui - gradus unus
 *
 * @hora:          diei, [0, XXIV)
 * @secundae_diei: quamdiu dies ludi duret; ZEPHYRUM: horologium stat
 * @secundae:      ab gradu priore
 * @ictus:         CAMPANA_HORAE_ICTUS loca
 *
 * Redde: numerus ictuum qui nunc sonant
 */
i32
campana_horae_gradui (
                  CampanaHorae* h,
    constans CampanaHoraeMores* mores,
                           f32  hora,
                           f32  secundae_diei,
                           f32  secundae,
             CampanaHoraeIctus* ictus);

#endif /* CAMPANA_HORAE_H */
