/* tiro_scaena.h - TIRO: quid videatur - area, arcae, lumina, persona
 *
 * Omnia hic in codice struuntur, nulla plagula necessaria: persona ex
 * bibliotheca rerum legitur si adest, aliter figura simplex. Area et
 * PINGITUR et CALCATUR ex eadem statua (mundus_solum.h). */

#ifndef TIRO_SCAENA_H
#define TIRO_SCAENA_H

/* <aedilis corpus="lib/tiro_scaena.c"/> */

#include "latina.h"
#include "mundus_lusor.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "tiro_ludus.h"

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} TiroForma;

nomen structura {
          TiroForma  area;
          TiroForma  lumen;
    constans Statua* persona;
    StatuaScintilla  scintillae[TIRO_LUMINA];
} TiroScaena;

/* @persona: titulus statuae ("fox-tinkerer"); "none" aut absens:
 * figura simplex. @res: radix bibliothecae, "" solita */
b32
tiro_scaenam_struere (
              TiroScaena* scaena,
      constans character* persona,
      constans character* res,
                 Piscina* piscina);

/* personam in medio areae ponere. FALSUM si stare non potest */
b32
tiro_scaenae_lusorem_parare (
    constans TiroScaena* scaena,
            MundusLusor* lusor,
                Piscina* piscina);

/* omnia quadri unius in @index et @lux. @corpus: persona (inter duos
 * gradus); @secundae: lumina movet; @quadri: piscina quadri */
vacuum
tiro_scaenam_implere (
              TiroScaena* scaena,
    constans MundusLusor* lusor,
   constans MundusCorpus* corpus,
      constans TiroLudus* ludus,
                     f32  secundae,
           StatuaLocatae* index,
        StatuaPictrixLux* lux,
                 Piscina* quadri);

#endif /* TIRO_SCAENA_H */
