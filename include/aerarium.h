/* aerarium.h - AERARIUM: secreta domus sub phrasi sigillata
 * (project-specs/aerarium-plan.md; villa-spec IX, segmentum I).
 *
 * Aerarium directorium est (~/.rhubarb/aerarium, 0700):
 *
 *   claustrum             clavis aerarii sub phrasi involuta
 *   <titulus>.secretum    secretum unum sub clave aerarii
 *
 * CLAUSTRUM (CXLIV octeti): caput XCVI, clavis sigillata XXXII,
 * signum XVI. Numeri ordine maximo primo (big-endian):
 *
 *    0 VIII  "AERARIUM"
 *    8 IV    forma = 1
 *   12 IV    genus = 1
 *   16 XXXII sal
 *   48 IV    m_cost_kib   (scriptum 65536)
 *   52 IV    t_cost       (scriptum 3)
 *   56 IV    lanae        (scriptum 1)
 *   60 XXXVI 0
 *
 * Clavis = Argon2id(phrasis, sal) XXXII octeti; vector nullus (sal
 * cuique scripturae novus, ergo par (clavis, vector) numquam
 * iteratur); caput TOTUM aad est. Lector parametros extra fines
 * (memoria 8192..262144 KiB, transitus 1..8, lanae 1..4) recusat
 * ANTE ullam allocationem.
 *
 * OMNIA HIC SECRETA: phrasis, clavis aerarii, claves derivatae.
 * Nihil in errores aut acta; capsae a vocatore datae in defectu
 * nullae fiunt. Argon2id in piscina propria brevi currit (memoria
 * post opus redditur). */
#ifndef AERARIUM_H
#define AERARIUM_H

/* <aedilis corpus="lib/aerarium.c"/> */

#include "latina.h"

#define AERARIUM_CLAVIS             XXXII
#define AERARIUM_SAL                XXXII
#define AERARIUM_SIGNUM             XVI
#define AERARIUM_CLAUSTRI_CAPUT     XCVI
#define AERARIUM_CLAUSTRUM_MENSURA  CXLIV
#define AERARIUM_PHRASIS_MINIMA     XII

/* memoria in KiB (m_cost_kib Argon2id) */
#define AERARIUM_ARGON2ID_MEMORIA           65536
#define AERARIUM_ARGON2ID_TRANSITUS         III
#define AERARIUM_ARGON2ID_LANAE             I
#define AERARIUM_ARGON2ID_MEMORIA_MINIMA    8192
#define AERARIUM_ARGON2ID_MEMORIA_MAXIMA    262144
#define AERARIUM_ARGON2ID_TRANSITUS_MAXIMI  VIII
#define AERARIUM_ARGON2ID_LANAE_MAXIMAE     IV

/* clavem aerarii sub phrasi involvere: sal HIC ex
 * moneta_octeti_fortuiti, parametri scripti ordinarii. exitus >=
 * AERARIUM_CLAUSTRUM_MENSURA. FALSUM (exitus nullus) si phrasis
 * brevior AERARIUM_PHRASIS_MINIMA aut fons fortuitus deficit. */
b32
aerarium_claustrum_sigillare (
    constans i8* clavis_aerarii,
    constans i8* phrasis,
            i32  phrasis_n,
             i8* exitus);

/* NUCLEUS, PRO PROBATIONIBUS ET PLAGULIS AUREIS SOLUM: sal et
 * parametri a vocatore (intra fines lectoris, lana una). Codex
 * productionis aerarium_claustrum_sigillare vocat. */
b32
aerarium_claustrum_sigillare_cum (
    constans i8* clavis_aerarii,
    constans i8* phrasis,
            i32  phrasis_n,
    constans i8* sal,
            i32  memoria,
            i32  transitus,
             i8* exitus);

/* claustrum aperire: lectio STRICTA (mensura exacta, caput exactum,
 * fines parametrorum), deinde Argon2id et signum. FALSUM ->
 * clavis_aerarii (AERARIUM_CLAVIS octeti) nulla. */
b32
aerarium_claustrum_aperire (
    constans i8* claustrum,
            i32  mensura,
    constans i8* phrasis,
            i32  phrasis_n,
             i8* clavis_aerarii);

#endif /* AERARIUM_H */
