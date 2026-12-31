/* probatio_muri_anguli.c - lapides angulares: alternant, ordinem sine
 * rima tenent, corpora eorum locum suum solum implent, cadunt */

#include "latina.h"
#include "corpora.h"
#include "credo.h"
#include "muri.h"
#include "muri_anguli.h"
#include "muri_arcus.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define LONGIOR   1.5
#define BREVIOR   0.75
#define DIGESTUM  0xC6AD0098u
#define GRADUS    CCXL

interior f64
_planum (
    vacuum* datum,
       f64  x,
       f64  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.0;
}

/* sors: numerus in [0, 1) */
interior f64
_sors (
    i32* semen)
{
    *semen = *semen * 1664525u + 1013904223u;
    redde (f64)(*semen >> VIII) / 16777216.0;
}

/* domus quadrilatera angulis non rectis, ut in clivo; ostium et
 * fenestrae limine recto */
interior vacuum
_domum_parare (
    MuriConsilium* c,
    MuriPraecepta* p)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->clausus                       = VERUM;
    c->vertices_numerus              = IV;
    c->vertices[I].x                 = 11.0;
    c->vertices[I].z                 = -0.8;
    c->vertices[II].x                = 12.4;
    c->vertices[II].z                = 8.1;
    c->vertices[III].x               = -0.7;
    c->vertices[III].z               = 7.6;
    c->fenestrae_numerus             = III;
    c->fenestrae[ZEPHYRUM].s         = 4.1;
    c->fenestrae[ZEPHYRUM].latitudo  = 0.75;
    c->fenestrae[ZEPHYRUM].imum      = -I;
    c->fenestrae[ZEPHYRUM].summum    = V;
    c->fenestrae[I].s                = 8.0;
    c->fenestrae[I].latitudo         = 0.42;
    c->fenestrae[I].imum             = VII;
    c->fenestrae[I].summum           = IX;
    c->fenestrae[II]                 = c->fenestrae[I];
    c->fenestrae[II].cursus          = II;
    c->fenestrae[II].s               = 5.0;

    *p                      = muri_praecepta_ordinaria();
    p->lapis.cellula        = 1.0;
    p->lapis.facies         = 1500;
    p->lapis.nucleus        = 900;
    p->ordo_altitudo        = 0.5;
    p->ordines              = XVI;
    p->crassitudo           = 1.0;
    p->pinnae               = ZEPHYRUM;
    p->fasciae              = FALSUM;
    p->semen                = VII;
    p->angulares.longior    = LONGIOR;
    p->angulares.brevior    = BREVIOR;
    p->angulares.aperturae  = VERUM;
}

/* summa longitudinum lapidum stantium ordinis; minima et maxima */
interior f64
_ordinem_metiri (
    constans Murus* m,
               s32  h,
               f64* minima,
               f64* maxima)
{
    MuriPars partes[MURI_PARTES_MAXIMAE];
         f64 summa = 0.0;
         s32 k;

    per (k = ZEPHYRUM; k < m->loci; k++)
    {
        s32 c          = muri_cellula(m, h, k, ZEPHYRUM);
        f64 longitudo  = 0.0;
        s32 n;
        s32 i;

        si (m->status[c] != MURI_STANS)
        {
            perge;
        }
        n = muri_lapidis_partes(m, c, partes, MURI_PARTES_MAXIMAE);
        per (i = ZEPHYRUM; i < n; i++)
        {
            longitudo += partes[i].s[I] - partes[i].s[ZEPHYRUM];
        }
        summa    += longitudo;
        *minima  = longitudo < *minima ? longitudo : *minima;
        *maxima  = longitudo > *maxima ? longitudo : *maxima;
    }
    redde summa;
}

