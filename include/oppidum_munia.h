/* oppidum_munia.h - munia (munia.h) in oppido (oppidum.h): sedes e
 * consilio et rete viarum, loca posita, partes et stationes in axibus
 * oppidi
 *
 * Puteus aream tenet; pistrinum faciem inferiorem domus cuiusdam prope
 * aream. Aedificium nullum mutatur: facies occupata in
 * Oppidum.occupata scribitur (oppidum_munia_occupare), quam ceteri
 * moduli legunt. Quomodo partes pingantur hic nescitur: stilus formas
 * dat (oppidum_munia_statua.h).
 *
 * USUS:
 *   r = oppidum_rete_nudum_struere(piscina, o);
 *   m = oppidum_munia_struere(piscina, o, r, oppidum_munia_formae());
 *   oppidum_munia_occupare(o, m);
 *   deinde statuae et rete oppidi ut semper
 */
#ifndef OPPIDUM_MUNIA_H
#define OPPIDUM_MUNIA_H

/* <aedilis corpus="lib/oppidum_munia.c"/> */

#include "latina.h"
#include "munia.h"
#include "oppidum.h"
#include "oppidum_rete.h"
#include "piscina.h"

#define OPPIDUM_MUNIA_DOMUS_MAXIMAE   XL
#define OPPIDUM_MUNIA_CORPUS          29     /* radius stantis: 0.45 */

/* pars loci in axibus oppidi: medium vestigii, pes */
nomen structura {
              s32 locus;        /* in munia->loci */
              s32 x;
              s32 y;
              s32 z;
              s32 d_x;          /* foras */
              s32 d_z;
    MuniaPositura positura;
} OppidumMuniaRes;

/* statio operis: x, y, z, d_x, d_z ut in oppidum_rete.h */
nomen structura {
            s32 locus;
            s32 pars;           /* index in .res; -I: nulla */
            s32 punctum;        /* retis; -I: nullum prope */
            s32 radius;
    MuniaStatio statio;
} OppidumMuniaStatio;

nomen structura {
                 Munia* munia;
                   s32  sedium;
            MuniaSedes* sedes;
                   s32* aedificia;    /* sedis; -I: area */
                   s32  rerum;
       OppidumMuniaRes* res;
                   s32  stationum;    /* loci k, statio i: ordine */
    OppidumMuniaStatio* stationes;
                   s32  domuum;       /* MuniaMandatum.domus: index */
                   s32  ianuae[OPPIDUM_MUNIA_DOMUS_MAXIMAE];
} OppidumMunia;

/*
 * oppidum_munia_struere
 *
 * @rete: viae sine rebus (oppidum_rete_nudum_struere)
 * @formae: stili, MUNIA_PARTIUM
 *
 * Redde: NIHIL si argumentum NIHIL aut memoria deficit
 */
OppidumMunia*
oppidum_munia_struere (
                 Piscina* piscina,
        constans Oppidum* o,
    constans OppidumRete* rete,
     constans MuniaForma* formae);

/* facies et puteum in o->occupata scribere; priora delet */
vacuum
oppidum_munia_occupare (
                  Oppidum* o,
    constans OppidumMunia* m);

/* stationes retis (exspectantium, colloquentium) quas pars loci stans
 * tegit tollere; socius ablati solus manet.
 *
 * Redde: quot ablatae */
s32
oppidum_munia_stationes_liberare (
              OppidumRete* rete,
    constans OppidumMunia* m);

/* res quae viam angustat aut parietem intrat, et statio operis sine
 * puncto aut in muro: summa, 0 esse debet */
s32
oppidum_munia_iudicare (
         constans Oppidum* o,
     constans OppidumRete* rete,
    constans OppidumMunia* m);

#endif /* OPPIDUM_MUNIA_H */
