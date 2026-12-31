/* terrenum_tofus.c - vide terrenum_tofus.h */
#include "terrenum_tofus.h"
#include "fixus.h"
#include "mathematica.h"
#include "polyhedrum.h"
#include "solidum.h"
#include "terrenum.h"
#include "tofus.h"
#include <math.h>

#define GRADUS_IN_RADIANTES  0.01745329252

#define RIVUS_AREAE    701u
#define RIVUS_FLEXUS   709u
#define RIVUS_STRATI   719u
#define RIVUS_MOTUS    727u
#define RIVUS_EMINENTIAE   733u
#define RIVUS_RUINAE   739u
#define RIVUS_MOLIUM   743u
#define RIVUS_STRIAE   751u

/* STRUES: durum et molle post illud, unitates */
#define PERIODUS       9.0f
#define MOLLIS_CRASSUM 2.6f

/* craticula: gradus partem integram tesserae sit; ora ultra tesseram;
 * quam longe distantia a pariete quaeratur */
#define CELLA          0.4f
#define ORA            1.2f
#define LONGITUDO      4.2f

/* petra sub solo plano latet */
#define DEPRESSIO      0.25f
/* discrimen altitudinum intra RUPIS_RADIUM: infra nulla petra, supra
 * tota */
#define RUPIS_RADIUS   3.0f
#define RUPIS_INITIUM  2.6f
#define RUPIS_PLENA    4.6f

/* quantum foras a pariete soli */
#define FRONS_DURI     1.3f
/* quantum solidum infra solum recedat ubi petra vetatur */
#define VETITI_DEPRESSIO 3.0f
#define FRONS_MOLLIS   0.3f
#define CLIVUS_MOLLIS  0.7f
#define MOTUS_TRACTUS  0.5f
#define PARS_DELAPSA   0.18f
#define ORA_ROTUNDA    0.35f
#define PROFUNDUM_RIMAE 2.2f

/* RUINA: arena et moles */
#define ARENA_LATA     3.9f
#define ARENA_RUPES    3.6f
#define MOLIS_CELLA    3.2f

#define EXPOSITIO_DURI    0.36f
#define EXPOSITIO_MOLLIS  0.27f
#define SEPULTURA         0.2f

nomen structura {
    f32 motus;
    f32 distantia[II];   /* ab iunctura proxima, signata */
    f32 pendor[II];
    f32 hiatus[II];
} Columna;

nomen structura {
             constans TerrenumTofus* tofus;
        constans TerrenumTofiCampus* campus;
                            Solidum* s;
                                f32* petra;    /* sine ruina */
                                f32* rupes;    /* 0 .. 1 per columnam */
                                f32* solum;
                                f32* summa;    /* terra vicina */
                                f32* arena;    /* superficies */
                                f32  valores[TOFUS_PARAMETRA];
                                f32  cosinus;
                                f32  sinus;
} Opus;

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

interior f32
_absolutum (
    f32 v)
{
    redde v < 0.0f ? -v : v;
}

interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = _maior(0.0f, _minor(1.0f, (v - a) / (b - a)));

    redde t * t * (3.0f - 2.0f * t);
}

interior f32
_fortuna (
    s32 a,
    s32 b,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b, 0u),
        rivus, semen) / (f32)FIXUS_UNUM;
}

/* strepitus valoris lenis, 0 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 i = (s32)floor((f64)x);
    s32 k = (s32)floor((f64)z);
    f32 u = x - (f32)i;
    f32 v = z - (f32)k;
    f32 a = _fortuna(i, k, rivus, semen);
    f32 b = _fortuna(i + I, k, rivus, semen);
    f32 d = _fortuna(i, k + I, rivus, semen);
    f32 e = _fortuna(i + I, k + I, rivus, semen);

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    a += (b - a) * u;
    d += (e - d) * u;
    redde a + (d - a) * v;
}

/* idem in spatio */
interior f32
_strepitus_altus (
    f32 x,
    f32 y,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 j = (s32)floor((f64)y);
    f32 v = y - (f32)j;
    f32 a = _strepitus(x, z, rivus, fixus_dispersio((i32)j, semen, 0u));
    f32 b = _strepitus(x, z, rivus, fixus_dispersio((i32)(j + I), semen,
        0u));

    redde a + (b - a) * v * v * (3.0f - 2.0f * v);
}

TerrenumTofus
terrenum_tofus_ordinarius (
    i32 semen)
{
    TerrenumTofus t;

    t.semen          = semen;
    t.pars           = 0.5f;
    t.unda           = 170.0f;
    t.spatium        = 14.0f;
    t.ruina          = 0.6f;
    t.color          = TOFUS_COLOR_AUREUS;
    t.tabula         = NIHIL;
    t.tabulae_datum  = NIHIL;
    redde t;
}

f32
terrenum_tofus_confinium (
    constans TerrenumTofus* tofus,
        StereometriaVector  punctum)
{
    f32 unda = tofus->unda > 1.0f ? tofus->unda : 1.0f;
    f32 v;

    si (tofus->tabula)
    {
        redde tofus->tabula(tofus->tabulae_datum, punctum.x, punctum.z);
    }
    si (!(tofus->pars > 0.0f))
    {
        redde -unda;
    }
    si (tofus->pars >= 1.0f)
    {
        redde unda;
    }
    v = _strepitus(punctum.x / unda, punctum.z / unda, RIVUS_AREAE,
        tofus->semen);
    redde (v - 0.5f + (tofus->pars - 0.5f) * 0.8f) * unda * 0.8f
        + 2.4f * (_strepitus(punctum.x / 9.0f, punctum.z / 9.0f,
            RIVUS_FLEXUS, tofus->semen) - 0.5f);
}

