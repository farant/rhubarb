/* genitor_acus_graniti.c - vide genitor_acus_graniti.h */
#include "genitor_acus_graniti.h"
#include "granitum.h"
#include "granitum_moles.h"
#include "mathematica.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define PAR_LATITUDO    (GRANITUM_PARAMETRA)
#define PAR_ALTITUDO    (GRANITUM_PARAMETRA + I)
#define PAR_COLUMNA     (GRANITUM_PARAMETRA + II)
#define PAR_ACUMEN      (GRANITUM_PARAMETRA + III)
#define PAR_PINNAE      (GRANITUM_PARAMETRA + IV)
#define PAR_DENSITAS    (GRANITUM_PARAMETRA + V)
#define PAR_ELONGATIO   (GRANITUM_PARAMETRA + VI)
#define PAR_FRACTURA    (GRANITUM_PARAMETRA + VII)
#define PAR_RUINA       (GRANITUM_PARAMETRA + VIII)
#define PAR_VESTIS      (GRANITUM_PARAMETRA + IX)
#define PAR_CELLA       (GRANITUM_PARAMETRA + X)
#define PROPRIA         XI

#define PARTES_MAXIMAE  400
#define PLANA_PARTIS    IX
#define PARTES_COLUMNAE III
#define PI_VERUS        3.14159265f

#define RIVUS_LOCI      1097u
#define RIVUS_FORMAE    1103u
#define RIVUS_CUTIS     1109u
#define RIVUS_SAXORUM   1117u

hic_manens constans GenitorParametrum PARAMETRA_ACUUM[PROPRIA] = {
    { "latitudo", "width of the cluster (ft)",
        30.0f, 240.0f, 100.0f, 5.0f },
    { "altitudo", "7.3.2 height of the highest spire (ft)",
        30.0f, 400.0f, 170.0f, 10.0f },
    { "columna", "7.3.1 width of one column (ft)",
        6.0f, 50.0f, 22.0f, 1.0f },
    { "acumen", "7.3.3 pillars to pointed needles",
        0.0f, 1.0f, 0.6f, 0.05f },
    { "pinnae", "7.3.4 columns joined into fins",
        0.0f, 1.0f, 0.35f, 0.05f },
    { "densitas", "7.3.7 scattered to a dense massif",
        0.0f, 1.0f, 0.7f, 0.05f },
    { "elongatio", "length of the cluster over its width",
        1.0f, 3.0f, 1.4f, 0.1f },
    { "fractura", "broken edges and ledges",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "ruina", "broken rock at the foot", 0.0f, 1.0f, 0.5f, 0.05f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 1.0f, 1.0f },
    { "cella", "mesh cell: 0 coarse .. 3 fine",
        0.0f, 3.0f, 2.0f, 1.0f }
};

/* solidum convexum: pars columnae */
nomen structura {
    PolyhedrumPlanum plana[PLANA_PARTIS];
                 f32 x;         /* axis */
                 f32 z;
                 f32 ambitus;   /* radius circa axem, cum nutu */
                 f32 summum;
} Pars;

nomen structura {
     i32 semen;
     f32 alta;
     f32 fractura;
     f32 ruina;
     f32 a;            /* semiaxes acervi */
     f32 b;
     f32 s;
     f32 c;
     f32 columna;
     i32 partium;
    Pars partes[PARTES_MAXIMAE];
} Acus;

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
_fortuna (
    constans Acus* q,
              s32  a,
              s32  b,
              i32  rivus)
{
    redde granitum_moles_fortuna(q->semen, a, b, rivus);
}

/* planum quod per punctum transit */
interior PolyhedrumPlanum
_planum (
    f32 n_x,
    f32 n_y,
    f32 n_z,
    f32 x,
    f32 y,
    f32 z)
{
    PolyhedrumPlanum p;

    p.normalis   = stereometria_normalizare(stereometria_vector(n_x,
        n_y, n_z));
    p.distantia  = stereometria_productum(p.normalis,
        stereometria_vector(x, y, z));
    redde p;
}

