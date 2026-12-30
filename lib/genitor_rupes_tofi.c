/* genitor_rupes_tofi.c - vide genitor_rupes_tofi.h
 *
 * Axes craticulae: x secundum murum, y sursum, z foras; z = 0 crista. */
#include "genitor_rupes_tofi.h"
#include "fixus.h"
#include "mathematica.h"
#include "solidum.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "strues.h"
#include "tofus.h"
#include <string.h>

#define PAR_LONGITUDO   (TOFUS_PARAMETRA)
#define PAR_ALTITUDO    (TOFUS_PARAMETRA + I)
#define PAR_CRASSITUDO  (TOFUS_PARAMETRA + II)
#define PAR_DIRECTIO    (TOFUS_PARAMETRA + III)
#define PAR_MOTUS       (TOFUS_PARAMETRA + IV)
#define PAR_ROTUNDITAS  (TOFUS_PARAMETRA + V)
#define PAR_CELLA       (TOFUS_PARAMETRA + VI)
#define PROPRIA         VII

#define RIVUS_LOCI       631u
#define RIVUS_TRACTUUM   641u
#define RIVUS_UNDARUM    643u
#define RIVUS_LAMINARUM  647u
#define RIVUS_CULMINIS   653u
#define RIVUS_ORIS       659u

#define GRADUS_IN_RADIANTES  0.01745329252

#define TRACTUS_MAXIMI   CCLVI
#define TRACTUS_VICINI   II
#define PUNCTA_MAXIMA    1500000.0f
#define INFRA_CELLAE     3.0f
#define PISCINA_LABORIS  ((memoriae_index)XVI * MXXIV * MXXIV)
/* extra stratum hac distantia puncta non computantur */
#define MARGO_STRATI     1.6f
#define LONGE            1000.0f
#define GYRUS_MAXIMUS    0.09f
/* pars tractuum quorum lamina antica iam cecidit */
#define PARS_DELAPSA     0.25f
/* orae molles: acies plena rimas tenues lacerat */
#define ACIES            0.0f
#define PERIODUS_UNDAE   6.5f
#define PERIODUS_LAMINAE 0.85f

