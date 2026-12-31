/* stelae_notae.c - vide stelae_notae.h */

#include "stelae_notae.h"
#include "ductus.h"
#include "hortus.h"
#include "kana.h"
#include <stdio.h>
#include <string.h>

#define LITTERARUM_SCRIPTURAE  46u     /* quae ductus habent */
#define KATAKANA_POST          X
#define KATAKANA_QUARTUS       IV
#define PARTES                 VII
#define NUMERUS_LITTERAE       XVI

/* ordine quo mercator eas saepissime dicit (numeratae in sermonibus
 * eius); quas nondum dicit post eas */
hic_manens constans character* constans ORDO_HIRAGANA =
    "すてまよのこかいはくりんにともうたあね"
    "ちれへつそなしをさせきけやめひるわら"
    "おえみふゆほろむぬ";
hic_manens constans character* constans ORDO_KATAKANA =
    "スラカアナクマテントイムタツシユ"
    "ルリロコニサキチハフレミメモノウ"
    "エオセソケネヒヘホヤヨワヲヌ";

/* { runa, locus, verbum, id, anglice }. Verba lectione sola: littera
 * lapidis prima eorum est */
hic_manens constans StelaeVerbum VERBA[] = {
    { 0x304B, STELAE_AD_AQUAM, "かわ", "flumen", "river" },
    { 0x3053, STELAE_AD_AQUAM, "こおり", "glacies", "ice" },
    { 0x3046, STELAE_AD_AQUAM, "うみ", "mare", "sea" },
    { 0x306A, STELAE_AD_AQUAM, "なみ", "unda", "wave" },
    { 0x306B, STELAE_AD_AQUAM, "にじ", "iris", "rainbow" },
    { 0x306C, STELAE_AD_AQUAM, "ぬま", "palus", "marsh" },
    { 0x307F, STELAE_AD_AQUAM, "みず", "aqua", "water" },
    { 0x3044, STELAE_IN_COLLE, "いわ", "saxum", "rock" },
    { 0x304F, STELAE_IN_COLLE, "くも", "nubes", "cloud" },
    { 0x305F, STELAE_IN_COLLE, "たに", "vallis", "valley" },
    { 0x305D, STELAE_IN_COLLE, "そら", "caelum", "sky" },
    { 0x3055, STELAE_IN_COLLE, "さか", "clivus", "slope" },
    { 0x304A, STELAE_IN_COLLE, "おか", "collis", "hill" },
    { 0x307B, STELAE_IN_COLLE, "ほし", "stella", "star" },
    { 0x3084, STELAE_IN_COLLE, "やま", "mons", "mountain" },
    { 0x3086, STELAE_IN_COLLE, "ゆき", "nix", "snow" },
    { 0x3082, STELAE_AD_SILVAM, "もり", "silva", "forest" },
    { 0x3068, STELAE_AD_SILVAM, "とり", "avis", "bird" },
    { 0x306D, STELAE_AD_SILVAM, "ね", "radix", "root" },
    { 0x305B, STELAE_AD_SILVAM, "せみ", "cicada", "cicada" },
    { 0x304D, STELAE_AD_SILVAM, "き", "arbor", "tree" },
    { 0x3048, STELAE_AD_SILVAM, "えだ", "ramus", "branch" },
    { 0x3075, STELAE_AD_SILVAM, "ふくろう", "noctua", "owl" },
    { 0x308A, STELAE_AD_SILVAM, "りんご", "malum", "apple" },
    { 0x306E, STELAE_IN_PRATO, "の", "campus", "field" },
    { 0x306F, STELAE_IN_PRATO, "はな", "flos", "flower" },
    { 0x3061, STELAE_IN_PRATO, "ちょう", "papilio", "butterfly" },
    { 0x3064, STELAE_IN_PRATO, "つち", "terra", "soil" },
    { 0x3080, STELAE_IN_PRATO, "むし", "insectum", "insect" },
    { 0x3081, STELAE_IN_PRATO, "め", "germen", "sprout" },
    { 0x3089, STELAE_IN_PRATO, "らん", "orchis", "orchid" },
    { 0x307E, STELAE_AD_CASTELLUM, "まど", "fenestra", "window" },
    { 0x3078, STELAE_AD_CASTELLUM, "へい", "murus", "wall" },
    { 0x308C, STELAE_AD_CASTELLUM, "れんが", "later", "brick" },
    { 0x3057, STELAE_AD_CASTELLUM, "しろ", "castellum", "castle" },
    { 0x308D, STELAE_AD_CASTELLUM, "ろうそく", "candela",
        "candle" },
    { 0x3059, STELAE_AD_ANTRUM, "すいしょう", "crystallus",
        "crystal" },
    { 0x3042, STELAE_AD_ANTRUM, "あな", "foramen", "hole" },
    { 0x308B, STELAE_AD_ANTRUM, "るり", "lazuli", "lapis lazuli" },
    { 0x3088, STELAE_AD_CASTRA, "よる", "nox", "night" },
    { 0x3051, STELAE_AD_CASTRA, "けむり", "fumus", "smoke" },
    { 0x3072, STELAE_AD_CASTRA, "ひ", "ignis", "fire" },
    { 0x308F, STELAE_AD_CASTRA, "わら", "stramentum", "straw" },
    { 0x3066, STELAE_UBIQUE, "て", "manus", "hand" }
};

