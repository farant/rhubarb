/* probatio_sonus_qoa.c - Probationes soni QOA (include/sonus_qoa.h)
 *
 * PLAGULA_AUREA et EXEMPLA_AUREA extra hunc codicem computata sunt:
 * decodificator alter (Perl), ad litteram ex specificatione 1.1
 * scriptus (potentia 2.75, divisio fluitans), segmenta fortuita et
 * status extremos legit; coercitio utrimque saepe accidit. Scriptor
 * iudicatur per lectorem et per formam octetorum.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "credo.h"
#include "sonus_qoa.h"
#include <math.h>
#include <string.h>

#define AUREA_QUADRA   XXV
#define AUREA_MENSURA  LXXX

hic_manens constans i8 PLAGULA_AUREA[AUREA_MENSURA] = {
    0x71, 0x6F, 0x61, 0x66, 0x00, 0x00, 0x00, 0x19, 0x02, 0x00,
    0xBB, 0x80, 0x00, 0x19, 0x00, 0x48, 0xFB, 0x50, 0xFE, 0xD4,
    0x03, 0x84, 0x08, 0x34, 0x00, 0x78, 0xFE, 0xAC, 0xE0, 0x00,
    0x40, 0x00, 0x79, 0x18, 0x7D, 0x00, 0x80, 0x00, 0x7F, 0xFF,
    0xE4, 0xA8, 0x13, 0x88, 0xD1, 0x20, 0x4E, 0x20, 0x96, 0xEA,
    0xF9, 0x05, 0x2A, 0x8D, 0x0B, 0xC2, 0xF3, 0x3B, 0x9A, 0xE4,
    0x68, 0x70, 0xCC, 0x39, 0x68, 0xBD, 0x60, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x05, 0x2F, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00
};

hic_manens constans s16 EXEMPLA_AUREA[AUREA_QUADRA * II] = {
    1889, 32767, 194, -6120, -4130, -31556, -6968, -32768,
    -13215, -32768, -14912, -25983, -13384, -2289, -8515, 32767,
    574, 32767, 14373, 32767, 26319, 21133, 32767, -29623,
    32767, -32768, 25191, -32768, 11404, -32768, -7143, 10569,
    -30679, 32767, -32768, 32767, -32441, 27609, -24129, -22690,
    -5936, -32768, 21776, -32768, 32767, -22933, 32767, 32767,
    25483, 32767
};

interior chorda
_chorda_ex (
       i8* datum,
      i32  mensura)
{
    chorda c;

    c.datum    = datum;
    c.mensura  = mensura;
    redde c;
}

/* plagula aurea in piscina, ut mutari possit */
interior chorda
_auream_copiare (
    CredoContextus* c)
{
    i8* p = (i8*)piscina_allocare(c->piscina, AUREA_MENSURA);

    memcpy(p, PLAGULA_AUREA, AUREA_MENSURA);
    redde _chorda_ex(p, AUREA_MENSURA);
}

/* sonus compositus: tres sinus, amplitudo lente mutata; canales
 * inter se differunt */
interior f32*
_sonum_facere (
    CredoContextus* c,
               i32  quadra,
               i32  canales,
               f64  vis)
{
    f32* x = (f32*)piscina_allocare(c->piscina,
        (memoriae_index)(quadra * canales) * magnitudo(f32));
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < quadra; k++)
    {
        per (j = ZEPHYRUM; j < canales; j++)
        {
            f64 t = (f64)k / 48000.0;
            f64 u = 1.0 + 0.1 * (f64)j;

            x[k * canales + j] = (f32)(vis * (0.5 * sin(1382.0 * t * u)
                + 0.3 * sin(5278.0 * t * u) + 0.1 * sin(21000.0 * t))
                * (0.6 + 0.4 * sin(9.0 * t)));
        }
    }
    redde x;
}

/* vis signi / vis erroris, dB */
interior f64
_ratio (
    constans f32* a,
    constans f32* b,
             i32  numerus)
{
    f64 signum  = 0.0;
    f64 error   = 0.0;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f64 d = (f64)a[k] - (f64)b[k];

        signum  += (f64)a[k] * (f64)a[k];
        error   += d * d;
    }
    redde error > 0.0 ? 10.0 * log10(signum / error) : 200.0;
}


    /* ==================================================
     * LECTIO: exempla ex specificatione computata
     * ================================================== */

