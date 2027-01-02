/* harena_descensus_pictura.h - PICTURA ET SONUS DESCENSUS: solum,
 * mercator, gigas, solum a latere, prout nunc luditur
 *
 * Personas, scintillas, lucem harena_pictura.h pingit; textum
 * harena_scriptura.h. Hic: quis LOCUS nunc pingatur.
 *
 * USUS:
 *   LOCUS_NOVUS: harena_picturam_incipere(...), deinde
 *       harena_descensus_picturam_locare(&dp, &d);
 *   quoque gradu: harena_descensus_picturam_gradui ante, gigantem et
 *       sonum post harena_picturam_gradui;
 *   quoque quadro: harena_descensus_oculus(&dp, pars);
 */
#ifndef HARENA_DESCENSUS_PICTURA_H
#define HARENA_DESCENSUS_PICTURA_H

/* <aedilis corpus="lib/harena_descensus_pictura.c"/> */

#include "latina.h"
#include "gigas_mores.h"
#include "harena_bellum_pictura.h"
#include "harena_descensus.h"
#include "harena_gigas_pictura.h"
#include "harena_hypogeum_pictura.h"
#include "harena_elementa_pictura.h"
#include "harena_fauces_pictura.h"
#include "harena_furti_pictura.h"
#include "harena_iactus_pictura.h"
#include "harena_lumen.h"
#include "harena_machinae_pictura.h"
#include "harena_ictus_pictura.h"
#include "harena_merces_pictura.h"
#include "harena_mores.h"
#include "harena_pictura.h"
#include "harena_carrus_pictura.h"
#include "harena_circus_pictura.h"
#include "harena_saltus_pictura.h"
#include "harena_scriptura.h"
#include "harena_sonus.h"
#include "harena_turba_pictura.h"
#include "harena_vorago_pictura.h"
#include "pictrix.h"
#include "piscina.h"
#include "pugna.h"
#include "statua_pictrix.h"

/* res vocantis in solo solito: in scaenam ponit */
nomen vacuum (*HarenaDescensusAdditumLocat)(
           vacuum* contextus,
    StatuaLocatae* index,
              f32  mundi);

nomen structura {
             HarenaPictura* pictura;
             StatuaPictrix* pictrix;
     HarenaHypogeumPictura* hypogei;
       HarenaSaltusPictura* saltus;
       HarenaCarrusPictura* carrus;
       HarenaVoragoPictura* vorago;
       HarenaCircusPictura* circus;
       HarenaBellumPictura* bellum;
        HarenaTurbaPictura* turba;
        HarenaFurtiPictura* furtum;
        HarenaGigasPictura* gigantis;
       HarenaMercesPictura* mercium;
       HarenaIactusPictura* iactuum;
     HarenaElementaPictura* elementorum;
     HarenaMachinaePictura* machinarum;
        HarenaIctusPictura* ictuum;
       HarenaFaucesPictura* faucium;
            constans Pugna* pugna;       /* gradus ultimi; NIHIL ante */
  constans HarenaDescensus* descensus;
                       b32  gigas_pingitur;
                       b32  scaena_spectatur;
               HarenaLumen* lumen;       /* vocantis; NIHIL: solita */
 HarenaDescensusAdditumLocat additum;    /* NIHIL: nihil */
                    vacuum* additi_contextus;
} HarenaDescensusPictura;

/* @gigantis: vocantis (statuas eius ipse legit). FALSUM: memoria
 * deest */
b32
harena_descensus_picturam_creare (
    HarenaDescensusPictura* p,
                   Piscina* piscina,
             HarenaPictura* pictura,
             StatuaPictrix* pictrix,
        HarenaGigasPictura* gigantis);

/* lux vera in solis hypogei (non in saltu, carro, ceteris); vocantis
 * est. NIHIL: lux solita */
vacuum
harena_descensus_picturam_illuminare (
    HarenaDescensusPictura* p,
               HarenaLumen* lumen);

/* locus novus; @d et @pugna vivant dum pinguntur. FALSUM: memoria
 * deest */
b32
harena_descensus_picturam_locare (
      HarenaDescensusPictura* p,
    constans HarenaDescensus* d,
              constans Pugna* pugna);

/* muri, porta, scala: post harena_descensus_gradi */
vacuum
harena_descensus_picturam_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* pugna);

/* gigas aulae */
vacuum
harena_descensus_gigantem_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* pugna,
      constans HarenaMores* visus);

/* gigas et merces; ictus et cetera harena_sonum_gradui */
vacuum
harena_descensus_sonare (
    constans HarenaDescensus* d,
                 HarenaSonus* sonus);

/* cisterna: qui inter @prior et @pugna libram aquae transiit guttas,
 * anulos, sonum facit; rivus in fundo ubi aqua est. Post
 * harena_picturam_gradui, in quoque solo */
vacuum
harena_descensus_aquam_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* prior,
            constans Pugna* pugna,
               HarenaSonus* sonus);

/* in solo a latere aut voragine oculum eius (et foramen) ponit;
 * aliter nihil */
vacuum
harena_descensus_oculus (
    HarenaDescensusPictura* p,
                       f32  pars);

/* voces creaturarum in solo voraginis super caput cuiusque
 * scribuntur; alibi nihil. Post harena_descensus_oculus, ante cetera
 * quae scribuntur. @pictrix: in quam s->tabula ponetur */
vacuum
harena_descensus_voces_scribere (
    constans HarenaDescensusPictura* p,
                   constans Pictrix* pictrix,
                    HarenaScriptura* s);

/* loquens in scaena: post tabulam pictam. @tabula ea est in qua
 * @fenestella (harena_scriptura_scaenam) numeratur */
vacuum
harena_descensus_effigiem_pingere (
             HarenaDescensusPictura* p,
                            Pictrix* pictrix,
           constans TabulaPixelorum* tabula,
    constans ScaenaSermonisFenestella* fenestella);

/* duo distantes: oculus lente recedit donec ambo videntur. @duo FALSUM:
 * lusor unus est (etiam cum commilitone), oculus redit */
vacuum
harena_recessum_curare (
               f32* recessus,
    constans Pugna* pugna,
               b32  duo);

#endif /* HARENA_DESCENSUS_PICTURA_H */
