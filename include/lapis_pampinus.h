/* lapis_pampinus.h - vites circa litteram in facie lapidis caelatae
 *
 * Pars litterarum (@pars, 0 .. 1) vites habet; littera eadem semper
 * easdem. Facies ipsa ornamentum poscit quotiens littera nova est
 * (lapis_faciei_ornamentum_ponere): sub musco iam adest, et tergendo
 * detegitur.
 *
 * PER PARTES: vites litterae novae septem fere ms petunt; ergo in
 * tres vocationes lapis_pampinum_curare dividuntur (areolae, vites,
 * scalprum).
 * Lineae factae servantur: littera iterum posita statim caelatur.
 *
 * USUS:
 *   lapis_pampinum_ligare(&o, facies);     o per vitam faciei maneat
 *   o.pars = 0.25f;                        quandocumque
 *   lapis_pampinum_curare(&o);             per quadrum
 *   ...
 *   lapis_pampinum_solvere(&o);
 */
#ifndef LAPIS_PAMPINUS_H
#define LAPIS_PAMPINUS_H

/* <aedilis corpus="lib/lapis_pampinus.c"/> */

#include "latina.h"
#include "areolae.h"
#include "ductus.h"
#include "lapis_facies.h"
#include "pampinus.h"
#include "piscina.h"

#define LAPIS_PAMPINUS_RUNA_PRIMA  0x3040u     /* hiragana, katakana */
#define LAPIS_PAMPINUS_RUNAE       CXCII

nomen structura {
             LapisFacies* facies;
                 Piscina* piscina;    /* operis; quoque usu vacatur */
                 Piscina* servata;    /* lineae factae */
                     f32  pars;
                     i32  gradus;     /* operis debiti; 0: nihil */
  constans DuctusLittera* littera;    /* cui debetur */
                 Areolae* rete;
                Pampinus* vites[LAPIS_PAMPINUS_RUNAE];
} LapisPampinus;

/* pars initio ZEPHYRUM: nullae vites. FALSUM: memoria deest */
b32
lapis_pampinum_ligare (
    LapisPampinus* o,
      LapisFacies* facies);

vacuum
lapis_pampinum_solvere (
    LapisPampinus* o);

/* unus gradus operis debiti. VERUM: facies integra est */
b32
lapis_pampinum_curare (
    LapisPampinus* o);

/* habeatne littera vites, cum @pars litterarum eas habeat? */
b32
lapis_pampinus_litterae (
    i32 runa,
    f32 pars);

/* vites circa @littera statim totas caelare. FALSUM: memoria deest */
b32
lapis_pampinum_caelare (
                  Piscina* piscina,
              LapisFacies* facies,
   constans DuctusLittera* littera,
                      i64  semen);

#endif /* LAPIS_PAMPINUS_H */