/* imum strati: par ad periodum suam fere, impar MOLLIS infra par
 * sequens */
interior f32
_imum_strati (
    constans TerrenumTofus* t,
                       s32  k)
{
    s32 par = k & I ? k + I : k;
    f32 y   = ((f32)(par / II) + 0.35f * _fortuna(par, ZEPHYRUM,
        RIVUS_STRATI, t->semen)) * PERIODUS;

    redde k & I ? y - MOLLIS_CRASSUM * (0.8f + 0.6f * _fortuna(par, I,
        RIVUS_STRATI, t->semen)) : y;
}

s32
terrenum_tofus_stratum (
    constans TerrenumTofus* tofus,
                       f32  y,
                       f32* imum,
                       f32* summum)
{
    s32 k = (s32)floor((f64)(y / PERIODUS)) * II + III;

    si (!tofus)
    {
        redde ZEPHYRUM;
    }
    dum (_imum_strati(tofus, k) > y)
    {
        k--;
    }
    si (imum)
    {
        *imum = _imum_strati(tofus, k);
    }
    si (summum)
    {
        *summum = _imum_strati(tofus, k + I);
    }
    redde k;
}

interior f32
_altitudo (
    constans TerrenumTofiCampus* c,
                            f32  x,
                            f32  z)
{
             f32 finis = (f32)(c->n - I) - 0.001f;
             f32 fx = _maior(0.0f, _minor(finis, x - (f32)c->origo_x));
             f32 f_z = _maior(0.0f, _minor(finis, z
                 - (f32)c->origo_z));
             s32  i = (s32)fx;
             s32  k = (s32)f_z;
    constans f32* a = c->altitudines + k * c->n + i;

    redde terrenum_faciei_altitudo(a[ZEPHYRUM], a[I], a[c->n + I],
        a[c->n], fx - (f32)i, f_z - (f32)k, NIHIL, NIHIL);
}

interior f32
_vetitum (
    constans TerrenumTofiCampus* c,
                            f32  x,
                            f32  z)
{
    TerrenumTofiCampus vetita = *c;

    vetita.altitudines = c->vetita;
    redde _altitudo(&vetita, x, z);
}

/* solum altissimum (signum 1) aut infimum (-1) intra radium */
interior f32
_circa (
    constans TerrenumTofiCampus* c,
                            f32  x,
                            f32  z,
                            f32  radius,
                            f32  signum)
{
    hic_manens constans f32 CIRCULUS[VIII][II] = {
        { 1.0f, 0.0f }, { 0.707f, 0.707f }, { 0.0f, 1.0f },
        { -0.707f, 0.707f }, { -1.0f, 0.0f }, { -0.707f, -0.707f },
        { 0.0f, -1.0f }, { 0.707f, -0.707f }
    };
    f32 maxima = signum * _altitudo(c, x, z);
    s32 k;

    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 r = k < VIII ? radius : radius * 0.5f;
        f32 h = signum * _altitudo(c,
            x + CIRCULUS[k & VII][ZEPHYRUM] * r,
            z + CIRCULUS[k & VII][I] * r);

        maxima = _maior(maxima, h);
    }
    redde signum * maxima;
}

/* segmentum limitis: distantiam punctorum plani circa minuit */
interior vacuum
_segmentum_ponere (
             f32* planum,
             s32  n,
    constans f32  a[II],
    constans f32  b[II])
{
    f32 radius  = LONGITUDO / CELLA;
    s32 i0 = (s32)_maior(0.0f, _minor(a[ZEPHYRUM], b[ZEPHYRUM])
        - radius);
    s32 k0 = (s32)_maior(0.0f, _minor(a[I], b[I]) - radius);
    s32 i1 = (s32)_minor((f32)(n - I), _maior(a[ZEPHYRUM], b[ZEPHYRUM])
        + radius);
    s32 k1 = (s32)_minor((f32)(n - I), _maior(a[I], b[I]) + radius);
    f32 dx = b[ZEPHYRUM] - a[ZEPHYRUM];
    f32 d_z = b[I] - a[I];
    f32 quadratum = dx * dx + d_z * d_z;
    s32 i;
    s32 k;

    per (k = k0; k <= k1; k++)
    {
        per (i = i0; i <= i1; i++)
        {
            f32 px   = (f32)i - a[ZEPHYRUM];
            f32 p_z  = (f32)k - a[I];
            f32 t  = quadratum > 0.0f ? _maior(0.0f, _minor(1.0f,
                (px * dx + p_z * d_z) / quadratum)) : 0.0f;
            f32 d;

            px   -= t * dx;
            p_z  -= t * d_z;
            d    = px * px + p_z * p_z;
            si (d < planum[k * n + i])
            {
                planum[k * n + i] = d;
            }
        }
    }
}

/*
 * distantia signata cuiusque puncti plani a terra quae supra y surgit
 * (negativa intra eam), in unitatibus, ad LONGITUDINEM coacta
 */
