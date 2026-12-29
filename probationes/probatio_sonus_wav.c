/* probatio_sonus_wav.c - Probationes scriptoris WAV (include/sonus_wav.h)
 *
 * Octeti aurei MANU computati ex specificatione RIFF/WAVE (caput XLIV
 * octetorum, PCM XVI bitorum little-endian), non ex codice exscripti:
 * XLVIII milia = 0xBB80, 0.5 x 32767 = 16383.5 -> 16384 = 0x4000
 * (rotundatio a zephyro, ergo -0.5 -> -16384 = 0xC000), 2.0 coercetur
 * ad 0x7FFF. Vide lib/sonus_wav.worklog.md.
 *
 * LECTIO (auris planum T3): iter rotundum cum scriptore
 * (codex/32767 exactus), plagulae MANU structae (XXIV bitorum,
 * fluitans, extensibile, fragmenta ignota et impletio imparis),
 * recusationes causa nominata, NaN/inf servata (Review Focus IV),
 * lectio ex plagula.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "sonus.h"
#include "sonus_wav.h"
#include "chorda_aedificator.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* via in area sectionis (credo_area): cursus duo simul (sessiones,
 * arbores duae) plagulas alterius non tangunt */
interior constans character*
_in_area (
         CredoContextus* c,
     constans character* titulus)
{
    redde chorda_ut_cstr(chorda_concatenare(chorda_ex_literis(
        credo_area(c), c->piscina), chorda_ex_literis(titulus,
        c->piscina), c->piscina), c->piscina);
}

