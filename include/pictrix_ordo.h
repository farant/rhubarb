/* pictrix_ordo.h - ordo transituum quadri (regula V consilii
 * project-specs/pictura-gpu-spec.md, gradus IV)
 *
 * Quadrum picturae series TRANSITUUM est. Transitus dicit quas metas
 * LEGIT et in quas SCRIBIT; ordo metas creat, ante transitum ponit,
 * transitum vocat, tempus eius metitur. Transitus alium transitum
 * non novit: per metas nominatas tantum colloquuntur. Ergo transitus
 * quivis:
 *   - EXSTINGUI potest (pictrix_ordo_transitum_ponere): pars eius
 *     picturae deest, cetera pinguntur;
 *   - MONSTRARI potest quod scripsit (pictrix_ordo_monstrare): meta
 *     nominata in fenestram venit pro pictura finali;
 *   - solus METITUR (pictrix_ordo_transitus_ms).
 *
 * NIHIL EX QUADRO PRIORE: meta quae hoc quadro nondum scripta est et
 * legitur, aut sine purgatione scribitur, ab ordine prius purgatur
 * (color ZEPHYRUS, profunditas vacua). Transitus exstinctus ergo
 * metam vacuam relinquit, numquam veterem.
 *
 * Metae omnes magnitudinem picturae habent (rectangulum quod
 * pictrix_ordo_currere accipit) et cum ea mutantur.
 *
 * Sine Direct3D: per pictrix.h tantum. Ubi pictrix corpus non habet,
 * creare NIHIL reddit.
 */
#ifndef PICTRIX_ORDO_H
#define PICTRIX_ORDO_H

#include "latina.h"
#include "piscina.h"
#include "pictrix.h"

/* <aedilis corpus="lib/pictrix_ordo.c"/> */

#define PICTRIX_ORDO_TRANSITUS_MAXIMI  XII
#define PICTRIX_ORDO_METAE_MAXIMAE     XII
#define PICTRIX_ORDO_LECTAE_MAXIMAE    III
#define PICTRIX_ORDO_TITULUS_MAXIMUS   XXXII

/* nomen metae quod FENESTRAM significat (rectangulum picturae in
 * ea); legi non potest, et ordo eam non purgat */
#define PICTRIX_ORDO_FENESTRA  "fenestra"

nomen structura PictrixOrdo PictrixOrdo;

/* quod transitus currens accipit */
nomen structura {
            Pictrix* pictrix;
                i32  latitudo;      /* picturae, pixela */
                i32  altitudo;
                i32  metae_latitudo;    /* metae scriptae: picturae,
                                         * aut mensura fixa */
                i32 metae_altitudo;
     PictrixTextura lectae[PICTRIX_ORDO_LECTAE_MAXIMAE];
                                    /* metae lectae, ordine
                                     * declarationis */
             vacuum* contextus;     /* ex descriptione */
    constans vacuum* quadrum;       /* ex pictrix_ordo_currere */
} PictrixTransitus;

/* Transitus pictiones suas per pictrix_pingere dat. Meta et visus
 * iam positi sunt; ea mutare non debet. */
nomen vacuum (*PictrixTransitusFunctio)(
    constans PictrixTransitus* transitus);

/* VERUM: transitus hoc quadro nihil pingeret. Tum omnino non currit:
 * meta nec ponitur nec servatur (in machinis quae per tegulas pingunt
 * transitus vacuus quoque metam totam legit et scribit). Quod eam
 * solam metam scribit et praeteritur, lectori ansam ZEPHYRAM dat. */
nomen b32 (*PictrixTransitusVacat)(
    constans vacuum* contextus);

nomen structura {
        constans character* titulus;
        constans character* legit[PICTRIX_ORDO_LECTAE_MAXIMAE];
                                        /* NIHIL: locus vacuus */
        constans character* color;      /* meta coloris scripta, aut
                                         * PICTRIX_ORDO_FENESTRA, aut
                                         * NIHIL */
        constans character* profunditas;  /* meta profunditatis
                                         * probata aut scripta, aut
                                         * NIHIL */
                        b32  colorem_purgat;
                        f32  purgatio[IV];
                        b32  profunditatem_purgat;
    PictrixTransitusFunctio  functio;
                     vacuum* contextus;
      PictrixTransitusVacat  vacat;     /* NIHIL: semper currit */
} PictrixTransitusDescriptio;

/* horologium_primum: transitus k locum horologii pictricis
 * horologium_primum + k tenet; locus post ultimum monstrationi.
 *
 * Reddit: NIHIL si pictrix NIHIL aut loci horologii non sufficiunt */
PictrixOrdo*
pictrix_ordo_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  horologium_primum);

/* Metas et apparatum monstrationis solvere */
vacuum
pictrix_ordo_destruere (
    PictrixOrdo* ordo);

/* Post pictrix_restituere: res ordinis denuo; metae cum quadro
 * proximo. Metae, transitus, scala, monstrata eadem manent.
 * FALSUM si machina negat */
b32
pictrix_ordo_restituere (
    PictrixOrdo* ordo);

/* forma: PictrixMetaForma. Reddit FALSUM si titulus iam est,
 * vacuus, nimis longus, "fenestra", aut tabula plena */
b32
pictrix_ordo_metam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma);

