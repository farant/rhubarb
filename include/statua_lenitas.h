/* <aedilis corpus="lib/statua_lenitas.c"/> */
/* statua_lenitas.h - NORMALES LENES: ubi triangula vicina paene
 * complanata sunt, normales verticum communium miscentur; ubi acies
 * est, planae manent
 *
 * Statua_structor umbram PLANAM facit (normalis una per triangulum).
 * In superficie lata et leniter curva triangula parva ad oram lucis
 * alternatim lucent et nigrescunt, ut serra: ibi haec functio.
 */

#ifndef STATUA_LENITAS_H
#define STATUA_LENITAS_H

#include "latina.h"
#include "piscina.h"
#include "statua.h"

/* @cosinus: anguli maximi inter normales quae miscentur (0.9: circa
 * XXV gradus). @labor: ad tempus. Functio pura; vertex cuius normalis
 * mutari nequit idem manet. FALSUM: argumenta prava aut memoria */
b32
statua_normales_lenire (
     Statua* statua,
        f32  cosinus,
    Piscina* labor);

#endif /* STATUA_LENITAS_H */
