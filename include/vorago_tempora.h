/* vorago_tempora.h - TEMPORA OPTIMA voraginis per campum, in ludo
 * servato (ludus_servatus.h)
 *
 *   vorago.campus   optimum (gradus ludi), victoriae, sigillum campi,
 *                   acta cursus optimi pro umbra (vorago_umbra.h)
 *   vorago.umbra    videaturne umbra
 *
 * Campus mutatus tempus vetus non tenet: aliud certamen est. Sine
 * plagula (aut si scribi non potest) tempora manent dum luditur. */

#ifndef VORAGO_TEMPORA_H
#define VORAGO_TEMPORA_H

/* <aedilis corpus="lib/vorago_tempora.c"/> */

#include "latina.h"
#include "constitutio.h"
#include "ludus_exemplaria.h"
#include "ludus_servatus.h"
#include "piscina.h"
#include "sigillum.h"

#define VORAGO_TEMPORA_MAXIMA  XVI

nomen structura {
    LudusServatus* s;           /* NIHIL: in memoria sola */
      Constitutio* tabula;
              i32  optima[VORAGO_TEMPORA_MAXIMA];   /* index campi
                                 * infixi; ZEPHYRUM: numquam */
              i32  victoriae[VORAGO_TEMPORA_MAXIMA];
           chorda  acta[VORAGO_TEMPORA_MAXIMA];      /* vacua: nulla */
              i32  actorum_gradus[VORAGO_TEMPORA_MAXIMA];
              b32  umbra;           /* videatur */
              i32  sonus;           /* volumen: 0 .. III */
          Piscina* piscina;
} VoragoTempora;

/* modulus "vorago" et genus eius in tabulam recentem */
b32
vorago_tempora_declarare (
         Constitutio* tabula,
    ConstitutioCausa* causa);

/* sine plagula: in memoria sola */
vacuum
vorago_tempora_vacare (
    VoragoTempora* t,
          Piscina* piscina);

/* ante aperturam: exemplar temporum sanorum (ludus_exemplaria.h) */
LudusExemplarConditio
vorago_tempora_exemplar_condere (
    constans character* via);

/* plagula laesa: exemplar novissimum quod totum legitur, deinde
 * reditus ad id cum homo voluit */
LudusExemplarInventio
vorago_tempora_exemplar_quaerere (
    constans character* via,
               Piscina* piscina,
         LudusExemplar* exemplar);

LudusRestitutio
vorago_tempora_restituere (
        constans character* via,
    constans LudusExemplar* exemplar,
                   Piscina* piscina,
                    chorda* laesa);

/* structuram nullat et ex via implet. FALSUM: plagula non adhibetur
 * (vide notitiam), tempora in memoria sola */
b32
vorago_tempora_aperire (
           VoragoTempora* t,
      constans character* via,
             Constitutio* tabula,
                 Piscina* piscina,
    LudusServatusNotitia* notitia);

/* campus @k perfectus est. Redde: estne tempus novum optimum.
 * @acta: textus umbrae (vacuus licet); manet cursus brevissimus.
 * @servatum (NIHIL licet): FALSUM si plagula scribi non potuit */
b32
vorago_tempora_addere (
    VoragoTempora* t,
              i32  k,
              i32  gradus,
              s64  tempus,
           chorda  acta,
              b32* servatum);

/* acta quae ludus hic iam non agit: cursus proximus ea excipiet */
vacuum
vorago_tempora_acta_abicere (
    VoragoTempora* t,
              i32  k);

/* FALSUM si plagula scribi non potuit; in memoria semper valet */
b32
vorago_tempora_umbram_ponere (
    VoragoTempora* t,
              b32  umbra,
              s64  tempus);

/* idem de volumine (vorago_soni.h) */
b32
vorago_tempora_sonum_ponere (
    VoragoTempora* t,
              i32  sonus,
              s64  tempus);

/* sigillum plagulae campi infixi @k */
chorda
vorago_tempora_sigillum_campi (
          i32 k,
    character hex[SIGILLUM_HEX_MENSURA]);

vacuum
vorago_tempora_claudere (
    VoragoTempora* t);

#endif /* VORAGO_TEMPORA_H */