hic_manens constans GenitorParametrum PARAMETRA_RUPIS[PROPRIA] = {
    { "longitudo", "length of the cliff (ft)",
        20.0f, 120.0f, 80.0f, 4.0f },
    { "altitudo", "height of the cliff (ft)",
        10.0f, 80.0f, 36.0f, 2.0f },
    { "crassitudo", "depth at the top (ft)",
        8.0f, 40.0f, 16.0f, 1.0f },
    { "directio", "which way the cliff faces (deg)",
        0.0f, 360.0f, 0.0f, 5.0f },
    { "motus", "10.1.7 stretches stand in or out (ft)",
        0.0f, 6.0f, 3.0f, 0.25f },
    { "rotunditas", "10.2.4 soft edges (ft)", 0.0f, 3.0f, 1.0f, 0.1f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* tractus muri inter iuncturam suam et sequentem */
nomen structura {
    TofusIunctura iunctura;   /* sinistra */
              f32 medium;
              f32 motus;      /* foras */
              f32 gyrus;      /* foras per unitatem secundum murum */
} Tractus;

nomen structura {
       constans f32* v;
             Strues  strues;
            Tractus  tractus[TRACTUS_MAXIMI + I];
                s32  tractuum;
                s32  basis;       /* index petrae tractus primi */
                f32  locus_basis;
                i32  semen;
                f32  gradus;
                f32  longa;       /* dimidia */
                f32  alta;
                f32  crassa;
                f32  prominens;   /* maximum frontis foras */
                f32  rotunda;
                f32  laminae;
                f32  tangens;     /* inclinationis stratorum */
                /* per columnam craticulae */
                f32* undae[STRUES_STRATA_MAXIMA];
                f32* culmen;
                s32* index;
} Rupes;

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

/* maximum lene: ubi a et b prope aequalia sunt ora rotundatur */
interior f32
_maior_lenis (
    f32 a,
    f32 b,
    f32 radius)
{
    f32 h;

    si (!(radius > 0.0f))
    {
        redde _maior(a, b);
    }
    h = _maior(0.0f, radius - _absolutum(a - b)) / radius;
    redde _maior(a, b) + h * h * radius * 0.25f;
}

interior f32
_fortuna (
    constans Rupes* r,
               s32  a,
               s32  b,
               i32  rivus)
{
    redde (f32)fixus_fortuitum((i32)a, (i32)b,
        fixus_dispersio(rivus, r->semen, ZEPHYRUM))
        / (f32)FIXUS_UNUM;
}

interior s32
_pavimentum (
    f32 v)
{
    s32 n = (s32)v;

    redde (f32)n > v ? n - I : n;
}

/* strepitus lenis unius dimensionis, [-1, 1], periodo I */
interior f32
_strepitus (
    constans Rupes* r,
               f32  p,
               s32  series,
               i32  rivus)
{
    s32 n = _pavimentum(p);
    f32 a = _fortuna(r, n, series, rivus);
    f32 b = _fortuna(r, n + I, series, rivus);

    redde 2.0f * (a + (b - a) * _gradatio(0.0f, 1.0f, p - (f32)n))
        - 1.0f;
}

/* locus iuncturae in altitudine et profunditate data */
interior f32
_iunctura_ad (
    constans TofusIunctura* i,
                       f32  y,
                       f32  z)
{
    redde i->locus + i->inclinatio * y + i->obliquum * z;
}

interior b32
_tractus_parare (
    Rupes* r)
{
    f32 motus  = tofus_unitates(_maior(0.0f, r->v[PAR_MOTUS]));
    f32 finis  = r->longa + 2.0f;
    s32 k      = ZEPHYRUM;
    s32 n;
    TofusIunctura iunctura;

    r->basis = (s32)(fixus_dispersio(r->semen, I, RIVUS_LOCI)
        & 1023u) * II - MXXIV;
    si (!tofus_iuncturam_quaerere(r->v, r->basis, &iunctura))
    {
        redde FALSUM;
    }
    r->locus_basis = iunctura.locus;
    /* a medio sinistrorsum usque ultra finem */
    dum (iunctura.locus - r->locus_basis > -finis
        && k > -TRACTUS_MAXIMI / II)
    {
        k--;
        (vacuum)tofus_iuncturam_quaerere(r->v, r->basis + k,
            &iunctura);
    }
    r->basis += k;
    per (n = ZEPHYRUM; n <= TRACTUS_MAXIMI; n++)
    {
        Tractus* t = &r->tractus[n];

        (vacuum)tofus_iuncturam_quaerere(r->v, r->basis + n,
            &t->iunctura);
        t->iunctura.locus -= r->locus_basis;
        r->tractuum = n;
        si (t->iunctura.locus > finis)
        {
            frange;
        }
    }
    per (n = ZEPHYRUM; n < r->tractuum; n++)
    {
        Tractus* t     = &r->tractus[n];
            f32  lata  = r->tractus[n + I].iunctura.locus
                - t->iunctura.locus;

        t->medium  = t->iunctura.locus + lata * 0.5f;
        t->motus   = motus * ((_fortuna(r, r->basis + n, ZEPHYRUM,
            RIVUS_TRACTUUM) - 0.5f) + (n & I ? 0.25f : -0.25f));
        /* lamina delapsa: frons iuncturam posteriorem sequitur (5.2.2) */
        si (_fortuna(r, r->basis + n, II, RIVUS_TRACTUUM)
            < PARS_DELAPSA)
        {
            t->motus -= motus * 0.9f;
        }
        t->gyrus   = (_fortuna(r, r->basis + n, I, RIVUS_TRACTUUM)
            - 0.5f) * 2.0f * _minor(GYRUS_MAXIMUS, motus * 0.6f
            / _maior(1.0f, lata));
    }
    redde r->tractuum > ZEPHYRUM;
}

interior b32
_rupem_parare (
                        Rupes* r,
    constans GenitorPetitio* petitio)
{
    constans f32* v = petitio->valores;
             f64  sinus;
             f64  cosinus;
             i32  k;

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->v        = v;
    r->semen    = petitio->semen;
    r->longa    = tofus_unitates(v[PAR_LONGITUDO]) * 0.5f;
    r->alta     = tofus_unitates(v[PAR_ALTITUDO]);
    r->crassa   = tofus_unitates(v[PAR_CRASSITUDO]);
    r->rotunda  = tofus_unitates(v[PAR_ROTUNDITAS]);
    r->laminae  = v[TOFUS_LAMINAE];
    mathematica_sinus_cosinus((f64)v[TOFUS_INCLINATIO]
        * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    r->tangens = (f32)(sinus / cosinus);
    si (!tofus_struem_parare(v, r->alta, &r->strues))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < r->strues.numerus; k++)
    {
        r->prominens = _maior(r->prominens, strues_frons(&r->strues,
            (s32)k, r->strues.strata[k].imum));
    }
    redde _tractus_parare(r);
}

interior Solidum*
_craticulam_creare (
      Rupes* r,
    Piscina* labor)
{
    hic_manens constans f32 GRADUS[IV] = { 0.5f, 0.35f, 0.25f, 0.18f };
                        s32 conatus;

    r->gradus = GRADUS[fixus_coge((s32)(r->v[PAR_CELLA] + 0.5f),
        ZEPHYRUM, III)];
    per (conatus = ZEPHYRUM; conatus < XXIV; conatus++)
    {
        f32 g      = r->gradus;
        f32 margo  = 1.0f + II * g;
        f32 foras  = r->prominens + tofus_unitates(r->v[PAR_MOTUS])
            + margo;
        f32 lata   = 2.0f * (r->longa + II * g) / g + 2.0f;
        f32 alta   = (r->alta + margo + (INFRA_CELLAE + 1.0f) * g) / g
            + 2.0f;
        f32 longa  = (r->crassa + II * g + foras) / g + 2.0f;

        si (lata * alta * longa < PUNCTA_MAXIMA)
        {
            redde solidum_creare(labor, (s32)lata, (s32)alta,
                (s32)longa, g, stereometria_vector(-r->longa
                    - II * g, -(INFRA_CELLAE + 1.0f) * g, -r->crassa
                    - II * g));
        }
        r->gradus *= 1.12f;
    }
    redde NIHIL;
}

/* quae ab x sola pendent semel computantur */
interior b32
_columnas_parare (
               Rupes* r,
    constans Solidum* s,
             Piscina* labor)
{
    memoriae_index mensura = (memoriae_index)s->lata * magnitudo(f32);
               s32 i;
               i32 k;

    r->culmen  = (f32*)piscina_allocare(labor, mensura);
    r->index   = (s32*)piscina_allocare(labor, (memoriae_index)s->lata
        * magnitudo(s32));
    si (!r->culmen || !r->index)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < r->strues.numerus; k++)
    {
        r->undae[k] = (f32*)piscina_allocare(labor, mensura);
        si (!r->undae[k])
        {
            redde FALSUM;
        }
    }
    per (i = ZEPHYRUM; i < s->lata; i++)
    {
        f32 x     = s->origo.x + (f32)i * s->gradus;
        f32 pars  = _absolutum(x) / r->longa;
        /* ad fines frons in collem flectitur */
        f32 finis = 0.45f * r->crassa * _gradatio(0.7f, 1.08f, pars);
        s32 t     = ZEPHYRUM;

        dum (t + I < r->tractuum
            && r->tractus[t + I].iunctura.locus <= x)
        {
            t++;
        }
        r->index[i]   = t;
        r->culmen[i]  = r->alta - 0.35f - 0.3f * _strepitus(r, x / 5.0f,
            ZEPHYRUM, RIVUS_CULMINIS) - 1.2f * _gradatio(0.75f, 1.05f,
            pars);
        per (k = ZEPHYRUM; k < r->strues.numerus; k++)
        {
            constans StruesStratum* q     = &r->strues.strata[k];
                               b32  durum = q->durities
                                   >= STRUES_DURITIES_DURI;
                               f32  unda  = _strepitus(r, x
                                   / PERIODUS_UNDAE, (s32)k,
                                   RIVUS_UNDARUM);

            /* durum fere planum; cavum mollis alibi altius (5.2.1) */
            r->undae[k][i] = (durum ? 0.12f : 0.25f + 0.3f * q->cavum)
                * unda - finis;
        }
    }
    redde VERUM;
}

/* quam longe punctum extra stratum 'k' sit (negativum: intus) */
interior f32
_extra_stratum (
    constans Rupes* r,
               s32  k,
               s32  i,
               f32  x,
               f32  y,
               f32  z)
{
    constans StruesStratum* q   = &r->strues.strata[k];
                       f32  h   = y - x * r->tangens;
                       f32  supra;
                       f32  infra;
                       f32  iacens;
                       f32  frons;
                       f32  optimum;
                       f32  modus;
                       f32  pars_motus;
                       b32  molle;
                       s32  t;

    supra  = k + I == (s32)r->strues.numerus ? -LONGE : h - q->summum;
    molle  = q->durities < STRUES_DURITIES_DURI;
    /* molle in durum descendit: ora crepidinis plena manet */
    infra  = k == ZEPHYRUM ? -LONGE : q->imum - h - (molle
        ? r->gradus + r->rotunda : r->gradus);
    iacens = _maior(supra, infra);
    si (iacens > MARGO_STRATI)
    {
        redde iacens;
    }
    frons  = strues_frons(&r->strues, k, h) + r->undae[k][i];
    modus  = strues_declivitas(q->durities);
    modus  = 1.0f / (1.0f + 0.4f * modus * modus);
    si (molle)
    {
        /* lineae iacentes: crepidines tenues (3.1.6) */
        frons += r->laminae * 0.32f * _strepitus(r, h
            / PERIODUS_LAMINAE, k, RIVUS_LAMINARUM);
        redde _maior_lenis((z - frons) * modus, iacens,
            r->rotunda * 0.5f);
    }
    /* sub strato alio minus: molle supra pedem suum tenet */
    pars_motus  = k + I == (s32)r->strues.numerus ? 1.0f : 0.4f;
    optimum     = LONGE;
    per (t = r->index[i] - TRACTUS_VICINI;
        t <= r->index[i] + TRACTUS_VICINI; t++)
    {
        constans Tractus* c;
                     f32  latus;
                     f32  v;

        si (t < ZEPHYRUM || t >= r->tractuum)
        {
            perge;
        }
        c      = &r->tractus[t];
        latus  = _maior(_iunctura_ad(&c->iunctura, y, z) - x,
            x - _iunctura_ad(&r->tractus[t + I].iunctura, y, z))
            - r->gradus;
        v = _maior_lenis((z - frons - (c->motus + c->gyrus * (x
            - c->medium)) * pars_motus) * modus, iacens, r->rotunda);
        optimum = _minor(optimum, _maior_lenis(v, latus,
            r->rotunda * 0.7f));
    }
    /* iuncturae apertae: in ore latae, in petram coeunt */
    per (t = r->index[i]; t <= r->index[i] + I; t++)
    {
        constans TofusIunctura* j;
                           f32  hiatus;
                           f32  altum;
                           f32  intus;

        si (t > r->tractuum)
        {
            perge;
        }
        j       = &r->tractus[t].iunctura;
        altum   = 1.5f + 3.0f * j->hiatus;
        intus   = _maior(0.0f, frons - z);
        si (!(j->hiatus > 0.0f) || intus > altum)
        {
            perge;
        }
        /* latitudo cum altitudine mutatur (10.1.6); in ore numquam
         * infra duas cellas: angustior lacera fieret */
        hiatus = _maior(r->gradus * 2.2f, j->hiatus * (0.75f + 0.5f
            * _strepitus(r, y / 3.5f, r->basis + t, RIVUS_ORIS)))
            * (1.0f - 0.6f * intus / altum);
        si (hiatus > r->gradus)
        {
            optimum = _maior(optimum, hiatus * 0.5f - _absolutum(x
                - _iunctura_ad(j, y, z)));
        }
    }
    redde optimum;
}

interior vacuum
_corpus_implere (
    constans Rupes* r,
           Solidum* s)
{
    s32 i;
    s32 j;
    s32 k;
    s32 q;

    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        f32 z = s->origo.z + (f32)k * s->gradus;

        per (j = ZEPHYRUM; j < s->alta; j++)
        {
             f32  y     = s->origo.y + (f32)j * s->gradus;
             f32* linea = &s->valores[(k * s->alta + j) * s->lata];

            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                f32 x = s->origo.x + (f32)i * s->gradus;
                f32 v = LONGE;

                per (q = ZEPHYRUM; q < (s32)r->strues.numerus; q++)
                {
                    v = _minor(v, _extra_stratum(r, q, i, x, y, z));
                }
                /* margo summus omnium mollissimus (6.2.1) */
                v = _maior_lenis(v, y - r->culmen[i],
                    r->rotunda * 1.8f);
                v = _maior_lenis(v, _maior(_absolutum(x) - r->longa,
                    -r->crassa - z), r->rotunda);
                linea[i] = v;
            }
        }
    }
}

