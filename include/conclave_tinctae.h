/* conclave_tinctae.h - indices tincturarum conclavis: quae plagulae
 * stili (conclave_statua.c, conclave_supellex.c) inter se communes
 * habent. TINCTA_X + k ubi numerus Romanus iuxta scriptus est
 *
 * USUS: conclave_capsa(f, TINCTA_LIGNUM, ...);
 */
#ifndef CONCLAVE_TINCTAE_H
#define CONCLAVE_TINCTAE_H

enumeratio {
    TINCTA_CALX = 0,
    TINCTA_CALX_INFERIOR,        /* zona inferior parietis */
    TINCTA_LAPIS,
    TINCTA_LAPIS_OBSCURUS,
    TINCTA_LAPIS_CLARUS,
    TINCTA_LATER,           /* IV */
    TINCTA_LIGNUM = 9,
    TINCTA_LIGNUM_VETUS,
    TINCTA_CORTEX,
    TINCTA_SECTUM,
    TINCTA_FERRUM,
    TINCTA_AES_RUBRUM,
    TINCTA_FUNIS,
    TINCTA_AQUA,
    TINCTA_ATRUM,           /* facies sectae, cava */
    TINCTA_FULIGO,
    TINCTA_CINIS,
    TINCTA_SACCUS,          /* II */
    TINCTA_FARINA = 22,
    TINCTA_PANIS,           /* III */
    TINCTA_MASSA = 26,
    TINCTA_LINUM,
    TINCTA_LANA,            /* III: stragulum, tapete */
    TINCTA_FICTILE = 31,
    TINCTA_ALLIUM,
    TINCTA_CERA,
    TINCTA_FLAMMA,          /* III, emissivae */
    TINCTA_CORPUS = 37,     /* Christi in cruce */
    TINCTA_CORTEX_UMBRAE,   /* non videtur */
    TINCTAE = 39
};

#endif /* CONCLAVE_TINCTAE_H */
