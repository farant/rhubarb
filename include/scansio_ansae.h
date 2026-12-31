/* scansio_ansae.h - ANSAE: ubi manus et pedes in forma quavis teneant
 *
 * Ansae manu non ponuntur: ex triangulis statuae leguntur. Ansa est
 * punctum in COSTA convexa, fere librata, cuius facies superior sursum
 * spectat et cuius frons libera est: limen fenestrae, trabs, subgrunda,
 * crepido saxi - omnia eadem regula. Costa intra aliud solidum latens
 * (tergum trabis in muro) ansa non est.
 *
 * Superficies quoque ipsas tenet: radius ad eas mittitur (humus,
 * paries, spatium super caput). Materia LIBERA est si ubique
 * prehendi potest (saxum); aliter ansae solae valent (tectorium).
 *
 * Statua immota: in quiete sumitur, unitatibus mundi.
 */
#ifndef SCANSIO_ANSAE_H
#define SCANSIO_ANSAE_H

/* <aedilis corpus="lib/scansio_ansae.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"

nomen structura ScansioFacies ScansioFacies;

nomen structura {
    StereometriaVector locus;
    StereometriaVector foras;      /* librata, a saxo ad scandentem */
                   f32 bonitas;    /* 0 .. 1: quam plana et acuta */
} ScansioAnsa;

nomen structura {
    StereometriaVector locus;
    StereometriaVector normalis;
                   f32 distantia;
                   b32 libera;
                   b32 adversa;    /* faciem a fronte offendit;
                                    * FALSUM: ex solido exit */
                   i32 forma;      /* statua cuius facies est */
} ScansioTactus;

/*
 * scansio_facies_struere - triangula et ansas ex statua legere
 *
 * @liberae: per materiam statuae, NIHIL = nulla libera
 *
 * Redde: NIHIL si statua sine triangulis aut memoria deficit
 */
ScansioFacies*
scansio_facies_struere (
    constans Statua* statua,
       constans b32* liberae,
            Piscina* piscina);

/* idem ex statuis pluribus simul (oppidum ex partibus). @liberae: per
 * statuam ut supra, NIHIL = nulla usquam */
ScansioFacies*
scansio_facies_ex_statuis (
    constans Statua* constans* statuae,
       constans b32* constans* liberae,
                          i32  numerus,
                      Piscina* piscina);

/*
 * FACIES EX MUNDO PICTO: triangula rerum locatarum quae capsam
 * attingunt, in locis mundi. Materiae excisae, perlucidae, fluentes
 * omittuntur.
 *
 * colligere statuas legit et triangula COPIAT; perficere (index,
 * ansae) solum copiam tangit, ergo in filo operarii currere potest dum
 * statuae abeunt. Ante perficere facies nulli alii usui est.
 *
 * @liberae: per locatam, NIHIL = nulla
 * Redde: NIHIL si nihil in capsa aut memoria deficit
 */
ScansioFacies*
scansio_facies_colligere (
    constans StatuaLocata* locatae,
             constans b32* liberae,
                      i32  numerus,
       StereometriaVector  imum,
       StereometriaVector  summum,
                  Piscina* piscina);

i32
scansio_triangulorum (
    constans ScansioFacies* f);

/* semel per faciem collectam; FALSUM: memoria deficit */
b32
scansio_facies_perficere (
    ScansioFacies* f,
          Piscina* piscina);

constans ScansioAnsa*
scansio_ansae (
    constans ScansioFacies* f,
                       i32* numerus);

/* ansae intra @radium, indicibus crescentibus. Redde: quot scriptae */
i32
scansio_ansas_quaerere (
    constans ScansioFacies* f,
        StereometriaVector  centrum,
                       f32  radius,
                       i32* indices,
                       i32  capacitas);

/* prima facies ab @origine secundum @directionem (longitudo I) intra
 * @distantiam. FALSUM: nulla */
b32
scansio_radium_mittere (
    constans ScansioFacies* f,
        StereometriaVector  origo,
        StereometriaVector  directio,
                       f32  distantia,
             ScansioTactus* tactus);

#endif /* SCANSIO_ANSAE_H */
