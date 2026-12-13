/* probatio_auris_relatio.c - relatio, JSON, collatio (auris_relatio.h;
 * auris planum T8)
 *
 * Relatio: sectiones ordine fixo, stereo solum in stereo, vitia,
 * tabula temporis ad XL ordines (sonus brevis: ordo per tabulam),
 * numeri finiti semper. JSON per json_legere relectum. Collatio:
 * verba (B ad A), A contra A nullae differentiae, formae diversae
 * (Review Focus V). */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "json.h"
#include "auris.h"
#include "auris_relatio.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI_DUPLEX 3.14159265358979323846

interior f32*
_sinus (
         f64  amplitudo,
         f64  frequentia_soni,
         i32  quadra,
         i32  frequentia,
     Piscina* p)
{
    f32* x = (f32*)piscina_allocare(p, (memoriae_index)(quadra + I)
                                       * magnitudo(f32));
    i32 t;

    per (t = ZEPHYRUM; t < quadra; t++)
    {
        x[t] = (f32)(amplitudo * sin(II * PI_DUPLEX * frequentia_soni
                                     * (f64)t / (f64)frequentia));
    }
    redde x;
}

/* relatio ut chorda */
interior chorda
_relatio (
    constans AurisAnalysis* a,
        constans character* fons,
                   Piscina* p)
{
    ChordaAedificator* t = chorda_aedificator_creare(p, MMXLVIII);

    auris_relationem_scribere(a, chorda_ex_literis(fons, p), t);
    redde chorda_aedificator_spectare(t);
}