#define VERBORUM  ((i32)(magnitudo(VERBA) / magnitudo(VERBA[ZEPHYRUM])))

vacuum
stelae_notas_incipere (
    StelaeNotae* n)
{
    memset(n, ZEPHYRUM, magnitudo(*n));
}

interior b32
_idem (
    constans StelaeId* a,
    constans StelaeId* b)
{
    redde a->terrenum == b->terrenum && a->orbis == b->orbis
        && a->cella_x == b->cella_x && a->cella_z == b->cella_z
        && a->castrorum == b->castrorum;
}

constans StelaeNota*
stelae_nota (
    constans StelaeNotae* n,
       constans StelaeId* id)
{
    i32 k;

    per (k = ZEPHYRUM; k < n->numerus; k++)
    {
        si (_idem(&n->notae[k].id, id))
        {
            redde &n->notae[k];
        }
    }
    redde NIHIL;
}


/* ==================================================
 * Electio
 * ================================================== */

constans StelaeVerbum*
stelae_verbum (
    i32 runa)
{
    i32 k;

    per (k = ZEPHYRUM; k < VERBORUM; k++)
    {
        si (VERBA[k].runa == runa)
        {
            redde &VERBA[k];
        }
    }
    redde NIHIL;
}

i32
stelae_runa_signi (
    i32 signum)
{
    i32 k;

    per (k = ZEPHYRUM; k < ductus_litterarum; k++)
    {
        si (hortus_signum_runae(ductus_litterae[k].runa) == signum)
        {
            redde ductus_litterae[k].runa;
        }
    }
    redde ZEPHYRUM;
}

/* littera k-ta ordinis; omnes III octetos habent */
interior i32
_runa_ordinis (
    constans character* ordo,
                   i32  k)
{
    constans character* q = ordo + k * III;

    redde (((i32)(insignatus character)q[ZEPHYRUM] & 0x0Fu) << XII)
        | (((i32)(insignatus character)q[I] & 0x3Fu) << VI)
        | ((i32)(insignatus character)q[II] & 0x3Fu);
}

