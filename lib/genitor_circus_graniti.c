/* genitor_circus_graniti.c - vide genitor_circus_graniti.h */
#include "genitor_circus_graniti.h"
#include "fixus.h"
#include "granitum.h"
#include "granitum_moles.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define PAR_LATITUDO    (GRANITUM_PARAMETRA)
#define PAR_MURUS       (GRANITUM_PARAMETRA + I)
#define PAR_LIMEN       (GRANITUM_PARAMETRA + II)
#define PAR_LACUS       (GRANITUM_PARAMETRA + III)
#define PAR_CRISTA      (GRANITUM_PARAMETRA + IV)
#define PAR_COSTAE      (GRANITUM_PARAMETRA + V)
#define PAR_RUINA       (GRANITUM_PARAMETRA + VI)
#define PAR_VESTIS      (GRANITUM_PARAMETRA + VII)
#define PAR_CELLA       (GRANITUM_PARAMETRA + VIII)
#define PROPRIA         IX

/* fundus usque ad hanc partem radii cristae, deinde murus */
#define PARS_FUNDI      0.6f
#define DECLIVITAS_EXTRA  1.75f
#define DECLIVITAS_LIMINIS  0.75f
#define AQUAE_CELLA     1.5f
#define AQUA_SUB_LIMINE 0.7f
#define PI_VERUS        3.14159265f

/* IN SOLO: murus ut facies fracta tholi dimidii (tabulae erectae,
 * gradus lati), crista per fragmenta inaequalia, latus exterius sub
 * crista arduum, ad pedem lenius in clivum montis */
#define GRADUS_ALTUS    27.0f
#define GRADUS_LATUS    1.9f
#define GRADUS_LONGUS   21.0f    /* fascia quae gradus suos habet */
#define GRADUS_RECTUS   0.8f     /* pars gradus erecta */
#define CRISTAE_GRADUS  1.6f
#define EXTRA_PES       1.1f
#define EXTRA_SUMMUM    14.0f
#define EXTRA_LONGUM    12.0f
#define VIA_LATA        5.0f     /* rima liminis, ut homo intret */

#define RIVUS_CRISTAE   1123u
#define RIVUS_COSTARUM  1129u
#define RIVUS_CUTIS     1151u
#define RIVUS_SAXORUM   1153u
#define RIVUS_TABULARUM 1163u

hic_manens constans GenitorParametrum PARAMETRA_CIRCI[PROPRIA] = {
    { "latitudo", "7.4.2 width from crest to crest (ft)",
        100.0f, 500.0f, 240.0f, 10.0f },
    { "murus", "7.4.2 height of the headwall (ft)",
        40.0f, 300.0f, 130.0f, 10.0f },
    { "limen", "7.4.2 height of the lip above the valley (ft)",
        4.0f, 60.0f, 18.0f, 2.0f },
    { "lacus", "size of the lake, 0 = dry", 0.0f, 1.0f, 0.8f, 0.05f },
    { "crista", "7.4.3 notches and points in the crest",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "costae", "ribs and gullies in the wall",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "ruina", "fallen rock under the wall",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "vestis", "surface: 0 = plain gray", 0.0f, 1.0f, 1.0f, 1.0f },
    { "cella", "mesh cell: 0 coarse .. 3 fine",
        0.0f, 3.0f, 2.0f, 1.0f }
};

nomen structura {
    i32 semen;
    f32 radius;     /* cristae */
    f32 alta;       /* cristae summae */
    f32 limen;
    f32 aqua;       /* libra lacus */
    f32 lacus;      /* radius */
    f32 inaequalis;
    f32 costae;
    f32 ruina;
    f32 exitus;     /* locus rimae liminis, x per radium */
    b32 in_solo;    /* in terra vera: tabulae, gradus, latus lene */
} Circus;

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
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = _maior(0.0f, _minor(1.0f, (v - a) / (b - a)));

    redde t * t * (3.0f - 2.0f * t);
}

interior f32
_strepitus (
    constans Circus* q,
                f32  x,
                f32  y,
                f32  z,
                i32  rivus)
{
    redde granitum_moles_strepitus(stereometria_vector(x, y, z), rivus
        + q->semen * XXXI);
}

/* fasciae erectae inter iuncturas, obliquis in partes sectae; pars
 * quaeque prominet, recedit aut manet: -1, 0, 1 (ut in tholo) */