interior b32
_octeti_pares (
             chorda  c,
        constans i8* aurea,
                i32  n)
{
    i32 k;

    si (c.mensura != n || c.datum == NIHIL)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        si (c.datum[k] != aurea[k])
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

hic_manens constans f32 EXEMPLA_UNICA[VI] = {
    0.0f, 0.5f, 1.0f, -1.0f, 2.0f, -0.5f };

hic_manens constans i8 AUREA_UNICA[XLIV + XII] = {
    'R', 'I', 'F', 'F', 0x30, 0x00, 0x00, 0x00,   /* XXXVI + XII */
    'W', 'A', 'V', 'E',
    'f', 'm', 't', ' ', 0x10, 0x00, 0x00, 0x00,   /* XVI */
    0x01, 0x00,                                   /* PCM */
    0x01, 0x00,                                   /* canalis I */
    0x80, 0xBB, 0x00, 0x00,                       /* XLVIII milia */
    0x00, 0x77, 0x01, 0x00,                       /* XCVI milia octeti/s */
    0x02, 0x00,                                   /* II octeti/quadrum */
    0x10, 0x00,                                   /* XVI bita */
    'd', 'a', 't', 'a', 0x0C, 0x00, 0x00, 0x00,   /* XII */
    0x00, 0x00,   /*  0.0 ->      0 */
    0x00, 0x40,   /*  0.5 ->  16384 */
    0xFF, 0x7F,   /*  1.0 ->  32767 */
    0x01, 0x80,   /* -1.0 -> -32767 */
    0xFF, 0x7F,   /*  2.0 ->  32767 (coercitum) */
    0x00, 0xC0    /* -0.5 -> -16384 */
};

hic_manens constans f32 EXEMPLA_BINA[IV] = {
    0.25f, -0.25f, 0.0f, 1.0f };

hic_manens constans i8 AUREA_BINA[XLIV + VIII] = {
    'R', 'I', 'F', 'F', 0x2C, 0x00, 0x00, 0x00,   /* XXXVI + VIII */
    'W', 'A', 'V', 'E',
    'f', 'm', 't', ' ', 0x10, 0x00, 0x00, 0x00,
    0x01, 0x00,
    0x02, 0x00,                                   /* canales II */
    0x80, 0xBB, 0x00, 0x00,
    0x00, 0xEE, 0x02, 0x00,                       /* CXCII milia */
    0x04, 0x00,                                   /* IV octeti/quadrum */
    0x10, 0x00,
    'd', 'a', 't', 'a', 0x08, 0x00, 0x00, 0x00,
    0x00, 0x20,   /* L  0.25 ->  8192 */
    0x00, 0xE0,   /* R -0.25 -> -8192 */
    0x00, 0x00,   /* L  0.0 */
    0xFF, 0x7F    /* R  1.0 */
};


    /* ==================================================
     * CODIFICARE: octeti aurei mono et stereo
     * ================================================== */

interior vacuum
_sectio_aurea (
    CredoContextus* c)
{
    chorda octeti;

    octeti = sonus_wav_codificare(EXEMPLA_UNICA, VI, I,
        SONUS_FREQUENTIA,
                                  c->piscina);
    CREDO_AEQUALIS_I32 (octeti.mensura, XLIV + XII);
    CREDO_VERUM (_octeti_pares(octeti, AUREA_UNICA, XLIV + XII));

    octeti = sonus_wav_codificare(EXEMPLA_BINA, II, II,
        SONUS_FREQUENTIA,
                                  c->piscina);
    CREDO_AEQUALIS_I32 (octeti.mensura, XLIV + VIII);
    CREDO_VERUM (_octeti_pares(octeti, AUREA_BINA, XLIV + VIII));

    /* quadra 0: caput solum, data mensurae 0 */
    octeti = sonus_wav_codificare(EXEMPLA_UNICA, ZEPHYRUM, I,
                                  SONUS_FREQUENTIA, c->piscina);
    CREDO_AEQUALIS_I32 (octeti.mensura, SONUS_WAV_CAPUT);
    CREDO_VERUM (octeti.datum != NIHIL && octeti.datum[XL] == 0x00
                 && octeti.datum[IV] == 0x24);
}


    /* ==================================================
     * REFUTATIO: canales et frequentia invalidae
     * ================================================== */

interior vacuum
_sectio_refutatio (
    CredoContextus* c)
{
    CREDO_AEQUALIS_I32 (sonus_wav_codificare(EXEMPLA_UNICA, VI,
        ZEPHYRUM,
                                             SONUS_FREQUENTIA,
                                             c->piscina).mensura,
                        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_wav_codificare(EXEMPLA_UNICA, II, III,
                                             SONUS_FREQUENTIA,
                                             c->piscina).mensura,
                        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_wav_codificare(EXEMPLA_UNICA, VI, I,
                                             ZEPHYRUM,
                                             c->piscina).mensura,
                        ZEPHYRUM);
    CREDO_VERUM (!sonus_wav_scribere("/nusquam/omnino/x.wav",
        EXEMPLA_UNICA,
                                     VI, I, SONUS_FREQUENTIA,
                                     c->piscina));
}


    /* ==================================================
     * SCRIBERE: plagula relecta octetim eadem
     * ================================================== */

interior vacuum
_sectio_scribere (
    CredoContextus* c)
{
     constans character* via = _in_area(c, "/probatio_sonus_wav.wav");
                 chorda  relecta;

    CREDO_VERUM (sonus_wav_scribere(via, EXEMPLA_UNICA, VI, I,
                                    SONUS_FREQUENTIA, c->piscina));
    relecta = filum_legere_totum(via, c->piscina);
    CREDO_VERUM (_octeti_pares(relecta, AUREA_UNICA, XLIV + XII));
    (vacuum)filum_delere(via);
}


    /* ==================================================
     * LECTIO: plagulae manu structae
     * ================================================== */

nomen structura {
     i8* p;
    i32  n;
} Struens;

interior vacuum
_o8 (
     Struens* s,
         i32  v)
{
    s->p[s->n] = (i8)(v & 0xFFU);
    s->n++;
}

interior vacuum
_o16 (
     Struens* s,
         i32  v)
{
    _o8(s, v);
    _o8(s, v >> VIII);
}

interior vacuum
_o24 (
     Struens* s,
         i32  v)
{
    _o16(s, v);
    _o8(s, v >> XVI);
}

interior vacuum
_o32 (
     Struens* s,
         i32  v)
{
    _o16(s, v);
    _o16(s, v >> XVI);
}

interior vacuum
_literae (
               Struens* s,
    constans character* l)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        _o8(s, (i32)(insignatus character)l[k]);
    }
}

