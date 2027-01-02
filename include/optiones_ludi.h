/* optiones_ludi.h - OPTIONES INITII: verba lineae mandati per tabulas
 *
 * Pars ludi quaeque optiones suas in tabula CONSTANTI declarat, iuxta
 * structuram quam implent; ludus partes enumerat, linea una per
 * partem. Lector, valores praestituti et auxilium (-usus) ex eisdem
 * tabulis fiunt: optio nova linea una est.
 *
 * ORDO CAMPORUM idem ac in ConstitutioMos (constitutio_mores.h).
 *
 * VALORES PRAESTITUTI textu in tabula stant, uno loco; NIHIL: quod in
 * structura iam est manet (vocans implevit). Vexilla semper FALSUM
 * incipiunt.
 *
 * FINES ET PRAESTITUTA E CONSTANTIBUS: OPTIONES_TEXTUS(GREX_MAXIMUS)
 * textum numeri reddit. Constans litterae numeri nudae sint: summam,
 * uncos aut enumerationem optiones_ludi_probare recusat.
 *
 * VERBUM POSTERIUS VINCIT. Qui verba servata aut brevia expandit ea
 * ANTE verba hominis ponit et semel legit.
 *
 * USUS:
 *   hic constans OptioLudi OPTIONES[] = {
 *       { "-oves", OPTIO_NUMERUS, offsetof(Mores, oves), "0", "64",
 *         "12", "N", "how many sheep there are" },
 *       { "-occulta", OPTIO_VEXILLUM, offsetof(Mores, occulta),
 *         NIHIL, NIHIL, NIHIL, NIHIL, "keep the window hidden" } };
 *   partes[0].titulus  = "Sheep";
 *   partes[0].tabula   = OPTIONES;
 *   partes[0].numerus  = II;
 *   partes[0].sedes    = &mores;
 *   si (!optiones_ludi_legere(partes, I, argc, argv, &causa))
 *       causa.textus in stderr, deinde optiones_ludi_usus(...)
 */

#ifndef OPTIONES_LUDI_H
#define OPTIONES_LUDI_H

/* <aedilis corpus="lib/optiones_ludi.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

#define OPTIONES_LUDI_SERIES  XVI     /* verba optionis iterabilis */
#define OPTIONES_LUDI_CAUSA   CCLVI

nomen enumeratio {
    OPTIO_VEXILLUM = ZEPHYRUM,  /* b32; sine valore: adest, VERUM */
    OPTIO_VERITAS,              /* b32; valor 0 aut 1 */
    OPTIO_NUMERUS,              /* s32; i32 quoque si minimum positivum
                                 * est */
    OPTIO_LONGUS,               /* s64, fines quoque */
    OPTIO_FRACTUS,              /* f32 */
    OPTIO_TEXTUS,               /* constans character*, ex argv */
    OPTIO_MAGNITUDO,            /* i32[II]: "1280x720"; fines utrique
                                 * lateri */
    OPTIO_SERIES,               /* OptionumSeries: iterari licet */
    OPTIO_NEGATIO               /* b32; sine valore: adest, FALSUM.
                                 * Campus alterius optionis est, quae
                                 * praestitutum ponit */
} OptioGenus;

nomen structura {
    constans character* valores[OPTIONES_LUDI_SERIES];
                   i32  numerus;
} OptionumSeries;

nomen structura {
    constans character* titulus;       /* "-oves" */
            OptioGenus  genus;
        memoriae_index  locus;         /* offsetof in structura */
    constans character* minimum;       /* NIHIL: sine fine */
    constans character* maximum;
    constans character* praestitutum;  /* NIHIL: manet quod est */
    constans character* argumentum;    /* "N", "FILE"; vexillum NIHIL */
    constans character* descriptio;    /* Anglice, linea una */
} OptioLudi;

/* pars ludi una: tabula et structura quam implet */
nomen structura {
    constans character* titulus;       /* caput in auxilio */
    constans OptioLudi* tabula;
                   i32  numerus;
                vacuum* sedes;
} OptionesPars;

nomen structura {
          b32 usus;                    /* "-usus", "-help": homo auxilium
                                        * petit, non erravit */
    character textus[OPTIONES_LUDI_CAUSA];
} OptionesCausa;

#define OPTIONES_NUMERUS(tabula) \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[ZEPHYRUM])))

/* constans macro ut textus, prius expansa: XVI fit "16" */
#define OPTIONES_TEXTUS(numerus)       OPTIONES_TEXTUS_NUDUS(numerus)
#define OPTIONES_TEXTUS_NUDUS(numerus) #numerus

/* tabulae ipsae sanae: tituli '-' incipiunt et semel declarantur
 * trans partes omnes, fines legi possunt et ordinati sunt,
 * praestituta eos servant. Ludus hoc in probatione vocet; legere
 * idem poscit */
b32
optiones_ludi_probare (
    constans OptionesPars* partes,
                      i32  numerus,
            OptionesCausa* causa);

/* praestituta ponere, deinde argv[I ..] legere. FALSUM: verbum
 * ignotum, valor deest aut extra fines, auxilium petitum; structurae
 * tunc ex parte impletae sunt */
b32
optiones_ludi_legere (
    constans OptionesPars*  partes,
                      i32   numerus,
                  integer   argc,
     character* constans*   argv,
            OptionesCausa*  causa);

/* auxilium: per partem caput, per optionem linea cum praestituto */
chorda
optiones_ludi_usus (
       constans character* ludus,
    constans OptionesPars* partes,
                      i32  numerus,
                  Piscina* piscina);

#endif /* OPTIONES_LUDI_H */
