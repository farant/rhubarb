/*
 * moderamen_sedes.h - sedes moderaminum: quod moderamen ubi sedeat
 *
 * Sedes nostrae sunt, a 0 numeratae, et sine signo stabili valent
 * (project-specs/moderamen-spec.md, decretum 15). Nihil de anulo
 * aut de platforma: fons moderamen conexum offert et sedem accipit.
 *
 * Sedes vacata MEMINIT quis ultimus sederit (familia, titulus,
 * signum), ut idem rediens eandem recipiat.
 *
 * ASSIDERE eligit, regula prima quae valet:
 *   1. moderamen CUM signo: sedes vacans quae signum idem meminit;
 *   2. moderamen SINE signo: sedes vacans familiae et tituli
 *      eiusdem, sine signo memorata, quae NOVISSIME vacata est;
 *   3. sedes infima numquam usa;
 *   4. sedes infima vacans (memoria eius rescribitur);
 *   5. nulla: -1, et 'neglecta' crescit.
 *
 * Moderamen sine signo sedem cum signo memoratam numquam capit:
 * illa moderamen exspectat quod agnosci potest.
 *
 * ACCEPTUM: duo moderamina eadem sine signo, ambo seiuncta - primum
 * rediens sedem novissime vacatam capit, fortasse alterius. Remedium
 * in gradu superiore est ("preme bullam ut accedas"), non hic.
 */

#ifndef MODERAMEN_SEDES_H
#define MODERAMEN_SEDES_H

/* <aedilis corpus="lib/moderamen_sedes.c"/> */

#include "latina.h"
#include "moderamen.h"

nomen structura {
                   b32 usa;       /* umquam occupata */
                   b32 occupata;
    ModeramenIdentitas identitas; /* occupantis, aut ultimi */
                   i32 vacatio;   /* ordo quo vacata est */
} ModeramenSedes;

nomen structura {
    ModeramenSedes sedes[MODERAMEN_SEDES_MAXIMAE];
               i32 vacationes; /* numerator ordinis */
               i32 neglecta;   /* moderamina sine sede relicta */
} ModeramenSedilia;

vacuum
moderamen_sedilia_initiare (
    ModeramenSedilia* sedilia);

/*
 * moderamen_sedilia_assidere - moderamini conexo sedem dare
 *
 * Redde: sedes (0 .. SEDES_MAXIMAE - I); -1 si omnes occupatae
 * (neglecta crescit) aut argumentum malum (NIHIL, tituli longitudo
 * ultra MODERAMEN_TITULI_MAXIMI; non numeratur)
 */
s32
moderamen_sedilia_assidere (
                ModeramenSedilia* sedilia,
     constans ModeramenIdentitas* identitas);

/*
 * moderamen_sedilia_surgere - sedem vacare (moderamen seiunctum)
 *
 * Redde: VERUM si sedes occupata erat et nunc vacat
 */
b32
moderamen_sedilia_surgere (
    ModeramenSedilia* sedilia,
                 i32  sedes);

b32
moderamen_sedilia_occupata (
    constans ModeramenSedilia* sedilia,
                          i32  sedes);

/* identitas occupantis aut ultimi; NIHIL si sedes numquam usa */
constans ModeramenIdentitas*
moderamen_sedilia_identitas (
    constans ModeramenSedilia* sedilia,
                          i32  sedes);

#endif /* MODERAMEN_SEDES_H */
