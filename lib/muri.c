/* muri.c - murus ut cellulae et ruina eius: vide muri.h */
#include "muri.h"
#include "muri_arcus.h"
#include "muri_pes.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

/* rivi fortuitorum (muri.js S) */
#define RIVUS_ROBORIS   XXI
#define RIVUS_AQUAE     XXII
#define RIVUS_RAPINAE   XXIII
#define RIVUS_RUINAE    XXIV
#define RIVUS_DENTIUM   XXVI
#define RIVI_CLAVIS     LXXVII

interior i32
_rivus (
    constans Murus* m,
               i32  rivus)
{
    redde fixus_dispersio(m->semen, rivus, RIVI_CLAVIS);
}

/* fortuitum [0, FIXUS_UNUM) */
interior s32
_fors (
    i32 x,
    i32 y,
    i32 s)
{
    redde (s32)(fixus_dispersio(x, y, s) >> XVI);
}

/* locus vicinus: in anulo circumit, alibi extra fines -I */
interior s32
_ad (
    constans Murus* m,
               s32  k)
{
    si (m->clausus)
    {
        redde (k + m->loci) % m->loci;
    }
    redde (k < ZEPHYRUM || k >= m->loci) ? -I : k;
}

s32
muri_cellula (
    constans Murus* m,
               s32  ordo,
               s32  locus,
               s32  stratum)
{
    redde (ordo * m->loci + locus) * MURI_STRATA + stratum;
}

s32
muri_cuneus (
    constans Murus* m,
               s32  cuneus,
               s32  stratum)
{
    redde (m->ordines * m->loci + cuneus) * MURI_STRATA + stratum;
}

s32
muri_cellulae (
    constans Murus* m)
{
    redde (m->ordines * m->loci + m->cunei_numerus) * MURI_STRATA;
}

/* cellula e_x fulcris: index strati 0, aut negativus */
interior b32
_fulcrum_vivit (
    constans Murus* m,
               s32  cellula,
               s32  d)
{
    i8 s;

    si (cellula < ZEPHYRUM)
    {
        redde FALSUM;
    }
    s = m->status[cellula + d];
    redde s == MURI_STANS || s == MURI_SEPULTA;
}

/* duo fulcra cellulae: indices strati 0, aut -I. Sine arcubus loci
 * ordinis inferioris */
interior vacuum
_fulcra (
    constans Murus* m,
               s32  h,
               s32  k,
               s32* duo)
{
    s32 q;

    per (q = ZEPHYRUM; q < II; q++)
    {
        si (m->fulcra)
        {
            duo[q] = m->fulcra[(h * m->loci + k) * II + q];
        }
        alioquin
        {
            s32 sub = m->locus[h & I][k].sub[q];

            duo[q] = (h < I || sub < ZEPHYRUM) ? -I
                : muri_cellula(m, h - I, sub, ZEPHYRUM);
        }
    }
    si (duo[ZEPHYRUM] == -II)
    {
        duo[ZEPHYRUM] = duo[I];
    }
    si (duo[I] == -II)
    {
        duo[I] = duo[ZEPHYRUM];
    }
}

/* cellula sustinet: stat aut sepulta est */
interior b32
_vivit (
    constans Murus* m,
               s32  h,
               s32  k,
               s32  d)
{
    i8 s;

    si (h < ZEPHYRUM || h >= m->ordines || k < ZEPHYRUM)
    {
        redde FALSUM;
    }
    s = m->status[muri_cellula(m, h, k, d)];
    redde s == MURI_STANS || s == MURI_SEPULTA;
}

