/* git.h - lector repositorii git (LECTIO SOLA)
 *
 * Forma obiectorum git ab anno MMV congelata est - inter formas
 * stabilissimas computandi. Lector semel recte scriptus in
 * perpetuum rectus est: nulla putredo, nulla dependentia. Hoc
 * bibliothecae huius fundamentum morale est.
 *
 * SCOPUS: legere solum. Silex VCS domus manet; haec bibliotheca
 * interrogat quod git tenet ("da mihi lib/silex.c ut erat ad
 * HEAD~3") - pro differre_git, instrumentis, quibuslibet.
 * Scriptio obiectorum CONSULTO abest.
 *
 * VOCABULARIUM (praecedens: volumen massas suas iam habet - idem
 * conceptus, idem verbum):
 *   massa     = blob            arbor  = tree
 *   commissum = commit          ramus  = branch
 *   CAPUT     = HEAD            signum = tag adnotatum
 *   sha       = index obiecti (technicum, intactum ut 'offset') -
 *               NON sigillum: sigillum SHA-256 domus est, git
 *               SHA-1 utitur; nomina separata, confusio nulla.
 *
 * MECHANICA: obiecta laxa (zlib per flatura_inflare, adler
 * verificatum) + sarcinae (.pack/.idx v2: fanout + quaestio
 * binaria; deltae OFS/REF applicatae, catenae recursivae).
 * Indices sarcinarum toti in memoriam leguntur (parvi); corpora
 * sarcinarum per fseek/fread obiectatim (magna).
 *
 * REF-RESOLUTIO subcopia deliberata: sha plenum (40 hex), CAPUT,
 * nomina (refs/... aut refs/heads/X aut refs/tags/X, laxa aut
 * compacta in packed-refs), suffixum ~N (parens primus N-ies).
 * Non: ^, sha breve, intervalla. Ianuae nominatae, non lacunae.
 *
 * OBIECTA MUTUATA (clone --shared, --reference): alternates in
 * objects/info leguntur, etiam in catena; viae relativae contra
 * directorium obiectorum suum. Via in virgulis ("...") non solvitur:
 * obiecta eius DESUNT, et 'deficit' id dicit.
 *
 * DEFECTUS: 'via non exsistit' et 'obiectum legi non potest' functiones
 * infra eodem FALSUM reddunt. Qui discrimen quaerit, post lectionem
 * repositorium->deficit rogat: VERUM = responsum FALSUM nihil probat.
 *
 * Repositoria SHA-256 (git init --object-format=sha256) NON
 * leguntur (recusatio clara ad aperire).
 */

#ifndef GIT_H
#define GIT_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"

#define GIT_SHA_HEX_MENSURA 41   /* 40 + terminator */

/* sarcina una (.pack + .idx); idx totum in memoria */
nomen structura {
    constans character* via_sarcinae;   /* .pack */
                    i8* idx_datum;
                   i32  idx_mensura;
                   i32  numerus;        /* obiecta in sarcina */
} GitSarcina;

nomen structura {
               Piscina* piscina;    /* creationis - sarcinae etc. */
    constans character* via_git;    /* ".../.git" absoluta: HEAD */
    constans character* via_communis; /* objects, refs, packed-refs,
                                       * config; == via_git nisi in
                                       * arbore operis (commondir) */
                   Xar* loci;       /* constans character*:
                                      * directoria obiectorum; I. suum,
                                      * deinde mutuata (alternata) */
                   Xar* sarcinae;   /* GitSarcina, locorum omnium */
                   b32  deficit;    /* obiectum quaesitum legi non
                                      * potuit (abest aut corruptum);
                                      * semel positum manet */
             character sha_deficiens[GIT_SHA_HEX_MENSURA];
                                    /* primum tale; "" si nullum */
} GitRepositorium;

/* ascendit ex via data (directorium) donec .git inveniat;
 * NIHIL = non repositorium (aut sha256, aut illegibile) */
GitRepositorium*
git_aperire (
               Piscina* piscina,
    constans character* via);

/* textus -> sha hex in exitus[GIT_SHA_HEX_MENSURA];
 * subcopia supra descripta; FALSUM = non resolutum */
b32
git_ref_resolvere (
       GitRepositorium* repositorium,
    constans character* textus,
             character* sha_exitus);

nomen enumeratio {
    GIT_OBIECTUM_IGNOTUM = 0,
    GIT_OBIECTUM_COMMISSUM,
    GIT_OBIECTUM_ARBOR,
    GIT_OBIECTUM_MASSA,
    GIT_OBIECTUM_SIGNUM
} GitObiectumGenus;

nomen structura {
                 b32 successus;
    GitObiectumGenus genus;
              chorda datum;     /* corpus crudum (post caput) */
} GitObiectum;

/* laxum aut e sarcina (deltis applicatis); sha = hex 40 */
GitObiectum
git_obiectum_legere (
       GitRepositorium* repositorium,
    constans character* sha,
               Piscina* piscina);

nomen structura {
       b32  successus;
    chorda  arbor;       /* sha hex arboris */
       Xar* parentes;    /* de chorda (sha hex), ordine */
    chorda  auctor;      /* linea cruda "Nomen <cursus> ts zona" */
    chorda  commissor;
       s64  tempus;      /* epocha commissoris; 0 si illegibilis */
    chorda  nuntius;
} GitCommissum;

