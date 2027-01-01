/* ambulator_corvi.h - CORVI SUPRA ORA ANTRORUM: ubi corvi gyrant, ibi
 * hypogeum est, et ex longinquo videntur
 *
 * Grex unus supra quodque os (antrum.h), nusquam alibi: corvi numquam
 * mentiuntur. Ora prope personam ex indice portarum ipso sumuntur
 * (ambulator_antra.h); ulteriora, quorum portae nondum pinguntur, hic
 * ex eodem semine quaeruntur, pars cellae per vocatum. Si ambo
 * dissentiunt, index portarum vincit.
 *
 * DUCES (corvi_duces.h): interdum ab ore proximo pauci evolant, super
 * personam transeunt et ad os praeeunt. VOX LONGINQUA: grex proximus
 * interdum longe auditur, a parte vera, sed quasi propior: clamor
 * mundi ultra LXX unitates taceret.
 *
 * Interdiu et vespere gyrant pauci sedentibus; nocte omnes in porta
 * et ante eam sedent.
 *
 * USUS:
 *   ambulator_corvi_incipere(&a, piscina, semen);
 *   quoque quadro:
 *     ambulator_corvi_curare(&a, &regio, &antra.antra, x, z);
 *     ambulator_corvi_gradui(&a, &mores, x, z, hora, secundae);
 *     ambulator_corvi_oculum_ponere(&a, oculus);
 *     ambulator_corvi_locare(&a, &mores, oculus, index);
 *     dum (ambulator_corvi_vocem_haurire(&a, &x, &z)) sonus;
 */
#ifndef AMBULATOR_CORVI_H
#define AMBULATOR_CORVI_H

/* <aedilis corpus="lib/ambulator_corvi.c"/> */

#include "latina.h"
#include "antrum.h"
#include "castella_loca.h"
#include "constitutio.h"
#include "corvi.h"
#include "corvi_duces.h"
#include "corvi_pictura.h"
#include "piscina.h"
#include "statua_locatae.h"
#include "stereometria.h"
#include "quaestio_operis.h"
#include "terrenum.h"

#define AMBULATOR_CORVI_LATUS   XI     /* cellae antrorum, impar */
#define AMBULATOR_CORVI_CELLAE  (AMBULATOR_CORVI_LATUS \
                                 * AMBULATOR_CORVI_LATUS)
#define AMBULATOR_CORVI_GREGES  XXIV
#define AMBULATOR_CORVI_LOCATAE (AMBULATOR_CORVI_GREGES * CORVI_MAXIMI \
                                 + CORVI_DUCES)

nomen structura {
    CorviMores grex;
           f32 conspectus;     /* ora hinc propiora greges habent */
           f32 amplificatio;   /* quantum corvus procul crescat */
           f32 ductus;         /* os hinc propius: duces veniunt */
           f32 ductus_mora;    /* secundae inter duces */
} AmbulatorCorviMores;

nomen structura {
      b32 vivit;
      i64 semen;               /* hypogei: cuius oris */
    Corvi corvi;
} AmbulatorGrexCorvorum;

nomen structura {
                       b32 valet;
                       i64 semen;
               AntrumCella cellae[AMBULATOR_CORVI_CELLAE];
            AntrumQuaestio quaestio;
            QuaestioOperis opus;
                       b32 quaeritur;
    /* castella ex semine: loca ab itinere non pendent (aut NIHIL:
     * regio data ipsa) */
              CastellaLoca* sedes;
     AmbulatorGrexCorvorum  greges[AMBULATOR_CORVI_GREGES];
              CorviPictura  pictura;
                CorviMores  prior;    /* mutati: greges renascuntur */
                CorviDuces  duces;
                       f32  ducum_mora;
                       i32  ducum_ordo;
                       b32  ducum_clamor;    /* iam clamaverunt */
                      Sors  sors;
                       f32  vocis_mora;  /* vox gregis longinqui */
                       b32  vox;
                CorviLocus  vox_loci;
    constans TerrenumRegio* regio;
                CorviLocus  oculus;
                       b32  oculus_notus;
} AmbulatorCorvi;

AmbulatorCorviMores
ambulator_corvi_mores_ordinarii (vacuum);

/* modulum "corvi" instituere et @mores (ordinarios) ligare */
b32
ambulator_corvi_constitutio_instituere (
            Constitutio* tabula,
    AmbulatorCorviMores* mores,
       ConstitutioCausa* causa);

/* FALSUM: memoria deest, corvi nulli */
b32
ambulator_corvi_incipere (
    AmbulatorCorvi* a,
           Piscina* piscina,
               i64  semen);

/* ora circa (x, z) cognoscere: ex @portis gratis, ulteriora per
 * partes, @puncta puncta per vocatum. VERUM: cellae adhuc desunt */
b32
ambulator_corvi_curare (
            AmbulatorCorvi* a,
    constans TerrenumRegio* regio,
            constans Antra* portae,
                       f32  x,
                       f32  z,
                       i32  puncta);

/* @hora: 0 .. XXIV; negativa: dies. VERUM: corvi adsunt */
b32
ambulator_corvi_gradui (
                  AmbulatorCorvi* a,
    constans AmbulatorCorviMores* mores,
                             f32  x,
                             f32  z,
                             f32  hora,
                             f32  secundae);

/* quoque quadro ante _locare: oculus huius picturae. Aves volantes
 * statim ab eo recedunt et post eum declinant */
vacuum
ambulator_corvi_oculum_ponere (
        AmbulatorCorvi* a,
    StereometriaVector  oculus);

vacuum
ambulator_corvi_locare (
          constans AmbulatorCorvi* a,
     constans AmbulatorCorviMores* mores,
               StereometriaVector  oculus,
                    StatuaLocatae* index);

b32
ambulator_corvi_vocem_haurire (
    AmbulatorCorvi* a,
               f32* x,
               f32* z);

i32
ambulator_corvi_greges (
    constans AmbulatorCorvi* a);

#endif /* AMBULATOR_CORVI_H */
