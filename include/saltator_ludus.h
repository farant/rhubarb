/* saltator_ludus.h - STATUS LUDI: campus, lusor, oculus, uno gradu
 * promovendi
 *
 * Neque fenestra neque pictura: gradus ex voluntate et statu priore
 * solis sequitur, ergo voluntates eaedem statum eundem dant
 * (saltator_ludus_sigillum). Vectorum loca ex NUMERO GRADUS fiunt, non
 * ex summa, ergo non errant.
 *
 * ORDO GRADUS: vectores, lusor, tactus (nummi, statio, periculum,
 * meta), oculus.
 */
#ifndef SALTATOR_LUDUS_H
#define SALTATOR_LUDUS_H

/* <aedilis corpus="lib/saltator_ludus.c"/> */

#include "latina.h"
#include "collisio.h"
#include "saltator_campus.h"
#include "saltator_lusor.h"
#include "saltator_mores.h"
#include "saltator_oculus.h"

#define SALTATOR_GRADUS_PER_SECUNDAM  LX
#define SALTATOR_DT                   (1.0f / 60.0f)

/* vexilla: quid hoc gradu factum sit (soni, scintillae) */
#define SALTATOR_SALUIT   I
#define SALTATOR_CEPIT    II
#define SALTATOR_MORTUUS IV
#define SALTATOR_VICIT    VIII
#define SALTATOR_STETIT   XVI        /* ad stationem novam */

nomen structura {
    constans SaltatorCampus* campus;          /* vivat dum ludus */
              SaltatorMores  mores;
              SaltatorLusor  lusor;
             SaltatorOculus  oculus;
              CollisioCapsa  capsae[SALTATOR_RES_MAXIMAE];
                        b32  captae[SALTATOR_RES_MAXIMAE];
                        i32  gradus;          /* peracti */
                        i32  statio;          /* index rei a qua
                                               * resurgit */
                        i32 nummi;
                        i32 nummorum;        /* in campo */
                        i32 mortes;
                        b32 vicit;
} SaltatorLudus;

/* ab initio campi */
vacuum
saltator_ludus_incipere (
              SaltatorLudus* ludus,
    constans SaltatorCampus* campus,
     constans SaltatorMores* mores);

/* gradus unus. Post victoriam lusor quiescit. @dimidium: ut
 * saltator_oculus_gradi. Redde: vexilla */
i32
saltator_ludus_gradi (
                SaltatorLudus* ludus,
    constans SaltatorVoluntas* voluntas,
                          f32  dimidium);

/* campum mutatum inter gradus accipere (editio). Prior adhuc vivat.
 * Res per ID agnoscuntur: nummi capti capti manent, statio manet si
 * adhuc adest, aliter initium. Lusor loco manet; si in re solida
 * inclusus est, sursum in locum liberum proximum tollitur (redde
 * VERUM); si solum ei ablatum est, cadit. Ante gradum primum ludus
 * iterum incipit, ut campus ille ab initio fuisset */
b32
saltator_ludus_campum_mutare (
              SaltatorLudus* ludus,
    constans SaltatorCampus* campus);

/* post saltator_ludus_incipere: progressum servatum ponere, lusor a
 * statione resurgit. @captae: per rem campi. @statio extra numerum
 * rerum: ab initio campi */
vacuum
saltator_ludus_restituere (
    SaltatorLudus* ludus,
     constans b32* captae,
              i32  statio,
              i32  gradus,
              i32  mortes);

/* locus rei nunc: medium x et pes (vectores moventur) */
vacuum
saltator_ludus_rei_locus (
    constans SaltatorLudus* ludus,
                       i32  index,
                       f32* x,
                       f32* pes);

/* numerum gradus ponere et vectores ad locum eius ferre, nullo lusore
 * vecto (quaesitio viae, reditus ad statum servatum) */
vacuum
saltator_ludus_gradum_ponere (
    SaltatorLudus* ludus,
              i32  gradus);

/* FNV-1a status totius praeter mores et campum: status aequales
 * sigillum idem habent */
i32
saltator_ludus_sigillum (
    constans SaltatorLudus* ludus);

#endif /* SALTATOR_LUDUS_H */