interior vacuum
_sectio_aurea (
    CredoContextus* c)
{
    SonusQoaCaput caput;
         SonusQoa q;
              s16 x[AUREA_QUADRA * II];
              i32 k;
              b32 pares   = VERUM;
           chorda octeti  = _auream_copiare(c);

    CREDO_VERUM (sonus_qoa_caput_legere(octeti, &caput, NIHIL));
    CREDO_AEQUALIS_I32 (caput.exempla, AUREA_QUADRA);
    CREDO_AEQUALIS_I32 (caput.canales, II);
    CREDO_AEQUALIS_I32 (caput.frequentia, 48000);
    CREDO_AEQUALIS_I32 (sonus_qoa_quadrum_decodificare_xvi(
        _chorda_ex(octeti.datum + VIII, AUREA_MENSURA - VIII), x,
        AUREA_QUADRA, &caput), AUREA_MENSURA - VIII);
    CREDO_VERUM (memcmp(x, EXEMPLA_AUREA, magnitudo(x)) == ZEPHYRUM);

    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q,
        NIHIL));
    CREDO_VERUM (q.quadra == AUREA_QUADRA && q.canales == II
        && q.frequentia == 48000);
    per (k = ZEPHYRUM; k < AUREA_QUADRA * II; k++)
    {
        pares = pares
            && q.exempla[k] == (f32)EXEMPLA_AUREA[k] / 32767.0f;
    }
    CREDO_VERUM (pares);

    CREDO_GRADUS ("capacitas minor: nihil");
    CREDO_AEQUALIS_I32 (sonus_qoa_quadrum_decodificare_xvi(
        _chorda_ex(octeti.datum + VIII, AUREA_MENSURA - VIII), x,
        AUREA_QUADRA - I, &caput), ZEPHYRUM);
}


    /* ==================================================
     * TABULA: omnis scala, omnis codex contra formulam
     * ================================================== */

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
    hic_manens constans f64 PARTES[VIII] = { 0.75, -0.75, 2.5, -2.5,
        4.5, -4.5, 7.0, -7.0 };
     i8* p = (i8*)piscina_allocare(c->piscina, XL);
    i32  scala;
    i32  codex;

    memset(p, ZEPHYRUM, XL);
    memcpy(p, "qoaf", IV);
    p[VII]   = I;    /* exempla I */
    p[VIII]  = I;    /* canalis I */
    p[XI]    = I;    /* frequentia I */
    p[XIII]  = I;
    p[XV]    = XXXII;
    per (scala = ZEPHYRUM; scala < XVI; scala++)
    {
        f64 sf = floor(pow((f64)scala + 1.0, 2.75) + 0.5);

        per (codex = ZEPHYRUM; codex < VIII; codex++)
        {
            SonusQoaCaput caput;
                      s16 x = ZEPHYRUM;
                      f64 r = sf * PARTES[codex];

            /* status 0: praedictio 0, exemplum = residuum */
            p[XXXII]  = (i8)((scala << IV) | (codex << I));
            r         = r < 0.0 ? ceil(r - 0.5) : floor(r + 0.5);
            CREDO_AEQUALIS_I32 (sonus_qoa_quadrum_decodificare_xvi(
                _chorda_ex(p + VIII, XXXII), &x, I, &caput), XXXII);
            CREDO_AEQUALIS_S32 ((s32)x, (s32)r);
        }
    }
}


    /* ==================================================
     * SCRIPTOR: forma octetorum
     * ================================================== */

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
          f32* x = _sonum_facere(c, 5200, II, 0.9);
       chorda  octeti;
          i32  k;

    octeti = sonus_qoa_codificare(x, XXI, I, 44100, c->piscina);
    /* VIII + VIII + XVI + II segmenta */
    CREDO_AEQUALIS_I32 (octeti.mensura, XLVIII);
    CREDO_AEQUALIS_I32 (sonus_qoa_mensura(XXI, I), XLVIII);
    {
        hic_manens constans i8 CAPUT[XXXII] = {
            'q', 'o', 'a', 'f', 0, 0, 0, 21,
            1, 0x00, 0xAC, 0x44, 0, 21, 0, 40,
            0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0xE0, 0x00, 0x40, 0x00 };

        CREDO_VERUM (memcmp(octeti.datum, CAPUT, XXXII) == ZEPHYRUM);
    }
    /* segmentum ultimum exemplum unum habet: scala IV, residuum III
     * bitorum, cetera bita 0 */
    CREDO_AEQUALIS_I32 ((i32)(octeti.datum[XL] & I), ZEPHYRUM);
    per (k = XLI; k < XLVIII; k++)
    {
        CREDO_AEQUALIS_I32 ((i32)octeti.datum[k], ZEPHYRUM);
    }

    CREDO_GRADUS ("quadra duo: quadrum alterum ubi locus dicit");
    octeti = sonus_qoa_codificare(x, 5200, II, 48000, c->piscina);
    /* VIII + (VIII + II x (XVI + 2048)) + (VIII + II x XLVIII) */
    CREDO_AEQUALIS_I32 (octeti.mensura, 4248);
    CREDO_AEQUALIS_I32 (sonus_qoa_quadri_locus(I, II), 4144);
    CREDO_AEQUALIS_I32 ((i32)octeti.datum[4144], II);
    CREDO_AEQUALIS_I32 ((i32)octeti.datum[4149], LXXX);

    CREDO_GRADUS ("argumenta quae non valent");
    CREDO_AEQUALIS_I32 (sonus_qoa_codificare(x, ZEPHYRUM, I, 48000,
        c->piscina).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_qoa_codificare(x, X, IX, 48000,
        c->piscina).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_qoa_codificare(x, X, I, ZEPHYRUM,
        c->piscina).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_qoa_codificare(x, X, I, 16777216,
        c->piscina).mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (sonus_qoa_mensura(0xFFFFFFFFU, VIII), ZEPHYRUM);
}


    /* ==================================================
     * ITER: scriptor, deinde lector
     * ================================================== */

