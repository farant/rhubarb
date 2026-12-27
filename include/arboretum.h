/* <aedilis corpus="lib/arboretum.c"/> */
/* arboretum.h - ARBORETUM: formae arborum omnium et saxorum quae terra
 * generata ponit, per tempora anni
 *
 * Formae SEMEL gignuntur (genitores), in quoque genere ordine aetatis:
 * iuvenes humiles et tenues primum. Numerus formarum generis per
 * tempora idem est, ergo arbores stantes tempore mutato formam novam
 * statim induunt. Statuae in piscina vocantis vivunt.
 *
 * Structura magna est: intra aliam aut in piscina teneatur. */

#ifndef ARBORETUM_H
#define ARBORETUM_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "terrenum.h"
#include "terrenum_longinqua.h"
#include "terrenum_tesserae.h"

#define ARBORETUM_TEMPORA  IV     /* ver, aestas, autumnus, hiems */
#define ARBORETUM_SAXA     VIII   /* formae saxorum graniti */

/* campi lecti a vocante, scripti a bibliotheca sola */
nomen structura {
    TerrenumArborisForma formae[ARBORETUM_TEMPORA]
                             [TERRENUM_ARBORES_NUMERUS]
                             [TERRENUM_TESSERAE_ARBORES_MAXIMAE];
                    i32 numeri[ARBORETUM_TEMPORA]
                             [TERRENUM_ARBORES_NUMERUS];
                    /* formae in tot partes aequales dividuntur ab
                     * arbore silvae ad arborem campi */
                    i32  gradus[TERRENUM_ARBORES_NUMERUS];
        constans Statua* saxa[ARBORETUM_SAXA];
                    i32  saxorum;
} Arboretum;

vacuum
arboretum_initiare (
    Arboretum* a);

/* formas @generis (TERRENUM_ARBOR_*) in @tempore anni gignere. Redde:
 * numerus earum; 0 si genus ignotum est aut nulla nata */
i32
arboretum_genus_gignere (
    Arboretum* a,
      Piscina* piscina,
          i32  genus,
          i32  tempus);

/* formas saxorum gignere, semine et parametris variatas. Redde:
 * numerus earum */
i32
arboretum_saxa_gignere (
    Arboretum* a,
      Piscina* piscina);

/* formas @temporis tesseris dare (genus sine formis ut antea manet) */
vacuum
arboretum_tesseris_dare (
    constans Arboretum* a,
                   i32  tempus,
      TerrenumTesserae* tesserae);

/* tabulam arborum longinquarum ex formis veris facere: mensurae ex
 * formis AESTATIS (ne tesserae longinquae cum tempore anni
 * restruantur), color ex forma vetere @temporis. Arbor lata hieme
 * nuda: rami tenues procul vix apparent, ergo forma eius non
 * pingitur */
vacuum
arboretum_longinquas_legere (
           constans Arboretum* a,
                          i32  tempus,
    TerrenumArboresLonginquae* tabula);

#endif /* ARBORETUM_H */