interior f32
_tabula (
    constans Circus* q,
                f32  x,
                f32  y,
                f32  lata,
                f32  longa,
                i32  rivus)
{
    s32 i;
    s32 j;

    x += 0.09f * y;
    i = (s32)floor((f64)(x / lata + 0.35f * (granitum_moles_fortuna(
        q->semen, (s32)floor((f64)(x / lata)), ZEPHYRUM, rivus)
        - 0.5f)));
    j = (s32)floor((f64)((y + 0.45f * x) / longa
        + granitum_moles_fortuna(q->semen, i, I, rivus)));
    redde (f32)floor((f64)(3.0f * granitum_moles_fortuna(q->semen,
        i * XXXVII + j, II, rivus))) - 1.0f;
}

/* quantum murus ad medium prominet: tabulae, et gradus quorum summa
 * plana sunt. : longitudo secundum murum */
interior f32
_facies_fracta (
    constans Circus* q,
                f32  arcus,
                f32  y,
                f32  u,
                f32  w)
{
    /* gradus breves: quaeque fascia lata altitudines suas habet, et
     * ubi vis nulla est murus rectus manet */
    f32 fascia  = (f32)floor((f64)((arcus + 0.09f * y)
        / GRADUS_LONGUS));
    f32 g = y / GRADUS_ALTUS + granitum_moles_fortuna(q->semen,
        (s32)fascia, ZEPHYRUM, RIVUS_TABULARUM);
    f32 pars  = g - (f32)floor((f64)g);
    f32 vis   = _gradatio(0.0f, 0.35f, _strepitus(q, u * 4.7f,
        y / 30.0f, w * 4.7f, RIVUS_TABULARUM + V));

    pars = pars < GRADUS_RECTUS ? pars / GRADUS_RECTUS
        : (1.0f - pars) / (1.0f - GRADUS_RECTUS);
    redde vis * GRADUS_LATUS * (2.0f * pars - 1.0f)
        + 1.8f * _tabula(q, arcus, y, 10.0f, 46.0f, RIVUS_TABULARUM + I)
        + 0.7f * _tabula(q, arcus, y, 5.0f, 19.0f,
            RIVUS_TABULARUM + II);
}

/* directio (u, w) e medio: radius cristae et altitudo eius */
interior vacuum
_cristam_legere (
    constans Circus* q,
                f32  u,
                f32  w,
                f32* radius,
                f32* alta)
{
    f32 retro  = -w;
    f32 summa;
    f32 dentes;

    *radius = q->radius * (1.0f + 0.13f * _strepitus(q, u * 1.6f, 0.5f,
        w * 1.6f, RIVUS_CRISTAE));
    dentes = 1.0f * _strepitus(q, u * 2.1f, 1.5f, w * 2.1f,
        RIVUS_CRISTAE + I);
    /* dentes: valor absolutus strepitus, apice paulum obtuso */
    summa  = _strepitus(q, u * 4.3f, 2.5f, w * 4.3f, RIVUS_CRISTAE
        + II);
    dentes -= 0.45f * (f32)sqrt((f64)(summa * summa + 0.012f));
    summa = q->alta * (0.4f + 0.5f * _gradatio(-0.6f, 0.9f, retro)
        + 0.24f * q->inaequalis * dentes);
    si (q->in_solo)
    {
        f32 arcus = q->radius * (f32)atan2((f64)u, (f64)retro);

        summa += q->inaequalis * 2.0f * (CRISTAE_GRADUS * _tabula(q,
            arcus, 0.0f, 13.0f, 40.0f, RIVUS_TABULARUM + III)
            + 0.4f * CRISTAE_GRADUS * _tabula(q, arcus, 0.0f, 5.0f,
                40.0f, RIVUS_TABULARUM + IV));
    }
    *alta = q->limen + (summa - q->limen) * _gradatio(-0.93f, -0.3f,
        retro);
}

