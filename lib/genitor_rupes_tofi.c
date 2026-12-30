/* genitor_rupes_tofi.c - vide genitor_rupes_tofi.h
 *
 * Axes craticulae: x secundum murum, y sursum, z foras; z = 0
 * crista. */
#include "genitor_rupes_tofi.h"
#include "fixus.h"
#include "mathematica.h"
#include "solidum.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "strues.h"
#include "tofus.h"
#include "tofus_superficies.h"
#include <string.h>

#define PAR_LONGITUDO   (TOFUS_PARAMETRA)
#define PAR_ALTITUDO    (TOFUS_PARAMETRA + I)
#define PAR_CRASSITUDO  (TOFUS_PARAMETRA + II)
#define PAR_DIRECTIO    (TOFUS_PARAMETRA + III)
#define PAR_MOTUS       (TOFUS_PARAMETRA + IV)
#define PAR_ROTUNDITAS  (TOFUS_PARAMETRA + V)
#define PAR_CELLA       (TOFUS_PARAMETRA + VI)
#define PAR_ASPERITAS   (TOFUS_PARAMETRA + VII)
#define PROPRIA         VIII

#define RIVUS_LOCI       631u
#define RIVUS_TRACTUUM   641u
#define RIVUS_UNDARUM    643u
#define RIVUS_LAMINARUM  647u
#define RIVUS_CULMINIS   653u
#define RIVUS_ORIS       659u
#define RIVUS_RELEVATIONIS     673u
#define RIVUS_UMORIS     677u
#define RIVUS_STRIARUM   683u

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
/* pars tractuum quorum lamina ex parte tantum cecidit */
#define PARS_FRACTA      0.22f
/* fortuitorum series per stratum */
#define SERIES_STRATI    VIII
/* tinctus duri: quisque tractus unum habet (10.1.4) */
#define TINCTUS          III
#define MIXTIO_MENSURARUM  5.3f
#define TEMPESTAS_VIS      1.0f
/* humus umida tam alte ascendit, unitates */
#define UMOR_ALTE        2.6f
/* striae pluviae: una summum per cellulam muri (8.1.3) */
#define STRIA_CELLA      2.4f
#define STRIA_VIS        0.95f
#define STRIA_PALLIDA    0.6f
/* expositio plena: infra 0.62 umbrator obscurat, supra 0.2 facies
 * sursum versas maculis albescere facit - in molli pruina videretur */
#define EXPOSITIO_DURI   0.36f
#define EXPOSITIO_MOLLIS 0.27f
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
        0.0f, 3.0f, 2.0f, 1.0f },
    { "asperitas", "10.1.7 ridges and hollows in a face (ft)",
        0.0f, 3.0f, 1.2f, 0.1f }
};

/* tractus muri inter iuncturam suam et sequentem */
nomen structura {
    TofusIunctura iunctura;   /* sinistra */
              f32 medium;
              f32 motus;      /* foras */
              f32 gyrus;      /* foras per unitatem secundum murum */
              f32 fractura;   /* altitudo labri fracti in medio */
              f32 obliqua;    /* labrum per unitatem ascendit */
              f32 recessus;   /* supra (+) aut infra (-) labrum */
              s32 tinctus;
} Tractus;

/* iuncturae strati unius: quodque suas habet (3.3.3) */
nomen structura {
    Tractus  tractus[TRACTUS_MAXIMI + I];
        s32  tractuum;
        s32  basis;       /* index petrae tractus primi */
        s32* index;       /* per columnam craticulae */
} Series;

