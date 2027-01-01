/* genitor_strues_graniti.c - vide genitor_strues_graniti.h */
#include "genitor_strues_graniti.h"
#include "granitum.h"
#include "granitum_moles.h"
#include "mathematica.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define PAR_LONGITUDO   (GRANITUM_PARAMETRA)
#define PAR_LATITUDO    (GRANITUM_PARAMETRA + I)
#define PAR_ALTITUDO    (GRANITUM_PARAMETRA + II)
#define PAR_PILAE       (GRANITUM_PARAMETRA + III)
#define PAR_STRATUM     (GRANITUM_PARAMETRA + IV)
#define PAR_ROTUNDITAS  (GRANITUM_PARAMETRA + V)
#define PAR_EROSIO      (GRANITUM_PARAMETRA + VI)
#define PAR_HIATUS      (GRANITUM_PARAMETRA + VII)
#define PAR_LABANS      (GRANITUM_PARAMETRA + VIII)
#define PAR_RUINA       (GRANITUM_PARAMETRA + IX)
#define PAR_VESTIS      (GRANITUM_PARAMETRA + X)
#define PAR_CELLA       (GRANITUM_PARAMETRA + XI)
#define PROPRIA         XII

#define PILAE_MAXIMAE   V
#define STRATA_MAXIMA   XVI
#define PES_LIBER       6.0f    /* supra terram: nullum collum */
#define SAXA_MAXIMA     320
#define PI_VERUS        3.14159265f

#define RIVUS_PILARUM   1063u
#define RIVUS_STRATI    1069u
#define RIVUS_SAXI      1087u
#define RIVUS_CUTIS     1091u
#define RIVUS_CASUUM    1093u

hic_manens constans GenitorParametrum PARAMETRA_STRUIS[PROPRIA] = {
    { "longitudo", "7.2.3 length of the outcrop (ft)",
        12.0f, 160.0f, 64.0f, 2.0f },
    { "latitudo", "7.2.3 width of the outcrop (ft)",
        10.0f, 80.0f, 26.0f, 2.0f },
    { "altitudo", "7.2.2 height (ft)",
        8.0f, 100.0f, 34.0f, 2.0f },
    { "pilae", "separate stacks", 1.0f, 5.0f, 3.0f, 1.0f },
    { "stratum", "thickness of a block at the foot (ft)",
        2.0f, 14.0f, 7.0f, 0.5f },
    { "rotunditas", "7.2.5 square castle to round boulders",
        0.0f, 1.0f, 0.65f, 0.05f },
    { "erosio", "7.2.6 how far the stacks are worn back",
        0.0f, 1.0f, 0.45f, 0.05f },
    { "hiatus", "clefts between blocks (ft)",
        0.0f, 4.0f, 1.0f, 0.1f },
    { "labans", "8.3.1 chance of a balanced top block",
        0.0f, 1.0f, 0.6f, 0.05f },
    { "ruina", "7.2.4 fallen blocks round the foot",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 1.0f, 1.0f },
    { "cella", "mesh cell: 0 coarse .. 3 fine, 4 for far away",
        0.0f, 4.0f, 2.0f, 1.0f }
};

nomen structura {
    StereometriaVector centrum;
                   f32 semi[III];
                   f32 radius;       /* anguli rotundi */
                   f32 ambitus;      /* sphaera circumscripta */
                   f32 s;            /* gyrus */
                   f32 c;
                   f32 pendet_x;     /* inclinatio, per unitatem */
                   f32 pendet_z;
} Saxum;

nomen structura {
      i32 semen;
      f32 rotunditas;
      f32 ruina;
      f32 stratum;
      f32 alta;
      f32 dimidia_x;
      f32 dimidia_z;
      i32 saxorum;
    Saxum saxa[SAXA_MAXIMA];
} Strues;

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
    constans Strues* q,
                s32  a,
                s32  b,
                i32  rivus)
{
    redde granitum_moles_fortuna(q->semen, a, b, rivus);
}

