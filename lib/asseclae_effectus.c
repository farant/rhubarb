/* asseclae_effectus.c - vide asseclae_effectus.h */

#include "asseclae_effectus.h"
#include "pugna.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI              3.14159265f
#define ICTUS_VITA      0.42f
#define ICTUS_CITRA     0.4f         /* medio hostis: ubi comes ferit */
#define ICTUS_ALTUS     0.5f
#define NUBIS_VITA      1.15f
#define NUBIS_CURRIT    0.22f        /* anulus ad marginem pervenit */
#define NUBIS_LIMITES   XXVIII
#define NUBIS_GLOBI     XVIII
#define NUBIS_SPORAE    XVIII
#define LUMINUM         XIV
#define LUMINIS_MORA    0.03f        /* inter lumina */
#define LUMINIS_ITER    0.42f
#define SANATIO_VENIT   0.42f
#define SANATIO_ANULUS  0.75f        /* secundae */
#define SANATIO_RADIUS  0.72f
#define SANATIO_LIMITES XII
#define CRUCES          VI
#define CRUCIS_VITA     0.85f
#define PETALA          X
#define PETALORUM_VITA  1.2f

nomen structura {
    constans AsseclaeEffectus* effectus;
                StatuaLocatae* index;
    constans AsseclaeEventus*  e;
                          f32  aetas;
                          f32  ad_oculum;
                          f32  x;         /* inter gradus */
                          f32  y;
                          f32  z;
                          i32  addita;
} Locatio;


/* ==================================================
 * Formae
 * ================================================== */

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

b32
asseclae_effectus_struere (
    AsseclaeEffectus* effectus,
             Piscina* piscina)
{
    hic_manens constans f32 COLORES[ASSECLAE_FRUSTA][III] = {
        { 104.0f, 214.0f, 84.0f },       /* folium */
        { 255.0f, 238.0f, 190.0f },      /* aculeus */
        { 158.0f, 92.0f, 226.0f },       /* nebula */
        { 206.0f, 156.0f, 252.0f },
        { 250.0f, 236.0f, 255.0f },      /* spora */
        { 255.0f, 142.0f, 190.0f },      /* petalum */
        { 86.0f, 240.0f, 110.0f },       /* crux */
        { 150.0f, 255.0f, 150.0f },      /* lumen */
        { 255.0f, 255.0f, 240.0f },      /* fulgor */
        { 190.0f, 84.0f, 255.0f },       /* limites */
        { 96.0f, 246.0f, 128.0f }
    };
    i32 k;

    memset(effectus, ZEPHYRUM, magnitudo(*effectus));
    per (k = ZEPHYRUM; k < (i32)ASSECLAE_FRUSTA; k++)
    {
        constans f32* c = COLORES[k];
        StatuaStructor* s = statua_structor_creare(piscina);
                   s32  m = statua_structor_materia(s, c[ZEPHYRUM],
                       c[I], c[II], FALSUM);

        commutatio ((AsseclaeFrustum)k)
        {
            casus ASSECLAE_FRUSTUM_FOLIUM:
            casus ASSECLAE_FRUSTUM_PETALUM:
                statua_structor_gleba(s, m, _v(0.0f, 0.0f, 0.0f),
                    _v(0.5f, 0.12f, 0.3f), 0.0f, I);
                frange;
            casus ASSECLAE_FRUSTUM_ACULEUS:
                /* cuspis ad +z */
                statua_structor_tubus(s, m, _v(0.0f, 0.0f, 0.0f), 0.13f,
                    _v(0.0f, 0.0f, 1.0f), 0.0f, IV, 0.0f, 1.0f, FALSUM);
                frange;
            casus ASSECLAE_FRUSTUM_CRUX:
                statua_structor_capsa(s, m, _v(0.0f, -0.5f, 0.0f),
                    _v(0.34f, 1.0f, 0.24f));
                statua_structor_capsa(s, m, _v(0.0f, -0.17f, 0.0f),
                    _v(1.0f, 0.34f, 0.24f));
                frange;
            casus ASSECLAE_FRUSTUM_LIMES:
            casus ASSECLAE_FRUSTUM_LIMES_VIRIDIS:
                statua_structor_capsa(s, m, _v(0.0f, 0.0f, 0.0f),
                    _v(1.0f, 1.0f, 1.0f));
                frange;
            ordinarius:
                statua_structor_gleba(s, m, _v(0.0f, 0.0f, 0.0f),
                    _v(0.5f, 0.5f, 0.5f), 0.12f, k);
                frange;
        }
        si (!forma_locanda_finire(piscina, s, &effectus->formae[k]))
        {
            redde FALSUM;
        }
        effectus->formae[k].statua->materiae[ZEPHYRUM].emissiva =
            k != (i32)ASSECLAE_FRUSTUM_NEBULA
            && k != (i32)ASSECLAE_FRUSTUM_FOLIUM;
    }
    redde VERUM;
}


