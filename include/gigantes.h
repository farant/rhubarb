/* gigantes.h - GIGANTES: gigas unus, aut duo tresve simul, ut hostis
 * unus aulae
 *
 * Super gigas.h stat. Cum unus est, omnia ipsius gigantis sunt et eadem
 * ad bitum. Cum plures:
 *   vita     cuiusque minor (GigasMores.vita_binorum, vita_ternorum)
 *   vices    non omnes simul oppugnant: ceteri cedunt et circumeunt
 *            (Gigas.cedit), ita ut quae in solo signantur legi possint
 *   spatium  corpora inter se dirimuntur
 *   somnus   uno excitato omnes surgunt
 *
 * USUS:
 *   gigantes_ponere(&grex, &pugna, &pugnae, &mores, II, x, z, ax, az);
 *   gigantes_fines_ponere(&grex, ...);
 *   quoque gradu: pugna_gradi(...); gigantes_curare(&grex, &pugna,
 *       &pugnae, &mores, PUGNA_DT);
 *   gigantes_victi(&grex): omnes moriuntur aut iacent
 * In conclavi proprio: gigantes_incipere, gigantes_gradi.
 */
#ifndef GIGANTES_H
#define GIGANTES_H

/* <aedilis corpus="lib/gigantes.c"/> */

#include "latina.h"
#include "gigas.h"
#include "gigas_mores.h"
#include "pugna.h"

#define GIGANTES_MAXIMI  III

nomen structura {
    Gigas singuli[GIGANTES_MAXIMI];
      i32 numerus;                     /* positi, vivi aut mortui; 0:
                                        * nemo adest */
      f32 mora;                        /* ante oppugnationem alterius */
      f32 vita_pars;                   /* cuiusque, cum positi sunt */
} Gigantes;

/* @numerus I .. GIGANTES_MAXIMI, iuxta (x, z) in ordine transverso
 * dormientes. FALSUM (et nemo ponitur) si pugna plena est */
b32
gigantes_ponere (
               Gigantes* gigantes,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    i32  numerus,
                    f32  x,
                    f32  z,
                    f32  ante_x,
                    f32  ante_z);

vacuum
gigantes_fines_ponere (
    Gigantes* gigantes,
         f32  minimum_x,
         f32  maximum_x,
         f32  minimum_z,
         f32  maximum_z);

/* visus et visus_finis omnium (gigas.h) */
vacuum
gigantes_visum_ponere (
    Gigantes* gigantes,
         f32  visus,
         f32  finis);

vacuum
gigantes_tollere (
    Gigantes* gigantes,
       Pugna* pugna);

/* POST pugna_gradi eiusdem gradus */
vacuum
gigantes_curare (
               Gigantes* gigantes,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    f32  dt);

/* omnes dormiunt; sine ullo FALSUM */
b32
gigantes_dormiunt (
    constans Gigantes* gigantes);

/* omnes integri */
b32
gigantes_integri (
    constans Gigantes* gigantes);

/* nemo iam vivit */
b32
gigantes_victi (
    constans Gigantes* gigantes);

/* omnes iam iacent */
b32
gigantes_ceciderunt (
    constans Gigantes* gigantes);

i32
gigantes_vivi (
    constans Gigantes* gigantes);

/* conclave proprium, ut gigas_incipere */
vacuum
gigantes_incipere (
               Gigantes* gigantes,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    i32  numerus,
                    i32  athletarum,
                    i64  semen);

/* ut gigas_socium_ponere */
vacuum
gigantes_socium_ponere (
               Gigantes* gigantes,
                  Pugna* pugna,
    constans PugnaMores* pugnae,
    constans GigasMores* mores,
                    b32  adest);

/* gradus unus pugnae et gigantum in conclavi, cum exitu */
vacuum
gigantes_gradi (
                 Gigantes* gigantes,
                    Pugna* pugna,
      constans PugnaMores* pugnae,
      constans GigasMores* mores,
   constans PugnaVoluntas* voluntates,
                      f32  dt);

i32
gigantes_signatura (
    constans Gigantes* gigantes);

/* pericula omnium vitat; apertum, deinde proximum petit */
PugnaVoluntas
gigantes_automaton (
      constans Gigantes* gigantes,
         constans Pugna* pugna,
    constans GigasMores* mores,
                    i32  athleta);

#endif /* GIGANTES_H */