interior vacuum
_f32_scribere (
     Struens* s,
         f32  v)
{
    i32 bita;

    memcpy(&bita, &v, IV);
    _o32(s, bita);
}

/* RIFF/WAVE + fmt; forma 1 PCM, 3 fluitans, 0xFFFE extensibile (cum
 * forma_interior); RIFF mensura in _finire scribitur */
interior vacuum
_incipere (
     Struens* s,
     Piscina* piscina,
         i32  forma,
         i32  canales,
         i32  frequentia,
         i32  bita,
         i32  forma_interior)
{
    i32 quadrum = canales * (bita / VIII);

    s->p = (i8*)piscina_allocare(piscina, MMXLVIII);
    s->n = ZEPHYRUM;
    _literae(s, "RIFF");
    _o32(s, ZEPHYRUM);
    _literae(s, "WAVE");
    _literae(s, "fmt ");
    _o32(s, (forma == 0xFFFE) ? XL : XVI);
    _o16(s, forma);
    _o16(s, canales);
    _o32(s, frequentia);
    _o32(s, frequentia * quadrum);
    _o16(s, quadrum);
    _o16(s, bita);
    si (forma == 0xFFFE)
    {
        _o16(s, XXII);
        _o16(s, bita);
        _o32(s, ZEPHYRUM);
        _o16(s, forma_interior);
        _o16(s, ZEPHYRUM);
        _o32(s, 0x00100000);
        _o32(s, 0xAA000080);
        _o32(s, 0x719B3800);
    }
}

interior chorda
_finire (
    Struens* s)
{
    chorda c;
       i32 n = s->n;

    s->n = IV;
    _o32(s, n - VIII);
    s->n       = n;
    c.datum    = s->p;
    c.mensura  = n;
    redde c;
}