interior vacuum
_sectio_iter (
    CredoContextus* c)
{
    i32 canales;

    per (canales = I; canales <= VIII; canales++)
    {
        SonusQoa  q;
             f32* x       = _sonum_facere(c, 6007, canales, 0.9);
          chorda  octeti  = sonus_qoa_codificare(x, 6007, canales,
              48000, c->piscina);

        CREDO_AEQUALIS_I32 (octeti.mensura,
            sonus_qoa_mensura(6007, canales));
        CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM,
            c->piscina,
            &q, NIHIL));
        CREDO_VERUM (q.quadra == 6007 && q.canales == canales);
        CREDO_VERUM (_ratio(x, q.exempla, 6007 * canales) > 40.0);
    }
}

/* sonus difficillimus: strepitus et quadratum. Pondera XVI bitis
 * capi debent: status quem lector ex capite quadri legit idem est quem
 * scriptor tenuit, ergo error non crescit. Strepitus PLENUS formam
 * ipsam excedit (gradus maximus 14336 ex 32768): circa V dB solum */
interior vacuum
_sectio_extrema (
    CredoContextus* c)
{
         f32* x = (f32*)piscina_allocare(c->piscina,
             (memoriae_index)40000 * magnitudo(f32));
         i32 semen = 1917;
         i32 k;
      chorda octeti;
    SonusQoa q;

    per (k = ZEPHYRUM; k < 40000; k++)
    {
        semen  = semen * 1664525U + 1013904223U;
        x[k]   = (f32)((f64)(semen >> XVI) / 32767.5 - 1.0);
    }
    octeti = sonus_qoa_codificare(x, 40000, I, 48000, c->piscina);
    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q,
        NIHIL));
    CREDO_VERUM (_ratio(x, q.exempla, 40000) > 4.0);
    CREDO_VERUM (_ratio(x + 35000, q.exempla + 35000, 5000) > 4.0);
    per (k = ZEPHYRUM; k < 40000; k++)
    {
        x[k] *= 0.25f;
    }
    octeti = sonus_qoa_codificare(x, 40000, I, 48000, c->piscina);
    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q,
        NIHIL));
    CREDO_VERUM (_ratio(x, q.exempla, 40000) > 15.0);
    CREDO_VERUM (_ratio(x + 35000, q.exempla + 35000, 5000) > 15.0);

    per (k = ZEPHYRUM; k < 40000; k++)
    {
        x[k] = (k / 54) % II ? 1.0f : -1.0f;
    }
    octeti = sonus_qoa_codificare(x, 40000, I, 48000, c->piscina);
    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q,
        NIHIL));
    CREDO_VERUM (_ratio(x, q.exempla, 40000) > 12.0);

    CREDO_GRADUS ("silentium: error ad summum gradus unus");
    memset(x, ZEPHYRUM, (memoriae_index)40000 * magnitudo(f32));
    octeti = sonus_qoa_codificare(x, 40000, I, 48000, c->piscina);
    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q,
        NIHIL));
    per (k = ZEPHYRUM; k < 40000; k++)
    {
        si (   q.exempla[k] > 1.01f / 32767.0f
            || q.exempla[k] < -1.01f / 32767.0f)
        {
            frange;
        }
    }
    CREDO_AEQUALIS_I32 (k, 40000);

    CREDO_GRADUS ("ultra scalam coercetur, NaN silentium fit");
    per (k = ZEPHYRUM; k < CC; k++)
    {
        x[k] = k < C ? 3.0f : -3.0f;
    }
    octeti = sonus_qoa_codificare(x, CC, I, 48000, c->piscina);
    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q,
        NIHIL));
    CREDO_VERUM (q.exempla[XC] > 0.98f && q.exempla[XC] <= 1.0f);
    CREDO_VERUM (q.exempla[CXC] < -0.98f && q.exempla[CXC] > -1.001f);
    k = 0x7FC00000U;
    memcpy(&x[ZEPHYRUM], &k, IV);
    octeti = sonus_qoa_codificare(x, I, I, 48000, c->piscina);
    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q,
        NIHIL));
    CREDO_VERUM (q.exempla[ZEPHYRUM] < 0.001f
        && q.exempla[ZEPHYRUM] > -0.001f);
}


    /* ==================================================
     * PARTES: pars prima, quadrum medium solum
     * ================================================== */

