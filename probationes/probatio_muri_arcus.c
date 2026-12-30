/* probatio_muri_arcus.c - arcus muri: cunei, lapides secti, et quando
 * cadant */

#include "latina.h"
#include "credo.h"
#include "muri.h"
#include "muri_arcus.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define PI_NUMERUS  3.141592653589793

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

/* domus tofacea: lapides unitatem longi, dimidiam alti; in fronte
 * porta rotunda et fenestrae duae rotundae */
interior vacuum
_domum_parare (
    MuriConsilium* c,
    MuriPraecepta* p)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->clausus           = VERUM;
    c->vertices_numerus  = IV;
    c->vertices[I].x     = 14.0;
    c->vertices[II].x    = 14.0;
    c->vertices[II].z    = 9.0;
    c->vertices[III].z   = 9.0;
    c->arcus_numerus     = III;

    c->arcus[ZEPHYRUM].s           = 7.0;
    c->arcus[ZEPHYRUM].latitudo    = 1.5;
    c->arcus[ZEPHYRUM].imum        = -I;
    c->arcus[ZEPHYRUM].ortus       = VI;
    c->arcus[ZEPHYRUM].crassitudo  = 0.8;

    c->arcus[I].s           = 3.0;
    c->arcus[I].latitudo    = 0.6;
    c->arcus[I].imum        = XII;
    c->arcus[I].ortus       = XV;
    c->arcus[I].crassitudo  = 0.5;
    c->arcus[I].cunei       = VII;
    c->arcus[II]            = c->arcus[I];
    c->arcus[II].s          = 11.0;

    *p                = muri_praecepta_ordinaria();
    p->lapis.cellula  = 1.0;
    p->lapis.facies   = 1500;
    p->lapis.nucleus  = 900;
    p->ordo_altitudo  = 0.5;
    p->ordines        = XXIV;
    p->crassitudo     = 1.2;
    p->pinnae         = ZEPHYRUM;
    p->fasciae        = FALSUM;
    p->semen          = VII;
}

/* arcus super viam: murus brevis inter domos duas, quae pedes
 * fulciunt */
