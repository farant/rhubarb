/* aliger_lusor.h - persona ducta (mundus_lusor.h) machina volante
 * vehitur (aliger.h): iussa, solum, corpus, oculus
 *
 * Baculus (aut claves ambulandi) machinam regit, non directionem in
 * mundo: in latus = inclinari, ad se = proram tollere (inversus FALSUM:
 * contra). Bulla saltus tenta = pedes agunt et alae quatiuntur. In solo
 * baculus ante sine alis pedalat, ad se frenat; satis celer ad se
 * tractus aut pedibus actis machina surgit.
 *
 * MACHINA STAT ubi relicta est (adest): prope eam persona ascendit.
 * Qui in aere desilit machinam amittit (evanescit).
 *
 * USUS, gradu quoque ANTE mundus_lusor_gradi:
 *   aliger_lusor_ponere(&u, &l);            machina iuxta personam
 *   si (aliger_lusor_prope(&u, &l)) aliger_lusor_ascendere(&u, &l);
 *   aliger_lusor_descendere(&u);            gradu proximo ubi licet
 *   aliger_lusor_curare(&u, &l, dt);
 */

#ifndef ALIGER_LUSOR_H
#define ALIGER_LUSOR_H

/* <aedilis corpus="lib/aliger_lusor.c"/> */

#include "latina.h"
#include "aliger.h"
#include "mundus_lusor.h"
#include "mundus_solum.h"

nomen structura {
    AligerMores motus;
            b32 inversus;         /* ad se tractus proram tollit */
            f32 oculi_recessus;   /* distantia oculi multiplicatur */
            f32 oculi_sequela;    /* quam cito oculus post machinam
                                   * vertatur (0: numquam) */
} AligerLusorMores;

nomen structura {
      AligerLusorMores  mores;
    AligerTerraFunctio  procul;       /* extra tabulam; NIHIL: nihil */
                vacuum* procul_datum;
    AligerMolleFunctio  molle;        /* comae; NIHIL: nullae */
                vacuum* molle_datum;
                Aliger  machina;
                Aliger  picta;        /* machina inter gradus: hanc
                                       * pinge, hanc oculus sequitur */
                   b32 adest;        /* machina in mundo est */
                   b32 vehitur;
                   b32 finienda;
                   b32 retro_tentus; /* tractus ante tactum: frenat,
                                       * non iterum tollit */
                   f32 libra;        /* y lenita: hinc pingitur */
                   f32 recessus;     /* 0 .. 1 */
                   f32 oculi_quies;
                   f32 tempus;       /* secundae ex quo vehitur */
    /* signa gradus ultimi */
                   b32 incepit;
                   b32 finita;
} AligerLusor;

AligerLusorMores
aliger_lusor_mores_ordinarii (
    vacuum);

/* @mores: NIHIL = ordinarii */
vacuum
aliger_lusor_initiare (
                  AligerLusor* u,
    constans AligerLusorMores* mores);

/* machinam in solo ante personam ponere. FALSUM: persona non posita
 * aut iam vehitur aut solum ignotum */
b32
aliger_lusor_ponere (
    AligerLusor* u,
    MundusLusor* l);

/* machina adest et persona ascendere potest */
b32
aliger_lusor_prope (
    constans AligerLusor* u,
    constans MundusLusor* l);

/* machina ad personam venit et statim vehit: in solo stans, in aere
 * iam volans. FALSUM ut ascendere */
b32
aliger_lusor_evocare (
    AligerLusor* u,
    MundusLusor* l);

/* undecumque; vocans ipse 'prope' iudicat. FALSUM si persona ab alio
 * fertur aut non stat */
b32
aliger_lusor_ascendere (
    AligerLusor* u,
    MundusLusor* l);

vacuum
aliger_lusor_descendere (
    AligerLusor* u);

/* statim, sine signis: persona alio lata est, machina evanescit */
vacuum
aliger_lusor_purgare (
    AligerLusor* u,
    MundusLusor* l);

b32
aliger_lusor_vehitur (
    constans AligerLusor* u);

/* gradu quoque, etiam cum non vehitur. Redde: aliquid movetur */
b32
aliger_lusor_curare (
    AligerLusor* u,
    MundusLusor* l,
            f32  secundae);

/* quo multiplicanda sit distantia oculi nunc */
f32
aliger_lusor_recessus (
    constans AligerLusor* u);

#endif /* ALIGER_LUSOR_H */
