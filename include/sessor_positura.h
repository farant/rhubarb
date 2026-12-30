/* <aedilis corpus="lib/sessor_positura.c"/> */
/* sessor_positura.h - persona in vehiculo quolibet sedens: corpus in
 * sella, pedes et manus ubi vehiculum iubet
 *
 * Ossa per titulos cognoscuntur (leg_l, thigh_l, arm_l, ...). Artus
 * duorum ossium flectitur (genu ante, cubitus deorsum); artus unius
 * ossis ad metam vertitur et modice extenditur aut contrahitur.
 * Quadrupes pedibus posterioribus pedalat, prioribus ansas tenet.
 *
 * USUS:
 *   p = sessor_posituram_creare(piscina);
 *   persona mutata: sessor_posituram_personae(p, statua, tituli);
 *   quadro quoque:  sessor_posituram_locare(p, &sedes, facies, &l);
 */

#ifndef SESSOR_POSITURA_H
#define SESSOR_POSITURA_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"

#define SESSOR_NODI  CCLVI

/* omnia in mundo. Index 0 = sinistrum (+x personae), 1 = dextrum */
nomen structura {
    StereometriaMatrix vehiculum;    /* rotatio et locus, sine scala */
    StereometriaVector sella;        /* summa sella */
    StereometriaVector pedes[II];
    StereometriaVector manus[II];
                   f32 pronum;       /* gradus: truncus ante nutat */
                   f32 nutus;        /* gradus: in latera, pedibus
                                      * actis */
} SessorSedes;

nomen structura SessorPositura SessorPositura;

SessorPositura*
sessor_posituram_creare (
    Piscina* piscina);

/* Redde: artus inventi (0: persona sedet sed nihil flectitur) */
i32
sessor_posituram_personae (
     SessorPositura* p,
    constans Statua* statua,
    constans chorda* tituli);

/* @facies: gradus, quibus @locata nunc in mundo versa est. @sedet:
 * 0 .. 1; infra 1 positura quam @locata iam habet admiscetur (ascendens
 * aut descendens) */
vacuum
sessor_posituram_locare (
          SessorPositura* p,
    constans SessorSedes* sedes,
                     f32  facies,
                     f32  sedet,
            StatuaLocata* locata);

#endif /* SESSOR_POSITURA_H */
