/* ambulator_nexus_scidulae.h - SCIDULAE VERBORUM IN LUDO
 *
 * (project-specs/ambulator-divisio.md: pars ludi ambulatoris)
 *
 * Hostis victus raro, dux saepe scidulam relinquit (scidulae_praeda.h).
 * Capta verbum lusori dat in INDICE EODEM ac cetera quae didicit
 * (eruditio.h: possessiones): vicani ergo sub eo verbo sensum statim
 * ostendunt. Nihil novi servatur.
 *
 * Solum scidulae quarum pictura adest cadunt, et quaeque semel.
 * LIBRI (scidularium_visus.h): clavis I aut rota iussorum eos
 * aperit; dum patent mundus stat.
 */
#ifndef AMBULATOR_NEXUS_SCIDULAE_H
#define AMBULATOR_NEXUS_SCIDULAE_H

/* <aedilis corpus="lib/ambulator_nexus_scidulae.c"/> */

#include "latina.h"
#include "ambulator_hypogeum.h"
#include "eventus.h"
#include "moderamen.h"
#include "praeda_pictura.h"
#include "scidulae_praeda.h"
#include "scidularium_visus.h"
#include "sonus_brevis.h"
#include "statua_locatae.h"

structura Cursus;

#define AMBULATOR_SCIDULAE_NUNTII  XVI

/* scidula capta quae nuntianda est */
nomen structura {
               i32 liber;
               i32 locus;
               b32 petita;   /* frons in operario aut iam adest */
               b32 adest;    /* tradita est (ansa 0: legi nequit) */
    PictrixTextura frons;
} AmbulatorScidulaCapta;

nomen structura {
                     b32 valet;         /* indices lecti */
                     b32 sonant;
          ScidulaePraeda terrae;
          ScidulaePraeda antri;
           PraedaPictura pictura;
                     b32 pingitur;
                    Sors sors;          /* quae scidula */
                     i64 semen;
                     b32 mixta;         /* sors iam hora mixta */
    /* quae proxima discetur, cum pictura: in quiete ante legitur, ne
     * captura in certamine quadrum moretur */
   AmbulatorScidulaCapta  proxima;
                     b32  proxima_adest;
                     b32  initium_actum;
                     f32  quies;         /* secundae sine motu */
                     f32  quies_x;
                     f32  quies_z;
        ScidulariumVisus* visus;
             SonusBrevis  soni[SCIDULARII_SONI];
             SonusBrevis  sonus_captae;
   AmbulatorScidulaCapta  nuntii[AMBULATOR_SCIDULAE_NUNTII];
                     i32  nuntiorum;     /* primus nunc videtur */
                     f32  nuntii_tempus;
          PictrixTextura  frons;
          TitulusSchirmi  titulus;
          TitulusSchirmi  sensus;
               character  textus[XCVI];
    /* libri */
                     b32 patet;
                     f32 secundae;      /* gradus nondum picti */
   AmbulatorScidulaCapta novissima;     /* ad eam libri aperiuntur */
                     b32 novissima_adest;
                     b32 tacet;         /* B claudens adhuc tenetur */
} AmbulatorScidulae;

/* post pictricem et sonum. Plagulae absentes: scidulae non cadunt. Cum
 * passu ficto (-passus) picturae in filo ludi leguntur: tempus verum
 * operariorum ibi non valet */
vacuum
ambulator_nexus_scidulae_parare (
      structura Cursus* cursus,
    constans character* programma,
                   i64  semen);

/* post gradum pugnae in terra */
vacuum
ambulator_nexus_scidulae_gradui (
    structura Cursus* cursus,
      constans Pugna* pugna);

/* hypogeum modo creatum: gradus et pictura eius (ambulator_hypogeum.h)
 */
vacuum
ambulator_nexus_scidulae_hypogeo_ligare (
    structura Cursus* cursus);

vacuum
ambulator_nexus_scidulae_locare (
    structura Cursus* cursus,
       StatuaLocatae* index,
                 f32  pars,
                 f32  mundi);

/* quoque gradu ludi: captae discuntur, nuntius procedit. Redde:
 * pingendum */
b32
ambulator_nexus_scidulae_curare (
    structura Cursus* cursus,
                 s64  ms);

/* servatum mox clauditur, aut locus: quae volant statim discuntur */
vacuum
ambulator_nexus_scidulae_colligere (
    structura Cursus* cursus);

/* servatum clausum est: nuntii personae prioris tacent */
vacuum
ambulator_nexus_scidulae_oblivisci (
    structura Cursus* cursus);

/* cur libri nunc aperiri non possint; NIHIL: possunt */
constans character*
ambulator_nexus_scidulae_negatio (
    constans structura Cursus* cursus);

b32
ambulator_nexus_scidulae_aperire (
    structura Cursus* cursus);

/* Redde: VERUM si eventus librorum est */
b32
ambulator_nexus_scidulae_clavem (
    structura Cursus* cursus,
    constans Eventus* e);

b32
ambulator_nexus_scidulae_notitiam (
    structura Cursus* cursus,
    ModeramenNotitia* notitia);

/* quot verba scidularum lusor habeat, omnibus libris */
i32
ambulator_nexus_scidulae_numerus (
    constans structura Cursus* cursus);

/* libri patent: gradus eorum. Clausi: nihil */
vacuum
ambulator_nexus_scidulae_agere (
    structura Cursus* cursus,
                 s64  ms);

/* libri (scaenam totam tegunt) */
vacuum
ambulator_nexus_scidulae_pingere (
    structura Cursus* cursus);

/* nuntius super scaenam finitam, in terra et in hypogeo */
vacuum
ambulator_nexus_scidulae_nuntium_pingere (
    structura Cursus* cursus);

/* post pictrix_restituere: libri et nuntii picturas denuo petunt */
vacuum
ambulator_nexus_scidulae_restituere (
    structura Cursus* cursus);

vacuum
ambulator_nexus_scidulae_claudere (
    structura Cursus* cursus);

#endif /* AMBULATOR_NEXUS_SCIDULAE_H */