GitCommissum
git_commissum_legere (
       GitRepositorium* repositorium,
    constans character* sha,
               Piscina* piscina);

nomen structura {
    chorda modus;      /* "100644" | "40000" | "120000" | ... */
    chorda titulus;
    chorda sha;        /* hex 40 */
       b32 est_arbor;  /* modus 40000 (subdirectorium) */
} GitArborIntroitus;

/* Xar de GitArborIntroitus ordine arboris; NIHIL = erratum */
Xar*
git_arborem_legere (
       GitRepositorium* repositorium,
    constans character* sha,
               Piscina* piscina);

/* sha introitus ad viam SINE lectione contenti - cribrum gradus
 * primi ("mutatane plagula inter commissa?" = comparatio shas,
 * contentum numquam apertum). sha_exitus[GIT_SHA_HEX_MENSURA];
 * *est_arbor_exitus = introitus directorium est. FALSUM = via
 * ad commissum non exsistit - aut obiectum deest (deficit). */
b32
git_sha_per_viam (
       GitRepositorium* repositorium,
    constans character* sha_commissi,
    constans character* via,
               Piscina* piscina,
             character* sha_exitus,
                   b32* est_arbor_exitus);

/* 'git show <commissum>:<via>' ut vocatio C - arborem a radice
 * per segmenta viae ambulat, massam promit. *inventum FALSUM si
 * via ad commissum non exsistit (chorda vacua redditur) - aut
 * obiectum deest (repositorium->deficit). */
chorda
git_massam_per_viam (
       GitRepositorium* repositorium,
    constans character* sha_commissi,
    constans character* via,
               Piscina* piscina,
                   b32* inventum);

nomen enumeratio {
    GIT_VIA_MUTATA = 0,
    GIT_VIA_ADDITA,
    GIT_VIA_REMOTA
} GitViaGenus;

nomen structura {
         chorda via;        /* a radice repositorii */
         chorda sha_vetus;  /* hex 40; vacua si ADDITA */
         chorda sha_novus;  /* hex 40; vacua si REMOTA */
    GitViaGenus genus;
} GitViaMutata;

/* 'git diff --name-status' inter arbores duas, ut vocatio C:
 * introitus nomine iuncti gradatim, subarbores sha aequali GRATIS
 * omissae - shas ipsi comparantur, contentum non tangitur nisi
 * mutatum. MUTATA = sha aut modus differt; conversio generis
 * (massa in arborem eodem nomine, aut contra) = REMOTA + ADDITA
 * ambae, honeste. Xar de GitViaMutata viis ordinatis
 * (chorda_comparare); NIHIL = erratum lectionis arboris. */
Xar*
git_arbores_differre (
       GitRepositorium* repositorium,
    constans character* sha_arboris_vetus,
    constans character* sha_arboris_novum,
               Piscina* piscina);


/* ANTECESSIO (budget B9, 2026-10-27): *continet = VERUM si commissum
 * 'prius' in historia 'posterius' est - idem commissum aut antecessor
 * per parentes, fusionibus inclusis ('git merge-base --is-ancestor
 * prius posterius'). Ambulatio latitudine prima cum visis; commissa
 * quorum tempus commissoris ante (tempus prioris - unus dies) est non
 * expanduntur (responsum 'non' historiam totam non ambulat; horologia
 * ultra diem distorta limes sunt). FALSUM = commissum illegibile (sha
 * ignotum aut historia fracta) - non 'non continet'. */
b32
git_continet (
       GitRepositorium* repositorium,
    constans character* posterius,
    constans character* prius,
               Piscina* piscina,
                   b32* continet);


/* ==================================================
 * INDEX (fabrica-plan-8 G2) - '<via_git>/index': plagulae quas
 * arbor laborans sequitur (arbor operis: index SUUS, in gitdir
 * proprio). Versiones II et III (III: introitus cum vexillis
 * extensis, e.g. 'git add -N'); IV (viae praefixo compressae)
 * RECUSATUR - numquam male legitur. Extensiones (TREE, REUC, ...)
 * praetereuntur; trailer SHA-1 verificatur.
 * ================================================== */

nomen structura {
             chorda via;      /* relativa ad radicem arboris */
                i32 modus;    /* 0100644, 0100755, 0120000 (nexus),
                                * 0160000 (submodulus) */
                i32 gradus;   /* 0; 1-3 in conflictu fusionis */
                s64 mensura;  /* octeti ut in indice (XXXII bita) */
                s64 tempus_ns;   /* mtime ut in indice */
          character sha[GIT_SHA_HEX_MENSURA];
} GitIndexIntroitus;

/* Xar de GitIndexIntroitus, ordine indicis (= ordine viarum, ut
 * 'git ls-files -s'). Index absens (repositorium novum): Xar vacuum.
 * NIHIL = recusatum: signum non DIRC, versio ignota aut IV, introitus
 * truncatus aut ultra finem, trailer SHA-1 falsus. */
Xar*
git_indicem_legere (
    constans GitRepositorium* repositorium,
                     Piscina* piscina);

#endif /* GIT_H */
