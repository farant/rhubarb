/* probatio_muri_pes.c - pes muri in clivo: nulla rima, nihil in aere,
 * nihil infra necessitatem, summum librum */

#include "latina.h"
#include "credo.h"
#include "muri.h"
#include "muri_anguli.h"
#include "muri_arcus.h"
#include "muri_pes.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define DIGESTUM  0x653ED46Cu
#define MERSIO    0.3

/* clivus et undae */
nomen structura {
    f64 x;
    f64 z;
    f64 unda;
} Clivus;

interior f64
_clivus (
    vacuum* datum,
       f64  x,
       f64  z)
{
    constans Clivus* c = (constans Clivus*)datum;

    redde c->x * x + c->z * z + c->unda * sin(x * 0.8) * cos(z * 0.6);
}

interior f64
_infinitus (
    vacuum* datum,
       f64  x,
       f64  z)
{
    f64 magnum = 1e300;

    (vacuum)datum;
    (vacuum)z;
    redde x > 3.0 ? magnum * magnum : 0.0;
}

interior vacuum
_domum_parare (
    MuriConsilium* c,
    MuriPraecepta* p)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->clausus           = VERUM;
    c->vertices_numerus  = IV;
    c->vertices[I].x     = 8.0;
    c->vertices[I].z     = -0.6;
    c->vertices[II].x    = 8.8;
    c->vertices[II].z    = 6.1;
    c->vertices[III].x   = -0.5;
    c->vertices[III].z   = 5.7;

    *p                      = muri_praecepta_ordinaria();
    p->lapis.cellula        = 1.0;
    p->ordo_altitudo        = 0.5;
    p->ordines              = XXX;
    p->crassitudo           = 1.0;
    p->pinnae               = ZEPHYRUM;
    p->fasciae              = FALSUM;
    p->semen                = VII;
    p->angulares.longior    = 1.4;
    p->angulares.brevior    = 0.7;
    p->angulares.aperturae  = VERUM;
    p->pes.sequitur         = VERUM;
    p->pes.mersio           = MERSIO;
    p->pes.libratus         = VERUM;
    p->pes.y                = 4.0;
}

