/* statua_locatae.h - INDEX SCAENAE: statuae locatae quadri unius
 *
 * Ludus quadro quoque indicem vacat, quidquid videndum est addit
 * (persona, res, solum - ordo nihil refert), deinde oculum et lucem
 * dat et pingit. Pictrix eundem indicem bis cribrat: semel ex oculo,
 * semel ex sole (umbrae); ludus indicem alterum non facit.
 *
 * Index LOCATIONES tenet, non statuas: statuae, matrices et sphaerae
 * earum vivant donec pictum est.
 *
 * Capacitas semel datur et nihil postea allocatur. Index plenus:
 * cetera omittuntur et numerantur (StatuaLocatarumNumeri.omissae).
 *
 * Terrenum aut mundus non requiritur: vide
 * probationes/probatio_statua_locatae.c, sectionem 'pictura', exemplum
 * minimum.
 *
 * USUS:
 *   l = statua_locatae_creare(piscina, M);
 *   quoque quadro:
 *     statua_locatae_vacare(l);
 *     statua_locatae_addere(l, &persona);
 *     statua_locatae_addere(l, &solum);
 *     statua_locatae_parare(l, sp);
 *     statua_locatae_scaenam_pingere(l, sp, &oculus, 0, 0,
 *         latitudo, altitudo, &lux, &numeri);
 */

#ifndef STATUA_LOCATAE_H
#define STATUA_LOCATAE_H

/* <aedilis corpus="lib/statua_locatae.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua_pictura.h"
#include "statua_pictrix.h"

nomen structura StatuaLocatae StatuaLocatae;

nomen structura {
    i32 capacitas;
    i32 numerus;    /* nunc in indice */
    i32 maximus;    /* plurimae quas quadrum ullum tenuit */
    i32 omissae;    /* a creatione: loco deficiente non additae */
} StatuaLocatarumNumeri;

/* Redde: NIHIL si piscina NIHIL, capacitas ZEPHYRUM aut memoria
 * deficit */
StatuaLocatae*
statua_locatae_creare (
    Piscina* piscina,
        i32  capacitas);

/* initium quadri: index vacuus; maximus et omissae manent */
vacuum
statua_locatae_vacare (
    StatuaLocatae* l);

/*
 * statua_locatae_spatium - locus ubi vocans locationes ipse scribat
 *
 * Pro bibliothecis quae seriem implent (terrenum_tesserae_locatas,
 * pulvis_locare ...): scribunt recta in indicem, sine exemplari. Post
 * scriptionem statua_locatae_capere numerum scriptarum accipit; sine
 * eo nihil additum est.
 *
 * @petitae:   quot summum scribentur
 * @concessae: quot licet: petitae aut quot supersunt (ZEPHYRUM licet)
 *
 * Redde: locus primus liber; NIHIL si nihil conceditur
 */
StatuaLocata*
statua_locatae_spatium (
    StatuaLocatae* l,
              i32  petitae,
              i32* concessae);

/* 'numerus' locationes in spatio scriptae in indicem veniunt (plures
 * quam supersunt: ad finem cogitur). Redde: quot captae */
i32
statua_locatae_capere (
    StatuaLocatae* l,
              i32  numerus);

/* Redde: FALSUM si index plenus (omissa numeratur) aut argumentum
 * NIHIL */
b32
statua_locatae_addere (
            StatuaLocatae* l,
    constans StatuaLocata* locata);

/* Redde: quot additae; ceterae omissae numerantur */
i32
statua_locatae_seriem_addere (
            StatuaLocatae* l,
    constans StatuaLocata* series,
                      i32  numerus);

/* Index ipse, ordine additionis; valet donec vacatur. @numerus: NIHIL
 * licet */
constans StatuaLocata*
statua_locatae_omnes (
    constans StatuaLocatae* l,
                       i32* numerus);

vacuum
statua_locatae_numeri (
     constans StatuaLocatae* l,
      StatuaLocatarumNumeri* numeri);

/* Statuas indicis in machinam ferre (iam paratae: nihil fit). Ante
 * pictionem vocanda. Redde: quot parari non potuerunt */
i32
statua_locatae_parare (
    constans StatuaLocatae* l,
             StatuaPictrix* sp);

/* Locationibus sine sphaeris sphaeras a pictrice servatas dare, ut
 * partes extra visum (oculi et solis) praetereantur: pictura eadem,
 * minus laboris. Post statua_locatae_parare. Positura quaevis licet
 * (sphaera cum nodo suo it) */
vacuum
statua_locatae_sphaeras_supplere (
    StatuaLocatae* l,
    StatuaPictrix* sp);

/* Indicem per viam lucis pingere, umbris inclusis: argumenta et
 * redditus ut statua_pictrix_scaenam_pingere */
b32
statua_locatae_scaenam_pingere (
       constans StatuaLocatae* l,
                StatuaPictrix* sp,
        constans StatuaOculus* oculus,
                          i32  x,
                          i32  y,
                          i32  latitudo,
                          i32  altitudo,
    constans StatuaPictrixLux* lux,
          StatuaPictrixNumeri* numeri);

/* Indicem per viam planam pingere: ut statua_pictrix_pingere */
b32
statua_locatae_pingere (
    constans StatuaLocatae* l,
             StatuaPictrix* sp,
     constans StatuaOculus* oculus,
                       i32  latitudo,
                       i32  altitudo,
       StatuaPictrixNumeri* numeri);

#endif /* STATUA_LOCATAE_H */