interior b32
_pingere (
                 constans Rupes* r,
                 StatuaStructor* structor,
    constans StereometriaVector* anguli,
                            i32  triangula)
{
    StereometriaVector foras;
    StereometriaVector secundum;
                   f32 color[III];
                   f32 medium = (r->prominens - r->crassa) * 0.5f;
                   f32 imum   = -INFRA_CELLAE * r->gradus;
                   f64 sinus;
                   f64 cosinus;
                   s32 materia;
                   i32 t;
                   i32 a;

    tofus_color(r->v, color);
    materia = statua_structor_materia(structor, color[ZEPHYRUM],
        color[I], color[II], FALSUM);
    si (materia < ZEPHYRUM)
    {
        redde FALSUM;
    }
    mathematica_sinus_cosinus((f64)r->v[PAR_DIRECTIO]
        * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    foras     = stereometria_vector((f32)sinus, 0.0f, (f32)cosinus);
    secundum  = stereometria_vector((f32)cosinus, 0.0f, -(f32)sinus);
    per (t = ZEPHYRUM; t < triangula; t++)
    {
        StereometriaVector p[III];
        StereometriaVector n;

        per (a = ZEPHYRUM; a < III; a++)
        {
            StereometriaVector q = anguli[t * III + a];

            p[a] = stereometria_addere(
                stereometria_scalare(secundum, q.x),
                stereometria_scalare(foras, q.z - medium));
            p[a].y = q.y;
        }
        /* alte sub humo nihil videtur */
        si (   p[ZEPHYRUM].y < imum && p[I].y < imum
            && p[II].y < imum)
        {
            perge;
        }
        n = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(p[I], p[ZEPHYRUM]),
            stereometria_subtrahere(p[II], p[ZEPHYRUM])));
        statua_structor_triangulum(structor, materia, p[ZEPHYRUM], p[I],
            p[II], stereometria_subtrahere(p[ZEPHYRUM], n), NIHIL);
    }
    redde VERUM;
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
        StatuaStructor* structor = statua_structor_creare(piscina);
               Piscina* labor;
               Solidum* solidum;
                 Rupes* r;
    StereometriaVector* anguli;
                   i32  triangula;
                   b32  bene;

    si (!structor)
    {
        redde NIHIL;
    }
    labor = piscina_generare_dynamicum("genitor_rupes_tofi",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    r        = (Rupes*)piscina_allocare(labor, magnitudo(Rupes));
    solidum  = r && _rupem_parare(r, petitio)
        ? _craticulam_creare(r, labor) : NIHIL;
    bene     = solidum && _columnas_parare(r, solidum, labor);
    si (bene)
    {
        _corpus_implere(r, solidum);
        /* quod humo non cohaeret cadit */
        (vacuum)solidum_purgare(solidum, 0.0f);
        bene = solidum_reticulum_acutum(solidum, labor, ACIES, &anguli,
                &triangula)
            && triangula > ZEPHYRUM
            && _pingere(r, structor, anguli, triangula);
    }
    piscina_destruere(labor);
    redde bene && statua_structor_triangula(structor) > ZEPHYRUM
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_rupes_tofi (vacuum)
{
    hic_manens constans Genitor RUPES = {
        "rupes_tofi", "tuff cliff: wall, cap over a hollow, or steps",
        PARAMETRA_RUPIS, PROPRIA, _gignere, &TOFUS_FAMILIA,
        "6.1 cliff", VERUM
    };

    redde &RUPES;
}