interior vacuum
_saxum_addere (
    Strues* q,
       f32  x,
       f32  y,
       f32  z,
       f32  semi_x,
       f32  semi_y,
       f32  semi_z,
       f32  gyrus,
       f32  nutus)
{
    Saxum* t;
      s32  k = (s32)q->saxorum;
      f32  minimum;
      f64  s;
      f64  c;

    si (q->saxorum >= SAXA_MAXIMA)
    {
        redde;
    }
    t                  = &q->saxa[q->saxorum];
    t->centrum         = stereometria_vector(x, y, z);
    t->semi[ZEPHYRUM]  = semi_x;
    t->semi[I]         = semi_y;
    t->semi[II]        = semi_z;
    minimum            = _minor(semi_y, _minor(semi_x, semi_z));
    t->radius    = minimum * (0.12f + 0.86f * q->rotunditas)
        * (0.8f + 0.2f * _fortuna(q, k, I, RIVUS_SAXI));
    t->ambitus   = 1.08f * (f32)sqrt((f64)(semi_x * semi_x + semi_y
        * semi_y + semi_z * semi_z));
    mathematica_sinus_cosinus((f64)gyrus, &s, &c);
    t->s         = (f32)s;
    t->c         = (f32)c;
    t->pendet_x  = nutus * (_fortuna(q, k, II, RIVUS_SAXI) - 0.5f);
    t->pendet_z  = nutus * (_fortuna(q, k, III, RIVUS_SAXI) - 0.5f);
    q->saxorum++;
}

/* capsa rotunda; negativum intus */
interior f32
_saxum_extra (
        constans Saxum* t,
    StereometriaVector  p)
{
    f32 d[III];
    f32 extra  = 0.0f;
    f32 intus  = -1000.0f;
    f32 x      = p.x - t->centrum.x;
    f32 z      = p.z - t->centrum.z;
    s32 k;

    d[ZEPHYRUM]  = x * t->c + z * t->s;
    d[II]        = z * t->c - x * t->s;
    d[I]         = p.y - t->centrum.y - t->pendet_x * d[ZEPHYRUM]
        - t->pendet_z * d[II];
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 v = (d[k] < 0.0f ? -d[k] : d[k]) - t->semi[k] + t->radius;

        intus = _maior(intus, v);
        extra += v > 0.0f ? v * v : 0.0f;
    }
    redde (f32)sqrt((f64)extra) + _minor(intus, 0.0f) - t->radius;
}

interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p)
{
    constans Strues* q          = (constans Strues*)contextus;
                f32  optimum    = 1000.0f;
                f32  mollities  = 0.12f + 0.3f * q->rotunditas;
                i32  k;

    per (k = ZEPHYRUM; k < q->saxorum; k++)
    {
        constans Saxum* t      = &q->saxa[k];
                   f32  x      = p.x - t->centrum.x;
                   f32  y      = p.y - t->centrum.y;
                   f32  z      = p.z - t->centrum.z;
                   f32  longe  = optimum + mollities + t->ambitus;
                   f32  d;

        si (longe > 0.0f && x * x + y * y + z * z > longe * longe)
        {
            perge;
        }
        d = _saxum_extra(t, p);
        si (d < optimum + mollities && d > optimum - mollities)
        {
            /* contactus: iunctura mollis, non acies */
            f32 h = mollities - (d > optimum ? d - optimum
                : optimum - d);

            d = _minor(d, optimum) - h * h / (4.0f * mollities);
        }
        optimum = _minor(optimum, d);
    }
    si (optimum < 2.0f && optimum > -2.0f)
    {
        optimum += 0.16f * granitum_moles_strepitus(
            stereometria_vector(p.x / 2.3f, p.y / 1.7f, p.z / 2.3f),
            RIVUS_CUTIS + q->semen) + 0.07f * granitum_moles_strepitus(
            stereometria_vector(p.x / 0.8f, p.y / 0.8f, p.z / 0.8f),
            RIVUS_CUTIS + I + q->semen);
    }
    redde optimum;
}

/* solum summum sub pila; sine solo infra omnia */
interior f32
_solum_pilae (
    constans GranitumSolum* solum,
                       f32  x,
                       f32  z,
                       f32  semi_x,
                       f32  semi_z)
{
    f32 summum = -1000.0f;
    s32 i;
    s32 k;

    per (k = -II; solum && k <= II; k++)
    {
        per (i = -II; i <= II; i++)
        {
            summum = _maior(summum, granitum_moles_solum_datum(solum,
                x + semi_x * 0.55f * (f32)i, z + semi_z * 0.55f
                    * (f32)k));
        }
    }
    redde summum;
}

