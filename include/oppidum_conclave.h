/* oppidum_conclave.h - domus oppidi ut PETITIO CONCLAVIS (conclave.h):
 * mensurae parietum, ianua, fenestrae, furnus et taberna sicut foris
 * stant; et ubi in oppido conclave iaceat
 *
 * Nihil hic excogitatur: quod e via videtur, idem intus eodem loco est.
 * Domus eadem semper idem conclave dat.
 *
 * USUS:
 *   n = oppidum_conclavia_legere(o, rete, munia, domus, MAXIMAE);
 *   conclave_disponere(&domus[k].petitio, &c);
 */
#ifndef OPPIDUM_CONCLAVE_H
#define OPPIDUM_CONCLAVE_H

/* <aedilis corpus="lib/oppidum_conclave.c"/> */

#include "latina.h"
#include "conclave.h"
#include "oppidum.h"
#include "oppidum_munia.h"
#include "oppidum_rete.h"

/* limen in axibus oppidi (OPPIDUM_UNITAS); d_x, d_z foras, longitudo
 * OPPIDUM_RETIS_DIRECTIO. Axis x conclavis: (d_z, -d_x) */
nomen structura {
                s32 aedificium;
                s32 locus;          /* in munia->loci; -I: domus */
                s32 x;
                s32 y;
                s32 z;
                s32 d_x;
                s32 d_z;
    ConclavePetitio petitio;
} OppidumConclave;

/*
 * oppidum_conclavia_legere - pistrina, deinde domus ceterae cum ianua
 * (inferior potior). Taberna vini conclave nondum habet
 *
 * @domus: 'maximae' capit
 *
 * Redde: numerus
 */
s32
oppidum_conclavia_legere (
         constans Oppidum* o,
     constans OppidumRete* rete,
    constans OppidumMunia* m,
          OppidumConclave* domus,
                      s32  maximae);

/* an persona ianuam @q intrare velit. @p: limen in mundo; @corpus:
 * x y z; @i_x, @i_z: intentum in mundo (0 0: baculus solutus).
 * @tacet: qui modo exiit baculo tento non redit; vocans VERUM scribit
 * cum foras itur, haec functio solvit cum baculus quiescit aut persona
 * longe abiit */
b32
oppidum_conclave_intratur (
    constans OppidumConclave* q,
                constans f32* p,
                constans f32* corpus,
                         f32  i_x,
                         f32  i_z,
                         b32* tacet);

/* ansa valvae foris: a medio ad sinistram intrantis, supra limen, ante
 * parietem. Et statua oppidi et manus personae hanc legunt */
#define OPPIDUM_ANSAE_LATUS      0.5f
#define OPPIDUM_ANSAE_ALTITUDO   1.0f
#define OPPIDUM_ANSAE_ANTE       0.16f

/* an persona ad ianuam  iens iam ansam petat; argumenta ut supra.
 * @ansa: x y z in mundo */
b32
oppidum_conclave_ansam_petit (
    constans OppidumConclave* q,
                constans f32* p,
                constans f32* corpus,
                         f32  i_x,
                         f32  i_z,
                         f32* ansa);

/* gyrus oculi (gradus) quo "deorsum" a domo ducit, ut in conclavi */
f32
oppidum_conclave_gyrus_foris (
    constans OppidumConclave* q);

#endif /* OPPIDUM_CONCLAVE_H */
