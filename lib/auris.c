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

#define AURIS_LIMEN_SILENTII   0.001     /* -60 dBFS amplitudo */
#define AURIS_PLENA_SCALA      0.99997f  /* codex extremus (XVI) */
#define AURIS_INVOLUCRUM_RET   X         /* blocci I ms retentionis */
#define AURIS_CREPITUS_DIM     CCLVI     /* dimidia fenestra |d| */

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

/* initia ex fluxu: maximum locale supra 1.5 x medianam vicinam et
 * limen absolutum; tempus in exemplis: primum |m| >= dimidium maximi
 * in fenestra ante et intra tabulam */
interior vacuum
_initia_invenire (
     AurisAnalysis* a,
      constans f32* x,
               i32  longitudo)
{
    i32  n       = a->tabularum_numerus;
    i32  passus  = a->passus;
    i32  t;
    s32  ultima = -C;
    f32* fluxus = (f32*)a->initia;   /* spatium temporarium: nihil */

    (vacuum)fluxus;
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
        si (!maximum || f <= 1e-4f || f <= 1.5f * _mediana(v, m))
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
            f32 u = (f32)fabs((f64)_medium(x, (i32)q, a->canales));

            si (u > apex)
            {
                apex = u;
            }
        }
        primum = ab;
        per (q = ab; q < ad; q++)
        {
            si ((f32)fabs((f64)_medium(x, (i32)q, a->canales))
                >= 0.5f * apex)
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
    n_exempla      = quadra * canales;
    a->quadra      = quadra;
    a->canales     = canales;
    a->frequentia  = frequentia;
    a->duratio     = (f32)quadra / (f32)frequentia;
    a->stereo      = canales == II;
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
                     f64  ratio = log((f64)a->frequentia_suprema
                                      / (f64)a->frequentia_infima);

        per (k = ZEPHYRUM; k < AURIS_BANDAE; k++)
        {
            bandae_summa[k] = 0.0;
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
            || a->initia == NIHIL || consilium == NIHIL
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
                    f64  logarithmi         = 0.0;
                    f64  fluxus             = 0.0;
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

            /* fenestra centrata super medium */
            per (j = ZEPHYRUM; j < longitudo; j++)
            {
                s64 q = ab + (s64)j;
                f32 v = 0.0f;

                si (q >= 0 && q < (s64)quadra)
                {
                    v = _medium(x, (i32)q, canales);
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

                potentia    += p;
                momentum    += p * f;
                logarithmi  += log(p + 1e-20);
                si (d > 0.0)
                {
                    fluxus += d;
                }
                prior[j] = amplitudo[j];
            }
            b->fluxus = (f32)fluxus;
            si (potentia > 1e-14)
            {
                f64 cumulus  = 0.0;
                f64 media    = potentia / (f64)(receptacula - I);

                b->centrum = (f32)(momentum / potentia);
                b->planities = (f32)(exp(logarithmi
                                         / (f64)(receptacula - I))
                                     / media);
                per (j = I; j < receptacula; j++)
                {
                    cumulus += (f64)amplitudo[j] * (f64)amplitudo[j];
                    si (cumulus >= 0.85 * potentia)
                    {
                        b->declinatio = (f32)((f64)j * (f64)frequentia
                                              / (f64)longitudo);
                        frange;
                    }
                }
                pondus_summa      += potentia;
                centrum_summa     += potentia * (f64)b->centrum;
                declinatio_summa  += potentia * (f64)b->declinatio;
                si (b->rms_dbfs > AURIS_SILENTIUM_DBFS)
                {
                    planities_summa += (f64)b->planities;
                    planities_numerus++;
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
    }

    /* (4) initia */
    _initia_invenire(a, x, longitudo);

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
                si (   fabs(d0) > 8.0 * medium_d && fabs(d0) > 0.01
                    && fabs(d1) > 4.0 * medium_d && d0 * d1 < 0.0)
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