/* columna una: partes nidificatae, quaeque superior tenuior et
 * altior, ad latus fortuitum mota (humeri in uno latere) */
interior vacuum
_columnam_addere (
          Acus* q,
    constans f32* v,
           s32  clavis,
           f32  x,
           f32  z,
           f32  semi_a,
           f32  semi_b,
           f32  alta)
{
    f32 acumen   = v[PAR_ACUMEN];
    f32 motus_a  = _fortuna(q, clavis, I, RIVUS_FORMAE) - 0.5f;
    f32 motus_b  = _fortuna(q, clavis, II, RIVUS_FORMAE) - 0.5f;
    f32 nutus_x = 0.05f * (_fortuna(q, clavis, III, RIVUS_FORMAE)
        - 0.5f);
    f32 nutus_z = 0.05f * (_fortuna(q, clavis, IV, RIVUS_FORMAE)
        - 0.5f);
    s32 k;

    per (k = ZEPHYRUM; k < PARTES_COLUMNAE; k++)
    {
        /* k = 0: tenuis et altissima */
        s32 c = clavis * IV + k;
        f32 tenuitas = 1.0f - 0.27f * (f32)(PARTES_COLUMNAE - I - k)
            * (0.7f + 0.6f * q->fractura);
        f32 h = alta * (k == ZEPHYRUM ? 1.0f : k == I ? 0.66f + 0.22f
            * _fortuna(q, c, V, RIVUS_FORMAE) : 0.36f + 0.3f
                * _fortuna(q, c, V, RIVUS_FORMAE));
         f32  a    = semi_a * tenuitas;
         f32  b    = semi_b * tenuitas;
         f32  m_a  = motus_a * (semi_a - a) * 1.7f;
         f32  m_b  = motus_b * (semi_b - b) * 1.7f;
         f32  p_x  = x + q->c * m_a - q->s * m_b;
         f32  p_z  = z + q->s * m_a + q->c * m_b;
        Pars* t;
         s32  n;

        si (q->partium >= PARTES_MAXIMAE)
        {
            redde;
        }
        t = &q->partes[q->partium];
        per (n = ZEPHYRUM; n < IV; n++)
        {
            f32 signum  = (n & I) ? 1.0f : -1.0f;
            f32 semi    = n < II ? a : b;
            f32 d_x     = signum * (n < II ? q->c : -q->s);
            f32 d_z     = signum * (n < II ? q->s : q->c);
            /* latus paulum versum et introrsum inclinatum */
            f32 obliquum = 0.3f * (_fortuna(q, c, VI + n, RIVUS_FORMAE)
                - 0.5f);
            f32 surgit = 0.015f + acumen * (semi / alta) * (0.25f
                + 0.75f * _fortuna(q, c, X + n, RIVUS_FORMAE));

            t->plana[n] = _planum(d_x - obliquum * d_z, surgit, d_z
                + obliquum * d_x, p_x + d_x * semi, 0.0f, p_z + d_z
                * semi);
        }
        /* anguli duo abscissi, ut sectio non quadrata sit */
        per (n = IV; n < VI; n++)
        {
            f32 w = _fortuna(q, c, XIV + n, RIVUS_FORMAE);
            f32 g = PI_VERUS * ((f32)(n - IV) + 0.25f + 0.5f * (w
                < 0.5f ? 0.0f : 1.0f));
            f32 u    = (f32)mathematica_cosinus((f64)g);
            f32 o    = (f32)mathematica_sinus((f64)g);
            f32 d_x  = q->c * u - q->s * o;
            f32 d_z  = q->s * u + q->c * o;
            f32 r = (0.88f + 0.35f * w) * (f32)sqrt((f64)(a * a + b
                * b)) * 0.8f;

            t->plana[n] = _planum(d_x, 0.03f + acumen * r / alta * 0.7f,
                d_z, p_x + d_x * r, 0.0f, p_z + d_z * r);
        }
        /* cacumen: tria plana ardua versus apicem non medium */
        per (n = VI; n < PLANA_PARTIS; n++)
        {
            f32 g = 2.0f * PI_VERUS * ((f32)(n - VI) + 0.8f
                * _fortuna(q, c, XX + n, RIVUS_FORMAE)) / 3.0f;
            f32 ardua = k == ZEPHYRUM ? 0.25f + (1.0f - acumen) * 0.5f
                + 0.35f * _fortuna(q, c, XXIV + n, RIVUS_FORMAE)
                : 0.5f + 0.8f * _fortuna(q, c, XXIV + n, RIVUS_FORMAE);

            t->plana[n] = _planum((f32)mathematica_cosinus((f64)g),
                ardua, (f32)mathematica_sinus((f64)g), p_x + a * 0.3f
                    * motus_b + nutus_x * h, h, p_z + b * 0.3f * motus_a
                    + nutus_z * h);
        }
        t->x = p_x;
        t->z = p_z;
        t->ambitus  = 1.25f * (f32)sqrt((f64)(a * a + b * b)) + 0.05f
            * alta;
        t->summum   = h;
        q->partium++;
    }
}