/* fundus sine muro: lacus, ripa, acervus sub muro */
interior f32
_fundus (
    constans Circus* q,
                f32  x,
                f32  z,
                f32  r,
                f32  u,
                f32  w,
                f32  crista)
{
    f32 rl   = q->lacus * (1.0f + 0.2f * _strepitus(q, u * 1.8f, 4.5f,
        w * 1.8f, RIVUS_CRISTAE + III));
    f32 h;
    f32 pes  = PARS_FUNDI * crista;
    f32 vis;

    si (r < rl)
    {
        h = q->aqua - 0.09f * rl * (1.0f - (r / rl) * (r / rl)) - 0.1f;
    }
    alioquin
    {
        h = q->aqua + 0.1f * (r - rl) + 0.05f;
    }
    /* dorsa rotunda a glacie polita */
    h += _gradatio(0.8f, 1.5f, r / (rl + 1.0f)) * (0.9f + 1.1f
        * _strepitus(q, x / 9.0f, 0.5f, z / 9.0f, RIVUS_CUTIS + III));
    /* coni fragmentorum sub alveis muri */
    vis = q->ruina * (0.55f + 0.6f * _strepitus(q, u * 3.6f, 6.5f, w
        * 3.6f, RIVUS_COSTARUM + I)) * _gradatio(-0.6f, 0.1f, -w);
    si (vis > 0.0f)
    {
        /* vi evanescente conus sub fundum descendit */
        h = _maior(h, q->aqua + 0.62f * (r - pes - 0.75f * crista
            * (1.0f - _minor(1.0f, vis * 4.0f)) + vis * 0.36f
            * crista) + 0.35f * _strepitus(q, x / 2.1f, 1.5f, z / 2.1f,
                RIVUS_CUTIS + IV));
    }
    redde h;
}

interior f32
_extra (
       constans vacuum* contextus,
    StereometriaVector  p)
{
    constans Circus* q = (constans Circus*)contextus;
                f32  r = (f32)sqrt((f64)(p.x * p.x + p.z * p.z))
                    + 0.001f;
                f32 u = p.x / r;
                f32 w = p.z / r;
                f32 crista;
                f32 alta;
                f32 intus;
                f32 foras;
                f32 s;
                f32 murus;
                f32 costa;
                f32 declivitas;
                f32 t;
                f32 arduum;

    _cristam_legere(q, u, w, &crista, &alta);
    arduum  = _gradatio(-0.75f, -0.2f, -w);
    /* costae et alvei: secundum murum erecti; tabulae abruptae */
    costa = _strepitus(q, u * 5.5f, p.y / 34.0f, w * 5.5f,
        RIVUS_COSTARUM);
    costa = 1.0f - 2.4f * (costa < 0.0f ? -costa : costa);
    costa = q->costae * (4.2f * costa + 1.3f * (f32)floor((f64)(2.3f
        * _strepitus(q, p.x / 6.0f, p.y / 13.0f, p.z / 6.0f,
            RIVUS_CUTIS)))) * (0.15f + 0.85f * arduum);
    si (q->in_solo)
    {
        costa = 0.9f * costa + arduum * _facies_fracta(q, crista
            * (f32)atan2((f64)u, (f64)-w), p.y, u, w);
    }

    /* murus interior: ad pedem concavus, supra fere erectus */
    t      = (r + costa) / crista;
    s      = _maior(0.0f, (t - PARS_FUNDI) / (1.0f - PARS_FUNDI));
    murus  = (alta - q->aqua) * s * (0.35f + 0.65f * _minor(s, 1.4f));
    declivitas = (alta - q->aqua) * 1.2f / ((1.0f - PARS_FUNDI)
        * crista);
    /* sub fundo murus evanescit, ne lacum impleat */
    murus  -= 12.0f * (1.0f - _minor(1.0f, s * 9.0f));
    intus  = (p.y - q->aqua - murus) / (f32)sqrt((f64)(1.0f
        + declivitas * declivitas));
    {
        f32 h = _fundus(q, p.x, p.z, r, u, w, crista);

        /* rima liminis: aqua exit */
        si (w > 0.0f)
        {
            f32 d = p.x - q->exitus - 2.0f * _strepitus(q, 0.5f, 0.5f,
                p.z / 14.0f, RIVUS_CUTIS + V);

            d = (d < 0.0f ? -d : d) - (q->in_solo ? VIA_LATA : 1.6f);
            intus = _maior(intus, -_maior(d * (q->in_solo ? 0.5f
                : 0.8f), q->aqua - 0.45f
                - p.y));
        }
        intus = _minor(intus, (p.y - h) * 0.85f);
    }
    /* latus exterius */
    declivitas = DECLIVITAS_LIMINIS + (DECLIVITAS_EXTRA
        - DECLIVITAS_LIMINIS) * arduum;
    t      = r - crista - costa * 1.1f;
    foras  = p.y - alta + t * declivitas;
    si (q->in_solo)
    {
        f32 e = t > 0.0f ? (f32)exp((f64)(-t / EXTRA_LONGUM)) : 1.0f;

        declivitas  = DECLIVITAS_LIMINIS + arduum * (EXTRA_PES
            + e * EXTRA_SUMMUM / EXTRA_LONGUM - DECLIVITAS_LIMINIS);
        foras = p.y - alta + (1.0f - arduum) * DECLIVITAS_LIMINIS * t
            + arduum * (EXTRA_PES * t + EXTRA_SUMMUM * (t > 0.0f
                ? 1.0f - e : t / EXTRA_LONGUM));
    }
    foras /= (f32)sqrt((f64)(1.0f + declivitas * declivitas));
    /* limen: dorsa rotunda a glacie relicta */
    foras -= (1.0f - arduum) * (1.4f * _strepitus(q, p.x / 10.0f,
        p.y / 10.0f, p.z / 10.0f, RIVUS_CUTIS + VI) + 0.5f
        * _strepitus(q, p.x / 3.7f, p.y / 3.7f, p.z / 3.7f,
            RIVUS_CUTIS + VII));
    redde _maior(intus, foras);
}