/* causa (aedificator) continetne literas? */
interior b32
_causa_continet (
     ChordaAedificator* causa,
    constans character* literae)
{
     chorda c = chorda_aedificator_spectare(causa);
        i32 n = (i32)strlen(literae);
        i32 k;

    per (k = ZEPHYRUM; k + n <= c.mensura; k++)
    {
        si (memcmp(c.datum + k, literae, n) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_sectio_reditus (
    CredoContextus* c)
{
    hic_manens constans f32 x[VIII] = {
        0.0f, 1.0f, -1.0f, 0.5f, -0.5f, 0.25f, 2.0f, -0.123f
    };
                chorda octeti;
              SonusWav w;
               Struens s;
                   i32 k;
                   b32 aequalia = VERUM;

    octeti = sonus_wav_codificare(x, VIII, I, SONUS_FREQUENTIA,
                                  c->piscina);
    CREDO_VERUM(sonus_wav_decodificare(octeti, c->piscina, &w, NIHIL));
    CREDO_AEQUALIS_I32(w.quadra, VIII);
    CREDO_AEQUALIS_I32(w.canales, I);
    CREDO_AEQUALIS_I32(w.frequentia, SONUS_FREQUENTIA);
    per (k = ZEPHYRUM; k < VIII && w.exempla != NIHIL; k++)
    {
        f64 v = (f64)x[k];
        s32 codex;

        v      = v > 1.0 ? 1.0 : (v < -1.0 ? -1.0 : v);
        v      *= 32767.0;
        codex  = (v >= 0.0) ? (s32)(v + 0.5) : -(s32)(-v + 0.5);
        si (w.exempla[k] != (f32)codex / 32767.0f)
        {
            aequalia = FALSUM;
        }
    }
    CREDO_VERUM(aequalia);
    /* stereo */
    octeti = sonus_wav_codificare(x, IV, II, 22050, c->piscina);
    CREDO_VERUM(sonus_wav_decodificare(octeti, c->piscina, &w, NIHIL));
    CREDO_AEQUALIS_I32(w.quadra, IV);
    CREDO_AEQUALIS_I32(w.canales, II);
    CREDO_AEQUALIS_I32(w.frequentia, 22050);
    /* -32768 paulo infra -1 servatur */
    _incipere(&s, c->piscina, I, I, SONUS_FREQUENTIA, XVI, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, II);
    _o16(&s, 0x8000);
    CREDO_VERUM(sonus_wav_decodificare(_finire(&s), c->piscina, &w,
                                       NIHIL));
    CREDO_VERUM(w.quadra == I && w.exempla[ZEPHYRUM]
                                 == -32768.0f / 32767.0f);
}

interior vacuum
_sectio_formae (
    CredoContextus* c)
{
     Struens s;
    SonusWav w;

    /* XXIV bitorum */
    _incipere(&s, c->piscina, I, I, SONUS_FREQUENTIA, XXIV, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, XII);
    _o24(&s, 0x7FFFFF);
    _o24(&s, 0x800001);
    _o24(&s, ZEPHYRUM);
    _o24(&s, 0x400000);
    CREDO_VERUM(sonus_wav_decodificare(_finire(&s), c->piscina, &w,
                                       NIHIL));
    CREDO_AEQUALIS_I32(w.quadra, IV);
    CREDO_VERUM(w.quadra == IV && w.exempla[ZEPHYRUM] == 1.0f
                && w.exempla[I] == -1.0f && w.exempla[II] == 0.0f
                && w.exempla[III] == 4194304.0f / 8388607.0f);
    /* fluitans: 1.5 servatur */
    _incipere(&s, c->piscina, III, I, SONUS_FREQUENTIA, XXXII,
        ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, VIII);
    _f32_scribere(&s, 1.5f);
    _f32_scribere(&s, -0.25f);
    CREDO_VERUM(sonus_wav_decodificare(_finire(&s), c->piscina, &w,
                                       NIHIL));
    CREDO_VERUM(w.quadra == II && w.exempla[ZEPHYRUM] == 1.5f
                && w.exempla[I] == -0.25f);
    /* extensibile: PCM XVI et fluitans, frequentia 22050 */
    _incipere(&s, c->piscina, 0xFFFE, II, 22050, XVI, I);
    _literae(&s, "data");
    _o32(&s, IV);
    _o16(&s, 16384);
    _o16(&s, 0xC000);   /* -16384 */
    CREDO_VERUM(sonus_wav_decodificare(_finire(&s), c->piscina, &w,
                                       NIHIL));
    CREDO_VERUM(w.quadra == I && w.canales == II
        && w.frequentia == 22050
                && w.exempla[ZEPHYRUM] == 16384.0f / 32767.0f
                && w.exempla[I] == -16384.0f / 32767.0f);
    _incipere(&s, c->piscina, 0xFFFE, I, SONUS_FREQUENTIA, XXXII, III);
    _literae(&s, "data");
    _o32(&s, IV);
    _f32_scribere(&s, 0.75f);
    CREDO_VERUM(sonus_wav_decodificare(_finire(&s), c->piscina, &w,
                                       NIHIL));
    CREDO_VERUM(w.quadra == I && w.exempla[ZEPHYRUM] == 0.75f);
    /* LIST et fragmentum imparis (III + impletio) ante data */
    _incipere(&s, c->piscina, I, I, SONUS_FREQUENTIA, XVI, ZEPHYRUM);
    _literae(&s, "LIST");
    _o32(&s, IV);
    _literae(&s, "INFO");
    _literae(&s, "junk");
    _o32(&s, III);
    _o8(&s, I);
    _o8(&s, II);
    _o8(&s, III);
    _o8(&s, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, II);
    _o16(&s, 32767);
    CREDO_VERUM(sonus_wav_decodificare(_finire(&s), c->piscina, &w,
                                       NIHIL));
    CREDO_VERUM(w.quadra == I && w.exempla[ZEPHYRUM] == 1.0f);
}

/* recusatio: FALSUM, causa literas continet, exitus intactus */
interior vacuum
_recusare (
    CredoContextus* c,
            chorda  octeti,
    constans character* literae)
{
    ChordaAedificator* causa = chorda_aedificator_creare(c->piscina, C);
             SonusWav  w;

    w.exempla     = NIHIL;
    w.quadra      = DCCLXXVII;
    w.canales     = DCCLXXVII;
    w.frequentia  = DCCLXXVII;
    CREDO_VERUM(!sonus_wav_decodificare(octeti, c->piscina, &w, causa));
    CREDO_VERUM(_causa_continet(causa, literae));
    si (!_causa_continet(causa, literae))
    {
        chorda t = chorda_aedificator_spectare(causa);

        imprimere("  causa: '%.*s' (exspectatum '%s')\n",
            (int)t.mensura,
                  (constans character*)t.datum, literae);
    }
    CREDO_VERUM(w.exempla == NIHIL && w.quadra == DCCLXXVII
                && w.canales == DCCLXXVII && w.frequentia == DCCLXXVII);
}

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
    Struens s;

    _incipere(&s, c->piscina, I, I, SONUS_FREQUENTIA, VIII, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, I);
    _o8(&s, CXXVIII);
    _o8(&s, ZEPHYRUM);
    _recusare(c, _finire(&s), "8");
    _incipere(&s, c->piscina, I, I, SONUS_FREQUENTIA, XXXII, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, IV);
    _o32(&s, ZEPHYRUM);
    _recusare(c, _finire(&s), "32");
    _incipere(&s, c->piscina, I, III, SONUS_FREQUENTIA, XVI, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, VI);
    _o16(&s, ZEPHYRUM);
    _o16(&s, ZEPHYRUM);
    _o16(&s, ZEPHYRUM);
    _recusare(c, _finire(&s), "3");
    _incipere(&s, c->piscina, 0x55, I, SONUS_FREQUENTIA, XVI, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, II);
    _o16(&s, ZEPHYRUM);
    _recusare(c, _finire(&s), "85");
    /* data ultra plagulam */
    _incipere(&s, c->piscina, I, I, SONUS_FREQUENTIA, XVI, ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, M);
    _o16(&s, ZEPHYRUM);
    _recusare(c, _finire(&s), "data");
    /* fmt absens */
    s.p = (i8*)piscina_allocare(c->piscina, LXIV);
    s.n = ZEPHYRUM;
    _literae(&s, "RIFF");
    _o32(&s, ZEPHYRUM);
    _literae(&s, "WAVE");
    _literae(&s, "data");
    _o32(&s, II);
    _o16(&s, ZEPHYRUM);
    _recusare(c, _finire(&s), "fmt");
    /* non RIFF */
    s.n = ZEPHYRUM;
    _literae(&s, "RIFX");
    _o32(&s, ZEPHYRUM);
    _literae(&s, "WAVE");
    _recusare(c, _finire(&s), "RIFF");
}

interior vacuum
_sectio_non_finita (
    CredoContextus* c)
{
     Struens s;
    SonusWav w;
         f32 nihil = 0.0f;

    _incipere(&s, c->piscina, III, I, SONUS_FREQUENTIA, XXXII,
        ZEPHYRUM);
    _literae(&s, "data");
    _o32(&s, XII);
    _f32_scribere(&s, nihil / nihil);
    _f32_scribere(&s, 1.0f / nihil);
    _f32_scribere(&s, 0.5f);
    CREDO_VERUM(sonus_wav_decodificare(_finire(&s), c->piscina, &w,
                                       NIHIL));
    CREDO_VERUM(w.quadra == III
        && w.exempla[ZEPHYRUM] != w.exempla[ZEPHYRUM]
                && w.exempla[I] > 1e30f && w.exempla[II] == 0.5f);
}

interior vacuum
_sectio_legere (
    CredoContextus* c)
{
    hic_manens constans f32  x[IV]  = { 0.0f, 0.5f, -0.5f, 1.0f };
         constans character* area   = credo_area(c);
                  character  via[DXII];
                  character  absens[DXII];
                   SonusWav  w;
          ChordaAedificator* causa;

    causa = chorda_aedificator_creare(c->piscina, C);
    CREDO_NON_NIHIL(area);
    si (area == NIHIL)
    {
        redde;
    }
    sprintf(via, "%s/lectio.wav", area);
    sprintf(absens, "%s/nusquam.wav", area);
    CREDO_VERUM(sonus_wav_scribere(via, x, IV, I, SONUS_FREQUENTIA,
                                   c->piscina));
    CREDO_VERUM(sonus_wav_legere(via, c->piscina, &w, NIHIL));
    CREDO_VERUM(w.quadra == IV && w.exempla[I] == 16384.0f / 32767.0f);
    CREDO_VERUM(!sonus_wav_legere(absens, c->piscina, &w, causa));
    CREDO_VERUM(_causa_continet(causa, absens));
}


/* sinus frequentiae 'cycli' in frequentia exemplorum data */
interior vacuum
_sinum_scribere (
    f32* x,
    i32  n,
    i32  canales,
    f64  cycli,
    f64  frequentia)
{
    i32 k;
    i32 m;

    per (k = ZEPHYRUM; k < n; k++)
    {
        per (m = ZEPHYRUM; m < canales; m++)
        {
            x[k * canales + m] = (f32)(0.5 * sin(
                6.283185307179586 * cycli * (f64)k / frequentia)
                * (m ? -1.0 : 1.0));
        }
    }
}

/* apex inter exempla a et b canalis 0 */
interior f32
_apex_inter (
    constans SonusWav* w,
                  i32  a,
                  i32  b)
{
    f32 apex = 0.0f;
    i32 k;

    per (k = a; k < b; k++)
    {
        f32 v = w->exempla[k * w->canales];

        v = v < 0.0f ? -v : v;
        si (v > apex)
        {
            apex = v;
        }
    }
    redde apex;
}

interior vacuum
_sectio_conversio (
    CredoContextus* c)
{
         f32* x;
    SonusWav  fons;
    SonusWav  w;
         f64  error;
         i32  k;

    x = (f32*)piscina_allocare(c->piscina, (memoriae_index)(II * 9600)
        * magnitudo(f32));
    CREDO_NECESSE (x != NIHIL);
    fons.exempla     = x;
    fons.quadra      = 4410;
    fons.canales     = I;
    fons.frequentia  = 44100;

    CREDO_GRADUS ("argumenta prava: FALSUM, exitus intactus");
    w.quadra = 77;
    _sinum_scribere(x, 4410, I, 1000.0, 44100.0);
    CREDO_VERUM (!sonus_wav_frequentiam_convertere(NIHIL, 48000,
        c->piscina, &w));
    CREDO_VERUM (!sonus_wav_frequentiam_convertere(&fons, 48000,
        c->piscina, NIHIL));
    CREDO_VERUM (!sonus_wav_frequentiam_convertere(&fons, ZEPHYRUM,
        c->piscina, &w));
    CREDO_VERUM (!sonus_wav_frequentiam_convertere(&fons, 48000,
        NIHIL, &w));
    /* 44100 -> 48001: phases 48001, ultra limitem */
    CREDO_VERUM (!sonus_wav_frequentiam_convertere(&fons, 48001,
        c->piscina, &w));
    fons.canales = III;
    CREDO_VERUM (!sonus_wav_frequentiam_convertere(&fons, 48000,
        c->piscina, &w));
    fons.canales = I;
    CREDO_AEQUALIS_I32 (w.quadra, 77);

    CREDO_GRADUS ("frequentia par: exempla eadem");
    CREDO_VERUM (sonus_wav_frequentiam_convertere(&fons, 44100,
        c->piscina, &w));
    CREDO_VERUM (w.quadra == 4410 && w.frequentia == 44100);
    CREDO_VERUM (w.exempla != x && w.exempla[CXXIII] == x[CXXIII]);

    CREDO_GRADUS ("44100 -> 48000: longitudo, sinus M cyclorum"
        " servatus (error minimus procul a finibus)");
    CREDO_VERUM (sonus_wav_frequentiam_convertere(&fons, 48000,
        c->piscina, &w));
    CREDO_AEQUALIS_I32 (w.quadra, 4800);
    CREDO_VERUM (w.frequentia == 48000 && w.canales == I);
    error = 0.0;
    per (k = CC; k < 4600; k++)
    {
        f64 exspectatum = 0.5 * sin(6.283185307179586 * 1000.0
            * (f64)k / 48000.0);
        f64 d = (f64)w.exempla[k] - exspectatum;

        d = d < 0.0 ? -d : d;
        si (d > error)
        {
            error = d;
        }
    }
    CREDO_VERUM (error < 0.0005);

    CREDO_GRADUS ("lucrum in frequentia zephyra I: constans manet");
    per (k = ZEPHYRUM; k < 4410; k++)
    {
        x[k] = 0.25f;
    }
    CREDO_VERUM (sonus_wav_frequentiam_convertere(&fons, 48000,
        c->piscina, &w));
    CREDO_VERUM (w.exempla[MM] > 0.24999f && w.exempla[MM] < 0.25001f);
    CREDO_VERUM (w.exempla[MM + I] > 0.24999f
        && w.exempla[MM + I] < 0.25001f);
    /* ad finem ipsum silentium ultra fontem sumitur: cadit */
    CREDO_VERUM (w.exempla[4799] < 0.24f);

    CREDO_GRADUS ("96000 -> 48000: sinus gravis manet, sinus supra"
        " Nyquist novam (XXX milia) exstinguitur");
    fons.quadra      = 9600;
    fons.frequentia  = 96000;
    _sinum_scribere(x, 9600, I, 1000.0, 96000.0);
    CREDO_VERUM (sonus_wav_frequentiam_convertere(&fons, 48000,
        c->piscina, &w));
    CREDO_AEQUALIS_I32 (w.quadra, 4800);
    CREDO_VERUM (_apex_inter(&w, CC, 4600) > 0.49f
        && _apex_inter(&w, CC, 4600) < 0.51f);
    _sinum_scribere(x, 9600, I, 30000.0, 96000.0);
    CREDO_VERUM (sonus_wav_frequentiam_convertere(&fons, 48000,
        c->piscina, &w));
    CREDO_VERUM (_apex_inter(&w, CC, 4600) < 0.001f);

    CREDO_GRADUS ("stereo: canales separati manent");
    fons.canales     = II;
    fons.quadra      = 4410;
    fons.frequentia  = 44100;
    _sinum_scribere(x, 4410, II, 500.0, 44100.0);
    CREDO_VERUM (sonus_wav_frequentiam_convertere(&fons, 48000,
        c->piscina, &w));
    CREDO_VERUM (w.canales == II && w.quadra == 4800);
    per (k = CC; k < 4600; k += 97)
    {
        CREDO_VERUM (w.exempla[II * k] + w.exempla[II * k + I] < 0.0001f
            && w.exempla[II * k] + w.exempla[II * k + I] > -0.0001f);
    }
    CREDO_VERUM (_apex_inter(&w, CC, 4600) > 0.49f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aurea", _sectio_aurea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "refutatio", _sectio_refutatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scribere", _sectio_scribere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lectio: iter rotundum", _sectio_reditus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "lectio: formae", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lectio: recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "lectio: non finita", _sectio_non_finita, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "conversio", _sectio_conversio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lectio: ex plagula", _sectio_legere, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_wav", SECTIONES);
}
