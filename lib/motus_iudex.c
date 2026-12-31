/* motus_iudex.c - vide motus_iudex.h */

#include "motus_iudex.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* omnes praeter ultimum: centesimae altitudinis figurae */
#define OS_MUTATUM        1.0f
#define LAPSUS_MAXIMUS    5.0f
#define INFRA_MAXIMUM     2.0f
#define INTRA_MAXIMUM     2.5f
#define HIATUS_MAXIMUS    2.0f
#define SALTUS_VELOCITAS  1200.0f  /* per secundam: vicies suam
                                    * altitudinem */
#define SALTUS_RATIO      3.0f     /* contra quadra vicina */

nomen structura {
    constans MotusActa* acta;
           MotusVitium* vitia;
                   i32  capacitas;
                   i32  numerus;
                   s32  apertum;    /* vitium seriei currentis; -1 */
} Iudicium;

hic_manens constans character* constans GENERA[MOTUS_VITIORUM_GENERA]
    = {
    "limit", "stretch", "slide", "sink", "inside", "snap", "gap"
};

interior vacuum
_seriem_incipere (
    Iudicium* j)
{
    j->apertum = -I;
}

/* quadrum @k vitium habet; sequens sine hoc: _seriem_claudere */
interior vacuum
_notare (
    Iudicium* j,
         i32  genus,
         i32  quid,
         i32  latus,
         i32  in_quo,
         i32  k,
         f32  valor,
         f32  finis,
         f32  excessus)
{
    MotusVitium* v;

    si (j->apertum < ZEPHYRUM)
    {
        si (j->numerus >= j->capacitas)
        {
            redde;
        }
        j->apertum   = (s32)j->numerus++;
        v            = &j->vitia[j->apertum];
        v->genus     = genus;
        v->quid      = quid;
        v->latus     = latus;
        v->in_quo    = in_quo;
        v->ab        = k;
        v->pessimum  = k;
        v->valor     = valor;
        v->finis     = finis;
    }
    v      = &j->vitia[j->apertum];
    v->ad  = k;
    /* @excessus: quantum extra finem; signum valoris variat */
    si (excessus > (f32)fabs((f64)(v->valor - v->finis)))
    {
        v->pessimum  = k;
        v->valor     = valor;
        v->finis     = finis;
    }
}

interior f32
_centesima (
    constans Iudicium* j,
                  f32  v)
{
    redde v * 100.0f / j->acta->sceletus->altitudo;
}

interior vacuum
_fines_iudicare (
    Iudicium* j)
{
    i32 m;
    i32 l;
    i32 k;

    per (m = ZEPHYRUM; m < (i32)SCELETI_MENSURAE; m++)
    {
        constans SceletusFines* f = sceletus_fines(m);

        per (l = ZEPHYRUM; l < (f->lateris ? (i32)SCELETUS_LATERA
            : (i32)I); l++)
        {
            _seriem_incipere(j);
            per (k = ZEPHYRUM; k < j->acta->quadra; k++)
            {
                constans SceletusHabitus* h = &j->acta->habitus[k];
                                     f32  v = h->mensurae[l][m];

                si (h->valet[l][m] && v < f->minimum)
                {
                    _notare(j, MOTUS_VITIUM_FINIS, m, l, ZEPHYRUM, k, v,
                        f->minimum, f->minimum - v);
                }
                alioquin si (h->valet[l][m] && v > f->maximum)
                {
                    _notare(j, MOTUS_VITIUM_FINIS, m, l, ZEPHYRUM, k, v,
                        f->maximum, v - f->maximum);
                }
                alioquin
                {
                    _seriem_incipere(j);
                }
            }
        }
    }
}