interior vacuum
_sectio_partes (
    CredoContextus* c)
{
             f32* x      = _sonum_facere(c, 12000, II, 0.9);
          chorda  octeti = sonus_qoa_codificare(x, 12000, II, 48000,
              c->piscina);
             s16* y      = (s16*)piscina_allocare(c->piscina,
                 (memoriae_index)(SONUS_QOA_QUADRI_EXEMPLA * II)
                     * magnitudo(s16));
        SonusQoa tota;
        SonusQoa prima;
   SonusQoaCaput caput;
             i32 locus = sonus_qoa_quadri_locus(I, II);
             i32 k;
             b32 pares = VERUM;

    CREDO_VERUM (sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &tota, NIHIL));
    CREDO_VERUM (sonus_qoa_decodificare(octeti, 6001, c->piscina,
        &prima, NIHIL));
    CREDO_AEQUALIS_I32 (prima.quadra, 6001);
    CREDO_VERUM (memcmp(prima.exempla, tota.exempla,
        (memoriae_index)(6001 * II) * magnitudo(f32)) == ZEPHYRUM);

    CREDO_VERUM (sonus_qoa_quadrum_decodificare_xvi(
        _chorda_ex(octeti.datum + locus, octeti.mensura - locus), y,
        SONUS_QOA_QUADRI_EXEMPLA, &caput) > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (caput.exempla, SONUS_QOA_QUADRI_EXEMPLA);
    per (k = ZEPHYRUM; k < SONUS_QOA_QUADRI_EXEMPLA * II; k++)
    {
        pares = pares && (f32)y[k] / 32767.0f
            == tota.exempla[SONUS_QOA_QUADRI_EXEMPLA * II + k];
    }
    CREDO_VERUM (pares);
}


    /* ==================================================
     * RECUSATIO
     * ================================================== */

