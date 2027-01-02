/* ambulator_hypogeum.h - HYPOGEUM INTRA LUDUM AMBULATORIS: persona per
 * os antri descendit, ludus harenae agitur, eodem loco redit
 *
 * Totus ludus hypogei (harena_descensus, picturae, scriptura, soni)
 * hic colligitur, sine fenestra: vocans claves et moderamen tradit,
 * tempus dat, pingere iubet. Dum intus est, mundus exterior stat.
 *
 * Structura magna est et statuas legit: vocans eam primo introitu
 * creat, deinde servat. Idem semen idem hypogeum.
 *
 * POSSESSIONES vocantis sunt: ad introitum leguntur, post
 * ambulator_hypogeum_agere quodque in eas redduntur. Quocumque ergo
 * modo exitur (scala, casus, pausa), foris iam verae sunt.
 *
 * USUS:
 *   h = ambulator_hypogeum_creare(piscina, sp, &bibliotheca, &sonus);
 *   si (ambulator_hypogeum_intrare(h, os->semen, persona, &p,
 *           &mores)) ...
 *   eventum quemque: ambulator_hypogeum_clavis(h, &e);
 *   quoque quadro: si (!ambulator_hypogeum_agere(h, ms, lat, alt))
 *       foras; ambulator_hypogeum_pingere(h, pictrix, index);
 */
#ifndef AMBULATOR_HYPOGEUM_H
#define AMBULATOR_HYPOGEUM_H

/* <aedilis corpus="lib/ambulator_hypogeum.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "eventus.h"
#include "harena_descensus.h"
#include "harena_descensus_pictura.h"
#include "harena_lumen.h"
#include "harena_mores.h"
#include "moderamen.h"
#include "moderamen_tactile.h"
#include "opifices.h"
#include "pictrix.h"
#include "piscina.h"
#include "possessiones.h"
#include "pugna.h"
#include "sermo_mercatoris.h"
#include "sonus_ambiens.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura AmbulatorHypogeum AmbulatorHypogeum;

/* mores vocantis (ambulator_constitutio.h): quoque gradu leguntur,
 * ergo quod homo mutat statim valet. NIHIL nullum licet */
nomen structura {
             constans PugnaMores* pugna;
            constans HarenaMores* visus;
          constans HypogeumMores* incolarum;
             constans GigasMores* gigantis;
             constans GigasMores* truces;
      constans HarenaMercesMores* mercium;
      constans HarenaIactusMores* iactuum;
    constans HarenaElementaMores* elementorum;
       constans ExperientiaMores* artium;
} AmbulatorHypogeumMores;

/* @sonus: exitus ludi iam apertus, aut NIHIL (tacet). NIHIL: figurae
 * aut memoria desunt */
AmbulatorHypogeum*
ambulator_hypogeum_creare (
                      Piscina* piscina,
                StatuaPictrix* sp,
    constans BibliothecaRerum* bibliotheca,
                 SonusAmbiens* sonus);

/* @persona: index personae ludi (personae_ludi.h). @possessiones:
 * et quae @mores monstrat maneant dum intus est */
b32
ambulator_hypogeum_intrare (
                  AmbulatorHypogeum* h,
                                i64  semen,
                                i32  persona,
                       Possessiones* possessiones,
    constans AmbulatorHypogeumMores* mores);

vacuum
ambulator_hypogeum_clavis (
    AmbulatorHypogeum* h,
     constans Eventus* e);

vacuum
ambulator_hypogeum_notitia (
             AmbulatorHypogeum* h,
     constans ModeramenNotitia* notitia);

/* DIGITI IN VITRO, quoque gradu: bullas quas hypogeum nunc poscit in @t
 * ponit (harena_tactus.h). @valet: monita et chartae pro digitis;
 * @pictura: antrum picturam suam habet, ergo "Picture" stat */
vacuum
ambulator_hypogeum_tactum_ponere (
    AmbulatorHypogeum* h,
     ModeramenTactile* t,
                  b32  valet,
                  b32  pictura);