/* os ab articulo ad articulum: longitudo quietis servatur */
interior vacuum
_ossa_iudicare (
    Iudicium* j)
{
    hic_manens constans i32 PARIA[][II] = {
        { SCELETUS_BRACCHIUM, SCELETUS_ANTEBRACCHIUM },
        { SCELETUS_ANTEBRACCHIUM, SCELETUS_MANUS },
        { SCELETUS_CRUS, SCELETUS_TIBIA },
        { SCELETUS_TIBIA, SCELETUS_PES }
    };
    constans Sceletus* s = j->acta->sceletus;
                  i32  p;
                  i32  l;
                  i32  k;

    per (p = ZEPHYRUM; p < IV; p++)
    {
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
                     i32  a = PARIA[p][ZEPHYRUM] + l;
                     i32  b = PARIA[p][I] + l;
                     f32  r;
            constans f32* x;
            constans f32* y;

            si (s->nodi[a] < ZEPHYRUM || s->nodi[b] < ZEPHYRUM)
            {
                perge;
            }
            x = s->quies[s->nodi[a]].e + XII;
            y = s->quies[s->nodi[b]].e + XII;
            r = stereometria_longitudo(stereometria_vector(
                x[ZEPHYRUM] - y[ZEPHYRUM], x[I] - y[I], x[II] - y[II]));
            _seriem_incipere(j);
            per (k = ZEPHYRUM; k < j->acta->quadra; k++)
            {
                constans SceletusHabitus* h = &j->acta->habitus[k];
                                     f32  v = _centesima(j,
                                         stereometria_longitudo(
                                         stereometria_subtrahere(
                                         h->loci[b], h->loci[a])) - r);

                si (fabs((f64)v) > (f64)OS_MUTATUM)
                {
                    _notare(j, MOTUS_VITIUM_OS, a, l, ZEPHYRUM, k, v,
                        0.0f, (f32)fabs((f64)v));
                }
                alioquin
                {
                    _seriem_incipere(j);
                }
            }
        }
    }
}

interior vacuum
_pedes_iudicare (
    Iudicium* j)
{
    constans MotusActa* a = j->acta;
                   i32  l;
                   i32  k;

    si (!(a->natura & MOTUS_SOLUM))
    {
        redde;
    }
    per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
    {
        si (a->sceletus->solearum[l] == ZEPHYRUM)
        {
            perge;
        }
        _seriem_incipere(j);
        per (k = ZEPHYRUM; k < a->quadra; k++)
        {
            f32 v = _centesima(j, a->tactus[k].lapsus[l]);

            si (v > LAPSUS_MAXIMUS)
            {
                _notare(j, MOTUS_VITIUM_LAPSUS, (i32)SCELETUS_PES + l,
                    l, ZEPHYRUM, k, v, LAPSUS_MAXIMUS, v
                        - LAPSUS_MAXIMUS);
            }
            alioquin
            {
                _seriem_incipere(j);
            }
        }
        _seriem_incipere(j);
        per (k = ZEPHYRUM; k < a->quadra; k++)
        {
            f32 v = -_centesima(j, a->habitus[k].imum[l]);

            si (v > INFRA_MAXIMUM)
            {
                _notare(j, MOTUS_VITIUM_INFRA, (i32)SCELETUS_PES + l, l,
                    ZEPHYRUM, k, v, INFRA_MAXIMUM, v - INFRA_MAXIMUM);
            }
            alioquin
            {
                _seriem_incipere(j);
            }
        }
    }
}

/* tria puncta: medium antebracchii, carpus, ultra carpum */
interior f32
_membrum_intra (
              constans Sceletus* s,
    constans StereometriaMatrix* m,
       constans SceletusHabitus* h,
                            i32  l,
                            i32  tonna)
{
    b32 cubitus = s->nodi[SCELETUS_ANTEBRACCHIUM + l] >= ZEPHYRUM;
    StereometriaVector a = h->loci[(cubitus
        ? (i32)SCELETUS_ANTEBRACCHIUM : (i32)SCELETUS_BRACCHIUM) + l];
    StereometriaVector b       = h->loci[(i32)SCELETUS_MANUS + l];
                   f32 summum  = -1.0e9f;
                   f32 pars;

    per (pars = cubitus ? 0.5f : 0.7f; pars < 1.2f; pars += 0.25f)
    {
        f32 v = sceletus_intra(s, m, tonna, stereometria_miscere(a, b,
            pars));

        summum = v > summum ? v : summum;
    }
    redde summum;
}

