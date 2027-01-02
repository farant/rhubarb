/* ambulator_pernox.h - CASTRA LUSORIS: quaestio, locus ad focum,
 * oculus, asseclae circa ignem
 *
 * pernox.h dicit quando quid fiat; hic additur quod mundus poscit:
 * ubi focus et oculus stent, quis circa ignem sit, tabella quaestionis.
 * Horam, dies, servatum vocans mutat (PERNOX_MANE_FIT).
 *
 * LOCUS: persona non movetur, vertitur solum ad focum. Octo partes et
 * quattuor oculi temptantur; locus sine solo aequo recusatur, ergo ante
 * quaestionem quaerendus est.
 *
 * USUS:
 *   ambulator_pernoctem_creare(&a, piscina);
 *   si (ambulator_pernoctis_locum_quaerere(&a, solum, x, y, z, facies))
 *       ambulator_pernoctem_rogare(&a, per_moderamen);
 *   dum tenet: ambulator_pernoctem_clavis, _notitia
 *   quoque quadro: eventum = ambulator_pernoctem_agere(&a, hora, ms);
 *   dum sedet: ambulator_pernoctem_locare, _oculum
 *   post scaenam: ambulator_pernoctem_pingere(&a, pictrix);
 */
#ifndef AMBULATOR_PERNOX_H
#define AMBULATOR_PERNOX_H

/* <aedilis corpus="lib/ambulator_pernox.c"/> */

#include "latina.h"
#include "asseclae_pictura.h"
#include "eventus.h"
#include "mercator_pictura.h"
#include "moderamen.h"
#include "mundus_solum.h"
#include "peculium.h"
#include "pictrix.h"
#include "piscina.h"
#include "statua.h"
#include "statua_locatae.h"
#include "statua_pictrix.h"
#include "statua_pictura.h"
#include "tabula_pixelorum.h"
#include "pernox.h"

nomen structura {
                Piscina* piscina;
        TabulaPixelorum* tabula;
                 Pernox  pernox;
        MercatorPictura  focus;
                    b32  focus_valet;
    /* locus */
                    f32 x;            /* persona */
                    f32 y;
                    f32 z;
                    f32 facies;       /* gradus, ad focum */
     StereometriaVector foci_locus;
     StereometriaVector oculi_locus;
                Assecla asseclae[ASSECLAE_MAXIMUS];
    /* positura personae: matrices propriae, quia mundus stat */
        constans Statua* statua;
     StereometriaMatrix* matrices;
                    i32  matricum;     /* capacitas */
                    s32  cyclus;       /* "sit", aliter "idle"; -1 */
                    b32  sedet;        /* cyclum "sit" habet */
                    f32  mundi;        /* secundae: flammae, cycli */
    /* quaestio */
                    b32 per_moderamen;
                    b32 per_digitum;   /* vocans ponit */
                    b32 baculus_tentus;
                    i32 bullae;
                    b32 confirmata;
                    b32 mus_visus;    /* cursor latet: motus valet */
                    s32 mus_x;
} AmbulatorPernox;

b32
ambulator_pernoctem_creare (
     AmbulatorPernox* a,
             Piscina* piscina);

/* FALSUM: circa (x, z) solum aequum foco et oculo deest */
b32
ambulator_pernoctis_locum_quaerere (
         AmbulatorPernox* a,
    constans MundusSolum* solum,
                     f32  x,
                     f32  y,
                     f32  z,
                     f32  facies);

vacuum
ambulator_pernoctem_rogare (
     AmbulatorPernox* a,
                 b32  per_moderamen);

/* quaestio aut scaena: mundus stat, claves huc veniunt. Mane iam
 * liberum est */
b32
ambulator_pernox_tenet (
    constans AmbulatorPernox* a);

/* persona ad focum est: oculus, hora, locatae hinc */
b32
ambulator_pernox_sedet (
    constans AmbulatorPernox* a);

vacuum
ambulator_pernoctem_clavis (
     AmbulatorPernox* a,
    constans Eventus* eventus);

vacuum
ambulator_pernoctem_notitia (
              AmbulatorPernox* a,
    constans ModeramenNotitia* notitia);

/* @hora mundi, nota si modo confirmatur */
PernoxEventum
ambulator_pernoctem_agere (
     AmbulatorPernox* a,
                 f32  hora,
                 s64  ms);

/* persona sedens (aut stans spirans) in @locata, quae personae est */
vacuum
ambulator_pernoctis_personam (
     AmbulatorPernox* a,
        StatuaLocata* locata);

/* focus et asseclae; @peculium: quae asseclae sint */
vacuum
ambulator_pernoctem_locare (
      AmbulatorPernox* a,
    constans Peculium* peculium,
      AsseclaePictura* asseclae,
        StatuaLocatae* index);

/* locum, gyrum, inclinationem, campum; lux manet */
vacuum
ambulator_pernoctis_oculum (
     constans AmbulatorPernox* a,
                 StatuaOculus* oculus);

/* herbam et flores ex foco excidere; persona ad focum non est: nihil */
vacuum
ambulator_pernoctis_lucem (
     constans AmbulatorPernox* a,
             StatuaPictrixLux* lux);

/* quaestio sola; velum (a.pernox.velum) vocans suo pingit, quia
 * tabula parva schirmum totum non semper tegit */
vacuum
ambulator_pernoctem_pingere (
     AmbulatorPernox* a,
             Pictrix* pictrix);

#endif /* AMBULATOR_PERNOX_H */