/* altitudo soli interioris: per bisectionem corporis */
interior f32
_altitudo (
    constans Circus* q,
                f32  x,
                f32  z)
{
    f32 imum    = 0.0f;
    f32 summum  = q->alta;
    s32 k;

    per (k = ZEPHYRUM; k < XII; k++)
    {
        f32 y = (imum + summum) * 0.5f;

        si (_extra(q, stereometria_vector(x, y, z)) < 0.0f)
        {
            imum = y;
        }
        alioquin
        {
            summum = y;
        }
    }
    redde (imum + summum) * 0.5f;
}

interior vacuum
_saxa (
    constans vacuum* contextus,
            Solidum* solidum)
{
    constans Circus* q        = (constans Circus*)contextus;
                s32  numerus  = (s32)(q->ruina * 110.0f);
                s32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 f[VI];
        f32 g;
        f32 r;
        f32 m;
        f32 x;
        f32 z;
        s32 n;

        per (n = ZEPHYRUM; n < VI; n++)
        {
            f[n] = granitum_moles_fortuna(q->semen, k, n,
                RIVUS_SAXORUM);
        }
        /* arcus posterior CCLX graduum; maxima ad imum acervi */
        g = (f[ZEPHYRUM] - 0.5f) * 4.5f;
        r = q->radius * (0.36f + 0.24f * f[I]);
        m = q->radius * (0.012f + 0.035f * f[II] * f[II] * f[II]);
        m = _maior(m, solidum->gradus * 1.5f);
        x = r * (f32)sin((f64)g);
        z = -r * (f32)cos((f64)g);
        granitum_moles_lapidem(solidum, stereometria_vector(x,
            _altitudo(q, x, z) + m * 0.25f, z), stereometria_vector(m
                * (0.9f + 0.6f * f[III]), m * (0.6f + 0.3f * f[IV]),
                m), fixus_dispersio(q->semen, (i32)k,
                    RIVUS_SAXORUM));
    }
}

/* lacus: cellulae planae ubi solum infra libram est, cum margine
 * quae sub ripam intrat */
interior vacuum
_lacum_pingere (
      constans Circus* q,
       StatuaStructor* structor,
                  b32  vestis)
{
    s32 materia = vestis
        ? statua_structor_materia(structor, 58.0f, 92.0f, 104.0f,
            FALSUM)
        : statua_structor_materia(structor, 104.0f, 132.0f, 150.0f,
            FALSUM);
    s32 n = (s32)(q->radius * PARS_FUNDI * 1.25f / AQUAE_CELLA) + I;
    s32 i;
    s32 k;

    (vacuum)statua_structor_materiam_polire(structor, materia, 0.88f,
        0.0f);
    per (k = -n; k < n; k++)
    {
        per (i = -n; i < n; i++)
        {
            StereometriaVector p[IV];
            StereometriaVector infra;
                           b32 madida = FALSUM;
                           s32 a;

            per (a = ZEPHYRUM; a < IV; a++)
            {
                f32 r;

                p[a] = stereometria_vector(AQUAE_CELLA * (f32)(i
                    + (a == I || a == II ? I : ZEPHYRUM)), q->aqua,
                    AQUAE_CELLA * (f32)(k + (a >> I)));
                r = (f32)sqrt((f64)(p[a].x * p[a].x + p[a].z
                    * p[a].z));
                madida = madida || (r < q->radius * PARS_FUNDI * 1.25f
                    && _altitudo(q, p[a].x, p[a].z) < q->aqua);
            }
            si (!madida)
            {
                perge;
            }
            infra = stereometria_vector(p[ZEPHYRUM].x, q->aqua - 1.0f,
                p[ZEPHYRUM].z);
            statua_structor_triangulum(structor, materia, p[ZEPHYRUM],
                p[I], p[II], infra, NIHIL);
            statua_structor_triangulum(structor, materia, p[ZEPHYRUM],
                p[II], p[III], infra, NIHIL);
        }
    }
}

