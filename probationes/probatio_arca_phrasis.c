/* probatio_arca_phrasis.c - phrasis recuperationis et anulus sub ea
 * (arca-plan-1 T4)
 *
 * Valores sperati Pythone computati (hashlib), non codice nostro:
 *   C = "0123456789ABCDEFGHJKMNPQRSTVWXYZ"
 *   v = int.from_bytes(b[:5], 'big')
 *   s = ''.join(C[(v >> (35 - 5 * i)) & 31] for i in range(7))
 *   w = ' '.join(VERBA[x] for x in b[5:10])
 *   k = C[sha256(('arca/phrasis/1:' + s + ' ' + w).encode())
 *           .digest()[0] & 31]
 *   canonica = s + k + ' ' + w
 * Claves et phrases hic fixae sunt, numquam verae. */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "arca_anulus.h"
#include "arca_forma.h"
#include "arca_phrasis.h"
#include "aead.h"
#include "argon2id.h"
#include "filum.h"
#include "sigillum.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PHRASIS_NULLA   "00000008 abies abies abies abies abies"
#define PHRASIS_SUMMA   "ZZZZZZZ1 zona zona zona zona zona"
#define PHRASIS_FIXA    "1109NF60 arca furca miles remus virga"
#define PHRASIS_MONSTRATA "1109-NF60 arca furca miles remus virga"
#define ARCA_FIXA       "01M7K0QRG4AW6EX0XFECK5RV6M"
/* versio anuli (n in claves/<n>) in probationibus */
#define VERSIO_FIXA      III
#define VIA_ANULI_AUREI "probationes/fixa/arca/anulus_aureus.bin"

/* clavis Argon2id(PHRASIS_FIXA, sal fixum II, 65536 KiB, III, I),
 * XXXII octeti - pinna regressionis ex argon2id domus (quod ipsum
 * contra RFC 9106 probatur); lector_independens.py -anulus eadem
 * clave anulum aureum aperit */
#define CLAVIS_AUREA \
    "397064f3250792da437bb938f29922457563517facc24bbfab51f1604e4b5665"

/* parametri celeres (intra fines lectionis) */
#define MEMORIA_CELERIS  ARCA_ARGON2ID_MEMORIA_MINIMA
#define TRANSITUS_CELER  I

interior vacuum
_anulus_fixus (
    ArcaAnulus* a,
           i32  numerus)
{
    i32 m;
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    memcpy(a->arca, ARCA_FIXA, XXVI);
    per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
    {
        a->nomina[k] = (i8)(0xA0 + k);
    }
    a->numerus = numerus;
    per (m = ZEPHYRUM; m < numerus; m++)
    {
        per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
        {
            a->magistrae[m][k] = (i8)(((m + I) * XVI + k) & 0xff);
        }
    }
}