interior vacuum
_viam_parare (
    MuriConsilium* c,
    MuriPraecepta* p)
{
    _domum_parare(c, p);
    c->clausus                           = FALSUM;
    c->vertices_numerus                  = II;
    c->vertices[I].x                     = 5.2;
    c->vertices[I].z                     = 0.0;
    c->arcus_numerus                     = I;
    c->arcus[ZEPHYRUM].s                 = 2.6;
    c->arcus[ZEPHYRUM].latitudo          = 2.0;
    c->arcus[ZEPHYRUM].imum              = -II;
    c->arcus[ZEPHYRUM].ortus             = VIII;
    c->arcus[ZEPHYRUM].crassitudo        = 0.6;
    c->arcus[ZEPHYRUM].fultus[ZEPHYRUM]  = VERUM;
    c->arcus[ZEPHYRUM].fultus[I]         = VERUM;
    p->ordines                           = XVI;
    p->fines_recti                       = VERUM;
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

/* quot lapides strati exterioris punctum teneant, et quis ultimus */
interior s32
_tenentes (
    constans Murus* m,
               f64  s,
               f64  y,
               s32* quis)
{
    MuriPars partes[MURI_PARTES_MAXIMAE];
         s32 numerus = ZEPHYRUM;
         s32 c;
         s32 i;

    *quis = -I;
    per (c = ZEPHYRUM; c < muri_cellulae(m); c += MURI_STRATA)
    {
        s32 n;

        si (m->status[c] != MURI_STANS)
        {
            perge;
        }
        n = muri_lapidis_partes(m, c, partes, MURI_PARTES_MAXIMAE);
        per (i = ZEPHYRUM; i < n; i++)
        {
            si (_continet(&partes[i], s, y))
            {
                numerus++;
                *quis = c;
            }
        }
    }
    redde numerus;
}

interior f64
_area_stantium (
    constans Murus* m)
{
    MuriPars partes[MURI_PARTES_MAXIMAE];
         f64 summa = 0.0;
         s32 c;
         s32 i;

    per (c = ZEPHYRUM; c < muri_cellulae(m); c += MURI_STRATA)
    {
        s32 n = m->status[c] == MURI_STANS
            ? muri_lapidis_partes(m, c, partes, MURI_PARTES_MAXIMAE)
            : ZEPHYRUM;

        per (i = ZEPHYRUM; i < n; i++)
        {
            summa += muri_partis_area(&partes[i]);
        }
    }
    redde summa;
}

/* apertura: pes rectus et polygonum intra cuneos */
interior f64
_area_aperturae (
    constans MuriArcusPositus* a,
                          f64  imum)
{
    redde II * a->intus * (a->y - imum)
        + (f64)a->cunei * 0.5 * a->intus * a->intus
            * sin(PI_NUMERUS / (f64)a->cunei);
}

interior vacuum
_sectio_formae (
    CredoContextus* c)
{
    MuriConsilium  consilium;
    MuriPraecepta  praecepta;
            Murus* m;
              f64  expectata;
              s32  i;
              s32  casus_numerus;

    per (casus_numerus = ZEPHYRUM; casus_numerus < II; casus_numerus++)
    {
        s32 mali     = ZEPHYRUM;
        s32 discors  = ZEPHYRUM;
        s32 vacui    = ZEPHYRUM;

        si (casus_numerus == ZEPHYRUM)
        {
            _domum_parare(&consilium, &praecepta);
        }
        alioquin
        {
            _viam_parare(&consilium, &praecepta);
        }
        m = muri_struere(c->piscina, &consilium, &praecepta, _planum,
            NIHIL);
        CREDO_NECESSE_NON_NIHIL(m);

        CREDO_GRADUS("area lapidum et aperturarum muro aequa est");
        expectata = m->via->summa * 0.5 * (f64)praecepta.ordines;
        si (casus_numerus)
        {
            /* sub ortu nihil: domus ibi stant */
            expectata -= 2.0 * 0.6 * 4.0;
        }
        per (i = ZEPHYRUM; i < m->arcus_numerus; i++)
        {
            f64 imum = (f64)(m->basis + m->arcus[i].imum) * 0.5;

            expectata -= _area_aperturae(&m->arcus[i],
                imum < 0.0 ? 0.0 : imum);
        }
        CREDO_VERUM(fabs(_area_stantium(m) - expectata) < 1e-6);

        CREDO_GRADUS("quodque punctum lapis unus tenet, et dominus eum "
            "nominat");
        per (i = ZEPHYRUM; i < MMM; i++)
        {
            /* sine fortuito: gradus irrationales per frontem */
            f64 s = fmod((f64)i * 0.6180339887498949, 1.0)
                * (casus_numerus ? 5.2 : 13.0)
                + (casus_numerus ? 0.0 : 0.5);
            f64 y = fmod((f64)i * 0.7548776662466927, 1.0)
                * 0.5 * (f64)praecepta.ordines;
            s32 quis;
            s32 n        = _tenentes(m, s, y, &quis);
            s32 dominus  = muri_dominus(m, s, y, ZEPHYRUM);

            mali     += n > I ? I : ZEPHYRUM;
            vacui    += n == ZEPHYRUM ? I : ZEPHYRUM;
            discors  += quis != dominus ? I : ZEPHYRUM;
        }
        CREDO_AEQUALIS_S32(mali, ZEPHYRUM);
        CREDO_AEQUALIS_S32(discors, ZEPHYRUM);
        CREDO_VERUM(vacui > L);

        CREDO_GRADUS("lapis nullus minimus: residua cuneis dantur");
        per (i = ZEPHYRUM; i < m->loci * m->ordines * MURI_STRATA;
             i += MURI_STRATA)
        {
            MuriPars partes[MURI_PARTES_MAXIMAE];
                 f64 area = 0.0;
                 s32 n;
                 s32 j;

            si (m->status[i] != MURI_STANS)
            {
                perge;
            }
            n = muri_lapidis_partes(m, i, partes, MURI_PARTES_MAXIMAE);
            per (j = ZEPHYRUM; j < n; j++)
            {
                area += muri_partis_area(&partes[j]);
            }
            CREDO_VERUM(area > 0.34 * m->passus * 0.5
                || !m->clausus);
        }
    }
}

/* quot cunei arcus stent, in strato */
interior s32
_stantes (
    constans Murus* m,
               s32  arcus,
               s32  stratum)
{
    constans MuriArcusPositus* a        = &m->arcus[arcus];
                          s32  numerus  = ZEPHYRUM;
                          s32  i;

    per (i = ZEPHYRUM; i < a->cunei; i++)
    {
        si (m->status[muri_cuneus(m, a->primus + i, stratum)]
            == MURI_STANS)
        {
            numerus++;
        }
    }
    redde numerus;
}

interior Murus*
_novus (
    CredoContextus* c,
               b32  via)
{
    MuriConsilium consilium;
    MuriPraecepta praecepta;

    si (via)
    {
        _viam_parare(&consilium, &praecepta);
    }
    alioquin
    {
        _domum_parare(&consilium, &praecepta);
    }
    redde muri_struere(c->piscina, &consilium, &praecepta, _planum,
        NIHIL);
}

interior vacuum
_sectio_casus (
    CredoContextus* c)
{
    Murus* m = _novus(c, FALSUM);
      s32  n;
      s32  super;
      s32  d;

    CREDO_NECESSE_NON_NIHIL(m);
    n = m->arcus[ZEPHYRUM].cunei;

    imprimere("  cunei portae %d, fenestrae %d\n", n,
        m->arcus[I].cunei);
    CREDO_GRADUS("integer stat, et nihil structum est quod non stet");
    CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);
    per (d = ZEPHYRUM; d < MURI_STRATA; d++)
    {
        CREDO_AEQUALIS_S32(_stantes(m, ZEPHYRUM, d), n);
        CREDO_AEQUALIS_S32(_stantes(m, I, d), VII);
    }

    CREDO_GRADUS("clavis sublata: anulus cadit praeter imos, et murus "
        "super eum; strata altera et arcus alteri manent");
    super = muri_dominus(m, 7.0, 5.6, ZEPHYRUM);
    CREDO_AEQUALIS_S32(m->status[super], MURI_STANS);
    m->status[muri_cuneus(m, m->arcus[ZEPHYRUM].primus + n / II,
        ZEPHYRUM)] = MURI_ABLATA;
    CREDO_VERUM(muri_sustinere(m) > V);
    CREDO_AEQUALIS_S32(_stantes(m, ZEPHYRUM, ZEPHYRUM), II * (n / VI));
    CREDO_AEQUALIS_S32(_stantes(m, ZEPHYRUM, I), n);
    CREDO_AEQUALIS_S32(_stantes(m, I, ZEPHYRUM), VII);

    CREDO_GRADUS("pes unus sublatus: latus eius totum cadit, imi "
        "alterius manent");
    m = _novus(c, FALSUM);
    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_VERUM(m->arcus[ZEPHYRUM].pes[ZEPHYRUM] >= ZEPHYRUM);
    CREDO_AEQUALIS_S32(m->status[m->arcus[ZEPHYRUM].pes[ZEPHYRUM]],
        MURI_STANS);
    per (d = ZEPHYRUM; d < MURI_STRATA; d++)
    {
        m->status[m->arcus[ZEPHYRUM].pes[ZEPHYRUM] + d] = MURI_LAPSA;
    }
    (vacuum)muri_sustinere(m);
    per (d = ZEPHYRUM; d < MURI_STRATA; d++)
    {
        CREDO_AEQUALIS_S32(_stantes(m, ZEPHYRUM, d), n / VI);
        CREDO_AEQUALIS_S32(m->status[super + d], MURI_LAPSA);
    }
    CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);
}

