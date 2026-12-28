/* saltator_pictura.h - PICTURA saltatoris: ex statu ludi in indicem
 * scaenae
 *
 * Statuae campi semel struuntur (capsae, nummi, spinae, vexilla,
 * colles) ex formis primis; persona ex plagula GLB, aut si deest
 * forma prima. Quadro quoque loca solum mutantur.
 *
 * INTERPOLATIO: ludus LX gradus per secundam facit, schirmus quot
 * vult. Pingitur inter visum gradus prioris et statum praesentem, parte
 * data (I: praesens ipse).
 */
#ifndef SALTATOR_PICTURA_H
#define SALTATOR_PICTURA_H

/* <aedilis corpus="lib/saltator_pictura.c"/> */

#include "latina.h"
#include "piscina.h"
#include "saltator_ludus.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"

nomen structura SaltatorPictura SaltatorPictura;

/* quae gradu moventur, ad interpolationem */
nomen structura {
    f32 lusor_x;
    f32 lusor_pes;
    f32 oculus_x;
    f32 oculus_y;
    f32 res_x[SALTATOR_RES_MAXIMAE];
    f32 res_pes[SALTATOR_RES_MAXIMAE];
} SaltatorVisus;

vacuum
saltator_visus_capere (
    constans SaltatorLudus* ludus,
             SaltatorVisus* visus);

/* @persona: NIHIL: forma prima. Vivat dum pictura. NIHIL si memoria
 * deest */
SaltatorPictura*
saltator_pictura_creare (
                    Piscina* piscina,
    constans SaltatorCampus* campus,
            constans Statua* persona);

/* campum editum accipere: res quae formam servant (per ID) manent,
 * novae struuntur, ablatae e pictrice dimittuntur. Campus prior adhuc
 * vivat. FALSUM si memoria deest */
b32
saltator_pictura_campum_mutare (
            SaltatorPictura* pictura,
              StatuaPictrix* sp,
    constans SaltatorCampus* campus);

/* scaenam totam in rectangulum pingere, inter pictrix_quadrum_incipere
 * et praesentare */
b32
saltator_pictura_pingere (
           SaltatorPictura* pictura,
             StatuaLocatae* index,
             StatuaPictrix* sp,
    constans SaltatorLudus* ludus,
    constans SaltatorVisus* prior,
                       f32  pars,
                       i32  latitudo,
                       i32  altitudo,
       StatuaPictrixNumeri* numeri);

#endif /* SALTATOR_PICTURA_H */