interior vacuum
_penetrationes_iudicare (
    Iudicium* j)
{
    constans Sceletus* s = j->acta->sceletus;
      SceletusHabitus  quies;
                  i32  t;
                  i32  l;
                  i32  k;

    sceletus_habitum_metiri(s, s->quies, &quies);
    per (t = (i32)SCELETUS_CORPUS; t <= (i32)SCELETUS_CAPUT; t++)
    {
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            f32 licet;

            si (s->nodi[SCELETUS_MANUS + l] < ZEPHYRUM)
            {
                perge;
            }
            /* quod iam in quiete vestem intrat vitium motus non est */
            licet = _centesima(j, _membrum_intra(s, s->quies, &quies, l,
                t));
            licet = (licet > 0.0f ? licet : 0.0f) + INTRA_MAXIMUM;
            _seriem_incipere(j);
            per (k = ZEPHYRUM; k < j->acta->quadra; k++)
            {
                f32 v = _centesima(j, _membrum_intra(s,
                    motus_acta_quadrum(j->acta, k),
                    &j->acta->habitus[k], l, t));

                si (v > licet)
                {
                    _notare(j, MOTUS_VITIUM_PERFORAT,
                        (i32)SCELETUS_MANUS + l, l, t, k, v, licet, v
                            - licet);
                }
                alioquin
                {
                    _seriem_incipere(j);
                }
            }
        }
    }
}

interior f32
_velocitas (
    constans Iudicium* j,
                  i32  os,
                  i32  k)
{
    redde _centesima(j, stereometria_longitudo(stereometria_subtrahere(
        j->acta->habitus[k + I].loci[os],
        j->acta->habitus[k].loci[os])))
        / j->acta->intervallum;
}

/* Ictus celeres boni sunt; saltus est quadrum UNUM quod vicina longe
 * excedit */
interior vacuum
_saltus_iudicare (
    Iudicium* j)
{
    i32 os;
    i32 k;

    per (os = ZEPHYRUM; os < (i32)SCELETI_OSSA; os++)
    {
        si (j->acta->sceletus->nodi[os] < ZEPHYRUM)
        {
            perge;
        }
        _seriem_incipere(j);
        per (k = I; k + II < j->acta->quadra; k++)
        {
            f32 v = _velocitas(j, os, k);
            f32 a = _velocitas(j, os, k - I);
            f32 b = _velocitas(j, os, k + I);

            a = a > b ? a : b;
            si (v > SALTUS_VELOCITAS && v > SALTUS_RATIO * a)
            {
                _notare(j, MOTUS_VITIUM_SALTUS, os, ZEPHYRUM, ZEPHYRUM,
                    k, v * j->acta->intervallum, 0.0f, v
                        * j->acta->intervallum);
            }
            alioquin
            {
                _seriem_incipere(j);
            }
        }
    }
}

interior vacuum
_hiatum_iudicare (
    Iudicium* j)
{
    constans MotusActa* a       = j->acta;
                   f32  summum  = 0.0f;
                   i32  pars    = ZEPHYRUM;
                   i32  os;

    si (!(a->natura & MOTUS_CIRCULUS) || a->quadra < II)
    {
        redde;
    }
    per (os = ZEPHYRUM; os < (i32)SCELETI_OSSA; os++)
    {
        f32 v = _centesima(j, stereometria_longitudo(
            stereometria_subtrahere(a->habitus[a->quadra - I].loci[os],
                a->habitus[ZEPHYRUM].loci[os])));

        si (a->sceletus->nodi[os] >= ZEPHYRUM && v > summum)
        {
            summum  = v;
            pars    = os;
        }
    }
    si (summum > HIATUS_MAXIMUS)
    {
        _seriem_incipere(j);
        _notare(j, MOTUS_VITIUM_HIATUS, pars, ZEPHYRUM, ZEPHYRUM,
            a->quadra - I, summum, HIATUS_MAXIMUS, summum
                - HIATUS_MAXIMUS);
    }
}