interior b32
_nullus (
    constans ArcaAnulus* a)
{
    constans i8* o = (constans i8*)a;
            i32  k;

    per (k = ZEPHYRUM; k < (i32)magnitudo(*a); k++)
    {
        si (o[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_sal_fixum (
     i8* sal,
    i32  semen)
{
    i32 k;

    per (k = ZEPHYRUM; k < ARCA_SAL_MENSURA; k++)
    {
        sal[k] = (i8)((0x30 + semen + k) & 0xff);
    }
}

interior chorda
_lit (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

/* normare(scripta) == sperata? */
interior vacuum
_norma_congruit (
               Piscina* p,
    constans character* scripta,
    constans character* sperata)
{
    character exitus[ARCA_PHRASIS_MENSURA];

    memset(exitus, 'x', magnitudo(exitus));
    CREDO_VERUM(arca_phrasim_normare(_lit(scripta, p), exitus));
    CREDO_LITERAE_AEQUALES(exitus, sperata);
}

interior vacuum
_recusatur (
               Piscina* p,
    constans character* scripta)
{
    character exitus[ARCA_PHRASIS_MENSURA];

    memset(exitus, 'x', magnitudo(exitus));
    CREDO_FALSUM(arca_phrasim_normare(_lit(scripta, p), exitus));
    CREDO_AEQUALIS_I32((i32)strlen(exitus), ZEPHYRUM);
}

/* acus in feno? */
interior b32
_continet (
         chorda  fenum,
    constans i8* acus,
            i32  n)
{
    i32 k;

    per (k = ZEPHYRUM; k + n <= (i32)fenum.mensura; k++)
    {
        si (memcmp(fenum.datum + k, acus, (size_t)n) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


interior vacuum
_sectio_verba (
    CredoContextus* c)
{
    i32 k;
    i32 j;
    i32 mala            = ZEPHYRUM;
    i32 ordo_malus      = ZEPHYRUM;
    i32 praefixa_paria  = ZEPHYRUM;

    (vacuum)c;
    per (k = ZEPHYRUM; k < ARCA_VERBA_NUMERUS; k++)
    {
        constans character* v = ARCA_VERBA[k];
                       i32  n = v ? (i32)strlen(v) : ZEPHYRUM;

        si (n < III || n > VIII)
        {
            mala++;
            perge;
        }
        per (j = ZEPHYRUM; j < n; j++)
        {
            si (v[j] < 'a' || v[j] > 'z')
            {
                mala++;
                frange;
            }
        }
        si (k > ZEPHYRUM && strcmp(ARCA_VERBA[k - I], v) >= ZEPHYRUM)
        {
            ordo_malus++;
        }
        si (   k > ZEPHYRUM
            && strncmp(ARCA_VERBA[k - I], v, III) == ZEPHYRUM)
        {
            praefixa_paria++;
        }
    }
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
    CREDO_AEQUALIS_I32(ordo_malus, ZEPHYRUM);
    /* ordinata: praefixa paria vicina essent */
    CREDO_AEQUALIS_I32(praefixa_paria, ZEPHYRUM);
    CREDO_LITERAE_AEQUALES(ARCA_VERBA[0], "abies");
    CREDO_LITERAE_AEQUALES(ARCA_VERBA[XIV], "arca");
    CREDO_LITERAE_AEQUALES(ARCA_VERBA[XCVII], "furca");
    CREDO_LITERAE_AEQUALES(ARCA_VERBA[CCLV], "zona");
}

interior vacuum
_sectio_ex_octetis (
    CredoContextus* c)
{
           i8 octeti[ARCA_PHRASIS_OCTETI];
    character exitus[ARCA_PHRASIS_MENSURA];
          /* 08 40 9a bc de | 14 97 143 200 251 */
    hic_manens constans i8 FIXI[ARCA_PHRASIS_OCTETI] = {
        0x08, 0x40, 0x9a, 0xbc, 0xde, 14, 97, 143, 200, 251
    };

    (vacuum)c;
    CREDO_GRADUS("octeti nulli");
    memset(octeti, ZEPHYRUM, magnitudo(octeti));
    arca_phrasim_ex_octetis(octeti, exitus);
    CREDO_LITERAE_AEQUALES(exitus, PHRASIS_NULLA);

    CREDO_GRADUS("octeti summi");
    memset(octeti, 0xff, magnitudo(octeti));
    arca_phrasim_ex_octetis(octeti, exitus);
    CREDO_LITERAE_AEQUALES(exitus, PHRASIS_SUMMA);

    CREDO_GRADUS("octeti fixi");
    arca_phrasim_ex_octetis(FIXI, exitus);
    CREDO_LITERAE_AEQUALES(exitus, PHRASIS_FIXA);

    CREDO_GRADUS("bit infimi quinque octeti IV non in signis");
    memcpy(octeti, FIXI, magnitudo(octeti));
    octeti[4] = (i8)(octeti[4] ^ 0x1f);
    arca_phrasim_ex_octetis(octeti, exitus);
    CREDO_LITERAE_AEQUALES(exitus, PHRASIS_FIXA);
    octeti[4] = (i8)(octeti[4] ^ 0x20);
    arca_phrasim_ex_octetis(octeti, exitus);
    CREDO_VERUM(strcmp(exitus, PHRASIS_FIXA) != ZEPHYRUM);

    CREDO_GRADUS("monstrare");
    CREDO_CHORDA_AEQUALIS_LITERIS(arca_phrasim_monstrare(PHRASIS_FIXA,
        c->piscina), PHRASIS_MONSTRATA);
    CREDO_AEQUALIS_I32((i32)arca_phrasim_monstrare("1109NF61 arca "
        "furca miles remus virga", c->piscina).mensura, ZEPHYRUM);
}

#define GENERATAE CC

interior vacuum
_sectio_generare (
    CredoContextus* c)
{
    character (*phrases)[ARCA_PHRASIS_MENSURA];
    character normata[ARCA_PHRASIS_MENSURA];
          i32 k;
          i32 j;
          i32 malae = ZEPHYRUM;
          i32 pares = ZEPHYRUM;

    phrases = (character (*)[ARCA_PHRASIS_MENSURA])piscina_allocare(
        c->piscina, (memoriae_index)(GENERATAE * ARCA_PHRASIS_MENSURA));
    CREDO_NECESSE_NON_NIHIL(phrases);
    per (k = ZEPHYRUM; k < GENERATAE; k++)
    {
        si (   !arca_phrasim_generare(phrases[k])
            || !arca_phrasim_normare(_lit(phrases[k], c->piscina),
                   normata)
            || strcmp(normata, phrases[k]) != ZEPHYRUM)
        {
            malae++;
        }
    }
    CREDO_AEQUALIS_I32(malae, ZEPHYRUM);
    per (k = ZEPHYRUM; k < GENERATAE; k++)
    {
        per (j = k + I; j < GENERATAE; j++)
        {
            si (strcmp(phrases[k], phrases[j]) == ZEPHYRUM)
            {
                pares++;
            }
        }
    }
    CREDO_AEQUALIS_I32(pares, ZEPHYRUM);
}

interior vacuum
_sectio_indulgentia (
    CredoContextus* c)
{
    Piscina* p = c->piscina;

    CREDO_GRADUS("canonica ipsa et monstrata");
    _norma_congruit(p, PHRASIS_FIXA, PHRASIS_FIXA);
    _norma_congruit(p, PHRASIS_MONSTRATA, PHRASIS_FIXA);
    CREDO_GRADUS("minuscula");
    _norma_congruit(p, "1109nf60 arca furca miles remus virga",
        PHRASIS_FIXA);
    CREDO_GRADUS("verba maiuscula");
    _norma_congruit(p, "1109-NF60 ARCA Furca MILES remus VIRGA",
        PHRASIS_FIXA);
    CREDO_GRADUS("O, I, L in signis");
    _norma_congruit(p, "IlO9-NF6O arca furca miles remus virga",
        PHRASIS_FIXA);
    _norma_congruit(p, "LiO9-nf6o arca furca miles remus virga",
        PHRASIS_FIXA);
    CREDO_GRADUS("spatia, tabulae, lineae, lineolae");
    _norma_congruit(p,
        "  11 09 - NF\t60   arca\tfurca  miles\n remus virga \n",
        PHRASIS_FIXA);
    _norma_congruit(p, "1-1-0-9-N-F-6-0 arca furca miles remus virga",
        PHRASIS_FIXA);
    CREDO_GRADUS("verba per tria signa");
    _norma_congruit(p, "1109-NF60 arc fur mil rem vir", PHRASIS_FIXA);
    _norma_congruit(p, "1109NF60 ARC furc mile REMU virg",
        PHRASIS_FIXA);
    CREDO_GRADUS("signa verbis adhaerentia");
    _norma_congruit(p, "1109NF60arca furca miles remus virga",
        PHRASIS_FIXA);
    CREDO_GRADUS("aliae phrases");
    _norma_congruit(p, "0000-0008 abi abi abi abi abi", PHRASIS_NULLA);
    _norma_congruit(p, "zzzz-zzz1 zona zon zona zon zona",
        PHRASIS_SUMMA);
}

interior vacuum
_sectio_recusatio (
    CredoContextus* c)
{
    Piscina* p = c->piscina;

    CREDO_GRADUS("signum unum mutatum");
    _recusatur(p, "2109NF60 arca furca miles remus virga");
    _recusatur(p, "1109NF70 arca furca miles remus virga");
    CREDO_GRADUS("signum probationis mutatum");
    _recusatur(p, "1109NF61 arca furca miles remus virga");
    CREDO_GRADUS("verbum pro alio verbo indicis");
    _recusatur(p, "1109NF60 ara furca miles remus virga");
    _recusatur(p, "1109NF60 arca furca miles remus vinum");
    CREDO_GRADUS("verba transposita");
    _recusatur(p, "1109NF60 furca arca miles remus virga");
    CREDO_GRADUS("quattuor verba; sex verba");
    _recusatur(p, "1109NF60 arca furca miles remus");
    _recusatur(p, "1109NF60 arca furca miles remus virga zona");
    CREDO_GRADUS("XXV verba (recensio I4: capsa canonicae LXIV)");
    /* custodia verbi sexti sola scripturam ultra capsam vetat: sine
     * ea haec phrasis (CCXVII octeti, intra finem scriptae) acervum
     * corrumpit */
    _recusatur(p, "1109NF60 arca furca miles remus virga zona zona "
        "zona zona zona zona zona zona zona zona zona zona zona zona "
        "zona zona zona zona zona zona");
    _recusatur(p, "1109NF60 argentum argentum argentum argentum "
        "argentum argentum argentum argentum argentum argentum "
        "argentum argentum argentum argentum argentum argentum "
        "argentum argentum argentum argentum argentum argentum "
        "argentum argentum argentum argentum");
    CREDO_GRADUS("signa VII; signum U");
    _recusatur(p, "1109NF6 arca furca miles remus virga");
    _recusatur(p, "1109NFU0 arca furca miles remus virga");
    CREDO_GRADUS("verbum ignotum; verbum brevius; cauda mala");
    _recusatur(p, "1109NF60 arca furca miles remus xenium");
    _recusatur(p, "1109NF60 ar furca miles remus virga");
    /* "mi" solum "miles" in indice incipit: duo signa verbum RECTUM
     * indicarent - recusatio ergo ex lege trium signorum est, non ex
     * signo probationis */
    _recusatur(p, "1109NF60 arca furca mi remus virga");
    _norma_congruit(p, "1109NF60 arca furca mil remus virga",
        PHRASIS_FIXA);
    _recusatur(p, "1109NF60 arcam furca miles remus virga");
    _recusatur(p, "1109NF60 arca furca miles remus virgax");
    CREDO_GRADUS("signa aliena");
    _recusatur(p, "1109NF60 arca, furca miles remus virga");
    _recusatur(p, "1109NF60 arca furca miles remus virg4");
    _recusatur(p, "1109NF60 arca furca miles remus vir\xc3\xa0");
    CREDO_GRADUS("vacua; nimis longa");
    _recusatur(p, "");
    _recusatur(p, "   ");
    _recusatur(p, "1109NF60 arca furca miles remus virga "
        "                                                            "
        "                                                            "
        "                                                            "
        "                                                            "
        "                                                            "
        "x");
}

interior vacuum
_sectio_anulus_sub_phrasi (
    CredoContextus* c)
{
       Piscina* p = piscina_generare_dynamicum("arca_sub_phrasi",
                     XVI * MXXIV * MXXIV);
    ArcaAnulus a;
    ArcaAnulus lectus;
     ArcaGenus genus     = ARCA_SEGMENTUM;
           i32 magistra  = IX;
            i8 sal[ARCA_SAL_MENSURA];
            i8 sal_alterum[ARCA_SAL_MENSURA];
        chorda obiectum;
        chorda alterum;
        chorda novum;

    (vacuum)c;
    _anulus_fixus(&a, III);
    _sal_fixum(sal, ZEPHYRUM);
    _sal_fixum(sal_alterum, I);

    CREDO_GRADUS("sigillare: caput generis IV");
    obiectum = arca_anulum_sigillare_cum(&a, PHRASIS_FIXA, sal,
        MEMORIA_CELERIS, TRANSITUS_CELER, I, VERSIO_FIXA, p);
    CREDO_NECESSE(obiectum.mensura > ARCA_CAPUT_MENSURA + ARCA_SIGNUM);
    CREDO_AEQUALIS_I32((i32)obiectum.mensura, ARCA_CAPUT_MENSURA
        + (i32)arca_anulum_scribere(&a, p).mensura + ARCA_SIGNUM);
    CREDO_VERUM(arca_caput_inspicere(obiectum.datum, &genus,
        &magistra));
    CREDO_AEQUALIS_I32((i32)genus, (i32)ARCA_ANULUS);
    CREDO_AEQUALIS_I32(magistra, ZEPHYRUM);
    CREDO_OCTETI_AEQUALES(obiectum.datum + XVI, sal, ARCA_SAL_MENSURA);

    CREDO_GRADUS("aperire phrasi indulgenter scripta");
    _anulus_fixus(&lectus, I);
    CREDO_NECESSE(arca_anulum_aperire(obiectum,
        _lit("ilo9-nf6o arc fur mil rem vir", p), VERSIO_FIXA, &lectus,
        p));
    CREDO_AEQUALIS_I32(lectus.numerus, III);
    CREDO_VERUM(memcmp(&lectus, &a, magnitudo(a)) == ZEPHYRUM);

    CREDO_GRADUS("phrasis alia valida");
    _anulus_fixus(&lectus, I);
    CREDO_FALSUM(arca_anulum_aperire(obiectum, _lit(PHRASIS_NULLA, p),
        VERSIO_FIXA,
        &lectus, p));
    CREDO_VERUM(_nullus(&lectus));

    CREDO_GRADUS("phrasis male scripta: ante Argon2id recusata");
    _anulus_fixus(&lectus, I);
    {
                chorda mala = _lit("1109NF61 arca furca miles remus "
                           "virga", p);
        memoriae_index ante = piscina_summa_usus(p);

        CREDO_FALSUM(arca_anulum_aperire(obiectum, mala, VERSIO_FIXA,
            &lectus, p));
        /* Argon2id VIII MiB sumeret */
        CREDO_VERUM(piscina_summa_usus(p) - ante
            < (memoriae_index)MXXIV);
    }
    CREDO_VERUM(_nullus(&lectus));

    CREDO_GRADUS("sal aliud: obiectum aliud, utrumque aperitur");
    alterum = arca_anulum_sigillare_cum(&a, PHRASIS_FIXA, sal_alterum,
        MEMORIA_CELERIS, TRANSITUS_CELER, I, VERSIO_FIXA, p);
    CREDO_NECESSE(alterum.mensura == obiectum.mensura);
    CREDO_VERUM(memcmp(alterum.datum + ARCA_CAPUT_MENSURA,
        obiectum.datum + ARCA_CAPUT_MENSURA, LXIV) != ZEPHYRUM);
    CREDO_VERUM(arca_anulum_aperire(alterum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));

    CREDO_GRADUS("phrasis mutata: vetus novum non aperit");
    novum = arca_anulum_sigillare_cum(&a, PHRASIS_SUMMA, sal_alterum,
        MEMORIA_CELERIS, TRANSITUS_CELER, I, VERSIO_FIXA, p);
    CREDO_NECESSE(novum.mensura > ZEPHYRUM);
    CREDO_FALSUM(arca_anulum_aperire(novum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    CREDO_VERUM(arca_anulum_aperire(novum, _lit(PHRASIS_SUMMA, p),
        VERSIO_FIXA,
        &lectus, p));
    CREDO_VERUM(memcmp(&lectus, &a, magnitudo(a)) == ZEPHYRUM);
    /* et vetus obiectum phrasi vetere adhuc aperitur */
    CREDO_VERUM(arca_anulum_aperire(obiectum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));

    CREDO_GRADUS("obiectum mutatum aut truncatum");
    alterum = obiectum;
    alterum.datum = (i8*)piscina_allocare(p,
        (memoriae_index)obiectum.mensura);
    memcpy(alterum.datum, obiectum.datum, (size_t)obiectum.mensura);
    alterum.datum[obiectum.mensura - I]
        = (i8)(alterum.datum[obiectum.mensura - I] ^ I);
    _anulus_fixus(&lectus, I);
    CREDO_FALSUM(arca_anulum_aperire(alterum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    CREDO_VERUM(_nullus(&lectus));
    alterum          = obiectum;
    alterum.mensura  = obiectum.mensura - I;
    CREDO_FALSUM(arca_anulum_aperire(alterum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    alterum.mensura = ARCA_CAPUT_MENSURA;
    CREDO_FALSUM(arca_anulum_aperire(alterum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));

    CREDO_GRADUS("sigillare recusat");
    CREDO_AEQUALIS_I32((i32)arca_anulum_sigillare_cum(&a,
        "1109NF61 arca furca miles remus virga", sal, MEMORIA_CELERIS,
        TRANSITUS_CELER, I, VERSIO_FIXA, p).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)arca_anulum_sigillare_cum(&a,
        "1109-NF60 arca furca miles remus virga", sal, MEMORIA_CELERIS,
        TRANSITUS_CELER, I, VERSIO_FIXA, p).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)arca_anulum_sigillare_cum(&a, PHRASIS_FIXA,
        sal, MEMORIA_CELERIS - I, TRANSITUS_CELER, I, VERSIO_FIXA,
        p).mensura,
        ZEPHYRUM);
    memset(&lectus, ZEPHYRUM, magnitudo(lectus));
    CREDO_AEQUALIS_I32((i32)arca_anulum_sigillare_cum(&lectus,
        PHRASIS_FIXA, sal, MEMORIA_CELERIS, TRANSITUS_CELER, I,
        VERSIO_FIXA,
        p).mensura, ZEPHYRUM);
    piscina_destruere(p);
}

interior vacuum
_ordo_magnus (
     i8* exitus,
    i32  valor)
{
    exitus[0] = (i8)((valor >> XXIV) & 0xff);
    exitus[1] = (i8)((valor >> XVI) & 0xff);
    exitus[2] = (i8)((valor >> VIII) & 0xff);
    exitus[3] = (i8)(valor & 0xff);
}

/* anulus AUREUS (recensio I2): obiectum generis IV octetim pinnatum -
 * parametri ordinarii scripti, phrasis et sal fixa. Compositio hic
 * MANU reficitur: clavis = Argon2id(canonica sine terminatore, sal
 * XXXII) XXXII octeti, directe clavis obiecti; frustum unum, vector
 * VII zephyri + index 0 + ultimum 1; aad = caput totum. */
interior vacuum
_sectio_aureus (
    CredoContextus* c)
{
              Piscina* p = piscina_generare_dynamicum("arca_aureus",
                            LXXX * MXXIV * MXXIV);
           ArcaAnulus  a;
           ArcaAnulus  lectus;
    Argon2idParametri  par;
                   i8  sal[ARCA_SAL_MENSURA];
                   i8  clavis[ARCA_CLAVIS];
                   i8  caput[ARCA_CAPUT_MENSURA];
                   i8  vector[XII];
                   i8* manu;
               chorda  obiectum;
               chorda  aureus;
               chorda  textus;
             Sigillum  s;
            character  hex[SIGILLUM_HEX_MENSURA];

    (vacuum)c;
    _anulus_fixus(&a, II);
    _sal_fixum(sal, II);

    CREDO_GRADUS("clavis pinnata");
    memset(&par, ZEPHYRUM, magnitudo(par));
    par.t_cost      = ARCA_ARGON2ID_TRANSITUS;
    par.m_cost_kib  = ARCA_ARGON2ID_MEMORIA;
    par.lanae       = ARCA_ARGON2ID_LANAE;
    par.longitudo   = ARCA_CLAVIS;
    CREDO_NECESSE(argon2id_computare(&par, (constans i8*)PHRASIS_FIXA,
        (i32)strlen(PHRASIS_FIXA), sal, ARCA_SAL_MENSURA, clavis, p));
    memcpy(s.octeti, clavis, SIGILLUM_OCTETI);
    sigillum_hex(&s, hex);
    CREDO_LITERAE_AEQUALES(hex, CLAVIS_AUREA);
    piscina_destruere(p);
    p = piscina_generare_dynamicum("arca_aureus_b",
        LXXX * MXXIV * MXXIV);

    CREDO_GRADUS("obiectum = manu");
    obiectum = arca_anulum_sigillare_cum(&a, PHRASIS_FIXA, sal,
        ARCA_ARGON2ID_MEMORIA, ARCA_ARGON2ID_TRANSITUS,
        ARCA_ARGON2ID_LANAE, VERSIO_FIXA, p);
    textus   = arca_anulum_scribere(&a, p);
    CREDO_NECESSE(obiectum.mensura == ARCA_CAPUT_MENSURA
        + textus.mensura + ARCA_SIGNUM);
    memset(caput, ZEPHYRUM, magnitudo(caput));
    memcpy(caput, "ARCA", IV);
    caput[4] = I;
    caput[5] = IV;
    _ordo_magnus(caput + XII, (i32)1048576);
    memcpy(caput + XVI, sal, ARCA_SAL_MENSURA);
    _ordo_magnus(caput + XLVIII, (i32)65536);
    _ordo_magnus(caput + LII, III);
    _ordo_magnus(caput + LVI, I);
    _ordo_magnus(caput + LX, VERSIO_FIXA);
    CREDO_OCTETI_AEQUALES(obiectum.datum, caput, ARCA_CAPUT_MENSURA);
    manu = (i8*)piscina_allocare(p, (memoriae_index)(textus.mensura
        + ARCA_SIGNUM));
    memcpy(manu, textus.datum, (size_t)textus.mensura);
    memset(vector, ZEPHYRUM, magnitudo(vector));
    vector[XI] = I;
    aead_sigillare(clavis, vector, caput, ARCA_CAPUT_MENSURA, manu,
        (i32)textus.mensura, manu + textus.mensura);
    CREDO_OCTETI_AEQUALES(obiectum.datum + ARCA_CAPUT_MENSURA, manu,
        textus.mensura + ARCA_SIGNUM);

    CREDO_GRADUS("obiectum = plagula aurea");
    si (getenv("ARCA_AUREUM_SCRIBERE"))
    {
        CREDO_NECESSE(filum_scribere(VIA_ANULI_AUREI, obiectum));
    }
    aureus = filum_legere_totum(VIA_ANULI_AUREI, p);
    CREDO_NECESSE(aureus.mensura == obiectum.mensura);
    CREDO_OCTETI_AEQUALES(aureus.datum, obiectum.datum,
        obiectum.mensura);
    CREDO_VERUM(arca_anulum_aperire(aureus, _lit(PHRASIS_MONSTRATA, p),
        VERSIO_FIXA,
        &lectus, p));
    CREDO_VERUM(memcmp(&lectus, &a, magnitudo(a)) == ZEPHYRUM);
    piscina_destruere(p);
}

/* versio anuli in capite (recensio M7; Franus 2026-12-01): obiectum
 * claves/<n> numerum suum intra octetos authenticatos fert - claves/1
 * super claves/9 copiatum non aperitur ut versio IX */
interior vacuum
_sectio_versio (
    CredoContextus* c)
{
        Piscina* p = piscina_generare_dynamicum("arca_versio",
                      XVI * MXXIV * MXXIV);
     ArcaAnulus a;
     ArcaAnulus lectus;
             i8 sal[ARCA_SAL_MENSURA];
         chorda prima;
         chorda nona;
         chorda mutata;
 memoriae_index ante;

    (vacuum)c;
    _anulus_fixus(&a, II);
    _sal_fixum(sal, V);
    prima = arca_anulum_sigillare_cum(&a, PHRASIS_FIXA, sal,
        MEMORIA_CELERIS, TRANSITUS_CELER, I, I, p);
    nona  = arca_anulum_sigillare_cum(&a, PHRASIS_FIXA, sal,
        MEMORIA_CELERIS, TRANSITUS_CELER, I, IX, p);
    CREDO_NECESSE(prima.mensura > ARCA_CAPUT_MENSURA);
    CREDO_NECESSE(nona.mensura == prima.mensura);

    CREDO_GRADUS("versio in capite, octeti 60..63; 64..75 nulli");
    CREDO_VERUM(   prima.datum[60] == 0 && prima.datum[61] == 0
                && prima.datum[62] == 0 && prima.datum[63] == I);
    CREDO_VERUM(nona.datum[63] == IX);
    {
        i32 k;
        i32 non_nulli = ZEPHYRUM;

        per (k = LXIV; k < ARCA_CAPUT_MENSURA; k++)
        {
            si (prima.datum[k] != ZEPHYRUM)
            {
                non_nulli++;
            }
        }
        CREDO_AEQUALIS_I32(non_nulli, ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(arca_anuli_versionem_legere(prima), I);
    CREDO_AEQUALIS_I32(arca_anuli_versionem_legere(nona), IX);

    CREDO_GRADUS("versio recta aperit");
    CREDO_VERUM(arca_anulum_aperire(prima, _lit(PHRASIS_FIXA, p), I,
        &lectus, p));
    CREDO_VERUM(arca_anulum_aperire(nona, _lit(PHRASIS_FIXA, p), IX,
        &lectus, p));

    CREDO_GRADUS("claves/1 ut claves/9: recusatum ante Argon2id");
    _anulus_fixus(&lectus, I);
    ante = piscina_summa_usus(p);
    CREDO_FALSUM(arca_anulum_aperire(prima, _lit(PHRASIS_FIXA, p), IX,
        &lectus, p));
    CREDO_VERUM(piscina_summa_usus(p) - ante < (memoriae_index)MXXIV);
    CREDO_VERUM(_nullus(&lectus));
    CREDO_FALSUM(arca_anulum_aperire(nona, _lit(PHRASIS_FIXA, p), I,
        &lectus, p));

    CREDO_GRADUS("numerus in capite mutatus: signum non congruit");
    mutata.datum    = (i8*)piscina_allocare(p,
        (memoriae_index)prima.mensura);
    mutata.mensura  = prima.mensura;
    memcpy(mutata.datum, prima.datum, (size_t)prima.mensura);
    mutata.datum[63] = IX;
    CREDO_AEQUALIS_I32(arca_anuli_versionem_legere(mutata), IX);
    CREDO_FALSUM(arca_anulum_aperire(mutata, _lit(PHRASIS_FIXA, p), IX,
        &lectus, p));

    CREDO_GRADUS("versio 0 recusatur");
    CREDO_AEQUALIS_I32((i32)arca_anulum_sigillare_cum(&a, PHRASIS_FIXA,
        sal, MEMORIA_CELERIS, TRANSITUS_CELER, I, ZEPHYRUM, p).mensura,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)arca_anulum_sigillare(&a, PHRASIS_FIXA,
        ZEPHYRUM, p).mensura, ZEPHYRUM);
    CREDO_FALSUM(arca_anulum_aperire(prima, _lit(PHRASIS_FIXA, p),
        ZEPHYRUM, &lectus, p));
    memcpy(mutata.datum, prima.datum, (size_t)prima.mensura);
    mutata.datum[63] = ZEPHYRUM;
    CREDO_AEQUALIS_I32(arca_anuli_versionem_legere(mutata), ZEPHYRUM);

    CREDO_GRADUS("versionem_legere: non anulus, brevius");
    mutata.mensura = ARCA_CAPUT_MENSURA - I;
    CREDO_AEQUALIS_I32(arca_anuli_versionem_legere(mutata), ZEPHYRUM);
    mutata.mensura = prima.mensura;
    memcpy(mutata.datum, prima.datum, (size_t)prima.mensura);
    mutata.datum[5] = III;
    CREDO_AEQUALIS_I32(arca_anuli_versionem_legere(mutata), ZEPHYRUM);
    piscina_destruere(p);
}

/* arca_anulum_sigillare salem IPSA sumit (recensio I3): duo obiecta
 * eiusdem anuli et phrasis nihil commune habent praeter caput fixum */
interior vacuum
_sectio_sal_fortuitum (
    CredoContextus* c)
{
       Piscina* p = piscina_generare_dynamicum("arca_sal",
                     CC * MXXIV * MXXIV);
    ArcaAnulus a;
    ArcaAnulus lectus;
        chorda primum;
        chorda secundum;
           i32 k;
           i32 pares = ZEPHYRUM;

    (vacuum)c;
    _anulus_fixus(&a, II);
    primum    = arca_anulum_sigillare(&a, PHRASIS_FIXA, VERSIO_FIXA, p);
    secundum  = arca_anulum_sigillare(&a, PHRASIS_FIXA, VERSIO_FIXA, p);
    CREDO_NECESSE(primum.mensura > ARCA_CAPUT_MENSURA);
    CREDO_NECESSE(secundum.mensura == primum.mensura);
    CREDO_OCTETI_AEQUALES(primum.datum, secundum.datum, XVI);
    CREDO_VERUM(memcmp(primum.datum + XVI, secundum.datum + XVI,
        ARCA_SAL_MENSURA) != ZEPHYRUM);
    /* parametri scripti ordinarii */
    CREDO_OCTETI_AEQUALES(primum.datum + XLVIII, secundum.datum
        + XLVIII,
        XXVIII);
    CREDO_VERUM(   primum.datum[49] == I && primum.datum[55] == III
                && primum.datum[59] == I);
    per (k = ARCA_CAPUT_MENSURA; k < (i32)primum.mensura; k++)
    {
        si (primum.datum[k] == secundum.datum[k])
        {
            pares++;
        }
    }
    CREDO_VERUM(pares < XVI);
    CREDO_VERUM(arca_anulum_aperire(primum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    CREDO_VERUM(memcmp(&lectus, &a, magnitudo(a)) == ZEPHYRUM);
    CREDO_VERUM(arca_anulum_aperire(secundum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    piscina_destruere(p);
}

/* caput cum parametris datis: aperire recusat SINE allocatione */
interior vacuum
_hostile (
    CredoContextus* c,
            chorda  bonum,
               i32  memoria,
               i32  transitus,
               i32  lanae)
{
        Piscina* p = piscina_generare_dynamicum("arca_hostile",
                      LXIV * MXXIV);
     ArcaAnulus lectus;
         chorda malum;
 memoriae_index ante;

    (vacuum)c;
    malum.datum    = (i8*)piscina_allocare(p,
        (memoriae_index)bonum.mensura);
    malum.mensura  = bonum.mensura;
    memcpy(malum.datum, bonum.datum, (size_t)bonum.mensura);
    _ordo_magnus(malum.datum + XLVIII, memoria);
    _ordo_magnus(malum.datum + LII, transitus);
    _ordo_magnus(malum.datum + LVI, lanae);
    _anulus_fixus(&lectus, I);
    ante = piscina_summa_usus(p);
    CREDO_FALSUM(arca_anulum_aperire(malum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    /* _lit ipsum paucos octetos sumit; Argon2id >= VIII MiB sumeret */
    CREDO_VERUM(piscina_summa_usus(p) - ante < (memoriae_index)MXXIV);
    CREDO_VERUM(_nullus(&lectus));
    piscina_destruere(p);
}

interior vacuum
_sectio_caput_hostile (
    CredoContextus* c)
{
       Piscina* p = piscina_generare_dynamicum("arca_hostile_fons",
                     XVI * MXXIV * MXXIV);
    ArcaAnulus a;
            i8 sal[ARCA_SAL_MENSURA];
        chorda bonum;
        chorda malum;
    ArcaAnulus lectus;

    _anulus_fixus(&a, I);
    _sal_fixum(sal, III);
    bonum = arca_anulum_sigillare_cum(&a, PHRASIS_FIXA, sal,
        MEMORIA_CELERIS, TRANSITUS_CELER, I, VERSIO_FIXA, p);
    CREDO_NECESSE(bonum.mensura > ZEPHYRUM);

    CREDO_GRADUS("memoria IV GiB; I GiB + I; infra minimum; 0");
    _hostile(c, bonum, (i32)4194304, TRANSITUS_CELER, I);
    _hostile(c, bonum, ARCA_ARGON2ID_MEMORIA_MAXIMA + I,
        TRANSITUS_CELER, I);
    _hostile(c, bonum, ARCA_ARGON2ID_MEMORIA_MINIMA - I,
        TRANSITUS_CELER, I);
    _hostile(c, bonum, ZEPHYRUM, TRANSITUS_CELER, I);
    _hostile(c, bonum, 0xffffffff, TRANSITUS_CELER, I);
    CREDO_GRADUS("fines lectionis (recensio M1): servus I GiB");
    /* piscina_allocare in defectu processum finit: caput hostile
     * intra fines restitutionem necaret - fines ergo infra CCLVI MiB
     * et VIII transitus */
    CREDO_VERUM(ARCA_ARGON2ID_MEMORIA_MAXIMA <= (i32)262144);
    CREDO_VERUM(ARCA_ARGON2ID_TRANSITUS_MAXIMI <= VIII);
    CREDO_VERUM(ARCA_ARGON2ID_MEMORIA <= ARCA_ARGON2ID_MEMORIA_MAXIMA);
    CREDO_GRADUS("transitus 0 et maximum + I");
    _hostile(c, bonum, MEMORIA_CELERIS, ZEPHYRUM, I);
    _hostile(c, bonum, MEMORIA_CELERIS,
        ARCA_ARGON2ID_TRANSITUS_MAXIMI + I, I);
    CREDO_GRADUS("lanae 0 et IX");
    _hostile(c, bonum, MEMORIA_CELERIS, TRANSITUS_CELER, ZEPHYRUM);
    _hostile(c, bonum, MEMORIA_CELERIS, TRANSITUS_CELER, IX);

    CREDO_GRADUS("octeti 64..75 non nulli; genus non IV; nimis magnum");
    malum.datum    = (i8*)piscina_allocare(p,
        (memoriae_index)(bonum.mensura + VIII * MXXIV));
    malum.mensura  = bonum.mensura;
    memcpy(malum.datum, bonum.datum, (size_t)bonum.mensura);
    malum.datum[LXXV] = I;
    CREDO_FALSUM(arca_anulum_aperire(malum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    memcpy(malum.datum, bonum.datum, (size_t)bonum.mensura);
    malum.datum[V] = III;
    CREDO_FALSUM(arca_anulum_aperire(malum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    memcpy(malum.datum, bonum.datum, (size_t)bonum.mensura);
    malum.mensura = bonum.mensura + VIII * MXXIV;
    CREDO_FALSUM(arca_anulum_aperire(malum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));

    CREDO_GRADUS("parametri mutati intra fines: clavis alia");
    memcpy(malum.datum, bonum.datum, (size_t)bonum.mensura);
    malum.mensura = bonum.mensura;
    _ordo_magnus(malum.datum + LII, II);
    CREDO_FALSUM(arca_anulum_aperire(malum, _lit(PHRASIS_FIXA, p),
        VERSIO_FIXA,
        &lectus, p));
    piscina_destruere(p);
}

interior vacuum
_sectio_sine_secreto (
    CredoContextus* c)
{
       Piscina* p = piscina_generare_dynamicum("arca_sine_secreto",
                     XVI * MXXIV * MXXIV);
    ArcaAnulus a;
            i8 sal[ARCA_SAL_MENSURA];
        chorda obiectum;
        chorda textus;
           i32 m;

    (vacuum)c;
    _anulus_fixus(&a, III);
    _sal_fixum(sal, IV);
    obiectum = arca_anulum_sigillare_cum(&a, PHRASIS_FIXA, sal,
        MEMORIA_CELERIS, TRANSITUS_CELER, I, VERSIO_FIXA, p);
    CREDO_NECESSE(obiectum.mensura > ZEPHYRUM);
    textus = arca_anulum_scribere(&a, p);

    CREDO_FALSUM(_continet(obiectum, (constans i8*)PHRASIS_FIXA,
        (i32)strlen(PHRASIS_FIXA)));
    CREDO_FALSUM(_continet(obiectum, (constans i8*)"furca", V));
    CREDO_FALSUM(_continet(obiectum, (constans i8*)"1109NF60", VIII));
    CREDO_FALSUM(_continet(obiectum, a.nomina, ARCA_CLAVIS));
    per (m = ZEPHYRUM; m < a.numerus; m++)
    {
        CREDO_FALSUM(_continet(obiectum, a.magistrae[m], ARCA_CLAVIS));
    }
    /* textus anuli (hex) non planus: linea prima et identitas */
    CREDO_FALSUM(_continet(obiectum, (constans i8*)"arca-anulus", XI));
    CREDO_FALSUM(_continet(obiectum, (constans i8*)ARCA_FIXA, XXVI));
    CREDO_FALSUM(_continet(obiectum, textus.datum + XLVIII, XXXII));
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "verba", _sectio_verba, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ex octetis", _sectio_ex_octetis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "generare", _sectio_generare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "indulgentia", _sectio_indulgentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusatio", _sectio_recusatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "anulus sub phrasi", _sectio_anulus_sub_phrasi, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "anulus aureus", _sectio_aureus, NIHIL, NIHIL, "gravis", NIHIL },
    { "versio", _sectio_versio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sal fortuitum", _sectio_sal_fortuitum, NIHIL, NIHIL, "gravis",
        NIHIL },
    { "caput hostile", _sectio_caput_hostile, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "sine secreto", _sectio_sine_secreto, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca_phrasis", SECTIONES);
}
