/* terrenum.h - Solum generatum mundi (project-specs/terrenum-spec.md)
 *
 * ADUMBRATIO (gradus I consilii): functio altitudinis, larvae
 * (silva, saxetum) et res sparsae, omnia ex SEMINE et LOCO pura.
 * Nulla memoria, nullus status: quaeque functio idem pro eodem
 * semine et loco reddit, quocumque ordine vocatur (consilium T3).
 *
 * NIHIL STABILE EST: dum imagines cum Frano spectantur, numeri et
 * strata libere mutantur; idem semen cras aliam terram dare potest.
 *
 * Unitates: unitates mundi (stereometria); x ad orientem, z ad
 * meridiem, altitudo sursum.
 *
 * USUS:
 *   TerrenumRegio r = terrenum_regio(VII, TERRENUM_PLAGA_PINETUM);
 *   f32 h = terrenum_altitudo(&r, 100.0f, 40.0f);
 */
/* <aedilis corpus="lib/terrenum.c"/> */
#ifndef TERRENUM_H
#define TERRENUM_H

#include "latina.h"

/* latus cellae in qua una res sparsa nasci potest */
#define TERRENUM_CELLA 2.5f

/* quot plagae minores una regio habere potest */
#define TERRENUM_MINORES_MAXIMAE IV

/* plagae: quaeque formulam regionis totius eligit (consilium T8) */
enumeratio {
    TERRENUM_PLAGA_PINETUM = 0,   /* terra alta pinorum */
    TERRENUM_PLAGA_PALUS,         /* palus plana */
    TERRENUM_PLAGAE_NUMERUS
};

/* genera arborum */
enumeratio {
    TERRENUM_ARBOR_PINUS = 0,
    TERRENUM_ARBOR_LATA           /* arbor foliis latis */
};

nomen structura {
    f32 harena[III];       /* iuxta aquam */
    f32 gramen[III];       /* terra humilis */
    f32 pratum[III];       /* terra media */
    f32 siccum[III];       /* terra alta */
    f32 saxum[III];        /* clivi et summa */
    f32 aqua_vadosa[III];
    f32 aqua_alta[III];
} TerrenumColores;

/* FORMULA: numeri omnium stratorum, quae res crescant, colores */
nomen structura {
    /* forma lata: ubi terra alta, ubi humilis */
    f32 unda_formae;       /* longitudo undae */
    f32 altitudo_formae;
    f32 inclinatio_formae; /* formae additur: supra 0 minus aquae */
    /* colles */
    f32 unda_collium;
    f32 altitudo_collium;
    /* iuga in terra alta */
    f32 unda_iugi;
    f32 altitudo_iugi;
    /* gradus et planities (terra in tabulata secta) */
    f32 gradus;            /* altitudo unius gradus */
    f32 vis_graduum;       /* 0 nulli .. 1 pleni */
    /* altitudo toti addita (minor: tumulus, fossa) */
    f32 elevatio;
    /* silva */
    f32 unda_silvae;
    f32 limen_silvae;      /* -1 .. 1: quo humilius, eo plus silvae */
    f32 copia_silvae;      /* 0 .. 1: quota pars cellarum silvae
                            * arborem fert */
    f32 limes_arborum;     /* supra hanc altitudinem nulla arbor */
    i32 arbor;             /* TERRENUM_ARBOR_* */
    f32 scala_arborum;     /* 1 ordinaria */
    /* saxa */
    f32 copia_saxorum;
    f32 scala_saxorum;     /* 1 ordinaria */
    /* harundines in ora aquae */
    f32 copia_harundinum;
    f32 fascia_harundinum; /* quousque supra aquam crescant */
    /* flores in terra aperta */
                f32 copia_florum;
    TerrenumColores colores;
} TerrenumFormula;

/* PLAGA MINOR: area intra regionem quae formulam suam habet (pratum
 * in pineto, tumulus in palude). Larva ex strepitu suo, intra fines
 * altitudinis terrae PRINCIPALIS supra aquam. */
nomen structura {
     constans character* titulus;
        TerrenumFormula  formula;
                    f32  unda;    /* longitudo undae larvae */
                    f32  limen;   /* -1 .. 1: quo altius, eo rarior */
                    f32  supra;   /* terra principalis saltem tot
                                  * unitates supra aquam */
                    f32 infra;   /* et non plus quam tot */
} TerrenumMinor;

/* Altitudines et colores per minores ORDINE miscentur (posterior
 * priorem tegit, pondere larvae suae); res a formula sumuntur cuius
 * pondus effectivum maximum est. */
nomen structura {
    i32 semen;
    /* TERRENUM_PLAGA_* */
    i32 plaga;
    /* altitudo aquae, regioni toti una */
                f32 aqua;
    /* VERUM: statua planum aquae NON habet (pictor aquam ipse
     * pingit: StatuaPictrixLux.aqua); gressus immutatus */
                b32 sine_plano_aquae;
    TerrenumFormula formula;
                i32 minorum_numerus;
      TerrenumMinor minores[TERRENUM_MINORES_MAXIMAE];
} TerrenumRegio;

enumeratio {
    TERRENUM_RES_NULLA = 0,
    TERRENUM_RES_ARBOR,
    TERRENUM_RES_SAXUM,
    TERRENUM_RES_HARUNDO,
    TERRENUM_RES_FLOS
};

nomen structura {
    i32 genus;       /* TERRENUM_RES_* */
    f32 x;
    f32 z;
    f32 scala;       /* circa 1 */
    i32 arbor;       /* TERRENUM_ARBOR_*, si genus ARBOR */
} TerrenumRes;

/* regio plagae datae cum formula sua et plaga minore sua */
TerrenumRegio
terrenum_regio (
    i32 semen,
    i32 plaga);

/* titulus plagae ("pinetum", "palus"); NIHIL si ignota */
constans character*
terrenum_plagae_titulus (
    i32 plaga);

/* pondera effectiva in puncto: pondera[0] formulae principalis,
 * pondera[k + 1] minoris k; summa I. Series TERRENUM_MINORES_MAXIMAE
 * + I numeros capiat. */
vacuum
terrenum_pondera (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* pondera);

/* colores soli in puncto (formulae pondere mixtae) */
vacuum
terrenum_colores (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
           TerrenumColores* colores);

/* altitudo soli in puncto (sub aqua quoque: fundus) */
f32
terrenum_altitudo (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* color soli in puncto ex altitudine, clivo et formulis (sRGB,
 * 0 .. 255), sine umbra; sub aqua: color fundi */
vacuum
terrenum_color_soli (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32* rgb);

/* idem, altitudine et clivo A VOCANTE datis (qui ea iam habet, ut
 * rete soli: generator tunc semel tantum per punctum rogatur) */
vacuum
terrenum_color_altitudinis (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  altitudo,
                       f32  clivus,
                       f32* rgb);

/* clivus: ascensus per unitatem itineris (0 planum, 1 = XLV gradus) */
f32
terrenum_clivus (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* larva silvae 0 .. 1 */
f32
terrenum_silva (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* larva saxeti 0 .. 1 */
f32
terrenum_saxetum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z);

/* res cellae (cx, c_z): cella quadratum TERRENUM_CELLA unitatum est,
 * angulo in (cx * CELLA, c_z * CELLA). VERUM si res ibi nascitur. */
b32
terrenum_res_cellae (
    constans TerrenumRegio* regio,
                       s32  cx,
                       s32  c_z,
               TerrenumRes* res);

#endif /* TERRENUM_H */