i32
motus_iudicare (
    constans MotusActa* acta,
           MotusVitium* vitia,
                   i32  capacitas)
{
    Iudicium j;

    memset(&j, ZEPHYRUM, magnitudo(j));
    j.acta       = acta;
    j.vitia      = vitia;
    j.capacitas  = capacitas;
    j.apertum    = -I;
    _fines_iudicare(&j);
    _ossa_iudicare(&j);
    _pedes_iudicare(&j);
    _penetrationes_iudicare(&j);
    _saltus_iudicare(&j);
    _hiatum_iudicare(&j);
    redde j.numerus;
}

constans character*
motus_vitii_genus (
    i32 genus)
{
    redde genus < (i32)MOTUS_VITIORUM_GENERA ? GENERA[genus] : NIHIL;
}

constans character*
motus_vitii_quid (
    constans MotusVitium* v,
               character* alveus,
                     i32  mensura)
{
    si (v->genus == (i32)MOTUS_VITIUM_FINIS)
    {
        constans SceletusFines* f = sceletus_fines(v->quid);

        snprintf(alveus, (memoriae_index)mensura, "%s%s", !f->lateris
            ? "" : v->latus ? "right " : "left ", f->titulus);
    }
    alioquin
    {
        snprintf(alveus, (memoriae_index)mensura, "%s",
            sceletus_os_anglice(v->quid));
    }
    redde alveus;
}

constans character*
motus_vitium_describere (
      constans MotusActa* acta,
    constans MotusVitium* v,
               character* alveus,
                     i32  mensura)
{
    character quid[LXIV];
    character tempus[LXIV];
          f64 valor = (f64)v->valor;

    (vacuum)motus_vitii_quid(v, quid, LXIV);
    snprintf(tempus, magnitudo(tempus), "%.2f-%.2f s, worst at %.2f",
        (f64)(acta->intervallum * (f32)v->ab), (f64)(acta->intervallum
            * (f32)v->ad), (f64)(acta->intervallum
                * (f32)v->pessimum));
    commutatio (v->genus)
    {
        casus MOTUS_VITIUM_FINIS:
            snprintf(alveus, (memoriae_index)mensura,
                "%s is %.0f degrees, limit %.0f (%s)", quid, valor,
                (f64)v->finis, tempus);
            frange;
        casus MOTUS_VITIUM_OS:
            snprintf(alveus, (memoriae_index)mensura,
                "%s changes length by %.1f%% of body height (%s)", quid,
                valor, tempus);
            frange;
        casus MOTUS_VITIUM_LAPSUS:
            snprintf(alveus, (memoriae_index)mensura,
                "%s slides %.1f%% of body height while standing (%s)",
                quid, valor, tempus);
            frange;
        casus MOTUS_VITIUM_INFRA:
            snprintf(alveus, (memoriae_index)mensura,
                "%s sinks %.1f%% of body height into the ground (%s)",
                quid, valor, tempus);
            frange;
        casus MOTUS_VITIUM_PERFORAT:
            snprintf(alveus, (memoriae_index)mensura,
                "%s goes %.1f%% of body height into the %s (%s)", quid,
                valor, sceletus_os_anglice(v->in_quo), tempus);
            frange;
        casus MOTUS_VITIUM_SALTUS:
            snprintf(alveus, (memoriae_index)mensura,
                "%s jumps %.1f%% of body height in one frame (%s)",
                quid, valor, tempus);
            frange;
        ordinarius:
            snprintf(alveus, (memoriae_index)mensura,
                "loop does not close: %s is %.1f%% of body height off",
                quid, valor);
            frange;
    }
    redde alveus;
}
