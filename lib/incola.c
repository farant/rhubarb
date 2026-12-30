/* incola.c - vide incola.h
 *
 * Mensurae scribuntur in unitatibus exemplaris empti (merchant-badger:
 * III.65 altus cum pilleo); SCALA_MUNDI eas in mundum ducit.
 *
 * Pictores colorem ex loco eligunt. Vestes in corpore per _in_corpore
 * locantur: angulus, altitudo, distantia a cute. */

#include "incola.h"
#include "incola_fabrica.h"
#include <math.h>
#include <string.h>

#define SCALA_MUNDI     0.507f    /* 3.65 -> 1.85 */
#define GRADUS          (STEREOMETRIA_PI / 180.0f)
#define ANULI_CORPORIS  IX
#define ANULI_CALVAE    IX
#define TELAE           VIII      /* texella virgarum */
#define COLLUM_Y        2.24f
#define CAPUT_Y         2.70f
#define UMERUS_X        0.47f
#define UMERUS_Y        2.05f
#define CUBITUS_Y       1.50f
#define COXA_X          0.30f
#define COXA_Y          0.62f
#define INCLINATIO_BRACCHII  15.0f
#define CINGULUM_Y      1.12f

nomen enumeratio {
    P_CALVA = ZEPHYRUM, P_ROSTRUM, P_NASUS, P_OCULUS, P_IUBA, P_AURIS,
    P_PILUS, P_CAUDA, P_UNGUIS,
    P_CAMISIA, P_MANICA, P_RISUS, P_COLLARE,
    P_TELA, P_PECTORALE, P_SACCULUS, P_LORUM, P_LIMBUS, P_CRUS_BRACAE,
    P_CORIUM, P_MARSUPIUM, P_CINGULUM, P_AES, P_CHARTA, P_FERRUM,
    P_PILLEUS, P_VITTA, P_STRAMEN, P_STRAMEN_ALA, P_FOCALE,
    P_GUMMI, P_SOLEA
} Pictura;

nomen structura {
    f32 y;
    f32 rx;
    f32 rz;
    f32 z;
} Linea;

/* truncus pilosus et camisia, ab imo */
hic_manens constans Linea CORPUS[ANULI_CORPORIS] = {
    { 0.44f, 0.40f, 0.34f, 0.00f },
    { 0.58f, 0.58f, 0.48f, 0.00f },
    { 0.90f, 0.66f, 0.56f, 0.02f },
    { 1.25f, 0.65f, 0.56f, 0.03f },
    { 1.60f, 0.59f, 0.50f, 0.02f },
    { 1.90f, 0.51f, 0.42f, 0.01f },
    { 2.10f, 0.42f, 0.34f, 0.00f },
    { 2.22f, 0.31f, 0.27f, 0.00f },
    { 2.34f, 0.24f, 0.22f, 0.00f }
};

/* calva, a vertice; y a CAPUT_Y */
hic_manens constans Linea CALVA[ANULI_CALVAE] = {
    { 0.55f, 0.00f, 0.00f, -0.04f },
    { 0.50f, 0.27f, 0.24f, -0.04f },
    { 0.36f, 0.46f, 0.39f, -0.03f },
    { 0.17f, 0.56f, 0.46f, -0.01f },
    { -0.04f, 0.59f, 0.47f, 0.00f },
    { -0.22f, 0.54f, 0.43f, 0.01f },
    { -0.36f, 0.41f, 0.34f, 0.01f },
    { -0.46f, 0.26f, 0.24f, 0.00f },
    { -0.60f, 0.22f, 0.20f, -0.02f }
};

nomen structura {
    constans IncolaePraescriptum* p;
                   IncolaFabrica* f;
} Faber;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}


/* ==================================================
 * Pictores
 * ================================================== */

interior i32
_sors (
    s32 x,
    s32 y,
    i32 semen)
{
    i32 h = (i32)x * 374761393u + (i32)y * 668265263u + semen
        * 2246822519u;

    h  = (h ^ (h >> XIII)) * 1274126177u;
    redde (h ^ (h >> XVI)) & CCLV;
}

interior vacuum
_ponere (
    i8* rgb,
    f32 r,
    f32 g,
    f32 b,
    f32 lux)
{
    f32 c[III];
    i32 k;

    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 valor = c[k] * lux;

        rgb[k] = (i8)(valor > 255.0f ? 255.0f : valor);
    }
}

interior vacuum
_colorem (
                             i8* rgb,
    constans IncolaePraescriptum* p,
                             i32  color,
                             f32  lux)
{
    constans i8* c = p->colores[color];

    _ponere(rgb, (f32)c[ZEPHYRUM], (f32)c[I], (f32)c[II], lux);
}

/* fila pilorum: tres gradus, secundum y longa */
interior f32
_pili (
    s32 x,
    s32 y,
    i32 semen)
{
    s32 m = (s32)(_sors(x, III, semen) % V);
    i32 k = _sors(x, (y + 1024 + m) / IV, semen + I);

    redde k < LXX ? 0.82f : k < CXC ? 1.0f : 1.17f;
}

/* telae granum leve */
interior f32
_granum (
    s32 x,
    s32 y,
    i32 semen)
{
    redde 0.95f + 0.10f * (f32)_sors(x, y, semen) / 255.0f;
}

interior vacuum
_virgatam (
                             i8* rgb,
    constans IncolaePraescriptum* p,
                             s32  x,
                             s32  y,
                             f32  lux)
{
    i32 a = (i32)(x + 4096) % TELAE;
    i32 b = (i32)(y + 4096) % TELAE;
    b32 i = a < IV;
    b32 j = b < IV;

    lux *= _granum(x, y, V);
    si (i && j)
    {
        _colorem(rgb, p, INCOLAE_CAMISIAE_VIRGAE, lux * 0.86f);
        redde;
    }
    si (i || j)
    {
        constans i8* c = p->colores[INCOLAE_CAMISIAE_CAMPUS];
        constans i8* d = p->colores[INCOLAE_CAMISIAE_VIRGAE];

        _ponere(rgb, (f32)(c[ZEPHYRUM] + II * d[ZEPHYRUM]) / 3.0f,
            (f32)(c[I] + II * d[I]) / 3.0f,
            (f32)(c[II] + II * d[II]) / 3.0f, lux);
        redde;
    }
    _colorem(rgb, p, INCOLAE_CAMISIAE_CAMPUS, lux);
}

/* tela caerulea: obliqua, hic illic trita */
interior f32
_obliqua (
    s32 x,
    s32 y)
{
    f32 lux = (i32)(x + y + 4096) % III == ZEPHYRUM ? 0.84f : 1.0f;

    si (_sors(x / V, y / VI, XI) < XX)
    {
        lux *= 1.14f;
    }
    redde lux * _granum(x, y, XIII);
}

interior b32
_sutura (
    s32 gradus)
{
    redde (i32)(gradus + 4096) % III != ZEPHYRUM;
}

/* LARVA: fascia obscura a rostro per oculum ad aurem; medium et genae
 * clara; occiput et gula obscura. @q: a CAPUT_Y, capite ordinario */
interior b32
_obscurum_faciei (
    StereometriaVector q,
                   f32 tremor)
{
    f32 a     = q.x < 0.0f ? -q.x : q.x;
    f32 intus = q.y > 0.05f ? 0.125f + (q.y - 0.05f) * 0.16f : 0.125f
        + (0.05f - q.y) * 0.12f;
    f32 infra = -0.17f + (a - 0.12f) * 0.42f;

    si (q.z < -0.13f + tremor)
    {
        /* gena clara sub aure retro currit */
        redde !(q.y < 0.05f && q.y > -0.30f && q.z > -0.24f + tremor);
    }
    si (q.y < -0.36f + tremor && q.z < 0.40f)
    {
        redde VERUM;
    }
    redde a > intus + tremor * 0.5f && q.y > infra + tremor;
}

