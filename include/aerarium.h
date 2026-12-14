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
 * SECRETUM (caput CXLIV, secretum sigillatum, signum XVI):
 *
 *    0 VIII  "AERARIUM"
 *    8 IV    forma = 1
 *   12 IV    genus = 2
 *   16 XXXII sal
 *   48 IV    mensura secreti (1..65536)
 *   52 IV    mensura tituli (1..64)
 *   56 LXIV  titulus, nullis impletus
 *  120 XXIV  0
 *
 * Clavis = HMAC-SHA256(clavis aerarii, "aerarium/secretum/1:" + sal);
 * vector nullus (sal cuique scripturae novus); caput TOTUM aad est.
 * Titulus in capite signato stat et lectori titulus EXSPECTATUS
 * datur: plagula super aliud nomen posita non aperitur.
 *
 * TITULUS: I..LXIV characteres ex a-z 0-9 . _ - ; primus nec punctum
 * nec hyphen (hyphen primus vexillum instrumenti simularet).
 *
 * IN DISCO: directorium 0700 usoris ipsius; fila 0600. Lector
 * directorium aut filum modo latiore, alieni domini, aut nexum
 * symbolicum RECUSAT (AERARIUM_MODUS) - nihil ipse corrigit. Scriptura:
 * <via>.novum (O_EXCL | O_NOFOLLOW, 0600), fsync, deinde rename (aut
 * link, ubi filum vetus superscribi non licet). Fragmentum .novum
 * ruinae prioris a scriptura proxima tollitur; filum vetus interea
 * integrum manet.
 *
 * OMNIA HIC SECRETA: phrasis, clavis aerarii, claves derivatae,
 * secretum apertum.
 * Nihil in errores aut acta; capsae a vocatore datae in defectu
 * nullae fiunt. Argon2id in piscina propria brevi currit (memoria
 * post opus redditur). */
#ifndef AERARIUM_H
#define AERARIUM_H

/* <aedilis corpus="lib/aerarium.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "xar.h"

#define AERARIUM_CLAVIS             XXXII
#define AERARIUM_SAL                XXXII
#define AERARIUM_SIGNUM             XVI
#define AERARIUM_CLAUSTRI_CAPUT     XCVI
#define AERARIUM_CLAUSTRUM_MENSURA  CXLIV
#define AERARIUM_PHRASIS_MINIMA     XII
#define AERARIUM_SECRETI_CAPUT      CXLIV
#define AERARIUM_TITULUS_MAXIMUS    LXIV
#define AERARIUM_SECRETUM_MAXIMUM   65536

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

/* titulus secreti validus? (regula supra) */
b32
aerarium_titulus_validus (
    chorda titulus);

/* secretum sub clave aerarii sigillare: sal HIC ex
 * moneta_octeti_fortuiti. Reddit caput + sigillatum + signum
 * (AERARIUM_SECRETI_CAPUT + n + AERARIUM_SIGNUM octeti) in piscina;
 * chorda vacua si titulus invalidus, n nullus aut supra
 * AERARIUM_SECRETUM_MAXIMUM, aut fons fortuitus deficit. Fructus
 * secretum NON est (plagula sigillata). */
chorda
aerarium_secretum_sigillare (
    constans i8* clavis_aerarii,
         chorda  titulus,
    constans i8* secretum,
            i32  n,
        Piscina* p);

/* NUCLEUS, PRO PROBATIONIBUS ET PLAGULIS AUREIS SOLUM: sal a
 * vocatore. Codex productionis aerarium_secretum_sigillare vocat. */
chorda
aerarium_secretum_sigillare_cum (
    constans i8* clavis_aerarii,
         chorda  titulus,
    constans i8* secretum,
            i32  n,
    constans i8* sal,
        Piscina* p);

/* secretum aperire: lectio STRICTA (mensura exacta, caput exactum,
 * titulus in capite = titulus_exspectatus), deinde signum. VERUM:
 * exitus[0..*n) secretum. FALSUM (etiam si capacitas minor secreto):
 * exitus per capacitatem TOTAM nullus, *n nullus. */
b32
aerarium_secretum_aperire (
    constans i8* clavis_aerarii,
         chorda  titulus_exspectatus,
         chorda  sigillatum,
             i8* exitus,
            i32  capacitas,
            i32* n);

/* ===== aerarium in disco (T3) ===== */

nomen enumeratio {
    AERARIUM_BENE = 0,
    AERARIUM_ABEST,           /* aerarium, claustrum aut secretum */
    AERARIUM_IAM_ADEST,
    AERARIUM_PHRASIS,         /* phrasis falsa (aut claustrum laesum) */
    AERARIUM_PHRASIS_BREVIS,
    AERARIUM_LAESUM,          /* filum non aperitur aut mensura mala */
    AERARIUM_MODUS,           /* modus latior, dominus alienus, nexus */
    AERARIUM_TITULUS,
    AERARIUM_MENSURA,         /* secretum vacuum, nimium, capsa parva */
    AERARIUM_SYSTEMA
} AerariumExitus;

/* sententia fixa cuique valori: sine via, sine secreto */
constans character*
aerarium_exitus_nomen (
    AerariumExitus exitus);

/* aerarium condere: directorium 0700 (si abest, creatur; parens adesse
 * debet) et claustrum cum clave aerarii nova fortuita. IAM_ADEST si
 * claustrum (quodcumque) iam adest - nihil tangitur. */
AerariumExitus
aerarium_condere (
     constans character* radix,
            constans i8* phrasis,
                    i32  phrasis_n);

/* claustrum legere et aperire. Non BENE -> clavis_aerarii
 * (AERARIUM_CLAVIS octeti) nulla. */
AerariumExitus
aerarium_reserare (
     constans character* radix,
            constans i8* phrasis,
                    i32  phrasis_n,
                     i8* clavis_aerarii);

/* secretum sub titulo ponere. Titulus exsistens: IAM_ADEST nisi
 * renovare (tunc substituitur, rename atomicum). */
AerariumExitus
aerarium_ponere (
     constans character* radix,
            constans i8* clavis_aerarii,
                 chorda  titulus,
            constans i8* secretum,
                    i32  n,
                    b32  renovare);

/* secretum capere in exitus[0..*n). Non BENE -> exitus per
 * capacitatem totam nullus, *n nullus. Capsa minor secreto: MENSURA. */
AerariumExitus
aerarium_capere (
     constans character* radix,
            constans i8* clavis_aerarii,
                 chorda  titulus,
                     i8* exitus,
                    i32  capacitas,
                    i32* n);

/* tituli secretorum (Xar chordarum in p, ordinati); clave non eget.
 * Fila aliena, nexus et nomina invalida omittuntur. */
AerariumExitus
aerarium_enumerare (
    constans character*  radix,
                   Xar** tituli,
               Piscina*  p);

AerariumExitus
aerarium_delere (
    constans character* radix,
                chorda  titulus);

/* claustrum sub phrasi nova rescribere; secreta non tanguntur */
AerariumExitus
aerarium_phrasim_mutare (
     constans character* radix,
            constans i8* vetus,
                    i32  vetus_n,
            constans i8* nova,
                    i32  nova_n);

#endif /* AERARIUM_H */
