/* scriptum_ludi.h - SCRIPTA LUDI: plagula C89 dum luditur interpretata
 *
 * Officina (interpres domus) plagulam unam currit. Scriptum ludum per
 * functionem unam attingit, 'porta' (scripta/porta_ludi.h); ludus
 * functiones titulo praebet. Plagula mutata sine nova aedificatione et
 * sine exitu ludi iterum legitur.
 *
 * QUATTUOR LEGES:
 * - Status in MEMORIA hac manet (clavis -> numerus, pro subiecto
 *   quoque), ergo scriptum mutatum nihil obliviscitur.
 * - Monstrator pravus scriptum sistit, non ludum.
 * - Vocatio quaeque MODUM habet, instructionibus numeratum, non
 *   tempore: ansa infinita sistitur, et cursus iteratus idem manet.
 * - Scriptum quod non legitur aut quo functio principalis caret VETUS
 *   non tollit: ludus cum priore pergit, causa nominatur.
 *
 * Scriptum quod sistitur tacet donec plagula mutatur (scriptum_vocare
 * FALSUM reddit): vocans tunc agit ut sine scripto.
 *
 * Mundus officinae unus per processum est, ergo Scriptum UNUM.
 *
 * USUS:
 *   s = scriptum_creare(piscina, "gradus");
 *   scriptum_functionem_addere(s, "mola.vertere", _vertere, &ludus);
 *   scriptum_onerare(s, "scripta/mola_insidians.c");
 *   quoque gradu:  si (!scriptum_vocare(s, index)) { ... ordinarium }
 *   interdum:      scriptum_renovare(s);
 *   scriptum_destruere(s);
 */
#ifndef SCRIPTUM_LUDI_H
#define SCRIPTUM_LUDI_H

#include "latina.h"
#include "piscina.h"

#define SCRIPTUM_FUNCTIONES   XXXII
#define SCRIPTUM_MEMORIAE     CCLVI
#define SCRIPTUM_CLAVIS       XXXII    /* octeti, NUL incluso */
#define SCRIPTUM_MODUS        20000    /* instructiones per vocationem */
#define SCRIPTUM_CAUSA        CCLVI

nomen enumeratio {
    SCRIPTUM_NIHIL = ZEPHYRUM,
    SCRIPTUM_NUMERUS,
    SCRIPTUM_LITTERAE
} ScriptumGenus;

/* forma eadem ac 'Valor' in scripta/porta_ludi.h */
nomen structura {
               integer  genus;
                   f64  numerus;
    constans character* litterae;
} ScriptumValor;

/* FALSUM: scriptum sistitur (argumentum pravum) */
nomen b32 (*ScriptumFunctio)(
                    vacuum* contextus,
    constans ScriptumValor* argumenta,
                       i32  numerus,
             ScriptumValor* exitus);

nomen enumeratio {
    SCRIPTUM_IDEM = ZEPHYRUM,
    SCRIPTUM_NOVUM,
    SCRIPTUM_RECUSATUM          /* vide scriptum_causa */
} ScriptumEventus;

nomen structura Scriptum Scriptum;

/* @introitus: functio scripti quam scriptum_vocare currit
 * ('void f (void)'); litterae vivere debent */
Scriptum*
scriptum_creare (
               Piscina* piscina,
    constans character* introitus);

vacuum
scriptum_destruere (
    Scriptum* s);

/* titulus vivere debet; FALSUM: plena aut iam adest */
b32
scriptum_functionem_addere (
              Scriptum* s,
    constans character* titulus,
       ScriptumFunctio  functio,
                vacuum* contextus);

/* porta_ludi.h iuxta plagulam quaeritur. FALSUM: scriptum prius (si
 * quod erat) manet, causa in scriptum_causa. Via commemoratur etiam
 * cum recusatur: scriptum_renovare plagulam emendatam sumet */
b32
scriptum_onerare (
              Scriptum* s,
    constans character* via);

/* plagulae iterum leguntur, et si mutatae sunt onerantur */
ScriptumEventus
scriptum_renovare (
    Scriptum* s);

/* introitum currit; memoria @subiecti sola patet. FALSUM: scriptum
 * deest aut sistitur */
b32
scriptum_vocare (
    Scriptum* s,
         i32  subiectum);

/* memoria omnis subiecti omnis zephyrum fit (locus novus) */
vacuum
scriptum_memoriam_vacare (
    Scriptum* s);

/* cur recusatum aut sistitur, cum plagula et linea ubi notae sunt;
 * "" si nihil */
constans character*
scriptum_causa (
    constans Scriptum* s);

/* instructiones vocationis ultimae */
i64
scriptum_instructiones (
    constans Scriptum* s);

#endif /* SCRIPTUM_LUDI_H */
