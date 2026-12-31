/* genitor_conus_tofi.c - vide genitor_conus_tofi.h */
#include "genitor_conus_tofi.h"
#include "fixus.h"
#include "mathematica.h"
#include "solidum.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "tofus.h"
#include "tofus_superficies.h"
#include <math.h>
#include <string.h>

#define PAR_ALTITUDO    (TOFUS_PARAMETRA)
#define PAR_LATITUDO    (TOFUS_PARAMETRA + I)
#define PAR_PILEUS      (TOFUS_PARAMETRA + II)
#define PAR_COLLUM      (TOFUS_PARAMETRA + III)
#define PAR_SULCI       (TOFUS_PARAMETRA + IV)
#define PAR_CACUMINA    (TOFUS_PARAMETRA + V)
#define PAR_NUTUS       (TOFUS_PARAMETRA + VI)
#define PAR_CELLA       (TOFUS_PARAMETRA + VII)
#define PROPRIA         VIII

#define RIVUS_SULCORUM   701u
#define RIVUS_VENTRIS    709u
#define RIVUS_PILEI      719u
#define RIVUS_CACUMINUM  727u
#define RIVUS_FASCIARUM  733u
#define RIVUS_STRIARUM   739u

#define CACUMINA_MAXIMA  III
#define PUNCTA_MAXIMA    1500000.0f
#define INFRA_CELLAE     3.0f
#define PISCINA_LABORIS  ((memoriae_index)XVI * MXXIV * MXXIV)
#define LONGE            1000.0f
#define ACIES            0.0f
#define MIXTIO_MENSURARUM  5.3f
#define TEMPESTAS_VIS      1.0f
#define EXPOSITIO_PILEI  0.36f
#define EXPOSITIO_CONI   0.27f
#define UMOR_ALTE        2.2f
#define CIRCULUS         6.2831853f

#define FASCIAE          VII
#define FASCIARUM_COLORES  III
/* pileus obscurior tofo: petra durior et vetusta */
#define PILEI_CLARITAS   0.62f

hic_manens constans GenitorParametrum PARAMETRA_CONI[PROPRIA] = {
    { "altitudo", "6.1.9 height of the bed the caps come from (ft)",
        20.0f, 80.0f, 54.0f, 2.0f },
    { "latitudo", "6.1.9 width across the foot (ft)",
        14.0f, 50.0f, 36.0f, 1.0f },
    { "pileus", "width of the hard cap (ft), 0 = bare and pointed",
        0.0f, 24.0f, 13.0f, 0.5f },
    { "collum", "neck, share of the cap width",
        0.3f, 1.0f, 0.62f, 0.02f },
    { "sulci", "rain gullies down the sides (ft)",
        0.0f, 5.0f, 2.2f, 0.1f },
    { "cacumina", "cones on one foot", 1.0f, 3.0f, 1.0f, 1.0f },
    { "nutus", "lean of the top (ft)", 0.0f, 6.0f, 1.5f, 0.25f },
    { "cella", "mesh cell: 0 = 0.5 .. 3 = 0.18 units",
        0.0f, 3.0f, 1.0f, 1.0f }
};

nomen structura {
    f32 x;          /* medium pedis */
    f32 z;
    f32 pes;        /* radius ad humum */
    f32 summum;     /* cacumen corporis */
    f32 cervix;     /* radius corporis ad summum */
    f32 nutus_x;    /* motus cacuminis */
    f32 nutus_z;
    f32 pilei;      /* radius; 0 nudus */
    f32 crassus;    /* pileus dimidius altus */
    f32 pendet_x;   /* pileus inclinatus: altitudo per unitatem */
    f32 pendet_z;
} Cacumen;

nomen structura {
    constans f32* v;
             i32  semen;
             f32  gradus;
             f32  alta;       /* stratum pileorum */
             f32  sulci;
             f32  radius;     /* omnium, a medio */
             i32  cacuminum;
         Cacumen  cacumina[CACUMINA_MAXIMA];
} Conus;