/* locus literarum in chorda ab 'ab', aut -1 */
interior s32
_invenire (
                chorda  c,
                   s32  ab,
    constans character* literae)
{
    i32 n = (i32)strlen(literae);
    i32 k;

    per (k = (i32)ab; k + n <= c.mensura; k++)
    {
        si (memcmp(c.datum + k, literae, n) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

/* omnes literae ordine inveniuntur? */
interior b32
_ordine (
                  chorda  c,
    constans character* constans* literae,
                     i32  numerus)
{
    s32 ab = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ab = _invenire(c, ab, literae[k]);
        si (ab < 0)
        {
            imprimere("  deest (ordine): '%s'\n", literae[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* ordines tabulae temporis: lineae post "\ntempus" incipientes "  "
 * et cifra */
interior i32
_ordines_temporis (
    chorda c)
{
    s32 k = _invenire(c, ZEPHYRUM, "\ntempus");
    i32 n = ZEPHYRUM;

    si (k < 0)
    {
        redde ZEPHYRUM;
    }
    per (; (i32)k + IV < c.mensura; k++)
    {
        si (   c.datum[k]       == '\n' && c.datum[k + I] == ' '
            && c.datum[k + II]  == ' ' && c.datum[k + III] >= '0'
            && c.datum[k + III] <= '9')
        {
            n++;
        }
    }
    redde n;
}

interior b32
_littera (
    i8 c)
{
    redde (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

/* nec "nan" nec "inf" ut verbum integrum (litterae nullae ante aut
 * post: "infimum", "sonans" licent) */
interior b32
_verbum_integrum (
                chorda  c,
    constans character* verbum)
{
    s32 k = ZEPHYRUM;
    i32 n = (i32)strlen(verbum);

    dum ((k = _invenire(c, k, verbum)) >= 0)
    {
        i32 locus  = (i32)k;
        b32 ante   = locus > ZEPHYRUM && _littera(c.datum[locus - I]);
        b32 post = locus + n < c.mensura
            && _littera(c.datum[locus + n]);

        si (!ante && !post)
        {
            imprimere("  non finitum: '%.40s'\n",
                      (constans character*)c.datum + (k > X ? k
                          - X : 0));
            redde VERUM;
        }
        k++;
    }
    redde FALSUM;
}

interior b32
_finita_relatio (
    chorda c)
{
    redde !_verbum_integrum(c, "nan") && !_verbum_integrum(c, "NaN")
          && !_verbum_integrum(c, "inf");
}

interior vacuum
_relatio_probare (
    CredoContextus* c)
{
    hic_manens constans character* constans ordo[XIII] = {
        "auris: sinus", "duratio", "summarium", "\n  gradus",
        "\n  sonoritas", "\n  involucrum", "\n  bandae", "\n  forma",
        "\n  altitudo", "\n  chroma", "\nvitia: nulla", "\npartialia",
        "\ntempus"
    };
          Piscina* p;
              f32* x;
              f32* y;
    AurisAnalysis* a;
           chorda  r;
              i32  t;
              f32  nihil = 0.0f;

    (vacuum)c;
    p = piscina_generare_dynamicum("relatio", 16777216);
    x = _sinus(0.5, 440.0, 48000, 48000, p);
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    CREDO_NECESSE(a != NIHIL);
    r = _relatio(a, "sinus", p);
    CREDO_VERUM(_ordine(r, ordo, XIII));
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  stereo") < 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  sutura") < 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "A4 +0") >= 0);
    CREDO_VERUM(_finita_relatio(r));
    /* circulus: linea sutura etiam sana (CDXL cycli integri) */
    {
        AurisOptiones o;

        o.circulus  = VERUM;
        o.ordines   = ZEPHYRUM;
        a           = auris_metiri(x, 48000, I, 48000, &o, p);
        r           = _relatio(a, "circulus", p);
        CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  sutura      saltus ")
                    >= 0);
        CREDO_VERUM(_invenire(r, ZEPHYRUM, " · sana\n") >= 0);
    }
    /* stereo et vitium */
    y = (f32*)piscina_allocare(p, 96000 * magnitudo(f32));
    per (t = ZEPHYRUM; t < 48000; t++)
    {
        y[t * II]      = x[t];
        y[t * II + I]  = x[t] * 0.5f;
    }
    y[48000]  += 0.6f;
    a         = auris_metiri(y, 48000, II, 48000, NIHIL, p);
    r         = _relatio(a, "stereo", p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  stereo") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\nvitia:\n") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "crepitus") >= 0);
    /* tabula temporis: III minuta mono -> XL ordines summum */
    {
        f32* longus_sonus = _sinus(0.3, 220.0, 8640000, 48000, p);

        a = auris_metiri(longus_sonus, 8640000, I, 48000, NIHIL, p);
        r = _relatio(a, "longus", p);
        CREDO_AEQUALIS_I32(_ordines_temporis(r),
                           AURIS_RELATIO_ORDINES_MAXIMI);
    }
    /* 0.1 s: ordo per tabulam */
    a = auris_metiri(x, 4800, I, 48000, NIHIL, p);
    r = _relatio(a, "brevis", p);
    CREDO_AEQUALIS_I32(_ordines_temporis(r), a->tabularum_numerus);
    /* finita: silentium, exemplum unum, NaN, banda absens */
    per (t = ZEPHYRUM; t < 4800; t++)
    {
        y[t] = 0.0f;
    }
    a = auris_metiri(y, 4800, I, 48000, NIHIL, p);
    r = _relatio(a, "silentium", p);
    CREDO_VERUM(_finita_relatio(r));
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "-120") >= 0);
    a = auris_metiri(y, I, I, 48000, NIHIL, p);
    CREDO_VERUM(_finita_relatio(_relatio(a, "unum", p)));
    x[10]  = nihil / nihil;
    a      = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    r      = _relatio(a, "nonfinitum", p);
    CREDO_VERUM(_finita_relatio(r));
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "non finita") >= 0);
    x = _sinus(0.5, 1000.0, 8000, 8000, p);
    a = auris_metiri(x, 8000, I, 8000, NIHIL, p);
    r = _relatio(a, "octo", p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "absens") >= 0);
    CREDO_VERUM(_finita_relatio(r));
    piscina_destruere(p);
}

