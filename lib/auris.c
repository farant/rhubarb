/* auris.c - sonus in numeros (vide include/auris.h; worklog
 * lib/auris.worklog.md)
 *
 * ORDO: (1) non finita numerantur, copia purgata si opus; (2) transitus
 * exemplorum: apex, tonsa, planities, summae (rms, DC, stereo), fines
 * silentii, involucrum I ms; (3) tabulae: fenestra Hann centrata in
 * t * passus super medium canalium, fourier_directa, bandae, forma,
 * fluxus, spectrogramma, unda per passum; (4) initia ex fluxu,
 * tempora in exemplis rectificata; (5) involucrum, crepitus, sutura;
 * (6) sonoritas (sonoritas.h) cum serie per passum. Altitudo,
 * partialia, chroma: planum T7. */
#include "auris.h"
#include "fourier.h"
#include <math.h>
#include <string.h>
#include <stdio.h>

#define AURIS_LIMEN_SILENTII   0.001     /* -60 dBFS amplitudo */
#define AURIS_PLENA_SCALA      0.99997f  /* codex extremus (XVI) */
#define AURIS_INVOLUCRUM_RET   X         /* blocci I ms retentionis */
#define AURIS_CREPITUS_DIM     CCLVI     /* dimidia fenestra |d| */
#define AURIS_CREPITUS_ACIES   MXXIV     /* dimidia fenestra acierum */
#define AURIS_NOVITAS_MINIMA   0.1       /* potentia nova / potentia */

hic_manens constans f32 AURIS_FINES_BANDARUM[VIII] = {
    20.0f, 60.0f, 250.0f, 500.0f, 2000.0f, 4000.0f, 6000.0f, 20000.0f
};

hic_manens constans character* constans AURIS_TITULI_BANDARUM[VII] = {
    "infimum", "grave", "medium grave", "medium", "medium acutum",
    "praesentia", "splendor"
};

hic_manens constans character* constans AURIS_TITULI_VITIORUM[VII] = {
    "tonsura", "continuum", "crepitus", "silentium praevium",
    "silentium caudae", "sutura", "non finita"
};

constans character*
auris_vitii_titulus (
    AurisVitiumGenus genus)
{
    si ((i32)genus > (i32)AURIS_VITIUM_NON_FINITA)
    {
        redde "?";
    }
    redde AURIS_TITULI_VITIORUM[genus];
}

constans character*
auris_bandae_titulus (
    i32 banda)
{
    si (banda >= AURIS_BANDAE)
    {
        redde "?";
    }
    redde AURIS_TITULI_BANDARUM[banda];
}

vacuum
auris_bandae_fines (
     i32  banda,
     f32* infima,
     f32* suprema)
{
    si (banda >= AURIS_BANDAE)
    {
        *infima   = 0.0f;
        *suprema  = 0.0f;
        redde;
    }
    *infima   = AURIS_FINES_BANDARUM[banda];
    *suprema  = AURIS_FINES_BANDARUM[banda + I];
}

/* amplitudo -> dBFS, fundus -120 */
interior f32
_db_amplitudinis (
    f64 a)
{
    f64 d;

    si (a <= 0.0)
    {
        redde AURIS_FUNDUS_DBFS;
    }
    d = 20.0 * log10(a);
    redde d < (f64)AURIS_FUNDUS_DBFS ? AURIS_FUNDUS_DBFS : (f32)d;
}

interior f32
_db_potentiae (
    f64 p)
{
    f64 d;

    si (p <= 0.0)
    {
        redde AURIS_FUNDUS_DBFS;
    }
    d = 10.0 * log10(p);
    redde d < (f64)AURIS_FUNDUS_DBFS ? AURIS_FUNDUS_DBFS : (f32)d;
}

interior b32
_finitum (
    f32 v)
{
    redde v == v && v <= 3.4e38f && v >= -3.4e38f;
}

/* longitudo fenestrae: potentia duorum proxima MMXLVIII * fs / 48000 */
interior i32
_longitudo_fenestrae (
    i32 frequentia)
{
    f64 meta  = 2048.0 * (f64)frequentia / 48000.0;
    i32 n     = LXIV;

    dum (n < 65536 && (f64)(n * II) - meta < meta - (f64)n)
    {
        n *= II;
    }
    redde n;
}

interior vacuum
_vitium_addere (
       AurisAnalysis* a,
    AurisVitiumGenus  genus,
                 f32  tempus,
                 f32  valor,
                 i32  numerus)
{
    AurisVitium* v = &a->vitia[a->vitiorum_numerus];

    v->genus    = genus;
    v->tempus   = tempus;
    v->valor    = valor;
    v->numerus  = numerus;
    a->vitiorum_numerus++;
}

/* mediana parvi ordinis (copia, insertio) */
interior f32
_mediana (
    constans f32* v,
             i32  n)
{
    f32 copia[XXXIII];
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 x = v[k];

        j = k;
        dum (j > ZEPHYRUM && copia[j - I] > x)
        {
            copia[j] = copia[j - I];
            j--;
        }
        copia[j] = x;
    }
    redde n > ZEPHYRUM ? copia[n / II] : 0.0f;
}

/* exemplum medium canalium */
interior f32
_medium (
    constans f32* x,
             i32  t,
             i32  canales)
{
    redde canales == II ? 0.5f * (x[t * II] + x[t * II + I]) : x[t];
}

/* planities (Wiener) in banda occupata [infima, suprema] (1% .. 99%
 * energiae), lata saltem octava et VIII receptaculis: strepitus
 * angustus (filtratus) ~0.5 legitur, non 0 (receptacula vacua supra
 * filtrum logarithmum trahebant - recensio finalis I4); tonus 0;
 * strepitus albus ~0.56 (periodogramma: e^-gamma) */
interior f32
_planities_bandae (
    constans f32* amplitudo,
             i32  receptacula,
             i32  infima,
             i32  suprema)
{
    f64 centrum;
    f64 logarithmi  = 0.0;
    f64 potentia    = 0.0;
    i32 j;
    i32 n;

    si (infima < I)
    {
        infima = I;
    }
    si (suprema < infima * II)
    {
        centrum  = sqrt((f64)infima * (f64)suprema);
        infima   = (i32)floor(centrum / sqrt(2.0));
        suprema  = (i32)ceil(centrum * sqrt(2.0));
    }
    dum (suprema - infima + I < VIII)
    {
        si (infima > I)
        {
            infima--;
        }
        suprema++;
    }
    si (infima < I)
    {
        infima = I;
    }
    si (suprema > receptacula - I)
    {
        suprema = receptacula - I;
    }
    n = suprema >= infima ? suprema - infima + I : ZEPHYRUM;
    si (n == ZEPHYRUM)
    {
        redde 0.0f;
    }
    per (j = infima; j <= suprema; j++)
    {
        f64 p = (f64)amplitudo[j] * (f64)amplitudo[j];

        potentia    += p;
        logarithmi  += log(p + 1e-20);
    }
    si (potentia <= 0.0)
    {
        redde 0.0f;
    }
    redde (f32)(exp(logarithmi / (f64)n) / (potentia / (f64)n));
}

/* initia ex fluxu - tabula t initium est si:
 *   (a) fluxus maximum locale, supra 1.5 x medianam vicinam et 1e-4;
 *   (b) novitas: incrementa potentiae per receptacula >= 10% potentiae
 *       tabulae (undulatio toni constantis ~1e-4, nota nova ~0.3-1);
 *       potentia, non amplitudo, ne multa receptacula parva (aliasing
 *       undae quadratae) novitatem facerent;
 *   (c) potentia fenestrata crescens: initium energiam addit; fenestra
 *       finem soni transiens spectrum spargit sed potentia cadit;
 *   (d) fluxus intra LX dB maximi soni: residuum (continuum demptum in
 *       silentio, fine sectum) non initium.
 * (a) solum undulationem toni non excludebat (recensio finalis I1).
 * Tempus in exemplis: primum |m - continuum| >= dimidium maximi in
 * fenestra ante et intra tabulam. */