nomen structura {
       constans f32* v;
             Strues  strues;
             Series  series[STRUES_STRATA_MAXIMA];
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
                f32* relevatio;     /* lata * alta: frons inaequalis */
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

/* idem duarum dimensionum, [-1, 1] */
interior f32
_strepitus_planus (
    constans Rupes* r,
               f32  p,
               f32  q,
               i32  rivus)
{
    s32 n = _pavimentum(p);
    s32 m = _pavimentum(q);
    f32 s = _gradatio(0.0f, 1.0f, p - (f32)n);
    f32 t = _gradatio(0.0f, 1.0f, q - (f32)m);
    f32 a = _fortuna(r, n, m, rivus);
    f32 b = _fortuna(r, n + I, m, rivus);
    f32 c = _fortuna(r, n, m + I, rivus);
    f32 d = _fortuna(r, n + I, m + I, rivus);

    a = a + (b - a) * s;
    c = c + (d - c) * s;
    redde 2.0f * (a + (c - a) * t) - 1.0f;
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
    Rupes* r,
      s32  stratum)
{
    constans StruesStratum* q = &r->strues.strata[stratum];
                    Series* e = &r->series[stratum];
                       f32  motus = tofus_unitates(_maior(0.0f,
                           r->v[PAR_MOTUS]));
                       f32 finis     = r->longa + 2.0f;
                       s32 proprium  = stratum * SERIES_STRATI;
                       s32 k         = ZEPHYRUM;
                       s32 n;
                       f32 locus;
             TofusIunctura iunctura;

    e->basis = (s32)(fixus_dispersio(r->semen, I, RIVUS_LOCI)
        & 1023u) * II - MXXIV;
    si (!tofus_iuncturam_quaerere(r->v, stratum, e->basis, &iunctura))
    {
        redde FALSUM;
    }
    locus = iunctura.locus;
    /* a medio sinistrorsum usque ultra finem */
    dum (iunctura.locus - locus > -finis && k > -TRACTUS_MAXIMI / II)
    {
        k--;
        (vacuum)tofus_iuncturam_quaerere(r->v, stratum, e->basis + k,
            &iunctura);
    }
    e->basis += k;
    per (n = ZEPHYRUM; n <= TRACTUS_MAXIMI; n++)
    {
        Tractus* t = &e->tractus[n];

        (vacuum)tofus_iuncturam_quaerere(r->v, stratum, e->basis + n,
            &t->iunctura);
        t->iunctura.locus  -= locus;
        e->tractuum        = n;
        si (t->iunctura.locus > finis)
        {
            frange;
        }
    }
    per (n = ZEPHYRUM; n < e->tractuum; n++)
    {
        Tractus* t      = &e->tractus[n];
            s32  petra  = e->basis + n;
            f32  lata  = e->tractus[n + I].iunctura.locus
                - t->iunctura.locus;
            f32 fortuna;

        t->medium  = t->iunctura.locus + lata * 0.5f;
        t->motus   = motus * ((_fortuna(r, petra, proprium,
            RIVUS_TRACTUUM) - 0.5f) + (n & I ? 0.25f : -0.25f));
        t->tinctus = (s32)(_fortuna(r, petra, proprium + III,
            RIVUS_TRACTUUM) * 1.99f);
        /* lamina delapsa: frons iuncturam posteriorem sequitur
         * (5.2.2) et recens est, ergo pallidior (5.2.4) */
        si (_fortuna(r, petra, proprium + II, RIVUS_TRACTUUM)
            < PARS_DELAPSA)
        {
            t->motus    -= motus * 0.9f;
            t->tinctus  = II;
        }
        t->gyrus = (_fortuna(r, petra, proprium + I, RIVUS_TRACTUUM)
            - 0.5f) * 2.0f * _minor(GYRUS_MAXIMUS, motus * 0.6f
            / _maior(1.0f, lata));
        /* labrum obliquum ubi pars laminae cecidit, pars manet */
        fortuna = _fortuna(r, petra, proprium + IV, RIVUS_TRACTUUM);
        si (fortuna < PARS_FRACTA)
        {
            t->recessus = motus * (0.3f + 0.35f * fortuna
                / PARS_FRACTA);
            si (_fortuna(r, petra, proprium + V, RIVUS_TRACTUUM)
                < 0.6f)
            {
                t->recessus = -t->recessus;
            }
        }
        t->fractura = q->imum + (q->summum - q->imum) * (0.25f + 0.5f
            * _fortuna(r, petra, proprium + VI, RIVUS_TRACTUUM));
        t->obliqua = 1.6f * (_fortuna(r, petra, proprium + VII,
            RIVUS_TRACTUUM) - 0.5f);
    }
    redde e->tractuum > ZEPHYRUM;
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
        si (!_tractus_parare(r, (s32)k))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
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
        f32 foras  = r->prominens + tofus_unitates(r->v[PAR_MOTUS]
            + r->v[PAR_ASPERITAS]) + margo;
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
    r->relevatio = (f32*)piscina_allocare(labor, mensura
        * (memoriae_index)s->alta);
    si (!r->culmen || !r->relevatio)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < r->strues.numerus; k++)
    {
        r->undae[k] = (f32*)piscina_allocare(labor, mensura);
        r->series[k].index = (s32*)piscina_allocare(labor,
            (memoriae_index)s->lata * magnitudo(s32));
        si (!r->undae[k] || !r->series[k].index)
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
        s32 j;

        r->culmen[i]  = r->alta - 0.35f - 0.3f * _strepitus(r, x / 5.0f,
            ZEPHYRUM, RIVUS_CULMINIS) - 1.2f * _gradatio(0.75f, 1.05f,
            pars);
        per (k = ZEPHYRUM; k < r->strues.numerus; k++)
        {
            constans StruesStratum* q     = &r->strues.strata[k];
                               b32  durum = q->durities
                                   >= STRUES_DURITIES_DURI;
                               f32 unda  = _strepitus(r, x
                                   / PERIODUS_UNDAE, (s32)k,
                                   RIVUS_UNDARUM);
                            Series* e = &r->series[k];
                               s32  t = ZEPHYRUM;

            dum (   t + I < e->tractuum
                 && e->tractus[t + I].iunctura.locus <= x)
            {
                t++;
            }
            e->index[i] = t;

            /* durum fere planum; cavum mollis alibi altius (5.2.1) */
            r->undae[k][i] = (durum ? 0.12f : 0.25f + 0.3f * q->cavum)
                * unda - finis;
        }
        /* tubera et cava lata, cum minoribus (10.1.7) */
        per (j = ZEPHYRUM; j < s->alta; j++)
        {
            f32 y = s->origo.y + (f32)j * s->gradus;

            r->relevatio[j * s->lata + i] = tofus_unitates(
                r->v[PAR_ASPERITAS]) * (0.75f * _strepitus_planus(r,
                    x / 4.3f, y / 5.2f, RIVUS_RELEVATIONIS) + 0.19f
                    * _strepitus_planus(r, x / 1.5f + 0.3f * y,
                        y / 2.1f, RIVUS_RELEVATIONIS + I) + 0.06f
                    * _strepitus_planus(r, x / 0.7f, y / 0.8f,
                        RIVUS_RELEVATIONIS + II));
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
               f32  relevatio,
               f32  x,
               f32  y,
               f32  z)
{
           constans Series* e = &r->series[k];
    constans StruesStratum* q = &r->strues.strata[k];
                       f32  h = y - x * r->tangens;
                       f32  supra;
                       f32  infra;
                       f32  iacens;
                       f32  frons;
                       f32  optimum;
                       f32  modus;
                       f32  pars_motus;
                       b32  molle;
                       s32  t;

    supra = k + I == (s32)r->strues.numerus ? -LONGE : h - q->summum;
    molle = q->durities < STRUES_DURITIES_DURI;
    /* molle in durum descendit: ora crepidinis plena manet */
    infra  = k == ZEPHYRUM ? -LONGE : q->imum - h - (molle
        ? r->gradus + r->rotunda : r->gradus);
    iacens = _maior(supra, infra);
    si (iacens > MARGO_STRATI)
    {
        redde iacens;
    }
    frons = strues_frons(&r->strues, k, h) + r->undae[k][i];
    modus = strues_declivitas(q->durities);
    modus = 1.0f / (1.0f + 0.4f * modus * modus);
    si (molle)
    {
        /* lineae iacentes: crepidines tenues (3.1.6) */
        frons += relevatio * 0.5f + r->laminae * 0.32f * _strepitus(r, h
            / PERIODUS_LAMINAE, k, RIVUS_LAMINARUM);
        redde _maior_lenis((z - frons) * modus, iacens,
            r->rotunda * 0.5f);
    }
    frons += relevatio;
    /* sub strato alio minus: molle supra pedem suum tenet */
    pars_motus  = k + I == (s32)r->strues.numerus ? 1.0f : 0.4f;
    optimum     = LONGE;
    per (t = e->index[i] - TRACTUS_VICINI;
        t <= e->index[i] + TRACTUS_VICINI; t++)
    {
        constans Tractus* c;
                     f32  latus;
                     f32  labrum;
                     f32  motus;
                     f32  v;

        si (t < ZEPHYRUM || t >= e->tractuum)
        {
            perge;
        }
        c      = &e->tractus[t];
        latus  = _maior(_iunctura_ad(&c->iunctura, y, z) - x,
            x - _iunctura_ad(&e->tractus[t + I].iunctura, y, z))
            - r->gradus;
        motus = c->motus + c->gyrus * (x - c->medium);
        si (c->recessus > 0.0f || c->recessus < 0.0f)
        {
            labrum = c->fractura + c->obliqua * (x - c->medium)
                + relevatio * 2.5f;
            motus -= c->recessus > 0.0f
                ? c->recessus * _gradatio(-0.3f, 0.9f, h - labrum)
                : -c->recessus * _gradatio(-0.9f, 0.3f, labrum - h);
        }
        v = _maior_lenis((z - frons - motus * pars_motus) * modus,
            iacens, r->rotunda);
        optimum = _minor(optimum, _maior_lenis(v, latus,
            r->rotunda * 0.7f));
    }
    /* iuncturae apertae: in ore latae, in petram coeunt */
    per (t = e->index[i]; t <= e->index[i] + I; t++)
    {
        constans TofusIunctura* j;
                           f32  hiatus;
                           f32  altum;
                           f32  intus;

        si (t > e->tractuum)
        {
            perge;
        }
        j      = &e->tractus[t].iunctura;
        altum  = 1.5f + 3.0f * j->hiatus;
        intus  = _maior(0.0f, frons - z);
        si (!(j->hiatus > 0.0f) || intus > altum)
        {
            perge;
        }
        /* latitudo cum altitudine mutatur (10.1.6); in ore numquam
         * infra duas cellas: angustior lacera fieret */
        hiatus = _maior(r->gradus * 2.2f, j->hiatus * (0.75f + 0.5f
            * _strepitus(r, y / 3.5f, e->basis + t, RIVUS_ORIS)))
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
             f32  y      = s->origo.y + (f32)j * s->gradus;
             f32* linea  = &s->valores[(k * s->alta + j) * s->lata];

            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                f32 x = s->origo.x + (f32)i * s->gradus;
                f32 v = LONGE;

                per (q = ZEPHYRUM; q < (s32)r->strues.numerus; q++)
                {
                    v = _minor(v, _extra_stratum(r, q, i,
                        r->relevatio[j * s->lata + i], x, y, z));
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

nomen structura {
    s32 materiae[STRUES_STRATA_MAXIMA][TINCTUS];
    b32 picta;
} Colores;

interior b32
_durum (
    constans Rupes* r,
               s32  k)
{
    redde r->strues.strata[k].durities >= STRUES_DURITIES_DURI;
}

/* textura una faciei: materia prima, ceterae eandem iterant */
interior s32
_texturam_addere (
     constans GenitorPetitio* petitio,
              StatuaStructor* structor,
                     Piscina* labor,
                         i32  facies)
{
    TofusSuperficiesPetitio p;
              TexturaGenita t;
                        s32 materia;

    p.valores  = petitio->valores;
    p.semen    = petitio->semen;
    p.latus    = TOFUS_SUPERFICIES_LATUS;
    p.facies   = facies;
    si (!tofus_superficies_generare(&p, labor, &t))
    {
        redde -I;
    }
    materia = statua_structor_materia_texturae(structor, &t.color);
    si (   materia < ZEPHYRUM
        || !statua_structor_tabulam_normalium(structor, materia,
            &t.normales, 1.0f)
        || !statua_structor_tabulam_physicam(structor, materia,
            &t.physica, 1.0f)
        || !statua_structor_materiam_proicere(structor, materia,
            TOFUS_SUPERFICIES_TEGULA)
        || !statua_structor_materiam_miscere(structor, materia,
            MIXTIO_MENSURARUM)
        || !statua_structor_materiae_tempestatem(structor, materia,
            TEMPESTAS_VIS))
    {
        redde -I;
    }
    redde materia;
}

/* colores: stratum quodque suum habet (2.3), durum per tinctus */
interior b32
_colores_parare (
               constans Rupes* r,
      constans GenitorPetitio* petitio,
               StatuaStructor* structor,
                      Piscina* labor,
                      Colores* c)
{
    hic_manens constans f32 TINCTUUM[TINCTUS] = { 0.95f, 1.0f, 1.1f };
    /* mollis in umbra calidior: lux caeli sola eum canum faceret */
    hic_manens constans f32 UMBRARUM[TINCTUS][III] = {
        { 1.0f, 1.0f, 1.0f }, { 1.01f, 0.96f, 0.90f },
        { 1.03f, 0.92f, 0.80f }
    };
    s32 facies[TOFUS_FACIERUM];
    f32 color[III];
    s32 k;
    s32 t;
    i32 a;

    c->picta = petitio->valores[TOFUS_COLOR] >= 0.5f;
    facies[TOFUS_FACIES_DURA] = -I;
    facies[TOFUS_FACIES_MOLLIS] = -I;
    per (k = ZEPHYRUM; k < (s32)r->strues.numerus; k++)
    {
        i32 f = _durum(r, k) ? TOFUS_FACIES_DURA : TOFUS_FACIES_MOLLIS;

        si (c->picta && facies[f] < ZEPHYRUM)
        {
            facies[f] = _texturam_addere(petitio, structor, labor, f);
            si (facies[f] < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
        per (t = ZEPHYRUM; t < TINCTUS; t++)
        {
            /* cana una sufficit */
            si (!c->picta && (k > ZEPHYRUM || t > ZEPHYRUM))
            {
                c->materiae[k][t] = c->materiae[ZEPHYRUM][ZEPHYRUM];
                perge;
            }
            tofus_colorem_strati(r->v, k, _durum(r, k), color);
            per (a = ZEPHYRUM; a < III && c->picta; a++)
            {
                color[a] = _minor(255.0f, color[a]
                    * (_durum(r, k) ? TINCTUUM[t] : UMBRARUM[t][a]));
            }
            c->materiae[k][t] = c->picta
                ? statua_structor_materia_similis(structor, facies[f],
                    color[ZEPHYRUM], color[I], color[II])
                : statua_structor_materia(structor, color[ZEPHYRUM],
                    color[I], color[II], FALSUM);
            si (c->materiae[k][t] < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* stratum cuius superficies in loco est, et columna proxima */
interior s32
_stratum_loci (
         constans Rupes* r,
       constans Solidum* s,
     StereometriaVector  p,
                    s32* columna)
{
    s32 i = fixus_coge((s32)((p.x - s->origo.x) / s->gradus + 0.5f),
        ZEPHYRUM, s->lata - I);
    s32 j = fixus_coge((s32)((p.y - s->origo.y) / s->gradus + 0.5f),
        ZEPHYRUM, s->alta - I);
    s32 optimum  = ZEPHYRUM;
    f32 minima   = LONGE;
    s32 k;

    per (k = ZEPHYRUM; k < (s32)r->strues.numerus; k++)
    {
        f32 v = _extra_stratum(r, k, i, r->relevatio[j * s->lata + i],
            p.x, p.y, p.z);

        si (v < minima)
        {
            minima   = v;
            optimum  = k;
        }
    }
    *columna = i;
    redde optimum;
}

/*
 * stria pluviae in loco, [-1, 1]: obscura positiva, pallida negativa;
 * paucae, longae, margine molli, a labro summo defluunt et tenuantur
 * (8.1.3)
 */
interior f32
_striam (
        constans Rupes* r,
    StereometriaVector  p)
{
    f32 descensus  = _maior(0.0f, r->alta - p.y);
    s32 cella      = _pavimentum(p.x / STRIA_CELLA);
    f32 summa      = 0.0f;
    s32 n;

    per (n = cella - I; n <= cella + I; n++)
    {
        f32 pars;
        f32 medium;
        f32 lata_dimidia;
        f32 vis;

        si (_fortuna(r, n, ZEPHYRUM, RIVUS_STRIARUM)
            >= r->v[TOFUS_STRIAE] * 1.2f)
        {
            perge;
        }
        pars      = descensus / (6.0f + 11.0f * _fortuna(r, n, I,
            RIVUS_STRIARUM));
        medium    = ((f32)n + 0.2f + 0.6f * _fortuna(r, n, II,
            RIVUS_STRIARUM)) * STRIA_CELLA
            + 0.3f * _strepitus(r, p.y / 3.5f, VIII + n,
                RIVUS_STRIARUM);
        lata_dimidia  = (0.45f + 0.8f * _fortuna(r, n, III,
            RIVUS_STRIARUM)) * (1.0f - 0.4f * _minor(1.0f, pars));
        vis       = (0.6f + 0.4f * _fortuna(r, n, IV, RIVUS_STRIARUM))
            * (1.0f - _gradatio(0.3f, 1.0f, pars))
            * (1.0f - _gradatio(0.1f, 1.0f, _absolutum(p.x - medium)
                / lata_dimidia));
        /* pars tertia fere pallida */
        summa    += _fortuna(r, n, V, RIVUS_STRIARUM) < 0.3f ? -vis
            : vis;
    }
    redde _maior(-1.0f, _minor(1.0f, summa));
}

/* quanta pars caeli e loco videatur, [0, 1] */
interior f32
_aperturam (
      constans Solidum* s,
    StereometriaVector  p)
{
    hic_manens constans f32 RADII[V][III] = {
        { 0.0f, 0.94f, 0.34f }, { 0.0f, 0.7f, 0.7f },
        { 0.5f, 0.5f, 0.7f }, { -0.5f, 0.5f, 0.7f },
        { 0.0f, 0.2f, 0.98f }
    };
    hic_manens constans f32 GRADUS_RADII[V] = {
        0.5f, 1.0f, 1.8f, 2.8f, 4.0f
    };
    f32 aperti = 0.0f;
    i32 a;
    i32 k;

    per (a = ZEPHYRUM; a < V; a++)
    {
        f32 pars = 1.0f;

        per (k = ZEPHYRUM; k < V; k++)
        {
            f32 t = GRADUS_RADII[k];

            si (solidum_legere(s, stereometria_vector(p.x
                + RADII[a][ZEPHYRUM] * t, p.y + RADII[a][I] * t, p.z
                + RADII[a][II] * t + s->gradus)) < 0.0f)
            {
                /* obstaculum longinquum minus obscurat */
                pars = t / 5.0f;
                frange;
            }
        }
        aperti += pars / 5.0f;
    }
    redde aperti;
}

/*
 * pondera verticis (StatuaMateria.tempestas): [0] expositio, quam
 * cava et umor pedis minuunt; [1] stria pluviae
 *
 * Stria a LABRO SUMMO descendit, numquam in cavum tectum (11.1.6):
 * stratum summum solum eam habet.
 */
interior vacuum
_pondera (
         constans Rupes* r,
       constans Solidum* s,
     StereometriaVector  p,
                    s32  stratum,
                    f32  pondera[II])
{
    f32 aperti = _aperturam(s, p);
    f32 umor;

    /* pes umidus: margo eius secundum murum undat (8.1.4) */
    umor = r->v[TOFUS_UMOR] * (1.0f - _gradatio(0.2f, UMOR_ALTE
        * (1.0f + 0.5f * _strepitus(r, p.x / 2.7f, ZEPHYRUM,
            RIVUS_UMORIS)), p.y));
    pondera[ZEPHYRUM] = (_durum(r, stratum) ? EXPOSITIO_DURI
        : EXPOSITIO_MOLLIS) * _maior(0.0f, _minor(1.0f, 0.12f + 0.9f
            * aperti)) * (1.0f - 0.9f * umor);
    si (stratum + I == (s32)r->strues.numerus && _durum(r, stratum))
    {
        f32 stria = _striam(r, p);

        pondera[ZEPHYRUM] *= 1.0f - stria * (stria > 0.0f ? STRIA_VIS
            : STRIA_PALLIDA);
    }
    /* striae umbratoris breves et densae sunt, ut cortex: nostras
     * expositio fert */
    pondera[I] = 0.0f;
}

interior b32
_pingere (
                 constans Rupes* r,
                 StatuaStructor* structor,
                 constans Solidum* s,
               constans Colores* c,
    constans StereometriaVector* anguli,
                            i32  triangula)
{
    StereometriaVector foras;
    StereometriaVector secundum;
                   f32 medium  = (r->prominens - r->crassa) * 0.5f;
                   f32 imum    = -INFRA_CELLAE * r->gradus;
                   f64 sinus;
                   f64 cosinus;
                   i32 t;
                   i32 a;

    mathematica_sinus_cosinus((f64)r->v[PAR_DIRECTIO]
        * GRADUS_IN_RADIANTES, &sinus, &cosinus);
    foras     = stereometria_vector((f32)sinus, 0.0f, (f32)cosinus);
    secundum  = stereometria_vector((f32)cosinus, 0.0f, -(f32)sinus);
    per (t = ZEPHYRUM; t < triangula; t++)
    {
        constans StereometriaVector* q = &anguli[t * III];
                 StereometriaVector  p[III];
                 StereometriaVector  n;
                                f32  pondera[VI];
                                s32  stratum = ZEPHYRUM;
                                s32  tinctus = ZEPHYRUM;
                                s32  columna;

        /* alte sub humo nihil videtur */
        si (   q[ZEPHYRUM].y < imum && q[I].y < imum
            && q[II].y < imum)
        {
            perge;
        }
        si (c->picta)
        {
            stratum = _stratum_loci(r, s, stereometria_scalare(
                stereometria_addere(q[ZEPHYRUM], stereometria_addere(
                    q[I], q[II])), 1.0f / 3.0f), &columna);
            tinctus = r->series[stratum].tractus[
                r->series[stratum].index[columna]].tinctus;
            si (!_durum(r, stratum))
            {
                f32 aperti = _aperturam(s, q[ZEPHYRUM]);

                tinctus = aperti < 0.8f ? II : aperti < 0.95f ? I
                    : ZEPHYRUM;
            }
        }
        per (a = ZEPHYRUM; a < III; a++)
        {
            p[a] = stereometria_addere(
                stereometria_scalare(secundum, q[a].x),
                stereometria_scalare(foras, q[a].z - medium));
            p[a].y = q[a].y;
            si (c->picta)
            {
                _pondera(r, s, q[a], stratum, &pondera[a * II]);
            }
        }
        n = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(p[I], p[ZEPHYRUM]),
            stereometria_subtrahere(p[II], p[ZEPHYRUM])));
        statua_structor_triangulum(structor,
            c->materiae[stratum][tinctus], p[ZEPHYRUM], p[I], p[II],
            stereometria_subtrahere(p[ZEPHYRUM], n),
            c->picta ? pondera : NIHIL);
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
               Colores  colores;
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
            && _colores_parare(r, petitio, structor, labor, &colores)
            && _pingere(r, structor, solidum, &colores, anguli,
                triangula);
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