interior vacuum
_sectio_via (
    CredoContextus* c)
{
    Murus* m = _novus(c, VERUM);
      s32  i;
      s32  stantes = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_GRADUS("inter domos: sine pilis suis stat");
    CREDO_AEQUALIS_S32(_stantes(m, ZEPHYRUM, I),
        m->arcus[ZEPHYRUM].cunei);
    CREDO_AEQUALIS_I32(muri_sustinere(m), ZEPHYRUM);

    CREDO_GRADUS("domus altera cadit: imi alterius soli manent");
    m->arcus[ZEPHYRUM].fultus[I] = FALSUM;
    CREDO_VERUM(muri_sustinere(m) > XX);
    CREDO_AEQUALIS_S32(_stantes(m, ZEPHYRUM, I),
        m->arcus[ZEPHYRUM].cunei / VI);
    per (i = m->arcus[ZEPHYRUM].cunei / VI;
         i < m->arcus[ZEPHYRUM].cunei; i++)
    {
        stantes += m->status[muri_cuneus(m, i, I)] == MURI_STANS ? I
            : ZEPHYRUM;
    }
    CREDO_AEQUALIS_S32(stantes, ZEPHYRUM);
}

interior vacuum
_sectio_aetates (
    CredoContextus* c)
{
        Murus* m = _novus(c, FALSUM);
        Murus* b = _novus(c, FALSUM);
    MuriSumma  nova;
    MuriSumma  vetus;
          f64  foris[C];
          f64  intus[C];
          s32  t;

    CREDO_NECESSE_NON_NIHIL(m);
    CREDO_NECESSE_NON_NIHIL(b);
    CREDO_NECESSE(muri_incipere(m) && muri_incipere(b));
    muri_numerare(m, &nova);
    per (t = I; t <= MURI_AETATES; t++)
    {
        CREDO_NECESSE(muri_aetatem_agere(m) && muri_aetatem_agere(b));
        CREDO_AEQUALIS_I32(muri_digestum(m), muri_digestum(b));
    }
    muri_numerare(m, &vetus);
    CREDO_VERUM(vetus.stantes < nova.stantes);
    CREDO_AEQUALIS_I32(vetus.stantes + vetus.lapsae + vetus.ablatae,
        nova.stantes);
    imprimere("  digestum aetatis ultimae 0x%08X, stantes %u/%u\n",
        muri_digestum(m), vetus.stantes, nova.stantes);
    CREDO_AEQUALIS_I32(muri_digestum(m), 0xB7376EADu);
    CREDO_NECESSE(m->loci <= C);
    CREDO_VERUM(muri_rudera(m, LV, foris, intus));
}

