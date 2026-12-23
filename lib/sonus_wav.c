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


/* ==================================================
 * CONVERSIO FREQUENTIAE
 * ================================================== */

interior i32
_maximus_communis_divisor (
    i32 a,
    i32 b)
{
    dum (b != ZEPHYRUM)
    {
        i32 r = a % b;

        a = b;
        b = r;
    }
    redde a;
}

/* nucleus in distantia d (exempla fontis): sinus cardinalis limite
 * 'limes' (pars Nyquist fontis, 0..1) sub fenestra Blackman-Harris
 * latitudinis 'ala' utrimque */
interior f64
_nucleus (
    f64 d,
    f64 limes,
    f64 ala)
{
    constans f64 PI  = 3.14159265358979323846;
             f64 u   = d / ala;
             f64 fenestra;
             f64 x;

    si (u <= -1.0 || u >= 1.0)
    {
        redde 0.0;
    }
    fenestra = 0.35875 + 0.48829 * cos(PI * u)
        + 0.14128 * cos(2.0 * PI * u) + 0.01168 * cos(3.0 * PI * u);
    x = PI * limes * d;
    si (x > -1e-9 && x < 1e-9)
    {
        redde limes * fenestra;
    }
    redde limes * sin(x) / x * fenestra;
}

b32
sonus_wav_frequentiam_convertere (
    constans SonusWav* fons,
                  i32  frequentia,
              Piscina* piscina,
             SonusWav* exitus)
{
    f64* tabula;
    f32* scripta;
    f64  limes;
    i64  quadra_nova;
    i32  divisor;
    i32  vices;
    i32  gradus;
    i32  ala;
    i32  tactus;
    i32  canalis;
    i32  j;
    i32  p;
    i64  n;

    si (   !fons || !exitus || !piscina || !fons->exempla
        || (fons->canales != I && fons->canales != II)
        || fons->frequentia == ZEPHYRUM || frequentia == ZEPHYRUM)
    {
        redde FALSUM;
    }
    divisor  = _maximus_communis_divisor(fons->frequentia, frequentia);
    vices    = frequentia / divisor;
    gradus   = fons->frequentia / divisor;
    si (vices > SONUS_WAV_CONVERSIO_VICES)
    {
        redde FALSUM;
    }
    quadra_nova = ((i64)fons->quadra * (i64)vices + (i64)gradus
        - (i64)I) / (i64)gradus;
    si (quadra_nova > (i64)0x3fffffff)
    {
        redde FALSUM;
    }
    scripta = (f32*)piscina_allocare(piscina,
        (memoriae_index)(quadra_nova ? quadra_nova : I)
            * (memoriae_index)fons->canales * magnitudo(f32));
    si (!scripta)
    {
        redde FALSUM;
    }
    si (vices == gradus)
    {
        memcpy(scripta, fons->exempla,
            (memoriae_index)fons->quadra
                * (memoriae_index)fons->canales * magnitudo(f32));
        exitus->exempla     = scripta;
        exitus->quadra      = fons->quadra;
        exitus->canales     = fons->canales;
        exitus->frequentia  = frequentia;
        redde VERUM;
    }
    limes = frequentia < fons->frequentia
        ? (f64)frequentia / (f64)fons->frequentia : 1.0;
    ala     = (i32)ceil((f64)SONUS_WAV_CONVERSIO_TRANSITUS / limes);
    tactus  = II * ala;
    tabula  = (f64*)piscina_allocare(piscina,
        (memoriae_index)vices * (memoriae_index)tactus
            * magnitudo(f64));
    si (!tabula)
    {
        redde FALSUM;
    }
    /* tactus j phasis p exemplum fontis (basis - ala + I + j) ponderat;
     * punctum exitus in basis + p / vices iacet */
    per (p = ZEPHYRUM; p < vices; p++)
    {
        f64 summa = 0.0;

        per (j = ZEPHYRUM; j < tactus; j++)
        {
            f64 d = (f64)p / (f64)vices
                - ((f64)j - (f64)ala + 1.0);
            f64 v = _nucleus(d, limes, (f64)ala);

            tabula[p * tactus + j]  = v;
            summa                   += v;
        }
        per (j = ZEPHYRUM; j < tactus; j++)
        {
            tabula[p * tactus + j] /= summa;
        }
    }
    per (n = ZEPHYRUM; n < quadra_nova; n++)
    {
                 i64  locus = n * (i64)gradus;
                 i64  basis = locus / (i64)vices;
        constans f64* ordo    = tabula
            + (memoriae_index)(locus % (i64)vices)
                * (memoriae_index)tactus;

        per (canalis = ZEPHYRUM; canalis < fons->canales; canalis++)
        {
            f64 summa = 0.0;

            per (j = ZEPHYRUM; j < tactus; j++)
            {
                /* basis + I + j >= ala ne index infra 0 cadat (i64
                 * sine signo est) */
                i64 k = basis + (i64)I + (i64)j;

                si (k >= (i64)ala && k - (i64)ala < (i64)fons->quadra)
                {
                    summa += ordo[j] * (f64)fons->exempla[
                        (memoriae_index)(k - (i64)ala)
                            * (memoriae_index)fons->canales
                        + (memoriae_index)canalis];
                }
            }
            scripta[(memoriae_index)n * (memoriae_index)fons->canales
                + (memoriae_index)canalis] = (f32)summa;
        }
    }
    exitus->exempla     = scripta;
    exitus->quadra      = (i32)quadra_nova;
    exitus->canales     = fons->canales;
    exitus->frequentia  = frequentia;
    redde VERUM;
}
