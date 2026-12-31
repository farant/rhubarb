/* sonus_phrasis_liber.h - VOCES TEXTU SCRIPTAE: liber STML in phrases
 * soni (sonus_phrasis.h)
 *
 * Vox nova plagulam mutat, non codicem. Exemplar:
 * musica/voces_avium.stml
 *
 *   <voces>
 *     <vox titulus="cuculus" semen="7" amplitudo="1">
 *       <iteratio numerus="3" vis_ratio="0.9">
 *         <numerus titulus="f" est="600..660"/>
 *         <syllaba mora="0.12" altitudo="f*1.05 f" vis="0.7"/>
 *         <silentium mora="0.05..0.09"/>
 *       </iteratio>
 *     </vox>
 *   </voces>
 *
 * VALOR in attributis: numerus (0.12), titulus numeri supra dati (f),
 * titulus per numerum (f*1.05), aut duo horum cum '..': sors inter ea.
 * Eadem varietas semper eadem trahit, ordine scripto; intra <syllaba>
 * ordine tabulae infra, quocumque ordine attributa stent.
 *
 * <numerus titulus est>          numerum nominat (iterum licet)
 * <syllaba mora altitudo vis tremor tremoris raucitas
 *   raucitas_mutatio raucitatis spiritus spiritus_mutatio
 *   spiritus_frequentia spiritus_acumen impetus cadens harmonicae
 *   simul>
 *     altitudo: I ad VIII valores Hz, quisque cum '@' loco (0 .. 1) si
 *     placet: "900 1300@0.2 800". harmonicae: "1 0.3 0.12".
 *     simul="verum": cum syllaba priore incipit (vox altera)
 * <ictus modi vis altitudo_ratio spiritus spiritus_frequentia
 *   spiritus_acumen impetus simul>
 *     modi: "900:1:0.05 2300:0.4:0.02" (Hz : vis : mora)
 * <silentium mora>               a fine syllabae prioris
 * <silentium passus>             ab initio syllabae prioris
 * <iteratio numerus mora_ratio vis_ratio altitudo_ratio>
 *     rationes per vices crescunt: ictus citiores, voces cadentes
 *
 * QUANDO: quodque elementum intra iterationem ordo="2/3" (vice cuius
 * residuum 2 est), nisi="2/3" (aliis), vice="0/2" (ordo cum varietate
 * additus: varietates alterne incipiunt) ferre potest.
 *
 * LECTOR RECUSAT librum totum, cum linea et causa: elementum,
 * attributum, numerum aut titulum ignotum.
 */
#ifndef SONUS_PHRASIS_LIBER_H
#define SONUS_PHRASIS_LIBER_H

/* <aedilis corpus="lib/sonus_phrasis_liber.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "internamentum.h"
#include "sonus_phrasis.h"

nomen structura SonusPhrasisLiber SonusPhrasisLiber;

nomen structura {
           i32 linea;
     character causa[CXXVIII];
} SonusPhrasisVitium;

/* NIHIL si liber vitium habet; @vitium (NIHIL licet) id nominat.
 * Liber in @piscina vivit */
SonusPhrasisLiber*
sonus_phrasis_librum_legere (
                chorda  textus,
               Piscina* piscina,
   InternamentumChorda* intern,
    SonusPhrasisVitium* vitium);

i32
sonus_phrasis_libri_numerus (
    constans SonusPhrasisLiber* liber);

constans character*
sonus_phrasis_libri_titulus (
    constans SonusPhrasisLiber* liber,
                           i32  index);

/* index vocis in *index; FALSUM si titulus abest */
b32
sonus_phrasis_libri_invenire (
    constans SonusPhrasisLiber* liber,
            constans character* titulus,
                           i32* index);

/* quam fortiter vox inter alias sonet (amplitudo, ordinarie I) */
f32
sonus_phrasis_libri_amplitudo (
    constans SonusPhrasisLiber* liber,
                           i32  index);

/* phrasim vocis @index scribere. FALSUM si index abest aut phrasis
 * plus syllabarum poscit quam capit */
b32
sonus_phrasis_libri_phrasis (
    constans SonusPhrasisLiber* liber,
                           i32  index,
                           i32  varietas,
                  SonusPhrasis* phrasis);

#endif /* SONUS_PHRASIS_LIBER_H */
