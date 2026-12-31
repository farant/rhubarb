/* lapis_pampinus.h - vites circa litteram in facie lapidis caelatae
 *
 * Pars litterarum (@pars, 0 .. 1) vites habet; littera eadem semper
 * easdem. Facies ipsa ornamentum poscit quotiens littera nova est
 * (lapis_faciei_ornamentum_ponere): sub musco iam adest, et tergendo
 * detegitur.
 *
 * USUS:
 *   lapis_pampinum_ligare(&o, facies);     o per vitam faciei maneat
 *   o.pars = 0.25f;                        quandocumque
 *   ...
 *   lapis_pampinum_solvere(&o);
 */
#ifndef LAPIS_PAMPINUS_H
#define LAPIS_PAMPINUS_H

/* <aedilis corpus="lib/lapis_pampinus.c"/> */

#include "latina.h"
#include "ductus.h"
#include "lapis_facies.h"
#include "piscina.h"

nomen structura {
    LapisFacies* facies;
        Piscina* piscina;    /* propria; quoque usu vacatur */
            f32  pars;
} LapisPampinus;

/* pars initio ZEPHYRUM: nullae vites. FALSUM: memoria deest */
b32
lapis_pampinum_ligare (
    LapisPampinus* o,
      LapisFacies* facies);

vacuum
lapis_pampinum_solvere (
    LapisPampinus* o);

/* habeatne littera vites, cum @pars litterarum eas habeat? */
b32
lapis_pampinus_litterae (
    i32 runa,
    f32 pars);

/* vites circa @littera caelare. FALSUM: memoria deest */
b32
lapis_pampinum_caelare (
                  Piscina* piscina,
              LapisFacies* facies,
   constans DuctusLittera* littera,
                      i64  semen);

#endif /* LAPIS_PAMPINUS_H */