nomen structura {
    s32 fasciae[FASCIARUM_COLORES];
    s32 pilei;
    b32 picta;
} Colores;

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
_radix (
    f32 v)
{
    redde (f32)sqrt((f64)_maior(0.0f, v));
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
_maior_lenis (
    f32 a,
    f32 b,
    f32 radius)
{
    f32 h = _maior(0.0f, radius - _absolutum(a - b)) / radius;

    redde _maior(a, b) + h * h * radius * 0.25f;
}

interior f32
_fortuna (
    constans Conus* c,
               s32  a,
               s32  b,
               i32  rivus)
{
    redde (f32)fixus_fortuitum((i32)a, (i32)b,
        fixus_dispersio(rivus, c->semen, ZEPHYRUM))
        / (f32)FIXUS_UNUM;
}

interior s32
_pavimentum (
    f32 v)
{
    s32 n = (s32)v;

    redde (f32)n > v ? n - I : n;
}

/* strepitus lenis duarum dimensionum, [-1, 1], periodo I */
interior f32
_strepitus (
    constans Conus* c,
               f32  p,
               f32  q,
               i32  rivus)
{
    s32 n = _pavimentum(p);
    s32 m = _pavimentum(q);
    f32 s = _gradatio(0.0f, 1.0f, p - (f32)n);
    f32 t = _gradatio(0.0f, 1.0f, q - (f32)m);
    f32 a = _fortuna(c, n, m, rivus);
    f32 b = _fortuna(c, n + I, m, rivus);
    f32 d = _fortuna(c, n, m + I, rivus);
    f32 e = _fortuna(c, n + I, m + I, rivus);

    a += (b - a) * s;
    d += (e - d) * s;
    redde 2.0f * (a + (d - a) * t) - 1.0f;
}

interior vacuum
_conum_parare (
                     Conus* c,
    constans GenitorPetitio* petitio)
{
    constans f32* v = petitio->valores;
             f32  pes;
             f32  pileus;
             f32  directio;
             i32  k;

    memset(c, ZEPHYRUM, magnitudo(Conus));
    c->v      = v;
    c->semen  = petitio->semen;
    c->alta   = tofus_unitates(v[PAR_ALTITUDO]);
    c->sulci  = tofus_unitates(v[PAR_SULCI]);
    c->cacuminum  = (i32)fixus_coge((s32)(v[PAR_CACUMINA] + 0.5f), I,
        CACUMINA_MAXIMA);
    pes     = tofus_unitates(v[PAR_LATITUDO]) * 0.5f;
    pileus  = tofus_unitates(v[PAR_PILEUS]) * 0.5f;
    directio  = CIRCULUS * _fortuna(c, ZEPHYRUM, ZEPHYRUM,
        RIVUS_CACUMINUM);
    per (k = ZEPHYRUM; k < c->cacuminum; k++)
    {
        Cacumen* q = &c->cacumina[k];
            f32  a = directio + CIRCULUS * ((f32)k + 0.4f
                * _fortuna(c, (s32)k, I, RIVUS_CACUMINUM))
                / (f32)c->cacuminum;
            f32 b = CIRCULUS * _fortuna(c, (s32)k, II,
                RIVUS_CACUMINUM);
            f32 fortuna = _fortuna(c, (s32)k, III, RIVUS_CACUMINUM);
            f32 nutus = tofus_unitates(v[PAR_NUTUS])
                * (0.4f + 0.6f * _fortuna(c, (s32)k, IV,
                    RIVUS_CACUMINUM));

        q->pes = pes;
        si (c->cacuminum > I)
        {
            /* pes communis: coni inter se coeunt */
            q->pes  = pes * (0.62f + 0.16f * fortuna);
            q->x    = pes * 0.52f * (f32)cos((f64)a);
            q->z    = pes * 0.52f * (f32)sin((f64)a);
        }
        q->nutus_x = nutus * (f32)cos((f64)b);
        q->nutus_z = nutus * (f32)sin((f64)b);
        /* pileus fere omnibus manet, sed non cuique (6.1.9) */
        si (pileus > 0.25f && (k == ZEPHYRUM || fortuna < 0.55f))
        {
            q->pilei     = _minor(pileus * (0.85f + 0.3f * fortuna),
                q->pes * 0.8f);
            q->crassus   = q->pilei * (0.36f + 0.16f * _fortuna(c,
                (s32)k, V, RIVUS_CACUMINUM));
            q->summum = c->alta - q->crassus;
            q->cervix = q->pilei * v[PAR_COLLUM];
            q->pendet_x  = 0.22f * (_fortuna(c, (s32)k, VI,
                RIVUS_CACUMINUM) - 0.5f);
            q->pendet_z  = 0.22f * (_fortuna(c, (s32)k, VII,
                RIVUS_CACUMINUM) - 0.5f);
        }
        alioquin
        {
            q->summum = c->alta * (0.72f + 0.16f * fortuna);
            q->cervix = _minor(0.7f, q->pes * 0.14f);
        }
        c->radius = _maior(c->radius, _radix(q->x * q->x + q->z * q->z)
            + _maior(q->pes * 1.16f + c->sulci * 0.3f, q->pilei * 1.3f
                + nutus));
    }
}

/* fascia ad altitudinem y: a strato pileorum deorsum. *pars: quanta
 * fascia transiit, [0, 1] */
interior s32
_fascia (
    constans Conus* c,
               f32  y,
               f32* pars)
{
    /* crassitudines inaequales, unitates */
    hic_manens constans f32 CRASSAE[FASCIAE] = {
        6.4f, 1.3f, 4.6f, 1.9f, 7.2f, 1.1f, 3.6f
    };
    f32 infra  = c->alta - y;
    s32 k      = ZEPHYRUM;

    dum (k < XL && infra > CRASSAE[k % FASCIAE])
    {
        infra -= CRASSAE[k % FASCIAE];
        k++;
    }
    *pars = _maior(0.0f, infra) / CRASSAE[k % FASCIAE];
    redde k;
}

/* corpus unum: negativum intus */
interior f32
_corpus_extra (
    constans Conus* c,
               s32  index,
               f32  x,
               f32  y,
               f32  z)
{
    constans Cacumen* q = &c->cacumina[index];
                 f32  t = _maior(0.0f, _minor(1.0f, y / q->summum));
                 f32  dx = x - q->x - q->nutus_x * t * t;
                 f32  d_z = z - q->z - q->nutus_z * t * t;
                 f32  rho = _radix(dx * dx + d_z * d_z);
                 f32  u = rho > 0.01f ? dx / rho : 1.0f;
                 f32  w = rho > 0.01f ? d_z / rho : 0.0f;
                 f32  s = 1.0f - t;
                 f32  profundum = 13.5f * (f32)index;
                 f32  radius;
                 f32  sulcus;
                 f32  pars;
                 s32  fascia;

    /* latera LX .. LXX graduum, ad pedem paulum latiora */
    radius = q->cervix + (q->pes - q->cervix) * (0.86f * s
        + 0.14f * s * s * s * s * s);
    /* venter inaequalis: conus non tornatus est */
    radius *= 1.0f + 0.17f * _strepitus(c, 1.3f * u + 20.5f
        + profundum, 1.3f * w + y / 11.0f, RIVUS_VENTRIS)
        + 0.06f * _strepitus(c, 3.1f * u + 30.5f + profundum, 3.1f * w
            + y / 3.7f, RIVUS_VENTRIS);
    /* sulci pluviae: angusti, inter dorsa rotunda; deorsum
     * altiores, sub pileo nulli */
    sulcus = 1.0f - _absolutum(_strepitus(c, 3.4f * u + 40.5f
        + profundum, 3.4f * w + 9.5f + y / 19.0f, RIVUS_SULCORUM));
    sulcus *= sulcus;
    radius -= c->sulci * sulcus * sulcus * (0.12f + 0.88f
        * _gradatio(0.0f, 0.75f, s)) * _minor(1.0f, radius / 3.0f);
    /* fasciae tenues durae paulum prodeunt */
    fascia = _fascia(c, y, &pars);
    si (fascia & I)
    {
        /* alibi labrum, alibi nihil: anulus aequalis tornatus
         * videretur */
        radius += 0.34f * _gradatio(0.0f, 0.3f, pars)
            * (1.0f - _gradatio(0.7f, 1.0f, pars)) * _maior(0.0f,
                0.3f + _strepitus(c, 2.2f * u + 70.5f + profundum,
                    2.2f * w + (f32)fascia * 3.0f, RIVUS_FASCIARUM));
    }
    redde _maior_lenis((rho - radius) * 0.92f, y - q->summum
        - (q->pilei > 0.0f ? 0.3f : 0.0f), q->pilei > 0.0f ? 0.1f
            : 1.1f);
}

/* pileus: saxum latum, inclinatum, angulis paucis */
interior f32
_pileus_extra (
    constans Conus* c,
               s32  index,
               f32  x,
               f32  y,
               f32  z)
{
    constans Cacumen* q       = &c->cacumina[index];
                 f32  dx      = x - q->x - q->nutus_x;
                 f32  d_z     = z - q->z - q->nutus_z;
                 f32  planum  = -LONGE;
                 f32  altum;
                 s32  k;

    /* latera plana VI, quodque sua distantia: saxum fractum */
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 a = CIRCULUS * ((f32)k + 0.7f * _fortuna(c, k, (s32)index
            * IV, RIVUS_PILEI)) / 6.0f;
        f32 d = q->pilei * (0.8f + 0.25f * _fortuna(c, k, (s32)index
            * IV + I, RIVUS_PILEI));

        /* infra recedit, supra paulum */
        planum = _maior(planum, dx * (f32)cos((f64)a)
            + d_z * (f32)sin((f64)a) - d
            + 0.35f * _absolutum(y - c->alta + q->crassus * 0.8f));
    }
    altum = y - (c->alta - q->crassus) - q->pendet_x * dx
        - q->pendet_z * d_z;
    altum = _maior(altum - q->crassus * (1.0f + 0.16f * _strepitus(c,
        dx / 1.7f, d_z / 1.7f, RIVUS_PILEI + I)), -altum - q->crassus);
    redde _maior_lenis(planum, altum, 0.7f) + 0.14f * _strepitus(c,
        (dx + d_z) / 0.9f, y / 0.8f, RIVUS_PILEI + II);
}

