/* constitutio_valor.h - valor signatus: genus et contentum una
 *
 * Valor UNUS omnibus genus suum secum fert: tabula constitutionis
 * (constitutio.h) eum servat, acta eum scribunt, et porta scriptorum
 * olim eum ut argumentum accipiet. Nihil de tabula scit.
 *
 * FORMA dicit qui valores liceant: genus, fines, optiones. Iudicium
 * (constitutio_valorem_iudicare) aut valorem accipit aut CAUSAM
 * legibilem reddit; numquam valorem tacite cogit.
 *
 * FLUITANTES: NaN et infinita semper recusantur, etiam sine finibus;
 * valor extra fines recusatur, non cogitur; -0 fit +0, ut valores
 * aequales bita eadem habeant.
 *
 * GRADUS consilium est pro tabella quae valorem mutat, non lex:
 * fluitans gradu exacte teneri non potest.
 *
 * Textus valoris (constitutio_valorem_scribere) lectus valorem eundem
 * reddit, bito pro bito, in omni genere.
 *
 * USUS:
 *   valor = constitutio_valor_fractus(0.6f);
 *   si (!constitutio_valorem_iudicare(&forma, &valor, &causa))
 *       causa.textus causam Anglice dicit
 *   textus = constitutio_valorem_scribere(&valor, piscina);
 */

#ifndef CONSTITUTIO_VALOR_H
#define CONSTITUTIO_VALOR_H

/* <aedilis corpus="lib/constitutio_valor.c"/> */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"


/* ==================================================
 * Causa recusationis
 * ================================================== */

#define CONSTITUTIO_CAUSA_MENSURA CCLVI

/* a vocante possessa, ergo recusatio nihil allocat; longior
 * truncatur. Ubique NIHIL licet (causa non quaeritur) */
nomen structura {
    character textus[CONSTITUTIO_CAUSA_MENSURA];
} ConstitutioCausa;

/* causam scribere: quodque '%' formae chorda proxima (a, b, c)
 * impletur. Semper FALSUM reddit: 'redde constitutio_recusare(...)' */
b32
constitutio_recusare (
       ConstitutioCausa* causa,
     constans character* forma,
                 chorda  a,
                 chorda  b,
                 chorda  c);


/* ==================================================
 * Valor
 * ================================================== */

nomen enumeratio {
    CONSTITUTIO_NULLUM = ZEPHYRUM,
    CONSTITUTIO_VERITAS,      /* verum | falsum */
    CONSTITUTIO_NUMERUS,      /* s32 */
    CONSTITUTIO_FRACTUS,      /* f32 */
    CONSTITUTIO_FIXUS,        /* s32, LXV M DXXXVI = unum (fixus.h) */
    CONSTITUTIO_TEXTUS,       /* UTF-8 */
    CONSTITUTIO_REFERENTIA,   /* id recordi; vacua = nullum */
    CONSTITUTIO_ELECTIO       /* una ex optionibus nominatis */
} ConstitutioGenus;

nomen structura {
    ConstitutioGenus genus;
                 s32 numerus;  /* VERITAS, NUMERUS, FIXUS; ELECTIO:
                                * index optionis */
                 f32 fractus;  /* FRACTUS */
              chorda textus;   /* TEXTUS, REFERENTIA; ELECTIO: nomen
                                * optionis */
} ConstitutioValor;

ConstitutioValor
constitutio_valor_nullus (
    vacuum);

ConstitutioValor
constitutio_valor_veritas (
    b32 v);

ConstitutioValor
constitutio_valor_numerus (
    s32 v);

ConstitutioValor
constitutio_valor_fractus (
    f32 v);

ConstitutioValor
constitutio_valor_fixus (
    s32 v);

/* chorda non copiatur */
ConstitutioValor
constitutio_valor_textus (
    chorda v);

/* textus nondum lectus (genus NULLUM): tabula eum per formam
 * declaratam legit; sic REFERENTIA et ELECTIO quoque scribuntur. Ubi
 * valor petitur, crudus quoque licet */
ConstitutioValor
constitutio_valor_crudus (
    chorda textus);

/* genus et contentum eadem (fluitantes bitis) */
b32
constitutio_valores_aequales (
    constans ConstitutioValor* a,
    constans ConstitutioValor* b);


/* ==================================================
 * Forma: qui valores liceant
 * ================================================== */

nomen structura {
    ConstitutioGenus  genus;
                 b32  habet_minimum;
                 b32  habet_maximum;
                 b32  habet_gradum;
    ConstitutioValor  minimum;
    ConstitutioValor  maximum;        /* TEXTUS: NUMERUS octetorum */
    ConstitutioValor  gradus;
              chorda* optiones;       /* ELECTIO */
                 i32  optionum;
              chorda  genus_recordi;  /* REFERENTIA; vacua = quodvis */
} ConstitutioForma;

/* valorem UNUM iudicare et canonicum reddere (-0 fit +0; ELECTIO
 * indicem et nomen formae accipit). FALSUM: causa posita, valor non
 * mutatus */
b32
constitutio_valorem_iudicare (
    constans ConstitutioForma* forma,
             ConstitutioValor* valor,
             ConstitutioCausa* causa);

/* textum legere et iudicare. Chorda textus non copiatur. FALSUM:
 * causa posita, exitus non mutatus */
b32
constitutio_valorem_legere (
    constans ConstitutioForma* forma,
                       chorda  textus,
             ConstitutioValor* exitus,
             ConstitutioCausa* causa);

/* textus brevissimus qui lectus valorem eundem reddit */
chorda
constitutio_valorem_scribere (
    constans ConstitutioValor* valor,
                      Piscina* piscina);

/* "veritas", "numerus" ...; "nullum" si ignotum */
constans character*
constitutio_genus_titulus (
    ConstitutioGenus genus);

/* CONSTITUTIO_NULLUM si ignotum */
ConstitutioGenus
constitutio_genus_ex_titulo (
    chorda titulus);

/* id recordi: segmenta [a-zA-Z0-9_-]+ per '.' aut ':' divisa, ad
 * CXXVIII octetos */
b32
constitutio_id_validum (
    chorda id);

/* titulus: segmenta [a-z][a-z0-9_]* per '.' divisa, ad CXXVIII */
b32
constitutio_titulus_validus (
    chorda titulus);

#endif /* CONSTITUTIO_VALOR_H */
