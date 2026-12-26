/* <aedilis corpus="lib/ambulator_constitutio.c"/> */
/* ambulator_constitutio.h - tabula communis ambulatoris: moduli eius
 * instituti, additamenta ex plagulis, editiones hominis, rogationes
 *
 * ORDO: creatio modulos instituit, plagulas additamentorum legit et
 * HOC CURSU SOLUM activat (acta id nesciunt), acta editionum aperit,
 * valores solutos in mores modulorum scribit. Postea
 * ambulator_constitutionem_applicare INTER PASSUS semel per quadrum:
 * solum tunc mores mutantur.
 *
 * MODULUM ADDERE: campus morum in structura, vocatio una in
 * ambulator_constitutionem_creare; signum 'mutata' si modulus mores
 * novos accipere debet (qui monstratorem tenet, ut aura, non debet).
 *
 * ROGATIONES solum LEGUNT:
 *   valores [PRAEFIXUM]   "nomen = valor" per lineam
 *   valor NOMEN           valor, praestitutus, fines, descriptio
 *   explica NOMEN         quae strata quid dicant, '*' ante victorem */

#ifndef AMBULATOR_CONSTITUTIO_H
#define AMBULATOR_CONSTITUTIO_H

#include "latina.h"
#include "piscina.h"
#include "xar.h"
#include "volumen.h"
#include "aura.h"
#include "cadentia.h"
#include "grex.h"
#include "constitutio.h"
#include "constitutio_acta.h"

nomen structura {
     constans character* constans* viae;    /* additamentorum */
                    i32  viarum;
     constans character* via_editionum;     /* volumen actorum; NIHIL:
                                             * nullae editiones */
} AmbulatorConstitutioOptiones;

/* mores campi vivi sunt: tabula in eos scribit. Structura ergo loco
 * suo maneat (non copianda) */
nomen structura {
         Constitutio* tabula;
     ConstitutioActa* acta;
             Volumen* volumen;
             Piscina* piscina;
           AuraMores  aura;
           GrexMores  oves;
       CadentiaMores  cadentia;      /* quoque quadro lecti: signum
                                      * mutationis non opus est */
                 b32 aura_mutata;   /* applicatione ultima */
                 b32 oves_mutatae;
} AmbulatorConstitutio;

/* @vitia: Xar de chorda (piscina vocantis), causae legibiles.
 * Redde: FALSUM si modulus aut additamentum recusatur. Acta quae
 * aperiri nequeunt cursum non impediunt: VERUM, acta NIHIL, causa in
 * vitiis. */
b32
ambulator_constitutionem_creare (
                          AmbulatorConstitutio*  a,
         constans AmbulatorConstitutioOptiones*  optiones,
                                       Piscina*  piscina,
                                           Xar** vitia);

vacuum
ambulator_constitutionem_destruere (
    AmbulatorConstitutio* a);

/* valores mutatos in mores scribere. Redde: quot scripti sint */
i32
ambulator_constitutionem_applicare (
    AmbulatorConstitutio* a);

/* rogationi respondere. FALSUM si verbum alienum est (responsum non
 * tactum). Responsum nimis longum ad lineam integram secatur, et
 * linea ultima dicit quot lineae desint */
b32
ambulator_constitutionem_rogare (
    AmbulatorConstitutio* a,
      constans character* linea,
               character* responsum,
                     i32  capacitas);

#endif /* AMBULATOR_CONSTITUTIO_H */