/* pila una: strata a pede sursum. Iunctura erecta stratum in saxa
 * secat; eadem per duo tria strata manet */
interior vacuum
_pilam_addere (
             Strues* q,
       constans f32* v,
                s32  pila,
                f32  x,
                f32  z,
                f32  semi_x,
                f32  semi_z,
                f32  alta,
                f32  solum_summum)
{
    f32 erosio  = v[PAR_EROSIO];
    f32 hiatus  = granitum_unitates(v[PAR_HIATUS]);
    f32 gyrus   = 0.16f * (_fortuna(q, pila, I, RIVUS_PILARUM) - 0.5f);
    f32 y       = -0.35f * q->stratum;
    f32 ante_a  = semi_x * 1.1f;
    f32 ante_b  = semi_z * 1.1f;
    s32 n;

    per (n = ZEPHYRUM; n < STRATA_MAXIMA && y < alta; n++)
    {
        s32 clavis  = pila * XX + n;
        f32 pars    = _maior(0.0f, y / alta);
        /* supra tenuiora (3.2.3) */
        f32 crassum = q->stratum * (1.15f - 0.6f * pars) * (0.7f
            + 0.6f * _fortuna(q, clavis, I, RIVUS_STRATI));
        f32 recessus = 1.0f - erosio * pars * (0.35f + 0.45f
            * _fortuna(q, pila, II, RIVUS_PILARUM));
        f32 a;
        f32 b;
        f32 motus_x;
        f32 motus_z;
        s32 partes_x;
        s32 partes_z;
        s32 i;
        s32 j;

        /* stratum molle interdum recedit: collum sub mole lata */
        recessus *= 1.0f - 0.34f * erosio * (_fortuna(q, clavis, II,
            RIVUS_STRATI) < 0.3f && n > ZEPHYRUM && y >= solum_summum
                + PES_LIBER ? 1.0f : 0.0f);
        a = semi_x * recessus * (0.86f + 0.24f * _fortuna(q, clavis,
            III, RIVUS_STRATI));
        b = semi_z * recessus * (0.86f + 0.24f * _fortuna(q, clavis,
            IV, RIVUS_STRATI));
        motus_x = semi_x * 0.2f * pars * (_fortuna(q, clavis, V,
            RIVUS_STRATI) - 0.5f);
        motus_z = semi_z * 0.2f * pars * (_fortuna(q, clavis, VI,
            RIVUS_STRATI) - 0.5f);
        si (y < solum_summum)
        {
            /* in clivo a latere inferiore videtur: numquam angustius
             * quam strata supra, aliter pila in collo staret */
            a        = semi_x * 1.1f;
            b        = semi_z * 1.1f;
            motus_x  = 0.0f;
            motus_z  = 0.0f;
        }
        alioquin si (y < solum_summum + PES_LIBER)
        {
            /* iuxta terram nihil pendet: nullum latius quam quod infra
             * est, neque loco motum */
            a        = _minor(a, ante_a);
            b        = _minor(b, ante_b);
            motus_x  = 0.0f;
            motus_z  = 0.0f;
        }
        ante_a = a;
        ante_b = b;
        partes_x = a > crassum * 1.5f ? (_fortuna(q, clavis, VII,
            RIVUS_STRATI) < 0.35f + 0.1f * a / crassum ? II : I) : I;
        partes_z = b > crassum * 1.6f ? (_fortuna(q, clavis, VIII,
            RIVUS_STRATI) < 0.3f + 0.1f * b / crassum ? II : I) : I;
        per (i = ZEPHYRUM; i < partes_x; i++)
        {
            /* locus iuncturae per tria strata idem */
            f32 sectio = partes_x == II ? 0.36f * (_fortuna(q, pila
                * XX + n / III, IX, RIVUS_STRATI) - 0.5f) * a : 0.0f;
            f32 ab = i == ZEPHYRUM ? -a : sectio + hiatus * 0.5f;
            f32 ad = i == partes_x - I ? a : sectio - hiatus * 0.5f;

            per (j = ZEPHYRUM; j < partes_z; j++)
            {
                f32 secta = partes_z == II ? 0.36f * (_fortuna(q, pila
                    * XX + n / III, X, RIVUS_STRATI) - 0.5f) * b
                    : 0.0f;
                f32 cb = j == ZEPHYRUM ? -b : secta + hiatus * 0.5f;
                f32 cd = j == partes_z - I ? b : secta - hiatus
                    * 0.5f;

                si (ad - ab < 1.0f || cd - cb < 1.0f)
                {
                    perge;
                }
                /* saxum quod cecidit: rarum, numquam iuxta terram
                 * (moles supra foramen penderet) */
                si (   partes_x * partes_z > I && n > I
                    && y >= solum_summum + PES_LIBER && _fortuna(q,
                    clavis * IV + i * II + j, XI, RIVUS_STRATI)
                    < 0.22f * erosio)
                {
                    perge;
                }
                _saxum_addere(q, x + motus_x + (ab + ad) * 0.5f,
                    y + crassum * 0.5f, z + motus_z + (cb + cd) * 0.5f,
                    (ad - ab) * 0.5f, crassum * 0.54f, (cd - cb)
                    * 0.5f, gyrus + 0.14f * pars * (_fortuna(q, clavis,
                        XII, RIVUS_STRATI) - 0.5f), 0.1f * pars);
            }
        }
        y += crassum;
    }
    si (_fortuna(q, pila, III, RIVUS_PILARUM) < v[PAR_LABANS])
    {
        /* moles labans: lata, in contactu parvo */
        f32 m = _minor(semi_x, semi_z) * (0.42f + 0.2f * _fortuna(q,
            pila, IV, RIVUS_PILARUM));

        _saxum_addere(q, x + semi_x * 0.12f, y + m * 0.56f, z,
            m * 1.35f,
            m * 0.68f, m, gyrus + 0.5f, 0.25f);
    }
}