/* totum; *pilei: superficies proxima pilei est */
interior f32
_extra (
    constans Conus* c,
               f32  x,
               f32  y,
               f32  z,
               b32* pilei)
{
    f32 corpus = LONGE;
    f32 summus = LONGE;
    s32 k;

    per (k = ZEPHYRUM; k < (s32)c->cacuminum; k++)
    {
        constans Cacumen* q = &c->cacumina[k];

        /* coni vicini leniter coeunt: minimum lene */
        corpus = -_maior_lenis(-corpus, -_corpus_extra(c, k, x, y, z),
            1.2f);
        si (q->pilei > 0.0f && y > q->summum - q->crassus * 3.0f)
        {
            summus = _minor(summus, _pileus_extra(c, k, x, y, z));
        }
    }
    *pilei = summus < corpus;
    redde _minor(corpus, summus);
}

interior Solidum*
_craticulam_creare (
      Conus* c,
    Piscina* labor)
{
    hic_manens constans f32 GRADUS[IV] = { 0.5f, 0.35f, 0.25f, 0.18f };
                        s32 conatus;

    c->gradus = GRADUS[fixus_coge((s32)(c->v[PAR_CELLA] + 0.5f),
        ZEPHYRUM, III)];
    per (conatus = ZEPHYRUM; conatus < XXIV; conatus++)
    {
        f32 g     = c->gradus;
        f32 semi  = c->radius + II * g;
        f32 lata  = 2.0f * semi / g + 2.0f;
        f32 alta  = (c->alta + 1.5f + (INFRA_CELLAE + 3.0f) * g) / g
            + 2.0f;

        si (lata * alta * lata < PUNCTA_MAXIMA)
        {
            redde solidum_creare(labor, (s32)lata, (s32)alta,
                (s32)lata, g, stereometria_vector(-semi,
                    -(INFRA_CELLAE + 1.0f) * g, -semi));
        }
        c->gradus *= 1.12f;
    }
    redde NIHIL;
}