/* in lapide alio iam aperta, etsi nondum ducta */
interior b32
_reservatum (
    constans StelaeNotae* n,
                     i32  signum)
{
    i32 k;

    per (k = ZEPHYRUM; k < n->numerus; k++)
    {
        si (n->notae[k].signum == signum)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* ex primis quae desunt. ERUDITIO_NULLUM: nulla deest */
interior i32
_ex_ordine (
    constans StelaeNotae* n,
       constans Eruditio* e,
             StelaeLocus  locus,
      constans character* ordo)
{
    i32 prima = ERUDITIO_NULLUM;
    i32 visae = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < LITTERARUM_SCRIPTURAE
        && visae < STELAE_PROPINQUAE; k++)
    {
                          i32  runa    = _runa_ordinis(ordo, k);
                          i32  signum  = hortus_signum_runae(runa);
        constans StelaeVerbum* verbum;

        si (   eruditio_signum_notum(e, LINGUA_IAPONICA, signum)
            || _reservatum(n, signum))
        {
            perge;
        }
        visae++;
        prima   = prima == ERUDITIO_NULLUM ? signum : prima;
        verbum  = stelae_verbum(runa);
        si (   locus         != STELAE_AD_CASTRA && verbum
            && verbum->locus == locus)
        {
            redde signum;
        }
    }
    redde prima;
}

/* omnes notae aut reservatae: aperta alibi sed ignota, deinde minime
 * exercita; ordine usus */
interior i32
_minime_exercita (
    constans Eruditio* e)
{
    i32 optimum  = hortus_signum_runae(_runa_ordinis(ORDO_HIRAGANA,
        ZEPHYRUM));
    i32 minimum  = ERUDITIO_EXERCITIA_MAXIMA + I;
    i32 k;

    per (k = ZEPHYRUM; k < II * LITTERARUM_SCRIPTURAE; k++)
    {
        i32 signum = hortus_signum_runae(k < LITTERARUM_SCRIPTURAE
            ? _runa_ordinis(ORDO_HIRAGANA, k)
            : _runa_ordinis(ORDO_KATAKANA, k - LITTERARUM_SCRIPTURAE));
        i32 n      = eruditio_signi_exercitia(e, LINGUA_IAPONICA,
            signum);

        si (!eruditio_signum_notum(e, LINGUA_IAPONICA, signum))
        {
            redde signum;
        }
        si (n < minimum)
        {
            minimum = n;
            optimum = signum;
        }
    }
    redde optimum;
}

i32
stelae_signum_eligere (
    constans StelaeNotae* n,
       constans Eruditio* e,
             StelaeLocus  locus)
{
    constans character* primus    = ORDO_HIRAGANA;
    constans character* secundus  = ORDO_KATAKANA;
                   i32  sumptae   = eruditio_signa_numerare(e,
                       LINGUA_IAPONICA);
                   i32 signum;
                   i32 k;

    per (k = ZEPHYRUM; k < n->numerus; k++)
    {
        si (   !n->notae[k].perfecta
            && !eruditio_signum_notum(e, LINGUA_IAPONICA,
                n->notae[k].signum))
        {
            sumptae++;
        }
    }
    si (   sumptae >= KATAKANA_POST
        && (sumptae - KATAKANA_POST) % KATAKANA_QUARTUS
            == KATAKANA_QUARTUS - I)
    {
        primus    = ORDO_KATAKANA;
        secundus  = ORDO_HIRAGANA;
    }
    signum = _ex_ordine(n, e, locus, primus);
    signum = signum == ERUDITIO_NULLUM
        ? _ex_ordine(n, e, locus, secundus) : signum;
    redde signum == ERUDITIO_NULLUM ? _minime_exercita(e) : signum;
}


/* ==================================================
 * Notae
 * ================================================== */

interior vacuum
_addere (
             StelaeNotae* n,
     constans StelaeNota* nota)
{
    si (n->numerus >= STELAE_NOTARUM)
    {
        i32 k = ZEPHYRUM;

        /* vetustissima perfecta; si nulla, vetustissima */
        dum (k < STELAE_NOTARUM && !n->notae[k].perfecta)
        {
            k++;
        }
        k = k < STELAE_NOTARUM ? k : ZEPHYRUM;
        memmove(&n->notae[k], &n->notae[k + I],
            (STELAE_NOTARUM - I - k) * magnitudo(StelaeNota));
        n->numerus--;
    }
    n->notae[n->numerus++] = *nota;
}

constans StelaeNota*
stelam_aperire (
             StelaeNotae* n,
       constans Eruditio* e,
       constans StelaeId* id,
             StelaeLocus  locus)
{
    constans StelaeNota* prior = stelae_nota(n, id);
             StelaeNota  nova;

    si (prior)
    {
        redde prior;
    }
    memset(&nova, ZEPHYRUM, magnitudo(nova));
    nova.id      = *id;
    nova.signum  = stelae_signum_eligere(n, e, locus);
    _addere(n, &nova);
    redde &n->notae[n->numerus - I];
}

StelaeFructus
stelam_perficere (
          StelaeNotae* n,
             Eruditio* e,
    constans StelaeId* id)
{
    i32 k;

    per (k = ZEPHYRUM; k < n->numerus; k++)
    {
        StelaeNota* nota = &n->notae[k];
               b32  prior;

        si (!_idem(&nota->id, id))
        {
            perge;
        }
        prior           = nota->perfecta != ZEPHYRUM;
        nota->perfecta  = I;
        si (eruditio_signum_discere(e, LINGUA_IAPONICA, nota->signum))
        {
            redde STELAE_LITTERA_NOVA;
        }
        (vacuum)eruditio_signum_exercere(e, LINGUA_IAPONICA,
            nota->signum);
        redde prior ? STELAE_EXERCITA : STELAE_GLANS;
    }
    redde STELAE_EXERCITA;
}


/* ==================================================
 * Textus
 * ================================================== */

vacuum
stelae_notas_scribere (
    constans StelaeNotae* n,
               character* textus)
{
    i32 k;

    *textus = '\0';
    per (k = ZEPHYRUM; k < n->numerus; k++)
    {
        constans StelaeNota* a = &n->notae[k];

        textus += sprintf(textus, "%d:%d:%d:%d:%u:%u:%u,",
            (integer)a->id.terrenum, (integer)a->id.orbis,
            (integer)a->id.cella_x, (integer)a->id.cella_z,
            (insignatus integer)a->id.castrorum,
            (insignatus integer)a->signum,
            (insignatus integer)a->perfecta);
    }
}

/* numerus unus ante @finis; locus ultra finem it. FALSUM: pravus */
interior b32
_numerum_legere (
    chorda  textus,
       i32* locus,
        i8  finis,
       s32* valor)
{
    s64 v       = ZEPHYRUM;
    b32 minus   = *locus < textus.mensura
        && textus.datum[*locus] == (i8)'-';
    i32 primus;

    *locus += minus ? I : ZEPHYRUM;
    primus = *locus;
    dum (   *locus < textus.mensura && textus.datum[*locus] >= (i8)'0'
         && textus.datum[*locus] <= (i8)'9'
         && *locus - primus < NUMERUS_LITTERAE)
    {
        v = v * X + (s64)(textus.datum[*locus] - (i8)'0');
        (*locus)++;
    }
    si (   *locus               == primus || *locus >= textus.mensura
        || textus.datum[*locus] != finis || v > 2147483647)
    {
        redde FALSUM;
    }
    (*locus)++;
    *valor = (s32)(minus ? -v : v);
    redde VERUM;
}

vacuum
stelae_notas_legere (
    StelaeNotae* n,
         chorda  textus)
{
    i32 locus = ZEPHYRUM;

    stelae_notas_incipere(n);
    dum (locus < textus.mensura)
    {
        StelaeNota nota;
               s32 v[PARTES];
               i32 k;
               b32 bona = VERUM;

        per (k = ZEPHYRUM; bona && k < PARTES; k++)
        {
            bona = _numerum_legere(textus, &locus, k + I < PARTES
                ? (i8)':' : (i8)',', &v[k]);
        }
        si (!bona)
        {
            dum (   locus < textus.mensura
                 && textus.datum[locus] != (i8)',')
            {
                locus++;
            }
            locus++;
            perge;
        }
        memset(&nota, ZEPHYRUM, magnitudo(nota));
        nota.id.terrenum   = v[ZEPHYRUM];
        nota.id.orbis      = v[I];
        nota.id.cella_x    = v[II];
        nota.id.cella_z    = v[III];
        nota.id.castrorum  = (i32)v[IV];
        nota.signum        = (i32)v[V];
        nota.perfecta      = (i32)v[VI];
        si (   nota.id.castrorum              <= I && nota.perfecta <= I
            && stelae_runa_signi(nota.signum) != ZEPHYRUM
            && !stelae_nota(n, &nota.id))
        {
            _addere(n, &nota);
        }
    }
}

s32
stelae_orbis_clavis (
    s32 latus,
    b32 ex_saxis)
{
    redde ex_saxis ? -latus : latus;
}