/* ubi ictus digiti in tabulam cadant: ambulator_hypogeum_tangere */
constans TabulaPixelorum*
ambulator_hypogeum_scriptura (
    constans AmbulatorHypogeum* h);

/* ictus extra bullas, in pixelis scripturae: ars aut charta tacta */
vacuum
ambulator_hypogeum_tangere (
    AmbulatorHypogeum* h,
                  s32  x,
                  s32  y);

/* sine lusore: persona ipsa pugnat et descendit (probationes) */
vacuum
ambulator_hypogeum_automaton_ponere (
    AmbulatorHypogeum* h,
                  b32  automaton);

/* mercator castrorum loquitur: idem sermo qui foris, vocantis. NIHIL:
 * tacet. Eruditionem vocans ipse ponit */
vacuum
ambulator_hypogeum_sermonem_ponere (
    AmbulatorHypogeum* h,
      SermoMercatoris* sermo);

/* quod ludus hypogeo addit (scidulae):  post gradum quemque,
 * : VERUM cum solum mutatum est;  in scaenam soli
 * soliti */
nomen vacuum (*AmbulatorHypogeumGradus)(
                      vacuum* contextus,
    constans HarenaDescensus* descensus,
              constans Pugna* pugna,
                         b32  locus_novus);

vacuum
ambulator_hypogeum_additum_ponere (
          AmbulatorHypogeum* h,
    AmbulatorHypogeumGradus  gradus,
         HarenaAdditumLocat  locat,
                     vacuum* contextus);

/* persona foras est: musica hypogei desinit (sonus ambulatoris est) */
vacuum
ambulator_hypogeum_relinquere (
    AmbulatorHypogeum* h);

/* tempus @ms promovere. FALSUM: persona foras exiit */
b32
ambulator_hypogeum_agere (
    AmbulatorHypogeum* h,
                  s64  ms,
                  i32  latitudo,
                  i32  altitudo);

/* VERUM semel postquam lusor artes suas in tabella (T, baculus dexter
 * pressus) mutavit et eam clausit, aut puncta accepit: possessiones
 * servandae */
b32
ambulator_hypogeum_artes_mutatae (
    AmbulatorHypogeum* h);

/* LUX VERA (harena_lumen.h), extra quadrum: @accensum FALSUM pictura
 * vetus. Prima accensio machinam lucis creat (memoriam et apparatus):
 * ante primum quadrum hypogei fiat. @opifices: NIHIL licet; iidem
 * semper. Redde: VERUM si lux vera iam valet */
b32
ambulator_hypogeum_lumen_ponere (
    AmbulatorHypogeum* h,
              Pictrix* pictrix,
             Opifices* opifices,
                  b32  accensum,
                  f32  claritas);

/* inter pictrix_quadrum_incipere et praesentare */
b32
ambulator_hypogeum_pingere (
    AmbulatorHypogeum* h,
              Pictrix* pictrix,
        StatuaLocatae* index);

/* quadri ultimi: harena_picturae_numeri */
constans StatuaPictrixNumeri*
ambulator_hypogeum_numeri (
    constans AmbulatorHypogeum* h);

/* NIHIL: lux vera nondum creata est */
/* post pictrix_restituere */
vacuum
ambulator_hypogeum_lumen_restituere (
    AmbulatorHypogeum* h);

constans HarenaLuminisNumeri*
ambulator_hypogeum_luminis_numeri (
    constans AmbulatorHypogeum* h);

/* pars aquae in loco, ad stratum rivi; 0 siccum */
f32
ambulator_hypogeum_aqua (
    constans AmbulatorHypogeum* h);

/* ad probationes et relationes */
constans HarenaDescensus*
ambulator_hypogeum_descensus (
    constans AmbulatorHypogeum* h);

constans Pugna*
ambulator_hypogeum_pugna (
    constans AmbulatorHypogeum* h);

#endif /* AMBULATOR_HYPOGEUM_H */