interior vacuum
_json_probare (
    CredoContextus* c)
{
             Piscina* p;
                 f32* x;
       AurisAnalysis* a;
   ChordaAedificator* t;
        JsonResultus  res;
           JsonValor* tabulae;
           JsonValor* prima;

    (vacuum)c;
    p        = piscina_generare_dynamicum("relatio_json", 16777216);
    x        = _sinus(0.5, 440.0, 24000, 48000, p);
    x[1000]  += 0.6f;
    a        = auris_metiri(x, 24000, I, 48000, NIHIL, p);
    t        = chorda_aedificator_creare(p, MMXLVIII);
    CREDO_VERUM(auris_json_scribere(a, chorda_ex_literis("j", p), t,
        p));
    res = json_legere(chorda_aedificator_spectare(t), p);
    CREDO_NECESSE(res.successus);
    CREDO_VERUM(json_objectum_habet(res.radix, "fons"));
    CREDO_VERUM(json_objectum_habet(res.radix, "summarium"));
    CREDO_VERUM(json_objectum_habet(res.radix, "vitia"));
    CREDO_VERUM(json_objectum_habet(res.radix, "initia"));
    CREDO_VERUM(json_objectum_habet(res.radix, "partialia"));
    tabulae = json_objectum_capere(res.radix, "tabulae");
    CREDO_NECESSE(tabulae != NIHIL);
    CREDO_AEQUALIS_I32(json_tabulatum_numerus(tabulae),
                       a->tabularum_numerus);
    prima = json_tabulatum_obtinere(tabulae, III);
    CREDO_F64_PROXIMUS(json_ad_fluitans(json_objectum_capere(prima,
                                                             "tempus")),
                       (f64)a->tabulae[III].tempus, 1e-5);
    CREDO_AEQUALIS_I32(json_tabulatum_numerus(
                           json_objectum_capere(res.radix, "vitia")),
                       a->vitiorum_numerus);
    /* sutura sine circulo: null */
    CREDO_VERUM(json_est_nullum(json_objectum_capere(
        json_objectum_capere(res.radix, "summarium"), "sutura")));
    piscina_destruere(p);
}

/* collatio ut chorda */
interior chorda
_collatio (
    constans AurisAnalysis* a,
    constans AurisAnalysis* b,
                   Piscina* p)
{
    ChordaAedificator* t = chorda_aedificator_creare(p, MMXLVIII);

    auris_conferre(a, chorda_ex_literis("A", p), b,
                   chorda_ex_literis("B", p), t);
    redde chorda_aedificator_spectare(t);
}

interior f32*
_impetus (
        i32  impetus,
        i32  quadra,
    Piscina* p)
{
    f32* x = _sinus(0.5, 600.0, quadra, 48000, p);
    i32  t;

    per (t = ZEPHYRUM; t < impetus && t < quadra; t++)
    {
        x[t] *= (f32)t / (f32)impetus;
    }
    redde x;
}

interior vacuum
_conferre_probare (
    CredoContextus* c)
{
          Piscina* p;
              f32* x;
              f32* y;
    AurisAnalysis* a;
    AurisAnalysis* b;
           chorda  r;
              i32  t;

    (vacuum)c;
    p = piscina_generare_dynamicum("relatio_collatio", 16777216);
    a = auris_metiri(_sinus(0.5, 1000.0, 48000, 48000, p), 48000, I,
                     48000, NIHIL, p);
    b = auris_metiri(_sinus(0.5, 2000.0, 48000, 48000, p), 48000, I,
                     48000, NIHIL, p);
    r = _collatio(a, b, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "acutior") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "altior 1200 cents") >= 0);
    r = _collatio(b, a, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "obscurior") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "humilior 1200 cents") >= 0);
    /* impetus: A lentus (C ms), B celer (II ms) */
    a = auris_metiri(_impetus(4800, 48000, p), 48000, I, 48000, NIHIL,
        p);
    b = auris_metiri(_impetus(96, 48000, p), 48000, I, 48000, NIHIL, p);
    r = _collatio(a, b, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "impetus acrior") >= 0);
    /* A contra A */
    r = _collatio(a, a, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "nullae differentiae") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "verba:") < 0);
    /* formae diversae (RF V): mono 48000 contra stereo 22050 */
    x = _sinus(0.5, 440.0, 48000, 48000, p);
    a = auris_metiri(x, 48000, I, 48000, NIHIL, p);
    y = (f32*)piscina_allocare(p, 44100 * II * magnitudo(f32));
    per (t = ZEPHYRUM; t < 44100; t++)
    {
        f32 v = (f32)(0.5 * sin(II * PI_DUPLEX * 440.0 * (f64)t
                                / 22050.0));

        y[t * II]      = v;
        y[t * II + I]  = v;
    }
    b = auris_metiri(y, 44100, II, 22050, NIHIL, p);
    r = _collatio(a, b, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  forma: A mono") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "B stereo") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "22050 Hz") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  gradus") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "longior") >= 0);
    piscina_destruere(p);
}

/* recensio finalis I6 (sonoritas soni brevis) et I7 (collatio: valores
 * ambo, differentia, bandae, stereo, ambitus) */