/* solum: aut NIHIL (planum); saxa iacentia in eo stant */
interior vacuum
_struem_parare (
                    Strues* q,
    constans GenitorPetitio* petitio,
     constans GranitumSolum* solum)
{
    constans f32* v      = petitio->valores;
             s32  pilae  = (s32)(v[PAR_PILAE] + 0.5f);
             f32  longa  = granitum_unitates(v[PAR_LONGITUDO]) * 0.5f;
             f32  lata   = granitum_unitates(v[PAR_LATITUDO]) * 0.5f;
             f32  margo  = 0.0f;
             f32  latera[PILAE_MAXIMAE];
             f32  summa = 0.0f;
             s32  k;

    memset(q, ZEPHYRUM, magnitudo(*q));
    pilae = pilae > PILAE_MAXIMAE ? PILAE_MAXIMAE : pilae < I ? I
        : pilae;
    q->semen       = petitio->semen;
    q->rotunditas  = v[PAR_ROTUNDITAS];
    q->ruina       = v[PAR_RUINA];
    q->stratum     = granitum_unitates(v[PAR_STRATUM]);
    q->dimidia_x   = longa;
    q->dimidia_z   = lata;
    per (k = ZEPHYRUM; k < pilae; k++)
    {
        latera[k]  = 0.6f + 0.8f * _fortuna(q, k, V, RIVUS_PILARUM);
        summa      += latera[k];
    }
    margo = -longa;
    per (k = ZEPHYRUM; k < pilae; k++)
    {
        f32 pars    = 2.0f * longa * latera[k] / summa;
        f32 hiatus  = pilae > I ? 0.25f + 0.02f * pars : 0.0f;
        /* pila altissima non in fine */
        f32 alta = granitum_unitates(v[PAR_ALTITUDO]) * (k == pilae
            / II ? 0.94f : 0.5f + 0.36f * _fortuna(q, k, VI,
                RIVUS_PILARUM));

        f32 x       = margo + pars * 0.5f;
        f32 z       = lata * 0.3f * (_fortuna(q, k, VII, RIVUS_PILARUM)
            - 0.5f);
        f32 semi_x  = pars * 0.5f - hiatus;
        f32 semi_z  = lata * (0.75f + 0.25f * _fortuna(q, k, VIII,
            RIVUS_PILARUM));

        _pilam_addere(q, v, k, x, z, semi_x, semi_z, alta,
            _solum_pilae(solum, x, z, semi_x, semi_z));
        margo += pars;
    }
    /* saxa iacentia, rotunda ut pilae */
    per (k = ZEPHYRUM; k < (s32)(q->ruina * 26.0f + 0.5f); k++)
    {
        f32 a       = 2.0f * PI_VERUS * _fortuna(q, k, I, RIVUS_CASUUM);
        f32 f       = _fortuna(q, k, II, RIVUS_CASUUM);
        f32 m       = q->stratum * (0.2f + 0.42f * f * f);
        f32 procul  = _fortuna(q, k, III, RIVUS_CASUUM);
        f32 t       = 1.0f + 0.12f + 0.75f * procul * procul;
        f32 c       = (f32)mathematica_cosinus((f64)a);
        f32 s       = (f32)mathematica_sinus((f64)a);

        f32 x       = longa * t * c + m * c;
        f32 z       = lata * t * s + (m + (t - 1.0f) * longa * 0.5f)
            * s;
        f32 y       = solum ? granitum_moles_solum_datum(solum, x, z)
            : 0.0f;

        si (solum && y < 0.2f + m * 0.5f)
        {
            perge;    /* infra pedem moles plane secatur: saxum
                       * penderet */
        }
        _saxum_addere(q, x, y + m * 0.32f, z, m * (0.9f + 0.6f
                * _fortuna(q, k, IV, RIVUS_CASUUM)), m * 0.72f, m,
            6.0f * _fortuna(q, k, V, RIVUS_CASUUM), 0.8f);
    }
    per (k = ZEPHYRUM; k < (s32)q->saxorum; k++)
    {
        constans Saxum* t = &q->saxa[k];

        q->alta = _maior(q->alta, t->centrum.y + t->semi[I] * 1.3f);
        q->dimidia_x = _maior(q->dimidia_x, t->ambitus
            + (t->centrum.x < 0.0f ? -t->centrum.x : t->centrum.x));
        q->dimidia_z = _maior(q->dimidia_z, t->ambitus
            + (t->centrum.z < 0.0f ? -t->centrum.z : t->centrum.z));
    }
}

