/* ambulator_nexus_pictura.h - PICTOR ET PICTURA: optiones initii
 *
 * (project-specs/ambulator-divisio.md: pars haec ludi ambulatoris;
 * functiones eius ex tools/ambulator.c huc migrant)
 *
 * -machina       pictor machinae graphicae cum luce ab initio (vide
 *                infra). ORDINARIUS ubi homo ludit, cum -liber;
 *                cursibus occultis, passu fixo et -imago petendus
 * -machina-plana pictor machinae sine luce (pictura programmatis)
 * -sine-machina  machina graphica non creatur: via vetus tota
 *                (tabula tremore puncti)
 * -charta N      charta graphica N-ta systematis (Direct3D, a I)
 * -umbratores V  directorium ubi umbratores versi inter cursus manent
 *                (ordinarie build/umbratores; "-": semper vertuntur).
 *                Deleri semper potest; pictura eadem est
 * -qualitas S    pictura simplicior (include/pictura_qualitas.h), ut
 *                "scala=0.5,umbrae=1024,simplex"; mundus idem manet
 * -tuber S       PICTURA SIMPLEX ("potato"): S est series quadrorum
 *                ("0", "100,200") in quibus vertitur, ut clavis F3.
 *                Sine optione valet quod homo elegit: clavis F3
 *                ubique, aut in indice personarum Tab (View).
 *                In tabula communi "pictura.tuber" est et servatur.
 *                -qualitas eam vincit
 * -lumen N       LUX CONCLAVIUM ET HYPOGEORUM (conclave_lumen.h,
 *                harena_lumen.h): 0 vetus; 1 .. 5
 *                umbrae lucernarum et lux reflexa, ab obscura et calida
 *                ad claram. Hunc cursum solum tenet. Sine optione valet
 *                quod homo elegit: clavis F7 (vetus aut nova) et F8
 *                (gradus claritatis), "pictura.lumen" et
 *                "pictura.claritas" tabulae communis; ordinarie nova,
 *                gradus II. Pictura simplex (tuber) in hypogeis
 *                veterem servat. F9 in hypogeis: "pictura.acumen"
 * -acies N       ACIES VISUS (pictor lucis): 0 nulla; I res procul
 *                hebetantur; II fascia media picturae sola acuta
 *                ("tilt-shift"); III (ordinarium) acies tenuis
 *                circa personam, ante et post eam hebes, ex
 *                profunditate vera (mundus ut exemplar parvum).
 *                In modis I et III, dum tormentum dirigitur, fascia.
 *                Clavis f modos in orbem commutat.
 * -acies-vis N   VIS ACIEI in centesimis (0 .. 150): C exemplar
 *                parvum; minor plus acutum relinquit; 0 nulla. Claves
 *                - et = eam per XXV mutant et in tabula communi
 *                ("acies.vis") servant, unde sine optione legitur.
 *                Cum -passus ordinarie C (imagines comparandae)
 */
#ifndef AMBULATOR_NEXUS_PICTURA_H
#define AMBULATOR_NEXUS_PICTURA_H

/* <aedilis corpus="lib/ambulator_nexus_pictura.c"/> */

#include "latina.h"
#include "statua_pictrix.h"
#include "optiones_ludi.h"

structura Cursus;

nomen structura {
    b32 machina;
    b32 machina_plana;
    b32 sine_machina;
    s64 charta;
    constans character* umbratores;
    constans character* qualitas;  /* pictura_qualitas.h */
    constans character* tuber;
    s64 lumen;  /* -I: ex tabula */
    s64 umbrae;
    s64 acies;  /* ACIES_* */
    s64 acies_vis;  /* centesimae; -I e tabula communi */
                   b32  media_levis;  /* media telephoni */
                   b32  antrum_plenum;  /* antra plena, telephonum */
} OptionesPicturae;

/* pars optionum; @o nullatur, et quod homo tacet ponitur */
OptionesPars
ambulator_nexus_pictura_optiones (
    OptionesPicturae* o);

/* verba quae tabula iudicare non potest. FALSUM: causa nominata */
b32
ambulator_nexus_pictura_perficere (
    OptionesPicturae* o,
       OptionesCausa* causa);

/* qualitas quae nunc valet, extra lumen hypogei */
StatuaPictrixQualitas
ambulator_nexus_pictura_qualitas (
    constans structura Cursus* cursus);

/* lux conclavium: via (CONCLAVE_LUMEN_*) et claritas quae nunc
 * valent */
s32
ambulator_nexus_pictura_lumen_electum (
    structura Cursus* cursus,
       f32* claritas);

#endif /* AMBULATOR_NEXUS_PICTURA_H */
