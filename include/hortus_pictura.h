/* hortus_pictura.h - HORTUS LAPIDUM totus, sine fenestra: scaena,
 * persona lusoris, oculus, lapis qui exercetur, monita, soni
 *
 * Ludus quivis eum aperit et claudit (specimen lapidum, ambulator):
 * vocans eventa et moderamen tradit, tempus dat, pingere iubet.
 * Regulae in hortus.h; eruditio VOCANTIS est et cum littera iterum
 * ducta augetur (hortum_mutatum: servanda).
 *
 * MODERAMINA: ambulare baculo sinistro aut WASD aut sagittis; A aut
 * spatio lapidem proximum ducere; ictus muris ad lapidem it et eum
 * ducit. B aut Esc a lapide recedit, deinde ex horto.
 *
 * USUS:
 *   p = hortus_picturam_creare(piscina, pictrix, sp, &bibliotheca,
 *       &sonus, via_fontis);
 *   hortum_intrare(p, &eruditio, persona);
 *   eventum quemque: hortus_eventum(p, &e); hortus_notitia(p, &n);
 *   quoque quadro: si (!hortum_agere(p, ms, lat, alt)) foras;
 *       hortum_pingere(p, index, latitudo, altitudo);
 *   ante pictricem clausam: hortus_picturam_solvere(p);
 */

#ifndef HORTUS_PICTURA_H
#define HORTUS_PICTURA_H

/* <aedilis corpus="lib/hortus_pictura.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "eruditio.h"
#include "eventus.h"
#include "hortus.h"
#include "moderamen.h"
#include "pictrix.h"
#include "piscina.h"
#include "sonus_ambiens.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura HortusPictura HortusPictura;

/* @bibliotheca: figurae personarum; NIHIL aut sine figura: lumen pro
 * persona. @sonus: exitus iam initiatus; NIHIL: tacet. NIHIL redditur:
 * memoria, fons aut umbrator deest */
HortusPictura*
hortus_picturam_creare (
                      Piscina* piscina,
                      Pictrix* pictrix,
                StatuaPictrix* sp,
    constans BibliothecaRerum* bibliotheca,
                 SonusAmbiens* sonus,
           constans character* fons);

/* post pictrix_restituere et statua_pictrix_restituere */
b32
hortus_picturam_restituere (
    HortusPictura* p);

vacuum
hortus_picturam_solvere (
    HortusPictura* p);

/* @persona: index (personae_ludi.h). @eruditio dum hortus patet
 * maneat */
vacuum
hortum_intrare (
    HortusPictura* p,
         Eruditio* eruditio,
              i32  persona);

/* clavis aut mus; coordinatae fenestrae cuius magnitudo in
 * hortum_agere datur */
vacuum
hortus_eventum (
       HortusPictura* p,
    constans Eventus* e);

vacuum
hortus_notitia (
                HortusPictura* p,
    constans ModeramenNotitia* notitia);

/* quid ad pedem scribatur, bullae an claves: statim ut vocans novit;
 * postea quod homo tangit valet */
vacuum
hortus_per_moderamen_ponere (
    HortusPictura* p,
              b32  per_moderamen);

/* FALSUM: lusor foras exiit (velum iam nigrum est) */
b32
hortum_agere (
    HortusPictura* p,
              s64  ms,
              i32  latitudo,
              i32  altitudo);

/* inter pictrix_quadrum_incipere et praesentare. FALSUM: scaena pingi
 * non potuit */
b32
hortum_pingere (
    HortusPictura* p,
    StatuaLocatae* index,
              i32  latitudo,
              i32  altitudo);

/* VERUM semel postquam lapis iterum ductus est */
b32
hortum_mutatum (
    HortusPictura* p);

/* lusor ipse ambulat et ducit (probationes, imagines) */
vacuum
hortus_automaton_ponere (
    HortusPictura* p,
              b32  automaton);

constans Hortus*
hortus_status (
    constans HortusPictura* p);

#endif /* HORTUS_PICTURA_H */
