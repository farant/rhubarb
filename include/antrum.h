/* antrum.h - ANTRA: ubi in rupibus mundi os speluncae pateat, unde in
 * hypogeum descenditur
 *
 * SEDES EX SEMINE (ut nidi.h): mundus in cellas quadratas dividitur;
 * cella quaeque os unum habet aut nullum. Locus: solum planum et
 * siccum, a fronte apertum, a tergo paries praeruptus. Semen idem,
 * antra eadem, quocumque ordine rogentur; et os idem semper in
 * hypogeum idem ducit (Antrum.semen).
 *
 * Cella examinanda multa puncta terrae rogat: antra_curare unam per
 * vocatum examinat, proximam primum, et cellas vicinas meminit. Terram
 * solam legit; nihil pingit.
 *
 * USUS (quoque quadro):
 *   antra_incipere(&antra, semen);
 *   si (antra_curare(&antra, &regio, x, z)) antra mutata;
 *   os = antra_proximum(&antra, x, z);
 */
#ifndef ANTRUM_H
#define ANTRUM_H

/* <aedilis corpus="lib/antrum.c"/> */

#include "latina.h"
#include "sors.h"
#include "terrenum.h"

#define ANTRUM_CELLA       160.0f
#define ANTRA_VICINA       XXV       /* V x V cellae circa personam */

/* spatium oris: porta cum lateribus suis hoc tegit */
#define ANTRUM_DIMIDIUM    3.0f      /* a medio ad latus */

nomen structura {
    f32 x;           /* limen medium */
    f32 y;
    f32 z;
    f32 foras_x;     /* directio a rupe, longitudo I */
    f32 foras_z;
    i64 semen;       /* hypogei; numquam 0 */
} Antrum;

nomen structura {
       s32 cella_x;
       s32 cella_z;
       b32 lecta;      /* cella iam examinata */
       b32 patet;      /* os habet */
    Antrum os;
} AntrumCella;

nomen structura {
            i64 semen;
            f32 pars;                  /* 0 .. 1: quot cellae os
                                        * temptent */
    AntrumCella cellae[ANTRA_VICINA];
} Antra;

/* cella una per partes quaesita, ne quadrum moretur */
nomen structura {
      Sors sors;
       s32 cella_x;
       s32 cella_z;
       i32 tentata;    /* puncta iam examinata */
       f32 optimum;
       b32 finita;
       b32 patet;      /* valet cum finita est */
    Antrum os;
} AntrumQuaestio;

vacuum
antra_incipere (
    Antra* a,
      i64  semen);

/* cella quam antra_curare nunc examinaret. FALSUM: omnes lectae */
b32
antra_cellam_petere (
    constans Antra* a,
               f32  x,
               f32  z,
               s32* cella_x,
               s32* cella_z);

/* cellam unam nondum lectam circa (x, z) examinare; longinquae
 * obliviscuntur. VERUM: os novum patet */
b32
antra_curare (
                     Antra* a,
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* quaestionem FINITAM cellae memoriae mandare, ut antra_curare eam
 * legisset: sic cella per quadra multa examinari potest. VERUM: os
 * patet */
b32
antra_responsum_ponere (
                      Antra* a,
    constans AntrumQuaestio* q);

/* cellae vicinae omnes iam lectae */
b32
antra_quieta (
    constans Antra* a);

/* cellae omnes quas quadratum circa (x, z), @radius in quamque partem,
 * tangit iam lectae sunt: os novum ibi iam non apparebit */
b32
antra_circa_nota (
    constans Antra* a,
               f32  x,
               f32  z,
               f32  radius);

/* os proximum ex lectis, aut NIHIL */
constans Antrum*
antra_proximum (
    constans Antra* a,
               f32  x,
               f32  z);

/* os cellae datae, sine memoria. FALSUM: nullum */
b32
antrum_cellae (
                       i64  semen,
                       f32  pars,
    constans TerrenumRegio* regio,
                       s32  cella_x,
                       s32  cella_z,
                    Antrum* os);

/* eadem ac antrum_cellae, sed per gradus: ad summum @puncta puncta, et
 * post quodque aptum (cuius vicini quaeruntur) gradus finitur */
vacuum
antrum_quaestionem_incipere (
    AntrumQuaestio* q,
               i64  semen,
               f32  pars,
               s32  cella_x,
               s32  cella_z);

/* VERUM: finita */
b32
antrum_quaestionem_gradui (
            AntrumQuaestio* q,
    constans TerrenumRegio* regio,
                       i32  puncta);

/* eadem ad finem: QuaestioFunctio,  AntrumQuaestio */
vacuum
antrum_quaestionem_finire (
                    vacuum* status,
    constans TerrenumRegio* regio);

/* quantum locus ori conveniat, tergo versus (-foras); 0: non aptus */
f32
antrum_locus_aptus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  foras_x,
                       f32  foras_z);

/* via libera ab ore foras, quam rupes vestitae vacuam servant */
vacuum
antrum_apertura (
      constans Antrum* os,
     TerrenumApertura* apertura);

#endif /* ANTRUM_H */
