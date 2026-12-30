/* terrenum_tofi_loca.h - formae terrae quas tofus facit, in mundis
 * probationis (ordo a Frano probatus, 2026-12-30)
 *
 *   VALLIS   forra angusta, parietibus rectis: agri in planitie,
 *            silva et rivus in imo
 *   LINGUA   duae valles confluentes; inter eas lingua terrae cum
 *            cervice una angusta (Pitigliano)
 *   MONS     tabula alta parietibus rectis super clivos argillae
 *            lenes (Urbs Vetus); fontes in linea inter ambos, rivi
 *            in stagna deorsum; ascensus unus incisus
 *
 *   CAVA     via cava: iter angustum XXXII unitates (LXV pedes) in
 *            planitiem incisum, a valle paulatim ascendens; silva
 *            utrimque supra eam coit
 *
 *   CONI     vallis lata conis plena (Cappadocia): stratum durum
 *            planitiei idem est quod pileos conorum dat, ergo
 *            cacumina omnia pileata in eadem libra stant
 *
 * Locus altitudinem finalem regionis dat (TerrenumFundamentum) et
 * pratum in planitie ponit (TerrenumLoca); petram ipsam terrenum_tofus.h
 * sculpit. Functiones purae sunt.
 *
 * USUS:
 *   TerrenumTofiLocus locus;
 *   terrenum_tofi_locum_ponere(TERRENUM_TOFI_VALLIS, &regio, &locus);
 * 'locus' vivat dum regio vivit: regio eum monstrat.
 */
#ifndef TERRENUM_TOFI_LOCA_H
#define TERRENUM_TOFI_LOCA_H

/* <aedilis corpus="lib/terrenum_tofi_loca.c"/> */

#include "latina.h"
#include "terrenum.h"

enumeratio {
    TERRENUM_TOFI_VALLIS = 0,
    TERRENUM_TOFI_LINGUA,
    TERRENUM_TOFI_MONS,
    TERRENUM_TOFI_CAVA,
    TERRENUM_TOFI_CONI,
    TERRENUM_TOFI_LOCORUM
};

nomen structura {
    i32 genus;     /* TERRENUM_TOFI_* */
    i32 semen;
    f32 aqua;      /* libra rivi */
} TerrenumTofiLocus;

/* rivus a fonte deorsum: punctum aquae */
nomen structura {
    f32 x;
    f32 z;
    f32 libra;      /* superficies aquae */
    f32 latitudo;
} TerrenumTofiFons;

#define TERRENUM_TOFI_RIVI          V
#define TERRENUM_TOFI_RIVI_PUNCTA   XL

/* conus ponendus (genitor_conus_tofi.h). Formae ordine: quot
 * primae pileatae, deinde nudae et graciles - vide
 * terrenum_tofi_coni_forma */
nomen structura {
    f32 x;
    f32 z;
    f32 libra;     /* stratum pileorum, libra mundi */
    f32 gyrus;     /* radiantes */
    i32 forma;     /* 0 .. TERRENUM_TOFI_CONI_FORMAE - I */
} TerrenumTofiConus;

nomen structura {
    f32 altitudo;  /* pedes, omnibus eadem: pes sub humo latet */
    f32 latitudo;
    f32 pileus;    /* 0 nudus */
    f32 collum;
    f32 sulci;
    f32 cacumina;
} TerrenumTofiConiForma;

#define TERRENUM_TOFI_CONI_MAXIMI  LXIV
#define TERRENUM_TOFI_CONI_FORMAE  VIII

/* genus ex titulo ("vallis", "lingua", "mons", "cava", "coni");
 * TERRENUM_TOFI_LOCORUM si ignotus */
i32
terrenum_tofi_locus_ex_titulo (
    constans character* titulus);

/* altitudo soli in puncto mundi (datum: TerrenumTofiLocus) */
f32
terrenum_tofi_loci_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z);

/* quam longe a ripa vallis: supra 0 in planitie, infra 0 in imo */
f32
terrenum_tofi_loci_ripa (
    constans TerrenumTofiLocus* locus,
                           f32  x,
                           f32  z);

/* puncta rivi in exitum (TERRENUM_TOFI_RIVI_PUNCTA); numerus eorum, 0
 * si locus rivos ex fontibus non habet aut rivus ultra numerum est */
i32
terrenum_tofi_loci_rivus (
    constans TerrenumTofiLocus* locus,
                           i32  rivus,
              TerrenumTofiFons* exitus);

/* mensurae formae (index extra fines: ultima) */
TerrenumTofiConiForma
terrenum_tofi_coni_forma (
    i32 index);

/* coni loci in exitum (non plus capacitate); numerus eorum, 0 si
 * genus non CONI est */
i32
terrenum_tofi_loci_coni (
    constans TerrenumTofiLocus* locus,
             TerrenumTofiConus* exitus,
                           i32  capacitas);

/*
 * terrenum_tofi_locum_ponere - regionem in locum vertere, sine fine:
 * fundamentum eius; plagae minores priores tolluntur
 *
 * Redde: FALSUM si argumentum NIHIL aut genus ignotum
 */
b32
terrenum_tofi_locum_ponere (
                      i32  genus,
            TerrenumRegio* regio,
        TerrenumTofiLocus* exitus);

#endif /* TERRENUM_TOFI_LOCA_H */