/* ==================================================
 * Locare
 * ================================================== */

/* 0 .. 1, idem semper eidem eventui et frusto */
interior f32
_sors (
    constans Locatio* l,
                 i32  k,
                 i32  series)
{
    f64 u = sin((f64)l->e->signum * 12.9898 + (f64)k * 78.233
        + (f64)series * 37.719 + 1.0) * 43758.5453;

    redde (f32)(u - floor(u));
}

/* gyrus circa y, deinde inclinatio circa x frusti ipsius */
interior vacuum
_frustum (
              Locatio* l,
      AsseclaeFrustum  genus,
                  f32  x,
                  f32  y,
                  f32  z,
                  f32  gyrus,
                  f32  inclinatio,
   StereometriaVector  mensura)
{
    constans FormaLocanda* f = &l->effectus->formae[genus];
             StatuaLocata  s;

    si (mensura.x <= 0.005f || mensura.y <= 0.005f)
    {
        redde;
    }
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.statua    = f->statua;
    s.matrices  = f->matrices;
    s.locatio   = stereometria_multiplicare(stereometria_multiplicare(
        stereometria_translatio(_v(x, y, z)),
        stereometria_rotatio_y(gyrus)), stereometria_multiplicare(
        stereometria_rotatio_x(inclinatio), stereometria_ex_trs(
        _v(0.0f, 0.0f, 0.0f), stereometria_quaternio_identitas(),
        mensura)));
    si (statua_locatae_addere(l->index, &s))
    {
        l->addita++;
    }
}

interior vacuum
_aequale (
             Locatio* l,
     AsseclaeFrustum  genus,
                 f32  x,
                 f32  y,
                 f32  z,
                 f32  gyrus,
                 f32  inclinatio,
                 f32  mensura)
{
    _frustum(l, genus, x, y, z, gyrus, inclinatio, _v(mensura, mensura,
        mensura));
}

/* cito incipit, lente finit */
interior f32
_lenitum (
    f32 u)
{
    u = u < 0.0f ? 0.0f : u > 1.0f ? 1.0f : u;
    redde 1.0f - (1.0f - u) * (1.0f - u) * (1.0f - u);
}

/* solum supra medium in angulo @a (0 .. 2 PI), pro parte radii */
interior f32
_solum (
    constans AsseclaeEventus* e,
                         f32  a,
                         f32  pars)
{
    f32 u = a / (2.0f * PI) * (f32)ASSECLAE_EVENTUS_PARTES;
    i32 k = (i32)u;
    f32 v = u - (f32)k;

    redde pars * (e->solum[k % ASSECLAE_EVENTUS_PARTES] * (1.0f - v)
        + e->solum[(k + I) % ASSECLAE_EVENTUS_PARTES] * v);
}