interior Murus*
_creare (
    Piscina* piscina,
        s32  loci,
        s32  ordines,
        s32  cunei)
{
             Murus* m;
    memoriae_index  cellulae;
    memoriae_index  l;

    si (!piscina || loci <= ZEPHYRUM || ordines <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    l         = (memoriae_index)loci;
    cellulae  = (l * (memoriae_index)ordines + (memoriae_index)cunei)
        * MURI_STRATA;
    m         = (Murus*)piscina_conari_allocare(piscina, magnitudo(*m));
    si (!m)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->loci           = loci;
    m->ordines        = ordines;
    m->cunei_numerus  = cunei;
    m->ordo_altitudo  = 1.0;
    m->aetas          = -I;
    m->locus[ZEPHYRUM]  = (MuriLocus*)piscina_conari_allocare(piscina,
        l * magnitudo(MuriLocus));
    m->locus[I]         = (MuriLocus*)piscina_conari_allocare(piscina,
        l * magnitudo(MuriLocus));
    m->genera  = (i8*)piscina_conari_allocare(piscina, cellulae);
    m->status  = (i8*)piscina_conari_allocare(piscina, cellulae);
    m->gradus  = (i8*)piscina_conari_allocare(piscina, cellulae);
    m->latus   = (i8*)piscina_conari_allocare(piscina, cellulae);
    m->robur     = (s32*)piscina_conari_allocare(piscina,
        cellulae * magnitudo(s32));
    m->damnum    = (s32*)piscina_conari_allocare(piscina,
        cellulae * magnitudo(s32));
    m->umor      = (s32*)piscina_conari_allocare(piscina,
        l * magnitudo(s32));
    m->raptores  = (s32*)piscina_conari_allocare(piscina,
        l * magnitudo(s32));
    si (   !m->locus[ZEPHYRUM] || !m->locus[I] || !m->genera
        || !m->status || !m->gradus || !m->robur || !m->damnum
        || !m->umor || !m->raptores || !m->latus)
    {
        redde NIHIL;
    }
    memset(m->locus[ZEPHYRUM], ZEPHYRUM, l * magnitudo(MuriLocus));
    memset(m->locus[I], ZEPHYRUM, l * magnitudo(MuriLocus));
    memset(m->genera, ZEPHYRUM, cellulae);
    memset(m->status, ZEPHYRUM, cellulae);
    memset(m->gradus, ZEPHYRUM, cellulae);
    memset(m->latus, ZEPHYRUM, cellulae);
    memset(m->robur, ZEPHYRUM, cellulae * magnitudo(s32));
    memset(m->damnum, ZEPHYRUM, cellulae * magnitudo(s32));
    memset(m->umor, ZEPHYRUM, l * magnitudo(s32));
    memset(m->raptores, ZEPHYRUM, l * magnitudo(s32));
    redde m;
}

Murus*
muri_creare (
    Piscina* piscina,
        s32  loci,
        s32  ordines)
{
    redde _creare(piscina, loci, ordines, ZEPHYRUM);
}

/* linea lenta fortuita secundum murum, 0 .. FIXUS_UNUM; in anulo
 * sibi occurrit */
interior vacuum
_lineam_lentam (
    constans Murus* m,
               s32  passus,
               i32  s,
               s32* exitus)
{
    s32 n = m->loci;
    s32 p = (II * n + passus) / (II * passus);
    s32 k;

    si (p < II)
    {
        p = II;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 positio = (s32)(((s64)k * (s64)p * (s64)FIXUS_UNUM)
            / (s64)n);
        s32 nodus  = positio >> XVI;
        s32 t      = positio & 65535;
        s32 u;
        s32 v;

        t = fixus_duc(fixus_duc(t, t), III * FIXUS_UNUM - II * t);
        u = _fors((i32)(nodus % p), ZEPHYRUM, s);
        v = _fors((i32)((nodus + I) % p), ZEPHYRUM, s);
        exitus[k] = u + fixus_duc(v - u, t);
    }
}

b32
muri_incipere (
    Murus* m)
{
    si (!m)
    {
        redde FALSUM;
    }
    _lineam_lentam(m, VI, _rivus(m, RIVUS_AQUAE), m->umor);
    _lineam_lentam(m, VIII, _rivus(m, RIVUS_RAPINAE), m->raptores);
    memset(m->damnum, ZEPHYRUM, (memoriae_index)muri_cellulae(m)
        * magnitudo(s32));
    m->aetas = ZEPHYRUM;
    redde VERUM;
}

/* limen superum: trabs utroque fine cursus sui fulta */
interior b32
_limen_superum_fultum (
    constans Murus* m,
               s32  h,
               s32  k,
               s32  d)
{
    s32 passus;

    per (passus = -I; passus <= I; passus += II)
    {
        s32 q = k;

        per (;;)
        {
            s32 duo[II];

            si (!_vivit(m, h, q, d))
            {
                redde FALSUM;
            }
            _fulcra(m, h, q, duo);
            si (   _fulcrum_vivit(m, duo[ZEPHYRUM], d)
                || _fulcrum_vivit(m, duo[I], d))
            {
                frange;
            }
            q = _ad(m, q + passus);
            si (q == k)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* anulus unus strati d: totus stat si nihil deest; aliter soli cunei
 * imi, qui super pedem suum continui et intra XXX gradus sunt */
interior i32
_arcum_sustinere (
                        Murus* m,
    constans MuriArcusPositus* a,
                          s32  d)
{
    i32 lapsae = ZEPHYRUM;
    s32 series[II];
    s32 q;
    s32 i;

    per (q = ZEPHYRUM; q < II; q++)
    {
        series[q] = ZEPHYRUM;
        si (!a->fultus[q] && !_fulcrum_vivit(m, a->pes[q], d))
        {
            perge;
        }
        dum (   series[q] < a->cunei
             && m->status[muri_cuneus(m, a->primus
                    + (q ? a->cunei - I - series[q] : series[q]), d)]
                 == MURI_STANS)
        {
            series[q]++;
        }
    }
    si (series[ZEPHYRUM] == a->cunei && series[I] == a->cunei)
    {
        redde ZEPHYRUM;
    }
    per (i = ZEPHYRUM; i < a->cunei; i++)
    {
        s32 c = muri_cuneus(m, a->primus + i, d);
        s32 j = a->cunei - I - i;

        si (   m->status[c] == MURI_STANS
            && !(i < series[ZEPHYRUM] && (i + I) * VI <= a->cunei)
            && !(j < series[I] && (j + I) * VI <= a->cunei))
        {
            m->status[c] = MURI_LAPSA;
            lapsae++;
        }
    }
    redde lapsae;
}

i32
muri_sustinere (
    Murus* m)
{
    i32 lapsae   = ZEPHYRUM;
    b32 mutatum  = VERUM;
    s32 h;
    s32 k;
    s32 d;

    si (!m)
    {
        redde ZEPHYRUM;
    }
    dum (mutatum)
    {
        mutatum = FALSUM;
        memset(m->gradus, ZEPHYRUM, (memoriae_index)muri_cellulae(m));
        per (k = ZEPHYRUM; k < m->arcus_numerus; k++)
        {
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                i32 n = _arcum_sustinere(m, &m->arcus[k], d);

                lapsae   += n;
                mutatum  = mutatum || n > ZEPHYRUM;
            }
        }
        per (h = I; h < m->ordines; h++)
        {
            per (k = ZEPHYRUM; k < m->loci; k++)
            {
                s32 duo[II];

                _fulcra(m, h, k, duo);
                per (d = ZEPHYRUM; d < MURI_STRATA; d++)
                {
                    s32 c = muri_cellula(m, h, k, d);
                    b32 a;
                    b32 b;
                    b32 bene;

                    si (m->status[c] != MURI_STANS)
                    {
                        perge;
                    }
                    a     = _fulcrum_vivit(m, duo[ZEPHYRUM], d);
                    b     = _fulcrum_vivit(m, duo[I], d);
                    bene  = a || b;
                    /* dimidius lectus: non plus tribus ordinibus
                     * continuis prominet */
                    si (bene && !(a && b))
                    {
                        m->gradus[c] = (i8)(m->gradus[(a ? duo[ZEPHYRUM]
                            : duo[I]) + d] + I);
                        si (m->gradus[c] > III)
                        {
                            bene = FALSUM;
                        }
                    }
                    si (   m->sectiones
                        && m->sectiones[h * m->loci + k].trabs)
                    {
                        bene = a && b;
                    }
                    alioquin si (   !bene
                                 && m->genera[c] == MURI_LIMEN_SUPERUM)
                    {
                        bene = _limen_superum_fultum(m, h, k, d);
                    }
                    /* facies in nucleo suo pendet */
                    si (!bene && d != I && _vivit(m, h, k, I))
                    {
                        s32 hiatus = ZEPHYRUM;

                        dum (   h - I - hiatus >= ZEPHYRUM
                             && !_vivit(m, h - I - hiatus, k, d))
                        {
                            hiatus++;
                        }
                        bene = hiatus <= II;
                    }
                    si (!bene)
                    {
                        m->status[c]  = MURI_LAPSA;
                        mutatum       = VERUM;
                        lapsae++;
                    }
                }
            }
        }
    }
    redde lapsae;
}

/* cuneus totus cadit ubi murus iam infirmissimus est */
interior vacuum
_ruina (
    Murus* m,
      s32  n)
{
    i32 s        = _rivus(m, RIVUS_RUINAE);
    i32 dentes   = _rivus(m, RIVUS_DENTIUM);
    s32 optimum  = -I;
    s32 medius   = ZEPHYRUM;
    s32 dimidium;
    s32 pes;
    b32 foras;
    s32 k;
    s32 h;
    s32 d;
    s32 o;

    per (k = m->clausus ? ZEPHYRUM : I;
         k < (m->clausus ? m->loci : m->loci - I); k++)
    {
        s32 infirmitas  = 300;
        s32 nucleus     = ZEPHYRUM;

        per (o = -II; o <= II; o++)
        {
                           s32  q = _ad(m, k + o);
            constans MuriLocus* l;

            si (q < ZEPHYRUM)
            {
                perge;
            }
            l = &m->locus[ZEPHYRUM][q];
            per (h = l->humus; h < l->summum; h++)
            {
                per (d = ZEPHYRUM; d < MURI_STRATA; d++)
                {
                    i8 x = m->status[muri_cellula(m, h, q, d)];

                    si (x == MURI_ABLATA)
                    {
                        infirmitas += h - l->humus <= III ? 300 : 200;
                    }
                    alioquin si (x == MURI_LAPSA)
                    {
                        infirmitas += 40;
                    }
                    alioquin si (   x == MURI_NULLA
                                 && h < l->summum - m->pinnae)
                    {
                        infirmitas += 45;
                    }
                    si (   d == I && o == ZEPHYRUM && x == MURI_STANS
                        && h - l->humus > IV)
                    {
                        nucleus++;
                    }
                }
            }
        }
        si (nucleus < II)
        {
            infirmitas /= VIII;         /* hic iam iacet */
        }
        si (m->locus[ZEPHYRUM][k].turris)
        {
            infirmitas = infirmitas * VI / X;   /* rotundi diutius
                                                 * tenent */
        }
        infirmitas = fixus_duc(infirmitas,
            26214 + _fors((i32)k, (i32)n, s));
        si (infirmitas > optimum)
        {
            optimum  = infirmitas;
            medius   = k;
        }
    }
    dimidium  = FIXUS_UNUM
        + fixus_duc(III * FIXUS_UNUM, _fors((i32)n, I, s));
    pes    = I + (s32)(fixus_dispersio((i32)n, II, s) % IV);
    foras  = _fors((i32)n, III, s) < 45000;
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            s32 distantia  = k > medius ? k - medius : medius - k;
            s32 supra      = h - m->locus[h & I][k].humus;
            s32 ambitus;

            si (m->clausus && m->loci - distantia < distantia)
            {
                distantia = m->loci - distantia;
            }
            si (supra < pes)
            {
                perge;
            }
            ambitus = dimidium
                + fixus_duc(27525, (supra - pes) * FIXUS_UNUM)
                + _fors((i32)h, (i32)k, dentes + (i32)n)
                - FIXUS_DIMIDIUM;
            si (   distantia * FIXUS_UNUM
                   + ((h & I) ? FIXUS_DIMIDIUM : ZEPHYRUM)
                > ambitus)
            {
                perge;
            }
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                s32 c = muri_cellula(m, h, k, d);

                si (   m->status[c] == MURI_STANS
                    && supra >= pes
                        + (d == (foras ? II : ZEPHYRUM) ? I : ZEPHYRUM))
                {
                    m->status[c] = MURI_LAPSA;
                    m->latus[c]   = (i8)(foras ? MURI_LATUS_FORAS
                        : MURI_LATUS_INTRO);
                }
            }
        }
    }
    per (k = ZEPHYRUM; k < m->cunei_numerus; k++)
    {
        constans MuriCuneus* u          = &m->cunei[k];
                        s32  distantia  = u->locus > medius
                            ? u->locus - medius : medius - u->locus;
                        s32 supra = u->ordo
                            - m->locus[u->ordo & I][u->locus].humus;

        si (m->clausus && m->loci - distantia < distantia)
        {
            distantia = m->loci - distantia;
        }
        si (   supra <= pes
            || distantia * FIXUS_UNUM > dimidium
                + fixus_duc(27525, (supra - pes) * FIXUS_UNUM))
        {
            perge;
        }
        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            s32 c = muri_cuneus(m, k, d);

            si (m->status[c] == MURI_STANS)
            {
                m->status[c]  = MURI_LAPSA;
                m->latus[c]   = (i8)(foras ? MURI_LATUS_FORAS
                    : MURI_LATUS_INTRO);
            }
        }
    }
}