interior vacuum
_capitis (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    f32 k      = 1.0f / p->caput;
    StereometriaVector q = _v(t->locus.x * k, (t->locus.y - CAPUT_Y)
        * k, t->locus.z * k);
    f32 tremor = ((f32)_sors(t->x, t->y / III, p->semen + XVII)
        / 255.0f - 0.5f) * 0.05f;
    f32 a      = q.x < 0.0f ? -q.x : q.x;
    f32 lux    = _pili(t->x, t->y, p->semen);
    b32 obscurum;

    si (genus == P_ROSTRUM)
    {
        f32 z = t->locus.z * k;
        f32 r = 0.30f + (z - 0.30f) / p->rostrum;

        /* os: linea quae retro surgit */
        si (r > 0.46f)
        {
            f32 os = -0.225f + (0.78f - r) * 0.10f;

            si (q.y < os && q.y > os - 0.022f)
            {
                _ponere(rgb, 44.0f, 34.0f, 34.0f, 1.0f);
                redde;
            }
        }
        obscurum = a > 0.125f + (0.62f - r) * 0.10f + tremor * 0.4f
            && q.y > -0.10f + tremor && r < 0.60f + tremor;
        lux = 1.0f + (lux - 1.0f) * 0.45f;
        si (q.y < -0.24f)
        {
            lux *= 0.88f;
        }
    }
    alioquin si (genus == P_IUBA)
    {
        obscurum = t->locus.z * k < -0.10f + tremor * 2.0f;
    }
    alioquin
    {
        obscurum = _obscurum_faciei(q, tremor);
        si (q.y < -0.36f)
        {
            lux *= 0.8f;
        }
    }
    _colorem(rgb, p, obscurum ? INCOLAE_PILUS_OBSCURUS
        : INCOLAE_PILUS_CLARUS, obscurum ? lux : 1.0f + (lux - 1.0f)
            * 0.55f);
}

interior vacuum
_oculum (
    constans IncolaTexellum* t,
                         i8* rgb)
{
    s32 x = t->x;
    s32 y = t->y - t->altitudo / II;
    s32 d = x * x + y * y;

    si ((x == -I || x == ZEPHYRUM) && (y == -II || y == -I))
    {
        _ponere(rgb, 250.0f, 248.0f, 240.0f, 1.0f);
        redde;
    }
    si (d <= V)
    {
        _ponere(rgb, 14.0f, 11.0f, 12.0f, 1.0f);
        redde;
    }
    si (d <= XIII)
    {
        _ponere(rgb, 104.0f, 62.0f, 34.0f, y > ZEPHYRUM ? 1.25f : 0.9f);
        redde;
    }
    _ponere(rgb, 18.0f, 16.0f, 20.0f, 1.0f);
}

interior vacuum
_telae (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    s32 l    = t->latitudo / II;
    s32 a    = t->altitudo;
    s32 ax   = x < ZEPHYRUM ? -x : x;
    f32 lux  = _obliqua(x, y);
    b32 filum = FALSUM;

    commutatio (genus)
    {
        casus P_PECTORALE:
            /* limbus duplex, bullae in angulis summis */
            filum = (y == III && _sutura(x)) || (ax == l - V
                && _sutura(y));
            si (y < II)
            {
                lux *= 1.15f;
            }
            si ((ax - l + VIII) * (ax - l + VIII) + (y - VI) * (y - VI)
                <= III)
            {
                _ponere(rgb, 176.0f, 122.0f, 74.0f, y < VI ? 1.2f
                    : 0.9f);
                redde;
            }
            frange;
        casus P_SACCULUS:
            filum = (y == IV && _sutura(x)) || (ax == l - II
                && _sutura(y)) || (y == a - III && _sutura(x));
            lux *= y < II ? 1.25f : y == V ? 0.8f : 1.06f;
            si (y < II && ax > l - III)
            {
                _ponere(rgb, 190.0f, 134.0f, 80.0f, 1.0f);
                redde;
            }
            frange;
        casus P_LORUM:
            filum = ax == l - II && _sutura(y);
            frange;
        casus P_LIMBUS:
            filum = (y == a - IV && _sutura(x)) || (ax == l - III
                && _sutura(y));
            si (y > a - III)
            {
                lux *= 1.12f;
            }
            si (y < X)
            {
                lux *= 0.72f + (f32)y * 0.028f;
            }
            frange;
        casus P_CRUS_BRACAE:
            filum = (ax == l / II || ax == l / II + II) && _sutura(y);
            si (y > a - X)
            {
                lux *= (x + 4096) % V < II ? 0.70f : 0.95f;
            }
            frange;
        ordinarius:
            filum = (x == ZEPHYRUM || (y == IV)) && _sutura(x + y);
            frange;
    }
    si (filum)
    {
        _ponere(rgb, 188.0f, 152.0f, 98.0f, 1.0f);
        redde;
    }
    _colorem(rgb, p, INCOLAE_PRAECINCTORII, lux);
}

interior vacuum
_corii (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x   = t->x;
    s32 y   = t->y;
    s32 l   = t->latitudo / II;
    s32 a   = t->altitudo;
    s32 ax  = x < ZEPHYRUM ? -x : x;
    f32 lux = 0.94f + 0.14f * (f32)_sors(x / III, y / II, XIX) / 255.0f;

    si (genus == P_CINGULUM)
    {
        si (y == ZEPHYRUM || y == a - I)
        {
            lux *= 0.72f;
        }
        _colorem(rgb, p, INCOLAE_CORII, lux);
        redde;
    }
    si (genus == P_MARSUPIUM)
    {
        s32 lapsus = a * III / VII;   /* operculum */

        si (y == lapsus || y == lapsus + I)
        {
            lux *= 0.55f;
        }
        alioquin si (y < lapsus)
        {
            lux *= 1.14f;
            si (y == lapsus - II && _sutura(x))
            {
                lux *= 1.35f;
            }
        }
        si (ax >= l - I || y >= a - I)
        {
            lux *= 0.68f;
        }
        si (ax <= I && y > lapsus - IV && y < lapsus + V)
        {
            lux = y == lapsus + II || y == lapsus + III ? 0.35f : 0.55f;
        }
    }
    _colorem(rgb, p, INCOLAE_CORII, lux);
}

interior vacuum
_pillei (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x = t->x;
    s32 y = t->y;

    si (genus == P_VITTA)
    {
        _colorem(rgb, p, INCOLAE_VITTAE, y == ZEPHYRUM
            || y == t->altitudo - I ? 0.78f : _granum(x, y, XXIII));
        redde;
    }
    si (genus == P_PILLEUS)
    {
        i32 k = _sors(x / II, y / II, XXIX);
        f32 m = (x + y + 4096) % II ? 1.04f : 0.96f;

        _colorem(rgb, p, INCOLAE_PILLEI, m * (k < L ? 0.86f : k < CC
            ? 1.0f : 1.12f));
        redde;
    }
    {
        /* stramen textum: ordines concentrici, nodi alterni */
        i32 o   = (i32)(y + 4096) / III;
        i32 n   = (i32)(y + 4096) % III;
        i32 c   = (i32)(x + 4096 + (s32)(o % II) * II) % IV;
        f32 lux = n == ZEPHYRUM ? 0.74f : c == ZEPHYRUM ? 0.84f : 1.06f;

        si (_sors(x / III, (s32)o, XXXI) < XL)
        {
            lux *= 0.88f;
        }
        /* ala subter: lux per stramen tralucet, et vultum umbra ne premat */
        si (genus == P_STRAMEN_ALA && y * II < t->altitudo)
        {
            lux *= 1.30f;
        }
        _colorem(rgb, p, INCOLAE_PILLEI, lux);
    }
}