/* Meta MENSURAE FIXAE (tabula umbrarum): magnitudinem picturae non
 * sequitur. Transitus qui eam scribit visum totum eius habet. Meta
 * coloris et profunditatis transitus unius eiusdem mensurae esse
 * debent. Monstrata in rectangulum picturae extenditur.
 *
 * Reddit FALSUM ut pictrix_ordo_metam_declarare, aut si mensura
 * ZEPHYRA */
b32
pictrix_ordo_metam_fixam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma,
                   i32  latitudo,
                   i32  altitudo);

/* Mensuram metae iam declaratae mutare (metae omnes ante quadrum
 * proximum denuo creantur). Ambo ZEPHYRUM: magnitudinem picturae
 * sequitur. Metae quas transitus unus una scribit eiusdem mensurae
 * maneant: id vocans curat.
 *
 * Reddit: FALSUM si meta ignota aut alterum solum ZEPHYRUM */
b32
pictrix_ordo_metam_mensurare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo);

/* Meta FIXA quae a quadro in quadrum MANET: ordo eam nec purgat nec
 * cum pictura magnitudinem mutante denuo creat, et lector eam legit
 * etiam cum scriptor eius vacat. Vacua est donec primum scribitur.
 *
 * Reddit: FALSUM si meta ignota aut fixa non est */
b32
pictrix_ordo_metam_servare (
           PictrixOrdo* ordo,
    constans character* titulus);

/* VERUM: meta servata adhuc tenet quod in ea pictum est. FALSUM: nondum
 * picta, aut denuo creata: scriptor omnia iterum pingat */
b32
pictrix_ordo_meta_integra (
    constans PictrixOrdo* ordo,
      constans character* titulus);

/* SCALA picturae: metae quae picturam sequuntur latus eius per scalam
 * multiplicatum habent; transitus qui in fenestram scribit rectangulum
 * TOTUM pingit (picturam ergo amplificat). Extra (0, 1): I, ut
 * semper. */
vacuum
pictrix_ordo_scalam_ponere (
    PictrixOrdo* ordo,
            f32  scala);

/* latus metae pro latere picturae dato */
i32
pictrix_ordo_ad_scalam (
    constans PictrixOrdo* ordo,
                     i32  latus);

/* Transitum in fine ordinis addere (activum).
 *
 * Reddit: FALSUM si meta nominata non declarata est, formae non
 * congruit (color in profunditatem aut contra), transitus metam
 * legit quam ipse scribit, nihil scribit, titulus iam est, aut
 * tabula plena */
b32
pictrix_ordo_transitum_addere (
                            PictrixOrdo* ordo,
    constans PictrixTransitusDescriptio* descriptio);

/* Quadrum picturae currere, intra quadrum pictricis. Rectangulum
 * (pixela fenestrae) est ubi transitus fenestrae pingunt et
 * magnitudo metarum.
 *
 * Reddit: FALSUM si rectangulum vacuum aut metae creari non possunt
 * (tunc nihil pingitur) */
b32
pictrix_ordo_currere (
         PictrixOrdo* ordo,
                 i32  x,
                 i32  y,
                 i32  latitudo,
                 i32  altitudo,
     constans vacuum* quadrum);

/* Reddit FALSUM si transitus ignotus */
b32
pictrix_ordo_transitum_ponere (
           PictrixOrdo* ordo,
    constans character* titulus,
                   b32  activus);

b32
pictrix_ordo_transitus_activus (
     constans PictrixOrdo* ordo,
       constans character* titulus);

/* Metam pro pictura finali monstrare; titulus NIHIL: pictura
 * finalis iterum. Dum monstratur, transitus qui in fenestram
 * scribunt non currunt. Color RGBA16F in colores schirmi versus,
 * profunditas ut cinereum (propius = clarius).
 *
 * Reddit: FALSUM si meta ignota (nihil mutatur) */
b32
pictrix_ordo_monstrare (
           PictrixOrdo* ordo,
    constans character* titulus);

/* Titulus metae monstratae, NIHIL si pictura finalis */
constans character*
pictrix_ordo_monstrata (
    constans PictrixOrdo* ordo);

i32
pictrix_ordo_transitus (
    constans PictrixOrdo* ordo);

/* NIHIL si index extra */
constans character*
pictrix_ordo_transitus_titulus (
    constans PictrixOrdo* ordo,
                     i32  index);

/* Tempus machinae transitus (millisecundae, aliquot quadra post);
 * negativum si nondum, exstinctus aut index extra */
f64
pictrix_ordo_transitus_ms (
    constans PictrixOrdo* ordo,
                     i32  index);

i32
pictrix_ordo_metae (
    constans PictrixOrdo* ordo);

constans character*
pictrix_ordo_metae_titulus (
    constans PictrixOrdo* ordo,
                     i32  index);

/* Ansa currens metae (post pictrix_ordo_currere; cum magnitudine
 * mutatur); ZEPHYRA si ignota aut nondum creata */
PictrixTextura
pictrix_ordo_meta (
    constans PictrixOrdo* ordo,
      constans character* titulus);

/* Quoties transitus currerunt ex creatione (probationes) */
i32
pictrix_ordo_cursus (
    constans PictrixOrdo* ordo);

#endif /* PICTRIX_ORDO_H */