interior vacuum
_planum_metiri (
    constans f32* alta,     /* n x n, solum depressum */
             s32  n,
             f32  y,
             f32* planum)
{
    /* quadratum per diagonalem in duo triangula: limes sine ambiguo */
    hic_manens constans s32 TRIGONA[II][III] = {
        { 0, 1, 3 }, { 0, 3, 2 }
    };
    s32 i;
    s32 k;
    s32 t;

    per (i = ZEPHYRUM; i < n * n; i++)
    {
        planum[i] = LONGITUDO * LONGITUDO / (CELLA * CELLA);
    }
    per (k = ZEPHYRUM; k + I < n; k++)
    {
        per (i = ZEPHYRUM; i + I < n; i++)
        {
            f32 h[IV];
            i32 supra = ZEPHYRUM;

            per (t = ZEPHYRUM; t < IV; t++)
            {
                h[t]   = alta[(k + (t >> I)) * n + i + (t & I)] - y;
                supra  += h[t] > 0.0f ? I : ZEPHYRUM;
            }
            si (supra == ZEPHYRUM || supra == IV)
            {
                perge;
            }
            per (t = ZEPHYRUM; t < II; t++)
            {
                f32 p[III][II];
                s32 numerus = ZEPHYRUM;
                s32 e;

                per (e = ZEPHYRUM; e < III; e++)
                {
                    s32 a = TRIGONA[t][e];
                    s32 b = TRIGONA[t][(e + I) % III];
                    f32 pars;

                    si ((h[a] > 0.0f) == (h[b] > 0.0f))
                    {
                        perge;
                    }
                    pars = h[a] / (h[a] - h[b]);
                    p[numerus][ZEPHYRUM] = (f32)(i + (a & I))
                        + pars * (f32)((b & I) - (a & I));
                    p[numerus][I] = (f32)(k + (a >> I))
                        + pars * (f32)((b >> I) - (a >> I));
                    numerus++;
                }
                si (numerus == II)
                {
                    _segmentum_ponere(planum, n, p[ZEPHYRUM], p[I]);
                }
            }
        }
    }
    per (i = ZEPHYRUM; i < n * n; i++)
    {
        f32 d = (f32)sqrt((f64)planum[i]) * CELLA;

        planum[i] = alta[i] > y ? -d : d;
    }
}

/* iuncturae ordinis unius prope locum: proxima, et index tractus */
interior s32
_iuncturam_proximam (
    constans Opus* o,
              s32  stratum,
              f32  locus,
              s32  ordo,
          Columna* c)
{
    f32 spatium  = tofus_unitates(o->valores[TOFUS_SPATIUM]);
    s32 medius   = (s32)floor((f64)(locus / spatium));
    s32 tractus  = medius - III;
    f32 optima   = LONGITUDO * 10.0f;
    s32 k;

    c->distantia[ordo]  = optima;
    c->pendor[ordo]     = 0.0f;
    c->hiatus[ordo]     = 0.0f;
    per (k = medius - III; k <= medius + III; k++)
    {
        TofusIunctura j;
                  f32 d;

        (vacuum)tofus_iuncturam_quaerere(o->valores, stratum, k, &j);
        d = locus - j.locus;
        si (d >= 0.0f)
        {
            tractus = k;
        }
        si (j.hiatus > 0.0f && _absolutum(d) < optima)
        {
            optima              = _absolutum(d);
            c->distantia[ordo]  = d;
            c->pendor[ordo]     = j.inclinatio;
            c->hiatus[ordo]     = j.hiatus;
        }
    }
    redde tractus;
}

/* strati duri columna una: tractus eius quantum foras stet, rimae */
interior vacuum
_columnam_parare (
    constans Opus* o,
              s32  stratum,
              f32  x,
              f32  z,
          Columna* c)
{
    f32 u = x * o->cosinus + z * o->sinus;
    f32 v = z * o->cosinus - x * o->sinus;
    s32 a = _iuncturam_proximam(o, stratum, u, ZEPHYRUM, c);
    s32 b = _iuncturam_proximam(o, stratum + M, v, I, c);
    i32 semen = fixus_dispersio((i32)stratum, o->tofus->semen,
        RIVUS_MOTUS);

    c->motus = MOTUS_TRACTUS * (2.0f * _fortuna(a, b, ZEPHYRUM, semen)
        - 1.0f);
    /* lamina antica iam cecidit */
    si (_fortuna(a, b, I, semen) < PARS_DELAPSA)
    {
        c->motus -= 0.9f;
    }
}

/* maximum duorum cum acie rotunda */
interior f32
_acies (
    f32 a,
    f32 b,
    f32 radius)
{
    f32 u = a + radius;
    f32 v = b + radius;

    si (u > 0.0f && v > 0.0f)
    {
        redde (f32)sqrt((f64)(u * u + v * v)) - radius;
    }
    redde _maior(a, b);
}

/* petra in puncto. @d: distantia a terra ad hanc altitudinem;
 * @columnae: duri inferioris et superioris (stratum par ipsum aut
 * vicina mollis) */
interior f32
_petram_metiri (
        constans Opus* o,
     constans Columna* columnae[II],
         constans f32  fines[II][II],
                  f32  rupes,
                  f32  x,
                  f32  y,
                  f32  z,
                  f32  d)
{
    f32 frons;
    f32 eminens;
    f32 f;
    s32 k;

    /* longe a superficie: subtilitas nihil mutat */
    si (d > FRONS_DURI + 1.8f)
    {
        redde d - FRONS_DURI;
    }
    si (d < -PROFUNDUM_RIMAE - 1.5f)
    {
        redde d;
    }
    eminens = _strepitus_altus(x / 3.1f, y / 3.7f, z / 3.1f,
        RIVUS_EMINENTIAE, o->tofus->semen) - 0.5f;
    /* mollis: clivus a summo suo deorsum prodit */
    frons = FRONS_MOLLIS + CLIVUS_MOLLIS * _maior(0.0f, _minor(1.0f,
        (fines[I][ZEPHYRUM] - y) / MOLLIS_CRASSUM)) + 0.35f * eminens;
    f = d - (rupes * frons - (1.0f - rupes) * 0.8f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        constans Columna* c = columnae[k];
                     f32  medium = 0.5f * (fines[k][ZEPHYRUM]
                         + fines[k][I]);
                     f32 alta_dimidia = 0.5f * (fines[k][I]
                         - fines[k][ZEPHYRUM]);
                     f32 paries;
                     f32 extra = _absolutum(y - medium) - alta_dimidia;
                     s32 a;

        si (extra > 1.5f)
        {
            perge;
        }
        frons   = FRONS_DURI + c->motus + 0.8f * eminens;
        frons   = rupes * frons - (1.0f - rupes) * 0.8f;
        paries  = _acies(d - frons, extra, ORA_ROTUNDA);
        per (a = ZEPHYRUM; a < II; a++)
        {
            f32 latitudo = c->hiatus[a] * 0.5f * (1.0f
                - (frons - d) / PROFUNDUM_RIMAE);

            si (c->hiatus[a] > 0.0f && latitudo > 0.0f)
            {
                paries = _maior(paries, latitudo + 0.08f - _absolutum(
                    c->distantia[a] - c->pendor[a] * (y - medium)));
            }
        }
        f = _minor(f, paries);
    }
    redde f;
}

