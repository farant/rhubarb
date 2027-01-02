/* stelae.h - STELAE: ubi in mundo lapides scripti stent
 *
 * SEDES EX SEMINE (ut castra.h, eaedem cellae): cella quaeque lapidem
 * unum habet aut nullum, ibi ubi viatori aliquid petendum est: ad
 * aquam, in summo colle, in ora silvae, sub castello, ad os antri;
 * si nihil horum, in prato. Praeterea iuxta QUAEQUE castra lapis unus.
 * Locus planus et siccus est, a fronte apertus. Terra ipsa et sedes
 * ceterorum non mutantur: castra iam inventa vitantur.
 *
 * FRONS semper ad +z spectat, unde oculus ambulatoris venit: littera
 * ergo semper legi potest.
 *
 * Quam litteram lapis ferat hic non scitur (stelae_notae.h). Terram
 * solam legit; nihil pingit.
 *
 * USUS (quoque quadro):
 *   stelarum_indicem_incipere(&index, semen);
 *   si (stelarum_indicem_curare(&index, &regio, &castra.index, x, z))
 *       lapides mutati;
 *   s = stela_proxima(&index, x, z);
 */
#ifndef STELAE_H
#define STELAE_H

/* <aedilis corpus="lib/stelae.c"/> */

#include "latina.h"
#include "castra.h"
#include "sors.h"
#include "stelae_notae.h"
#include "terrenum.h"

#define STELARUM_CELLA     CASTRA_CELLA
#define STELARUM_VICINA    CASTRA_VICINA
#define STELAE_CELLAE      II          /* sua et castrorum */

nomen structura {
        f32 x;
        f32 y;             /* pes, in loco humillimo sub saxo */
        f32 z;
StelaeLocus locus;
        s32 cella_x;
        s32 cella_z;
        b32 castrorum;     /* altera cellae: iuxta castra */
        i64 semen;         /* formae saxi; numquam 0 */
} Stela;

nomen structura {
    f32 pars;              /* quot cellae (0 .. 1) lapidem temptent */
    f32 castra;            /* quot castra (0 .. 1) lapidem habeant */
    f32 pampini;           /* quot litterae (0 .. 1) vites caelatas
                            * habeant (lapis_pampinus.h) */
} StelaeMores;

/* quaestio cellae unius per gradus */
nomen structura {
       Sors sors;
        i64 mundi_semen;
        s32 cella_x;
        s32 cella_z;
        f32 imum_x;
        f32 imum_z;
        i32 gradus;
StelaeLocus ordo[STELAE_LOCI];
        b32 castra_adsunt;
     Castra castra;
        b32 arx;
        f32 arx_x;
        f32 arx_z;
        f32 arx_spatium;
      Stela stela;
} StelaeQuaesitio;

nomen enumeratio {
    STELA_QUAERITUR = ZEPHYRUM,
    STELA_INVENTA,
    STELA_NULLA
} StelaeExitus;

nomen structura {
      s32 cella_x;
      s32 cella_z;
      b32 lecta;
      i64 castrorum_semen;     /* castra cum quibus quaesita est; 0:
                                * nulla */
      i32 numerus;
    Stela stelae[STELAE_CELLAE];
} StelaeCella;

nomen structura {
            i64 semen;
    StelaeMores mores;
    StelaeCella cellae[STELARUM_VICINA];
            b32 quaeritur;
            i32 quaesita;
StelaeQuaesitio quaesitio;
} StelaeIndex;

StelaeMores
stelae_mores_ordinarii (vacuum);

/* mores novi: cellae omnes denuo quaerendae. Solis pampinis
 * mutatis cellae manent */
vacuum
stelae_mores_ponere (
             StelaeIndex* index,
    constans StelaeMores* mores);

vacuum
stelarum_indicem_incipere (
    StelaeIndex* index,
            i64  semen);

/* gradus unus circa (x, z). @castra: index eorundem locorum, cuius
 * cella prius lecta esse debet; NIHIL: mundus sine castris. VERUM:
 * lapides alii ac prius adsunt */
b32
stelarum_indicem_curare (
               StelaeIndex* index,
    constans TerrenumRegio* regio,
      constans CastraIndex* castra,
                       f32  x,
                       f32  z);

/* quaestio cellae cum lapidibus eius, ut in filo alio quaeri possit */
nomen structura {
    StelaeQuaesitio quaesitio;
        StelaeMores mores;
                i32 numerus;
              Stela stelae[STELAE_CELLAE];
} StelaeResponsum;

/* responsum quaestioni indicis pendenti (index->quaeritur) parare */
vacuum
stelae_responsum_incipere (
          StelaeResponsum* responsum,
     constans StelaeIndex* index);

/* ad finem: QuaestioFunctio (quaestio_operis.h), 
 * StelaeResponsum */
vacuum
stelae_responsum_quaerere (
                    vacuum* status,
    constans TerrenumRegio* regio);

/* VERUM: cella lapidem habet */
b32
stelae_responsum_ponere (
                 StelaeIndex* index,
    constans StelaeResponsum* responsum);

b32
stelarum_index_quietus (
    constans StelaeIndex* index);

/* ex lectis, aut NIHIL */
constans Stela*
stela_proxima (
    constans StelaeIndex* index,
                     f32  x,
                     f32  z);

/* lapis cellae sine memoria. @castra: cellae eiusdem, aut NIHIL */
b32
stela_cellae (
                       i64  semen,
               StelaeMores  mores,
    constans TerrenumRegio* regio,
           constans Castra* castra,
                       s32  cella_x,
                       s32  cella_z,
                     Stela* stela);

/* lapis iuxta castra. FALSUM: locus aptus deest */
b32
stela_castrorum (
    constans TerrenumRegio* regio,
           constans Castra* castra,
                       s32  cella_x,
                       s32  cella_z,
                     Stela* stela);

vacuum
stelae_quaestionem_incipere (
    StelaeQuaesitio* q,
                i64  semen,
        StelaeMores  mores,
    constans Castra* castra,
                s32  cella_x,
                s32  cella_z);

StelaeExitus
stelae_quaestionem_gradui (
           StelaeQuaesitio* q,
    constans TerrenumRegio* regio);

/* saxum hic stare potest, et a fronte (+z) oculo spatium est? @y: pes */
b32
stelae_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* y);

#endif /* STELAE_H */
