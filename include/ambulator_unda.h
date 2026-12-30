/* <aedilis corpus="lib/ambulator_unda.c"/> */
/* ambulator_unda.h - UNDA TERRAE in mundo ambulatoris: persona ducta in
 * terra infinita vehitur (unda_lusor.h, unda_pictura.h)
 *
 * Hic solum quod terram generatam, pulverem, sonos et limaces scit.
 * Limaces ante undam iactae sunt; ubi unda finitur crista eas quae
 * prope sunt in aerem tollit. Gigas non movetur.
 *
 * USUS:
 *   ambulator_undam_initiare(&a, piscina, &regio);
 *   ambulator_undam_sonare(&a, &ambiens);         (sine: silentium)
 *   bulla: ambulator_undam_premere(&a, &lusor);
 *   gradu quoque ante mundum:
 *     ambulator_undam_curare(&a, &lusor, &q);
 *     ambulator_undam_personae(&a, persona, tituli, generatio);
 *   quadro quoque: ambulator_undam_locare(&a, index);
 *                  unda_posituram_locare(a.positura, &a.lusor, &l);
 */

#ifndef AMBULATOR_UNDA_H
#define AMBULATOR_UNDA_H

#include "latina.h"
#include "ambulator_pugna.h"
#include "piscina.h"
#include "pulvis.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "terrenum.h"
#include "unda_lusor.h"
#include "unda_pictura.h"
#include "unda_positura.h"
#include "unda_scintillae.h"

nomen enumeratio {
    AMBULATOR_UNDAE_SURGIT = ZEPHYRUM,
    AMBULATOR_UNDAE_FREMIT,
    AMBULATOR_UNDAE_DESCENDIT,
    AMBULATOR_UNDAE_FINITUR,
    AMBULATOR_UNDAE_ERUMPIT,
    AMBULATOR_UNDAE_SONI
} AmbulatorUndaeSonus;

nomen structura {
                  UndaLusor  lusor;
                UndaPictura* pictura;     /* NIHIL: nihil pingitur */
             UndaScintillae* scintillae;  /* NIHIL: onus non videtur */
               UndaPositura* positura;    /* NIHIL: habitus nullus */
            constans Statua* persona;     /* cuius ossa nota sunt */
                        i32  generatio;
     constans TerrenumRegio* regio;
               SonusAmbiens* ambiens;     /* NIHIL: silentium */
                SonusBrevis  soni[AMBULATOR_UNDAE_SONI];
                        f32  fremitus_mora;
                  UndaSolum  solum;        /* genus sub unda */
                        b32  exitus_tacet; /* bulla exitus tenetur */
} AmbulatorUnda;

/* quae vocans quoque gradu dat */
nomen structura {
    constans UndaLusorMores* mores;
        constans PugnaMores* pugnae_mores;
             AmbulatorPugna* pugna;       /* NIHIL: sine limacibus */
                        b32  nivalis;
                        f32  secundae;
} AmbulatorUndaeQuadrum;

/* @regio non movenda: unda in eam spectat. FALSUM si pictura memoriam
 * non habet; unda tamen vehit */
b32
ambulator_undam_initiare (
             AmbulatorUnda* a,
                   Piscina* piscina,
    constans TerrenumRegio* regio);

vacuum
ambulator_undam_sonare (
    AmbulatorUnda* a,
     SonusAmbiens* ambiens);

/* bulla: undam incipere aut finire; dum oneratur: desilire */
vacuum
ambulator_undam_premere (
    AmbulatorUnda* a,
      MundusLusor* lusor);

/*
 * ambulator_undam_exitum_capere - bulla quae undam finit
 *
 * @tenta: nunc premitur; @nova: modo depressa est. Dum unda tenet,
 * bulla eius est, et tacet donec solvatur: actio ordinaria (ictus)
 * neque nunc neque post finem undae sequitur.
 *
 * Redde: VERUM si bulla capta est (vocans eam aliis non tradit)
 */
b32
ambulator_undam_exitum_capere (
    AmbulatorUnda* a,
              b32  tenta,
              b32  nova);

/* tabella notitiam cepit: bulla ibi @tenta undam clausa tabella non
 * finit */
vacuum
ambulator_undam_exitum_tacere (
    AmbulatorUnda* a,
              b32  tenta);

/* persona ducta: ossa eius semel leguntur.  mutatur quotiens
 * statuae denuo leguntur (m->generatio_statuarum) */
vacuum
ambulator_undam_personae (
      AmbulatorUnda* a,
    constans Statua* persona,
    constans chorda* tituli,
                i32  generatio);

/* persona ab unda tenetur (vehitur aut ab ea desilit) */
b32
ambulator_unda_tenet (
    constans AmbulatorUnda* a);

/* ANTE mundus_lusor_gradi. Redde: quadrum denuo pingendum */
b32
ambulator_undam_curare (
                      AmbulatorUnda* a,
                        MundusLusor* lusor,
     constans AmbulatorUndaeQuadrum* q);

/* glebae, saxum, scintillae oneris. Redde: numerus scriptarum */
i32
ambulator_undam_locare (
    constans AmbulatorUnda* a,
             StatuaLocatae* index);

/* pulvis undae pro pulvere gressus; non vehitur: nihil mutatur */
vacuum
ambulator_undae_pulvis (
    constans AmbulatorUnda* a,
              PulvisCorpus* corpus,
                       s32* genus);

#endif /* AMBULATOR_UNDA_H */