/* PETRA: per altitudines planum distantiae, deinde columnae */
interior b32
_petram_sculpere (
       Opus* o,
    Piscina* labor)
{
     Solidum* s      = o->s;
         s32  ultra  = (s32)(LONGITUDO / CELLA) + I;
         s32  n      = s->lata + II * ultra;
         s32  prior  = -M * M;
     Columna* columnae[II];
         f32* alta;
         f32* planum;
         f32  fines[II][II];
         s32  i;
         s32  j;
         s32  k;

    alta = (f32*)piscina_allocare(labor, (memoriae_index)n
        * (memoriae_index)n * magnitudo(f32));
    planum = (f32*)piscina_allocare(labor, (memoriae_index)n
        * (memoriae_index)n * magnitudo(f32));
    per (k = ZEPHYRUM; k < II; k++)
    {
        columnae[k] = (Columna*)piscina_allocare(labor,
            (memoriae_index)s->lata * (memoriae_index)s->longa
            * magnitudo(Columna));
        si (!columnae[k])
        {
            redde FALSUM;
        }
    }
    si (!alta || !planum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        per (i = ZEPHYRUM; i < n; i++)
        {
            alta[k * n + i] = _altitudo(o->campus,
                s->origo.x + (f32)(i - ultra) * CELLA,
                s->origo.z + (f32)(k - ultra) * CELLA) - DEPRESSIO;
        }
    }
    per (j = ZEPHYRUM; j < s->alta; j++)
    {
        f32 y        = s->origo.y + (f32)j * CELLA;
        s32 stratum  = terrenum_tofus_stratum(o->tofus, y, NIHIL,
            NIHIL);
        s32 infra    = stratum & I ? stratum - I : stratum;

        /* mollis inter duo dura; durum ipsum et superius */
        si (infra != prior)
        {
            per (k = ZEPHYRUM; k < II; k++)
            {
                fines[k][ZEPHYRUM]  = _imum_strati(o->tofus, infra
                    + II * k);
                fines[k][I]         = _imum_strati(o->tofus, infra
                    + II * k + I);
                per (i = ZEPHYRUM; i < s->lata * s->longa; i++)
                {
                    si (o->rupes[i] > 0.0f)
                    {
                        _columnam_parare(o, infra + II * k, s->origo.x
                            + (f32)(i % s->lata) * CELLA, s->origo.z
                            + (f32)(i / s->lata) * CELLA,
                            &columnae[k][i]);
                    }
                }
            }
            prior = infra;
        }
        _planum_metiri(alta, n, y, planum);
        per (k = ZEPHYRUM; k < s->longa; k++)
        {
            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                             s32  index = k * s->lata + i;
                             f32  d;
                constans Columna* binae[II];

                d                = planum[(k + ultra) * n + i + ultra];
                binae[ZEPHYRUM]  = &columnae[ZEPHYRUM][index];
                binae[I]         = &columnae[I][index];
                /* petra terram vicinam altissimam non superat */
                o->petra[(k * s->alta + j) * s->lata + i] = _maior(y
                    - o->summa[index], o->rupes[index] > 0.0f
                    ? _petram_metiri(o, binae, (constans f32 (*)[II])
                        fines, o->rupes[index], s->origo.x + (f32)i
                        * CELLA, y, s->origo.z + (f32)k * CELLA, d)
                    : d + 0.8f);
                /* arena: distantia parietis duabus unitatibus supra
                 * solum */
                si (_absolutum(y - o->solum[index] - ARENA_RUPES * 0.6f)
                    <= 0.5f * CELLA)
                {
                    o->arena[index] = d;
                }
            }
        }
    }
    redde VERUM;
}

/* ARENA: ex distantia parietis altitudinem clivi facere */
interior vacuum
_arenam_struere (
    Opus* o)
{
    Solidum* s = o->s;
        s32  i;

    per (i = ZEPHYRUM; i < s->lata * s->longa; i++)
    {
        f32 x = s->origo.x + (f32)(i % s->lata) * CELLA;
        f32 z = s->origo.z + (f32)(i / s->lata) * CELLA;
        f32 vis   = o->tofus->ruina * (0.5f + _strepitus(x / 11.0f,
            z / 11.0f, RIVUS_RUINAE, o->tofus->semen));
        f32 lata  = _minor(ARENA_LATA, 1.2f + 4.0f * vis);
        f32 d     = _maior(0.0f, o->arena[i]);
        f32 q     = _maior(0.0f, 1.0f - d / lata);
        f32 rupes = _gradatio(ARENA_RUPES, ARENA_RUPES + 2.0f,
            _circa(o->campus, x, z, LONGITUDO, 1.0f) - o->solum[i]);

        /* clivus concavus; ora sub solum it */
        o->arena[i] = o->solum[i] - DEPRESSIO + rupes * vis
            * (2.9f * q * (0.45f + 0.55f * q)
                + 0.25f * (_strepitus(x / 1.7f, z / 1.7f,
                    RIVUS_RUINAE + I, o->tofus->semen) - 0.3f)
                * _minor(1.0f, q * 4.0f));
    }
}

