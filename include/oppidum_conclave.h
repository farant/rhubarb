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
                s32 locus;          /* in munia->loci; -I: domus tantum */
                s32 x;
                s32 y;
                s32 z;
                s32 d_x;
                s32 d_z;
    ConclavePetitio petitio;
} OppidumConclave;

/*
 * oppidum_conclavia_legere - pistrina, deinde domus ceterae, quae ianuam habent
 * (inferior potior). Officinae aliae conclave nondum habent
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

#endif /* OPPIDUM_CONCLAVE_H */