interior vacuum
_camisiae (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x   = t->x;
    s32 y   = t->y;
    f32 lux = 1.0f;

    /* tergum: virgae a media spina numerantur, ne obliquae currant */
    si (genus == P_CAMISIA && t->locus.z < 0.0f)
    {
        x = x < ZEPHYRUM ? x + t->latitudo / II : x - t->latitudo / II;
    }
    si (genus == P_RISUS && (y == ZEPHYRUM || y >= t->altitudo - I))
    {
        lux = 0.8f;
    }
    si (genus == P_CAMISIA && t->x == ZEPHYRUM && t->locus.z > 0.0f)
    {
        si (y % X == IV)
        {
            _ponere(rgb, 232.0f, 220.0f, 196.0f, 1.0f);
            redde;
        }
        lux = 0.82f;
    }
    si (genus == P_CAMISIA && t->locus.y > 2.16f)
    {
        lux *= 0.84f;     /* sub mento */
    }
    si (genus == P_MANICA && t->x == ZEPHYRUM && y % VI < IV)
    {
        lux *= 0.94f;
    }
    _virgatam(rgb, p, x, y, lux);
}

interior vacuum
_pingere (
              constans vacuum* ctx,
                          i32  genus,
     constans IncolaTexellum* t,
                          i8* rgb)
{
    constans IncolaePraescriptum* p = (constans IncolaePraescriptum*)ctx;

    commutatio (genus)
    {
        casus P_CALVA: casus P_ROSTRUM: casus P_IUBA:
            _capitis(p, genus, t, rgb);
            redde;
        casus P_NASUS:
            _ponere(rgb, 30.0f, 27.0f, 31.0f, t->y < t->altitudo
                / III && t->y > I && t->x > -IV && t->x < II ? 3.0f
                    : 1.0f);
            redde;
        casus P_OCULUS:
            _oculum(t, rgb);
            redde;
        casus P_AURIS:
            {
                s32 y = t->y - t->altitudo / II;
                b32 intus = t->x * t->x + y * y * II < XIV;

                _colorem(rgb, p, intus ? INCOLAE_PILUS_OBSCURUS
                    : INCOLAE_PILUS_CLARUS, 1.0f + (_pili(t->x, t->y,
                        p->semen) - 1.0f) * 0.6f);
            }
            redde;
        casus P_CAUDA:
            _colorem(rgb, p, t->y * V > t->altitudo * III + (s32)(_sors(
                t->x, ZEPHYRUM, p->semen) % IX) - IV
                ? INCOLAE_PILUS_CLARUS : INCOLAE_PILUS_OBSCURUS,
                _pili(t->x, t->y, p->semen));
            redde;
        casus P_PILUS:
            _colorem(rgb, p, INCOLAE_PILUS_OBSCURUS, _pili(t->x, t->y,
                p->semen));
            redde;
        casus P_UNGUIS:
            _ponere(rgb, 208.0f, 192.0f, 164.0f, 1.0f);
            redde;
        casus P_CAMISIA: casus P_MANICA: casus P_RISUS: casus P_COLLARE:
            _camisiae(p, genus, t, rgb);
            redde;
        casus P_TELA: casus P_PECTORALE: casus P_SACCULUS:
        casus P_LORUM: casus P_LIMBUS: casus P_CRUS_BRACAE:
            _telae(p, genus, t, rgb);
            redde;
        casus P_CORIUM: casus P_MARSUPIUM: casus P_CINGULUM:
            _corii(p, genus, t, rgb);
            redde;
        casus P_PILLEUS: casus P_VITTA: casus P_STRAMEN:
        casus P_STRAMEN_ALA:
            _pillei(p, genus, t, rgb);
            redde;
        casus P_AES:
            _ponere(rgb, 198.0f, 146.0f, 72.0f, t->y < II ? 1.2f
                : 0.9f);
            redde;
        casus P_CHARTA:
            _ponere(rgb, 232.0f, 226.0f, 208.0f, t->y % III == II
                ? 0.72f : 1.0f);
            redde;
        casus P_FERRUM:
            _ponere(rgb, 122.0f, 134.0f, 146.0f, t->x < ZEPHYRUM ? 1.2f
                : 0.9f);
            redde;
        casus P_FOCALE:
            _colorem(rgb, p, INCOLAE_FOCALIS, _granum(t->x, t->y,
                XXXVII) * ((t->x + 4096) % V == ZEPHYRUM ? 0.78f
                    : 1.0f));
            redde;
        casus P_GUMMI:
            _colorem(rgb, p, INCOLAE_OCREARUM, t->y < II ? 1.35f
                : t->x > -VI && t->x < -II ? 1.28f : 1.0f);
            redde;
        ordinarius:
            _colorem(rgb, p, INCOLAE_OCREARUM, (t->x + 4096) % IV < II
                ? 0.62f : 0.8f);
            redde;
    }
}


/* ==================================================
 * Corpus ut mensura vestium
 * ================================================== */

interior IncolaAnulus
_anulus (
    f32 x,
    f32 y,
    f32 z,
    f32 rx,
    f32 rz)
{
    IncolaAnulus a;

    a.centrum  = _v(x, y, z);
    a.u        = _v(rx, 0.0f, 0.0f);
    a.v        = _v(0.0f, 0.0f, rz);
    a.dentes   = 0.0f;
    redde a;
}

interior IncolaAnulus
_anulus_corporis (
    constans IncolaePraescriptum* p,
                             f32  y,
                             f32  ultra)
{
    i32 k = ZEPHYRUM;
    f32 m;
    constans Linea* a;
    constans Linea* b;

    dum (k + II < ANULI_CORPORIS && y > CORPUS[k + I].y)
    {
        k++;
    }
    a = &CORPUS[k];
    b = &CORPUS[k + I];
    m = (y - a->y) / (b->y - a->y);
    m = m < 0.0f ? 0.0f : m > 1.0f ? 1.0f : m;
    redde _anulus(0.0f, y, a->z + (b->z - a->z) * m,
        (a->rx + (b->rx - a->rx) * m) * p->ambitus + ultra,
        (a->rz + (b->rz - a->rz) * m) * p->ambitus + ultra);
}

interior StereometriaVector
_in_corpore (
    constans IncolaePraescriptum* p,
                             f32  angulus,
                             f32  y,
                             f32  ultra)
{
    IncolaAnulus a = _anulus_corporis(p, y, ultra);

    redde _v(a.u.x * (f32)sin((f64)(angulus * GRADUS)), y,
        a.centrum.z + a.v.z * (f32)cos((f64)(angulus * GRADUS)));
}

/* pannus rectus in pectore: @dimidia latitudo ab imo ad summum; margo
 * ad cutem redit */
interior vacuum
_pannum_pectoris (
    Faber* f,
      i32  genus,
      f32  imum,
      f32  summum,
      f32  dimidia_ima,
      f32  dimidia_summa,
      f32  ultra)
{
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = VII;
    c.columnae  = IX;
    per (o = ZEPHYRUM; o < VII; o++)
    {
        f32 m = o < II ? 0.0f : (f32)(o - I) / 5.0f;
        f32 y = summum + (imum - summum) * m;
        f32 l = dimidia_summa + (dimidia_ima - dimidia_summa) * m;
        IncolaAnulus a = _anulus_corporis(f->p, y, ultra);

        c.centra[o] = a.centrum;
        per (k = ZEPHYRUM; k < IX; k++)
        {
            b32 margo = o == ZEPHYRUM || k == ZEPHYRUM || k == VIII;
            f32 x     = l * (f32)((s32)(k == ZEPHYRUM ? I : k == VIII
                ? VII : k) - IV) / 3.0f;
            f32 g     = (f32)asin((f64)(x / a.u.x)) / GRADUS;

            c.puncta[o][k] = _in_corpore(f->p, g, y, margo
                ? ultra - 0.05f : ultra);
        }
    }
    incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, genus, &c, NIHIL);
}