interior vacuum
_initia_invenire (
     AurisAnalysis* a,
      constans f32* x,
      constans f32* novitates,
      constans f32* potentiae,
               i32  longitudo)
{
    i32 n       = a->tabularum_numerus;
    i32 passus  = a->passus;
    i32 t;
    s32 ultima          = -C;
    f32 fluxus_maximus  = 0.0f;

    per (t = ZEPHYRUM; t < n; t++)
    {
        si (a->tabulae[t].fluxus > fluxus_maximus)
        {
            fluxus_maximus = a->tabulae[t].fluxus;
        }
    }
    a->initiorum_numerus = ZEPHYRUM;
    per (t = ZEPHYRUM; t < n; t++)
    {
        f32 v[XVII];
        i32 k;
        i32 m        = ZEPHYRUM;
        f32 f        = a->tabulae[t].fluxus;
        b32 maximum  = VERUM;
        s64 ab;
        s64 ad;
        s64 q;
        f32 apex = 0.0f;
        s64 primum;

        per (k = (t >= VIII) ? t - VIII : ZEPHYRUM;
             k <= t + VIII && k < n; k++)
        {
            v[m++] = a->tabulae[k].fluxus;
        }
        per (k = (t >= II) ? t - II : ZEPHYRUM; k <= t + II
            && k < n; k++)
        {
            si (   (k < t && a->tabulae[k].fluxus >= f)
                || (k > t && a->tabulae[k].fluxus > f))
            {
                maximum = FALSUM;
            }
        }
        si (   !maximum || f <= 1e-4f || f <= 1.5f * _mediana(v, m)
            || novitates[t] < AURIS_NOVITAS_MINIMA
            || f < 1e-3f * fluxus_maximus
            || (t > ZEPHYRUM && potentiae[t] <= potentiae[t - I]))
        {
            perge;
        }
        ab = (s64)t * (s64)passus - (s64)(longitudo / II)
             - (s64)(IV * passus);
        ad = (s64)t * (s64)passus + (s64)(longitudo / II);
        si (ab < 0)
        {
            ab = 0;
        }
        si (ad > (s64)a->quadra)
        {
            ad = (s64)a->quadra;
        }
        per (q = ab; q < ad; q++)
        {
            f32 u = (f32)fabs((f64)(_medium(x, (i32)q, a->canales)
                                    - a->continuum));

            si (u > apex)
            {
                apex = u;
            }
        }
        primum = ab;
        per (q = ab; q < ad; q++)
        {
            si ((f32)fabs((f64)(_medium(x, (i32)q, a->canales)
                                - a->continuum)) >= 0.5f * apex)
            {
                primum = q;
                frange;
            }
        }
        /* duplicata: initium intra XXX ms prioris omittitur */
        si (   ultima >= 0 && primum - (s64)ultima
                           < (s64)(a->frequentia * III / C))
        {
            perge;
        }
        a->tabulae[t].initium = VERUM;
        a->initia[a->initiorum_numerus++] = (f32)primum
                                            / (f32)a->frequentia;
        ultima = (s32)primum;
    }
}

hic_manens constans character* constans AURIS_NOMINA_NOTARUM[XII] = {
    "C", "C#", "D", "D#", "E", "F", "F#", "G", "G#", "A", "A#", "B"
};

chorda
auris_nota (
         f32  frequentia,
     Piscina* piscina)
{
    character textus[XXXII];
          f64 nota;
          s32 n;
          s32 centesimae;
          i32 positivus;

    si (frequentia <= 0.0f || !_finitum(frequentia))
    {
        redde chorda_ex_literis("-", piscina);
    }
    nota        = 69.0 + 12.0 * log((f64)frequentia / 440.0) / log(2.0);
    n           = (s32)floor(nota + 0.5);
    centesimae  = (s32)floor((nota - (f64)n) * 100.0 + 0.5);
    positivus   = (i32)(n + MCC);
    sprintf(textus, "%s%d %c%d", AURIS_NOMINA_NOTARUM[positivus % XII],
            (integer)(positivus / XII) - CI, centesimae < 0 ? '-' : '+',
            (integer)(centesimae < 0 ? -centesimae : centesimae));
    redde chorda_ex_literis(textus, piscina);
}

/* ordinatio per acervum, ascendens (mediana altitudinum) */
interior vacuum
_cribrare (
    f32* v,
    i32  radix,
    i32  finis)
{
    dum (radix * II + I < finis)
    {
        i32 filius = radix * II + I;
        f32 t;

        si (filius + I < finis && v[filius + I] > v[filius])
        {
            filius++;
        }
        si (v[radix] >= v[filius])
        {
            redde;
        }
        t          = v[radix];
        v[radix]   = v[filius];
        v[filius]  = t;
        radix      = filius;
    }
}

interior vacuum
_ordinare (
    f32* v,
    i32  n)
{
    i32 k;

    si (n < II)
    {
        redde;
    }
    per (k = n / II; k > ZEPHYRUM; k--)
    {
        _cribrare(v, k - I, n);
    }
    per (k = n - I; k > ZEPHYRUM; k--)
    {
        f32 t = v[ZEPHYRUM];

        v[ZEPHYRUM]  = v[k];
        v[k]         = t;
        _cribrare(v, ZEPHYRUM, k);
    }
}

interior i32
_potentia_duorum_supra (
    i32 n)
{
    i32 m = II;

    dum (m < n)
    {
        m *= II;
    }
    redde m;
}

/* YIN (de Cheveigne et Kawahara 2002) per tabulam: d(mora) =
 * e1 + e2(mora) - 2 c(mora), e per summas praefixas quadratorum, c per
 * correlationem FFT; normatio per mediam cumulativam; limen 0.12,
 * minimum locale, parabola. Tabulae tacitae (rms < -60) non vocales. */
