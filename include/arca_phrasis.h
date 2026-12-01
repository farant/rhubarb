/* arca_phrasis.h - PHRASIS RECUPERATIONIS arcae et anulus sub ea
 * sigillatus (arca-spec II.4; arca-plan-1 T4).
 *
 * PHRASIS: generata, numquam electa. Forma monstrata:
 *
 *   1109-NF60 arca furca miles remus virga
 *
 * VIII signa Crockford (0-9 A-Z sine I L O U) et V verba ex
 * ARCA_VERBA (CCLVI verba Latina, tria prima signa cuiusque diversa).
 * Signa I-VII fortuita (XXXV bit), verba fortuita (XL bit): LXXV bit.
 * Signum VIII PROBATIO est: signum numeri (b & 31), b = octetus
 * primus SHA-256("arca/phrasis/1:" + VII signa + " " + V verba
 * spatiis singulis iuncta) - phrasis male scripta ANTE Argon2id
 * recusatur.
 *
 * FORMA CANONICA (ex qua clavis derivatur): VIII signa maiuscula,
 * spatium, verba plena minuscula spatiis singulis:
 *   "1109NF60 arca furca miles remus virga"
 *
 * LECTIO INDULGENS (arca_phrasim_normare): maiuscula et minuscula
 * idem; spatia, tabulae et '-' neglecta; O ut 0, I et L ut 1 in
 * signis; verbum per praefixum suum >= III signorum acceptum.
 *
 * ARCA_VERBA PARS FORMAE EST: verbum mutatum phrases exstantes
 * frangit - numerus formae novus poscitur.
 *
 * ANULUS SUB PHRASI: obiectum generis IV (arca_forma.h). Clavis =
 * Argon2id(phrasis canonica, sal) XXXII octeti; parametri in capite:
 *   16 XXXII sal | 48 IV m_cost_kib | 52 IV t_cost | 56 IV lanae |
 *   60 XVI 0
 * Scripti: 65536 KiB, III transitus, I lana. Lecti intra fines:
 * m_cost_kib 8192..262144, t_cost 1..8, lanae 1..4 - extra fines
 * caput recusatur ANTE ullam allocationem. Fines LECTORIS sunt, non
 * formae (recensio M1): piscina in defectu memoriae processum finit,
 * ergo caput hostile intra fines priores (I GiB, XVI transitus)
 * restitutionem in servo I GiB necaret.
 *
 * MEMORIA: derivatio m_cost_kib KiB ex piscina vocantis sumit (LXIV
 * MiB scriptis ordinariis) - vocator piscinam brevem det.
 *
 * Phrasis SECRETUM est: nihil in errores aut acta. */
#ifndef ARCA_PHRASIS_H
#define ARCA_PHRASIS_H

/* <aedilis corpus="lib/arca_phrasis.c"/> */
/* <aedilis corpus="lib/arca_verba.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "arca_anulus.h"

#define ARCA_PHRASIS_MENSURA       LXIV   /* canonica cum terminatore */
#define ARCA_PHRASIS_OCTETI        X      /* fortuita pro phrasi */
#define ARCA_VERBA_NUMERUS         CCLVI
#define ARCA_SAL_MENSURA           XXXII

/* memoria in KiB (m_cost_kib Argon2id) */
#define ARCA_ARGON2ID_MEMORIA     65536
#define ARCA_ARGON2ID_TRANSITUS       III
#define ARCA_ARGON2ID_LANAE           I
#define ARCA_ARGON2ID_MEMORIA_MINIMA  8192
#define ARCA_ARGON2ID_MEMORIA_MAXIMA  262144
#define ARCA_ARGON2ID_TRANSITUS_MAXIMI VIII
#define ARCA_ARGON2ID_LANAE_MAXIMAE   IV

/* CCLVI verba: a-z minuscula, III..VIII signa, ordine alphabeti,
 * tria prima signa cuiusque diversa */
externus constans character* constans ARCA_VERBA[ARCA_VERBA_NUMERUS];

/* phrasis canonica ex X octetis: octeti 0-4 dant VII signa (XXXV bit
 * summi, V bit singula), octeti 5-9 verba (index in ARCA_VERBA);
 * signum VIII computatur. exitus >= ARCA_PHRASIS_MENSURA. */
vacuum
arca_phrasim_ex_octetis (
    constans i8* octeti,
      character* exitus);

/* phrasis nova (canonica) ex moneta_octeti_fortuiti; FALSUM si fons
 * deficit (exitus vacuus) */
b32
arca_phrasim_generare (
    character* exitus);

/* lectio indulgens -> canonica. FALSUM (exitus vacuus) si forma
 * mala, verbum ignotum aut ambiguum, aut signum probationis non
 * congruit. */
b32
arca_phrasim_normare (
       chorda  scripta,
    character* exitus);

/* forma monstranda "XXXX-XXXX verbum ..." ex canonica; vacua si
 * canonica mala */
chorda
arca_phrasim_monstrare (
    constans character* canonica,
               Piscina* piscina);

/* anulum sub phrasi canonica sigillare: obiectum generis IV,
 * parametri scripti ordinarii. Sal (ARCA_SAL_MENSURA octeti) HIC ex
 * moneta_octeti_fortuiti sumitur (recensio I3): in genere IV sal
 * solum par (clavis, vector) unicum facit - sal iteratum sub eadem
 * phrasi clavem eandem duobus obiectis daret. Vacua si anulus aut
 * phrasis mala aut fons fortuitus deficit. */
chorda
arca_anulum_sigillare (
    constans ArcaAnulus* anulus,
     constans character* canonica,
                Piscina* piscina);

/* NUCLEUS, PRO PROBATIONIBUS ET PLAGULIS AUREIS SOLUM: sal et
 * parametri Argon2id a vocatore (intra fines lectionis; 'memoria' in
 * KiB). Codex productionis arca_anulum_sigillare vocat. */
chorda
arca_anulum_sigillare_cum (
    constans ArcaAnulus* anulus,
     constans character* canonica,
            constans i8* sal,
                    i32  memoria,
                    i32  transitus,
                    i32  lanae,
                Piscina* piscina);

/* anulum ex obiecto aperire cum phrasi scripta (indulgenter lecta).
 * FALSUM -> anulus nullus. Ordo: caput et fines (nulla allocatio),
 * phrasis et signum probationis, DEINDE Argon2id. */
b32
arca_anulum_aperire (
        chorda  obiectum,
        chorda  scripta,
    ArcaAnulus* anulus,
       Piscina* piscina);

#endif /* ARCA_PHRASIS_H */
