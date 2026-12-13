/* sonus_wav.c - Exempla soni in plagulam WAV (vide include/sonus_wav.h)
 *
 * Octeti per manum ordinati (little-endian explicitus), non per
 * structuram in memoria scriptam - ordo octetorum machinae et
 * impletio structurae nihil mutant. Vide lib/sonus_wav.worklog.md.
 */
#include "sonus_wav.h"
#include "filum.h"
#include <math.h>
#include <string.h>

#define SONUS_WAV_SUMMUM 32767.0

interior vacuum
_xvi_scribere (
     i8* p,
    i32  valor)
{
    p[ZEPHYRUM]  = (i8)(valor & 0xFFU);
    p[I]         = (i8)((valor >> VIII) & 0xFFU);
}

interior vacuum
_xxxii_scribere (
     i8* p,
    i32  valor)
{
    p[ZEPHYRUM]  = (i8)(valor & 0xFFU);
    p[I]         = (i8)((valor >> VIII) & 0xFFU);
    p[II]        = (i8)((valor >> XVI) & 0xFFU);
    p[III]       = (i8)((valor >> XXIV) & 0xFFU);
}

interior vacuum
_literas_scribere (
                    i8* p,
    constans character* literae)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        p[k] = (i8)literae[k];
    }
}

/* f32 -> s16: coercitio ad [-1, 1], deinde rotundatio a zephyro
 * (symmetrica: -0.5 -> -16384 sicut 0.5 -> 16384) */
interior s32
_exemplum_xvi (
    f32 x)
{
    f64 v = (f64)x;

    si (v > 1.0)
    {
        v = 1.0;
    }
    si (v < -1.0)
    {
        v = -1.0;
    }
    v *= SONUS_WAV_SUMMUM;
    si (v >= 0.0)
    {
        redde (s32)floor(v + 0.5);
    }
    redde -(s32)floor(-v + 0.5);
}

chorda
sonus_wav_codificare (
    constans f32* exempla,
             i32  quadra,
             i32  canales,
             i32  frequentia,
         Piscina* piscina)
{
    chorda  fructus;
       i32  data;
       i32  k;
        i8* p;

    fructus.datum    = NIHIL;
    fructus.mensura  = ZEPHYRUM;
    si ((canales != I && canales != II) || frequentia == ZEPHYRUM)
    {
        redde fructus;
    }
    data = quadra * canales * II;
    p = (i8*)piscina_allocare(piscina,
                              (memoriae_index)(SONUS_WAV_CAPUT + data));
    si (p == NIHIL)
    {
        redde fructus;
    }

    _literas_scribere(p, "RIFF");
    _xxxii_scribere(p + IV, XXXVI + data);
    _literas_scribere(p + VIII, "WAVE");
    _literas_scribere(p + XII, "fmt ");
    _xxxii_scribere(p + XVI, XVI);
    _xvi_scribere(p + XX, I);                        /* PCM */
    _xvi_scribere(p + XXII, canales);
    _xxxii_scribere(p + XXIV, frequentia);
    _xxxii_scribere(p + XXVIII, frequentia * canales * II);
    _xvi_scribere(p + XXXII, canales * II);
    _xvi_scribere(p + XXXIV, XVI);
    _literas_scribere(p + XXXVI, "data");
    _xxxii_scribere(p + XL, data);

    per (k = ZEPHYRUM; k < quadra * canales; k++)
    {
        _xvi_scribere(p + SONUS_WAV_CAPUT + k * II,
                      (i32)_exemplum_xvi(exempla[k]));
    }
    fructus.datum    = p;
    fructus.mensura  = SONUS_WAV_CAPUT + data;
    redde fructus;
}

