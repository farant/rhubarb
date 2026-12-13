/* secretum.h - Plagulae SECRETAE: lectio et scriptura domino soli
 *
 * Claves, tesserae, secreta servi in plagula iacent quam NEMO praeter
 * dominum legere debet. Haec plagula pactum UNUM tenet, ne quaeque
 * bibliotheca suam aperturam crudam et suam probationem modi ferat:
 *
 *   SCRIBERE: plagula NOVA (numquam supra exsistentem), domino soli
 *   patens, in discum firmata. Defectus plagulam semiscriptam tollit.
 *
 *   LEGERE: plagula regularis, non nexus; RECUSATUR si aliis patet.
 *
 * "Domino soli" per systema:
 *   POSIX: modus 0600 in creatione; lectio recusat si bita coetus aut
 *   ceterorum posita sunt (modus & 077). Nexus symbolicus non
 *   sequitur.
 *   Windows: bita illa non sunt. Plagula cum indice aditus PROPRIO
 *   creatur (sine hereditate a directorio) qui aditum dat usori
 *   processus, systemati (SYSTEM) et administratoribus solis; lectio
 *   indicem relegit et recusat si quis ALIUS in eo aditum habet,
 *   hereditatus quoque. Administratores ut radix POSIX: legere
 *   semper possunt. Punctum iterationis (nexus) recusatur.
 *
 * NUMQUAM per librum lectionum: contentum secretum est. Via sola
 * (in deletione post defectum) notatur.
 */
#ifndef SECRETUM_H
#define SECRETUM_H

#include "latina.h"

nomen enumeratio {
    SECRETUM_BENE = 0,
    SECRETUM_ABEST,          /* legere: plagula non exstat */
    SECRETUM_NON_REGULARE,   /* legere: nexus, directorium, aliud */
    SECRETUM_PATET,          /* legere: aliis quam domino patet */
    SECRETUM_EXSTAT,         /* scribere: plagula iam exstat */
    SECRETUM_ERROR           /* argumenta mala aut systema deficit */
} SecretumStatus;

/* Legere usque ad 'capacitas' octetos in alveum.
 *
 * *lecta = numerus lectorum. Plagula longior quam capacitas: lecta ==
 * capacitas - vocans qui mensuram exactam vult capacitatem uno
 * maiorem praebeat et lecta conferat.
 *
 * Redde: SECRETUM_BENE, aut causa; tunc alveus zephyris impletur et
 * *lecta = 0.
 */
SecretumStatus
secretum_legere (
    constans character* via,
                    i8* alveus,
                   i32  capacitas,
                   i32* lecta);

/* Scribere plagulam NOVAM domino soli patentem, in discum firmatam.
 *
 * Redde: SECRETUM_BENE; SECRETUM_EXSTAT si via iam exstat (nihil
 * mutatur); SECRETUM_ERROR aliter (plagula semiscripta tollitur).
 */
SecretumStatus
secretum_scribere_novum (
    constans character* via,
           constans i8* datum,
                   i32  mensura);

#endif /* SECRETUM_H */