interior vacuum
_recensio_probare (
    CredoContextus* c)
{
              Piscina* p;
                  f32* y;
        AurisAnalysis* a;
        AurisAnalysis* b;
    ChordaAedificator* t;
         JsonResultus  res;
               chorda  r;
                  i32  k;

    (vacuum)c;
    p = piscina_generare_dynamicum("relatio_recensio", 16777216);

    /* I6: sonus CC ms - sonoritas BS.1770 nulla, non "-120 LUFS" */
    a = auris_metiri(_sinus(0.5, 440.0, 9600, 48000, p), 9600, I, 48000,
                     NIHIL, p);
    r = _relatio(a, "brevis", p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "sonoritas   nimis brevis")
        >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "-120.0 LUFS") < 0);
    t = chorda_aedificator_creare(p, MMXLVIII);
    CREDO_VERUM(auris_json_scribere(a, chorda_ex_literis("b", p), t,
        p));
    res = json_legere(chorda_aedificator_spectare(t), p);
    CREDO_NECESSE(res.successus);
    {
        JsonValor* so = json_objectum_capere(json_objectum_capere(
                            res.radix, "summarium"), "sonoritas");

        CREDO_VERUM(json_est_nullum(json_objectum_capere(so,
                                                         "integrata")));
    }
    /* sonus longus: numerus manet */
    b = auris_metiri(_sinus(0.5, 440.0, 48000, 48000, p), 48000, I,
                     48000, NIHIL, p);
    r = _relatio(b, "longus", p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, " LUFS · ambitus ") >= 0);

    /* I7: collatio - valores, differentia, bandae, sonoritas */
    a = auris_metiri(_sinus(0.5, 1000.0, 48000, 48000, p), 48000, I,
                     48000, NIHIL, p);
    b = auris_metiri(_sinus(0.25, 2400.0, 48000, 48000, p), 48000, I,
                     48000, NIHIL, p);
    r = _collatio(a, b, p);
    imprimere("%.*s", (integer)r.mensura, (constans character*)r.datum);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "rms -9.0 / -15.1 (-6.0) dBFS")
                >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "centrum 1000 / 2400 (+1400) Hz")
                >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  sonoritas   integrata ")
        >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, " LU\n") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  bandae      infimum ")
        >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM,
                          "dominans medium / medium acutum") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "\n  stereo") < 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "altitudo    B5 +22 / -\n")
        >= 0);
    r = _collatio(auris_metiri(_sinus(0.5, 440.0, 48000, 48000, p),
        48000,
                               I, 48000, NIHIL, p),
                  auris_metiri(_sinus(0.5, 880.0, 48000, 48000, p),
                  48000,
                               I, 48000, NIHIL, p), p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, " (+1200) cents\n") >= 0);
    /* latus tacitum: impetus "-", non "-1000" */
    y = (f32*)piscina_allocare(p, 48000 * magnitudo(f32));
    per (k = ZEPHYRUM; k < 48000; k++)
    {
        y[k] = 0.0f;
    }
    b = auris_metiri(y, 48000, I, 48000, NIHIL, p);
    r = _collatio(a, b, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "-1000") < 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "impetus 0 / - ms") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "centrum 1000 / - Hz") >= 0);
    /* mono contra stereo: linea stereo */
    y = (f32*)piscina_allocare(p, 48000 * II * magnitudo(f32));
    per (k = ZEPHYRUM; k < 48000; k++)
    {
        f32 v = (f32)(0.5 * sin(II * PI_DUPLEX * 1000.0 * (f64)k
                                / 48000.0));

        y[k * II]      = v;
        y[k * II + I]  = 0.5f * v;
    }
    b = auris_metiri(y, 48000, II, 48000, NIHIL, p);
    r = _collatio(a, b, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM,
        "\n  stereo      correlatio mono / "
                                       "1.00") >= 0);
    /* A contra A: differentiae nullae, verba nulla */
    r = _collatio(a, a, p);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "(+0.0)") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "nullae differentiae") >= 0);
    CREDO_VERUM(_invenire(r, ZEPHYRUM, "(-0") < 0);
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "relatio", _relatio_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "JSON", _json_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "collatio (RF V)", _conferre_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "recensio finalis (I6-I7)", _recensio_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere_cum("auris_relatio", SECTIONES, NIHIL,
                                   NIHIL);
}