interior f32
_acervus (
          constans Acus* q,
     StereometriaVector  p)
{
    /* fragmenta ad pedem: conus humilis, declivitas XXXIV graduum */
    f32 x = (p.x * q->c + p.z * q->s) / (q->a + 1.0f);
    f32 z = (p.z * q->c - p.x * q->s) / (q->b + 1.0f);
    f32 r = (f32)sqrt((f64)(x * x + z * z));
    f32 lobus = 0.3f * granitum_moles_strepitus(stereometria_vector(x
        * 1.7f, 0.5f, z * 1.7f), RIVUS_CUTIS + IV + q->semen);
    f32 h = (1.0f + lobus - r) * q->b * 0.6f
        + q->alta * 0.11f * q->ruina
        + 1.6f * granitum_moles_strepitus(stereometria_vector(p.x
            / 11.0f, 0.5f, p.z / 11.0f), RIVUS_CUTIS + II + q->semen)
        + 0.5f * granitum_moles_strepitus(stereometria_vector(p.x
            / 2.7f, 0.5f, p.z / 2.7f), RIVUS_CUTIS + III + q->semen);

    /* sub cacumine ipso acervus nihil refert */
    h = _minor(h, q->alta * 0.17f * q->ruina + 1.5f);
    redde (p.y - h) * 0.82f;
}

interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p)
{
    constans Acus* q        = (constans Acus*)contextus;
              f32  optimum  = 1000.0f;
              f32  cutis    = 0.0f;
              i32  k;
              i32  n;

    /* cutis fracta: laminae erectae, gradus abrupti */
    si (q->fractura > 0.0f)
    {
        f32 u = p.x * q->c + p.z * q->s;
        f32 w = p.z * q->c - p.x * q->s;
        f32 s = granitum_moles_strepitus(stereometria_vector(u / 3.7f,
            p.y / 13.0f, w / 3.7f), RIVUS_CUTIS + q->semen);

        cutis = q->fractura * (0.75f * (f32)floor((f64)(s * 2.2f))
            + 0.25f * granitum_moles_strepitus(stereometria_vector(u
                / 1.3f, p.y / 2.9f, w / 1.3f), RIVUS_CUTIS + I
                    + q->semen));
    }
    per (k = ZEPHYRUM; k < q->partium; k++)
    {
        constans Pars* t = &q->partes[k];
                  f32  x = p.x - t->x;
                  f32  z = p.z - t->z;
                  f32  d = p.y - t->summum;

        /* cylindrus circumscriptus: pars longinqua non rogatur */
        si (d > optimum)
        {
            perge;
        }
        si (   optimum + t->ambitus > 0.0f && x * x + z * z > (optimum
            + t->ambitus) * (optimum + t->ambitus))
        {
            perge;
        }
        d = -1000.0f;
        per (n = ZEPHYRUM; n < PLANA_PARTIS && d < optimum; n++)
        {
            d = _maior(d, stereometria_productum(t->plana[n].normalis,
                p) - t->plana[n].distantia);
        }
        optimum = _minor(optimum, d);
    }
    optimum -= cutis;
    si (q->ruina > 0.0f)
    {
        optimum = _minor(optimum, _acervus(q, p));
    }
    redde optimum;
}