nomen structura {
    f32 angulus;
    f32 y;
} Punctum;

/* lorum per puncta in corpore */
interior vacuum
_lorum (
                Faber* f,
     constans Punctum* via,
                  i32  numerus,
                  f32  signum,
                  f32  dimidia,
                  f32  ultra,
          IncolaRegio* regio)
{
       IncolaCancellus c;
    StereometriaVector medium[INCOLA_ORDINES_MAXIMI];
                   i32 o;

    c.ordines   = numerus;
    c.columnae  = IV;
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        medium[o] = _in_corpore(f->p, via[o].angulus * signum,
            via[o].y, 0.0f);
    }
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        StereometriaVector t = stereometria_normalizare(
            stereometria_subtrahere(medium[o + I < numerus ? o + I
                : o], medium[o ? o - I : o]));
        StereometriaVector r = stereometria_subtrahere(medium[o],
            _v(0.0f, via[o].y > 2.0f ? 1.9f : via[o].y - 0.05f, 0.0f));
        StereometriaVector l = stereometria_scalare(
            stereometria_normalizare(stereometria_crux(t, r)), dimidia);
        StereometriaVector n = stereometria_normalizare(
            stereometria_crux(l, t));
        StereometriaVector s = stereometria_addere(medium[o],
            stereometria_scalare(n, ultra));
        StereometriaVector i = stereometria_subtrahere(medium[o],
            stereometria_scalare(n, 0.04f));

        c.centra[o]            = i;
        c.puncta[o][ZEPHYRUM]  = stereometria_subtrahere(i, l);
        c.puncta[o][I]         = stereometria_subtrahere(s, l);
        c.puncta[o][II]        = stereometria_addere(s, l);
        c.puncta[o][III]       = stereometria_addere(i, l);
    }
    incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_LORUM, &c, regio);
}


/* ==================================================
 * Partes nudae
 * ================================================== */

interior StereometriaVector
_caput_locare (
    constans Faber* f,
               f32  x,
               f32  y,
               f32  z)
{
    f32 c = f->p->caput;

    redde _v(x * c, CAPUT_Y + y * c, z * c);
}

interior vacuum
_iubam (
    Faber* f,
      f32  signum)
{
    hic_manens constans f32 ALTA[V]   = { 0.02f, -0.12f, -0.33f, -0.32f,
        -0.27f };
    hic_manens constans f32 LATA[V]   = { 0.97f, 1.07f, 1.10f, 0.98f,
        0.80f };
         IncolaCancellus c;
                     i32 o;
                     i32 k;

    c.ordines   = V;
    c.columnae  = XII;
    per (o = ZEPHYRUM; o < V; o++)
    {
        c.centra[o] = _caput_locare(f, 0.0f, ALTA[o] + (o > I ? 0.12f
            : 0.0f), 0.0f);
        per (k = ZEPHYRUM; k < XII; k++)
        {
            f32 a = (42.0f + 104.0f * (f32)k / 11.0f) * GRADUS;
            b32 d = k % II == I;
            f32 r = LATA[o];
            f32 y = ALTA[o];

            si (o == II)
            {
                r += d ? 0.05f : -0.04f;
                y += d ? -0.05f : 0.05f;
            }
            si (o == II && (k == ZEPHYRUM || k == XI))
            {
                r  = 0.96f;
                y  = -0.24f;
            }
            c.puncta[o][k] = _caput_locare(f, signum * 0.59f * r
                * (f32)sin((f64)a), y, 0.47f * r * (f32)cos((f64)a));
        }
    }
    incola_fabrica_cancellum(f->f, INCOLAE_CAPUT, P_IUBA, &c, NIHIL);
}

interior vacuum
_rostrum (
    Faber* f)
{
    hic_manens constans f32 ROSTRUM[VII][IV] = {
        /* z, rx, ry, y */
        { 0.24f, 0.36f, 0.34f, -0.08f },
        { 0.38f, 0.29f, 0.265f, -0.115f },
        { 0.52f, 0.215f, 0.195f, -0.145f },
        { 0.66f, 0.155f, 0.14f, -0.16f },
        { 0.77f, 0.115f, 0.105f, -0.165f },
        { 0.82f, 0.07f, 0.065f, -0.165f },
        { 0.83f, 0.0f, 0.0f, -0.165f }
    };
           IncolaAnulus a[VII];
                    f32 c = f->p->caput;
                    f32 apex = 0.30f + 0.51f * f->p->rostrum;
                    i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 z = ROSTRUM[k][ZEPHYRUM];

        z             = z > 0.30f ? 0.30f + (z - 0.30f) * f->p->rostrum
            : z;
        a[k].centrum  = _caput_locare(f, 0.0f, ROSTRUM[k][III], z);
        a[k].u        = _v(ROSTRUM[k][I] * c, 0.0f, 0.0f);
        a[k].v        = _v(0.0f, ROSTRUM[k][II] * c, 0.0f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_ROSTRUM, a, VII, X,
        -180.0f, 180.0f, NIHIL);
    incola_fabrica_globum(f->f, INCOLAE_CAPUT, P_NASUS, _caput_locare(f,
        0.0f, -0.105f, apex), _v(0.095f * c, 0.0f, 0.0f), _v(0.0f,
            0.07f * c, 0.0f), _v(0.0f, 0.0f, 0.07f * c), VIII, NIHIL);
}

interior vacuum
_caput (
    Faber* f)
{
    IncolaAnulus a[ANULI_CALVAE];
     IncolaRegio oculus;
     IncolaRegio auris;
             f32 c = f->p->caput;
             i32 k;

    per (k = ZEPHYRUM; k < ANULI_CALVAE; k++)
    {
        a[k] = _anulus(0.0f, CAPUT_Y + CALVA[k].y * c, CALVA[k].z * c,
            CALVA[k].rx * c, CALVA[k].rz * c);
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_CALVA, a, ANULI_CALVAE,
        XVI, -180.0f, 180.0f, NIHIL);
    _rostrum(f);
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    memset(&auris, ZEPHYRUM, magnitudo(auris));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        _iubam(f, s);
        /* oculus paulum extrorsum spectat */
        incola_fabrica_globum(f->f, (s32)(INCOLAE_OCULUS_SINISTER + k),
            P_OCULUS, _caput_locare(f, s * 0.262f, 0.085f, 0.408f),
            _v(0.066f * c, 0.0f, -s * 0.030f * c), _v(0.0f, 0.072f * c,
                0.0f), _v(s * 0.024f * c, 0.0f, 0.052f * c), VIII,
            &oculus);
        incola_fabrica_globum(f->f, (s32)(INCOLAE_AURIS_SINISTRA + k),
            P_AURIS, _caput_locare(f, s * 0.53f, 0.33f, -0.04f),
            _v(0.165f * c, -s * 0.05f * c, -s * 0.05f * c),
            _v(s * 0.05f * c, 0.165f * c, 0.0f),
            _v(s * 0.02f * c, 0.0f, 0.075f * c), X, &auris);
    }
}

interior vacuum
_truncum (
    Faber* f)
{
    IncolaAnulus a[ANULI_CORPORIS];
             i32 k;

    /* pilus infra camisiam; sub bracis latet */
    si (!(f->p->vestes & INCOLAE_VESTIS_BRACAE))
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            a[k] = _anulus_corporis(f->p, CORPUS[II - k].y, 0.0f);
        }
        a[III]    = _anulus(0.0f, 0.42f, 0.0f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_PILUS, a, IV, XVI,
            -180.0f, 180.0f, NIHIL);
    }
    per (k = ZEPHYRUM; k + II < ANULI_CORPORIS; k++)
    {
        a[k] = _anulus_corporis(f->p, CORPUS[ANULI_CORPORIS - I - k].y,
            k ? 0.012f : 0.0f);
    }
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_CAMISIA, a,
        ANULI_CORPORIS - II, XVI, -180.0f, 180.0f, NIHIL);
}