b32
muri_aetatem_agere (
    Murus* m)
{
    s32 cellulae;
    s32 t;
    s32 h;
    s32 k;
    s32 d;
    s32 n;
    s32 c;

    si (!m || m->aetas < ZEPHYRUM || m->aetas >= MURI_AETATES)
    {
        redde FALSUM;
    }
    t         = m->aetas + I;
    cellulae  = muri_cellulae(m);

    /* 1. TEMPESTAS */
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriLocus* l  = &m->locus[h & I][k];
                           s32  a   = (h & I) ? k : _ad(m,
                               k - I);
                           s32 b   = (h & I) ? _ad(m, k
                               + I) : k;
                           s32 celeritas;

            si (h < l->humus || h >= l->summum)
            {
                perge;
            }
            celeritas = (s32)(((s64)m->aqua * VI
                * ((s64)FIXUS_UNUM + (s64)m->umor[k] * V))
                / IV / (s64)FIXUS_UNUM);
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                s32 apertum = ZEPHYRUM;

                c = muri_cellula(m, h, k, d);
                si (m->status[c] != MURI_STANS)
                {
                    perge;
                }
                si (!_vivit(m, h + I, a, d))
                {
                    apertum += IV;
                }
                si (!_vivit(m, h + I, b, d))
                {
                    apertum += IV;
                }
                si (   d == I
                    && (   !_vivit(m, h, k, ZEPHYRUM)
                        || !_vivit(m, h, k, II)))
                {
                    apertum += I;
                }
                m->damnum[c] += (celeritas * apertum) >> III;
            }
        }
    }

    /* 2. RAPINA: facies sex ordinum imorum */
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            constans MuriLocus* l      = &m->locus[h & I][k];
                           s32  supra  = h - l->humus;
                           s32  r      = m->raptores[k]
                               - 17000;

            si (supra < ZEPHYRUM || supra > V)
            {
                perge;
            }
            si (r < ZEPHYRUM)
            {
                r = ZEPHYRUM;
            }
            si (m->porta)
            {
                /* plaustra a porta veniunt */
                r = fixus_duc(r, l->prope_portam ? 104857 : 45875);
            }
            per (d = ZEPHYRUM; d < MURI_STRATA; d += II)
            {
                s32 x;

                c = muri_cellula(m, h, k, d);
                si (m->status[c] != MURI_STANS)
                {
                    perge;
                }
                x = (s32)(((s64)m->rapina * XIII * (s64)r)
                    / (s64)FIXUS_UNUM);
                si (m->genera[c] == MURI_ANGULUS)
                {
                    x = x * XVI / X;
                }
                si (m->genera[c] == MURI_FASCIA && m->lateres)
                {
                    x = x * VI / X;
                }
                si (supra == ZEPHYRUM || supra > III)
                {
                    x = x * VI / X;
                }
                m->damnum[c] += x;
                si (x > ZEPHYRUM && m->damnum[c] >= m->robur[c])
                {
                    m->status[c] = MURI_ABLATA;
                }
            }
        }
    }
    /* cunei: iuncturis subtus patentibus aqua lente laedit, plus ubi
     * supra eos nihil iam iacet; raptores pedes humiles petunt */
    per (n = ZEPHYRUM; n < m->cunei_numerus; n++)
    {
        constans MuriCuneus* u      = &m->cunei[n];
                        s32  supra  = u->ordo
                            - m->locus[u->ordo & I][u->locus].humus;
                        s32 celeritas = (s32)(((s64)m->aqua * VI
                            * ((s64)FIXUS_UNUM
                                + (s64)m->umor[u->locus] * V))
                            / IV / (s64)FIXUS_UNUM);
                        s32 r = m->raptores[u->locus] - 17000;

        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            c = muri_cuneus(m, n, d);
            si (m->status[c] != MURI_STANS)
            {
                perge;
            }
            m->damnum[c] += (celeritas
                * (_vivit(m, u->ordo + II, u->locus, d) ? I : VI))
                >> III;
            si (d != I && supra <= V && r > ZEPHYRUM)
            {
                m->damnum[c] += (s32)(((s64)m->rapina * XIII * (s64)r)
                    / (s64)FIXUS_UNUM);
                si (m->damnum[c] >= m->robur[c])
                {
                    m->status[c] = MURI_ABLATA;
                }
            }
        }
    }
    per (c = ZEPHYRUM; c < cellulae; c++)
    {
        si (   m->status[c] == MURI_STANS
            && m->damnum[c] >= m->robur[c])
        {
            m->status[c] = MURI_LAPSA;
        }
    }

    /* 3. RUINAE: quae aetates cuneum vident */
    per (n = ZEPHYRUM; n < m->ruinae; n++)
    {
        s32 spatium = XI * FIXUS_UNUM / m->ruinae;

        si (III + ((n * spatium + fixus_duc(spatium,
                _fors((i32)n, IX, _rivus(m, RIVUS_RUINAE)))) >> XVI)
            == t)
        {
            _ruina(m, n);
        }
    }

    /* 4. SUSTENTATIO */
    (vacuum)muri_sustinere(m);
    m->aetas = t;
    redde VERUM;
}

