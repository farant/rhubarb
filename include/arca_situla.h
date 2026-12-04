/* arca_situla.h - quae arca in SITULA tangit (arca-spec II.5, II.8,
 * II.9; arca-plan-2 T5): tituli obiectorum, enumerationes per
 * paginas, obiecta sigillata sursum et deorsum, obiecta anuli
 * (claves/<n>), memoria localis.
 *
 *   <arca>/claves/<n>
 *   <arca>/massae/<nomen massae>
 *   <arca>/<replica>/acta/<incarnatio>/<k>-<M>-<B>
 *   <arca>/<replica>/imagines/<incarnatio>/<M>-<B>
 *
 * k VIII signa decimalia, M et B XVI, zephyris impleta: ordo
 * octetorum = ordo numerorum. n in claves/<n> decimalis nudus.
 *
 * LEGES:
 * - Hic codex NUMQUAM obiectum delet aut superscribit. Obiectum
 *   <= HORREUM_PARS_ORDINARIA: PUT unum "solum si abest"; maius:
 *   HEAD prius, deinde multipars (horreum condiciones in multiparte
 *   recusat). "Iam aderat" successus est (praeter claves: ibi
 *   obiectum alienum sub numero nostro RECUSATIO est).
 * - Omne obiectum apertum arca_aperire_finire transit, et "frustum
 *   ultimum" ex MENSURA obiecti sumitur, numquam ex lectione brevi.
 * - Fortuita in omni sigillatione nova (variantes "_fortuito").
 * - causa: textus in piscina vocantis, titulum obiecti nominat,
 *   NUMQUAM secretum (clavis, phrasis, contentum).
 * - Nomen in enumeratione quod formam non habet NEGLEGITUR (situla
 *   serata deleri non potest: obiectum alienum rivum non frangat);
 *   lacuna aut k iteratum ERROR est, numquam reparatur.
 *
 * Fila temporaria: "<opus>/<fortuitum>.arca" (obiectum sigillatum);
 * semper deleta, et in defectu. */
#ifndef ARCA_SITULA_H
#define ARCA_SITULA_H

/* <aedilis corpus="lib/arca_situla.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "xar.h"
#include "fasti.h"
#include "horreum.h"
#include "horreum_cliens.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include "arca_phrasis.h"

#define ARCA_K_MAXIMUS        99999999
#define ARCA_VERSIO_MAXIMA    99999999
#define ARCA_MEMORIA_LINEA    "arca-memoria 1"

/* arca: identitas arcae (radix titulorum); cum anulo eadem ac
 * anulus->arca esse debet. anulus NIHIL = lector sine clavibus
 * (enumerationes, adest); sigillare et aperire tunc recusantur.
 * opus: directorium exsistens pro filis temporariis. */
nomen structura {
                Horreum* horreum;
                 chorda  situla;
                 chorda  arca;
    constans ArcaAnulus* anulus;
     constans character* opus;
} ArcaSitula;

/* finis rivi: k segmentum ultimum (0 = nullum), m seq actus ultimi
 * tecti, b ordo massae ultimae tectae */
nomen structura {
    i32 k;
    s64 m;
    s64 b;
} ArcaTerminus;

/* obiectum enumeratum (imagines: terminus.k = 0) */
nomen structura {
    ArcaTerminus terminus;
             i64 mensura;
     MomentumSec mutatum;
} ArcaInscriptio;

/* ===== tituli (puri) =====
 * Identitates (arca, replica, incarnatio): I..LXIV signa ex 0-9 A-Z.
 * Vacua si argumentum malum. */
chorda
arca_titulus_segmenti (
                   chorda  arca,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* terminus,
                  Piscina* piscina);

chorda
arca_titulus_imaginis (
     chorda  arca,
     chorda  replica,
     chorda  incarnatio,
        s64  m,
        s64  b,
    Piscina* piscina);

/* <arca>/massae/<arca_anulum_titulum_massae>; sigillum = LXIV hex */
chorda
arca_titulus_massae (
    constans ArcaAnulus* anulus,
                 chorda  sigillum,
                Piscina* piscina);

chorda
arca_titulus_clavium (
     chorda  arca,
        i32  versio,
    Piscina* piscina);