interior vacuum
_caudam (
    Faber* f)
{
    hic_manens constans f32 CAUDA[VI][IV] = {
        /* y, z, radius, inclinatio plani */
        { 0.86f, -0.40f, 0.09f, 0.7f }, { 0.70f, -0.60f, 0.15f, 0.8f },
        { 0.52f, -0.77f, 0.185f, 0.7f }, { 0.34f, -0.90f, 0.17f, 0.6f },
        { 0.18f, -0.99f, 0.11f, 0.5f }, { 0.06f, -1.05f, 0.0f, 0.5f }
    };
    IncolaAnulus a[VI];
             i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 r = CAUDA[k][II];
        f32 i = CAUDA[k][III];

        a[k].centrum  = _v(0.0f, CAUDA[k][ZEPHYRUM], CAUDA[k][I]
            - (f->p->ambitus - 1.0f) * 0.5f);
        a[k].u        = _v(r, 0.0f, 0.0f);
        a[k].v        = _v(0.0f, r * i, -r * (1.0f - i * 0.4f));
        a[k].dentes   = k > I ? -0.14f : 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAUDA, P_CAUDA, a, VI, X,
        -180.0f, 180.0f, NIHIL);
}

interior vacuum
_ungues (
     Faber* f,
       s32  articulus,
       f32  x,
       f32  y,
       f32  z,
       f32  passus,
       i32  numerus,
       b32  deorsum)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        IncolaAnulus a[II];
                 f32 m = ((f32)k - (f32)(numerus - I) * 0.5f) * passus;

        a[ZEPHYRUM].centrum  = _v(x + (deorsum ? 0.0f : m), y, z
            + (deorsum ? m : 0.0f));
        a[ZEPHYRUM].u        = _v(0.028f, 0.0f, 0.0f);
        a[ZEPHYRUM].v        = deorsum ? _v(0.0f, 0.0f, 0.028f)
            : _v(0.0f, 0.028f, 0.0f);
        a[ZEPHYRUM].dentes   = 0.0f;
        a[I]                 = a[ZEPHYRUM];
        a[I].centrum         = stereometria_addere(a[I].centrum,
            deorsum ? _v(0.0f, -0.10f, 0.02f) : _v(0.0f, -0.035f,
                0.09f));
        a[I].u               = _v(0.0f, 0.0f, 0.0f);
        a[I].v               = a[I].u;
        incola_fabrica_anulos(f->f, articulus, P_UNGUIS, a, II, IV,
            -180.0f, 180.0f, NIHIL);
    }
}

interior vacuum
_bracchium (
          Faber* f,
            i32  latus,
    IncolaRegio* regiones)
{
    IncolaAnulus a[VII];
             f32 s = latus ? -1.0f : 1.0f;
             f32 x = s * UMERUS_X * (0.35f + 0.65f * f->p->ambitus);
             s32 superior = (s32)(latus ? INCOLAE_BRACCHIUM_DEXTRUM
                 : INCOLAE_BRACCHIUM_SINISTRUM);
             s32 inferior = superior + I;

    /* manica superior */
    a[ZEPHYRUM]  = _anulus(x, 2.15f, 0.0f, 0.0f, 0.0f);
    a[I]         = _anulus(x, 2.11f, 0.0f, 0.13f, 0.15f);
    a[II]        = _anulus(x, 1.98f, 0.0f, 0.20f, 0.22f);
    a[III]       = _anulus(x, 1.75f, 0.0f, 0.225f, 0.24f);
    a[IV]        = _anulus(x, 1.47f, 0.0f, 0.235f, 0.25f);
    a[V]         = _anulus(x, 1.42f, 0.0f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, superior, P_MANICA, a, VI, X, -180.0f,
        180.0f, &regiones[ZEPHYRUM]);
    /* manica inferior et risus revolutus */
    a[ZEPHYRUM]  = _anulus(x, 1.56f, 0.0f, 0.18f, 0.19f);
    a[I]         = _anulus(x, 1.47f, 0.01f, 0.24f, 0.255f);
    a[II]        = _anulus(x, 1.26f, 0.02f, 0.25f, 0.265f);
    incola_fabrica_anulos(f->f, inferior, P_MANICA, a, III, X, -180.0f,
        180.0f, &regiones[I]);
    a[ZEPHYRUM]  = _anulus(x, 1.34f, 0.02f, 0.245f, 0.26f);
    a[I]         = _anulus(x, 1.33f, 0.02f, 0.29f, 0.305f);
    a[II]        = _anulus(x, 1.17f, 0.02f, 0.285f, 0.30f);
    a[III]       = _anulus(x, 1.16f, 0.02f, 0.15f, 0.16f);
    incola_fabrica_anulos(f->f, inferior, P_RISUS, a, IV, X, -180.0f,
        180.0f, &regiones[II]);
    /* antebracchium pilosum et manus */
    a[ZEPHYRUM]  = _anulus(x, 1.22f, 0.02f, 0.16f, 0.18f);
    a[I]         = _anulus(x, 1.04f, 0.03f, 0.165f, 0.185f);
    a[II]        = _anulus(x, 0.88f, 0.05f, 0.15f, 0.19f);
    a[III]       = _anulus(x, 0.76f, 0.07f, 0.12f, 0.16f);
    a[IV]        = _anulus(x, 0.70f, 0.08f, 0.0f, 0.0f);
    a[I].dentes  = 0.10f;
    incola_fabrica_anulos(f->f, inferior, P_PILUS, a, V, VIII, -180.0f,
        180.0f, &regiones[III]);
    _ungues(f, inferior, x, 0.76f, 0.08f, 0.075f, IV, VERUM);
}

interior vacuum
_crus (
          Faber* f,
            i32  latus,
    IncolaRegio* regiones)
{
    IncolaAnulus a[VII];
             f32 x = (latus ? -COXA_X : COXA_X) * f->p->ambitus;
             s32 articulus = (s32)(INCOLAE_CRUS_SINISTRUM + latus);

    si (!(f->p->vestes & INCOLAE_VESTIS_OCREAE))
    {
        a[ZEPHYRUM]  = _anulus(x, 0.66f, 0.0f, 0.20f, 0.20f);
        a[I]         = _anulus(x, 0.44f, 0.0f, 0.25f, 0.25f);
        a[II]        = _anulus(x, 0.24f, 0.01f, 0.235f, 0.24f);
        a[II].dentes = 0.12f;
        a[III]       = _anulus(x, 0.17f, 0.08f, 0.22f, 0.29f);
        a[IV]        = _anulus(x, 0.07f, 0.12f, 0.25f, 0.34f);
        a[V]         = _anulus(x, 0.0f, 0.12f, 0.24f, 0.33f);
        a[VI]        = _anulus(x, 0.0f, 0.12f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, articulus, P_PILUS, a, VII, X,
            -180.0f, 180.0f, &regiones[ZEPHYRUM]);
        _ungues(f, articulus, x, 0.05f, 0.42f, 0.105f, IV, FALSUM);
        redde;
    }
    /* ocrea gummea: tibia, pes, solea, lingula */
    a[ZEPHYRUM]  = _anulus(x, 0.30f, 0.0f, 0.20f, 0.20f);
    a[I]         = _anulus(x, 0.42f, 0.0f, 0.24f, 0.24f);
    a[II]        = _anulus(x, 0.42f, 0.0f, 0.27f, 0.27f);
    a[III]       = _anulus(x, 0.22f, 0.01f, 0.24f, 0.25f);
    a[IV]        = _anulus(x, 0.17f, 0.08f, 0.24f, 0.32f);
    a[V]         = _anulus(x, 0.06f, 0.12f, 0.26f, 0.38f);
    incola_fabrica_anulos(f->f, articulus, P_GUMMI, a, VI, XII, -180.0f,
        180.0f, &regiones[ZEPHYRUM]);
    a[ZEPHYRUM]  = _anulus(x, 0.07f, 0.12f, 0.27f, 0.395f);
    a[I]         = _anulus(x, 0.0f, 0.12f, 0.27f, 0.395f);
    a[II]        = _anulus(x, 0.0f, 0.12f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, articulus, P_SOLEA, a, III, XII,
        -180.0f, 180.0f, &regiones[I]);
    incola_fabrica_capsam(f->f, articulus, P_CORIUM, P_CORIUM, _v(x,
        0.29f, 0.258f), _v(0.10f, 0.0f, 0.0f), _v(0.0f, 0.032f, 0.0f),
        _v(0.0f, 0.0f, 0.025f));
}