vacuum
muri_numerare (
    constans Murus* m,
         MuriSumma* summa)
{
    s32 cellulae;
    s32 c;

    si (!m || !summa)
    {
        redde;
    }
    memset(summa, ZEPHYRUM, magnitudo(*summa));
    cellulae = muri_cellulae(m);
    per (c = ZEPHYRUM; c < cellulae; c++)
    {
        si (m->status[c] == MURI_STANS)
        {
            summa->stantes++;
        }
        alioquin si (m->status[c] == MURI_LAPSA)
        {
            summa->lapsae++;
        }
        alioquin si (m->status[c] == MURI_ABLATA)
        {
            summa->ablatae++;
        }
    }
}

i32
muri_digestum (
    constans Murus* m)
{
    i32 h = 0x811C9DC5u;
    s32 cellulae;
    s32 c;

    si (!m)
    {
        redde ZEPHYRUM;
    }
    cellulae = muri_cellulae(m);
    per (c = ZEPHYRUM; c < cellulae; c++)
    {
        h ^= (i32)m->status[c];
        h *= 0x01000193u;
    }
    redde h;
}


/* ==================================================
 * STRUCTIO: consilium -> via -> cellulae
 * (muri.js makePath, onPath, raise)
 * ================================================== */

#define PI_NUMERUS    3.141592653589793
#define PROMINENTIA   1.6       /* quantum turris ante murum stat */

/* ut Math.round: dimidium sursum */
interior f64
_rotundare (
    f64 v)
{
    redde floor(v + 0.5);
}

interior f64
_hypotenusa (
    f64 x,
    f64 z)
{
    redde sqrt(x * x + z * z);
}

MuriLapis
muri_lapis_granitum (
    vacuum)
{
    MuriLapis l;

    l.cellula  = 2.2;
    l.facies   = 2200;
    l.nucleus  = 1000;
    l.angulus  = 2900;
    l.fascia   = 3300;
    l.limen    = 3000;
    redde l;
}

MuriLapis
muri_lapis_arenarius (
    vacuum)
{
    MuriLapis l;

    l.cellula  = 1.8;
    l.facies   = 1450;
    l.nucleus  = 900;
    l.angulus  = 1900;
    l.fascia   = 3300;
    l.limen    = 3000;
    redde l;
}

MuriLapis
muri_lapis_calcarius (
    vacuum)
{
    MuriLapis l;

    l.cellula  = 2.0;
    l.facies   = 1800;
    l.nucleus  = 1050;
    l.angulus  = 2500;
    l.fascia   = 3300;
    l.limen    = 3000;
    redde l;
}

MuriPraecepta
muri_praecepta_ordinaria (
    vacuum)
{
    hic_manens constans MuriForamen SOLA[VI] = {
        { 0.25, V, VIII, 0.9, 0.0 }, { 0.5, IV, VI, 0.5, 0.0 },
        { 0.75, VII, IX, 0.5, 0.0 }, { 0.02, X, XII, 0.5, 0.0 },
        { 0.55, XII, XIV, 0.5, 0.0 }, { 0.8, XIV, XVI, 0.5, 0.0 }
    };
    hic_manens constans MuriForamen ANGULARIS = {
        0.5, V, VII, 0.5, 0.0
    };
    MuriPraecepta p;
              s32 i;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.lapis           = muri_lapis_granitum();
    p.ordines         = XII;
    p.crassitudo      = 5.0;
    p.turris          = 6.0;
    p.pinnae          = II;
    p.pinnae_passus   = III;
    p.turris_ordines  = III;
    p.fasciae         = VERUM;
    p.fasciae_passus  = V;
    p.lateres         = VERUM;
    p.aqua            = XLV;
    p.rapina          = XXX;
    p.ruinae          = IV;
    p.porta_latitudo  = 2.9;
    p.porta_limen     = 2.3;
    p.porta_ordines   = VI;
    /* ostium turris solae supra manum hominis, quinque fenestrae;
     * turris in angulo unam in fronte habet */
    p.sola_foramina_numerus = VI;
    per (i = ZEPHYRUM; i < VI; i++)
    {
        p.sola_foramina[i] = SOLA[i];
    }
    p.turris_foramina_numerus    = I;
    p.turris_foramina[ZEPHYRUM]  = ANGULARIS;
    redde p;
}

interior MuriSegmentum*
_segmentum_novum (
    MuriVia* via)
{
    MuriSegmentum* g;

    si (via->numerus >= MURI_SEGMENTA_MAXIMA)
    {
        redde NIHIL;
    }
    g = &via->segmenta[via->numerus++];
    memset(g, ZEPHYRUM, magnitudo(*g));
    redde g;
}

/* segmentum rectum addere; brevissimum omittitur */
interior b32
_rectam_addere (
    MuriVia* via,
        f64  p_x,
        f64  p_z,
        f64  d_x,
        f64  d_z,
        f64  longitudo,
        f64  crassitudo,
        b32  turris,
        s32  grex)
{
    MuriSegmentum* g;

    si (longitudo <= 0.05)
    {
        redde VERUM;
    }
    g = _segmentum_novum(via);
    si (!g)
    {
        redde FALSUM;
    }
    g->p_x         = p_x;
    g->p_z         = p_z;
    g->d_x         = d_x;
    g->d_z         = d_z;
    g->longitudo   = longitudo;
    g->crassitudo  = crassitudo;
    g->turris      = turris;
    g->grex        = grex;
    g->cursus      = -I;
    redde VERUM;
}

interior b32
_foramina_addere (
           MuriSegmentum* g,
    constans MuriForamen* foramina,
                     s32  numerus)
{
    s32 i;

    si (numerus < ZEPHYRUM || numerus > MURI_FORAMINA_MAXIMA)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        g->foramina[i]    = foramina[i];
        g->foramina[i].s  = g->longitudo * foramina[i].s;
    }
    g->foramina_numerus = numerus;
    redde VERUM;
}

/* fenestrae cursus in segmentum eius, quod @s0 ab angulo incipit */
interior b32
_fenestras_addere (
             MuriSegmentum* g,
    constans MuriConsilium* consilium,
                       s32  cursus,
                       f64  s0)
{
    s32 i;

    per (i = ZEPHYRUM; i < consilium->fenestrae_numerus; i++)
    {
        constans MuriFenestra* f = &consilium->fenestrae[i];
                  MuriForamen* o;

        si (f->cursus != cursus)
        {
            perge;
        }
        si (   g->foramina_numerus >= MURI_FORAMINA_MAXIMA
            || f->s - f->latitudo < s0
            || f->s + f->latitudo > s0 + g->longitudo)
        {
            redde FALSUM;
        }
        o            = &g->foramina[g->foramina_numerus++];
        o->s         = f->s - s0;
        o->imum      = f->imum;
        o->summum    = f->summum;
        o->loci      = 0.0;
        o->latitudo  = f->latitudo;
    }
    redde VERUM;
}

