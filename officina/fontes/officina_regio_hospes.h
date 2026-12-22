/* officina_regio_hospes.h - Regio: quod hospes solus scit (M6 II.4)
 *
 * Tria opera spatii virtualis quae regio ab hospite petit. Corpora
 * per hospitem: officina_regio_hospes_posix.c (mmap; macOS, Linux),
 * officina_regio_hospes_windows.c (VirtualAlloc). Caput INTERNUM
 * regionis - nemo alius includit.
 *
 * RESERVARE spatium ad sedem FIXAM dat, sine pretio. PRAESTARE partem
 * eius scriptibilem facit:
 *   Windows - MEM_COMMIT: pagina non praestita vitium accessus dat,
 *             et praestatio contra limitem pignoris systematis
 *             numeratur (recusari potest: error 1455).
 *   POSIX   - nihil agit (paginae tactu dantur), nisi MODO SEVERO:
 *             tum reservatio PROT_NONE est et praestare mprotect
 *             vocat - hospes POSIX ut Windows se gerit, ut probatio
 *             in domo scriptionem extra datum capiat.
 *
 * Causa recusationis in 'causa' scribitur (REGIO_CAUSA_CAPACITAS
 * octeti, semper terminata).
 */

#ifndef OFFICINA_REGIO_HOSPES_H
#define OFFICINA_REGIO_HOSPES_H

#include "latina.h"
#include "piscina.h"

#define REGIO_CAUSA_CAPACITAS  CLX

/* Reservat [basis, basis + mensura) ad sedem FIXAM. 'accessibilis'
 * FALSUM = spatium absentiae (numquam legibile, numquam praestatur).
 * FALSUM + causa si sedes non data (numquam sedem aliam accipit). */
b32
regio_hospes_reservare (
    memoriae_index  basis,
    memoriae_index  mensura,
               b32  accessibilis,
               b32  severa,
         character* causa);

/* Praestat [initium, initium + mensura) intra reservationem
 * accessibilem (ambo paginis ordinata). Iterare licet. FALSUM + causa
 * si hospes recusat; nihil prius praestitum amittitur. */
b32
regio_hospes_praestare (
    memoriae_index  initium,
    memoriae_index  mensura,
               b32  severa,
         character* causa);

/* Reservationem totam reddit (cum omnibus praestitis). */
vacuum
regio_hospes_solvere (
    memoriae_index basis,
    memoriae_index mensura);

#endif /* OFFICINA_REGIO_HOSPES_H */