interior vacuum
_corpus_implere (
    constans Conus* c,
           Solidum* s)
{
    s32 i;
    s32 j;
    s32 k;
    b32 pilei;

    per (k = ZEPHYRUM; k < s->longa; k++)
    {
        per (j = ZEPHYRUM; j < s->alta; j++)
        {
            f32* linea = &s->valores[(k * s->alta + j) * s->lata];

            per (i = ZEPHYRUM; i < s->lata; i++)
            {
                linea[i] = _extra(c, s->origo.x + (f32)i * s->gradus,
                    s->origo.y + (f32)j * s->gradus, s->origo.z
                        + (f32)k * s->gradus, &pilei);
            }
        }
    }
}

/* textura una faciei; -I si deficit */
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
    /* semen unum: coni omnes texturas easdem habent, vocans eas
     * communicare potest */
    p.semen   = ZEPHYRUM;
    p.latus   = TOFUS_SUPERFICIES_LATUS;
    p.facies  = facies;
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

interior b32
_colores_parare (
    constans GenitorPetitio* petitio,
             StatuaStructor* structor,
                    Piscina* labor,
                    Colores* exitus)
{
    /* lux caeli sola lacteum viridem faceret: calefit */
    hic_manens constans f32  CALOR[III]  = { 1.0f, 0.94f, 0.88f };
               constans f32* v           = petitio->valores;
                        f32  color[III];
                        f32  pallidus[III];
                        s32  mollis;
                        s32  dura;
                        i32  k;
                        i32  a;

    exitus->picta = v[TOFUS_COLOR] >= 0.5f;
    si (!exitus->picta)
    {
        tofus_color(v, color);
        exitus->pilei = statua_structor_materia(structor,
            color[ZEPHYRUM], color[I], color[II], FALSUM);
        per (k = ZEPHYRUM; k < FASCIARUM_COLORES; k++)
        {
            exitus->fasciae[k] = exitus->pilei;
        }
        redde exitus->pilei >= ZEPHYRUM;
    }
    mollis  = _texturam_addere(petitio, structor, labor,
        TOFUS_FACIES_MOLLIS);
    dura    = _texturam_addere(petitio, structor, labor,
        TOFUS_FACIES_DURA);
    si (mollis < ZEPHYRUM || dura < ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < FASCIARUM_COLORES; k++)
    {
        /* pallida, rosea, pallida altera */
        tofus_colorem_strati(v, k == II ? IV : ZEPHYRUM, k == I,
            color);
        tofus_colorem_strati(v, ZEPHYRUM, FALSUM, pallidus);
        per (a = ZEPHYRUM; a < III; a++)
        {
            color[a] = (k == I ? 0.65f * color[a] + 0.35f * pallidus[a]
                : color[a]) * CALOR[a];
        }
        exitus->fasciae[k] = statua_structor_materia_similis(structor,
            mollis, color[ZEPHYRUM], color[I], color[II]);
        si (exitus->fasciae[k] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    tofus_colorem_strati(v, ZEPHYRUM, VERUM, color);
    per (a = ZEPHYRUM; a < III; a++)
    {
        color[a] *= PILEI_CLARITAS;
    }
    exitus->pilei = statua_structor_materia_similis(structor, dura,
        color[ZEPHYRUM], color[I], color[II]);
    redde exitus->pilei >= ZEPHYRUM;
}

/* quanta pars caeli e loco videatur, [0, 1]; n normalis foras */
interior f32
_aperturam (
      constans Solidum* s,
    StereometriaVector  p,
    StereometriaVector  n)
{
    hic_manens constans f32 GRADUS_RADII[IV] = {
        0.6f, 1.3f, 2.6f, 4.5f
    };
    f32 aperti = 0.0f;
    s32 a;
    i32 k;

    per (a = ZEPHYRUM; a < V; a++)
    {
        /* radii: sursum, foras, et in latera utraque */
                       f32 latus = a < II ? 0.0f : a == II ? 0.9f
                           : a == III ? -0.9f : 0.0f;
                       f32 sursum = a == ZEPHYRUM ? 1.6f
                           : a == IV ? 0.1f : 0.6f;
        StereometriaVector d = stereometria_normalizare(
            stereometria_vector(n.x - n.z * latus, n.y + sursum,
                n.z + n.x * latus));
        f32 pars = 1.0f;

        per (k = ZEPHYRUM; k < IV; k++)
        {
            f32 t = GRADUS_RADII[k];

            si (solidum_legere(s, stereometria_addere(p,
                stereometria_addere(stereometria_scalare(n,
                    s->gradus), stereometria_scalare(d, t)))) < 0.0f)
            {
                pars = t / 5.5f;
                frange;
            }
        }
        aperti += pars / 5.0f;
    }
    redde aperti;
}

/* stria pluviae a collo deorsum, [-1, 1]: obscura positiva */
interior f32
_striam (
         constans Conus* c,
     StereometriaVector  p)
{
    f32 descensus  = (c->alta - p.y) / c->alta;
    f32 rho        = _radix(p.x * p.x + p.z * p.z) + 0.01f;
    f32 vis       = _strepitus(c, 4.5f * p.x / rho + 60.5f, 4.5f * p.z
        / rho + p.y / 30.0f, RIVUS_STRIARUM);

    vis = vis > 0.25f ? (vis - 0.25f) / 0.75f
        : vis < -0.4f ? (vis + 0.4f) / 0.6f : 0.0f;
    redde vis * c->v[TOFUS_STRIAE] * 1.6f * (1.0f - _gradatio(0.25f,
        0.9f, descensus));
}

interior vacuum
_pingere (
                  constans Conus* c,
                  StatuaStructor* structor,
                constans Solidum* s,
                constans Colores* colores,
     constans StereometriaVector* anguli,
                             i32  triangula)
{
    f32 imum = -INFRA_CELLAE * c->gradus;
    i32 t;
    i32 a;

    per (t = ZEPHYRUM; t < triangula; t++)
    {
        constans StereometriaVector* q = &anguli[t * III];
                 StereometriaVector  n;
                 StereometriaVector  medium;
                                f32  pondera[VI];
                                f32  pars;
                                s32  materia;
                                s32  fascia;
                                b32  pilei;

        si (   q[ZEPHYRUM].y < imum && q[I].y < imum
            && q[II].y < imum)
        {
            perge;
        }
        medium = stereometria_scalare(stereometria_addere(q[ZEPHYRUM],
            stereometria_addere(q[I], q[II])), 1.0f / 3.0f);
        n      = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(q[I], q[ZEPHYRUM]),
            stereometria_subtrahere(q[II], q[ZEPHYRUM])));
        (vacuum)_extra(c, medium.x, medium.y, medium.z, &pilei);
        fascia  = _fascia(c, medium.y + 0.35f * _strepitus(c, medium.x
            / 5.0f, medium.z / 5.0f, RIVUS_FASCIARUM), &pars);
        materia = pilei ? colores->pilei
            : colores->fasciae[fascia & I ? I
                : (fascia / II) & I ? II : ZEPHYRUM];
        per (a = ZEPHYRUM; colores->picta && a < III; a++)
        {
            f32 umor = c->v[TOFUS_UMOR] * (1.0f - _gradatio(0.2f,
                UMOR_ALTE, q[a].y));
            f32 stria = pilei ? 0.0f : _striam(c, q[a]);

            pondera[a * II] = (pilei ? EXPOSITIO_PILEI
                : EXPOSITIO_CONI) * _minor(1.0f, 0.1f + 0.95f
                    * _aperturam(s, q[a], n)) * (1.0f - 0.8f * umor)
                * (1.0f - 0.6f * _maior(-0.6f, _minor(1.0f, stria)));
            pondera[a * II + I] = 0.0f;
        }
        statua_structor_triangulum(structor, materia, q[ZEPHYRUM],
            q[I], q[II], stereometria_subtrahere(q[ZEPHYRUM], n),
            colores->picta ? pondera : NIHIL);
    }
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
        StatuaStructor* structor = statua_structor_creare(piscina);
               Piscina* labor;
               Solidum* solidum;
                 Conus  conus;
               Colores  colores;
    StereometriaVector* anguli;
                   i32  triangula;
                   b32  bene;

    si (!structor)
    {
        redde NIHIL;
    }
    labor = piscina_generare_dynamicum("genitor_conus_tofi",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde NIHIL;
    }
    _conum_parare(&conus, petitio);
    solidum  = _craticulam_creare(&conus, labor);
    bene     = solidum != NIHIL;
    si (bene)
    {
        _corpus_implere(&conus, solidum);
        (vacuum)solidum_purgare(solidum, 0.0f);
        bene = solidum_reticulum_acutum(solidum, labor, ACIES, &anguli,
                &triangula)
            && triangula > ZEPHYRUM
            && _colores_parare(petitio, structor, labor, &colores);
    }
    si (bene)
    {
        _pingere(&conus, structor, solidum, &colores, anguli,
            triangula);
    }
    piscina_destruere(labor);
    redde bene && statua_structor_triangula(structor) > ZEPHYRUM
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_conus_tofi (vacuum)
{
    hic_manens constans Genitor CONUS = {
        "conus_tofi", "tuff cone or pillar, bare or under a hard cap",
        PARAMETRA_CONI, PROPRIA, _gignere, &TOFUS_FAMILIA,
        "6.1.9 cone", VERUM
    };

    redde &CONUS;
}
