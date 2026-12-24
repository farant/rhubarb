/* muri.c - murus ut cellulae et ruina eius: vide muri.h */
#include "muri.h"
#include "fixus.h"
#include <string.h>

/* rivi fortuitorum (muri.js S) */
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

Murus*
muri_creare (
    Piscina* piscina,
        s32  loci,
        s32  ordines)
{
             Murus* m;
    memoriae_index  cellulae;
    memoriae_index  l;

    si (!piscina || loci <= ZEPHYRUM || ordines <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    l         = (memoriae_index)loci;
    cellulae  = l * (memoriae_index)ordines * MURI_STRATA;
    m         = (Murus*)piscina_conari_allocare(piscina, magnitudo(*m));
    si (!m)
    {
        redde NIHIL;
    }
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->loci     = loci;
    m->ordines  = ordines;
    m->aetas    = -I;
    m->locus[ZEPHYRUM]  = (MuriLocus*)piscina_conari_allocare(piscina,
        l * magnitudo(MuriLocus));
    m->locus[I]         = (MuriLocus*)piscina_conari_allocare(piscina,
        l * magnitudo(MuriLocus));
    m->genera = (i8*)piscina_conari_allocare(piscina, cellulae);
    m->status = (i8*)piscina_conari_allocare(piscina, cellulae);
    m->gradus = (i8*)piscina_conari_allocare(piscina, cellulae);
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
        || !m->umor || !m->raptores)
    {
        redde NIHIL;
    }
    memset(m->locus[ZEPHYRUM], ZEPHYRUM, l * magnitudo(MuriLocus));
    memset(m->locus[I], ZEPHYRUM, l * magnitudo(MuriLocus));
    memset(m->genera, ZEPHYRUM, cellulae);
    memset(m->status, ZEPHYRUM, cellulae);
    memset(m->gradus, ZEPHYRUM, cellulae);
    memset(m->robur, ZEPHYRUM, cellulae * magnitudo(s32));
    memset(m->damnum, ZEPHYRUM, cellulae * magnitudo(s32));
    memset(m->umor, ZEPHYRUM, l * magnitudo(s32));
    memset(m->raptores, ZEPHYRUM, l * magnitudo(s32));
    redde m;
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
    memset(m->damnum, ZEPHYRUM, (memoriae_index)m->loci
        * (memoriae_index)m->ordines * MURI_STRATA * magnitudo(s32));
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
            constans MuriLocus* l;

            si (!_vivit(m, h, q, d))
            {
                redde FALSUM;
            }
            l = &m->locus[h & I][q];
            si (   _vivit(m, h - I, l->sub[ZEPHYRUM], d)
                || _vivit(m, h - I, l->sub[I], d))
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
        memset(m->gradus, ZEPHYRUM, (memoriae_index)m->loci
            * (memoriae_index)m->ordines * MURI_STRATA);
        per (h = I; h < m->ordines; h++)
        {
            per (k = ZEPHYRUM; k < m->loci; k++)
            {
                constans MuriLocus* l = &m->locus[h & I][k];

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
                    a     = _vivit(m, h - I, l->sub[ZEPHYRUM], d);
                    b     = _vivit(m, h - I, l->sub[I], d);
                    bene  = a || b;
                    /* dimidius lectus: non plus tribus ordinibus
                     * continuis prominet */
                    si (bene && !(a && b))
                    {
                        m->gradus[c] = (i8)(m->gradus[muri_cellula(m,
                            h - I, a ? l->sub[ZEPHYRUM] : l->sub[I],
                            d)] + I);
                        si (m->gradus[c] > III)
                        {
                            bene = FALSUM;
                        }
                    }
                    si (!bene && m->genera[c] == MURI_LIMEN_SUPERUM)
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
                }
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
    cellulae  = m->loci * m->ordines * MURI_STRATA;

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
    cellulae = m->loci * m->ordines * MURI_STRATA;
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
    cellulae = m->loci * m->ordines * MURI_STRATA;
    per (c = ZEPHYRUM; c < cellulae; c++)
    {
        h ^= (i32)m->status[c];
        h *= 0x01000193u;
    }
    redde h;
}
