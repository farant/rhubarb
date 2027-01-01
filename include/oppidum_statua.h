/* oppidum_statua.h - statuae oppidi (oppidum.h): formae cum
 * materiis suis (oppidum_materia.h)
 *
 * Oppidum in PARTES dividitur (series domorum, dimidia sinistra et
 * dextra, et quae extra series sunt), ut pictor non visas omittat.
 * Quaeque pars statuas duas habet: PICTURAM, et GRESSUM simpliciorem
 * sine rebus sub quibus ambulatur (fornices portarum, arcus, subgrundae).
 *
 * Axes statuarum: x et z ut in consilio, y altitudo consilii; unitates
 * mundi (OPPIDUM_UNITAS partes = I). Vocans totum transfert.
 */
#ifndef OPPIDUM_STATUA_H
#define OPPIDUM_STATUA_H

/* <aedilis corpus="lib/oppidum_statua.c"/> */

#include "latina.h"
#include "oppidum.h"
#include "oppidum_materia.h"
#include "oppidum_ripa.h"
#include "oppidum_substructio.h"
#include "piscina.h"
#include "statua.h"

#define OPPIDUM_PARTES_MAXIMAE  XVIII

/* materia haec picturae oppidi TEGULAE tecti est? */
b32
oppidum_materia_tegularum (
    s32 materia);

nomen structura {
    Statua* pictura;
    Statua* gressus;    /* aut NIHIL */
       i32  triangula;  /* picturae */
       i32  arcus_simplices;   /* arcus quos muri.h recusavit: forma
                            * plana pinguntur */
} OppidumPars;

/*
 * oppidum_statuas_struere
 *
 * @gradus: quae ad hunc gradum aedificata sunt (OPPIDUM_GRADUS_*);
 *          OPPIDUM_GRADUUM: omnia
 * @materia: texturae (vivant dum statuae vivunt), aut NIHIL: colores
 *          plani
 * @rupes: superficies petrae loci, quam pes domuum in ora rupis
 *         induit, aut NIHIL
 * @partes: exitus; OPPIDUM_PARTES_MAXIMAE capiat
 *
 * Redde: numerus partium (ZEPHYRUM si argumentum NIHIL aut memoria
 *        deficit)
 */
i32
oppidum_statuas_struere (
                    Piscina* piscina,
           constans Oppidum* o,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes,
                        i32  gradus,
                OppidumPars* partes);

/* materia coloris k in quaque pictura: OPPIDUM_STATUA_FONTES + k */
#define OPPIDUM_STATUA_FONTES  IX

/* titulus Anglicus coloris (relationes instrumentorum); "ground" extra
 * fines */
constans character*
oppidum_statua_coloris_titulus (
    s32 color);

/* solum incisum iuxta opera, cella I unitatis, ut statua: probationibus
 * et instrumento (statua_concursus.h) */
Statua*
oppidum_solum_statua (
             Piscina* piscina,
    constans Oppidum* o);

/*
 * oppidum_rupis_statuas_struere - murus sustinens et scalae ad ripam,
 * statua una in axibus oppidi, texturis moenium et scalarum. Extra
 * numerum OPPIDUM_PARTES_MAXIMAE
 *
 * Redde: FALSUM si argumentum NIHIL, nec murus nec scalae sunt, aut
 *        memoria deficit
 */
b32
oppidum_rupis_statuas_struere (
                      Piscina* piscina,
             constans Oppidum* o,
  constans OppidumSubstructio* murus,
         constans OppidumRipa* ripa,
      constans OppidumMateria* materia,
       constans TexturaGenita* rupes,
                  OppidumPars* pars);

/*
 * oppidum_lapides_struere - parietes domus nudae e LAPIDIBUS VERIS
 * (oppidum_muri.h), crusta paulo ante parietes planos, qui manent: prope
 * additur, nihil demit. Scandens et ambulans planos legunt
 *
 * Redde: NIHIL si domus lapides non habet (tectorium, domus in rupe,
 *        turris, sacellum), index extra fines aut memoria deficit
 */
Statua*
oppidum_lapides_struere (
                    Piscina* piscina,
           constans Oppidum* o,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes,
                        s32  index);

/* color medius fontis texturae @fons (ordo materiarum primarum), quo
 * oppidum longinquum tingitur, partes ex I. FALSUM extra fines */
b32
oppidum_statua_fons_medius (
    s32  fons,
    f32* color);

/*
 * oppidum_longinquam_struere - oppidum e LONGINQUO: corpora domuum,
 * tecta, moenia et murus sustinens in statua una, coloribus mediis
 * texturarum, sine texturis. Pingitur dum partes verae absunt; non
 * calcatur
 *
 * @murus: aut NIHIL
 *
 * Redde: NIHIL si argumentum NIHIL aut memoria deficit
 */
Statua*
oppidum_longinquam_struere (
                      Piscina* piscina,
             constans Oppidum* o,
  constans OppidumSubstructio* murus);

#endif /* OPPIDUM_STATUA_H */
