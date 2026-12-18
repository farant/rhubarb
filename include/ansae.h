/* ansae.h - ansae cum generatione: nomina tuta rerum quae creantur
 * et solvuntur (project-specs/pictura-gpu-spec.md, regula II)
 *
 * Ansa numerus est, non monstrator: index loci et generatio eius.
 * Locus solutus generationem auget, ergo ansa vetus (res iam soluta)
 * agnoscitur et negatur, etiam si locus iam alii rei datus est.
 * ZEPHYRUM numquam ansa valida est.
 *
 * Quisque locus titulum fert, ut relatio finalis dicat QUAE res
 * adhuc vivant. Datum vocantis (res ipsa) extra manet, in tabula
 * parallela per indicem.
 *
 * Pura: nulla machina, in omni systemate probata.
 */
#ifndef ANSAE_H
#define ANSAE_H

#include "latina.h"
#include "piscina.h"

#define ANSAE_TITULUS_MAXIMUS  XLVIII    /* cum NUL */
#define ANSAE_CAPACITAS_MAXIMA 65535u    /* index XVI bitos tenet */

nomen structura {
    character titulus[ANSAE_TITULUS_MAXIMUS];
          i32 generatio;     /* I .. 65535; numquam ZEPHYRUM */
          s32 proximus;      /* catena liberorum; -1 = finis */
          b32 vivus;
} AnsaeLocus;

nomen structura {
    AnsaeLocus* loci;
           i32  capacitas;
           i32  vivae;
           s32  liber;       /* caput catenae; -1 = plena */
} Ansae;

/* Tabulam parare. FALSUM si capacitas ZEPHYRUM, nimia, aut memoria
 * deest */
b32
ansae_initiare (
      Ansae* ansae,
    Piscina* piscina,
        i32  capacitas);

/* Locum capere. titulus NIHIL = "(sine titulo)"; longior truncatur.
 *
 * Reddit: ansam, aut ZEPHYRUM si tabula plena */
i32
ansae_capere (
                 Ansae* ansae,
    constans character* titulus);

/* Index loci si ansa vivit; -1 si vetus, falsa aut ZEPHYRUM */
s32
ansae_index (
    constans Ansae* ansae,
               i32  ansa);

/* Locum solvere. FALSUM si ansa non vivit (nihil mutatur) */
b32
ansae_solvere (
    Ansae* ansae,
      i32  ansa);

/* Numerus ansarum vivarum */
i32
ansae_vivae (
    constans Ansae* ansae);

/* Ansa viva n-ta (a ZEPHYRO, ordine loci), pro relatione.
 *
 * Reddit: ansam, aut ZEPHYRUM si pauciores vivunt */
i32
ansae_viva (
    constans Ansae* ansae,
               i32  numerus);

/* Titulus ansae vivae; "" si non vivit */
constans character*
ansae_titulus (
    constans Ansae* ansae,
               i32  ansa);

#endif /* ANSAE_H */