Statua*
genitor_struem_in_solo (
    constans GenitorPetitio* petitio,
     constans GranitumSolum* solum,
                    Piscina* piscina)
{
    hic_manens constans f32 CELLAE[V] = {
        0.6f, 0.4f, 0.28f, 0.2f, 1.3f
    };
             StatuaStructor* structor = statua_structor_creare(piscina);
                     Strues* q = (Strues*)piscina_allocare(piscina,
                         magnitudo(Strues));
              GranitumMoles m;

    si (!structor || !q)
    {
        redde NIHIL;
    }
    _struem_parare(q, petitio, solum);
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.valores   = petitio->valores;
    m.semen     = petitio->semen;
    m.texturae  = petitio->texturae;
    m.summum     = stereometria_vector(q->dimidia_x + 0.5f, q->alta
        + 0.5f, q->dimidia_z + 0.5f);
    m.imum       = stereometria_vector(-m.summum.x, 0.0f,
        -m.summum.z);
    m.cella      = CELLAE[(i32)(petitio->valores[PAR_CELLA] + 0.5f)];
    m.vestis     = petitio->valores[PAR_VESTIS] >= 0.5f;
    m.expositio  = 3.0f;
    m.extra      = _extra;
    m.contextus  = q;
    redde granitum_molem_struere(&m, structor)
        ? statua_structor_finire(structor) : NIHIL;
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde genitor_struem_in_solo(petitio, NIHIL, piscina);
}

constans Genitor*
genitor_strues_graniti (vacuum)
{
    hic_manens constans Genitor STRUES = {
        "strues_graniti", "granite tor: stacks of rounded blocks",
        PARAMETRA_STRUIS, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "7.2 tor", VERUM
    };

    redde &STRUES;
}
