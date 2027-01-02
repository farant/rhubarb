/* incola_fabrica.h - FABRICA INCOLARUM: superficies in articulis, quae
 * texturam suam ipsae pingunt
 *
 * Statua ex superficiebus fit. Superficies est cancellus punctorum
 * (ordines, columnae); in tabula communi regionem suam accipit, ad
 * densitatem unam explicatam, et pictor quidque texellum ex LOCO eius
 * in corpore et ex texello ipso colorat. Sic larva meles trans calvam
 * et rostrum sine sutura currit, et tela ubique eiusdem grani est.
 *
 * Figura tota materiam UNAM et tabulam UNAM habet: pictio una per
 * articulum. Genera LUCENTIA (incola_fabrica_lucere) materiam alteram
 * habent, quae lumen suum dat: pictio altera articulis eis solis.
 * Articuli nodi nudi sunt (statua.h: pelles nullae).
 *
 * Puncta in spatio FIGURAE stantis scribuntur; fabrica ea in spatium
 * articuli redigit. Rotatio quietis articuli postea additur: figura
 * scribitur bracchiis pendentibus.
 */
#ifndef INCOLA_FABRICA_H
#define INCOLA_FABRICA_H

/* <aedilis corpus="lib/incola_fabrica.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

#define INCOLA_ORDINES_MAXIMI    XVI
#define INCOLA_COLUMNAE_MAXIMAE  XL
#define INCOLA_ARTICULI_MAXIMI   XLVIII
#define INCOLA_DENSITAS          44.0f  /* texella per unitatem */

nomen structura IncolaFabrica IncolaFabrica;

/* anulus: centrum + u sin(a) + v cos(a); dentes: columnae impares
 * tanto (pars radii) extant */
nomen structura {
    StereometriaVector centrum;
    StereometriaVector u;
    StereometriaVector v;
                   f32 dentes;
} IncolaAnulus;

/* texellum pingendum */
nomen structura {
    StereometriaVector locus;     /* in spatio figurae */
                   s32 x;         /* a medio regionis; - sinistrorsum */
                   s32 y;         /* a summo regionis */
                   s32 latitudo;  /* ordinis huius, in texellis */
                   s32 altitudo;  /* regionis */
       constans vacuum* notae;    /* incola_fabrica_notare; aut NIHIL */
} IncolaTexellum;

/* @rgb: III octeti scribendi */
nomen vacuum (*IncolaPictor)(
                    constans vacuum* ctx,
                               i32  genus,
          constans IncolaTexellum* texellum,
                               i8* rgb);

/* punctum corporis communis ad corpus figurae trahit */
nomen StereometriaVector (*IncolaDeformator)(
       constans vacuum* ctx,
                   s32  articulus,
    StereometriaVector  punctum);

/* regio tabulae iam picta, a superficie simili iterum adhibenda;
 * memset ZEPHYRUM = nondum picta */
nomen structura {
    i32 x;
    i32 y;
    i32 latitudo;
    i32 altitudo;
} IncolaRegio;

/* cancellus: puncta[ordo][columna]; centra dicunt ubi INTUS sit */
nomen structura {
    StereometriaVector puncta[INCOLA_ORDINES_MAXIMI]
                             [INCOLA_COLUMNAE_MAXIMAE];
    StereometriaVector centra[INCOLA_ORDINES_MAXIMI];
                   i32 ordines;
                   i32 columnae;
} IncolaCancellus;

/* Redde: NIHIL si memoria deest */
IncolaFabrica*
incola_fabrica_creare (
             Piscina* piscina,
        IncolaPictor  pictor,
     constans vacuum* ctx);

/* eadem spatio minore, incolis et instrumentis: memoria fabricae in
 * @piscina manet, et oppidum multas figuras simul tenet */
IncolaFabrica*
incola_fabrica_parvam_creare (
             Piscina* piscina,
        IncolaPictor  pictor,
     constans vacuum* ctx);

/* genera picturae @genus et ultra LUCENT: materia emissiva, tabula
 * eadem. Ante superficies vocetur; sine hoc nihil lucet; pictor novus
 * (incola_fabrica_pictorem_ponere) id finit */
vacuum
incola_fabrica_lucere (
    IncolaFabrica* f,
              i32  genus);

/* quae pars pictori suo dicit, etiam si pictor tinctus interest: in
 * texello quoque abhinc picto. Vivat dum pars fit */
vacuum
incola_fabrica_notare (
       IncolaFabrica* f,
     constans vacuum* notae);

/* cardo articuli iam additi, a parte quae alium vult */
vacuum
incola_fabrica_cardinem_ponere (
         IncolaFabrica* f,
                   s32  articulus,
    StereometriaVector  locus);

/* Articuli et superficies abhinc additae per @deformatorem trahuntur;
 * pictor locum communem videt, textura ad densitatem suam fit. NIHIL:
 * ut scriptae sunt */
vacuum
incola_fabrica_deformare (
           IncolaFabrica* f,
        IncolaDeformator  deformator,
         constans vacuum* ctx);

/* superficies abhinc additae @densitas texella per unitatem habent;
 * INCOLA_DENSITAS = ut ab initio. Tela subtilis duplum poscit. Regio
 * communis in una densitate maneat */
vacuum
incola_fabrica_densare (
    IncolaFabrica* f,
              f32  densitas);

/* superficies abhinc additas @pictor pingit */
vacuum
incola_fabrica_pictorem_ponere (
       IncolaFabrica* f,
        IncolaPictor  pictor,
     constans vacuum* ctx);

/* @parens: -I radix; articulus posterior licet (tibia post pedem
 * numerata). @locus: cardo in spatio figurae. Redde: index */
s32
incola_fabrica_articulus (
             IncolaFabrica* f,
        constans character* titulus,
                       s32  parens,
        StereometriaVector  locus,
     StereometriaQuaternio  rotatio);

/* @regio: NIHIL = propria. Nondum picta: pingitur et servatur; aliter
 * eadem texella iterum adhibentur */
vacuum
incola_fabrica_cancellum (
                 IncolaFabrica* f,
                           s32  articulus,
                           i32  genus,
      constans IncolaCancellus* cancellus,
                   IncolaRegio* regio);

/* superficies per anulos ab angulo_a ad angulum_b (gradus; 0 = v,
 * 90 = u) */
vacuum
incola_fabrica_anulos (
                 IncolaFabrica* f,
                           s32  articulus,
                           i32  genus,
         constans IncolaAnulus* anuli,
                           i32  numerus,
                           i32  latera,
                           f32  angulus_a,
                           f32  angulus_b,
                   IncolaRegio* regio);

/* capsa: axes dimidii; facies sex, frons (+w) @genus_frontis */
vacuum
incola_fabrica_capsam (
            IncolaFabrica* f,
                      s32  articulus,
                      i32  genus,
                      i32  genus_frontis,
       StereometriaVector  centrum,
       StereometriaVector  u,
       StereometriaVector  v,
       StereometriaVector  w);

/* ellipsois polis secundum v; textura media ad +w */
vacuum
incola_fabrica_globum (
            IncolaFabrica* f,
                      s32  articulus,
                      i32  genus,
       StereometriaVector  centrum,
       StereometriaVector  u,
       StereometriaVector  v,
       StereometriaVector  w,
                      i32  latera,
              IncolaRegio* regio);

/* Nodi ordine articulorum. Mensurae per @scalam ducuntur. Redde: NIHIL
 * si
 * tabula aut memoria defecit */
Statua*
incola_fabrica_finire (
                  IncolaFabrica* f,
                            f32  scala);

#endif /* INCOLA_FABRICA_H */