b32
sonus_wav_scribere (
    constans character* via,
          constans f32* exempla,
                   i32  quadra,
                   i32  canales,
                   i32  frequentia,
               Piscina* piscina)
{
    chorda octeti = sonus_wav_codificare(exempla, quadra, canales,
                                         frequentia, piscina);

    si (octeti.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde filum_scribere(via, octeti);
}


/* ==================================================
 * LECTIO (auris planum T3)
 * ================================================== */

interior i32
_xvi_legere (
    constans i8* p)
{
    redde (i32)(p[ZEPHYRUM] & 0xFFU) | ((i32)(p[I] & 0xFFU) << VIII);
}

interior i32
_xxxii_legere (
    constans i8* p)
{
    redde (i32)_xvi_legere(p) | ((i32)_xvi_legere(p + II) << XVI);
}

interior b32
_literae_sunt (
           constans i8* p,
    constans character* literae)
{
    i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        si ((character)p[k] != literae[k])
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* causa: "WAV: " + a + numerus (si non -1 signatus) + b */
interior b32
_recusare (
     ChordaAedificator* causa,
    constans character* a,
                   s32  numerus,
    constans character* b)
{
    si (causa != NIHIL)
    {
        chorda_aedificator_appendere_literis(causa, "WAV: ");
        chorda_aedificator_appendere_literis(causa, a);
        si (numerus >= ZEPHYRUM)
        {
            chorda_aedificator_appendere_s32(causa, numerus);
        }
        chorda_aedificator_appendere_literis(causa, b);
    }
    redde FALSUM;
}

/* exemplum signatum XXIV bitorum */
interior s32
_xxiv_signatum (
    constans i8* p)
{
    i32 v = (i32)(p[ZEPHYRUM] & 0xFFU) | ((i32)(p[I] & 0xFFU) << VIII)
            | ((i32)(p[II] & 0xFFU) << XVI);

    si (v & 0x800000U)
    {
        redde (s32)v - (s32)0x1000000;
    }
    redde (s32)v;
}

b32
sonus_wav_decodificare (
                chorda  octeti,
               Piscina* piscina,
              SonusWav* exitus,
     ChordaAedificator* causa)
{
    constans i8* p             = octeti.datum;
            i32  n             = octeti.mensura;
            i32  positio       = XII;
            b32  fmt_inventum  = FALSUM;
            i32  forma         = ZEPHYRUM;
            i32  canales       = ZEPHYRUM;
            i32  frequentia    = ZEPHYRUM;
            i32  bita          = ZEPHYRUM;
            i32  data_initium  = ZEPHYRUM;
            i32  data_mensura  = ZEPHYRUM;
            b32  data_inventa  = FALSUM;
            i32  quadrum;
            i32  quadra;
            i32  k;
            f32* x;

    si (   p == NIHIL || n < XII || !_literae_sunt(p, "RIFF")
        || !_literae_sunt(p + VIII, "WAVE"))
    {
        redde _recusare(causa, "non RIFF/WAVE", -I, "");
    }
    dum (positio + VIII <= n)
    {
        i32 mensura  = _xxxii_legere(p + positio + IV);
        i32 corpus   = positio + VIII;

        si (mensura > n - corpus)
        {
            si (_literae_sunt(p + positio, "data"))
            {
                redde _recusare(causa, "fragmentum 'data' ultra "
                                "plagulam (octeti ",
                                (s32)mensura, ")");
            }
            redde _recusare(causa, "fragmentum ultra plagulam (octeti ",
                            (s32)mensura, ")");
        }
        si (_literae_sunt(p + positio, "fmt ") && mensura >= XVI)
        {
            fmt_inventum  = VERUM;
            forma         = _xvi_legere(p + corpus);
            canales       = _xvi_legere(p + corpus + II);
            frequentia    = _xxxii_legere(p + corpus + IV);
            bita          = _xvi_legere(p + corpus + XIV);
            si (forma == 0xFFFEU && mensura >= XL)
            {
                forma = _xvi_legere(p + corpus + XXIV);
            }
        }
        alioquin si (_literae_sunt(p + positio, "data"))
        {
            data_initium = corpus;
            data_mensura = mensura;
            data_inventa = VERUM;
            frange;
        }
        positio = corpus + mensura + (mensura & I);
    }
    si (!fmt_inventum)
    {
        redde _recusare(causa, "fragmentum 'fmt ' absens", -I, "");
    }
    si (!data_inventa)
    {
        redde _recusare(causa, "fragmentum 'data' absens", -I, "");
    }
    si (canales != I && canales != II)
    {
        redde _recusare(causa, "canales ", (s32)canales,
                        " non sustinentur (I aut II)");
    }
    si (frequentia == ZEPHYRUM)
    {
        redde _recusare(causa, "frequentia 0", -I, "");
    }
    si (forma == I)
    {
        si (bita != XVI && bita != XXIV)
        {
            redde _recusare(causa, "bits ", (s32)bita,
                            " non sustinentur (XVI, XXIV, fluitans "
                            "XXXII)");
        }
    }
    alioquin si (forma == III)
    {
        si (bita != XXXII)
        {
            redde _recusare(causa, "fluitans bitorum ", (s32)bita,
                            " non sustinetur (XXXII)");
        }
    }
    alioquin
    {
        redde _recusare(causa, "forma ", (s32)forma,
                        " non sustinetur (PCM 1, fluitans 3)");
    }
    quadrum  = canales * (bita / VIII);
    quadra   = data_mensura / quadrum;
    x = (f32*)piscina_conari_allocare(piscina,
            (memoriae_index)(quadra * canales + I) * magnitudo(f32));
    si (x == NIHIL)
    {
        redde _recusare(causa, "memoria deest", -I, "");
    }
    per (k = ZEPHYRUM; k < quadra * canales; k++)
    {
        constans i8* q = p + data_initium + k * (bita / VIII);

        si (forma == III)
        {
            i32 b = _xxxii_legere(q);

            memcpy(&x[k], &b, IV);
        }
        alioquin si (bita == XVI)
        {
            i32 v = _xvi_legere(q);
            s32 s = (v & 0x8000U) ? (s32)v - (s32)0x10000 : (s32)v;

            x[k] = (f32)s / (f32)SONUS_WAV_SUMMUM;
        }
        alioquin
        {
            x[k] = (f32)_xxiv_signatum(q) / 8388607.0f;
        }
    }
    exitus->exempla     = x;
    exitus->quadra      = quadra;
    exitus->canales     = canales;
    exitus->frequentia  = frequentia;
    redde VERUM;
}

b32
sonus_wav_legere (
    constans character* via,
               Piscina* piscina,
              SonusWav* exitus,
     ChordaAedificator* causa)
{
    chorda octeti = filum_legere_totum(via, piscina);

    si (octeti.mensura == ZEPHYRUM)
    {
        si (causa != NIHIL)
        {
            chorda_aedificator_appendere_literis(
                causa, "WAV: legi non potest: ");
            chorda_aedificator_appendere_literis(causa, via);
        }
        redde FALSUM;
    }
    redde sonus_wav_decodificare(octeti, piscina, exitus, causa);
}