interior b32
_altitudo_metiri (
    AurisAnalysis* a,
     constans f32* x,
          Piscina* piscina)
{
                 i32 fs = a->frequentia;
                 f64 frequentia_maxima = (f64)fs / 8.0 < 2000.0
                                   ? (f64)fs / 8.0 : 2000.0;
                 i32 mora_minima = (i32)floor((f64)fs
                     / frequentia_maxima);
                 i32  mora_maxima  = (i32)ceil((f64)fs / 50.0);
                 i32  fenestra     = a->longitudo_tabulae / II;
                 i32  longitudo;
                 i32  m;
                 i32  receptacula;
    FourierConsilium* consilium;
                 f32* segmentum;
                 f32* initium;
                 f32* ra;
                 f32* ia;
                 f32* rb;
                 f32* ib;
                 f32* correlatio;
                 f64* praefixa;
                 f64* differentia;
                 f64* normata;
                 f32* vocales;
                 i32  vocalium       = ZEPHYRUM;
                 f64  fiducia_summa  = 0.0;
                 i32  t;
                 i32  k;

    si (   a->tabularum_numerus == ZEPHYRUM || mora_minima < II
        || mora_maxima          <= mora_minima + II)
    {
        redde VERUM;
    }
    longitudo    = fenestra + mora_maxima + I;
    m            = _potentia_duorum_supra(longitudo);
    receptacula  = m / II + I;
    consilium    = fourier_consilium_creare(m, piscina);
    segmentum = (f32*)piscina_conari_allocare(piscina,
                    (memoriae_index)m * magnitudo(f32));
    initium = (f32*)piscina_conari_allocare(piscina,
                  (memoriae_index)m * magnitudo(f32));
    correlatio = (f32*)piscina_conari_allocare(piscina,
                     (memoriae_index)m * magnitudo(f32));
    ra = (f32*)piscina_conari_allocare(piscina,
             (memoriae_index)receptacula * magnitudo(f32));
    ia = (f32*)piscina_conari_allocare(piscina,
             (memoriae_index)receptacula * magnitudo(f32));
    rb = (f32*)piscina_conari_allocare(piscina,
             (memoriae_index)receptacula * magnitudo(f32));
    ib = (f32*)piscina_conari_allocare(piscina,
             (memoriae_index)receptacula * magnitudo(f32));
    praefixa = (f64*)piscina_conari_allocare(piscina,
                   (memoriae_index)(longitudo + I) * magnitudo(f64));
    differentia = (f64*)piscina_conari_allocare(piscina,
                      (memoriae_index)(mora_maxima
                          + I) * magnitudo(f64));
    normata = (f64*)piscina_conari_allocare(piscina,
                  (memoriae_index)(mora_maxima + I) * magnitudo(f64));
    vocales = (f32*)piscina_conari_allocare(piscina,
                  (memoriae_index)(a->tabularum_numerus + I)
                  * magnitudo(f32));
    si (   consilium == NIHIL || segmentum == NIHIL || initium == NIHIL
        || correlatio == NIHIL || ra == NIHIL || ia == NIHIL
        || rb == NIHIL
        || ib == NIHIL || praefixa == NIHIL || differentia == NIHIL
        || normata == NIHIL || vocales == NIHIL)
    {
        redde FALSUM;
    }
    per (t = ZEPHYRUM; t < a->tabularum_numerus; t++)
    {
        AurisTabula* b = &a->tabulae[t];
                s64  ab = (s64)t * (s64)a->passus - (s64)(longitudo
                    / II);
                f64 cumulus = 0.0;
                f64 e1;
                s32 mora   = -I;
                f64 motus  = 0.0;
                f64 f0;

        b->vocalis   = FALSUM;
        b->altitudo  = 0.0f;
        b->fiducia   = 0.0f;
        si (b->rms_dbfs <= AURIS_SILENTIUM_DBFS)
        {
            perge;
        }
        praefixa[ZEPHYRUM] = 0.0;
        per (k = ZEPHYRUM; k < m; k++)
        {
            s64 q = ab + (s64)k;
            f32 v = 0.0f;

            si (k < longitudo && q >= 0 && q < (s64)a->quadra)
            {
                v = _medium(x, (i32)q, a->canales);
            }
            segmentum[k]  = v;
            initium[k]    = k < fenestra ? v : 0.0f;
            si (k < longitudo)
            {
                praefixa[k + I] = praefixa[k] + (f64)v * (f64)v;
            }
        }
        fourier_directa(consilium, initium, ra, ia);
        fourier_directa(consilium, segmentum, rb, ib);
        per (k = ZEPHYRUM; k < receptacula; k++)
        {
            f32 r = ra[k] * rb[k] + ia[k] * ib[k];
            f32 i = ra[k] * ib[k] - ia[k] * rb[k];

            ra[k] = r;
            ia[k] = i;
        }
        fourier_inversa(consilium, ra, ia, correlatio);
        e1                 = praefixa[fenestra];
        normata[ZEPHYRUM]  = 1.0;
        per (k = I; k <= mora_maxima; k++)
        {
            f64 e2  = praefixa[k + fenestra] - praefixa[k];
            f64 d   = e1 + e2 - 2.0 * (f64)correlatio[k];

            differentia[k]  = d > 0.0 ? d : 0.0;
            cumulus         += differentia[k];
            normata[k] = cumulus > 0.0
                         ? differentia[k] * (f64)k / cumulus : 1.0;
        }
        /* quaestio ab mora II, non a minima: tonus supra ambitum
         * primum ibi infra limen cadit; a minima quaerens
         * subharmonicam cum fiducia legebat (MMM Hz -> 1500.7;
         * recensio finalis I2) - talis tabula non vocalis */
        per (k = II; k < mora_maxima; k++)
        {
            si (normata[k] < 0.12)
            {
                mora = (s32)k;
                dum (   (i32)mora + I < mora_maxima
                     && normata[mora + I] < normata[mora])
                {
                    mora++;
                }
                frange;
            }
        }
        si (mora < 0)
        {
            mora = (s32)II;
            per (k = II; k < mora_maxima; k++)
            {
                si (normata[k] < normata[mora])
                {
                    mora = (s32)k;
                }
            }
        }
        si ((i32)mora < mora_minima)
        {
            perge;
        }
        si ((i32)mora > mora_minima && (i32)mora < mora_maxima)
        {
            f64 alpha        = normata[mora - I];
            f64 beta         = normata[mora];
            f64 gamma        = normata[mora + I];
            f64 denominator  = alpha - 2.0 * beta + gamma;

            si (denominator > 0.0)
            {
                motus = 0.5 * (alpha - gamma) / denominator;
            }
        }
        f0          = (f64)fs / ((f64)mora + motus);
        b->fiducia  = (f32)(1.0 - normata[mora]);
        si (b->fiducia < 0.0f)
        {
            b->fiducia = 0.0f;
        }
        si (   normata[mora] < 0.2 && f0 >= 50.0
            && f0 <= frequentia_maxima * 1.05)
        {
            b->vocalis           = VERUM;
            b->altitudo          = (f32)f0;
            vocales[vocalium++]  = (f32)f0;
            fiducia_summa        += (f64)b->fiducia;
        }
    }
    a->vocalium_pars = (f32)vocalium / (f32)a->tabularum_numerus;
    si (vocalium > ZEPHYRUM)
    {
        _ordinare(vocales, vocalium);
        a->altitudo_media  = vocales[vocalium / II];
        a->fiducia_media   = (f32)(fiducia_summa / (f64)vocalium);
    }
    redde VERUM;
}

/* partialia: FFT longa (~VIII M CXCII ad XLVIII milia) in medio tractus
 * stabilissimi (IV tabulae fluxu medio minimo, tabula 0 exclusa);
 * fenestra Blackman-Harris (IV termini, lobi laterales -92 dB, infra
 * limen apicum -60 dB) super partem fenestrae INTRA sonum tantum: sonus
 * brevior (baculum, 1584 exempla) aliter recte fenestratus erat, lobi
 * eius apices falsos dabant (recensio finalis I3); amplitudo per summam
 * ponderum normata; apices cum parabola in log amplitudinis; XVI
 * fortissimi, ordine frequentiae; fundamentalis = infimus intra XXX dB
 * fortissimi */
