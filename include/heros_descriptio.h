/* heros_descriptio.h - ANIMAL ex plagula una: heroes/<titulus>.stml
 *
 * Plagula corpus (proportiones), partes, colores dicit; figura inde
 * fit, omnes cycli motus cum ea.
 *
 *   <figura titulus="salamander" ex="raccoon">
 *     <corpus crura="0.7" caput="1.2" cauda="1.8"/>
 *     <pars genus="cunicula.vestis"/>
 *     <sine pars="pilleus"/>
 *     <tinctura ex="#9a928a" ad="#26242a"/>
 *     <pictura titulus="cutis" modus="maculae" color="#222"/>
 *     <forma pars="cauda">
 *       <tubus articulus="cauda" pictura="cutis"
 *              via="0 1.6 -0.3 0.2, 0 1.1 -0.6 0.15"/>
 *     </forma>
 *   </figura>
 *
 * ex        alia figura a qua incipitur (titulus plagulae eius);
 *           quod hic scribitur eam vincit, cetera manent
 * corpus    heros_corpus.h: statura crura bracchia truncus umeri coxae
 *           ambitus membra caput manus pedes cauda caudae_ambitus;
 *           1 = corpus commune
 * pars      pars parata (heros_partes.h), "vulpes.cauda"; partem
 *           eiusdem loci ("cauda") expellit
 *           vestis aliena corpori aptatur (heros_vestiarium.h), pilleus
 *           et perspicilla oculis; "manicae" alienae bracchia in
 *           "manus" vertunt; "fungus.tunica" locum vestis tenet
 * sine      locus vacuus relinquitur
 * tinctura  color @ex (et propinqui, umbris servatis) in @ad vertitur;
 *           intra <pars> huius partis, aliter omnium paratarum
 * pictura   color formarum hic scriptarum. modus: simplex, granum,
 *           pili, lana, tessellata, striata, maculae; color, alter,
 *           magnitudo (texella), pars (0 .. 1: quot maculae), semen
 * forma     pars hic scripta, loco @pars:
 *   globus    locus="x y z" radii="rx ry rz"
 *   tubus     via="x y z r, x y z r, ..."
 *   anuli     lineae="y rx rz z, ..." x="0": anuli horizontales
 *   capsa     locus="x y z" dimidia="x y z"
 *   pannus    lineae="y rx rz z ab ad, ..." crassitudo; intus (pictura)
 *   omnes: articulus (heros_articuli_titulus), pictura, latera;
 *   par="verum": et imago dextra (articulus "..._sin" in "..._dex")
 *
 * mores     ingenium (heros_mores.h): saltus pondus furtum (0 .. 1)
 *           agitatio (1) inclinatio cauda cuspis vibratio (gradus)
 * gestus    partes quaedam cycli unius novae: titulus="idle", intus
 *           <nota tempus="0.5" pars="caput" v="-10 20 0 0"/>; partes
 *           tacitae ut in cyclo communi
 *
 * otium     quid diu stans agat (otium_lusoris.h), plura licent:
 *           <otium genus="vulpes.prospicit"/> (heros_otia.h) aut
 *           titulus="..." duratio="1.5 .. 12" cum notis ut in gestu;
 *           a quiete ad notam primam, ab ultima ad quietem ipsum it
 *
 * Omnia in corpore COMMUNI scribuntur: proportiones ea postea trahunt.
 * Plagula mala recusatur, causa Anglice et linea.
 */
#ifndef HEROS_DESCRIPTIO_H
#define HEROS_DESCRIPTIO_H

/* <aedilis corpus="lib/heros_descriptio.c"/> */

#include "latina.h"
#include "chorda.h"
#include "heros_corpus.h"
#include "heros_mores.h"
#include "piscina.h"
#include "statua.h"

/* textus figurae @titulus; mensura 0: nulla */
nomen chorda (*HerosFons)(
      vacuum* ctx,
      chorda  titulus,
     Piscina* piscina);

nomen structura {
         Statua* statua;          /* cum cyclis; NIHIL: recusata */
    HerosCorpus  corpus;
            f32  latus_vestis;
    constans HerosGestus* gestus;     /* proprii, etiam ex @ex */
                    i32  gestuum;
     constans HerosOtium* otia;       /* ordine cyclorum in statua */
                    i32  otiorum;
         chorda  causa;           /* Anglice, si recusata */
            i32  linea;
} HerosFigura;

/* @fons: unde figurae "ex" legantur; NIHIL: "ex" recusatur */
HerosFigura
heros_descriptionem_legere (
       chorda  textus,
    HerosFons  fons,
       vacuum* ctx,
      Piscina* piscina);

/* fons e directorio: @ctx "heroes" -> heroes/<titulus>.stml */
chorda
heros_fons_directorii (
      vacuum* ctx,
      chorda  titulus,
     Piscina* piscina);

#endif /* HEROS_DESCRIPTIO_H */