/* ==================================================
 * Vestes
 * ================================================== */

interior vacuum
_collare (
    Faber* f)
{
    IncolaAnulus a[III];
             i32 k;

    a[ZEPHYRUM]  = _anulus(0.0f, 2.30f, 0.0f, 0.25f, 0.23f);
    a[I]         = _anulus(0.0f, 2.37f, 0.0f, 0.30f, 0.28f);
    a[II]        = _anulus_corporis(f->p, 2.17f, 0.06f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_COLLARE, a, III, XVI,
        28.0f, 332.0f, NIHIL);
    /* cuspides collaris */
    per (k = ZEPHYRUM; k < II; k++)
    {
        IncolaCancellus c;
                    f32 s = k ? -1.0f : 1.0f;

        c.ordines                    = III;
        c.columnae                   = II;
        c.centra[ZEPHYRUM]           = _v(0.0f, 2.1f, 0.0f);
        c.centra[I]                  = c.centra[ZEPHYRUM];
        c.centra[II]                 = c.centra[ZEPHYRUM];
        c.puncta[ZEPHYRUM][ZEPHYRUM] = _v(s * 0.03f, 2.27f, 0.285f);
        c.puncta[ZEPHYRUM][I]        = _v(s * 0.20f, 2.35f, 0.225f);
        c.puncta[I][ZEPHYRUM]        = _in_corpore(f->p, s * 12.0f,
            2.16f, 0.09f);
        c.puncta[I][I]               = _in_corpore(f->p, s * 48.0f,
            2.16f, 0.08f);
        c.puncta[II][ZEPHYRUM]       = _in_corpore(f->p, s * 25.0f,
            2.00f, 0.05f);
        c.puncta[II][I]              = _in_corpore(f->p, s * 27.0f,
            2.00f, 0.05f);
        incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_COLLARE, &c,
            NIHIL);
    }
}

interior vacuum
_focale (
    Faber* f)
{
    StereometriaVector m = _in_corpore(f->p, 0.0f, 2.12f, 0.075f);
                   i32 k;

    incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_FOCALE, m, _v(0.065f,
        0.0f, 0.0f), _v(0.0f, 0.065f, 0.0f), _v(0.0f, 0.0f, 0.05f),
        VI, NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        IncolaAnulus a[III];
                 f32 s = k % II ? -1.0f : 1.0f;
                 b32 cauda = k > I;
                 i32 j;

        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 r = j == ZEPHYRUM ? 0.025f : cauda || j == I ? 0.055f
                : 0.075f;
            f32 d = (f32)j * 0.5f;

            a[j].centrum  = stereometria_addere(m, cauda ? _v(s * 0.10f
                * d, -0.19f * d, 0.015f) : _v(s * 0.19f * d, 0.025f * d,
                    0.0f));
            a[j].u        = cauda ? _v(r, 0.0f, 0.0f) : _v(0.0f, r,
                0.0f);
            a[j].v        = _v(0.0f, 0.0f, r * 0.45f);
            a[j].dentes   = 0.0f;
        }
        incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_FOCALE, a, III,
            VI, -180.0f, 180.0f, NIHIL);
    }
}

interior vacuum
_lora (
    Faber* f,
      b32  decussata)
{
    hic_manens constans Punctum DECUSSATA[X] = {
        { 34.0f, 1.80f }, { 38.0f, 1.98f }, { 48.0f, 2.12f },
        { 70.0f, 2.20f }, { 100.0f, 2.21f }, { 128.0f, 2.14f },
        { 152.0f, 1.96f }, { 172.0f, 1.72f }, { 190.0f, 1.48f },
        { 207.0f, 1.16f }
    };
    hic_manens constans Punctum RECTA[X] = {
        { 34.0f, 1.80f }, { 38.0f, 1.98f }, { 48.0f, 2.12f },
        { 70.0f, 2.20f }, { 100.0f, 2.21f }, { 126.0f, 2.14f },
        { 140.0f, 1.98f }, { 146.0f, 1.80f }, { 149.0f, 1.62f },
        { 151.0f, 1.42f }
    };
    IncolaRegio regio;
            i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        _lorum(f, decussata ? DECUSSATA : RECTA, X, s, 0.062f,
            k && decussata ? 0.05f : 0.038f, &regio);
    }
}

interior vacuum
_praecinctorium (
    Faber* f)
{
    IncolaAnulus a[VI];

    _pannum_pectoris(f, P_PECTORALE, CINGULUM_Y - 0.04f, 1.86f, 0.46f,
        0.35f, 0.045f);
    _pannum_pectoris(f, P_SACCULUS, 1.36f, 1.68f, 0.19f, 0.21f,
        0.075f);
    _lora(f, VERUM);
    /* pars ima: post aperta, crassa */
    a[ZEPHYRUM]  = _anulus_corporis(f->p, CINGULUM_Y + 0.05f, 0.03f);
    a[I]         = _anulus_corporis(f->p, 0.84f, 0.075f);
    a[II]        = _anulus_corporis(f->p, 0.84f, 0.12f);
    a[II].centrum.y = 0.44f;
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_LIMBUS, a, III, XVIII,
        -146.0f, 146.0f, NIHIL);
    /* interior: centrum extra, ut facies intro spectet */
    {
        IncolaCancellus c;
                    i32 o;
                    i32 k;

        c.ordines   = II;
        c.columnae  = XIX;
        per (o = ZEPHYRUM; o < II; o++)
        {
            per (k = ZEPHYRUM; k < XIX; k++)
            {
                f32 g = (-146.0f + 292.0f * (f32)k / 18.0f) * GRADUS;
                constans IncolaAnulus* n = &a[o + I];

                c.puncta[o][k] = _v(n->u.x * 0.98f * (f32)sin((f64)g),
                    n->centrum.y, n->centrum.z + n->v.z * 0.98f
                        * (f32)cos((f64)g));
            }
            c.centra[o] = _v(0.0f, 50.0f, 0.0f);
        }
        incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_TELA, &c,
            NIHIL);
    }
}

interior vacuum
_cingulum (
    Faber* f)
{
    IncolaAnulus a[IV];
    StereometriaVector m;

    a[ZEPHYRUM]  = _anulus_corporis(f->p, CINGULUM_Y + 0.065f, 0.0f);
    a[I]         = _anulus_corporis(f->p, CINGULUM_Y + 0.065f, 0.075f);
    a[II]        = _anulus_corporis(f->p, CINGULUM_Y - 0.065f, 0.08f);
    a[III]       = _anulus_corporis(f->p, CINGULUM_Y - 0.065f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_CINGULUM, a, IV,
        XVIII, -180.0f, 180.0f, NIHIL);
    m = _in_corpore(f->p, 180.0f, CINGULUM_Y, 0.085f);
    incola_fabrica_capsam(f->f, INCOLAE_CORPUS, P_AES, P_AES, m,
        _v(0.09f, 0.0f, 0.0f), _v(0.0f, 0.08f, 0.0f), _v(0.0f, 0.0f,
            0.02f));
}