/* axes anguli: directiones cursuum, bisectrix foras, tangens */
nomen structura {
    f64 a_x;     /* directio cursus advenientis */
    f64 a_z;
    f64 e_x;     /* directio cursus exeuntis */
    f64 e_z;
    f64 b_x;     /* foras */
    f64 b_z;
    f64 q_x;     /* secundum murum */
    f64 q_z;
} Axes;

interior vacuum
_axes (
    constans f64* directiones,
             s32  cursus,
             s32  i,
            Axes* a)
{
    s32 prior  = (i - I + cursus) % cursus;
    s32 hic    = i % cursus;
    f64 x;
    f64 z;
    f64 l;

    a->a_x = directiones[II * prior];
    a->a_z = directiones[II * prior + I];
    a->e_x = directiones[II * hic];
    a->e_z = directiones[II * hic + I];
    /* foras(d) = (d.z, -d.x) */
    x = a->a_z + a->e_z;
    z = -a->a_x - a->e_x;
    l = _hypotenusa(x, z);
    si (l == 0.0)
    {
        l = 1.0;
    }
    a->b_x = x / l;
    a->b_z = z / l;
    a->q_x = -a->b_z;
    a->q_z = a->b_x;
}

b32
muri_viam_ducere (
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta,
                   MuriVia* via)
{
                    f64  directiones[II * MURI_VERTICES_MAXIMI];
    constans MuriVertex* v;
                    s32  n;
                    s32  cursus;
                    s32  grex = ZEPHYRUM;
                    s32  i;
                    f64  tenuis;
                    f64  s;

    si (!consilium || !praecepta || !via)
    {
        redde FALSUM;
    }
    memset(via, ZEPHYRUM, magnitudo(*via));
    si (consilium->rotundum)
    {
        /* turris sola: semel circum */
        MuriSegmentum* g          = _segmentum_novum(via);
                  f64  radius     = consilium->turris.radius;
                  f64  longitudo  = II * PI_NUMERUS * radius;

        si (!g || radius <= 0.0)
        {
            redde FALSUM;
        }
        g->arcus       = VERUM;
        g->cursus      = -I;
        g->c_x         = consilium->turris.x;
        g->c_z         = consilium->turris.z;
        g->b_x         = cos(praecepta->facilis);
        g->b_z         = sin(praecepta->facilis);
        g->q_x         = -g->b_z;
        g->q_z         = g->b_x;
        g->radius      = radius;
        g->longitudo   = longitudo;
        g->crassitudo  = praecepta->crassitudo;
        g->turris      = VERUM;
        g->s1          = longitudo;
        via->summa     = longitudo;
        via->greges    = I;
        redde _foramina_addere(g, praecepta->sola_foramina,
            praecepta->sola_foramina_numerus);
    }

    v = consilium->vertices;
    n = consilium->vertices_numerus;
    si (n < II || n > MURI_VERTICES_MAXIMI)
    {
        redde FALSUM;
    }
    cursus = consilium->clausus ? n : n - I;
    si (   consilium->fenestrae_numerus < ZEPHYRUM
        || consilium->fenestrae_numerus > MURI_FENESTRAE_MAXIMAE)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < consilium->fenestrae_numerus; i++)
    {
        si (   consilium->fenestrae[i].cursus < ZEPHYRUM
            || consilium->fenestrae[i].cursus >= cursus)
        {
            redde FALSUM;
        }
    }
    per (i = ZEPHYRUM; i < cursus; i++)
    {
        f64 x = v[(i + I) % n].x - v[i].x;
        f64 z = v[(i + I) % n].z - v[i].z;
        f64 l = _hypotenusa(x, z);

        si (l == 0.0)
        {
            l = 1.0;
        }
        directiones[II * i]      = x / l;
        directiones[II * i + I]  = z / l;
    }
    tenuis = praecepta->crassitudo * 0.55;
    si (praecepta->turris * 0.5 < tenuis)
    {
        tenuis = praecepta->turris * 0.5;
    }
    per (i = ZEPHYRUM; i < cursus; i++)
    {
        constans MuriVertex* a    = &v[i];
        constans MuriVertex* b    = &v[(i + I) % n];
                        f64  d_x  = directiones[II * i];
                        f64  d_z  = directiones[II * i + I];
                        f64  longitudo = _hypotenusa(b->x - a->x,
                            b->z - a->z);
                        f64 s0 = 0.0;
                        f64 s1 = 0.0;
                       Axes f;

        si (a->radius != 0.0)
        {
            _axes(directiones, cursus, i, &f);
            s0 = (a->radius - tenuis) / (d_x * f.q_x + d_z * f.q_z);
        }
        si (b->radius != 0.0)
        {
            _axes(directiones, cursus, (i + I) % n, &f);
            s1 = (b->radius - tenuis) / (d_x * f.q_x + d_z * f.q_z);
        }
        si (!_rectam_addere(via, a->x + d_x * s0, a->z + d_z * s0, d_x,
                d_z, longitudo - s0 - s1, praecepta->crassitudo,
                FALSUM, grex))
        {
            redde FALSUM;
        }
        si (longitudo - s0 - s1 > 0.05)
        {
            via->segmenta[via->numerus - I].cursus  = i;
            via->segmenta[via->numerus - I].origo   = s0;
        }
        si (   longitudo - s0 - s1 > 0.05
            && !_fenestras_addere(&via->segmenta[via->numerus - I],
                consilium, i, s0))
        {
            redde FALSUM;
        }
        grex++;
        si (b->radius != 0.0)
        {
            MuriSegmentum* g;
                      f64  radius = b->radius;
                      f64  k;
                      f64  a_x;      /* ubi cursus adveniens turrim
                                     * tangit */
                      f64 a_z;
                      f64 e_x;      /* ubi cursus exiens */
                      f64 e_z;
                      f64 u_x;      /* fines arcus */
                      f64 u_z;
                      f64 w_x;
                      f64 w_z;

            _axes(directiones, cursus, (i + I) % n, &f);
            k    = -radius / (f.a_x * f.q_x + f.a_z * f.q_z);
            a_x  = b->x + f.a_x * k;
            a_z  = b->z + f.a_z * k;
            k    = radius / (f.e_x * f.q_x + f.e_z * f.q_z);
            e_x  = b->x + f.e_x * k;
            e_z  = b->z + f.e_z * k;
            u_x  = b->x - f.q_x * radius + f.b_x * PROMINENTIA;
            u_z  = b->z - f.q_z * radius + f.b_z * PROMINENTIA;
            w_x  = b->x + f.q_x * radius + f.b_x * PROMINENTIA;
            w_z  = b->z + f.q_z * radius + f.b_z * PROMINENTIA;
            si (!_rectam_addere(via, a_x, a_z, f.b_x, f.b_z,
                    (u_x - a_x) * f.b_x + (u_z - a_z) * f.b_z, tenuis,
                    VERUM, grex))
            {
                redde FALSUM;
            }
            g = _segmentum_novum(via);
            si (!g)
            {
                redde FALSUM;
            }
            g->arcus       = VERUM;
            g->cursus      = -I;
            g->c_x         = b->x + f.b_x * PROMINENTIA;
            g->c_z         = b->z + f.b_z * PROMINENTIA;
            g->q_x         = f.q_x;
            g->q_z         = f.q_z;
            g->b_x         = f.b_x;
            g->b_z         = f.b_z;
            g->radius      = radius;
            g->longitudo   = PI_NUMERUS * radius;
            g->crassitudo  = tenuis;
            g->turris      = VERUM;
            g->grex        = grex;
            si (   !_foramina_addere(g, praecepta->turris_foramina,
                    praecepta->turris_foramina_numerus)
                || !_rectam_addere(via, w_x, w_z, -f.b_x, -f.b_z,
                    (w_x - e_x) * f.b_x + (w_z - e_z) * f.b_z, tenuis,
                    VERUM, grex))
            {
                redde FALSUM;
            }
            grex++;
        }
    }
    s = 0.0;
    per (i = ZEPHYRUM; i < via->numerus; i++)
    {
        via->segmenta[i].s0  = s;
        s                    += via->segmenta[i].longitudo;
        via->segmenta[i].s1  = s;
    }
    via->summa   = s;
    via->greges  = grex > I ? grex : I;
    redde via->numerus > ZEPHYRUM;
}