/* frusta ab ictu diversa; stella aculeorum recta manet */
interior vacuum
_ictum_locare (
    Locatio* l)
{
    hic_manens constans AsseclaeFrustum GENERA[ASSECLAE_FORMAE] = {
        ASSECLAE_FRUSTUM_FOLIUM, ASSECLAE_FRUSTUM_ACULEUS,
        ASSECLAE_FRUSTUM_SPORA, ASSECLAE_FRUSTUM_PETALUM
    };
    constans AsseclaeEventus* e = l->e;
                         f32  u = l->aetas / ICTUS_VITA;
                         f32  x = l->x - e->ante_x * ICTUS_CITRA;
                         f32  y = l->y + ICTUS_ALTUS;
                         f32  z = l->z - e->ante_z * ICTUS_CITRA;
                         b32  spina = e->forma == ASSECLA_SPINA;
                         i32  numerus = spina ? XII : VIII;
                         f32  fulgor = 1.0f - l->aetas / 0.12f;
                         i32  k;

    si (u >= 1.0f)
    {
        redde;
    }
    _aequale(l, ASSECLAE_FRUSTUM_FULGOR, x, y, z, 0.0f, 0.0f,
        (spina ? 0.6f : 0.42f) * fulgor);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 a = 2.0f * PI * ((f32)k + 0.6f * _sors(l, k, I))
            / (f32)numerus;
        f32 s = 0.15f + 0.75f * _sors(l, k, II);
        f32 i = s * (f32)cos((f64)a);
        f32 j = s * (f32)sin((f64)a);

        si (spina)
        {
            /* omnes quoquoversus ex uno puncto */
            f32 h = -0.35f + 1.3f * _sors(l, k, II);
            f32 d = 0.15f + 0.85f * _lenitum(u * 1.4f);
            f32 c = (f32)cos((f64)h);
            f32 m = 0.62f * (1.0f - u * u);

            _frustum(l, GENERA[e->forma], x + c * (f32)sin((f64)a) * d,
                y + (f32)sin((f64)h) * d, z + c * (f32)cos((f64)a) * d,
                a, -h, _v(m, m, m * 1.2f));
            perge;
        }
        _aequale(l, GENERA[e->forma], x + i * (0.2f + 1.1f
            * _lenitum(u)), y + (1.8f + s) * u - 2.6f * u * u, z + j
            * (0.2f + 1.1f * _lenitum(u)), a + u * 6.0f, a * 2.0f + u
            * 9.0f, 0.36f * (1.0f - u * u));
    }
}