/* res in cingulo: @angulus ubi pendeat */
interior vacuum
_capsam_cinguli (
    Faber* f,
      i32  genus,
      i32  frons,
      f32  angulus,
      f32  y,
      f32  ultra,
      f32  latum,
      f32  altum,
      f32  crassum)
{
    f32 s = (f32)sin((f64)(angulus * GRADUS));
    f32 c = (f32)cos((f64)(angulus * GRADUS));

    incola_fabrica_capsam(f->f, INCOLAE_CORPUS, genus, frons,
        _in_corpore(f->p, angulus, y, ultra), _v(c * latum, 0.0f, -s
            * latum), _v(0.0f, altum, 0.0f), _v(s * crassum, 0.0f, c
            * crassum));
}

interior vacuum
_marsupia (
    Faber* f)
{
    _capsam_cinguli(f, P_CORIUM, P_MARSUPIUM, 45.0f, 0.98f, 0.17f,
        0.235f, 0.20f, 0.095f);
    _capsam_cinguli(f, P_CHARTA, P_CHARTA, 50.0f, 1.22f, 0.17f, 0.13f,
        0.12f, 0.03f);
    _capsam_cinguli(f, P_CHARTA, P_CHARTA, 38.0f, 1.19f, 0.14f, 0.09f,
        0.13f, 0.025f);
    _capsam_cinguli(f, P_CORIUM, P_MARSUPIUM, -6.0f, 1.00f, 0.15f,
        0.155f, 0.165f, 0.075f);
    _capsam_cinguli(f, P_CORIUM, P_MARSUPIUM, -44.0f, 1.00f, 0.16f,
        0.18f, 0.185f, 0.085f);
    /* clavis cochlearum */
    _capsam_cinguli(f, P_FERRUM, P_FERRUM, 17.0f, 0.99f, 0.12f, 0.028f,
        0.20f, 0.02f);
    _capsam_cinguli(f, P_FERRUM, P_FERRUM, 17.0f, 1.21f, 0.12f, 0.065f,
        0.05f, 0.024f);
}

interior vacuum
_bracas (
          Faber* f,
    IncolaRegio* regiones)
{
    IncolaAnulus a[VII];
             i32 k;

    _pannum_pectoris(f, P_PECTORALE, 1.32f, 1.86f, 0.52f, 0.36f,
        0.045f);
    _pannum_pectoris(f, P_SACCULUS, 1.44f, 1.72f, 0.19f, 0.21f,
        0.075f);
    _lora(f, FALSUM);
    a[ZEPHYRUM]  = _anulus_corporis(f->p, 1.42f, 0.0f);
    a[I]         = _anulus_corporis(f->p, 1.42f, 0.045f);
    a[II]        = _anulus_corporis(f->p, 1.20f, 0.05f);
    a[III]       = _anulus_corporis(f->p, 0.90f, 0.07f);
    a[IV]        = _anulus_corporis(f->p, 0.66f, 0.06f);
    a[V]         = _anulus(0.0f, 0.50f, 0.0f, 0.40f, 0.34f);
    a[VI]        = _anulus(0.0f, 0.48f, 0.0f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_TELA, a, VII, XVI,
        -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = (k ? -COXA_X : COXA_X) * f->p->ambitus;

        a[ZEPHYRUM]  = _anulus(x, 0.92f, 0.02f, 0.36f, 0.50f);
        a[I]         = _anulus(x, 0.66f, 0.02f, 0.395f, 0.485f);
        a[II]        = _anulus(x, 0.48f, 0.01f, 0.365f, 0.42f);
        a[III]       = _anulus(x, 0.37f, 0.0f, 0.30f, 0.32f);
        a[III].dentes = -0.07f;
        a[IV]        = _anulus(x, 0.35f, 0.0f, 0.20f, 0.20f);
        incola_fabrica_anulos(f->f, (s32)(INCOLAE_CRUS_SINISTRUM + k),
            P_CRUS_BRACAE, a, V, XII, -180.0f, 180.0f, regiones);
    }
}

/* @lata: ala, @alta: calvaria pillei */
interior vacuum
_pilleum (
    Faber* f)
{
    IncolaAnulus a[VII];
             f32 c = f->p->caput;
             b32 stramineus = (f->p->vestes & INCOLAE_VESTIS_STRAMINEUS)
                 != ZEPHYRUM;
             f32 y = CAPUT_Y + (stramineus ? 0.46f : 0.36f) * c;
             f32 z = stramineus ? -0.15f * c : -0.03f;

    si (stramineus)
    {
        /* ala lata, clausa: subter (cum operculo), margo fimbriatus,
         * supra */
        a[ZEPHYRUM]  = _anulus(0.0f, y - 0.01f * c, z, 0.0f, 0.0f);
        a[I]         = _anulus(0.0f, y - 0.01f * c, z, 0.50f * c,
            0.46f * c);
        a[II]        = _anulus(0.0f, y + 0.00f * c, z, 0.82f * c,
            0.80f * c);
        a[III]       = _anulus(0.0f, y - 0.08f * c, z, 1.12f * c,
            1.10f * c);
        a[III].dentes = 0.05f;
        a[IV]        = _anulus(0.0f, y - 0.05f * c, z, 1.09f * c,
            1.07f * c);
        a[V]         = _anulus(0.0f, y + 0.04f * c, z, 0.82f * c,
            0.80f * c);
        a[VI]        = _anulus(0.0f, y + 0.04f * c, z, 0.45f * c,
            0.41f * c);
        incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_STRAMEN_ALA, a,
            VII, XXXVI, -180.0f, 180.0f, NIHIL);
    }
    alioquin
    {
        a[ZEPHYRUM]  = _anulus(0.0f, y - 0.03f * c, -0.02f, 0.44f * c,
            0.38f * c);
        a[I]         = _anulus(0.0f, y - 0.07f * c, -0.02f, 0.80f * c,
            0.74f * c);
        a[II]        = _anulus(0.0f, y - 0.02f * c, -0.02f, 0.81f * c,
            0.75f * c);
        a[III]       = _anulus(0.0f, y + 0.05f * c, -0.02f, 0.50f * c,
            0.44f * c);
        incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_PILLEUS, a, IV,
            XX, -180.0f, 180.0f, NIHIL);
    }
    /* calvaria */
    a[ZEPHYRUM]  = _anulus(0.0f, y - 0.02f * c, z, 0.54f * c,
        0.49f * c);
    a[I]         = _anulus(0.0f, y + 0.20f * c, z, 0.51f * c,
        0.46f * c);
    a[II]        = _anulus(0.0f, y + (stramineus ? 0.36f : 0.38f) * c,
        z, (stramineus ? 0.40f : 0.47f) * c, (stramineus ? 0.36f
            : 0.42f) * c);
    a[III]       = _anulus(0.0f, y + 0.44f * c, z, (stramineus
        ? 0.24f : 0.40f) * c, (stramineus ? 0.22f : 0.35f) * c);
    a[IV]        = _anulus(0.0f, y + (stramineus ? 0.46f : 0.40f) * c,
        z, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, stramineus ? P_STRAMEN
        : P_PILLEUS, a, V, XVI, -180.0f, 180.0f, NIHIL);
    a[ZEPHYRUM]  = _anulus(0.0f, y + 0.18f * c, z, 0.50f * c,
        0.45f * c);
    a[I]         = _anulus(0.0f, y + 0.17f * c, z, 0.53f * c,
        0.48f * c);
    a[II]        = _anulus(0.0f, y + 0.03f * c, z, 0.555f * c,
        0.505f * c);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_VITTA, a, III, XVI,
        -180.0f, 180.0f, NIHIL);
}


/* ==================================================
 * Ossa et initium
 * ================================================== */

hic_manens constans character* constans TITULI[INCOLAE_ARTICULI] = {
    "radix", "corpus", "caput", "pilleus", "oculus_sin", "oculus_dex",
    "auris_sin", "auris_dex", "bracchium_sin", "antebracchium_sin",
    "bracchium_dex", "antebracchium_dex", "crus_sin", "crus_dex",
    "cauda"
};