/* cauda tituli (post ".../acta/<incarnatio>/"): EXACTE
 * "kkkkkkkk-MMMMMMMMMMMMMMMM-BBBBBBBBBBBBBBBB", k >= 1 */
b32
arca_titulum_segmenti_legere (
          chorda  cauda,
    ArcaTerminus* terminus);

/* cauda EXACTE "MMMMMMMMMMMMMMMM-BBBBBBBBBBBBBBBB" */
b32
arca_titulum_imaginis_legere (
    chorda  cauda,
       s64* m,
       s64* b);

/* ===== enumerationes ===== */

/* finis rivi incarnationis. notus NIHIL (aut k = 0): rivus totus
 * enumeratur et probatur (k ab I sine lacuna, M et B non
 * decrescentes). notus datus (ex memoria locali): solum a millenario
 * noti enumeratur - nomen noti adesse et congruere debet, sequentia
 * sine lacuna; si non adest aut non congruit, rivus totus ut supra
 * (ENUMERATIO VINCIT). Rivus vacuus: VERUM, finis 0/0/0. Lacuna aut
 * k iteratum: FALSUM, causa numerum k nominat. */
b32
arca_situla_finem_rivi (
               ArcaSitula* s,
                   chorda  replica,
                   chorda  incarnatio,
    constans ArcaTerminus* notus,
             ArcaTerminus* finis,
                   chorda* causa,
                  Piscina* piscina);

/* segmenta omnia incarnationis ordine (Xar de ArcaInscriptio),
 * probata ut finem_rivi totus. NIHIL = defectus (causa). */
Xar*
arca_situla_segmenta (
    ArcaSitula* s,
        chorda  replica,
        chorda  incarnatio,
        chorda* causa,
       Piscina* piscina);

/* segmenta ut situla ea enumerat, SINE probatione ordinis (lacunae
 * et iterationes manent): pro verificatione, quae omnes nominare
 * vult. Nomina sine forma neglecta. NIHIL = enumeratio defecit. */
Xar*
arca_situla_segmenta_cruda (
    ArcaSitula* s,
        chorda  replica,
        chorda  incarnatio,
        chorda* causa,
       Piscina* piscina);

/* tituli TOTI omnium obiectorum sub "<arca>/massae/" (Xar de chorda;
 * massae arcae totius, non unius voluminis). NIHIL = defectus. */
Xar*
arca_situla_massae (
    ArcaSitula* s,
        chorda* causa,
       Piscina* piscina);

/* imagines incarnationis ordine (M, B) crescente */
Xar*
arca_situla_imagines (
    ArcaSitula* s,
        chorda  replica,
        chorda  incarnatio,
        chorda* causa,
       Piscina* piscina);

/* incarnationes replicae (Xar de chorda) ordine crescente - ultima
 * novissima; ex acta/ ET imagines/ collectae */
Xar*
arca_situla_incarnationes (
    ArcaSitula* s,
        chorda  replica,
        chorda* causa,
       Piscina* piscina);

/* ===== obiecta sigillata ===== */

/* planum in memoria sigillare et ponere (obiectum sigillatum <=
 * HORREUM_PARS_ORDINARIA; maius recusatur - ponere_ex_filo).
 * *iam_aderat (NIHIL licet): obiectum sub hoc titulo iam stabat,
 * nihil scriptum. */
b32
arca_situla_ponere (
    ArcaSitula* s,
     ArcaGenus  genus,
        chorda  titulus,
        chorda  planum,
           b32* iam_aderat,
        chorda* causa,
       Piscina* piscina);

/* filum planum per frusta in filum temporarium sigillare, ponere,
 * temporarium delere. Memoria: frustum unum + pars una horrei. */
b32
arca_situla_ponere_ex_filo (
             ArcaSitula* s,
              ArcaGenus  genus,
                 chorda  titulus,
     constans character* via_plana,
                    b32* iam_aderat,
                 chorda* causa,
                Piscina* piscina);

/* obiectum capere et aperire (<= XVI MiB sigillatum). Genus aliud
 * quam speratum recusatur. */
b32
arca_situla_capere (
    ArcaSitula* s,
        chorda  titulus,
     ArcaGenus  genus_speratus,
        chorda* planum,
        chorda* causa,
       Piscina* piscina);