interior vacuum
_sectio_ordines (
    CredoContextus* contextus)
{
    MuriConsilium  c;
    MuriPraecepta  p;
            Murus* m;
              f64  minima  = 1e9;
              f64  maxima  = 0.0;
              s32  mali    = ZEPHYRUM;
              s32  h;
              s32  i;

    _domum_parare(&c, &p);
    m = muri_struere(contextus->piscina, &c, &p, _planum, NIHIL);
    CREDO_NECESSE (m != NIHIL);

    CREDO_GRADUS("lapides ordinis viam totam sine rima tenent, "
        "praeter aperturas");
    per (h = -m->basis; h < m->ordines; h++)
    {
        f64 patet   = 0.0;
        f64 summa   = _ordinem_metiri(m, h, &minima, &maxima);
        s32 cursus  = m->locus[ZEPHYRUM][ZEPHYRUM].ordo_cursus;

        per (i = ZEPHYRUM; i < c.fenestrae_numerus; i++)
        {
            patet += h - cursus >= c.fenestrae[i].imum
                && h - cursus <= c.fenestrae[i].summum
                ? II * c.fenestrae[i].latitudo : 0.0;
        }
        mali += fabs(summa + patet - m->via->summa) > 1e-6 ? I
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_VERUM (minima >= 0.35 * m->passus - 1e-6);
    CREDO_VERUM (maxima <= LONGIOR + BREVIOR + m->passus);

    CREDO_GRADUS("ad angulum quemque lapis unus, alternis longus et "
        "brevis");
    mali = ZEPHYRUM;
    per (h = -m->basis; h < m->ordines; h++)
    {
        per (i = ZEPHYRUM; i < m->via->numerus; i++)
        {
            f64 s     = m->via->segmenta[i].s0;
            f64 y     = ((f64)(m->basis + h) + 0.5) * 0.5;
            f64 a     = s > 0.0 ? s : m->via->summa;
            f64 post  = h & I ? LONGIOR : BREVIOR;
            f64 ante  = h & I ? BREVIOR : LONGIOR;
            s32 q     = muri_dominus(m, s + 0.01, y, ZEPHYRUM);

            mali += q != muri_dominus(m, a - 0.01, y, ZEPHYRUM);
            mali += q != muri_dominus(m, s + post - 0.01, y, ZEPHYRUM);
            mali += q == muri_dominus(m, s + post + 0.01, y, ZEPHYRUM);
            mali += q != muri_dominus(m, a - ante + 0.01, y, ZEPHYRUM);
            mali += q == muri_dominus(m, a - ante - 0.01, y, ZEPHYRUM);
            mali += q < ZEPHYRUM || m->genera[q] != MURI_ANGULUS;
        }
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);

    CREDO_GRADUS("latera ostii recta, limen trabs una");
    per (h = -m->basis; h <= -m->basis + V; h++)
    {
        f64 y = ((f64)(m->basis + h) + 0.5) * 0.5;

        mali += muri_dominus(m, 4.1 - 0.76, y, ZEPHYRUM) < ZEPHYRUM;
        mali += muri_dominus(m, 4.1 - 0.74, y, ZEPHYRUM) >= ZEPHYRUM;
        mali += muri_dominus(m, 4.1 + 0.74, y, ZEPHYRUM) >= ZEPHYRUM;
        mali += muri_dominus(m, 4.1 + 0.76, y, ZEPHYRUM) < ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    h = muri_dominus(m, 4.1 - 1.0, 3.25, ZEPHYRUM);
    CREDO_VERUM (h >= ZEPHYRUM && h == muri_dominus(m, 4.1 + 1.0, 3.25,
        ZEPHYRUM));
    CREDO_AEQUALIS_S32 (m->genera[h], MURI_LIMEN_SUPERUM);

    CREDO_GRADUS("iuncturae super iuncturas paucae");
    {
        s32 omnes = ZEPHYRUM;
        s32 k;

        mali = ZEPHYRUM;
        per (h = I - m->basis; h < m->ordines; h++)
        {
            per (k = ZEPHYRUM; k < m->loci; k++)
            {
                f64 s = m->sectiones[h * m->loci + k].s0;
                f64 y = ((f64)(m->basis + h) - 0.5) * 0.5;

                si (   m->status[muri_cellula(m, h, k, ZEPHYRUM)]
                        != MURI_STANS || s < 0.05
                    || m->sectiones[h * m->loci + k].s1
                        <= m->sectiones[h * m->loci + k].s0)
                {
                    perge;
                }
                omnes++;
                mali += muri_dominus(m, s - 0.05, y, ZEPHYRUM)
                    != muri_dominus(m, s + 0.05, y, ZEPHYRUM);
            }
        }
        imprimere("  iuncturae %d, super iuncturas %d\n", omnes, mali);
        CREDO_VERUM (mali * XX < omnes);
    }
}

/* domus multae sorte factae: nulla rima, nullum residuum */
interior vacuum
_sectio_sortes (
    CredoContextus* contextus)
{
    i32 semen    = 77u;
    s32 rimae    = ZEPHYRUM;
    s32 fractae  = ZEPHYRUM;
    s32 minimi   = ZEPHYRUM;
    s32 j;

    per (j = ZEPHYRUM; j < CC; j++)
    {
        MuriConsilium  c;
        MuriPraecepta  p;
                Murus* m;
                  f64  x;
                  s32  h;
                  s32  i;

        _domum_parare(&c, &p);
        x = 5.0 + 9.0 * _sors(&semen);
        c.vertices[I].x = x;
        c.vertices[II].x = x + 1.4 * _sors(&semen);
        c.vertices[II].z = 4.0 + 6.0 * _sors(&semen);
        c.vertices[III].z = c.vertices[II].z + _sors(&semen);
        p.lapis.cellula = 0.7 + 0.6 * _sors(&semen);
        p.angulares.brevior = 0.55 + 0.4 * _sors(&semen);
        p.angulares.longior = p.angulares.brevior + _sors(&semen);
        p.ordines = XII;
        c.fenestrae_numerus = II;
        c.fenestrae[ZEPHYRUM].latitudo = 0.4 + 0.5 * _sors(&semen);
        c.fenestrae[ZEPHYRUM].s = 0.9 + (x - 1.8) * _sors(&semen);
        c.fenestrae[I].cursus = II;
        c.fenestrae[I].s = 0.45 + (x - 1.8) * _sors(&semen);
        m = muri_struere(contextus->piscina, &c, &p, _planum, NIHIL);
        si (!m)
        {
            fractae++;
            perge;
        }
        per (h = -m->basis; h < m->ordines; h++)
        {
            f64 patet   = 0.0;
            f64 minima  = 1e9;
            f64 maxima  = 0.0;
            f64 summa   = _ordinem_metiri(m, h, &minima, &maxima);
            s32 cursus  = m->locus[ZEPHYRUM][ZEPHYRUM].ordo_cursus;

            per (i = ZEPHYRUM; i < c.fenestrae_numerus; i++)
            {
                patet += h - cursus >= c.fenestrae[i].imum
                    && h - cursus <= c.fenestrae[i].summum
                    ? II * c.fenestrae[i].latitudo : 0.0;
            }
            rimae   += fabs(summa + patet - m->via->summa) > 1e-6;
            minimi  += minima < 0.3 * m->passus;
        }
    }
    imprimere("  domus %d, fractae %d, ordines cum rima %d, "
        "cum residuo %d\n", j, fractae, rimae, minimi);
    CREDO_AEQUALIS_S32 (fractae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (rimae, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (minimi, ZEPHYRUM);
}

/* estne punctum intra corpus? Corpus prisma verticale est: puncta
 * paria a supra visa polygonum contra horologium aut contra */
interior b32
_continet (
    constans MuriSolidum* s,
                     f64  x,
                     f64  z)
{
    s32 n      = s->puncta / II;
    s32 plus   = ZEPHYRUM;
    s32 minus  = ZEPHYRUM;
    s32 i;

    per (i = ZEPHYRUM; i < n; i++)
    {
        s32 j = (i + I) % n;
        f64 a = (s->x[j * II] - s->x[i * II]) * (z - s->z[i * II])
            - (s->z[j * II] - s->z[i * II]) * (x - s->x[i * II]);

        plus   += a > 0.0 ? I : ZEPHYRUM;
        minus  += a < 0.0 ? I : ZEPHYRUM;
    }
    redde plus == ZEPHYRUM || minus == ZEPHYRUM;
}

interior vacuum
_sectio_corpora (
    CredoContextus* contextus)
{
    MuriConsilium  c;
    MuriPraecepta  p;
            Murus* m;
              i32  semen   = 5u;
              s32  bini    = ZEPHYRUM;
              s32  vacui   = ZEPHYRUM;
              s32  extra   = ZEPHYRUM;
              s32  puncta  = ZEPHYRUM;
              s32  j;

    _domum_parare(&c, &p);
    c.fenestrae_numerus = ZEPHYRUM;
    m = muri_struere(contextus->piscina, &c, &p, _planum, NIHIL);
    CREDO_NECESSE (m != NIHIL);
    CREDO_GRADUS("punctum muri in corpore uno iacet, extra in nullo; "
        "etiam ad angulos");
    per (j = ZEPHYRUM; j < MMM; j++)
    {
        f64 x      = -2.0 + 16.0 * _sors(&semen);
        f64 z      = -2.0 + 12.0 * _sors(&semen);
        s32 h      = IV - m->basis + (j & I);
        f64 intus  = 1e9;
        s32 quot   = ZEPHYRUM;
        s32 k;
        s32 d;
        s32 i;

        per (i = ZEPHYRUM; i < m->via->numerus; i++)
        {
            constans MuriSegmentum* g = &m->via->segmenta[i];
                               f64  q;

            q      = -(x - g->p_x) * g->d_z + (z - g->p_z) * g->d_x;
            intus  = q < intus ? q : intus;
        }
        si (   fabs(intus) < 0.02 || fabs(intus - 0.2) < 0.02
            || fabs(intus - 0.8) < 0.02 || fabs(intus - 1.0) < 0.02)
        {
            perge;
        }
        puncta++;
        per (k = ZEPHYRUM; k < m->loci; k++)
        {
            MuriPars partes[MURI_PARTES_MAXIMAE];
                 s32 q = muri_cellula(m, h, k, ZEPHYRUM);
                 s32 n = m->status[q] == MURI_STANS
                     ? muri_lapidis_partes(m, q, partes,
                         MURI_PARTES_MAXIMAE) : ZEPHYRUM;

            per (i = ZEPHYRUM; i < n; i++)
            {
                per (d = ZEPHYRUM; d < MURI_STRATA; d++)
                {
                    MuriSolidum s;

                    quot += muri_partis_solidum(m, &partes[i], d, 0.0,
                        &s) && _continet(&s, x, z) ? I : ZEPHYRUM;
                }
            }
        }
        si (intus > 0.0 && intus < 1.0)
        {
            bini   += quot > I;
            vacui  += quot == ZEPHYRUM;
        }
        alioquin
        {
            extra  += quot > ZEPHYRUM;
        }
    }
    imprimere("  puncta %d: bina %d, vacua %d, extra murum %d\n",
        puncta, bini, vacui, extra);
    CREDO_VERUM (puncta > MM);
    CREDO_AEQUALIS_S32 (bini, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (vacui, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (extra, ZEPHYRUM);
}

/* corpus lapidis: partes omnes stratorum; FALSUM si nullum est */
interior b32
_lapidem_addere (
           CorporaMundus* mundus,
          constans Murus* m,
                     s32  cellula,
    CorporaCorporisGenus  genus,
        CorporaManubrium* corpus)
{
          MuriPars partes[MURI_PARTES_MAXIMAE];
      CorporaSitus situs;
    CorporaMateria materia = corpora_materia_ordinaria();
               s32 n = muri_lapidis_partes(m, cellula, partes,
                   MURI_PARTES_MAXIMAE);
               s32 i;
               s32 j;
               b32 est = FALSUM;

    situs.positio     = stereometria_vector(0.0f, 0.0f, 0.0f);
    situs.versio      = stereometria_quaternio_identitas();
    materia.frictio   = 0.65f;
    materia.densitas  = 2000.0f;
    per (i = ZEPHYRUM; i < n; i++)
    {
               MuriSolidum s;
        StereometriaVector puncta[MURI_SOLIDI_PUNCTA];
           CorporaConvexum convexum;
              CorporaForma forma;

        si (!muri_partis_solidum(m, &partes[i], cellula % MURI_STRATA,
            0.008, &s))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < s.puncta; j++)
        {
            puncta[j] = stereometria_vector((f32)s.x[j], (f32)s.y[j],
                (f32)s.z[j]);
        }
        si (corpora_convexum_struere(puncta, (i32)s.puncta, &convexum)
            != CORPORA_CONVEXUM_BONUM)
        {
            redde FALSUM;
        }
        si (!est)
        {
            *corpus  = corpora_addere(mundus, genus, &situs);
            est      = VERUM;
        }
        forma = corpora_forma_convexum(&convexum);
        si (!corpora_formam_addere(mundus, *corpus, &forma, NIHIL,
            &materia))
        {
            redde FALSUM;
        }
    }
    redde est;
}

interior vacuum
_sectio_cadit (
    CredoContextus* contextus)
{
     MuriConsilium  c;
     MuriPraecepta  p;
             Murus* m;
     CorporaMundus* mundus;
  CorporaCapacitas  capacitas = corpora_capacitas_ordinaria();
  CorporaManubrium  corpora[CC];
  CorporaManubrium  corpus;
      CorporaForma  solum;
   CorporaConvexum  tabula;
StereometriaVector  puncta[VIII];
      CorporaSitus  situs;
               s32  lapsae      = ZEPHYRUM;
               s32  stantes     = ZEPHYRUM;
               s32  remoti      = ZEPHYRUM;
               s32  descendunt  = ZEPHYRUM;
               s32  q;
               s32  d;
               s32  h;
               i32  digestum;

    CREDO_GRADUS("trabs cadit cum pes unus deest, et quod "
        "super ea est");
    _domum_parare(&c, &p);
    m = muri_struere(contextus->piscina, &c, &p, _planum, NIHIL);
    CREDO_NECESSE (m != NIHIL);
    CREDO_AEQUALIS_I32 (muri_sustinere(m), ZEPHYRUM);
    per (h = -m->basis; h <= V - m->basis; h++)
    {
        q = muri_dominus(m, 4.1 - 0.8, ((f64)(m->basis + h) + 0.5)
            * 0.5, ZEPHYRUM);
        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            m->status[q + d] = MURI_ABLATA;
        }
    }
    CREDO_VERUM (muri_sustinere(m) > ZEPHYRUM);
    q = muri_dominus(m, 4.1, 3.25, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (m->status[q], MURI_LAPSA);

    CREDO_GRADUS("angulo subruto lapides soluti corpora sua habent et "
        "cadunt; angulus adversus stat");
    c.fenestrae_numerus = ZEPHYRUM;
    p.ordines = X;
    m = muri_struere(contextus->piscina, &c, &p, _planum, NIHIL);
    capacitas.corpora = 1500u;
    capacitas.formae = 4000u;
    capacitas.convexa = 4000u;
    capacitas.tactus = 20000u;
    mundus = corpora_creare(contextus->piscina, &capacitas, NIHIL);
    CREDO_NECESSE (m != NIHIL && mundus != NIHIL);
    per (h = -m->basis; h < III - m->basis; h++)
    {
        f64 s;

        per (s = m->via->segmenta[II].s0 - 2.0;
             s < m->via->segmenta[II].s0 + 2.0; s += 0.2)
        {
            q = muri_dominus(m, s, ((f64)(m->basis + h) + 0.5) * 0.5,
                ZEPHYRUM);
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                m->status[q + d] = MURI_ABLATA;
            }
        }
    }
    (vacuum)muri_sustinere(m);
    situs.positio  = stereometria_vector(0.0f, 0.0f, 0.0f);
    situs.versio   = stereometria_quaternio_identitas();
    per (q = ZEPHYRUM; q < VIII; q++)
    {
        puncta[q] = stereometria_vector(q & I ? 40.0f : -40.0f,
            q & II ? 0.0f : -2.0f, q & IV ? 40.0f : -40.0f);
    }
    CREDO_NECESSE (corpora_convexum_struere(puncta, VIII, &tabula)
        == CORPORA_CONVEXUM_BONUM);
    solum   = corpora_forma_convexum(&tabula);
    corpus  = corpora_addere(mundus, CORPORA_FIXUM, &situs);
    CREDO_VERUM (corpora_formam_addere(mundus, corpus, &solum, NIHIL,
        NIHIL));
    per (q = ZEPHYRUM; q < muri_cellulae(m); q++)
    {
        si (m->status[q] == MURI_STANS)
        {
            stantes += _lapidem_addere(mundus, m, q, CORPORA_FIXUM,
                &corpus) ? I : ZEPHYRUM;
        }
        alioquin si (m->status[q] == MURI_LAPSA && lapsae < CC)
        {
            lapsae += _lapidem_addere(mundus, m, q, CORPORA_MOBILE,
                &corpora[lapsae]) ? I : ZEPHYRUM;
        }
    }
    q = muri_dominus(m, 0.1, 1.0, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (m->status[q], MURI_STANS);
    per (h = ZEPHYRUM; h < GRADUS; h++)
    {
        corpora_gradi(mundus, NIHIL);
    }
    per (q = ZEPHYRUM; q < lapsae; q++)
    {
        CorporaSitus s = corpora_situs(mundus, corpora[q]);

        descendunt  += s.positio.x * s.positio.x
            + s.positio.y * s.positio.y + s.positio.z * s.positio.z
            > 0.25f ? I : ZEPHYRUM;
        remoti      += fabs((f64)s.positio.x) > 30.0
            || fabs((f64)s.positio.z) > 30.0;
    }
    digestum = corpora_digestum(mundus);
    imprimere("  soluti %d, stantes %d, descendunt %d, longe %d, "
        "digestum %08x\n", lapsae, stantes, descendunt, remoti,
        digestum);
    CREDO_VERUM (lapsae > XXX && lapsae < CC);
    CREDO_VERUM (stantes > lapsae);
    CREDO_VERUM (descendunt * X > lapsae * VI);
    CREDO_AEQUALIS_S32 (remoti, ZEPHYRUM);
    CREDO_VERUM (corpora_sani(mundus));
    CREDO_AEQUALIS_I32 (digestum, DIGESTUM);
}

interior vacuum
_sectio_pravi (
    CredoContextus* contextus)
{
    MuriConsilium c;
    MuriPraecepta p;

    CREDO_GRADUS("brevior longiore longior aut minima recusatur");
    _domum_parare(&c, &p);
    p.angulares.brevior = 2.0;
    CREDO_VERUM (!muri_struere(contextus->piscina, &c, &p, _planum,
        NIHIL));
    p.angulares.brevior = 0.1;
    CREDO_VERUM (!muri_struere(contextus->piscina, &c, &p, _planum,
        NIHIL));
    p.angulares.brevior = BREVIOR;
    CREDO_VERUM (muri_struere(contextus->piscina, &c, &p, _planum,
        NIHIL) != NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ordines", _sectio_ordines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sortes", _sectio_sortes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "corpora", _sectio_corpora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cadit", _sectio_cadit, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pravi", _sectio_pravi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("muri_anguli", SECTIONES);
}