constans character*
incola_articuli_titulus (
    i32 articulus)
{
    redde articulus < (i32)INCOLAE_ARTICULI ? TITULI[articulus] : NIHIL;
}

interior vacuum
_ossa (
    Faber* f)
{
    hic_manens constans s32 PARENTES[INCOLAE_ARTICULI] = {
        -1, INCOLAE_RADIX, INCOLAE_CORPUS, INCOLAE_CAPUT, INCOLAE_CAPUT,
        INCOLAE_CAPUT, INCOLAE_CAPUT, INCOLAE_CAPUT, INCOLAE_CORPUS,
        INCOLAE_BRACCHIUM_SINISTRUM, INCOLAE_CORPUS,
        INCOLAE_BRACCHIUM_DEXTRUM, INCOLAE_RADIX, INCOLAE_RADIX,
        INCOLAE_CORPUS
    };
       StereometriaVector loci[INCOLAE_ARTICULI];
    StereometriaQuaternio rotationes[INCOLAE_ARTICULI];
    f32 c = f->p->caput;
    f32 x = UMERUS_X * (0.35f + 0.65f * f->p->ambitus);
    f32 g = f->p->ambitus;
    f32 i = INCLINATIO_BRACCHII * GRADUS;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)INCOLAE_ARTICULI; k++)
    {
        rotationes[k] = stereometria_quaternio_identitas();
    }
    loci[INCOLAE_RADIX]            = _v(0.0f, 0.0f, 0.0f);
    loci[INCOLAE_CORPUS]           = _v(0.0f, COXA_Y, 0.0f);
    loci[INCOLAE_CAPUT]            = _v(0.0f, COLLUM_Y, 0.0f);
    loci[INCOLAE_PILLEUS]          = _caput_locare(f, 0.0f, 0.36f,
        -0.03f);
    loci[INCOLAE_OCULUS_SINISTER]  = _caput_locare(f, 0.262f, 0.085f,
        0.408f);
    loci[INCOLAE_OCULUS_DEXTER]    = _caput_locare(f, -0.262f, 0.085f,
        0.408f);
    loci[INCOLAE_AURIS_SINISTRA]   = _caput_locare(f, 0.47f, 0.22f,
        -0.04f);
    loci[INCOLAE_AURIS_DEXTRA]     = _caput_locare(f, -0.47f, 0.22f,
        -0.04f);
    loci[INCOLAE_BRACCHIUM_SINISTRUM]      = _v(x, UMERUS_Y, 0.0f);
    loci[INCOLAE_ANTEBRACCHIUM_SINISTRUM]  = _v(x, CUBITUS_Y, 0.0f);
    loci[INCOLAE_BRACCHIUM_DEXTRUM]        = _v(-x, UMERUS_Y, 0.0f);
    loci[INCOLAE_ANTEBRACCHIUM_DEXTRUM]    = _v(-x, CUBITUS_Y, 0.0f);
    loci[INCOLAE_CRUS_SINISTRUM]   = _v(COXA_X * g, COXA_Y, 0.0f);
    loci[INCOLAE_CRUS_DEXTRUM]     = _v(-COXA_X * g, COXA_Y, 0.0f);
    loci[INCOLAE_CAUDA]            = _v(0.0f, 0.82f, -0.42f * g);
    rotationes[INCOLAE_BRACCHIUM_SINISTRUM] =
        stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), i);
    rotationes[INCOLAE_BRACCHIUM_DEXTRUM] =
        stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), -i);
    rotationes[INCOLAE_PILLEUS] = f->p->vestes
        & INCOLAE_VESTIS_STRAMINEUS
        ? stereometria_quaternio_ex_axe(_v(1.0f, 0.0f, 0.0f), -34.0f
            * GRADUS)
        : stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), 8.0f
            * GRADUS);
    per (k = ZEPHYRUM; k < (i32)INCOLAE_ARTICULI; k++)
    {
        (vacuum)incola_fabrica_articulus(f->f, TITULI[k], PARENTES[k],
            loci[k], rotationes[k]);
    }
}

interior vacuum
_tingere (
    IncolaePraescriptum* p,
                    i32  color,
                    i32  r,
                    i32  g,
                    i32  b)
{
    p->colores[color][ZEPHYRUM]  = (i8)r;
    p->colores[color][I]         = (i8)g;
    p->colores[color][II]        = (i8)b;
}

vacuum
incola_ordinarius (
    IncolaePraescriptum* p)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->statura  = 1.0f;
    p->ambitus  = 1.0f;
    p->caput    = 1.0f;
    p->rostrum  = 1.0f;
    p->semen    = I;
    p->vestes   = INCOLAE_VESTIS_PILLEUS
        | INCOLAE_VESTIS_PRAECINCTORIUM | INCOLAE_VESTIS_MARSUPIA
        | INCOLAE_VESTIS_FOCALE;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 44u, 44u, 56u);
    _tingere(p, INCOLAE_PILUS_CLARUS, 226u, 218u, 202u);
    _tingere(p, INCOLAE_CAMISIAE_CAMPUS, 226u, 212u, 190u);
    _tingere(p, INCOLAE_CAMISIAE_VIRGAE, 158u, 50u, 44u);
    _tingere(p, INCOLAE_PRAECINCTORII, 46u, 64u, 82u);
    _tingere(p, INCOLAE_CORII, 154u, 98u, 54u);
    _tingere(p, INCOLAE_PILLEI, 82u, 86u, 60u);
    _tingere(p, INCOLAE_VITTAE, 150u, 66u, 46u);
    _tingere(p, INCOLAE_FOCALIS, 116u, 34u, 36u);
    _tingere(p, INCOLAE_OCREARUM, 42u, 46u, 50u);
}

vacuum
incola_agricola (
    IncolaePraescriptum* p)
{
    incola_ordinarius(p);
    p->vestes = INCOLAE_VESTIS_STRAMINEUS | INCOLAE_VESTIS_BRACAE
        | INCOLAE_VESTIS_OCREAE;
    _tingere(p, INCOLAE_CAMISIAE_CAMPUS, 232u, 212u, 180u);
    _tingere(p, INCOLAE_CAMISIAE_VIRGAE, 146u, 70u, 62u);
    _tingere(p, INCOLAE_PRAECINCTORII, 82u, 98u, 118u);
    _tingere(p, INCOLAE_PILLEI, 206u, 170u, 106u);
    _tingere(p, INCOLAE_VITTAE, 112u, 58u, 42u);
}

Statua*
incola_struere (
    constans IncolaePraescriptum* p,
                         Piscina* piscina)
{
          Faber f;
    IncolaRegio regiones[VII];
            i32 k;

    f.p  = p;
    f.f  = incola_fabrica_creare(piscina, _pingere, p);
    si (!f.f)
    {
        redde NIHIL;
    }
    _ossa(&f);
    _caput(&f);
    _truncum(&f);
    _caudam(&f);
    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    per (k = ZEPHYRUM; k < II; k++)
    {
        _bracchium(&f, k, regiones);
        _crus(&f, k, regiones + IV);
    }
    _collare(&f);
    si (p->vestes & INCOLAE_VESTIS_FOCALE)
    {
        _focale(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_PRAECINCTORIUM)
    {
        _praecinctorium(&f);
        _cingulum(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_MARSUPIA)
    {
        _marsupia(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_BRACAE)
    {
        _bracas(&f, regiones + VI);
    }
    si (p->vestes & (INCOLAE_VESTIS_PILLEUS
        | INCOLAE_VESTIS_STRAMINEUS))
    {
        _pilleum(&f);
    }
    redde incola_fabrica_finire(f.f, SCALA_MUNDI * p->statura);
}
