/* runae_linea_tabulae.h - classes UAX #14 (interna runae_linea et
 * generatoris eius)
 *
 * Classes iam RESOLUTAE (LB1): AI, SG, XX -> AL; SA -> CM aut AL. CJ
 * manet (politica decidit). Proprietates quas regulae praeter classem
 * poscunt in classes proprias versae sunt: citationes initiales et
 * finales, parentheses angustae et latae, circulus punctatus,
 * pictographa nondum assignata. */

#ifndef RUNAE_LINEA_TABULAE_H
#define RUNAE_LINEA_TABULAE_H

#include "latina.h"

nomen enumeratio {
    LINEA_AL = ZEPHYRUM,
    LINEA_AK, LINEA_AP, LINEA_AS, LINEA_B2, LINEA_BA, LINEA_BB,
    LINEA_BK, LINEA_CB, LINEA_CJ, LINEA_CL, LINEA_CM, LINEA_CP,
    LINEA_CR, LINEA_EB, LINEA_EM, LINEA_EX, LINEA_GL, LINEA_H2,
    LINEA_H3, LINEA_HL, LINEA_HY, LINEA_ID, LINEA_IN, LINEA_IS,
    LINEA_JL, LINEA_JT, LINEA_JV, LINEA_LF, LINEA_NL, LINEA_NS,
    LINEA_NU, LINEA_OP, LINEA_POST, LINEA_PR, LINEA_QU, LINEA_RI,
    LINEA_SP, LINEA_SY, LINEA_VF, LINEA_VI, LINEA_WJ, LINEA_ZW,
    LINEA_ZWJ,
    LINEA_QU_INITIALIS, LINEA_QU_FINALIS, LINEA_OP_LATA, LINEA_CP_LATA,
    LINEA_CIRCULUS, LINEA_ID_FUTURA,
    LINEA_CLASSIUM,
    LINEA_NULLA = LINEA_CLASSIUM   /* initium aut finis textus */
} RunaeLineaClassis;

#define RUNAE_LINEA_PRIMI   4352u   /* 0x110000 / 256 */

externus constans i8 RUNAE_LINEA_PRIMUS[RUNAE_LINEA_PRIMI];
externus constans i8 RUNAE_LINEA_SECUNDUS[][256];

#endif /* RUNAE_LINEA_TABULAE_H */