interior vacuum
_nubem_locare (
    Locatio* l)
{
    constans AsseclaeEventus* e = l->e;
                         f32  t = l->aetas;
                         f32  u = _lenitum(t / NUBIS_CURRIT);
                         f32  r = e->radius * (0.12f + 0.88f * u);
                         f32  v = (t - 0.5f) / (NUBIS_VITA - 0.6f);
                         i32  k;

    si (t >= NUBIS_VITA)
    {
        redde;
    }
    /* limes: currens altus, deinde in margine iacet et tenuatur */
    v = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
    per (k = ZEPHYRUM; k < NUBIS_LIMITES; k++)
    {
        f32 a = 2.0f * PI * (f32)k / (f32)NUBIS_LIMITES;
        f32 c = (f32)cos((f64)a);
        f32 s = (f32)sin((f64)a);

        _frustum(l, ASSECLAE_FRUSTUM_LIMES, l->x + c * r, l->y
            + _solum(e, a, u) + 0.02f, l->z + s * r, -a, 0.0f,
            _v(0.15f * (1.0f - v), 0.08f + 0.34f * (1.0f - u),
            2.0f * PI * r / (f32)NUBIS_LIMITES * (1.04f - 0.7f * v)));
    }
    /* globi: plerique ad marginem, parvi brevesque, ne hostes intra
     * nubem lateant */
    per (k = ZEPHYRUM; k < NUBIS_GLOBI; k++)
    {
        f32 a = 2.0f * PI * ((f32)k * 0.382f - (f32)floor((f64)k
            * 0.382));
        f32 p = k % VI == ZEPHYRUM ? 0.4f : 0.88f;
        f32 d = e->radius * p * (0.85f + 0.15f * _sors(l, k, I))
            * _lenitum(t / 0.34f);
        f32 w = t / (0.45f + 0.4f * _sors(l, k, II));
        f32 m = 0.3f + 0.3f * _sors(l, k, III);

        si (w >= 1.0f)
        {
            perge;
        }
        m *= _lenitum(w * 5.0f) * (1.0f - w * w * w);
        _aequale(l, k % II ? ASSECLAE_FRUSTUM_NEBULA
            : ASSECLAE_FRUSTUM_NEBULA_CLARA, l->x + (f32)cos((f64)a)
            * d, l->y + _solum(e, a, p) + 0.2f + 0.8f * w * w, l->z
            + (f32)sin((f64)a) * d, a + w, w, m);
    }
    /* sporae clarae altius volant */
    per (k = ZEPHYRUM; k < NUBIS_SPORAE; k++)
    {
        f32 a = 2.0f * PI * _sors(l, k, IV);
        f32 p = (f32)sqrt((f64)_sors(l, k, V));
        f32 d = e->radius * p * _lenitum(t / 0.4f);
        f32 w = t / (0.7f + 0.45f * _sors(l, k, VI));

        si (w >= 1.0f)
        {
            perge;
        }
        _aequale(l, ASSECLAE_FRUSTUM_SPORA, l->x + (f32)cos((f64)a) * d
            + 0.1f * (f32)sin((f64)(t * 7.0f + (f32)k)), l->y
            + _solum(e, a, p) + 0.35f + (0.7f + _sors(l, k, VII))
            * _lenitum(w), l->z + (f32)sin((f64)a) * d, 0.0f, 0.0f,
            0.15f * (1.0f - w * w));
    }
}

