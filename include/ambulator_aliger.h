/* <aedilis corpus="lib/ambulator_aliger.c"/> */
/* ambulator_aliger.h - MACHINA VOLANS in mundo ambulatoris: persona
 * ducta ubique sub caelo volat (aliger_lusor.h, aliger_statua.h,
 * sessor_positura.h)
 *
 * Hic solum quod terram generatam, statuam machinae et sonos scit.
 *
 * USUS:
 *   ambulator_aligerum_initiare(&a, piscina, &regio, statua, tituli);
 *   ambulator_aligerum_sonare(&a, &ambiens);      (sine: silentium)
 *   bullae: ambulator_aligerum_vocare(&a, &lusor);
 *           ambulator_aligerum_agere(&a, &lusor);
 *   gradu quoque ante mundum:
 *     ambulator_aligerum_personae(&a, persona, tituli, generatio);
 *     ambulator_aligerum_curare(&a, &lusor, &mores, dt);
 *   quadro quoque: ambulator_aligerum_locare(&a, index);
 *                  ambulator_aligeri_personam(&a, facies, &locata);
 */

#ifndef AMBULATOR_ALIGER_H
#define AMBULATOR_ALIGER_H

#include "latina.h"
#include "aliger_lusor.h"
#include "aliger_statua.h"
#include "arborum_comae.h"
#include "delineare_mandata.h"
#include "piscina.h"
#include "sessor_positura.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "statua_locatae.h"
#include "terrenum.h"

nomen enumeratio {
    AMBULATOR_ALIGERI_ALA = ZEPHYRUM,
    AMBULATOR_ALIGERI_SURGIT,
    AMBULATOR_ALIGERI_TANGIT,
    AMBULATOR_ALIGERI_PULSUS,
    AMBULATOR_ALIGERI_AURA,
    AMBULATOR_ALIGERI_FRONDES,
    AMBULATOR_ALIGERI_SONI
} AmbulatorAligeriSonus;

nomen structura {
              AligerLusor  lusor;
             AligerStatua* statua;       /* NIHIL: machina non pingitur
                                          * et non vocatur */
           SessorPositura* positura;     /* NIHIL: habitus nullus */
          constans Statua* persona;
                      i32  generatio;
   constans TerrenumRegio* regio;
             SonusAmbiens* ambiens;      /* NIHIL: silentium */
              SonusBrevis  soni[AMBULATOR_ALIGERI_SONI];
                      f32  aurae_mora;
                      f32  negata;       /* s: quamdiu signum negatae
                                          * vocationis manet */
             ArborumComae comae;
                      f32 sub_mora;     /* s ad inspectionem soli sub
                                          * machina */
                      f32 sub_x;
                      f32 sub_z;
                      b32 sub_valet;
} AmbulatorAliger;

/* @regio non movenda. FALSUM si statua machinae deest: tunc machina
 * vocari non potest, ludus sine ea pergit */
b32
ambulator_aligerum_initiare (
           AmbulatorAliger* a,
                   Piscina* piscina,
    constans TerrenumRegio* regio,
           constans Statua* statua,
           constans chorda* tituli);

vacuum
ambulator_aligerum_sonare (
    AmbulatorAliger* a,
       SonusAmbiens* ambiens);

/* machina statim sub persona est et vehit (-aliger 1) */
vacuum
ambulator_aligerum_evocare (
    AmbulatorAliger* a,
        MundusLusor* lusor);

/* machina a tergo ad personam venit. FALSUM: venire non potest */
b32
ambulator_aligerum_vocare (
    AmbulatorAliger* a,
        MundusLusor* lusor);

/* bulla agendi: prope stans ascendit, vehens in solo descendit.
 * VERUM: bulla consumpta */
b32
ambulator_aligerum_agere (
    AmbulatorAliger* a,
        MundusLusor* lusor);

/* persona nunc ascendere potest */
b32
ambulator_aliger_propinquus (
    constans AmbulatorAliger* a,
        constans MundusLusor* lusor);

vacuum
ambulator_aligerum_personae (
    AmbulatorAliger* a,
    constans Statua* persona,
    constans chorda* tituli,
                i32  generatio);

/* persona a machina fertur */
b32
ambulator_aliger_tenet (
    constans AmbulatorAliger* a);

/* solum sub machina ubi persona tuto stet: siccum et fere planum,
 * ultimum quod transvolavit. Qui in aere ludum relinquit ibi incipit.
 * FALSUM: nemo vehitur aut nullum tale adhuc (locus prior maneat) */
b32
ambulator_aliger_solum_tutum (
    constans AmbulatorAliger* a,
                         f32* x,
                         f32* z);

/* persona alio lata est: qui volat machinam amittit; stans in mundo
 * manet */
vacuum
ambulator_aligerum_purgare (
    AmbulatorAliger* a,
        MundusLusor* lusor);

/* ANTE mundus_lusor_gradi. Redde: quadrum denuo pingendum */
b32
ambulator_aligerum_curare (
              AmbulatorAliger* a,
                  MundusLusor* lusor,
    constans AligerLusorMores* mores,
                          f32  secundae);

/* machinam in indicem addere */
/* arbores pictae huius quadri: dum quis vehitur, proximae servantur ut
 * in comas incidat */
vacuum
ambulator_aligerum_arbores (
          AmbulatorAliger* a,
    constans StatuaLocata* arbores,
                      i32  numerus);

/* "[A] Ride" ubi persona ascendere potest (@bulla NIHIL: tacet, quia
 * digitus bullam suam iam videt); "No room here" paulisper ubi
 * machina vocata locum non invenit */
vacuum
ambulator_aligerum_signum_pingere (
    constans AmbulatorAliger* a,
        constans MundusLusor* lusor,
                     Mandata* md,
                         s32  x,
                         s32  y,
                         s32  latitudo,
                         s32  altitudo,
          constans character* bulla);

vacuum
ambulator_aligerum_locare (
    AmbulatorAliger* a,
      StatuaLocatae* index);

/* POST locare: persona vehens in sella ponitur; aliter nihil mutatur */
vacuum
ambulator_aligeri_personam (
    constans AmbulatorAliger* a,
                         f32  facies,
                StatuaLocata* locata);

#endif /* AMBULATOR_ALIGER_H */