/* moles una delapsa: capsa inclinata, in humo sepulta */
interior vacuum
_molem_addere (
                  Opus* o,
    StereometriaVector  medium,
          constans f32  dimidia[III],
          constans f32* fortunae)
{
    PolyhedrumPlanum plana[VI];
                 f64 sg;
                 f64 cg;
                 f32 radius = dimidia[ZEPHYRUM] + dimidia[I]
                     + dimidia[II];
                   f32 nx   = (fortunae[ZEPHYRUM] - 0.5f) * 0.7f;
                   f32 n_z  = (fortunae[I] - 0.5f) * 0.7f;
    StereometriaVector axes[III];
    StereometriaVector margo;
                   s32 k;

    mathematica_sinus_cosinus((f64)fortunae[II] * 6.2831853, &sg, &cg);
    axes[I] = stereometria_normalizare(stereometria_vector(nx, 1.0f,
        n_z));
    axes[ZEPHYRUM] = stereometria_normalizare(stereometria_crux(axes[I],
        stereometria_vector((f32)cg, 0.0f, (f32)sg)));
    axes[II] = stereometria_crux(axes[ZEPHYRUM], axes[I]);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 signum = k & I ? 1.0f : -1.0f;

        /* facies paulum obliquae: fractura quadrata numquam est */
        plana[k].normalis = stereometria_normalizare(
            stereometria_addere(stereometria_scalare(axes[k / II],
                signum), stereometria_scalare(axes[(k / II + I) % III],
                    0.35f * (fortunae[III + k] - 0.5f))));
        plana[k].distantia = stereometria_productum(plana[k].normalis,
            medium) + dimidia[k / II];
    }
    margo = stereometria_vector(radius + CELLA * 2.0f, radius
        + CELLA * 2.0f, radius + CELLA * 2.0f);
    solidum_addere_in_capsa(o->s, plana, VI, stereometria_subtrahere(
        medium, margo), stereometria_addere(medium, margo));
}

interior vacuum
_moles_spargere (
                         Opus* o,
    constans TerrenumApertura* aperturae,
                          i32  aperturarum)
{
    Solidum* s      = o->s;
        i32  semen  = o->tofus->semen;
        f32  lata   = (f32)(s->lata - I) * CELLA;
        s32  a0     = (s32)floor((f64)((s->origo.x - 2.0f)
            / MOLIS_CELLA));
        s32 b0     = (s32)floor((f64)((s->origo.z - 2.0f)
            / MOLIS_CELLA));
        s32 n      = (s32)((lata + 4.0f) / MOLIS_CELLA) + II;
        s32 i;

    per (i = ZEPHYRUM; i < n * n; i++)
    {
        s32 a = a0 + i % n;
        s32 b = b0 + i / n;
        f32 x = ((f32)a + _fortuna(a, b, RIVUS_MOLIUM, semen))
            * MOLIS_CELLA;
        f32 z = ((f32)b + _fortuna(a, b, RIVUS_MOLIUM + I, semen))
            * MOLIS_CELLA;
        f32 solum  = _altitudo(o->campus, x, z);
        f32 vis    = o->tofus->ruina * (0.5f + _strepitus(x / 11.0f,
            z / 11.0f, RIVUS_RUINAE, semen));
        f32 dimidia[III];
        f32 fortunae[IX];
        f32 magna;
        s32 k;

        si (   _circa(o->campus, x, z, 5.0f, 1.0f) - solum < 5.0f
            || _circa(o->campus, x, z, 1.4f, 1.0f) - solum > 1.6f
            || solum - _circa(o->campus, x, z, 1.2f, -1.0f) > 1.0f
            || _fortuna(a, b, RIVUS_MOLIUM + II, semen) > 0.6f * vis
            || terrenum_tofus_confinium(o->tofus, stereometria_vector(x,
                   solum, z)) < 1.0f)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < IX; k++)
        {
            fortunae[k] = _fortuna(a, b, RIVUS_MOLIUM + X + (i32)k,
                semen);
        }
        /* multae parvae, paucae magnae */
        magna = _fortuna(a, b, RIVUS_MOLIUM + III, semen);
        magna = 0.5f + 0.85f * magna * magna;
        /* moles iuxta viam ostii iacens in eam porrigeretur */
        si (terrenum_aperturarum_altitudo(aperturae, aperturarum, x, z)
            > -magna * 1.4f)
        {
            perge;
        }
        dimidia[ZEPHYRUM]  = magna * (0.9f + 0.5f * fortunae[III]);
        dimidia[I]         = magna * (0.6f + 0.35f * fortunae[IV]);
        dimidia[II]        = magna * (0.8f + 0.35f * fortunae[V]);
        _molem_addere(o, stereometria_vector(x, solum + 0.45f
            * dimidia[I] + 0.25f * vis, z), dimidia, fortunae);
    }
}

/* ubi petra vetatur nec arena nec moles manet: aliter solum ipsum
 * tenuiter tegerent et cum eo micarent */