interior vacuum
_saxa (
    constans vacuum* contextus,
            Solidum* solidum)
{
    constans Acus* q        = (constans Acus*)contextus;
              f32  maximum  = _minor(q->columna * 0.26f, 4.5f);
              s32  k;

    granitum_moles_ruinam(solidum, (s32)(q->ruina * 50.0f), maximum,
        q->b * 0.2f + 2.0f, 0.0f, 2.0f * PI_VERUS, q->semen
            + RIVUS_SAXORUM);
    /* in clivo ipso, inter columnas et pedem */
    per (k = ZEPHYRUM; k < (s32)(q->ruina * 190.0f); k++)
    {
        f32 g = 2.0f * PI_VERUS * _fortuna(q, k, I, RIVUS_SAXORUM);
        f32 r = 0.62f + 0.42f * _fortuna(q, k, II, RIVUS_SAXORUM);
        f32 f = _fortuna(q, k, III, RIVUS_SAXORUM);
        f32 m = _maior(solidum->gradus * 1.4f, maximum * (0.25f
            + 0.75f * f * f * f));
        f32 a = q->a * r * (f32)mathematica_cosinus((f64)g);
        f32 b = q->b * r * (f32)mathematica_sinus((f64)g);
        f32 x = q->c * a - q->s * b;
        f32 z = q->s * a + q->c * b;
        f32 y = granitum_moles_solum(solidum, x, z);

        /* in columna ipsa saxum non stat */
        si (y > q->alta * 0.2f)
        {
            perge;
        }
        granitum_moles_lapidem(solidum, stereometria_vector(x, y + m
            * 0.2f, z), stereometria_vector(m * 1.3f, m * 0.7f, m),
            q->semen * XXXI + (i32)k);
    }
}