interior vacuum
_recusare (
      CredoContextus* c,
              chorda  octeti,
    constans character* literae)
{
    ChordaAedificator* causa = chorda_aedificator_creare(c->piscina, C);
             SonusQoa  q;

    q.exempla     = NIHIL;
    q.quadra      = DCCLXXVII;
    q.canales     = DCCLXXVII;
    q.frequentia  = DCCLXXVII;
    CREDO_VERUM (!sonus_qoa_decodificare(octeti, ZEPHYRUM, c->piscina,
        &q, causa));
    CREDO_VERUM (chorda_continet(chorda_aedificator_spectare(causa),
        chorda_ex_literis(literae, c->piscina)));
    CREDO_VERUM (q.exempla == NIHIL && q.quadra == DCCLXXVII
        && q.canales == DCCLXXVII && q.frequentia == DCCLXXVII);
}

interior vacuum
_sectio_recusationes (
    CredoContextus* c)
{
    chorda  f = _auream_copiare(c);
       f32* x;
       i32  k;

    f.datum[ZEPHYRUM] = 'Q';
    _recusare(c, f, "qoaf");
    f          = _auream_copiare(c);
    f.mensura  = VII;
    _recusare(c, f, "qoaf");
    f             = _auream_copiare(c);
    f.datum[VII]  = ZEPHYRUM;          /* fluxus */
    _recusare(c, f, "fluxus");
    f            = _auream_copiare(c);
    f.datum[IV]  = 0x7F;               /* caput mendax: 2 x 10^9 */
    _recusare(c, f, "brevior");
    f             = _auream_copiare(c);
    f.datum[VII]  = XXIV;          /* plagula et quadrum discrepant */
    _recusare(c, f, "discrepat");
    f              = _auream_copiare(c);
    f.datum[VIII]  = ZEPHYRUM;         /* canales 0 */
    _recusare(c, f, "fractum");
    f              = _auream_copiare(c);
    f.datum[VIII]  = IX;
    _recusare(c, f, "fractum");
    f            = _auream_copiare(c);
    f.datum[XV]  = LXIV;               /* octeti quadri falsi */
    _recusare(c, f, "fractum");

    CREDO_GRADUS ("omnis plagula truncata recusatur");
    per (k = ZEPHYRUM; k < AUREA_MENSURA; k++)
    {
        SonusQoa q;

        f          = _auream_copiare(c);
        f.mensura  = k;
        CREDO_VERUM (!sonus_qoa_decodificare(f, ZEPHYRUM, c->piscina,
            &q,
            NIHIL));
    }

    CREDO_GRADUS ("canales in quadro secundo mutati");
    x = _sonum_facere(c, 5200, II, 0.5);
    f = sonus_qoa_codificare(x, 5200, II, 48000, c->piscina);
    f.datum[4144] = I;
    _recusare(c, f, "quadrum 1");
    _recusare(c, _chorda_ex(NIHIL, ZEPHYRUM), "qoaf");
}

/* octeti corrupti: lector aut recusat aut finite legit, numquam ruit */
interior vacuum
_sectio_hostilis (
    CredoContextus* c)
{
       f32* x      = _sonum_facere(c, 5400, II, 0.9);
    chorda  bona   = sonus_qoa_codificare(x, 5400, II, 48000,
        c->piscina);
        i8* p       = (i8*)piscina_allocare(c->piscina, bona.mensura);
       i32  semen   = DCCLXXVII;
       i32  lectae  = ZEPHYRUM;
       i32  t;
       i32  k;

    per (t = ZEPHYRUM; t < CC; t++)
    {
        SonusQoa q;

        memcpy(p, bona.datum, bona.mensura);
        per (k = ZEPHYRUM; k < L; k++)
        {
            semen = semen * 1664525U + 1013904223U;
            p[(semen >> VIII) % bona.mensura] = (i8)(semen >> XXIV);
        }
        si (sonus_qoa_decodificare(_chorda_ex(p, bona.mensura),
            ZEPHYRUM,
                c->piscina, &q, NIHIL))
        {
            lectae++;
            CREDO_AEQUALIS_I32 (q.quadra, 5400);
        }
    }
    CREDO_VERUM (lectae > ZEPHYRUM && lectae < CC);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aurea", _sectio_aurea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "extrema", _sectio_extrema, NIHIL, NIHIL, NIHIL, NIHIL },
    { "partes", _sectio_partes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusationes", _sectio_recusationes, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "hostilis", _sectio_hostilis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_qoa", SECTIONES);
}