vacuum
muri_in_via (
    constans MuriSegmentum* g,
                       f64  s,
                       f64* x,
                       f64* z,
                       f64* n_x,
                       f64* n_z)
{
    f64 angulus;
    f64 co;
    f64 si_;
    f64 o_x;
    f64 o_z;

    si (!g->arcus)
    {
        *x    = g->p_x + g->d_x * s;
        *z    = g->p_z + g->d_z * s;
        *n_x  = -g->d_z;
        *n_z  = g->d_x;
        redde;
    }
    angulus  = s / g->radius;
    co       = -cos(angulus);
    si_      = sin(angulus);
    o_x      = g->q_x * co + g->b_x * si_;
    o_z      = g->q_z * co + g->b_z * si_;
    *x       = g->c_x + o_x * g->radius;
    *z       = g->c_z + o_z * g->radius;
    *n_x     = -o_x;
    *n_z     = -o_z;
}

/* segmentum in quo distantia s iacet */
interior s32
_segmentum_ad (
    constans MuriVia* via,
                 f64  s)
{
    s32 i;

    si (s < 0.0)
    {
        s = 0.0;
    }
    si (s > via->summa - 1e-6)
    {
        s = via->summa - 1e-6;
    }
    per (i = ZEPHYRUM; i < via->numerus; i++)
    {
        si (s < via->segmenta[i].s1)
        {
            redde i;
        }
    }
    redde via->numerus - I;
}

/* humus infima sub loco, per totam crassitudinem */
interior f64
_humus_infima (
              MuriAltitudo  altitudo,
                    vacuum* datum,
    constans MuriSegmentum* g,
                       f64  s,
                       f64  dimidium)
{
    f64 infima = 1e9;
    s32 i;
    s32 j;

    per (i = -II; i <= II; i++)
    {
        f64 t = s + (f64)i * 0.5 * dimidium;
        f64 x;
        f64 z;
        f64 n_x;
        f64 n_z;

        t = t < 0.0 ? 0.0 : (t > g->longitudo ? g->longitudo : t);
        muri_in_via(g, t, &x, &z, &n_x, &n_z);
        per (j = ZEPHYRUM; j <= IV; j++)
        {
            f64 q = g->crassitudo * (f64)j * 0.25;
            f64 y = altitudo(datum, x + n_x * q, z + n_z * q);

            infima = y < infima ? y : infima;
        }
    }
    redde infima;
}

/* loci ordinum parium et imparium: situs, humus, summum */
interior s32
_locos_ponere (
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta,
          constans MuriVia* via,
              MuriAltitudo  altitudo,
                    vacuum* datum,
                 MuriLocus* loci[II],
                       s32  n,
                       f64  passus,
                       f64  unus,
                       s32* basis)
{
    f64 media[MURI_SEGMENTA_MAXIMA];
    s32 numeri[MURI_SEGMENTA_MAXIMA];
    f64 infimum = 1e9;
    s32 ordines = ZEPHYRUM;
    s32 par;
    s32 k;

    per (par = ZEPHYRUM; par < II; par++)
    {
        per (k = ZEPHYRUM; k < n; k++)
        {
                           MuriLocus* l = &loci[par][k];
              constans MuriSegmentum* g;
                                 f64  s = ((f64)k + 0.5
                                     + (f64)par * 0.5) * passus;

            memset(l, ZEPHYRUM, magnitudo(*l));
            si (consilium->clausus)
            {
                s = fmod(s, via->summa);
            }
            l->segmentum  = _segmentum_ad(via, s);
            g             = &via->segmenta[l->segmentum];
            l->s          = s;
            muri_in_via(g, s - g->s0, &l->x, &l->z, &l->n_x, &l->n_z);
            l->y          = altitudo(datum,
                l->x + l->n_x * g->crassitudo / 2.0,
                l->z + l->n_z * g->crassitudo / 2.0);
            si (praecepta->pes.sequitur)
            {
                l->y = _humus_infima(altitudo, datum, g, s - g->s0,
                    passus * 0.5);
            }
            l->turris     = g->turris;
            si (l->y < infimum)
            {
                infimum = l->y;
            }
        }
    }
    *basis = (s32)floor(infimum / unus) - I;
    si (praecepta->pes.sequitur)
    {
        *basis -= (s32)ceil(praecepta->pes.mersio / unus) + I;
    }

    /* cursus et turris quaeque summo aequo: media humi sub ea */
    per (k = ZEPHYRUM; k < via->greges; k++)
    {
        media[k]   = 0.0;
        numeri[k]  = ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 grex = via->segmenta[loci[ZEPHYRUM][k].segmentum].grex;

        media[grex] += loci[ZEPHYRUM][k].y;
        numeri[grex]++;
    }
    per (par = ZEPHYRUM; par < II; par++)
    {
        per (k = ZEPHYRUM; k < n; k++)
        {
                           MuriLocus* l = &loci[par][k];
              constans MuriSegmentum* g =
                  &via->segmenta[l->segmentum];
                                 f64 m = numeri[g->grex]
                                     ? media[g->grex]
                                         / (f64)numeri[g->grex]
                                     : l->y;
                                 s32 cursus = (s32)_rotundare(
                                     m / unus - (f64)*basis);
                                 s32 summum;

            si (praecepta->pes.libratus)
            {
                cursus = (s32)_rotundare(praecepta->pes.y / unus
                    - (f64)*basis);
            }
            l->humus = (s32)floor(l->y / unus - (f64)*basis);
            si (l->humus < ZEPHYRUM)
            {
                l->humus = ZEPHYRUM;
            }
            summum = cursus + praecepta->ordines
                + ((g->turris && !consilium->rotundum)
                    ? praecepta->turris_ordines : ZEPHYRUM);
            si (summum < l->humus + IV && !praecepta->pes.libratus)
            {
                summum = l->humus + IV;
            }
            l->summum       = summum + praecepta->pinnae;
            l->ordo_cursus  = cursus;
            si (l->summum < I)
            {
                l->summum = I;      /* totus sub humo */
            }
            si (l->summum > ordines)
            {
                ordines = l->summum;
            }
            l->porta_distantia = consilium->porta
                ? _hypotenusa(l->x - consilium->porta_x,
                    l->z - consilium->porta_z)
                : 1e9;
            l->prope_portam = consilium->porta
                && l->porta_distantia < 45.0;
        }
    }
    redde ordines;
}