interior b32
_partialia_metiri (
    AurisAnalysis* a,
     constans f32* x,
          Piscina* piscina)
{
                 i32  n                = a->tabularum_numerus;
                 i32  initium_tractus  = n / II;
                 f64  optimus          = 1e300;
                 i32  longitudo;
                 i32  receptacula;
    FourierConsilium* consilium;
                 f32* tabula;
                 f32* re;
                 f32* im;
                 f32* amplitudo;
                 s64  centrum;
                 s64  ab;
                 s64  ad;
                 i32  extentus;
                 f64  pondera     = 0.0;
                 f64  scala;
                 f32  apex_spectri = 0.0f;
       AurisPartiale  inventa[AURIS_PARTIALIA_MAXIMA];
                 i32  inventorum = ZEPHYRUM;
                 i32  k;
                 i32  j;
                 f32  fortissimus    = -1000.0f;
                 f32  fundamentalis  = 0.0f;

    si (a->silentium || n == ZEPHYRUM)
    {
        redde VERUM;
    }
    per (k = I; k + IV <= n; k++)
    {
        f64 summa     = 0.0;
        b32 sonantes  = VERUM;

        per (j = k; j < k + IV; j++)
        {
            summa += (f64)a->tabulae[j].fluxus;
            si (a->tabulae[j].rms_dbfs <= AURIS_SILENTIUM_DBFS)
            {
                sonantes = FALSUM;
            }
        }
        si (sonantes && summa < optimus)
        {
            optimus          = summa;
            initium_tractus  = k;
        }
    }
    centrum = (s64)((f64)initium_tractus * (f64)a->passus
                    + 1.5 * (f64)a->passus);
    longitudo    = _longitudo_fenestrae(a->frequentia) * IV;
    receptacula  = longitudo / II + I;
    consilium    = fourier_consilium_creare(longitudo, piscina);
    tabula = (f32*)piscina_conari_allocare(piscina,
                 (memoriae_index)longitudo * magnitudo(f32));
    re = (f32*)piscina_conari_allocare(piscina,
             (memoriae_index)receptacula * magnitudo(f32));
    im = (f32*)piscina_conari_allocare(piscina,
             (memoriae_index)receptacula * magnitudo(f32));
    amplitudo = (f32*)piscina_conari_allocare(piscina,
                    (memoriae_index)receptacula * magnitudo(f32));
    si (   consilium == NIHIL || tabula == NIHIL || re == NIHIL
        || im        == NIHIL
        || amplitudo == NIHIL)
    {
        redde FALSUM;
    }
    ab = centrum - (s64)(longitudo / II);
    ad = ab + (s64)longitudo;
    si (ab < 0)
    {
        ab = 0;
    }
    si (ad > (s64)a->quadra)
    {
        ad = (s64)a->quadra;
    }
    extentus = ad > ab ? (i32)(ad - ab) : ZEPHYRUM;
    si (extentus < XVI)
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < longitudo; k++)
    {
        f64 w = 0.0;
        f32 v = 0.0f;

        si (k < extentus)
        {
            f64 u = II * 3.14159265358979323846 * (f64)k
                    / (f64)(extentus - I);

            w = 0.35875 - 0.48829 * cos(u) + 0.14128 * cos(2.0 * u)
                - 0.01168 * cos(3.0 * u);
            v = _medium(x, (i32)(ab + (s64)k), a->canales)
                - a->continuum;
            pondera += w;
        }
        tabula[k] = (f32)((f64)v * w);
    }
    fourier_directa(consilium, tabula, re, im);
    scala = 2.0 / pondera;
    per (k = ZEPHYRUM; k < receptacula; k++)
    {
        amplitudo[k] = (f32)(sqrt((f64)re[k] * (f64)re[k]
                                  + (f64)im[k] * (f64)im[k]) * scala);
        si (k > ZEPHYRUM && amplitudo[k] > apex_spectri)
        {
            apex_spectri = amplitudo[k];
        }
    }
    per (k = II; k + II < receptacula; k++)
    {
                  f64 alpha;
                  f64 beta;
                  f64 gamma;
                  f64 denominator;
                  f64 motus = 0.0;
        AurisPartiale novum;
                  i32 locus;

        si (   amplitudo[k] <= amplitudo[k - I]
            || amplitudo[k] < amplitudo[k + I]
            || amplitudo[k] < 0.001f * apex_spectri)
        {
            perge;
        }
        alpha        = log((f64)amplitudo[k - I] + 1e-12);
        beta         = log((f64)amplitudo[k] + 1e-12);
        gamma        = log((f64)amplitudo[k + I] + 1e-12);
        denominator  = alpha - 2.0 * beta + gamma;
        si (denominator < 0.0)
        {
            motus = 0.5 * (alpha - gamma) / denominator;
        }
        novum.frequentia = (f32)(((f64)k + motus) * (f64)a->frequentia
                                 / (f64)longitudo);
        novum.dbfs = (f32)(20.0 / log(10.0)
                           * (beta - 0.25 * (alpha - gamma) * motus));
        novum.ratio = 0.0f;
        /* insertio inter XVI fortissimos (ordine fortitudinis) */
        locus = inventorum;
        si (inventorum == AURIS_PARTIALIA_MAXIMA)
        {
            si (novum.dbfs <= inventa[inventorum - I].dbfs)
            {
                perge;
            }
            locus = inventorum - I;
        }
        alioquin
        {
            inventorum++;
        }
        dum (locus > ZEPHYRUM && inventa[locus - I].dbfs < novum.dbfs)
        {
            inventa[locus] = inventa[locus - I];
            locus--;
        }
        inventa[locus] = novum;
    }
    /* ordine frequentiae */
    per (k = I; k < inventorum; k++)
    {
        AurisPartiale v = inventa[k];

        j = k;
        dum (j > ZEPHYRUM && inventa[j - I].frequentia > v.frequentia)
        {
            inventa[j] = inventa[j - I];
            j--;
        }
        inventa[j] = v;
    }
    per (k = ZEPHYRUM; k < inventorum; k++)
    {
        si (inventa[k].dbfs > fortissimus)
        {
            fortissimus = inventa[k].dbfs;
        }
    }
    per (k = ZEPHYRUM; k < inventorum; k++)
    {
        si (inventa[k].dbfs >= fortissimus - 30.0f)
        {
            fundamentalis = inventa[k].frequentia;
            frange;
        }
    }
    per (k = ZEPHYRUM; k < inventorum; k++)
    {
        a->partialia[k] = inventa[k];
        a->partialia[k].ratio = fundamentalis > 0.0f
                                ? inventa[k].frequentia / fundamentalis
                                : 0.0f;
    }
    a->partialium_numerus = inventorum;
    redde VERUM;
}

/* |d| maximus intra AURIS_CREPITUS_ACIES circa t, praeter d(t) et
 * d(t + I) ipsos: acies quas unda ipsa habet. Fenestra latior quam
 * AURIS_CREPITUS_DIM ut acies quadratae gravis (semicyclus LXV Hz =
 * VII ms) intra eam cadat. */
interior f64
_saltus_vicinus_maximus (
    constans f32* x,
             i32  canales,
             i32  c,
             i32  t,
             i32  quadra)
{
    i32 ab = t > AURIS_CREPITUS_ACIES ? t - AURIS_CREPITUS_ACIES : I;
    i32 ad = t + AURIS_CREPITUS_ACIES < quadra
           ? t + AURIS_CREPITUS_ACIES : quadra - I;
    f64 maximum = 0.0;
    i32 j;

    per (j = ab; j <= ad; j++)
    {
        f64 d;

        si (j == t || j == t + I)
        {
            perge;
        }
        d = fabs((f64)x[j * canales + c] - (f64)x[(j - I) * canales
            + c]);
        si (d > maximum)
        {
            maximum = d;
        }
    }
    redde maximum;
}

