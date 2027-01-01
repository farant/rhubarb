/* castra.h - CASTRA MERCATORUM IN MUNDO: ubi mercator vagus tentorium
 * ponat
 *
 * SEDES EX SEMINE (ut antrum.h, nidi.h): mundus in cellas quadratas
 * dividitur, quarum quaeque castra una habet aut nulla. Mercator ibi
 * considit ubi homines transeunt: sub castello, ante os antri, in ripa
 * lacus; rarius in prato aperto. Locus semper planus, siccus, sine
 * arbore et saxo est. Semen idem, castra eadem, quocumque ordine
 * rogentur: castella ergo hic ex semine quaeruntur, non ex formis quas
 * regio nunc fert.
 *
 * Cella examinanda pretiosa est (circa X ms): castra_indicem_curare
 * gradum UNUM quaestionis per vocatum facit, cellam proximam primum.
 * Terram solam legit; nihil pingit.
 *
 * USUS (quoque quadro):
 *   castra_indicem_incipere(&index, semen);
 *   si (castra_indicem_curare(&index, &regio, x, z)) castra mutata;
 *   c = castra_proxima(&index, x, z);
 */
#ifndef CASTRA_H
#define CASTRA_H

/* <aedilis corpus="lib/castra.c"/> */

#include "latina.h"
#include "sors.h"
#include "terrenum.h"

/* dimidium cellae castellorum: castra intra cellam unam castelli */
#define CASTRA_CELLA       256.0f
#define CASTRA_VICINA      IX        /* III x III cellae */
#define CASTRA_RADIUS      4.5f      /* area plana */

nomen enumeratio {
    CASTRA_AD_CASTELLUM = ZEPHYRUM,
    CASTRA_AD_ANTRUM,
    CASTRA_AD_LACUM,
    CASTRA_IN_PRATO,
    CASTRA_GENERA
} CastraGenus;

nomen structura {
            f32 x;           /* medium areae */
            f32 y;
            f32 z;
            f32 frons_x;     /* quo tentorium spectet, longitudo I */
            f32 frons_z;
    CastraGenus genus;
            i64 semen;       /* castrorum; numquam 0 */
} Castra;

nomen structura {
    f32 pars;       /* quot cellae (0 .. 1) omnino temptent */
    f32 prata;      /* quot earum quae nihil insigne habent in prato
                     * castra ferant */
} CastraMores;

/* quaestio cellae unius per gradus */
nomen structura {
      Sors sors;
       i64 antrorum_semen;
       b32 prato_licet;
       f32 imum_x;          /* angulus cellae */
       f32 imum_z;
       s32 cella_x;
       s32 cella_z;
       i32 gradus;
       i32 primum;          /* antrum an lacus prius temptetur */
       b32 arx;             /* castellum in vicinia */
       f32 arx_x;
       f32 arx_z;
       f32 arx_spatium;     /* terra a castello mutata */
    Castra castra;
} CastraQuaesitio;

nomen enumeratio {
    CASTRA_QUAERUNTUR = ZEPHYRUM,
    CASTRA_INVENTA,
    CASTRA_NULLA
} CastraExitus;

nomen structura {
       s32 cella_x;
       s32 cella_z;
       b32 lecta;
       b32 adsunt;
    Castra castra;
} CastraCella;

nomen structura {
            i64 semen;
    CastraMores mores;
    CastraCella cellae[CASTRA_VICINA];
            b32 quaeritur;
            i32 quaesita;             /* index cellae */
CastraQuaesitio quaesitio;
} CastraIndex;

CastraMores
castra_mores_ordinarii (vacuum);

/* mores novi: cellae omnes denuo quaerendae. Iidem: nihil fit */
vacuum
castra_mores_ponere (
             CastraIndex* index,
    constans CastraMores* mores);

vacuum
castra_indicem_incipere (
    CastraIndex* index,
            i64  semen);

/* gradus unus quaestionis circa (x, z). VERUM: castra nova
 * adsunt, aut priora discesserunt */
b32
castra_indicem_curare (
               CastraIndex* index,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* quaestio cellae et exitus eius, ut in filo alio quaeri possit */
nomen structura {
    CastraQuaesitio quaesitio;
       CastraExitus exitus;
} CastraResponsum;

/* ad finem: QuaestioFunctio (quaestio_operis.h), 
 * CastraResponsum */
vacuum
castra_responsum_quaerere (
                    vacuum* status,
    constans TerrenumRegio* regio);

/* responsum quaestionis quae in indice pendet ponere (index->quaeritur).
 * VERUM: castra nova adsunt */
b32
castra_responsum_ponere (
                 CastraIndex* index,
    constans CastraResponsum* responsum);

/* cellae vicinae omnes iam lectae */
b32
castra_index_quietus (
    constans CastraIndex* index);

/* castra proxima ex lectis, aut NIHIL */
constans Castra*
castra_proxima (
    constans CastraIndex* index,
                     f32  x,
                     f32  z);

/* castra cellae datae, sine memoria. FALSUM: nulla */
b32
castra_cellae (
                               i64  semen,
                       CastraMores  mores,
            constans TerrenumRegio* regio,
                               s32  cella_x,
                               s32  cella_z,
                            Castra* castra);

/* idem per gradus: incipere, deinde gradui donec CASTRA_QUAERUNTUR non
 * iam redditur */
vacuum
castra_quaestionem_incipere (
            CastraQuaesitio* q,
                        i64  semen,
                CastraMores  mores,
                        s32  cella_x,
                        s32  cella_z);

CastraExitus
castra_quaestionem_gradui (
            CastraQuaesitio* q,
     constans TerrenumRegio* regio);

/* area circa punctum plana, sicca, vacua? */
b32
castra_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

#endif /* CASTRA_H */