interior vacuum
_sanationem_locare (
    Locatio* l)
{
    constans AsseclaeEventus* e = l->e;
                         f32  t = l->aetas;
                         f32  u;
                         i32  k;

    /* flos ipse micat */
    _aequale(l, ASSECLAE_FRUSTUM_FULGOR, e->ab_x, e->ab_y + 0.75f,
        e->ab_z, 0.0f, 0.0f, 0.7f * (1.0f - t / 0.18f));
    /* lumina arcu ad pectus ducis, cruce prima */
    per (k = ZEPHYRUM; k < LUMINUM; k++)
    {
        f32 a  = (f32)k * 2.4f;
        f32 h  = 0.8f + 0.5f * _sors(l, k, I);
        f32 r;

        u = (t - (f32)k * LUMINIS_MORA) / LUMINIS_ITER;
        si (u < 0.0f || u >= 1.0f)
        {
            perge;
        }
        r = 0.2f * (f32)sin((f64)(u * PI));
        _aequale(l, k % V == ZEPHYRUM ? ASSECLAE_FRUSTUM_CRUX
            : k % V == III ? ASSECLAE_FRUSTUM_PETALUM
            : ASSECLAE_FRUSTUM_LUMEN,
            e->ab_x + (l->x - e->ab_x) * u + r * (f32)cos((f64)a),
            e->ab_y + 0.75f + (l->y - e->ab_y) * u + h * 4.0f * u
            * (1.0f - u), e->ab_z + (l->z - e->ab_z) * u + r
            * (f32)sin((f64)a), k % V == ZEPHYRUM ? l->ad_oculum : a
            + u * 5.0f, 0.0f, (k % V == ZEPHYRUM ? 0.36f : 0.26f)
            * (1.15f - 0.4f * u));
    }
    t -= SANATIO_VENIT;
    si (t < 0.0f)
    {
        redde;
    }
    /* anulus a pedibus ad caput bis surgit */
    per (k = ZEPHYRUM; k < SANATIO_LIMITES * II; k++)
    {
        f32 a = 2.0f * PI * (f32)k / (f32)SANATIO_LIMITES;
        f32 r;

        u = (t - (k < SANATIO_LIMITES ? 0.0f : 0.28f))
            / SANATIO_ANULUS;
        si (u < 0.0f || u >= 1.0f)
        {
            perge;
        }
        r = SANATIO_RADIUS * (1.0f - 0.25f * u);
        _frustum(l, ASSECLAE_FRUSTUM_LIMES_VIRIDIS, l->x + r
            * (f32)cos((f64)a), l->y + 0.05f + 1.7f * u, l->z + r
            * (f32)sin((f64)a), -a, 0.0f, _v(0.07f * (1.0f - u), 0.13f
            * (1.0f - u), 2.0f * PI * r / (f32)SANATIO_LIMITES));
    }
    per (k = ZEPHYRUM; k < CRUCES; k++)
    {
        f32 a = l->ad_oculum + ((f32)(k * II % CRUCES) + 0.5f) * 2.0f
            * PI / (f32)CRUCES;

        u = (t - (f32)k * 0.07f) / CRUCIS_VITA;
        si (u < 0.0f || u >= 1.0f)
        {
            perge;
        }
        _aequale(l, ASSECLAE_FRUSTUM_CRUX, l->x + 0.62f
            * (f32)cos((f64)a), l->y + 0.6f + 1.7f * _lenitum(u), l->z
            + 0.62f * (f32)sin((f64)a), l->ad_oculum, 0.0f, 0.46f
            * _lenitum(u * 6.0f) * (1.0f - u * u * u));
    }
    per (k = ZEPHYRUM; k < PETALA; k++)
    {
        f32 a = 2.0f * PI * (f32)k / (f32)PETALA + t * 5.0f;
        f32 r = 0.75f + 0.35f * _sors(l, k, II);

        u = t / PETALORUM_VITA;
        si (u >= 1.0f)
        {
            perge;
        }
        _aequale(l, ASSECLAE_FRUSTUM_PETALUM, l->x + r
            * (f32)cos((f64)a), l->y + 0.2f + 1.5f * _sors(l, k, III)
            + 0.5f * u, l->z + r * (f32)sin((f64)a), -a, t * 4.0f
            + (f32)k, 0.32f * _lenitum(u * 6.0f) * (1.0f - u * u));
    }
}

i32
asseclae_effectus_locare (
    constans AsseclaeEffectus* effectus,
                StatuaLocatae* index,
            constans Asseclae* asseclae,
            constans Asseclae* priores,
                          f32  pars,
                          f32  ad_oculum)
{
    Locatio l;
        i32 k;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.effectus   = effectus;
    l.index      = index;
    l.ad_oculum  = ad_oculum;
    per (k = ZEPHYRUM; k < ASSECLAE_EVENTUS_MAXIMI; k++)
    {
        constans AsseclaeEventus* e = &asseclae->eventus[k];
        constans AsseclaeEventus* b = priores ? &priores->eventus[k]
            : NIHIL;

        si (!e->adest)
        {
            perge;
        }
        l.e      = e;
        l.x      = e->x;
        l.y      = e->y;
        l.z      = e->z;
        l.aetas  = e->aetas + (pars - 1.0f) * PUGNA_DT;
        l.aetas  = l.aetas > 0.0f ? l.aetas : 0.0f;
        si (b && b->adest && b->signum == e->signum)
        {
            l.x = b->x + (e->x - b->x) * pars;
            l.y = b->y + (e->y - b->y) * pars;
            l.z = b->z + (e->z - b->z) * pars;
        }
        commutatio (e->genus)
        {
            casus ASSECLAE_NUBES:
                _nubem_locare(&l);
                frange;
            casus ASSECLAE_SANATIO:
                _sanationem_locare(&l);
                frange;
            casus ASSECLAE_ICTUS:
            ordinarius:
                _ictum_locare(&l);
                frange;
        }
    }
    redde l.addita;
}