AurisAnalysis*
auris_metiri (
           constans f32* exempla,
                    i32  quadra,
                    i32  canales,
                    i32  frequentia,
    constans AurisOptiones* optiones,
               Piscina*  piscina)
{
    AurisAnalysis* a;
     constans f32* x = exempla;
              i32  n_exempla;
              i32  non_finita          = ZEPHYRUM;
              s32  primum_non_finitum  = -I;
              i32  k;
              i32  t;
              i32  c;
              f64  summa_q            = 0.0;
              f64  summa              = 0.0;
              f64  energia_l          = 0.0;
              f64  energia_r          = 0.0;
              f64  productum_lr       = 0.0;
              f64  energia_media      = 0.0;
              f64  energia_lateralis  = 0.0;
              f32  apex               = 0.0f;
              s32  prima_tonsa        = -I;
              i32  planities_exempla  = ZEPHYRUM;
              s32  prima_planities    = -I;
              s32  primum_sonans      = -I;
              s32  ultimum_sonans     = -I;
              i32  longitudo;
              i32  passus;
              i32  receptacula;
              f64  nyquist;
              i32  blocus;
              i32  blocorum;
              f32* involucrum;
              f32* retentum;
              f32* novitates = NIHIL;   /* potentia nova / tabulae */
              f32* potentiae = NIHIL;   /* potentia fenestrata */

    si ((canales != I && canales != II) || frequentia == ZEPHYRUM)
    {
        redde NIHIL;
    }
    a = (AurisAnalysis*)piscina_conari_allocare(piscina,
            magnitudo(AurisAnalysis));
    si (a == NIHIL)
    {
        redde NIHIL;
    }
    memset(a, ZEPHYRUM, magnitudo(AurisAnalysis));
    n_exempla        = quadra * canales;
    a->quadra        = quadra;
    a->canales       = canales;
    a->frequentia    = frequentia;
    a->duratio       = (f32)quadra / (f32)frequentia;
    a->stereo        = canales == II;
    a->sutura        = AURIS_ABSENS;
    a->sutura_limes  = AURIS_ABSENS;
    a->ordines          = (optiones != NIHIL && optiones->ordines > I)
                          ? optiones->ordines : AURIS_ORDINES_ORDINARII;
    longitudo             = _longitudo_fenestrae(frequentia);
    passus                = longitudo / IV;
    receptacula           = longitudo / II + I;
    nyquist               = (f64)frequentia / 2.0;
    a->longitudo_tabulae  = longitudo;
    a->passus             = passus;
    a->frequentia_infima  = 20.0f;
    a->frequentia_suprema = nyquist
        < 20000.0 ? (f32)nyquist : 20000.0f;
    a->vitia = (AurisVitium*)piscina_conari_allocare(piscina,
                   VIII * magnitudo(AurisVitium));
    si (a->vitia == NIHIL)
    {
        redde NIHIL;
    }

    /* (1) non finita */
    per (k = ZEPHYRUM; k < n_exempla; k++)
    {
        si (!_finitum(exempla[k]))
        {
            si (primum_non_finitum < 0)
            {
                primum_non_finitum = (s32)(k / canales);
            }
            non_finita++;
        }
    }
    si (non_finita > ZEPHYRUM)
    {
        f32* purgata = (f32*)piscina_conari_allocare(piscina,
                           (memoriae_index)(n_exempla + I)
                           * magnitudo(f32));

        si (purgata == NIHIL)
        {
            redde NIHIL;
        }
        per (k = ZEPHYRUM; k < n_exempla; k++)
        {
            purgata[k] = _finitum(exempla[k]) ? exempla[k] : 0.0f;
        }
        x = purgata;
    }

    /* (2) transitus exemplorum */
    per (c = ZEPHYRUM; c < canales; c++)
    {
        i32 cursus = ZEPHYRUM;

        per (t = ZEPHYRUM; t < quadra; t++)
        {
            f32 v = x[t * canales + c];
            f32 u = v < 0.0f ? -v : v;

            si (u > apex)
            {
                apex = u;
            }
            si (u > 1.0f)
            {
                a->tonsa++;
                si (prima_tonsa < 0 || (s32)t < prima_tonsa)
                {
                    prima_tonsa = (s32)t;
                }
            }
            si (u >= AURIS_PLENA_SCALA && u <= 1.0f)
            {
                cursus++;
            }
            alioquin
            {
                si (cursus >= III)
                {
                    planities_exempla += cursus;
                    si (   prima_planities < 0
                        || (s32)(t - cursus) < prima_planities)
                    {
                        prima_planities = (s32)(t - cursus);
                    }
                }
                cursus = ZEPHYRUM;
            }
            si ((f64)u > AURIS_LIMEN_SILENTII)
            {
                si (primum_sonans < 0 || (s32)t < primum_sonans)
                {
                    primum_sonans = (s32)t;
                }
                si ((s32)t > ultimum_sonans)
                {
                    ultimum_sonans = (s32)t;
                }
            }
            summa_q  += (f64)v * (f64)v;
            summa    += (f64)v;
        }
        si (cursus >= III)
        {
            planities_exempla += cursus;
        }
    }
    si (canales == II)
    {
        per (t = ZEPHYRUM; t < quadra; t++)
        {
            f64 l = (f64)x[t * II];
            f64 r = (f64)x[t * II + I];
            f64 m = 0.5 * (l + r);
            f64 s = 0.5 * (l - r);

            energia_l          += l * l;
            energia_r          += r * r;
            productum_lr       += l * r;
            energia_media      += m * m;
            energia_lateralis  += s * s;
        }
    }
    a->apex_dbfs = _db_amplitudinis((f64)apex);
    a->rms_dbfs  = n_exempla > ZEPHYRUM
                   ? _db_amplitudinis(sqrt(summa_q / (f64)n_exempla))
                   : AURIS_FUNDUS_DBFS;
    a->crista_db = a->apex_dbfs - a->rms_dbfs;
    a->continuum = n_exempla > ZEPHYRUM
                   ? (f32)(summa / (f64)n_exempla) : 0.0f;
    a->silentium = quadra == ZEPHYRUM
                   || (f64)apex <= AURIS_LIMEN_SILENTII;
    si (a->stereo)
    {
        a->correlatio = (energia_l > 0.0 && energia_r > 0.0)
                        ? (f32)(productum_lr
                            / sqrt(energia_l * energia_r)) : 0.0f;
        a->latitudo = (energia_media + energia_lateralis
            > 0.0) ? (f32)(energia_lateralis / (energia_media
                + energia_lateralis)) : 0.0f;
        si (energia_l > 0.0 && energia_r > 0.0)
        {
            a->aequilibrium_db = (f32)(10.0 * log10(energia_l
                / energia_r));
        }
        alioquin
        {
            a->aequilibrium_db = energia_l > 0.0 ? 120.0f
                                 : (energia_r > 0.0 ? -120.0f : 0.0f);
        }
        a->iactura_mono_db = (energia_l + energia_r > 0.0)
                             ? _db_potentiae(energia_media
                                 / (0.5 * (energia_l + energia_r)))
                             : 0.0f;
    }

    /* (3) tabulae */
    a->tabularum_numerus = quadra == ZEPHYRUM ? ZEPHYRUM
                           : (quadra + passus - I) / passus;
    {
                     i32  numerus = a->tabularum_numerus;
        FourierConsilium* consilium;
         FourierFenestra  fenestra;
                     f32* tabula;
                     f32* re;
                     f32* im;
                     f32* amplitudo;
                     f32* prior;
                     f64  scala;
                     f64  pondus_summa       = 0.0;
                     f64  centrum_summa      = 0.0;
                     f64  declinatio_summa   = 0.0;
                     f64  planities_summa    = 0.0;
                     i32  planities_numerus  = ZEPHYRUM;
                     f64  bandae_summa[AURIS_BANDAE];
                     f64  chroma_summa[AURIS_CHROMA];
                     f64  ratio = log((f64)a->frequentia_suprema
                                      / (f64)a->frequentia_infima);

        per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
        {
            bandae_summa[k] = 0.0;
        }
        per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
        {
            chroma_summa[k] = 0.0;
        }
        a->tabulae = (AurisTabula*)piscina_conari_allocare(piscina,
                         (memoriae_index)(numerus + I)
                         * magnitudo(AurisTabula));
        a->spectrogramma = (f32*)piscina_conari_allocare(piscina,
                               (memoriae_index)(numerus + I)
                               * (memoriae_index)a->ordines
                               * magnitudo(f32));
        a->unda_minima = (f32*)piscina_conari_allocare(piscina,
                             (memoriae_index)(numerus + I)
                             * magnitudo(f32));
        a->unda_maxima = (f32*)piscina_conari_allocare(piscina,
                             (memoriae_index)(numerus + I)
                             * magnitudo(f32));
        a->initia = (f32*)piscina_conari_allocare(piscina,
                        (memoriae_index)(numerus + I) * magnitudo(f32));
        novitates = (f32*)piscina_conari_allocare(piscina,
                     (memoriae_index)(numerus + I) * magnitudo(f32));
        potentiae = (f32*)piscina_conari_allocare(piscina,
                        (memoriae_index)(numerus + I) * magnitudo(f32));
        consilium = fourier_consilium_creare(longitudo, piscina);
        tabula = (f32*)piscina_conari_allocare(piscina,
                     (memoriae_index)longitudo * magnitudo(f32));
        re = (f32*)piscina_conari_allocare(piscina,
                 (memoriae_index)receptacula * magnitudo(f32));
        im = (f32*)piscina_conari_allocare(piscina,
                 (memoriae_index)receptacula * magnitudo(f32));
        amplitudo = (f32*)piscina_conari_allocare(piscina,
                        (memoriae_index)receptacula * magnitudo(f32));
        prior = (f32*)piscina_conari_allocare(piscina,
                    (memoriae_index)receptacula * magnitudo(f32));
        si (   a->tabulae == NIHIL || a->spectrogramma == NIHIL
            || a->unda_minima == NIHIL || a->unda_maxima == NIHIL
            || a->initia == NIHIL || novitates == NIHIL
            || potentiae == NIHIL
            || consilium == NIHIL
            || tabula == NIHIL
            || re == NIHIL || im == NIHIL || amplitudo == NIHIL
            || prior == NIHIL
            || !fourier_fenestram_parare(&fenestra,
            FOURIER_FENESTRA_HANN,
                                         longitudo, piscina))
        {
            redde NIHIL;
        }
        memset(a->tabulae, ZEPHYRUM,
               (memoriae_index)(numerus + I) * magnitudo(AurisTabula));
        per (k = ZEPHYRUM; k < receptacula; k++)
        {
            prior[k] = 0.0f;
        }
        scala = 1.0 / ((f64)longitudo * (f64)fenestra.lucrum_coherens);

        per (t = ZEPHYRUM; t < numerus; t++)
        {
            AurisTabula* b        = &a->tabulae[t];
                    s64  centrum  = (s64)t * (s64)passus;
                    s64  ab       = centrum - (s64)(longitudo / II);
                    i32  j;
                    f64  potentia           = 0.0;
                    f64  momentum           = 0.0;
                    f64  fluxus             = 0.0;
                    f64  nova               = 0.0;
                    f64  summa_quadratorum  = 0.0;
                    f32  minimum            = 0.0f;
                    f32  maximum            = 0.0f;
                    f32  apex_tabulae       = 0.0f;
                    i32  spatium_finis;
                    i32  r;

            b->tempus = (f32)((f64)centrum / (f64)frequentia);
            /* gradus et unda per passum [t*passus, (t+1)*passus) */
            spatium_finis = (t + I) * passus < quadra
                            ? (t + I) * passus : quadra;
            per (j = t * passus; j < spatium_finis; j++)
            {
                per (c = ZEPHYRUM; c < canales; c++)
                {
                    f32 v = x[j * canales + c];
                    f32 u = v < 0.0f ? -v : v;

                    summa_quadratorum += (f64)v * (f64)v;
                    si (u > apex_tabulae)
                    {
                        apex_tabulae = u;
                    }
                    si (v < minimum)
                    {
                        minimum = v;
                    }
                    si (v > maximum)
                    {
                        maximum = v;
                    }
                }
            }
            b->rms_dbfs = spatium_finis > t * passus
                          ? _db_amplitudinis(sqrt(summa_quadratorum
                                / (f64)((spatium_finis - t * passus)
                                        * canales)))
                          : AURIS_FUNDUS_DBFS;
            b->apex_dbfs       = _db_amplitudinis((f64)apex_tabulae);
            a->unda_minima[t]  = minimum;
            a->unda_maxima[t]  = maximum;

            /* fenestra centrata super medium, continuo (DC) dempto:
             * ille in vitio 'continuum' nuntiatur; in spectro
             * receptaculum 1 (Hann) implebat et centrum bandasque
             * trahebat (recensio finalis I5) */
            per (j = ZEPHYRUM; j < longitudo; j++)
            {
                s64 q = ab + (s64)j;
                f32 v = 0.0f;

                si (q >= 0 && q < (s64)quadra)
                {
                    v = _medium(x, (i32)q, canales) - a->continuum;
                }
                tabula[j] = v * fenestra.pondera[j];
            }
            fourier_directa(consilium, tabula, re, im);
            per (j = ZEPHYRUM; j < receptacula; j++)
            {
                f64 m = sqrt((f64)re[j] * (f64)re[j]
                             + (f64)im[j] * (f64)im[j]) * scala;

                amplitudo[j] = (f32)((j == ZEPHYRUM
                                      || j == receptacula - I)
                                     ? m : 2.0 * m);
            }
            /* bandae, forma, fluxus */
            per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
            {
                f64 p = 0.0;

                si ((f64)AURIS_FINES_BANDARUM[k] >= nyquist)
                {
                    b->bandae[k] = AURIS_ABSENS;
                    perge;
                }
                per (j = I; j < receptacula; j++)
                {
                    f64 f = (f64)j * (f64)frequentia / (f64)longitudo;

                    si (   f >= (f64)AURIS_FINES_BANDARUM[k]
                        && f < (f64)AURIS_FINES_BANDARUM[k + I])
                    {
                        p += (f64)amplitudo[j] * (f64)amplitudo[j];
                    }
                }
                p /= 2.0 * (f64)fenestra.latitudo_strepitus;
                b->bandae[k] = _db_potentiae(p);
                bandae_summa[k] += p;
            }
            per (j = I; j < receptacula; j++)
            {
                f64 p = (f64)amplitudo[j] * (f64)amplitudo[j];
                f64 f = (f64)j * (f64)frequentia / (f64)longitudo;
                f64 d = (f64)amplitudo[j] - (f64)prior[j];
                f64 q = p - (f64)prior[j] * (f64)prior[j];

                potentia += p;
                momentum += p * f;
                si (d > 0.0)
                {
                    fluxus += d;
                }
                si (q > 0.0)
                {
                    nova += q;
                }
                prior[j] = amplitudo[j];
            }
            b->fluxus     = (f32)fluxus;
            potentiae[t]  = (f32)potentia;
            novitates[t]  = potentia > 0.0 ? (f32)(nova / potentia)
                                           : 0.0f;
            si (potentia > 1e-14)
            {
                f64 cumulus          = 0.0;
                i32 occupata_prima   = ZEPHYRUM;
                i32 occupata_ultima  = ZEPHYRUM;

                b->centrum = (f32)(momentum / potentia);
                per (j = I; j < receptacula; j++)
                {
                    f64 prius = cumulus;

                    cumulus += (f64)amplitudo[j] * (f64)amplitudo[j];
                    si (   occupata_prima == ZEPHYRUM
                        && cumulus        >= 0.01 * potentia)
                    {
                        occupata_prima = j;
                    }
                    si (   prius < 0.85 * potentia
                        && cumulus >= 0.85 * potentia)
                    {
                        b->declinatio = (f32)((f64)j * (f64)frequentia
                                              / (f64)longitudo);
                    }
                    si (cumulus >= 0.99 * potentia)
                    {
                        occupata_ultima = j;
                        frange;
                    }
                }
                si (occupata_ultima < occupata_prima)
                {
                    occupata_ultima = receptacula - I;
                }
                b->planities = _planities_bandae(amplitudo, receptacula,
                                                 occupata_prima,
                                                 occupata_ultima);
                pondus_summa      += potentia;
                centrum_summa     += potentia * (f64)b->centrum;
                declinatio_summa  += potentia * (f64)b->declinatio;
                si (b->rms_dbfs > AURIS_SILENTIUM_DBFS)
                {
                    planities_summa += (f64)b->planities;
                    planities_numerus++;
                }
            }
            /* chroma: apices 50 Hz - 5 kHz, frequentia per parabolam */
            {
                f64 chroma[AURIS_CHROMA];
                f64 summum_chromatis  = 0.0;
                f32 apex_spectri      = 0.0f;

                per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
                {
                    chroma[k] = 0.0;
                }
                per (j = I; j < receptacula; j++)
                {
                    si (amplitudo[j] > apex_spectri)
                    {
                        apex_spectri = amplitudo[j];
                    }
                }
                per (j = I; j + I < receptacula; j++)
                {
                    f64 f = (f64)j * (f64)frequentia / (f64)longitudo;
                    f64 alpha;
                    f64 beta;
                    f64 gamma;
                    f64 denominator;
                    f64 motus = 0.0;
                    f64 nota;
                    s32 classis;

                    si (   f < 50.0 || f > 5000.0
                        || amplitudo[j] <= amplitudo[j - I]
                        || amplitudo[j] < amplitudo[j + I]
                        || amplitudo[j] < 0.001f * apex_spectri
                        || amplitudo[j] <= 0.0f)
                    {
                        perge;
                    }
                    alpha        = log((f64)amplitudo[j - I] + 1e-12);
                    beta         = log((f64)amplitudo[j] + 1e-12);
                    gamma        = log((f64)amplitudo[j + I] + 1e-12);
                    denominator  = alpha - 2.0 * beta + gamma;
                    si (denominator < 0.0)
                    {
                        motus = 0.5 * (alpha - gamma) / denominator;
                    }
                    f = ((f64)j + motus) * (f64)frequentia
                        / (f64)longitudo;
                    nota     = 69.0 + 12.0 * log(f / 440.0) / log(2.0);
                    classis  = (s32)floor(nota + 0.5) + MCC;
                    chroma[classis % XII] += (f64)amplitudo[j]
                                             * (f64)amplitudo[j];
                }
                per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
                {
                    si (chroma[k] > summum_chromatis)
                    {
                        summum_chromatis = chroma[k];
                    }
                    chroma_summa[k] += chroma[k];
                }
                per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
                {
                    b->chroma[k] = summum_chromatis > 0.0
                                   ? (f32)(chroma[k] / summum_chromatis)
                                   : 0.0f;
                }
            }
            /* spectrogramma */
            per (r = ZEPHYRUM; r < a->ordines; r++)
            {
                f64 fi = (f64)a->frequentia_infima
                         * exp(ratio * (f64)r / (f64)a->ordines);
                f64 fs_ = (f64)a->frequentia_infima
                          * exp(ratio * (f64)(r + I) / (f64)a->ordines);
                f64 fc = (f64)a->frequentia_infima
                         * exp(ratio * ((f64)r + 0.5)
                               / (f64)a->ordines);
                f64 bi = fi * (f64)longitudo / (f64)frequentia;
                f64 bs = fs_ * (f64)longitudo / (f64)frequentia;
                i32 receptaculum_primum = (i32)ceil(bi);
                i32 receptaculum_ultimum = (i32)floor(bs);
                f64 v = 0.0;

                si (receptaculum_ultimum >= receptacula)
                {
                    receptaculum_ultimum = receptacula - I;
                }
                si (receptaculum_primum <= receptaculum_ultimum)
                {
                    per (j = receptaculum_primum; j
                        <= receptaculum_ultimum; j++)
                    {
                        si ((f64)amplitudo[j] > v)
                        {
                            v = (f64)amplitudo[j];
                        }
                    }
                }
                alioquin
                {
                    f64 locus = fc * (f64)longitudo / (f64)frequentia;
                    i32 j0 = (i32)floor(locus);
                    f64 fractio = locus - (f64)j0;

                    si (j0 + I < receptacula)
                    {
                        v = (f64)amplitudo[j0] * (1.0 - fractio)
                            + (f64)amplitudo[j0 + I] * fractio;
                    }
                }
                a->spectrogramma[t * a->ordines + r] =
                    _db_amplitudinis(v);
            }
        }
        si (pondus_summa > 0.0)
        {
            f64 optima = -1.0;

            a->centrum_medium = (f32)(centrum_summa / pondus_summa);
            a->declinatio_media = (f32)(declinatio_summa
                / pondus_summa);
            per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
            {
                si (bandae_summa[k] > optima)
                {
                    optima             = bandae_summa[k];
                    a->banda_dominans  = k;
                }
            }
        }
        a->planities_media = planities_numerus > ZEPHYRUM
                             ? (f32)(planities_summa
                                     / (f64)planities_numerus)
                             : 0.0f;
        {
            f64 summum = 0.0;

            per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
            {
                si (chroma_summa[k] > summum)
                {
                    summum = chroma_summa[k];
                }
            }
            per (k = ZEPHYRUM; k < AURIS_CHROMA; k++)
            {
                a->chroma[k] = summum > 0.0
                               ? (f32)(chroma_summa[k] / summum) : 0.0f;
            }
        }
    }

    /* (4) initia */
    _initia_invenire(a, x, novitates, potentiae, longitudo);

    /* (4b) altitudo et partialia (planum T7) */
    si (   !_altitudo_metiri(a, x, piscina)
        || !_partialia_metiri(a, x, piscina))
    {
        redde NIHIL;
    }

    /* (5) involucrum I ms, retentum X ms praecedentes */
    blocus = frequentia / M > ZEPHYRUM ? frequentia / M : I;
    blocorum = (quadra + blocus - I) / blocus;
    a->impetus = -1.0f;
    a->tempus_apicis = -1.0f;
    a->lapsus_viginti = -1.0f;
    a->lapsus_sexaginta = -1.0f;
    involucrum = (f32*)piscina_conari_allocare(piscina,
                     (memoriae_index)(blocorum + I) * magnitudo(f32));
    retentum = (f32*)piscina_conari_allocare(piscina,
                   (memoriae_index)(blocorum + I) * magnitudo(f32));
    si (involucrum == NIHIL || retentum == NIHIL)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < blocorum; k++)
    {
        f32 m = 0.0f;
        i32 j;

        per (j = k * blocus; j < (k + I) * blocus && j < quadra; j++)
        {
            per (c = ZEPHYRUM; c < canales; c++)
            {
                f32 u = x[j * canales + c];

                u = u < 0.0f ? -u : u;
                si (u > m)
                {
                    m = u;
                }
            }
        }
        involucrum[k] = m;
    }
    per (k = ZEPHYRUM; k < blocorum; k++)
    {
        f32 m = 0.0f;
        i32 j;

        per (j = (k >= AURIS_INVOLUCRUM_RET)
                 ? k - AURIS_INVOLUCRUM_RET : ZEPHYRUM;
             j <= k; j++)
        {
            si (involucrum[j] > m)
            {
                m = involucrum[j];
            }
        }
        retentum[k] = m;
    }
    si (!a->silentium && blocorum > ZEPHYRUM)
    {
        f32 summum         = 0.0f;
        i32 locus_apicis   = ZEPHYRUM;
        s32 decem          = -I;
        s32 nonaginta      = -I;
        f64 duratio_bloci  = (f64)blocus / (f64)frequentia;
        s32 primum         = -I;
        s32 ultimum        = -I;

        per (k = ZEPHYRUM; k < blocorum; k++)
        {
            si (retentum[k] > summum)
            {
                summum        = retentum[k];
                locus_apicis  = k;
            }
            si ((f64)involucrum[k] >= AURIS_LIMEN_SILENTII)
            {
                si (primum < 0)
                {
                    primum = (s32)k;
                }
                ultimum = (s32)k;
            }
        }
        per (k = ZEPHYRUM; k <= locus_apicis; k++)
        {
            si (decem < 0 && retentum[k] >= 0.1f * summum)
            {
                decem = (s32)k;
            }
            si (nonaginta < 0 && retentum[k] >= 0.9f * summum)
            {
                nonaginta = (s32)k;
            }
        }
        a->tempus_apicis = (f32)(((f64)locus_apicis
            + 0.5) * duratio_bloci);
        si (decem >= 0 && nonaginta >= 0)
        {
            a->impetus = (f32)((f64)(nonaginta
                - decem) * duratio_bloci);
        }
        per (k = locus_apicis; k < blocorum; k++)
        {
            f64 lapsus = ((f64)k - (f64)AURIS_INVOLUCRUM_RET
                          - (f64)locus_apicis) * duratio_bloci;

            si (lapsus < 0.0)
            {
                lapsus = 0.0;
            }
            si (   a->lapsus_viginti < 0.0f
                && retentum[k] <= 0.1f * summum)
            {
                a->lapsus_viginti = (f32)lapsus;
            }
            si (retentum[k] <= 0.001f * summum)
            {
                a->lapsus_sexaginta = (f32)lapsus;
                frange;
            }
        }
        si (primum >= 0)
        {
            a->longitudo_sonans = (f32)((f64)(ultimum - primum + I)
                                        * duratio_bloci);
        }
    }

    /* vitia: tonsura, continuum, crepitus, silentia, sutura, NaN */
    si (a->tonsa + planities_exempla > ZEPHYRUM)
    {
        s32 prima = prima_tonsa;

        si (   prima < 0
            || (prima_planities >= 0 && prima_planities < prima))
        {
            prima = prima_planities;
        }
        _vitium_addere(a, AURIS_VITIUM_TONSURA,
                       (f32)prima / (f32)frequentia,
                       (f32)a->tonsa, a->tonsa + planities_exempla);
    }
    si (fabs((f64)a->continuum) > 0.01)
    {
        _vitium_addere(a, AURIS_VITIUM_CONTINUUM, 0.0f, a->continuum,
            I);
    }
    {
        i32 crepitus  = ZEPHYRUM;
        s32 primus    = -I;

        per (c = ZEPHYRUM; c < canales && quadra > III; c++)
        {
            f64 summa_d  = 0.0;
            i32 ab       = I;
            i32 ad       = I;   /* [ab, ad) indices d */

            per (t = I; t + I < quadra; t++)
            {
                f64 d0;
                f64 d1;
                f64 medium_d;
                i32 ab_novum = t > AURIS_CREPITUS_DIM
                               ? t - AURIS_CREPITUS_DIM : I;
                i32 ad_novum = t + AURIS_CREPITUS_DIM < quadra
                               ? t + AURIS_CREPITUS_DIM : quadra;

                dum (ad < ad_novum)
                {
                    summa_d += fabs((f64)x[ad * canales + c]
                                    - (f64)x[(ad - I) * canales + c]);
                    ad++;
                }
                dum (ab < ab_novum)
                {
                    summa_d -= fabs((f64)x[ab * canales + c]
                                    - (f64)x[(ab - I) * canales + c]);
                    ab++;
                }
                medium_d = summa_d / (f64)(ad - ab);
                d0 = (f64)x[t * canales + c] - (f64)x[(t - I) * canales
                    + c];
                d1 = (f64)x[(t + I) * canales + c] - (f64)x[t * canales
                    + c];
                /* saltus singularis et reditus; sed saltus non maior
                 * quam acies vicinae undae ipsius (duae quadratae
                 * quarum acies uno exemplo distant: exemplum a+b
                 * inter +-(a-b), summa recta - nota 01M7N3H17R)
                 * crepitus non est. Acies solum pro candidatis
                 * quaeruntur (rari). */
                si (   fabs(d0) > 8.0 * medium_d && fabs(d0) > 0.01
                    && fabs(d1) > 4.0 * medium_d && d0 * d1 < 0.0
                    && (fabs(d0) < fabs(d1) ? fabs(d0) : fabs(d1))
                       > 1.1 * _saltus_vicinus_maximus(x, canales, c,
                                                      t, quadra))
                {
                    crepitus++;
                    si (primus < 0 || (s32)t < primus)
                    {
                        primus = (s32)t;
                    }
                    t++;
                }
            }
        }
        si (crepitus > ZEPHYRUM)
        {
            _vitium_addere(a, AURIS_VITIUM_CREPITUS,
                           (f32)primus / (f32)frequentia, 0.0f,
                           crepitus);
        }
    }
    si (!a->silentium)
    {
        f32 praevium = (f32)primum_sonans / (f32)frequentia;
        f32 caudae = (f32)(quadra - I - (i32)ultimum_sonans)
                     / (f32)frequentia;

        si (praevium >= 0.05f)
        {
            _vitium_addere(a, AURIS_VITIUM_SILENTIUM_PRAEVIUM, 0.0f,
                           praevium, I);
        }
        si (caudae >= 0.05f)
        {
            _vitium_addere(a, AURIS_VITIUM_SILENTIUM_CAUDAE,
                           (f32)(ultimum_sonans + I) / (f32)frequentia,
                           caudae, I);
        }
    }
    si (optiones != NIHIL && optiones->circulus && quadra >= III)
    {
        f64 error    = 0.0;
        f64 secunda  = 0.0;

        per (c = ZEPHYRUM; c < canales; c++)
        {
            f64 praedictum = 2.0 * (f64)x[(quadra - I) * canales + c]
                             - (f64)x[(quadra - II) * canales + c];
            f64 e = fabs((f64)x[c] - praedictum);

            si (e > error)
            {
                error = e;
            }
            per (t = II; t < quadra; t++)
            {
                secunda += fabs((f64)x[t * canales + c]
                                - 2.0 * (f64)x[(t - I) * canales + c]
                                + (f64)x[(t - II) * canales + c]);
            }
        }
        secunda /= (f64)((quadra - II) * canales);

        a->sutura        = (f32)error;
        a->sutura_limes  = (f32)(10.0 * secunda > 1e-3 ? 10.0 * secunda
                                                       : 1e-3);
        si (error > 10.0 * secunda && error > 1e-3)
        {
            _vitium_addere(a, AURIS_VITIUM_SUTURA, a->duratio,
                (f32)error,
                           I);
        }
    }
    si (non_finita > ZEPHYRUM)
    {
        _vitium_addere(a, AURIS_VITIUM_NON_FINITA,
                       (f32)primum_non_finitum / (f32)frequentia,
                       (f32)non_finita, non_finita);
    }

    /* (6) sonoritas cum serie per passum */
    {
         f32* momentanea     = NIHIL;
         f32* brevis_series  = NIHIL;
         i32  passus_seriei  = passus;

        si (a->tabularum_numerus > ZEPHYRUM)
        {
            momentanea = (f32*)piscina_conari_allocare(piscina,
                             (memoriae_index)a->tabularum_numerus
                             * magnitudo(f32));
            brevis_series = (f32*)piscina_conari_allocare(piscina,
                                (memoriae_index)a->tabularum_numerus
                                * magnitudo(f32));
            si (momentanea == NIHIL || brevis_series == NIHIL)
            {
                redde NIHIL;
            }
        }
        si (a->tabularum_numerus == ZEPHYRUM)
        {
            passus_seriei = ZEPHYRUM;
        }
        si (!sonoritas_metiri(x, quadra, canales, frequentia,
                              passus_seriei,
                              momentanea, brevis_series, &a->sonoritas,
                              piscina))
        {
            redde NIHIL;
        }
        per (t = ZEPHYRUM; t < a->tabularum_numerus; t++)
        {
            a->tabulae[t].sonoritas_momentanea  = momentanea[t];
            a->tabulae[t].sonoritas_brevis      = brevis_series[t];
        }
    }
    redde a;
}