interior vacuum
_vetita_tollere (
    Opus* o)
{
    Solidum* s = o->s;
        s32  i;
        s32  j;
        s32  k;

    per (k = ZEPHYRUM; o->campus->vetita && k < s->longa; k++)
    {
        per (i = ZEPHYRUM; i < s->lata; i++)
        {
            f32 vetitum = _vetitum(o->campus, s->origo.x + (f32)i
                * CELLA, s->origo.z + (f32)k * CELLA);

            per (j = ZEPHYRUM; vetitum > 0.0f && j < s->alta; j++)
            {
                s->valores[(k * s->alta + j) * s->lata + i] += vetitum
                    * VETITI_DEPRESSIO;
            }
        }
    }
}

/* viae ostiorum: columnae totae vacuae, ad marginem praecisae */
interior vacuum
_vias_aperire (
                      Solidum* s,
    constans TerrenumApertura* aperturae,
                          i32  aperturarum)
{
    s32 i;
    s32 j;
    s32 k;

    si (!aperturae || aperturarum == ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        per (i = ZEPHYRUM; i < s->lata; i++)
        {
            f32 apertum = terrenum_aperturarum_altitudo(aperturae,
                aperturarum, s->origo.x + (f32)i * CELLA,
                s->origo.z + (f32)k * CELLA)
                + TERRENUM_APERTURAE_LAXITAS;

            per (j = ZEPHYRUM; j < s->alta; j++)
            {
                f32* valor = &s->valores[(k * s->alta + j) * s->lata
                    + i];

                *valor = apertum > *valor ? apertum : *valor;
            }
        }
    }
}

/* valor campi alterius in eadem craticula */
interior f32
_petram_legere (
           constans Opus* o,
      StereometriaVector  p)
{
    Solidum s = *o->s;

    s.valores = o->petra;
    redde solidum_legere(&s, p);
}

interior f32
_columnam_legere (
           constans Opus* o,
            constans f32* columnae,
      StereometriaVector  p)
{
    constans Solidum* s = o->s;
                 s32  i = fixus_coge((s32)((p.x - s->origo.x) / CELLA
                     + 0.5f), ZEPHYRUM, s->lata - I);
                 s32 k = fixus_coge((s32)((p.z - s->origo.z) / CELLA
                     + 0.5f), ZEPHYRUM, s->longa - I);

    redde columnae[k * s->lata + i];
}

/* quanta pars caeli e loco videatur; foras ex ipso solido */
interior f32
_aperturam (
      constans Solidum* s,
    StereometriaVector  p)
{
    /* sursum, foras, secundum faciem */
    hic_manens constans f32 RADII[V][III] = {
        { 0.94f, 0.34f, 0.0f }, { 0.7f, 0.7f, 0.0f },
        { 0.5f, 0.7f, 0.5f }, { 0.5f, 0.7f, -0.5f },
        { 0.2f, 0.98f, 0.0f }
    };
    hic_manens constans f32 GRADUS_RADII[V] = {
        0.5f, 1.0f, 1.8f, 2.8f, 4.0f
    };
    f32 h       = 2.0f * s->gradus;
    f32 aperti  = 0.0f;
    f32 fx = solidum_legere(s, stereometria_vector(p.x + h, p.y, p.z))
        - solidum_legere(s, stereometria_vector(p.x - h, p.y, p.z));
    f32 f_z = solidum_legere(s, stereometria_vector(p.x, p.y, p.z + h))
        - solidum_legere(s, stereometria_vector(p.x, p.y, p.z - h));
    f32 longum = (f32)sqrt((f64)(fx * fx + f_z * f_z));
    i32 a;
    i32 k;

    longum  = longum > 0.001f ? longum : 1.0f;
    fx      = fx / longum;
    f_z     = f_z / longum;
    per (a = ZEPHYRUM; a < V; a++)
    {
        f32 pars = 1.0f;

        per (k = ZEPHYRUM; k < V; k++)
        {
            f32 t         = GRADUS_RADII[k];
            f32 foras     = RADII[a][I] * t + s->gradus;
            f32 secundum  = RADII[a][II] * t;

            si (solidum_legere(s, stereometria_vector(
                p.x + fx * foras - f_z * secundum,
                p.y + RADII[a][ZEPHYRUM] * t,
                p.z + f_z * foras + fx * secundum)) < 0.0f)
            {
                pars = t / 5.0f;
                frange;
            }
        }
        aperti += pars / 5.0f;
    }
    redde aperti;
}

/* striae a labro rupis: planum strepitus in pariete recto lineas
 * erectas facit (8.1.3) */
interior f32
_striam (
           constans Opus* o,
      StereometriaVector  p)
{
    i32 semen      = o->tofus->semen;
    f32 locus      = _strepitus(p.x / 1.5f, p.z / 1.5f, RIVUS_STRIAE,
        semen);
    f32 descensus  = _circa(o->campus, p.x, p.z, 2.4f, 1.0f) - p.y;
    f32 longa      = 5.0f + 9.0f * _strepitus(p.x / 4.0f, p.z / 4.0f,
        RIVUS_STRIAE + I, semen);

    redde _gradatio(0.62f, 0.92f, locus) * (0.45f + 0.55f
        * _strepitus(p.x / 6.0f, p.z / 6.0f, RIVUS_STRIAE + II, semen))
        * (1.0f - _gradatio(0.3f, 1.0f,
        descensus / longa));
}

interior i8
_genus_triangulo (
           constans Opus* o,
      StereometriaVector  medium)
{
    f32 petra = _petram_legere(o, medium);
    f32 arena = medium.y - _columnam_legere(o, o->arena, medium);
    /* moles delapsa neque petrae neque arenae superficies est */
    si (petra > 0.25f && arena > 0.25f)
    {
        redde TERRENUM_TOFUS_DURUS;
    }
    si (arena < petra)
    {
        redde TERRENUM_TOFUS_ARENA;
    }
    si (!(terrenum_tofus_stratum(o->tofus, medium.y, NIHIL, NIHIL) & I))
    {
        redde TERRENUM_TOFUS_DURUS;
    }
    redde _aperturam(o->s, medium) < 0.8f ? TERRENUM_TOFUS_UMBRA
        : TERRENUM_TOFUS_MOLLIS;
}