interior vacuum
_acus_parare (
                       Acus* q,
    constans GenitorPetitio* petitio)
{
    constans f32* v          = petitio->valores;
             f32  spatium    = granitum_unitates(v[PAR_COLUMNA]);
             f32  spatium_a  = spatium * (1.0f + 0.9f * v[PAR_PINNAE]);
             f32  spatium_b  = spatium * (1.0f - 0.4f * v[PAR_PINNAE]);
             f32  corpus_a;
             f32  corpus_b;
             f64  s;
             f64  c;
             s32  i;
             s32  j;
             s32  n;
             s32  m;

    memset(q, ZEPHYRUM, magnitudo(*q));
    q->semen     = petitio->semen;
    q->alta      = granitum_unitates(v[PAR_ALTITUDO]);
    q->fractura  = v[PAR_FRACTURA];
    q->ruina     = v[PAR_RUINA];
    q->columna   = spatium;
    mathematica_sinus_cosinus((f64)v[GRANITUM_DIRECTIO] * (f64)PI_VERUS
        / 180.0, &s, &c);
    q->s      = (f32)s;
    q->c      = (f32)c;
    corpus_b  = granitum_unitates(v[PAR_LATITUDO]) * 0.5f;
    corpus_a  = corpus_b * v[PAR_ELONGATIO];
    q->a      = corpus_a + q->alta * 0.14f * q->ruina;
    q->b      = corpus_b + q->alta * 0.14f * q->ruina;
    n         = (s32)(corpus_a / spatium_a) + I;
    m         = (s32)(corpus_b / spatium_b) + I;
    per (j = -m; j <= m; j++)
    {
        per (i = -n; i <= n; i++)
        {
            s32 clavis = (j + m) * (II * n + I) + i + n;
            f32 a = ((f32)i + 0.5f * (_fortuna(q, clavis, I,
                RIVUS_LOCI) - 0.5f) + (j & I ? 0.4f : 0.0f))
                    * spatium_a;
            f32 b = ((f32)j + 0.4f * (_fortuna(q, clavis, II,
                RIVUS_LOCI) - 0.5f)) * spatium_b;
            f32 r = (f32)sqrt((f64)(a * a / (corpus_a * corpus_a)
                + b * b / (corpus_b * corpus_b)));
            f32 fortuna  = _fortuna(q, clavis, III, RIVUS_LOCI);
            b32 summa    = i == ZEPHYRUM && j == ZEPHYRUM;
            f32 alta;

            si (r > 1.0f && !summa)
            {
                perge;
            }
            /* rarae: quaedam columnae iam ceciderunt */
            si (   !summa && _fortuna(q, clavis, IV, RIVUS_LOCI)
                > 0.3f + 0.7f * v[PAR_DENSITAS])
            {
                perge;
            }
            alta = summa ? q->alta : q->alta * (0.96f - 0.62f * r)
                * (0.5f + 0.5f * fortuna);
            _columnam_addere(q, v, clavis, q->c * a - q->s * b,
                q->s * a + q->c * b, spatium_a * (0.5f + 0.13f
                    * _fortuna(q, clavis, V, RIVUS_LOCI)), spatium_b
                        * (0.52f + 0.13f * _fortuna(q, clavis, VI,
                            RIVUS_LOCI)), alta);
        }
    }
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    hic_manens constans f32  CELLAE[IV] = { 1.0f, 0.7f, 0.5f, 0.35f };
             StatuaStructor* structor = statua_structor_creare(piscina);
                       Acus* q = (Acus*)piscina_allocare(piscina,
                           magnitudo(Acus));
              GranitumMoles m;
                        f32 s;
                        f32 c;
                        f32 margo;

    si (!structor || !q)
    {
        redde NIHIL;
    }
    _acus_parare(q, petitio);
    memset(&m, ZEPHYRUM, magnitudo(m));
    margo        = q->columna * 0.8f + 5.0f + q->alta * 0.06f
        * q->ruina + q->b * 0.2f;
    s          = q->s < 0.0f ? -q->s : q->s;
    c          = q->c < 0.0f ? -q->c : q->c;
    m.valores  = petitio->valores;
    m.semen    = petitio->semen;
    m.summum.x   = (f32)sqrt((f64)(q->a * q->a * c * c + q->b * q->b
        * s * s)) + margo;
    m.summum.y   = q->alta + 1.0f;
    m.summum.z   = (f32)sqrt((f64)(q->a * q->a * s * s + q->b * q->b
        * c * c)) + margo;
    m.imum       = stereometria_vector(-m.summum.x, 0.0f,
        -m.summum.z);
    m.cella      = CELLAE[(i32)(petitio->valores[PAR_CELLA] + 0.5f)];
    m.vestis     = petitio->valores[PAR_VESTIS] >= 0.5f;
    m.expositio  = 6.0f;
    m.extra      = _extra;
    m.saxa       = _saxa;
    m.contextus  = q;
    redde granitum_molem_struere(&m, structor)
        ? statua_structor_finire(structor) : NIHIL;
}

constans Genitor*
genitor_acus_graniti (vacuum)
{
    hic_manens constans Genitor ACUS = {
        "acus_graniti", "granite spires and fins over broken rock",
        PARAMETRA_ACUUM, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "7.3 pinnacles", VERUM
    };

    redde &ACUS;
}