/* obiectum in filum temporarium capere et per frusta in via_plana
 * (quae NON exsistere debet; modus 0600) aperire. In omni defectu
 * nec via_plana nec temporarium relinquitur. */
b32
arca_situla_capere_in_filum (
             ArcaSitula* s,
                 chorda  titulus,
              ArcaGenus  genus_speratus,
     constans character* via_plana,
                 chorda* causa,
                Piscina* piscina);

/* adestne obiectum? FALSUM solum si quaestio ipsa defecit (causa);
 * absentia = VERUM cum *adest FALSUM. mensura NIHIL licet. */
b32
arca_situla_adest (
    ArcaSitula* s,
        chorda  titulus,
           b32* adest,
           i64* mensura,
        chorda* causa,
       Piscina* piscina);

/* ===== obiecta anuli (claves/<n>) =====
 * SITULA PRIMA: obiectum novum ponitur antequam filum anuli
 * scribitur - ruina numquam magistram in usu relinquit quam situla
 * non tenet. Argon2id LXIV MiB ex piscina propria brevi sumitur. */

/* arca nova: anulus et phrasis generantur, claves/1 ponitur, filum
 * anuli (0600) scribitur. Recusat si via_anuli exsistit.
 * phrasis_exitus (>= ARCA_PHRASIS_MENSURA): phrasis canonica -
 * SECRETUM, vocator monstrat semel et delet. */
b32
arca_claves_condere (
               Horreum* horreum,
                chorda  situla,
    constans character* via_anuli,
             character* phrasis_exitus,
                chorda* causa,
               Piscina* piscina);

/* anulum ex situla cum phrasi aperire: versiones a summa deorsum
 * temptantur donec una phrasi cedit (phrasis mutata kit vetus NON
 * revocat). *versio = aperta, *versio_summa = summa in situla
 * (NIHIL licent); si differunt, anulus magistras recentiores carere
 * potest - vocator moneat. Defectus retis numquam ad versionem
 * veterem labitur. */
b32
arca_claves_aperire (
       Horreum* horreum,
        chorda  situla,
        chorda  arca,
        chorda  phrasis_scripta,
    ArcaAnulus* anulus,
           i32* versio,
           i32* versio_summa,
        chorda* causa,
       Piscina* piscina);

/* versio summa sub "<arca>/claves/" (0 = nulla). Solum enumerat:
 * nec anulus nec phrasis. */
b32
arca_claves_versio_summa (
    Horreum* horreum,
     chorda  situla,
     chorda  arca,
        i32* versio,
     chorda* causa,
    Piscina* piscina);

/* magistram novam: phrasis versionem SUMMAM aperire debet et anulus
 * eius cum filo congruere; claves/<n+1> sub eadem phrasi, deinde
 * filum. Si situla anulum fili iam una magistra superat (ruina
 * prior post positionem), filum ex situla completur et nihil
 * additur. *versio (NIHIL licet) = versio post opus. */
b32
arca_claves_magistram_addere (
               Horreum* horreum,
                chorda  situla,
    constans character* via_anuli,
                chorda  phrasis_scripta,
                   i32* versio,
                chorda* causa,
               Piscina* piscina);

/* phrasis nova: anulus fili sub phrasi generata ut claves/<n+1>.
 * Filum non mutatur. Phrasis vetus versiones veteres adhuc aperit. */
b32
arca_claves_phrasim_mutare (
               Horreum* horreum,
                chorda  situla,
    constans character* via_anuli,
             character* phrasis_exitus,
                   i32* versio,
                chorda* causa,
               Piscina* piscina);

/* ===== memoria localis (<volumen>.arca) =====
 *   arca-memoria 1
 *   incarnatio <identitas>
 *   k <n>
 *   m <n>
 *   b <n>
 * Lectio stricta: filum absens aut laesum = FALSUM (ut absens). */
b32
arca_memoria_legere (
    constans character* via,
                chorda* incarnatio,
          ArcaTerminus* terminus,
               Piscina* piscina);

/* '<via>.novum' deinde filum_movere */
b32
arca_memoria_scribere (
       constans character* via,
                   chorda  incarnatio,
    constans ArcaTerminus* terminus);

#endif /* ARCA_SITULA_H */