interior vacuum
_pondera (
           constans Opus* o,
      StereometriaVector  p,
                      i8  genus,
                     f32* pondera)
{
    f32 v = _maior(0.0f, _minor(1.0f, 0.12f + 0.9f * _aperturam(o->s,
        p)));
    f32 altum = p.y - _columnam_legere(o, o->arena, p);

    si (genus == TERRENUM_TOFUS_DURUS)
    {
        v *= EXPOSITIO_DURI * (1.0f - 0.6f * _striam(o, p));
    }
    alioquin
    {
        v *= EXPOSITIO_MOLLIS;
    }
    si (genus != TERRENUM_TOFUS_ARENA)
    {
        /* pes umidus (8.1.4) */
        v *= 1.0f - 0.4f * (1.0f - _gradatio(0.1f, 2.2f, altum));
    }
    pondera[ZEPHYRUM]  = v;
    pondera[I]         = 0.0f;
}

/* punctum lateris in altitudine y; ordine canonico, ut triangula
 * vicina idem punctum accipiant */
interior StereometriaVector
_latus_secare (
    StereometriaVector a,
    StereometriaVector b,
                   f32 y)
{
    StereometriaVector inferior = a.y < b.y ? a : b;
    StereometriaVector superior = a.y < b.y ? b : a;

    redde stereometria_vector(
        inferior.x + (superior.x - inferior.x) * (y - inferior.y)
            / (superior.y - inferior.y), y,
        inferior.z + (superior.z - inferior.z) * (y - inferior.y)
            / (superior.y - inferior.y));
}

interior vacuum
_triangulum_scribere (
                        constans Opus* o,
          constans StereometriaVector* t,
                TerrenumTofiReticulum* exitus)
{
    StereometriaVector medium = stereometria_scalare(
        stereometria_addere(t[ZEPHYRUM], stereometria_addere(t[I],
            t[II])), 1.0f / 3.0f);
                    i8 genus = _genus_triangulo(o, medium);
                   i32 a;

    exitus->genera[exitus->triangula] = genus;
    per (a = ZEPHYRUM; a < III; a++)
    {
        exitus->anguli[exitus->triangula * III + a] = t[a];
        _pondera(o, t[a], genus, exitus->pondera
            + exitus->triangula * VI + a * II);
    }
    exitus->triangula++;
}

/* triangulum quod limitem strati transit ibi secatur: limes recta
 * linea est, non serra. Triangulum minus strato est: limes unus */
interior vacuum
_triangulum_secare (
                        constans Opus* o,
          constans StereometriaVector* t,
                TerrenumTofiReticulum* exitus)
{
    StereometriaVector pars[III];
    StereometriaVector p;
    StereometriaVector q;
                   f32 imum;
                   f32 summa = _maior(t[ZEPHYRUM].y, _maior(t[I].y,
                       t[II].y));
                   i32 supra = ZEPHYRUM;
                   i32 a;
                   i32 b;
                   i32 solus = ZEPHYRUM;

    (vacuum)terrenum_tofus_stratum(o->tofus, summa, &imum, NIHIL);
    per (a = ZEPHYRUM; a < III; a++)
    {
        supra += t[a].y > imum ? I : ZEPHYRUM;
    }
    si (supra == ZEPHYRUM || supra == III)
    {
        _triangulum_scribere(o, t, exitus);
        redde;
    }
    per (a = ZEPHYRUM; a < III; a++)
    {
        si ((t[a].y > imum) == (supra == I))
        {
            solus = a;
        }
    }
    a               = (solus + I) % III;
    b               = (solus + II) % III;
    p               = _latus_secare(t[solus], t[a], imum);
    q               = _latus_secare(t[solus], t[b], imum);
    pars[ZEPHYRUM]  = t[solus];
    pars[I]         = p;
    pars[II]        = q;
    _triangulum_scribere(o, pars, exitus);
    pars[ZEPHYRUM]  = p;
    pars[I]         = t[a];
    pars[II]        = t[b];
    _triangulum_scribere(o, pars, exitus);
    pars[I]   = t[b];
    pars[II]  = q;
    _triangulum_scribere(o, pars, exitus);
}

interior b32
_triangula_legere (
                        constans Opus* o,
          constans StereometriaVector* anguli,
                                  i32  triangula,
                                  f32  x0,
                                  f32  z0,
                                  f32  latus,
                              Piscina* piscina,
                TerrenumTofiReticulum* exitus)
{
    memoriae_index capacitas = (memoriae_index)triangula * III
        + I;
               i32 k;
               i32 a;

    exitus->anguli = (StereometriaVector*)piscina_allocare(piscina,
        capacitas * III * magnitudo(StereometriaVector));
    exitus->genera   = (i8*)piscina_allocare(piscina, capacitas);
    exitus->pondera  = (f32*)piscina_allocare(piscina, capacitas * VI
        * magnitudo(f32));
    si (!exitus->anguli || !exitus->genera || !exitus->pondera)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < triangula; k++)
    {
        constans StereometriaVector* t = anguli + k * III;
                 StereometriaVector  medium = stereometria_scalare(
                     stereometria_addere(t[ZEPHYRUM],
                         stereometria_addere(t[I], t[II])),
                         1.0f / 3.0f);
                                b32 sepultum = VERUM;

        per (a = ZEPHYRUM; a < III && sepultum; a++)
        {
            sepultum = t[a].y < _altitudo(o->campus, t[a].x, t[a].z)
                - SEPULTURA;
        }
        si (   sepultum || medium.x < x0 || medium.z < z0
            || !(medium.x < x0 + latus) || !(medium.z < z0 + latus)
            || terrenum_tofus_confinium(o->tofus, medium) < 0.0f)
        {
            perge;
        }
        _triangulum_secare(o, t, exitus);
    }
    redde VERUM;
}

