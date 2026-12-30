/* vorago_mensurae.h - MENSURAE VORAGINIS: per quod foramen res cadat,
 * et num campus semper perfici possit
 *
 * FORAMEN MINIMUM: res per foramen recta cadit si umbra eius (proiectio
 * in planum) intra circulum est. Minima umbra per versiones multas
 * quaeritur: res bene directa per foramen MINIMUM cadit. FORAMEN CERTUM
 * est maxima umbra: res per id cadit quomodocumque iacet. Ambo a parte
 * maiore errant (centesima circiter), numquam a minore.
 *
 * SEMPER PERFICI: res quaeque libera est cum ea quibus insistit
 * devorata sunt. Quaeritur ordo quo res libera quaeque in foramen tunc
 * apertum cadat (certum, cum laxitate). Si ordo talis ad finem venit,
 * campus ex OMNI statu perfici potest: foramen numquam minuitur, ergo
 * prima res huius ordinis quae restat semper et libera est et intrat.
 * Una directio foraminis sufficit: nihil iacitur, nihil pellitur.
 *
 * MURUS (vorago_murus.h) totus una res est: foramen quod duo loca
 * vicina tota crassitudine simul tollit et lapidem maximum capit, per
 * murum ductum, ordinem imum totum solvit, ergo omnes.
 *
 * Quod probatio non videt: rem quae ruens super rem maiorem iacet. Hoc
 * cursus ducis (vorago_dux.h) probat.
 */

#ifndef VORAGO_MENSURAE_H
#define VORAGO_MENSURAE_H

/* <aedilis corpus="lib/vorago_mensurae.c"/> */

#include "latina.h"
#include "stereometria.h"
#include "vorago_campus.h"
#include "vorago_formae.h"
#include "vorago_ludus.h"

/* foramen tanto latius re sit ut sine haesitatione cadat */
#define VORAGO_LAXITAS  1.12f

nomen structura {
                   f32 minimum;     /* radius, mensura formae I */
                   f32 certum;
    StereometriaVector directio;    /* in forma, quae ad minimum deorsum
                                     * spectet */
} VoragoMensura;

nomen structura {
    b32 semper;                         /* ordo ad finem venit */
    i32 ordo[VORAGO_RES_MAXIMAE];       /* indices rerum */
    i32 numerus;                        /* quot ordo teneat */
    f32 artissima;                      /* foramen per certum rei, ubi
                                         * minimum in ordine est */
    i32 artissima_res;
    f32 radius_finis;
} VoragoIudicium;

vacuum
vorago_formam_metiri (
    constans VoragoForma* forma,
           VoragoMensura* mensura);

/* certum rei: mensura eius aucta */
f32
vorago_rei_certum (
    constans VoragoCampus* campus,
                      i32  res);

/* res @super rei @infra insistit, aut insistere potest */
b32
vorago_res_insistit (
    constans VoragoCampus* campus,
                      i32  super,
                      i32  infra);

/* @ludus: creatus, volumina rerum eius adhibentur; non mutatur */
vacuum
vorago_campum_iudicare (
    constans VoragoLudus* ludus,
          VoragoIudicium* iudicium);

#endif /* VORAGO_MENSURAE_H */