interior vacuum
_circum_parare (
                    Circus* q,
    constans GenitorPetitio* petitio)
{
    constans f32* v = petitio->valores;

    memset(q, ZEPHYRUM, magnitudo(*q));
    q->semen   = petitio->semen;
    q->radius  = granitum_unitates(v[PAR_LATITUDO]) * 0.5f;
    q->limen   = granitum_unitates(v[PAR_LIMEN]);
    q->alta    = q->limen + granitum_unitates(v[PAR_MURUS]);
    q->aqua    = q->limen - AQUA_SUB_LIMINE;
    q->lacus       = q->radius * PARS_FUNDI * (0.25f + 0.62f
        * v[PAR_LACUS]);
    q->inaequalis  = v[PAR_CRISTA];
    q->costae      = v[PAR_COSTAE];
    q->ruina       = v[PAR_RUINA];
    q->exitus      = q->radius * 0.3f * (granitum_moles_fortuna(
        petitio->semen, I, I, RIVUS_CRISTAE) - 0.5f);
}

interior Statua*
_struere (
    constans GenitorPetitio* petitio,
                        b32  in_solo,
                    Piscina* piscina)
{
    hic_manens constans f32 CELLAE[IV] = {
        0.034f, 0.024f, 0.017f, 0.013f
    };
             StatuaStructor* structor = statua_structor_creare(piscina);
              GranitumMoles  m;
                     Circus  q;
                        f32  ultra;

    si (!structor)
    {
        redde NIHIL;
    }
    _circum_parare(&q, petitio);
    q.exitus   = in_solo ? 0.0f : q.exitus;
    q.in_solo  = in_solo;
    memset(&m, ZEPHYRUM, magnitudo(m));
    ultra       = q.radius * 1.14f + q.costae * 9.0f + 3.0f;
    m.valores   = petitio->valores;
    m.semen     = petitio->semen;
    m.texturae  = petitio->texturae;
    m.summum     = stereometria_vector(ultra + q.alta
        / (in_solo ? EXTRA_PES : DECLIVITAS_EXTRA), q.alta * 1.1f,
        ultra + q.limen / DECLIVITAS_LIMINIS + 4.0f);
    m.imum       = stereometria_vector(-m.summum.x, 0.0f,
        -m.summum.x);
    m.cella      = q.radius * CELLAE[(i32)(
        petitio->valores[PAR_CELLA] + 0.5f)];
    m.vestis     = petitio->valores[PAR_VESTIS] >= 0.5f;
    m.expositio  = 8.0f;
    m.lenitas    = 0.0f;
    m.extra      = _extra;
    m.saxa       = _saxa;
    m.contextus  = &q;
    si (!granitum_molem_struere(&m, structor))
    {
        redde NIHIL;
    }
    si (!in_solo && petitio->valores[PAR_LACUS] > 0.0f)
    {
        _lacum_pingere(&q, structor, m.vestis);
    }
    redde statua_structor_finire(structor);
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _struere(petitio, FALSUM, piscina);
}

Statua*
genitor_circum_in_solo (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _struere(petitio, VERUM, piscina);
}

f32
genitor_circus_graniti_extra (
     constans GenitorPetitio* petitio,
          StereometriaVector  punctum)
{
    Circus q;

    _circum_parare(&q, petitio);
    q.exitus   = 0.0f;
    q.in_solo  = VERUM;
    redde _extra(&q, punctum);
}

constans Genitor*
genitor_circus_graniti (vacuum)
{
    hic_manens constans Genitor CIRCUS = {
        "circus_graniti", "granite mountain bowl with a small lake",
        PARAMETRA_CIRCI, PROPRIA, _gignere, &GRANITUM_FAMILIA,
        "7.4.2 cirque", VERUM
    };

    redde &CIRCUS;
}

vacuum
genitor_circus_graniti_lacum (
    constans GenitorPetitio* petitio,
                        f32* libra,
                        f32* radius)
{
    Circus q;

    _circum_parare(&q, petitio);
    *libra   = q.aqua;
    *radius  = petitio->valores[PAR_LACUS] > 0.0f
        ? q.radius * PARS_FUNDI * 1.25f : 0.0f;
}