b32
terrenum_tofum_struere (
         constans TerrenumTofus* tofus,
    constans TerrenumTofiCampus* campus,
                            f32  x0,
                            f32  z0,
                            f32  latus,
      constans TerrenumApertura* aperturae,
                            i32  aperturarum,
                        Piscina* labor,
                        Piscina* piscina,
          TerrenumTofiReticulum* exitus)
{
                  Opus  o;
    StereometriaVector* anguli;
                   i32  triangula;
                   f32  imum    = 1.0e9f;
                   f32  summum  = -1.0e9f;
                   s32  ora     = (s32)(ORA / CELLA + 0.5f);
                   s32  lata    = (s32)(latus / CELLA + 0.5f) + II * ora
                       + I;
                   s32 alta;
                   s32 i;
                   s32 k;
                   f64 sinus;
                   f64 cosinus;
        memoriae_index puncta;

    si (   !tofus || !campus || !campus->altitudines || !labor
        || !piscina || !exitus || !(latus >= 1.0f))
    {
        redde FALSUM;
    }
    exitus->anguli     = NIHIL;
    exitus->genera     = NIHIL;
    exitus->pondera    = NIHIL;
    exitus->triangula  = ZEPHYRUM;
    o.tofus            = tofus;
    o.campus           = campus;
    per (i = ZEPHYRUM; i < TOFUS_PARAMETRA; i++)
    {
        o.valores[i] = TOFUS_FAMILIA.parametra[i].initialis;
    }
    o.valores[TOFUS_SPATIUM] = tofus->spatium;
    mathematica_sinus_cosinus((f64)(180.0f * _fortuna(I, I,
        RIVUS_MOTUS, tofus->semen)) * GRADUS_IN_RADIANTES, &sinus,
        &cosinus);
    o.sinus    = (f32)sinus;
    o.cosinus  = (f32)cosinus;
    puncta     = (memoriae_index)lata * (memoriae_index)lata
        * magnitudo(f32);
    o.rupes = (f32*)piscina_allocare(labor, puncta);
    o.solum = (f32*)piscina_allocare(labor, puncta);
    o.summa = (f32*)piscina_allocare(labor, puncta);
    o.arena = (f32*)piscina_allocare(labor, puncta);
    si (!o.rupes || !o.solum || !o.summa || !o.arena)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < lata; k++)
    {
        per (i = ZEPHYRUM; i < lata; i++)
        {
            f32 x        = x0 + (f32)(i - ora) * CELLA;
            f32 z        = z0 + (f32)(k - ora) * CELLA;
            s32 index    = k * lata + i;
            f32 altum    = _circa(campus, x, z, RUPIS_RADIUS, 1.0f);
            f32 infimum  = _circa(campus, x, z, RUPIS_RADIUS, -1.0f);

            o.solum[index]  = _altitudo(campus, x, z);
            o.summa[index]  = _circa(campus, x, z, FRONS_DURI + 0.6f,
                1.0f) - DEPRESSIO * 0.5f;
            o.arena[index]  = LONGITUDO;
            o.rupes[index]  = _gradatio(RUPIS_INITIUM, RUPIS_PLENA,
                altum - infimum);
            si (campus->vetita)
            {
                o.rupes[index] *= 1.0f - _vetitum(campus, x, z);
            }
            si (   o.rupes[index] > 0.0f
                && terrenum_tofus_confinium(tofus,
                    stereometria_vector(x, o.solum[index], z)) > -2.0f)
            {
                imum    = _minor(imum, infimum);
                summum  = _maior(summum, altum);
            }
        }
    }
    si (!(summum > imum))
    {
        redde VERUM;
    }
    /* altitudines in craticula mundi, ut tesserae congruant */
    imum = (f32)floor((f64)((imum - 1.5f) / CELLA)) * CELLA;
    alta = (s32)((summum + 1.5f - imum) / CELLA) + II;
    o.s = solidum_creare(labor, lata, alta, lata, CELLA,
        stereometria_vector(x0 - (f32)ora * CELLA, imum,
            z0 - (f32)ora * CELLA));
    si (!o.s)
    {
        redde FALSUM;
    }
    puncta   = puncta * (memoriae_index)alta;
    o.petra  = (f32*)piscina_allocare(labor, puncta);
    si (!o.petra || !_petram_sculpere(&o, labor))
    {
        redde FALSUM;
    }
    _arenam_struere(&o);
    per (k = ZEPHYRUM; k < lata; k++)
    {
        s32 j;

        per (j = ZEPHYRUM; j < alta; j++)
        {
            f32 y = imum + (f32)j * CELLA;

            per (i = ZEPHYRUM; i < lata; i++)
            {
                s32 index = (k * alta + j) * lata + i;

                o.s->valores[index] = _minor(o.petra[index],
                    (y - o.arena[k * lata + i]) * 0.85f);
            }
        }
    }
    _moles_spargere(&o, aperturae, aperturarum);
    _vias_aperire(o.s, aperturae, aperturarum);
    _vetita_tollere(&o);
    si (!solidum_reticulum_acutum(o.s, labor, 0.6f, &anguli,
        &triangula))
    {
        redde FALSUM;
    }
    redde _triangula_legere(&o, anguli, triangula, x0, z0, latus,
        piscina, exitus);
}