/* cellulae: status primus, genus, robur */
interior vacuum
_cellulas_ponere (
                     Murus* m,
    constans MuriPraecepta* praecepta)
{
    i32 rivus   = _rivus(m, RIVUS_ROBORIS);
    s32 pinnae  = praecepta->pinnae;
    f64 porta   = praecepta->porta_latitudo;
    f64 trabs   = porta + praecepta->porta_limen;
    s32 portae_alt   = praecepta->ordines - III
            < praecepta->porta_ordines
        ? praecepta->ordines - III : praecepta->porta_ordines;
    s32 h;
    s32 k;
    s32 d;
    s32 o;

    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
                  constans MuriLocus* l = &m->locus[h & I][k];
              constans MuriSegmentum* g
                  = &m->via->segmenta[l->segmentum];
            s32 supra = h - l->ordo_cursus;

            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                s32 c       = muri_cellula(m, h, k, d);
                 i8 status  = MURI_STANS;
                 i8 genus   = (i8)(d == I ? MURI_NUCLEUS
                     : MURI_FACIES);
                s32 r;

                si (h >= l->summum)
                {
                    status = MURI_NULLA;
                }
                alioquin si (h >= l->summum - pinnae && d != ZEPHYRUM)
                {
                    status = MURI_NULLA;
                }
                alioquin si (   pinnae && h == l->summum - I
                             && praecepta->pinnae_passus > I
                             && k % praecepta->pinnae_passus
                                 == ZEPHYRUM)
                {
                    status = MURI_NULLA;        /* intervalla */
                }
                alioquin si (h < l->humus)
                {
                    status = MURI_SEPULTA;
                }
                si (   praecepta->fasciae
                    && praecepta->fasciae_passus > I
                    && (h + II) % praecepta->fasciae_passus
                        == ZEPHYRUM
                    && h < l->summum - pinnae - I)
                {
                    genus = MURI_FASCIA;
                }
                si (   !m->clausus && d != I
                    && (k == ZEPHYRUM || k == m->loci - I))
                {
                    genus = MURI_ANGULUS;
                }
                si (m->porta && !g->turris)
                {
                    si (   l->porta_distantia < porta
                        && supra < portae_alt)
                    {
                        si (status == MURI_STANS)
                        {
                            status = MURI_NULLA;
                        }
                    }
                    alioquin si (   l->porta_distantia < trabs
                                 && supra == portae_alt)
                    {
                        genus = MURI_LIMEN_SUPERUM;
                    }
                    alioquin si (   l->porta_distantia < trabs
                                 && supra < portae_alt && d != I)
                    {
                        genus = MURI_ANGULUS;
                    }
                }
                /* fenestrae in fronte turrium, ostium turris solae */
                per (o = ZEPHYRUM; o < g->foramina_numerus
                     && !(praecepta->angulares.longior > 0.0
                         && praecepta->angulares.aperturae
                         && !g->turris && !g->arcus); o++)
                {
                    constans MuriForamen* foramen = &g->foramina[o];
                    f64 distantia = fabs(l->s - g->s0 - foramen->s);

                    si (   distantia < m->passus * foramen->loci
                            + foramen->latitudo
                        && supra >= foramen->imum
                        && supra <= foramen->summum
                        && h < l->summum - pinnae - I)
                    {
                        si (status == MURI_STANS)
                        {
                            status = MURI_NULLA;
                        }
                    }
                    alioquin si (   distantia < m->passus
                                        * (foramen->loci + 0.8)
                                        + foramen->latitudo
                                 && supra == foramen->summum + I)
                    {
                        genus = MURI_LIMEN_SUPERUM;
                    }
                }
                m->genera[c] = genus;
                m->status[c] = status;
                r = genus == MURI_NUCLEUS ? praecepta->lapis.nucleus
                    : genus == MURI_FACIES ? praecepta->lapis.facies
                    : genus == MURI_ANGULUS ? praecepta->lapis.angulus
                    : genus == MURI_FASCIA ? praecepta->lapis.fascia
                    : praecepta->lapis.limen;
                si (h >= l->summum - pinnae)
                {
                    r = r * VI / X;
                }
                /* x 0.6 .. 1.4 */
                m->robur[c] = fixus_duc(r, 39322
                    + fixus_duc(52429, _fors((i32)c, I, rivus)));
            }
        }
    }
}

/* cunei firmi ut anguli; geometria in muri_arcus.c */
interior b32
_arcus_ponere (
                   Piscina* piscina,
                     Murus* m,
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta)
{
    i32 rivus = _rivus(m, RIVUS_ROBORIS);
    s32 c;

    per (c = muri_cuneus(m, ZEPHYRUM, ZEPHYRUM); c < muri_cellulae(m);
         c++)
    {
        m->genera[c] = MURI_ANGULUS;
        m->status[c] = MURI_STANS;
        m->robur[c]   = fixus_duc(praecepta->lapis.angulus, 39322
            + fixus_duc(52429, _fors((i32)c, I, rivus)));
    }
    si (!muri_arcus_ponere(piscina, m, consilium, praecepta))
    {
        redde FALSUM;
    }
    per (c = ZEPHYRUM; c < muri_cuneus(m, ZEPHYRUM, ZEPHYRUM); c++)
    {
        constans MuriSectio* q = &m->sectiones[c / MURI_STRATA];

        si (q->angularis && (q->trabs || c % MURI_STRATA != I))
        {
            m->genera[c]  =
                q->trabs ? MURI_LIMEN_SUPERUM : MURI_ANGULUS;
            m->robur[c]   = fixus_duc(q->trabs ? praecepta->lapis.limen
                : praecepta->lapis.angulus, 39322
                + fixus_duc(52429, _fors((i32)c, I, rivus)));
        }
    }
    redde VERUM;
}

