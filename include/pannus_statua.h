/* pannus_statua.h - partes statuae rigidae in pannum (pannus.h) versae
 *
 * Nodi dati (laciniae, pallium) e statua finita leguntur: superficies
 * eorum circa axem corporis secatur et rete fit, plaga una per nodum;
 * vertex quisque reti alligatur. Statua ipsa non mutatur: qui pannum
 * non petit partes rigidas videt ut antea. In quiete vertices ibidem
 * sunt ubi in statua fuerunt.
 *
 * Pannus alia Statua est, quae vertices quoque quadro mutat: in scaena
 * iuxta figuram locatur. Quaeque figura suam habeat.
 *
 * USUS, quoque quadro, posituram totam secutus:
 *   pannus_statua_gradi(p, figura.matrices, &figura.locatio, ventus, dt);
 *   pannus_statua_innixum_ponere(p, matrices, &figura.locatio);
 *   pannus_statua_celare(p, matrices);      partes rigidae evanescunt
 *   pannus_statua_locare(p, &locata);       in indicem scaenae
 *   statua_pictrix_renovare(sp, locata.statua);
 */
#ifndef PANNUS_STATUA_H
#define PANNUS_STATUA_H

/* <aedilis corpus="lib/pannus_statua.c"/> */

#include "latina.h"
#include "pannus.h"
#include "piscina.h"
#include "statua.h"
#include "statua_pictura.h"
#include "stereometria.h"

#define PANNUS_NODI_MAXIMI  V

/* omnia in spatio statuae quiescentis */
nomen structura {
              i32 nodus;       /* os quod membrum fert */
    PannusMembrum forma;
              i32 sola;        /* I + index nodi quem solum tangit; 0:
                                * omnes */
} PannusStatuaMembrum;

/* res rigida (pera) quae in panno iacet: pannus tumens eam foras
 * pellit, ne per eam exstet. Rectangulum: facies quae pannum tangit */
nomen structura {
                   i32 nodus;
    StereometriaVector medium;
    StereometriaVector foras;       /* longitudo I */
                   f32 dimidia_alta;     /* secundum y */
                   f32 dimidia_lata;     /* secundum horizontem */
                   f32 limes;       /* pellitur non ultra; 0: nihil
                                     * innititur */
} PannusStatuaInnixum;

nomen structura {
                          i32  nodi[PANNUS_NODI_MAXIMI];
                          i32  nodorum;
                          i32  sedes;      /* os unde pannus pendet */
                          i32  ordines;
                          i32  columnae;
           StereometriaVector  medium;     /* axis (y neglegitur) */
                          f32  sutura;     /* vide PannusForma */
    constans PannusStatuaMembrum* membra;
                          i32  membrorum;
          PannusStatuaInnixum  innixum;
                          b32  humi;       /* vestis longa: ora infra
                                            * plantas non cadit */
                          b32 tubi;       /* nodus quisque tubus clausus est
                                            * cum axe suo (braca); medium
                                            * neglegitur */
                          i32 superius[PANNUS_NODI_MAXIMI];
                          i32 inferius[PANNUS_NODI_MAXIMI];
                                           /* tubi: membra (indices) quae
                                            * supra et infra flexum
                                            * sequitur */
                          f32 flexus;     /* altitudo genus */
                          f32 coxa;       /* altitudo coxae: supra eam
                                            * tubi sedem sequuntur */
                          f32 lenitas;    /* quanta altitudine circa
                                            * flexum misceantur */
                  PannusMores  mores;
  constans StereometriaVector* retia[PANNUS_NODI_MAXIMI];
                                   /* ordines x columnae puncta quietis ipsa
                                    * data, ut secta essent (angulo
                                    * crescente): plaga quae et in solo iacet
                                    * (syrma) altitudine secari non potest;
                                    * NIHIL: secatur */
 constans StereometriaVector* pendentia[PANNUS_NODI_MAXIMI];
                                   /* retis eiusdem quies altera, ubi solum
                                    * deest aut corpus prostratum est;
                                    * NIHIL: eadem */
                          f32 vagationes[PANNUS_NODI_MAXIMI];
                                           /* quoties vagatio; 0: I */
                 constans f32* iacentes;   /* vide PannusForma */
                          b32  consuta;     /* item */
                          f32  margo_soli;  /* unitates; 0: ordinaria */
} PannusStatuaForma;

nomen structura PannusStatua PannusStatua;

/* NIHIL: nodi sine superficie, forma prava, memoria deficit. Ordo
 * summus et imus totam latitudinem habeant: res addita (filum, lorum)
 * supra pannum aut infra eum ne exstet */
PannusStatua*
pannus_statua_creare (
                       Piscina* piscina,
               constans Statua* statua,
    constans PannusStatuaForma* forma);

/* @matrices: positura figurae (statua_positura et sequentia) */
vacuum
pannus_statua_gradi (
                   PannusStatua* p,
    constans StereometriaMatrix* matrices,
    constans StereometriaMatrix* locatio,
             StereometriaVector  ventus,
                            f32  dt);

/* figura solum non tangit (scandit, volat): syrma recta pendet, et
 * infra plantas. Manet donec mutetur */
vacuum
pannus_statua_suspendere (
    PannusStatua* p,
             b32  suspensa);

vacuum
pannus_statua_quiescere (
    PannusStatua* p);

/* rem innixam in @matrices movet; post pannus_statua_gradi, cum
 * @locatio eadem. Sine re innixa nihil */
vacuum
pannus_statua_innixum_ponere (
            constans PannusStatua* p,
               StereometriaMatrix* matrices,
      constans StereometriaMatrix* locatio);

/* colores sumit ex @tincta: figura eadem cum materiis aliis (percussa,
 * spectrum). Vivat dum vestis pingitur */
vacuum
pannus_statua_tingere (
       PannusStatua* p,
    constans Statua* tincta);

/* partes rigidae in punctum contrahuntur; post pannus_statua_gradi */
vacuum
pannus_statua_celare (
    constans PannusStatua* p,
       StereometriaMatrix* matrices);

vacuum
pannus_statua_locare (
    constans PannusStatua* p,
             StatuaLocata* locata);

constans Pannus*
pannus_statua_pannus (
    constans PannusStatua* p);

/* quam alte pannus nunc in membra intret (pannus_penetratio) */
f32
pannus_statua_penetratio (
    constans PannusStatua* p);

#endif /* PANNUS_STATUA_H */
