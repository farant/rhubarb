/* ambulator_viae.h - viae insulae novae: quo eant, et in solo
 *
 * orbis_viae.h rete computat sed terram et fines non novit. Hic terra
 * insulae in craticulam legitur, fines inveniuntur (oppida, portus,
 * fodinae, pascua, crater, castella), et viae computatae regioni
 * dantur (TerrenumRegio.via): solum, color, plantae eas sequuntur.
 *
 * Oppidum primum solum locum suum certum habet; cetera nondum
 * aedificata sunt (vide OPPIDA in lib/ambulator_viae.c).
 *
 * USUS (post sedes regionis, ante tesseras primas):
 *   si (ambulator_vias_parare(&viae, piscina, orbis, &regio, latus,
 *       VERUM, "build/viae/insula.viae"))
 *       (vacuum)ambulator_vias_regioni_dare(&viae, &regio);
 */
#ifndef AMBULATOR_VIAE_H
#define AMBULATOR_VIAE_H

/* <aedilis corpus="lib/ambulator_viae.c"/> */

#include "latina.h"
#include "orbis_terrenum.h"
#include "orbis_viae.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_viae.h"

enumeratio {
    AMBULATOR_FINIS_OPPIDUM = 0,
    AMBULATOR_FINIS_PORTUS,
    AMBULATOR_FINIS_FODINA,
    AMBULATOR_FINIS_PASCUA,
    AMBULATOR_FINIS_CRATER,
    AMBULATOR_FINIS_CASTELLUM,
    AMBULATOR_FINIS_SACELLUM,
    AMBULATOR_FINIUM_GENERA
};

/* piscina, orbis, regio vivant quamdiu haec */
nomen structura {
                  Piscina* piscina;
   constans  OrbisTerrenum* orbis;
   constans TerrenumRegio* regio;
                      s32  insulae_latus;
         OrbisViarumTerra  terra;
                      s32* altitudo;
                      s32* aqua;
                       i8* genus;
         OrbisViarumFinis  fines[ORBIS_VIARUM_FINES];
                      s32  genera[ORBIS_VIARUM_FINES];
                      s32  finium;
                OrbisViae* viae;
             TerrenumVias* solum;
                     b32  lecta;     /* rete ex plagula, non computatum */
} AmbulatorViae;

/* rete computare; regio SINE viis sit. Ubi regio->nudum rem
 * formatam dicit, via circum eam it. 'castella': semitae ad ea
 * quoque. FALSUM: insula aut memoria deest.
 *
 * @condita: plagula ubi rete inter cursus manet (orbis_viae_condita.h);
 * legitur si terra et fines idem sunt, aliter computatur et scribitur.
 * NIHIL: semper computatur. Plagula deleta aut fracta error non est */
b32
ambulator_vias_parare (
             AmbulatorViae* viae,
                   Piscina* piscina,
    constans OrbisTerrenum* orbis,
    constans TerrenumRegio* regio,
                       s32  insulae_latus,
                       b32  castella,
        constans character* condita);

/* vias computatas regioni dare: solum ex 'regio' legitur, deinde
 * regio->via ponitur */
b32
ambulator_vias_regioni_dare (
    AmbulatorViae* viae,
    TerrenumRegio* regio);

/* punctum craticulae proximum; -I: extra */
s32
ambulator_viae_punctum (
    constans AmbulatorViae* viae,
                       f32  x,
                       f32  z);

#endif /* AMBULATOR_VIAE_H */