interior vacuum
_sectio_pravi (
    CredoContextus* c)
{
    MuriConsilium consilium;
    MuriConsilium prava;
    MuriPraecepta praecepta;

    _domum_parare(&consilium, &praecepta);
    CREDO_NON_NIHIL(muri_struere(c->piscina, &consilium, &praecepta,
        _planum, NIHIL));

    CREDO_GRADUS("cunei pares, cursus nullus, ortus infra imum");
    prava                 = consilium;
    prava.arcus[I].cunei  = VI;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
    prava                  = consilium;
    prava.arcus[I].cursus  = IV;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
    prava                 = consilium;
    prava.arcus[I].ortus  = prava.arcus[I].imum;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));

    CREDO_GRADUS("angulo nimis propinquus, angustior cellula, "
        "duo anuli contigui");
    prava             = consilium;
    prava.arcus[I].s  = 1.5;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
    prava                    = consilium;
    prava.arcus[I].latitudo  = 0.4;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
    prava                 = consilium;
    prava.arcus[I].imum   = I;
    prava.arcus[I].ortus  = IV;
    CREDO_NIHIL(muri_struere(c->piscina, &prava, &praecepta, _planum,
        NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "formae", _sectio_formae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "casus", _sectio_casus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "via", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aetates", _sectio_aetates, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pravi", _sectio_pravi, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("muri_arcus", SECTIONES);
}
