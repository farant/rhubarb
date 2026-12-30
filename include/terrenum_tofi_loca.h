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
 * Locus altitudinem finalem regionis dat (TerrenumFundamentum) et pratum in
 * planitie ponit (TerrenumLoca); petram ipsam terrenum_tofus.h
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

/* genus ex titulo ("vallis", "lingua", "mons", "cava"); TERRENUM_TOFI_LOCORUM si
 * ignotus */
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