interior b32
_continet (
    constans MuriPars* p,
                  f64  s,
                  f64  y)
{
    s32 i;

    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s32 j = (i + I) % p->vertices;

        si ((p->s[j] - p->s[i]) * (y - p->y[i])
            - (p->y[j] - p->y[i]) * (s - p->s[i]) < 0.0)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* vitia muri unius in clivo */
nomen structura {
    s32 rimae;       /* supra humum nullus lapis */
    s32 bini;
    s32 pendent;     /* lapis infimus humum non attingit */
    s32 mersi;       /* infra humum plus quam opus est */
    s32 summa;       /* summum non librum */
    s32 lapides;
} Vitia;

interior vacuum
_murum_iudicare (
    constans Murus* m,
               f64  clivus,
             Vitia* v)
{
    MuriPars partes[MURI_PARTES_MAXIMAE];
         f64 cacumen = (f64)(m->basis + m->ordines) * m->ordo_altitudo;
         s32 i;
         s32 c;

    per (i = I; i < CCC; i++)
    {
        f64 s = fmod((f64)i * 0.6180339887498949, 1.0) * m->via->summa;
        s32 d;

        per (d = ZEPHYRUM; d < MURI_STRATA; d += II)
        {
            /* linea strati quae patet */
            f64 humus  = muri_humus(m, d ? III : ZEPHYRUM, s);
            f64 imum   = 1e9;
            f64 y      = humus + 0.001 + (cacumen - humus - 0.002)
                * fmod((f64)i * 0.7548776662466927, 1.0);
            s32 quot   = ZEPHYRUM;
            s32 solum  = ZEPHYRUM;

            per (c = d; c < muri_cellulae(m); c += MURI_STRATA)
            {
                s32 n;
                s32 k;
                s32 q;

                si (m->status[c] != MURI_STANS)
                {
                    perge;
                }
                n = muri_lapidis_partes(m, c, partes,
                    MURI_PARTES_MAXIMAE);
                per (k = ZEPHYRUM; k < n; k++)
                {
                    quot   += _continet(&partes[k], s, y);
                    solum  += _continet(&partes[k], s, humus + 0.001);
                    per (q = ZEPHYRUM; q < partes[k].vertices; q++)
                    {
                        si (fabs(partes[k].s[q] - s) < 1.5)
                        {
                            imum = partes[k].y[q] < imum
                                ? partes[k].y[q] : imum;
                        }
                    }
                }
            }
            v->rimae    += quot == ZEPHYRUM;
            v->bini     += quot > I;
            v->pendent  += solum == ZEPHYRUM;
            v->mersi    += imum < humus - MERSIO - clivus * 4.0 - 0.5;
        }
    }
    per (i = ZEPHYRUM; i < m->loci; i++)
    {
        v->summa += m->locus[ZEPHYRUM][i].summum
            != m->locus[ZEPHYRUM][ZEPHYRUM].summum;
    }
    v->lapides = m->loci * m->ordines;
}

interior vacuum
_sectio_clivi (
    CredoContextus* contextus)
{
    hic_manens constans f64 CLIVI[VI] = { 0.3, 0.7, 1.0, 1.5,
        2.5, 3.5 };
                        s32 j;
                        s32 q;

    per (j = ZEPHYRUM; j < VI; j++)
    {
        per (q = ZEPHYRUM; q < III; q++)
        {
            MuriConsilium  consilium;
            MuriPraecepta  p;
                   Clivus  clivus;
                    Vitia  v;
                    Murus* m;

            memset(&v, ZEPHYRUM, magnitudo(v));
            clivus.x     = q == I ? CLIVI[j] : q == II
                ? CLIVI[j] * -0.6 : 0.0;
            clivus.z     = q == ZEPHYRUM ? CLIVI[j] : q == II
                ? CLIVI[j] * 0.8 : 0.0;
            clivus.unda  = q == II ? 0.4 : 0.0;
            _domum_parare(&consilium, &p);
            /* murus humum altissimam superat */
            p.ordines = CLIVI[j] > 2.0 ? LXX : XXX;
            m = muri_struere(contextus->piscina, &consilium, &p,
                _clivus, &clivus);
            CREDO_NECESSE (m != NIHIL);
            CREDO_AEQUALIS_I32 (muri_sustinere(m), ZEPHYRUM);
            _murum_iudicare(m, CLIVI[j] + clivus.unda, &v);
            imprimere("  clivus %.1f genus %d: rimae %d, bini %d, "
                "pendent %d, mersi %d\n", CLIVI[j], q, v.rimae, v.bini,
                v.pendent, v.mersi);
            CREDO_AEQUALIS_S32 (v.rimae, ZEPHYRUM);
            CREDO_AEQUALIS_S32 (v.bini, ZEPHYRUM);
            CREDO_AEQUALIS_S32 (v.pendent, ZEPHYRUM);
            CREDO_AEQUALIS_S32 (v.mersi, ZEPHYRUM);
            CREDO_AEQUALIS_S32 (v.summa, ZEPHYRUM);
            CREDO_VERUM (m->locus[ZEPHYRUM][ZEPHYRUM].summum
                == VIII - m->basis + p.ordines);
        }
    }
}

interior vacuum
_sectio_corpora (
    CredoContextus* contextus)
{
    hic_manens constans f64  CLIVI[II] = { 0.5, 2.5 };
              MuriConsilium  consilium;
              MuriPraecepta  p;
                     Clivus  clivus;
                   MuriPars  partes[MURI_PARTES_MAXIMAE];
                      Murus* m;
                        s32  sub;
                        s32  omnia;
                        s32  q;
                        s32  c;
                        s32  i;
                        s32  j;

    CREDO_GRADUS("corpora humum non penetrant");
    per (q = ZEPHYRUM; q < II; q++)
    {
        sub          = ZEPHYRUM;
        omnia        = ZEPHYRUM;
        clivus.x     = CLIVI[q];
        clivus.z     = CLIVI[q] + 0.2;
        clivus.unda  = 0.0;
        _domum_parare(&consilium, &p);
        p.ordines = CLIVI[q] > 2.0 ? LXX : XXX;
        m = muri_struere(contextus->piscina, &consilium, &p, _clivus,
            &clivus);
        CREDO_NECESSE (m != NIHIL);
        per (c = ZEPHYRUM; c < muri_cellulae(m); c++)
        {
            s32 n = m->status[c] == MURI_STANS ? muri_lapidis_partes(m,
                c,
                partes, MURI_PARTES_MAXIMAE) : ZEPHYRUM;

            per (i = ZEPHYRUM; i < n; i++)
            {
                MuriSolidum s;

                si (!muri_partis_solidum(m, &partes[i], c % MURI_STRATA,
                    0.0, &s))
                {
                    perge;
                }
                omnia++;
                per (j = ZEPHYRUM; j < s.puncta; j++)
                {
                    sub += s.y[j] < _clivus(&clivus, s.x[j], s.z[j])
                        - 0.05;
                }
            }
        }
        imprimere("  corpora %d, puncta sub humo %d\n", omnia, sub);
        CREDO_VERUM (omnia > M);
        CREDO_AEQUALIS_S32 (sub, ZEPHYRUM);
    }
}

interior vacuum
_sectio_ruina (
    CredoContextus* contextus)
{
    MuriConsilium  consilium;
    MuriPraecepta  p;
           Clivus  clivus;
            Murus* m;
        MuriSumma  summa;
              i32  lapsae;
              s32  q;
              s32  d;
              s32  h;

    CREDO_GRADUS("lapidibus imis sublatis quod super eis est cadit, "
        "latus superius stat");
    clivus.x     = 0.0;
    clivus.z     = 0.9;
    clivus.unda  = 0.0;
    _domum_parare(&consilium, &p);
    m = muri_struere(contextus->piscina, &consilium, &p, _clivus,
        &clivus);
    CREDO_NECESSE (m != NIHIL);
    per (h = ZEPHYRUM; h < m->ordines; h++)
    {
        f64 y = ((f64)(m->basis + h) + 0.5) * 0.5;

        per (q = ZEPHYRUM; y > -0.6 && y < 2.0 && q < XVI; q++)
        {
            s32 c = muri_dominus(m, 2.0 + 0.25 * (f64)q, y, ZEPHYRUM);

            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                si (m->status[c + d] == MURI_STANS)
                {
                    m->status[c + d] = MURI_ABLATA;
                }
            }
        }
    }
    lapsae = muri_sustinere(m);
    CREDO_VERUM (lapsae > X);
    q = muri_dominus(m, m->via->segmenta[II].s0 + 4.0, 8.0, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (m->status[q], MURI_STANS);

    CREDO_GRADUS("aetates eadem bita dant");
    m = muri_struere(contextus->piscina, &consilium, &p, _clivus,
        &clivus);
    CREDO_NECESSE (m != NIHIL && muri_incipere(m));
    per (h = ZEPHYRUM; h < VI; h++)
    {
        CREDO_VERUM (muri_aetatem_agere(m));
    }
    muri_numerare(m, &summa);
    imprimere("  lapsae %u; post aetates VI stantes %u, digestum "
        "%08x\n", lapsae, summa.stantes, muri_digestum(m));
    CREDO_AEQUALIS_I32 (muri_digestum(m), DIGESTUM);
}

interior vacuum
_sectio_pravi (
    CredoContextus* contextus)
{
    MuriConsilium consilium;
    MuriPraecepta p;

    CREDO_GRADUS("humus non finita recusatur");
    _domum_parare(&consilium, &p);
    CREDO_VERUM (!muri_struere(contextus->piscina, &consilium, &p,
        _infinitus, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "clivi", _sectio_clivi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corpora", _sectio_corpora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ruina", _sectio_ruina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pravi", _sectio_pravi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("muri_pes", SECTIONES);
}
