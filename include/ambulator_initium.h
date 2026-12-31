/* ambulator_initium.h - QUOMODO AMBULATOR INCIPIAT: optiones quas arbor
 * haec meminit, et mundi quos index personarum offert
 *
 * Utrumque VERBA sunt: optiones ordinariae, quales homo scribit, ante
 * lectionem lineae mandati insertae. Ergo nullus valor hic
 * declaratur, et quod homo ipse scribit vincit: verba eius posteriora
 * sunt.
 *
 * MEMORIA in tabula communi stat ("initium.optiones"), ergo in
 * editionibus huius arboris (build/ambulator/editiones.volumen):
 * arbor alia, computatorium aliud, aliam memoriam habet. Legenda
 * solum ubi homo ludit; probatio eam numquam accipit.
 *
 * MUNDUM ADDERE AUT TOLLERE: linea una in MUNDI (lib).
 *
 * USUS:
 *   verba = ambulator_initii_verba(tabula, piscina);
 *   ambulator_initium_dilatare(&d, mundus, verba, argc, argv, piscina);
 *   d.argc, d.argv                      linea mandati dilatata
 */
#ifndef AMBULATOR_INITIUM_H
#define AMBULATOR_INITIUM_H

/* <aedilis corpus="lib/ambulator_initium.c"/> */

#include "latina.h"
#include "ambulator_mundi.h"
#include "constitutio.h"
#include "piscina.h"

#define AMBULATOR_INITII_VALOR    "initium.optiones"
#define AMBULATOR_INITII_MEMORIA  "-memora"

/* mundus in indice; verba spatiis divisa */
nomen structura {
     constans character* titulus;    /* quod homo legit */
     constans character* verba;
        AmbulatorMundus  communis;   /* ALIUS: locus non servatur */
} AmbulatorInitiiMundus;

i32
ambulator_initii_mundorum (vacuum);

/* NIHIL: index extra fines */
constans AmbulatorInitiiMundus*
ambulator_initii_mundus (
    i32 k);

/* index insulae: @insula ut optio -insula (negativa: ordinaria) */
i32
ambulator_initii_mundus_insulae (
    s64 insula);

/* modulum "initium" instituere */
b32
ambulator_initium_instituere (
         Constitutio* tabula,
    ConstitutioCausa* causa);

/* verba servata, lineis divisa; "" si nulla */
constans character*
ambulator_initii_verba (
    constans Constitutio* tabula,
                 Piscina* piscina);

/* lineam mandati totam, sine -memora ipso, meminisse; vacua memoriam
 * delet */
b32
ambulator_initium_memorare (
           Constitutio*  tabula,
               integer   argc,
             character** argv,
                   s64   tempus,
               Piscina*  piscina,
      ConstitutioCausa*  causa);

nomen structura {
      integer   argc;
    character** argv;
} AmbulatorInitiumDilatatum;

/* programma, @memoria, linea data; @mundus (aut NIHIL) memoriam
 * sequitur, et -insula eius loco tacetur.
 * Homo servatum nominat aut officinam aperit: servatum et index
 * memoriae tacent. FALSUM: memoria deest */
b32
ambulator_initium_dilatare (
         AmbulatorInitiumDilatatum*  d,
    constans AmbulatorInitiiMundus*  mundus,
                constans character*  memoria,
                           integer   argc,
                         character** argv,
                           Piscina*  piscina);

#endif /* AMBULATOR_INITIUM_H */