Murus*
muri_struere (
                   Piscina* piscina,
    constans MuriConsilium* consilium,
    constans MuriPraecepta* praecepta,
              MuriAltitudo  altitudo,
                    vacuum* datum)
{
       MuriVia* via;
     MuriLocus* loci[II];
         Murus* m;
           s32  n;
           s32  ordines;
           s32  basis;
           s32  cellulae;
           s32  par;
           s32  k;
           s32  c;
           f64  passus;
           f64  unus;

    si (!piscina || !consilium || !praecepta || !altitudo)
    {
        redde NIHIL;
    }
    via = (MuriVia*)piscina_conari_allocare(piscina, magnitudo(*via));
    si (   !via || praecepta->lapis.cellula <= 0.0
        || praecepta->ordo_altitudo < 0.0
        || !muri_viam_ducere(consilium, praecepta, via))
    {
        redde NIHIL;
    }
    unus = praecepta->ordo_altitudo > 0.0 ? praecepta->ordo_altitudo
        : 1.0;
    n = (s32)_rotundare(via->summa / praecepta->lapis.cellula);
    si (n < VIII)
    {
        n = VIII;
    }
    passus          = via->summa / (f64)n;
    loci[ZEPHYRUM]  = (MuriLocus*)piscina_conari_allocare(piscina,
        (memoriae_index)n * magnitudo(MuriLocus));
    loci[I]         = (MuriLocus*)piscina_conari_allocare(piscina,
        (memoriae_index)n * magnitudo(MuriLocus));
    si (!loci[ZEPHYRUM] || !loci[I])
    {
        redde NIHIL;
    }
    ordines = _locos_ponere(consilium, praecepta, via, altitudo, datum,
        loci, n, passus, unus, &basis);
    k = muri_arcus_cuneos_numerare(consilium);
    si (k < ZEPHYRUM)
    {
        redde NIHIL;
    }
    m = _creare(piscina, n, ordines, k);
    si (!m)
    {
        redde NIHIL;
    }
    memcpy(m->locus[ZEPHYRUM], loci[ZEPHYRUM],
        (memoriae_index)n * magnitudo(MuriLocus));
    memcpy(m->locus[I], loci[I],
        (memoriae_index)n * magnitudo(MuriLocus));
    m->via            = via;
    m->passus         = passus;
    m->basis          = basis;
    m->ordo_altitudo  = unus;
    m->clausus        = consilium->clausus;
    m->pinnae         = praecepta->pinnae;
    m->aqua           = praecepta->aqua;
    m->rapina         = praecepta->rapina;
    /* turris una scopus parvus est: pauciores ruinae eam attingunt */
    m->ruinae   = n > LX ? praecepta->ruinae
        : (praecepta->ruinae + II) / III;
    m->porta    = consilium->porta;
    m->lateres  = praecepta->lateres;
    m->semen    = praecepta->semen;

    /* fulcra: ubi murus turrim tangit via in latus salit; vicinus
     * secundum viam qui re vera non subest nihil sustinet */
    per (par = ZEPHYRUM; par < II; par++)
    {
        per (k = ZEPHYRUM; k < n; k++)
        {
            MuriLocus* l = &m->locus[par][k];
                  s32  i;

            l->sub[ZEPHYRUM]  = par ? k : _ad(m, k - I);
            l->sub[I]         = par ? _ad(m, k + I) : k;
            per (i = ZEPHYRUM; i < II; i++)
            {
                s32 q = l->sub[i];

                si (q >= ZEPHYRUM)
                {
                    constans MuriLocus* b = &m->locus[I - par][q];

                    si (_hypotenusa(l->x - b->x, l->z - b->z)
                        >= passus * 0.75)
                    {
                        l->sub[i] = -I;
                    }
                }
            }
        }
    }
    _cellulas_ponere(m, praecepta);
    si (   praecepta->pes.sequitur
        && !muri_humum_legere(piscina, m, praecepta, altitudo, datum))
    {
        redde NIHIL;
    }
    si (   (consilium->arcus_numerus > ZEPHYRUM
               || praecepta->fines_recti
               || praecepta->angulares.longior > 0.0
               || praecepta->pes.sequitur)
        && !_arcus_ponere(piscina, m, consilium, praecepta))
    {
        redde NIHIL;
    }

    /* quod stare numquam potuit numquam structum est */
    (vacuum)muri_sustinere(m);
    cellulae = muri_cellulae(m);
    per (c = ZEPHYRUM; c < cellulae; c++)
    {
        si (m->status[c] == MURI_LAPSA)
        {
            m->status[c] = MURI_NULLA;
        }
    }
    redde m;
}


/* ==================================================
 * Rudera
 * ================================================== */

/* seriem per vicinos lenire (I, II, I), in loco */
interior vacuum
_seriem_lenire (
    f64* v,
    s32  n,
    b32  clausus)
{
    f64 primus  = v[ZEPHYRUM];
    f64 prior   = clausus ? v[n - I] : v[ZEPHYRUM];
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f64 hic      = v[k];
        f64 sequens  = k + I < n ? v[k + I] : (clausus ? primus : hic);

        v[k]   = (prior + 2.0 * hic + sequens) / 4.0;
        prior  = hic;
    }
}

b32
muri_rudera (
    constans Murus* m,
               s32  copia,
               f64* foris,
               f64* intus)
{
    s32 h;
    s32 k;
    s32 d;
    s32 iteratio;

    si (!m || !m->via || !foris || !intus)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        foris[k] = 0.0;
        intus[k] = 0.0;
    }
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            f64 crassitudo = m->via->segmenta[
                m->locus[ZEPHYRUM][k].segmentum].crassitudo;

            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                s32 c = muri_cellula(m, h, k, d);
                f64 pars;
                f64 extra;

                si (m->status[c] != MURI_LAPSA)
                {
                    perge;
                }
                pars = (d == I ? crassitudo * 0.6 : crassitudo * 0.2)
                    * m->ordo_altitudo;
                si (m->latus[c] == MURI_LATUS_FORAS)
                {
                    extra = 0.75;
                }
                alioquin si (m->latus[c] == MURI_LATUS_INTRO)
                {
                    extra = 0.25;
                }
                alioquin
                {
                    extra = d == ZEPHYRUM ? 1.0
                        : (d == II ? 0.0 : 0.5);
                }
                foris[k] += pars * extra;
                intus[k] += pars * (1.0 - extra);
            }
        }
    }
    per (k = ZEPHYRUM; k < m->cunei_numerus; k++)
    {
              constans MuriCuneus* u = &m->cunei[k];
        constans MuriArcusPositus* a = &m->arcus[u->arcus];
                              f64  area = PI_NUMERUS / 2.0
                                  * (a->extra * a->extra
                                      - a->intus * a->intus)
                                  / (f64)a->cunei / m->passus
                                  * m->via->segmenta[a->segmentum]
                                      .crassitudo;

        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            s32 c     = muri_cuneus(m, k, d);
            f64 pars  = area * (d == I ? 0.6 : 0.2);
            f64 extra = m->latus[c] == MURI_LATUS_FORAS ? 0.75
                : m->latus[c] == MURI_LATUS_INTRO ? 0.25
                : d == ZEPHYRUM ? 1.0 : (d == II ? 0.0 : 0.5);

            si (m->status[c] == MURI_LAPSA)
            {
                foris[u->locus] += pars * extra;
                intus[u->locus] += pars * (1.0 - extra);
            }
        }
    }
    per (iteratio = ZEPHYRUM; iteratio < III; iteratio++)
    {
        _seriem_lenire(foris, m->loci, m->clausus);
        _seriem_lenire(intus, m->loci, m->clausus);
    }
    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        f64 mensura  = 2.0 * 1.35 * (f64)copia / 100.0 * 0.7;
        f64 a        = sqrt(foris[k] * mensura);
        f64 b        = sqrt(intus[k] * mensura);

        foris[k] = a < 8.0 ? a : 8.0;
        intus[k] = b < 8.0 ? b : 8.0;
    }
    redde VERUM;
}
