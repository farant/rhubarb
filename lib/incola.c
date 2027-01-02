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
#define COXA_CORVI_X    0.24f
#define TALUS_Y         0.17f
#define TALUS_CORVI_Y   0.05f
#define CAPUT_Y         2.70f
#define UMERUS_X        0.47f
#define UMERUS_Y        2.05f
#define CUBITUS_Y       1.50f
#define MANUS_Y         0.80f

/* bucina a tergo, os deorsum et extra */
#define BUCINAE_AXIS_X  -0.78f
#define BUCINAE_AXIS_Y  -0.60f
#define BUCINAE_AXIS_Z  -0.10f
#define COXA_X          0.30f
#define COXA_Y          0.62f
#define INCLINATIO_BRACCHII  15.0f
#define CINGULUM_Y      1.12f
#define STOLA_Y         1.30f    /* cardo dimidiarum */
#define STOLA_AMPLA_Y   1.52f

/* cardo taeniae mensoriae: ante collum */
#define MENSORIAE_Y     2.18f
#define MENSORIAE_Z     0.34f

nomen enumeratio {
    P_CALVA = ZEPHYRUM, P_ROSTRUM, P_NASUS, P_OCULUS, P_IUBA, P_AURIS,
    P_PILUS, P_CAUDA, P_UNGUIS,
    P_CAMISIA, P_MANICA, P_RISUS, P_COLLARE,
    P_TELA, P_PECTORALE, P_SACCULUS, P_LORUM, P_LIMBUS, P_CRUS_BRACAE,
    P_CORIUM, P_MARSUPIUM, P_CINGULUM, P_AES, P_CHARTA, P_FERRUM,
    P_PILLEUS, P_VITTA, P_STRAMEN, P_STRAMEN_ALA, P_FOCALE,
    P_GUMMI, P_SOLEA, P_BRACAE, P_COLOBIUM, P_SUBUCULA,
    P_SUBUCULA_CRUS, P_COSTAE,
    P_STOLA, P_SAGUM, P_LINTEUM, P_MITRA, P_MITRA_ALA, P_CALCEUS,
    P_VIMEN, P_NUX, P_CAROTA, P_FOLIUM,
    P_ROSTRUM_CORVI, P_PES, P_PENNA, P_LACERNA, P_LACERNA_INTUS,
    P_PERA, P_PERAE_LORUM,
    P_BRACAE_AMPLAE, P_ZONA, P_BALTEUS, P_PERSPICILLUM, P_UMBRACULUM,
    P_AMICULUM, P_FIMBRIA, P_VELUM, P_GEMMA, P_UMBELLA, P_LIGNUM,
    P_RETINACULUM, P_BRACAE_BREVES, P_CUCUPHA, P_CUCUPHAE_LIMBUS,
    P_DIARIUM, P_PAENULA, P_CUCULLIO, P_INVOLUCRUM,
    P_BUCINA, P_MITELLA, P_ZONA_FUSCA, P_MENSORIA, P_BACA, P_BULLA,
    P_FLOS, P_FLORIS_FOLIUM
} Pictura;

/* centrum ultra pannum: facies interior spectatur */
#define CENTRUM_ULTRA    20.0f

nomen structura {
    f32 y;
    f32 rx;
    f32 radius_z;
    f32 z;
} Linea;

/* truncus pilosus et camisia, ab imo */
hic_manens constans Linea CORPUS[ANULI_CORPORIS] = {
    { 0.44f, 0.40f, 0.34f, 0.00f },
    { 0.58f, 0.60f, 0.50f, 0.02f },
    { 0.90f, 0.68f, 0.59f, 0.05f },
    { 1.25f, 0.66f, 0.58f, 0.05f },
    { 1.60f, 0.60f, 0.51f, 0.03f },
    { 1.90f, 0.54f, 0.44f, 0.01f },
    { 2.10f, 0.48f, 0.39f, 0.00f },
    { 2.22f, 0.43f, 0.36f, 0.00f },
    { 2.34f, 0.40f, 0.34f, 0.00f }
};

/* corvus: gracilior, erectus */
hic_manens constans Linea CORPUS_CORVI[ANULI_CORPORIS] = {
    { 0.44f, 0.28f, 0.24f, 0.00f },
    { 0.58f, 0.40f, 0.35f, 0.01f },
    { 0.90f, 0.47f, 0.41f, 0.03f },
    { 1.25f, 0.50f, 0.43f, 0.04f },
    { 1.60f, 0.49f, 0.42f, 0.03f },
    { 1.90f, 0.46f, 0.39f, 0.01f },
    { 2.10f, 0.42f, 0.35f, 0.00f },
    { 2.22f, 0.37f, 0.32f, 0.00f },
    { 2.34f, 0.31f, 0.28f, 0.00f }
};

hic_manens constans Linea CALVA_CORVI[ANULI_CALVAE] = {
    { 0.46f, 0.00f, 0.00f, -0.02f },
    { 0.41f, 0.24f, 0.24f, -0.02f },
    { 0.29f, 0.38f, 0.38f, -0.01f },
    { 0.12f, 0.45f, 0.45f, 0.00f },
    { -0.06f, 0.47f, 0.46f, 0.00f },
    { -0.22f, 0.45f, 0.43f, -0.01f },
    { -0.35f, 0.41f, 0.38f, -0.02f },
    { -0.46f, 0.36f, 0.33f, -0.02f },
    { -0.60f, 0.30f, 0.27f, -0.02f }
};

/* calva, a vertice; y a CAPUT_Y */
hic_manens constans Linea CALVA[ANULI_CALVAE] = {
    { 0.55f, 0.00f, 0.00f, -0.04f },
    { 0.50f, 0.27f, 0.24f, -0.04f },
    { 0.37f, 0.45f, 0.39f, -0.03f },
    { 0.17f, 0.54f, 0.45f, -0.02f },
    { -0.04f, 0.56f, 0.46f, -0.01f },
    { -0.22f, 0.55f, 0.45f, -0.01f },
    { -0.36f, 0.51f, 0.42f, -0.01f },
    { -0.48f, 0.46f, 0.39f, -0.01f },
    { -0.64f, 0.38f, 0.33f, -0.01f }
};

nomen structura {
    constans IncolaePraescriptum* p;
                   IncolaFabrica* f;
} Faber;

interior b32
_corvus (
    constans IncolaePraescriptum* p)
{
    redde p->genus == INCOLAE_GENUS_CORVUS;
}

interior f32
_talus_y (
    constans IncolaePraescriptum* p)
{
    redde _corvus(p) ? TALUS_CORVI_Y : TALUS_Y;
}

interior constans Linea*
_lineae_corporis (
    constans IncolaePraescriptum* p)
{
    redde _corvus(p) ? CORPUS_CORVI : CORPUS;
}

interior f32
_umerus_x (
    constans IncolaePraescriptum* p)
{
    redde (_corvus(p) ? 0.40f : UMERUS_X) * (0.35f
        + 0.65f * p->ambitus);
}

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_modulus (
    f32 x)
{
    redde x < 0.0f ? -x : x;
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
    f32  r,
    f32  g,
    f32  b,
    f32  lux)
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
                   f32 fascia,
                   f32 tremor)
{
    f32 a     = q.x < 0.0f ? -q.x : q.x;
    f32 intus = (q.y > 0.05f ? 0.125f + (q.y - 0.05f) * 0.16f : 0.125f
        + (0.05f - q.y) * 0.12f) * fascia;
    f32 infra  = -0.17f + (a - 0.12f) * 0.42f;
    f32 gula   = -0.24f - (0.35f - q.z) * 0.28f;

    si (q.y < (gula > -0.24f ? -0.24f : gula) + tremor * 1.6f)
    {
        redde VERUM;
    }
    si (q.z < -0.13f + tremor)
    {
        /* gena clara sub aure retro currit */
        redde !(q.y < 0.05f + tremor && q.z > -0.24f + tremor);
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
    StereometriaVector q = _v(t->locus.x * k / p->facies, (t->locus.y
        - CAPUT_Y)
        * k, t->locus.z * k);
    f32 tremor = ((f32)_sors(t->x, t->y / III, p->semen + XVII)
        / 255.0f - 0.5f) * 0.05f;
    f32 a    = q.x < 0.0f ? -q.x : q.x;
    f32 lux  = _pili(t->x, t->y, p->semen);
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
        obscurum = (a > (0.125f + (0.62f - r) * 0.05f) * p->fascia
            + tremor * 0.4f && q.y > -0.17f + (a - 0.12f) * 0.42f
                + tremor && r < 0.62f + tremor)
            || (r < 0.45f + tremor && q.y < -0.27f + tremor);
        lux = 1.0f + (lux - 1.0f) * 0.45f;
        si (q.y < -0.24f)
        {
            lux *= 0.88f;
        }
    }
    alioquin si (genus == P_IUBA)
    {
        obscurum = FALSUM;
    }
    alioquin
    {
        obscurum = _obscurum_faciei(q, p->fascia, tremor);
        si (q.y < -0.36f)
        {
            lux *= 0.8f;
        }
    }
    _colorem(rgb, p, obscurum ? INCOLAE_PILUS_OBSCURUS
        : INCOLAE_PILUS_CLARUS, obscurum ? lux : 1.0f + (lux - 1.0f)
            * 0.55f);
}

/* per vitrum: iris magna, pupilla, scintilla */
interior vacuum
_oculum_auctum (
    constans IncolaePraescriptum* p,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    f32 r = (f32)t->altitudo * 0.5f;
    f32 x = ((f32)t->x + 0.5f) / r;
    f32 y = ((f32)t->y + 0.5f) / r - 1.0f;
    f32 d = (f32)sqrt((f64)(x * x + y * y));

    si (x < -0.04f && x > -0.24f && y < -0.08f && y > -0.28f)
    {
        _ponere(rgb, 250.0f, 248.0f, 240.0f, 1.0f);
    }
    alioquin si (d < 0.34f)
    {
        _ponere(rgb, 14.0f, 11.0f, 12.0f, 1.0f);
    }
    alioquin si (d < 0.66f)
    {
        si (_corvus(p))
        {
            _ponere(rgb, 150.0f, 116.0f, 88.0f, y > 0.0f ? 1.15f
                : 0.85f);
            redde;
        }
        _ponere(rgb, 96.0f, 62.0f, 42.0f, y > 0.0f ? 1.2f : 0.85f);
    }
    alioquin
    {
        _ponere(rgb, 188.0f, 178.0f, 164.0f, y < -0.2f ? 0.72f : 0.95f);
    }
}

interior vacuum
_oculum (
    constans IncolaePraescriptum* p,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x = t->x;
    s32 y = t->y - t->altitudo / II;
    s32 d;

    si (p->vestes & INCOLAE_VESTIS_PERSPICILLA)
    {
        _oculum_auctum(p, t, rgb);
        redde;
    }
    d = x * x + y * y;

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
        si (_corvus(p))
        {
            _colorem(rgb, p, INCOLAE_OCULORUM, y > ZEPHYRUM ? 1.2f
                : 0.9f);
            redde;
        }
        _ponere(rgb, 70.0f, 42.0f, 28.0f, y > ZEPHYRUM ? 1.25f : 0.9f);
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
    s32 x      = t->x;
    s32 y      = t->y;
    s32 l      = t->latitudo / II;
    s32 a      = t->altitudo;
    s32 mx     = x < ZEPHYRUM ? -x : x;
    f32 lux    = _obliqua(x, y);
    b32 filum  = FALSUM;

    commutatio (genus)
    {
        casus P_PECTORALE:
            /* limbus duplex, bullae in angulis summis */
            filum = (y == III && _sutura(x)) || (mx == l - V
                && _sutura(y));
            si (y < II)
            {
                lux *= 1.15f;
            }
            si ((mx - l + VIII) * (mx - l + VIII) + (y - VI) * (y - VI)
                <= III)
            {
                _ponere(rgb, 176.0f, 122.0f, 74.0f, y < VI ? 1.2f
                    : 0.9f);
                redde;
            }
            frange;
        casus P_SACCULUS:
            filum = (y == IV && _sutura(x)) || (mx == l - II
                && _sutura(y)) || (y == a - III && _sutura(x));
            lux *= y < II ? 1.25f : y == V ? 0.8f : 1.06f;
            si (y < II && mx > l - III)
            {
                _ponere(rgb, 190.0f, 134.0f, 80.0f, 1.0f);
                redde;
            }
            frange;
        casus P_LORUM:
            filum = mx == l - II && _sutura(y);
            frange;
        casus P_LIMBUS:
            filum = (y == a - IV && _sutura(x)) || (mx == l - III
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
            filum = (mx == l / II || mx == l / II + II) && _sutura(y);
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
    _colorem(rgb, p, genus == P_BRACAE || (genus == P_CRUS_BRACAE
        && p->vestes & INCOLAE_VESTIS_FEMORALIA) ? INCOLAE_BRACARUM
            : INCOLAE_PRAECINCTORII, lux);
}

interior vacuum
_corii (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x = t->x;
    s32 y = t->y;
    s32 l = t->latitudo / II;
    s32 a = t->altitudo;
    s32 mx = x < ZEPHYRUM ? -x : x;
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
        si (mx >= l - I || y >= a - I)
        {
            lux *= 0.68f;
        }
        si (mx <= I && y > lapsus - IV && y < lapsus + V)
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
        i32 o = (i32)(y + 4096) / III;
        i32 n = (i32)(y + 4096) % III;
        i32 c = (i32)(x + 4096 + (s32)(o % II) * II) % IV;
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

/* ubi in plica iaceat, 0..1: plicae dimidium per semicirculum aequo
 * angulo, ergo rectae, utcumque pannus latescit */
interior f32
_pars_plicae (
    constans IncolaTexellum* t,
                        i32  dimidium)
{
    f32 g = (f32)atan2((f64)t->locus.x, (f64)t->locus.z)
        / STEREOMETRIA_PI * (f32)dimidium + 100.21f;

    redde g - (f32)floor((f64)g);
}

interior vacuum
_camisiae (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    f32 lux  = 1.0f;

    /* tergum: virgae a media spina numerantur, ne obliquae currant */
    si (genus == P_CAMISIA && t->locus.z < 0.0f)
    {
        x = x < ZEPHYRUM ? x + t->latitudo / II : x - t->latitudo / II;
    }
    si (genus == P_RISUS && (y == ZEPHYRUM || y >= t->altitudo - I))
    {
        lux = 0.8f;
    }
    si (   genus == P_CAMISIA && t->x == ZEPHYRUM && t->locus.z > 0.0f
        && p->camisia != INCOLAE_CAMISIA_FASCIATA)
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
    si (p->camisia == INCOLAE_CAMISIA_FASCIATA)
    {
        s32 fractura = (s32)(_sors(x / II, y / VIII, LXXXIX) % II);

        _colorem(rgb, p, t->locus.y < 1.27f || (i32)(y + fractura
            + 4096) % VIII < III ? INCOLAE_CAMISIAE_VIRGAE
                : INCOLAE_CAMISIAE_CAMPUS, lux * ((x + 4096) % II
                    ? 1.0f : 0.90f));
        redde;
    }
    si (p->camisia == INCOLAE_CAMISIA_STRIATA)
    {
        si (genus == P_RISUS && t->x == ZEPHYRUM && y % IV == II)
        {
            lux = 0.45f;
        }
        _colorem(rgb, p, genus == P_CAMISIA && _pars_plicae(t, IX)
            < 0.42f ? INCOLAE_CAMISIAE_VIRGAE : INCOLAE_CAMISIAE_CAMPUS,
                lux * _granum(x, y, V));
        redde;
    }
    si (p->camisia == INCOLAE_CAMISIA_VIRGATA)
    {
        _virgatam(rgb, p, x, y, lux);
        redde;
    }
    _colorem(rgb, p, p->camisia == INCOLAE_CAMISIA_LINEATA
        && (i32)(y + 4096) % VI < II ? INCOLAE_CAMISIAE_VIRGAE
            : INCOLAE_CAMISIAE_CAMPUS, lux * _granum(x, y, V));
}

/* tunica contexta, cum bracis: sutura media, costae in finibus */
interior vacuum
_subuculae (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    f32 lux = _granum(t->x, t->y, XLI);

    si (genus == P_COSTAE)
    {
        lux *= (t->x + 4096) % III == ZEPHYRUM ? 0.78f : 0.96f;
    }
    alioquin si (t->x == ZEPHYRUM && genus == P_SUBUCULA)
    {
        lux *= 0.72f;
    }
    alioquin si (genus == P_SUBUCULA_CRUS && t->y > t->altitudo - IX)
    {
        lux *= (t->x + 4096) % VI < II ? 0.74f : 0.95f;
    }
    alioquin si (_sors(t->x, t->y / II, XLIII) < XXX)
    {
        lux *= 0.92f;
    }
    _colorem(rgb, p, INCOLAE_CAMISIAE_CAMPUS, lux);
}

/* colobium: margines anteriores, globuli */
interior vacuum
_colobii (
    constans IncolaePraescriptum* p,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 l    = t->latitudo / II;
    s32 mx   = t->x < ZEPHYRUM ? -t->x : t->x;
    f32 lux  = _granum(t->x, t->y, XLVII);

    si (   t->x < ZEPHYRUM && (mx == l - V || mx == l - VI)
        && t->locus.y < 1.72f && t->y % IX < II)
    {
        _ponere(rgb, 206.0f, 164.0f, 92.0f, 1.0f);
        redde;
    }
    si (mx > l - III || t->y > t->altitudo - III)
    {
        lux *= 0.76f;
    }
    alioquin si ((t->x + t->y + 4096) % IV == ZEPHYRUM)
    {
        lux *= 0.90f;
    }
    _colorem(rgb, p, INCOLAE_COLOBII, lux);
}

/* laneum tessellatum magnum: nigrum, mixtum obliquum, clarum */
interior vacuum
_sagi (
    constans IncolaePraescriptum* p,
                             s32  x,
                             s32  y,
                             f32  lux,
                              i8* rgb)
{
    b32 i = (i32)(x + 4096 + IV) % XVI < VIII;
    b32 j = (i32)(y + 4096) % XVI < VIII;

    si (p->vestes & INCOLAE_VESTIS_LAXA && ((i32)(x + 4096 + IV) % XVI
        == XI || (i32)(y + 4096) % XVI == XI))
    {
        /* filum clarum per medium campum */
        _colorem(rgb, p, INCOLAE_LINTEI, lux * (i || j ? 0.72f : 1.0f));
        redde;
    }
    _colorem(rgb, p, (i && j) || ((i || j) && (i32)(x + y + 4096) % III
        == ZEPHYRUM) ? INCOLAE_SAGI_VIRGAE : INCOLAE_SAGI_CAMPUS, lux
            * _granum(x, y, LIX) * (_sors(x, y, LXI) < XL ? 0.9f
                : 1.0f));
}

interior vacuum
_feminae (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    s32 l    = t->latitudo / II;
    s32 mx   = x < ZEPHYRUM ? -x : x;
    f32 lux  = _granum(x, y, LXVII);

    commutatio (genus)
    {
        casus P_STOLA:
            si (   (x + y) % II == ZEPHYRUM && !(p->vestes
                & INCOLAE_VESTIS_AMPLA))
            {
                lux *= 0.90f;
            }
            si (p->vestes & INCOLAE_VESTIS_AMPLA && t->locus.y < 1.52f)
            {
                /* plicae, limbus denticulatus */
                f32 plica = _pars_plicae(t, XI);

                si (   t->locus.y < 0.355f || (t->locus.y < 0.385f && x
                    % IV))
                {
                    _ponere(rgb, 34.0f, 30.0f, 34.0f, y % II && x % IV
                        ? 1.5f : 1.0f);
                    redde;
                }
                lux *= plica < 0.18f ? 0.70f : plica > 0.55f && plica
                    < 0.75f ? 1.10f : 1.0f;
            }
            /* rugae ad imum latiores */
            alioquin si (t->locus.y < 1.1f && (i32)(x + 4096) % XI < II)
            {
                lux *= 0.80f;
            }
            _colorem(rgb, p, INCOLAE_STOLAE, lux);
            redde;
        casus P_SAGUM:
            si (x < ZEPHYRUM && mx == l - III && y % XIV == VIII)
            {
                _ponere(rgb, 24.0f, 22.0f, 24.0f, 1.0f);
                redde;
            }
            /* tergum in medio, frons ad margines */
            _sagi(p, x, y, mx > l - II || y > t->altitudo - II ? 0.78f
                : 1.0f, rgb);
            redde;
        casus P_LINTEUM:
            si ((i32)(x + 4096) % V == ZEPHYRUM)
            {
                lux *= 0.88f;
            }
            _colorem(rgb, p, INCOLAE_LINTEI, lux);
            redde;
        casus P_MITRA: casus P_MITRA_ALA:
            si ((i32)(x + 4096) % (genus == P_MITRA ? VII : V) < II)
            {
                lux *= genus == P_MITRA && y * III > t->altitudo * II
                    ? 0.80f : 0.88f;
            }
            _colorem(rgb, p, INCOLAE_PILLEI, lux);
            redde;
        casus P_CALCEUS:
            /* ligulae transversae in fronte */
            si (mx < IV && t->locus.z > 0.05f && t->locus.y > 0.14f)
            {
                lux *= y % III == ZEPHYRUM ? 1.9f : 0.75f;
            }
            _colorem(rgb, p, INCOLAE_OCREARUM, y < II ? 1.25f : lux);
            redde;
        casus P_VIMEN:
            lux = (i32)((x + 4096) / III + y / II) % II ? 1.0f : 0.74f;
            si (y % II == ZEPHYRUM)
            {
                lux *= 0.86f;
            }
            _ponere(rgb, 162.0f, 116.0f, 70.0f, lux);
            redde;
        casus P_NUX:
            _ponere(rgb, 126.0f, 84.0f, 54.0f, x == ZEPHYRUM ? 0.7f
                : _sors(x, y, LXXI) < LXX ? 0.82f : 1.05f);
            redde;
        casus P_CAROTA:
            _ponere(rgb, 226.0f, 112.0f, 36.0f, y % V == III
                && _sors(x / II, y, LXXIII) < C ? 0.80f : lux);
            redde;
        ordinarius:
            _ponere(rgb, 78.0f, 118.0f, 50.0f, _sors(x, y / II, LXXIX)
                < XC ? 0.72f : 1.08f);
            redde;
    }
}

/* plumae: cuspides per columnas dispersae */
interior vacuum
_plumae (
    constans IncolaePraescriptum* p,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    i32 x      = (i32)(t->x + 4096);
    i32 cella  = x / III;
    i32 y     = (i32)(t->y + 4096) + _sors((s32)cella, ZEPHYRUM,
        p->semen
        + XCVII) % IX;
    i32 k    = _sors((s32)cella, (s32)(y / IX), p->semen + CI);
    f32 lux  = k < LXX ? 0.84f : k < CXC ? 1.0f : 1.20f;

    y %= IX;
    si (y == VIII || (y == VII && x % III != I))
    {
        lux *= 0.70f;
    }
    alioquin si (x % III == I && y > II)
    {
        lux *= 1.16f;
    }
    _colorem(rgb, p, INCOLAE_PILUS_OBSCURUS, lux);
}

/* pannus vetus: maculae tritae, ad imum crebriores */
interior vacuum
_lacernae (
    constans IncolaePraescriptum* p,
                             i32  color,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    f32 imum = (1.35f - t->locus.y) * 150.0f;
    f32 onus = 10.0f + (imum < 0.0f ? 0.0f : imum);
    f32 n    = (f32)(_sors(t->x / V, t->y / VII, CI) + _sors(t->x / II,
        t->y / III, CIII)) * 0.5f;
    f32 lux  = _granum(t->x, t->y, CVII);

    si (n < onus * 0.95f + 14.0f)
    {
        _colorem(rgb, p, INCOLAE_TRITURAE, lux * (_sors(t->x, t->y, CIX)
            < LXXX ? 0.78f : 1.0f));
        redde;
    }
    _colorem(rgb, p, color, lux * (n > 190.0f ? 1.16f : n < 90.0f
        ? 0.88f : 1.0f));
}

interior vacuum
_corvi (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    s32 l    = t->latitudo / II;
    s32 mx   = x < ZEPHYRUM ? -x : x;
    f32 lux  = _granum(x, y, CXIII);

    commutatio (genus)
    {
        casus P_ROSTRUM_CORVI:
            _ponere(rgb, 74.0f, 78.0f, 88.0f, lux * (_sors(x / II, y
                / V, CXXVII) < LXXX ? 0.84f : 1.0f));
            redde;
        casus P_PES:
            _ponere(rgb, 40.0f, 42.0f, 50.0f, y % III ? 1.15f : 0.75f);
            redde;
        casus P_PENNA:
            _colorem(rgb, p, INCOLAE_PILUS_OBSCURUS, mx < I ? 1.5f
                : (x + y + 4096) % IV == ZEPHYRUM ? 0.72f : 1.0f);
            redde;
        casus P_LACERNA:
            /* limbus tritus, globuli in margine dextro */
            si (   x > ZEPHYRUM && mx >= l - VI && mx <= l - V
                && t->locus.z > 0.0f && y % XV >= VII && y % XV < IX)
            {
                _ponere(rgb, 178.0f, 128.0f, 66.0f, 1.1f);
                redde;
            }
            si ((mx >= l - I && t->locus.z > 0.05f) || (y >= t->altitudo
                - I && t->locus.y < 1.0f))
            {
                _colorem(rgb, p, INCOLAE_TRITURAE, 0.92f);
                redde;
            }
            _lacernae(p, INCOLAE_LACERNAE, t, rgb);
            redde;
        casus P_LACERNA_INTUS:
            _colorem(rgb, p, INCOLAE_FOCALIS, lux * 0.95f);
            redde;
        casus P_PERA:
            si (l > VII && (mx == l - II || y == I || y == t->altitudo
                - II))
            {
                lux *= (x + y + 4096) % II ? 0.70f : 1.12f;
            }
            alioquin si (_sors(x / III, y / III, CXXXI) < XXXV)
            {
                lux *= 0.86f;
            }
            _colorem(rgb, p, INCOLAE_CORII, lux);
            redde;
        ordinarius:
            _colorem(rgb, p, INCOLAE_CORII, lux * (mx >= l - I ? 0.66f
                : 0.86f));
            redde;
    }
}

/* lana crassa; sutura ad margines; globuli bini, sinus, fissura */
interior vacuum
_paenulae (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    hic_manens constans f32 GLOBULI[IV] = { 1.92f, 1.68f, 1.20f,
        0.98f };
    f32 x   = t->locus.x;
    f32 y   = t->locus.y;
    f32 mx  = _modulus(x);
    s32 l   = t->latitudo / II;
    s32 e   = t->x < ZEPHYRUM ? -t->x : t->x;
    f32 lux  = _granum(t->x, t->y, CXCIX) * ((i32)(t->x + t->y + 4096)
        % II ? 1.0f : 0.86f) * (_sors(t->x, t->y / II, CCXI)
        < XL ? 1.16f
            : 1.0f);
    b32 imum = t->y == t->altitudo - III && (genus == P_CUCULLIO || y
        < 0.45f);
    i32 k;

    si (genus == P_PAENULA && t->locus.z > 0.0f)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            f32 u = mx - 0.13f;
            f32 v = y - GLOBULI[k];

            si (u * u + v * v < 0.0016f)
            {
                _ponere(rgb, 62.0f, 42.0f, 36.0f, v > 0.012f ? 1.5f
                    : 1.0f);
                redde;
            }
        }
        /* sinus obliquus */
        si (y < 1.16f && y > 0.86f && _modulus(mx - 0.42f - (1.16f - y)
            * 0.55f) < 0.016f)
        {
            _colorem(rgb, p, INCOLAE_STOLAE, 0.50f);
            redde;
        }
        /* margo superpositus */
        si (_modulus(x + 0.24f) < 0.013f)
        {
            _colorem(rgb, p, INCOLAE_STOLAE, 0.55f);
            redde;
        }
    }
    si (genus == P_PAENULA && t->locus.z < 0.0f)
    {
        si (mx < 0.045f && y < 0.84f)
        {
            _colorem(rgb, p, INCOLAE_STOLAE, 0.22f);
            redde;
        }
        si (mx < 0.10f && mx > 0.075f && y < 0.88f && _sutura(t->y))
        {
            _colorem(rgb, p, INCOLAE_STOLAE, 0.60f);
            redde;
        }
    }
    si ((imum && _sutura(t->x)) || (genus == P_CUCULLIO && e == l - III
        && _sutura(t->y)))
    {
        lux *= 0.58f;
    }
    _colorem(rgb, p, INCOLAE_STOLAE, lux);
}

/* vestes scribae et viduae */
interior vacuum
_scribae_viduae (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    s32 l    = t->latitudo / II;
    s32 mx   = x < ZEPHYRUM ? -x : x;
    i32 u    = (i32)(x + 4096);
    f32 lux  = _granum(x, y, CXLIX);
    i32 n;

    commutatio (genus)
    {
        casus P_BRACAE_AMPLAE: casus P_ZONA: casus P_UMBRACULUM:
            /* lana texta: lineae clarae utrimque, inaequales */
            si (u % VII == ZEPHYRUM || (i32)(y + 4096) % VI == ZEPHYRUM)
            {
                lux *= 1.13f;
            }
            alioquin si (_sors(x, y / III, CLI) < LX || _sors(x / III,
                         y, CLVII) < L)
            {
                lux *= 0.88f;
            }
            si (   genus == P_ZONA && (y == ZEPHYRUM || y == t->altitudo
                - I))
            {
                lux *= 0.68f;
            }
            _colorem(rgb, p, genus == P_UMBRACULUM ? INCOLAE_PILLEI
                : INCOLAE_BRACARUM, lux);
            redde;
        casus P_RETINACULUM:
            _colorem(rgb, p, INCOLAE_PRAECINCTORII, lux * (mx >= l
                - I ? 0.80f : 1.05f));
            redde;
        casus P_BRACAE_BREVES:
            /* suturae coloris clari, pannus assutus margine lacero */
            si (   t->locus.z > 0.0f && t->locus.y < 0.76f && t->locus.y
                > 0.545f)
            {
                f32 a = _modulus(t->locus.x) - 0.33f;
                f32 r = 0.105f + ((f32)_sors(x, y, CLXVII) / 255.0f
                    - 0.5f) * 0.05f;

                si (_modulus(a) < r)
                {
                    _ponere(rgb, 178.0f, 142.0f, 104.0f, lux
                        * (_modulus(a) > 0.075f ? 0.84f : 1.04f));
                    redde;
                }
            }
            si (   (t->locus.y < 0.52f && y == t->altitudo - IV
                && _sutura(x)) || (x == ZEPHYRUM && _sutura(y)))
            {
                _ponere(rgb, 186.0f, 98.0f, 66.0f, 1.0f);
                redde;
            }
            _colorem(rgb, p, INCOLAE_BRACARUM, lux * _obliqua(x, y));
            redde;
        casus P_CUCUPHA:
            _colorem(rgb, p, INCOLAE_PILLEI, lux * (_sors(x / II, y,
                CLXXIII) < LX ? 0.86f : 1.0f));
            redde;
        casus P_CUCUPHAE_LIMBUS:
            _colorem(rgb, p, INCOLAE_VITTAE, lux * (u % III
                == ZEPHYRUM ? 0.72f : 1.05f));
            redde;
        casus P_DIARIUM:
            /* titulus magnus, imago, columnae */
            si (y > I && y < V && mx < l - I)
            {
                lux = _sors(x / II, III, CLXXXI) < CXC ? 0.30f : 1.0f;
            }
            alioquin si (y > VI && x < -I && mx < l - I && y < XIII)
            {
                lux = _sors(x, y, CXCI) < C ? 0.52f : 0.70f;
            }
            alioquin si (   y > VI && mx < l - I && y % II
                         && x != ZEPHYRUM)
            {
                lux = _sors(x, y, CXCIII) < XL ? 1.0f : 0.68f;
            }
            _ponere(rgb, 232.0f, 226.0f, 208.0f, lux);
            redde;
        casus P_PAENULA: casus P_CUCULLIO:
            _paenulae(p, genus, t, rgb);
            redde;
        casus P_BUCINA:
            /* linea nitens per longum, maculae veteres */
            _colorem(rgb, p, INCOLAE_AERIS, x % V == ZEPHYRUM ? 1.34f
                : _sors(x, y, CCXXVII) < XL ? 0.78f : lux);
            redde;
        casus P_INVOLUCRUM:
            {
                b32 i = (i32)(x + y + 4096) % XII < VI;
                b32 j = (i32)(x - y + 4096) % XII < VI;

                _colorem(rgb, p, i == j ? INCOLAE_SAGI_VIRGAE
                    : INCOLAE_FOCALIS, lux * (_sors(x, y, CXCVII) < LX
                        ? 0.88f : 1.0f));
            }
            redde;
        casus P_BALTEUS:
            /* fibula ferrea in fronte */
            si (mx >= II && mx <= IV && t->locus.z > 0.0f)
            {
                _ponere(rgb, 128.0f, 124.0f, 118.0f, 1.0f);
                redde;
            }
            _ponere(rgb, 40.0f, 38.0f, 40.0f, lux * (y == ZEPHYRUM
                ? 1.5f : 1.0f));
            redde;
        casus P_PERSPICILLUM:
            _colorem(rgb, p, INCOLAE_PERSPICILLORUM, x % II ? 1.2f
                : 0.9f);
            redde;
        casus P_AMICULUM:
            /* vellus: cirri parvi */
            n    = (_sors(x / II, y / II, CLXIII) + _sors(x, y, CLXVI))
                / II;
            lux  = n < XC ? 0.80f : n < CLXV ? 1.0f : 1.28f;
            si (u % V == II && (i32)(y + 4096) % IV == II)
            {
                lux *= 0.80f;
            }
            _colorem(rgb, p, INCOLAE_AMICULI, lux);
            redde;
        casus P_FIMBRIA:
            _colorem(rgb, p, INCOLAE_AMICULI, u % II ? 1.25f : 0.62f);
            redde;
        casus P_VELUM:
            si (y >= t->altitudo - II)
            {
                _ponere(rgb, 30.0f, 28.0f, 32.0f, 1.0f);
                redde;
            }
            _ponere(rgb, 50.0f, 47.0f, 52.0f, (u + (i32)(y + 4096))
                % III
                == ZEPHYRUM || (u + 4096 - (i32)y) % III == ZEPHYRUM
                    ? 0.62f : 1.35f);
            redde;
        casus P_GEMMA:
            _ponere(rgb, 206.0f, 84.0f, 40.0f, x < ZEPHYRUM && y * II
                < t->altitudo ? 1.35f : 0.95f);
            redde;
        casus P_UMBELLA:
            _ponere(rgb, 42.0f, 41.0f, 46.0f, u % V == ZEPHYRUM ? 1.7f
                : u % V == I ? 0.65f : lux);
            redde;
        ordinarius:
            _ponere(rgb, 104.0f, 62.0f, 46.0f, l > ZEPHYRUM && x
                < ZEPHYRUM ? 1.15f : 0.9f);
            redde;
    }
}

/* vestes sarcinatricis: tela una, filis obscuris decussata */
interior vacuum
_sarcinatricis (
    constans IncolaePraescriptum* p,
                             i32  genus,
         constans IncolaTexellum* t,
                              i8* rgb)
{
    s32 x    = t->x;
    s32 y    = t->y;
    s32 mx   = x < ZEPHYRUM ? -x : x;
    i32 u    = (i32)(x + 4096);
    i32 v    = (i32)(y + 4096);
    f32 lux  = _granum(x, y, CCXXXI);

    commutatio (genus)
    {
        casus P_ZONA_FUSCA:
            lux *= u % III == ZEPHYRUM ? 0.72f : v % III == ZEPHYRUM
                ? 0.84f : 1.12f;
            _colorem(rgb, p, INCOLAE_CORII, lux);
            redde;
        casus P_MENSORIA:
            /* gradus: lineae breves, quinta quaeque rubra */
            si (y >= t->altitudo - II || v % X == ZEPHYRUM)
            {
                _ponere(rgb, 178.0f, 62.0f, 56.0f, lux);
                redde;
            }
            _ponere(rgb, 232.0f, 206.0f, 184.0f, v % II && x
                >= ZEPHYRUM ? 0.62f : lux);
            redde;
        casus P_BACA:
            _ponere(rgb, 226.0f, 202.0f, 172.0f, y * II < t->altitudo
                ? 1.08f : 0.82f);
            redde;
        casus P_BULLA:
            _ponere(rgb, 62.0f, 54.0f, 52.0f, (u + v) % III
                == ZEPHYRUM ? 1.6f : 0.9f);
            redde;
        casus P_FLOS:
            _ponere(rgb, 226.0f, 142.0f, 140.0f, _sors(x, y, CCXLI)
                < LX ? 0.72f : _sors(x, y, CCXLI) > CC ? 1.12f : 0.96f);
            redde;
        casus P_FLORIS_FOLIUM:
            _ponere(rgb, 104.0f, 116.0f, 78.0f, x == ZEPHYRUM ? 1.3f
                : lux);
            redde;
        ordinarius:
            frange;
    }
    lux *= u % II == ZEPHYRUM ? (v % II == ZEPHYRUM ? 0.80f : 0.93f)
        : v % II == ZEPHYRUM ? 0.93f : 1.06f;
    si (genus == P_STOLA && t->locus.y < STOLA_AMPLA_Y)
    {
        f32 plica = _pars_plicae(t, XI);

        lux *= plica < 0.18f ? 0.72f : plica > 0.55f && plica < 0.75f
            ? 1.08f : 1.0f;
        si (t->locus.y < 0.40f && t->locus.y > 0.375f)
        {
            lux *= 0.72f;
        }
    }
    si (   (genus == P_SAGUM && (y == t->altitudo - III || mx
        == t->latitudo / II - III))
        || (genus == P_RISUS && y == I))
    {
        lux *= 0.72f;
    }
    si (genus == P_MITELLA)
    {
        /* rugae */
        lux *= _sors(x / IV, y / II, CCXXXIII) < LXX ? 0.80f : 1.0f;
    }
    _colorem(rgb, p, INCOLAE_STOLAE, lux);
}

interior vacuum
_pingere (
              constans vacuum* ctx,
                          i32  genus,
      constans IncolaTexellum* t,
                           i8* rgb)
{
    constans IncolaePraescriptum* p =
        (constans IncolaePraescriptum*)ctx;

    si (   genus >= P_MITELLA || (p->ornatus
        & INCOLAE_ORNATUS_TUNICULA && (genus == P_STOLA || genus
            == P_SAGUM || genus == P_CAMISIA || genus == P_MANICA
                || genus == P_RISUS || genus == P_COLLARE)))
    {
        _sarcinatricis(p, genus, t, rgb);
        redde;
    }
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
            _oculum(p, t, rgb);
            redde;
        casus P_AURIS:
            {
                s32 y      = t->y - t->altitudo / II;
                b32 intus  = t->x * t->x + y * y * II < XIV;

                _colorem(rgb, p, intus ? INCOLAE_PILUS_OBSCURUS
                    : INCOLAE_PILUS_CLARUS, 1.0f + (_pili(t->x, t->y,
                        p->semen) - 1.0f) * 0.6f);
            }
            redde;
        casus P_CAUDA:
            /* penicillus brevis, ad finem canus */
            {
                b32 canus = t->y * II > t->altitudo && _sors(t->x, t->y
                    / V, p->semen + LIII) < CX;

                _colorem(rgb, p, INCOLAE_PILUS_OBSCURUS, _pili(t->x,
                    t->y, p->semen) * (canus ? 2.1f : 1.0f));
            }
            redde;
        casus P_ROSTRUM_CORVI: casus P_PES: casus P_PENNA:
        casus P_LACERNA: casus P_LACERNA_INTUS: casus P_PERA:
        casus P_PERAE_LORUM:
            _corvi(p, genus, t, rgb);
            redde;
        casus P_PILUS:
            si (_corvus(p))
            {
                _plumae(p, t, rgb);
                redde;
            }
            _colorem(rgb, p, INCOLAE_PILUS_OBSCURUS, _pili(t->x, t->y,
                p->semen));
            redde;
        casus P_UNGUIS:
            _ponere(rgb, 208.0f, 192.0f, 164.0f, 1.0f);
            redde;
        casus P_SUBUCULA: casus P_SUBUCULA_CRUS: casus P_COSTAE:
            _subuculae(p, genus, t, rgb);
            redde;
        casus P_COLOBIUM:
            _colobii(p, t, rgb);
            redde;
        casus P_STOLA: casus P_SAGUM: casus P_LINTEUM: casus P_MITRA:
        casus P_MITRA_ALA: casus P_CALCEUS: casus P_VIMEN: casus P_NUX:
        casus P_CAROTA: casus P_FOLIUM:
            _feminae(p, genus, t, rgb);
            redde;
        casus P_CAMISIA: casus P_MANICA: casus P_RISUS: casus P_COLLARE:
            si (p->ornatus & INCOLAE_ORNATUS_PAENULA)
            {
                _paenulae(p, P_MANICA, t, rgb);
                redde;
            }
            si (   genus != P_CAMISIA && p->vestes
                & INCOLAE_VESTIS_LACERNA)
            {
                _lacernae(p, INCOLAE_LACERNAE, t, rgb);
                redde;
            }
            si (   p->camisia == INCOLAE_CAMISIA_NULLA || (p->camisia
                == INCOLAE_CAMISIA_FASCIATA && genus == P_CAMISIA
                    && t->locus.y < 1.20f))
            {
                _plumae(p, t, rgb);
                redde;
            }
            si (genus != P_CAMISIA && p->vestes & INCOLAE_VESTIS_SAGUM)
            {
                _sagi(p, t->x, t->y, genus == P_RISUS && t->y < II
                    ? 0.8f : 1.0f, rgb);
                redde;
            }
            si (p->vestes & INCOLAE_VESTIS_STOLA)
            {
                _feminae(p, P_STOLA, t, rgb);
                redde;
            }
            si (p->vestes & INCOLAE_VESTIS_SUBUCULA)
            {
                _subuculae(p, genus == P_CAMISIA ? P_SUBUCULA : genus
                    == P_MANICA ? P_MANICA : P_COSTAE, t, rgb);
                redde;
            }
            _camisiae(p, genus, t, rgb);
            redde;
        casus P_BRACAE_AMPLAE: casus P_ZONA: casus P_BALTEUS:
        casus P_PERSPICILLUM: casus P_UMBRACULUM: casus P_AMICULUM:
        casus P_FIMBRIA: casus P_VELUM: casus P_GEMMA: casus P_UMBELLA:
        casus P_LIGNUM: casus P_RETINACULUM: casus P_BRACAE_BREVES:
        casus P_CUCUPHA: casus P_CUCUPHAE_LIMBUS: casus P_DIARIUM:
        casus P_PAENULA: casus P_CUCULLIO: casus P_INVOLUCRUM:
        casus P_BUCINA:
            _scribae_viduae(p, genus, t, rgb);
            redde;
        casus P_TELA: casus P_PECTORALE: casus P_SACCULUS:
        casus P_LORUM: casus P_LIMBUS: casus P_CRUS_BRACAE:
        casus P_BRACAE:
            _telae(p, genus, t, rgb);
            redde;
        casus P_CORIUM: casus P_MARSUPIUM: casus P_CINGULUM:
            _corii(p, genus, t, rgb);
            redde;
        casus P_PILLEUS:
            si (p->vestes & INCOLAE_VESTIS_LACERNA)
            {
                _lacernae(p, INCOLAE_PILLEI, t, rgb);
                redde;
            }
            _pillei(p, genus, t, rgb);
            redde;
        casus P_VITTA: casus P_STRAMEN:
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
    f32 radius_z)
{
    IncolaAnulus a;

    a.centrum  = _v(x, y, z);
    a.u        = _v(rx, 0.0f, 0.0f);
    a.v        = _v(0.0f, 0.0f, radius_z);
    a.dentes   = 0.0f;
    redde a;
}

interior IncolaAnulus
_anulus_corporis (
    constans IncolaePraescriptum* p,
                             f32  y,
                             f32  ultra)
{
               i32  k = ZEPHYRUM;
               f32  m;
    constans Linea* a;
    constans Linea* b;
    constans Linea* l = _lineae_corporis(p);

    dum (k + II < ANULI_CORPORIS && y > l[k + I].y)
    {
        k++;
    }
    a = &l[k];
    b = &l[k + I];
    m = (y - a->y) / (b->y - a->y);
    m = m < 0.0f ? 0.0f : m > 1.0f ? 1.0f : m;
    redde _anulus(0.0f, y, a->z + (b->z - a->z) * m,
        (a->rx + (b->rx - a->rx) * m) * p->ambitus + ultra,
        (a->radius_z + (b->radius_z - a->radius_z) * m) * p->ambitus
            + ultra);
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
          IncolaRegio* regio,
                  i32  genus)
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
            stereometria_scalare(n, f->p->vestes
                & INCOLAE_VESTIS_LACERNA && _modulus(via[o].angulus)
                    < 36.0f ? 0.05f : ultra));
        StereometriaVector i = stereometria_subtrahere(medium[o],
            stereometria_scalare(n, 0.04f));

        c.centra[o]            = i;
        c.puncta[o][ZEPHYRUM]  = stereometria_subtrahere(i, l);
        c.puncta[o][I]         = stereometria_subtrahere(s, l);
        c.puncta[o][II]        = stereometria_addere(s, l);
        c.puncta[o][III]       = stereometria_addere(i, l);
    }
    incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, genus, &c, regio);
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

    redde _v(x * c * f->p->facies, CAPUT_Y + y * c, z * c);
}

/* gena: pilus capiti adhaerens, margine imo in cuspides molles exeunte */
interior vacuum
_iubam (
    Faber* f,
      f32  signum)
{
    hic_manens constans f32 LATA[IV] = { 0.985f, 1.035f, 1.05f, 0.80f };
            IncolaCancellus c;
                        i32 o;
                        i32 k;

    c.ordines   = IV;
    c.columnae  = XII;
    per (o = ZEPHYRUM; o < IV; o++)
    {
        c.centra[o] = _caput_locare(f, 0.0f, -0.25f, 0.0f);
        per (k = ZEPHYRUM; k < XII; k++)
        {
            f32 n = (f32)k / 11.0f;
            f32 a = (46.0f + 58.0f * n) * GRADUS;
            f32 r = LATA[o];
            f32 y = o == ZEPHYRUM ? -0.08f : o == I ? -0.20f : -0.33f
                - 0.09f * n;

            si (o >= II)
            {
                y += k % II ? -0.045f : 0.025f;
            }
            si (o == III)
            {
                y += 0.04f;
            }
            si (k == ZEPHYRUM || k == XI)
            {
                r = o == III ? r : 0.96f;
            }
            c.puncta[o][k] = _caput_locare(f, signum * 0.55f * r
                * (f32)sin((f64)a), y, 0.45f * r * (f32)cos((f64)a));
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
        { 0.14f, 0.42f, 0.38f, -0.01f },
        { 0.34f, 0.34f, 0.295f, -0.055f },
        { 0.50f, 0.245f, 0.21f, -0.095f },
        { 0.66f, 0.165f, 0.14f, -0.135f },
        { 0.77f, 0.115f, 0.10f, -0.155f },
        { 0.82f, 0.07f, 0.065f, -0.155f },
        { 0.83f, 0.0f, 0.0f, -0.155f }
    };
           IncolaAnulus a[VII];
                    f32 c     = f->p->caput;
                    f32 apex  = 0.30f + 0.51f * f->p->rostrum;
                    i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 z = ROSTRUM[k][ZEPHYRUM];

        z             = z > 0.30f ? 0.30f + (z - 0.30f) * f->p->rostrum
            : z;
        a[k].centrum = _caput_locare(f, 0.0f, ROSTRUM[k][III], z);
        a[k].u = _v(ROSTRUM[k][I] * c * f->p->facies, 0.0f,
            0.0f);
        a[k].v       = _v(0.0f, ROSTRUM[k][II] * c, 0.0f);
        a[k].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_ROSTRUM, a, VII, X,
        -180.0f, 180.0f, NIHIL);
    incola_fabrica_globum(f->f, INCOLAE_CAPUT, P_NASUS, _caput_locare(f,
        0.0f, -0.105f, apex), _v(0.095f * c, 0.0f, 0.0f), _v(0.0f,
            0.07f * c, 0.0f), _v(0.0f, 0.0f, 0.07f * c), VIII, NIHIL);
}

interior StereometriaVector
_oculum_locare (
    constans Faber* f,
               f32  signum)
{
    si (f->p->vestes & INCOLAE_VESTIS_PERSPICILLA)
    {
        /* paulo post vitrum */
        redde _corvus(f->p) ? _caput_locare(f, signum * 0.300f, 0.10f,
            0.405f) : _caput_locare(f, signum * 0.270f, 0.10f, 0.500f);
    }
    redde _corvus(f->p) ? _caput_locare(f, signum * 0.285f, 0.10f,
        0.340f) : _caput_locare(f, signum * 0.275f, 0.085f, 0.415f);
}

/* PERSPICILLA: circuli duo, pons super rostrum, virgae ad tempora.
 * Oculi aucti in planis vitrorum iacent */
interior vacuum
_perspicilla (
    Faber* f)
{
            IncolaRegio regio;
                    b32 corvus  = _corvus(f->p);
                    f32 c       = f->p->caput;
                    f32 r       = (corvus ? 0.175f : 0.160f) * c;
                    f32 g       = (corvus ? 37.0f : 22.0f) * GRADUS;
           IncolaAnulus a[XIII];
                    i32 k;
                    i32 j;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < II; k++)
    {
                       f32 s = k ? -1.0f : 1.0f;
        StereometriaVector n = _v(s * (f32)sin((f64)g), 0.0f,
            (f32)cos((f64)g));
        StereometriaVector l = _v(n.z, 0.0f, -n.x);
        StereometriaVector m = stereometria_addere(_oculum_locare(f, s),
            stereometria_scalare(n, 0.03f * c));
        StereometriaVector e = stereometria_addere(m,
            stereometria_scalare(l, s * r));

        per (j = ZEPHYRUM; j < XIII; j++)
        {
                           f32 h = (f32)j * 30.0f * GRADUS;
            StereometriaVector d = stereometria_addere(
                stereometria_scalare(l, (f32)cos((f64)h)),
                _v(0.0f, (f32)sin((f64)h), 0.0f));

            a[j].centrum  = stereometria_addere(m,
                stereometria_scalare(d, r));
            a[j].u       = stereometria_scalare(d, 0.034f * c);
            a[j].v       = stereometria_scalare(n, 0.036f * c);
            a[j].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_PERSPICILLUM, a,
            XIII, IV, -180.0f, 180.0f, &regio);
        /* virga ad tempus */
        incola_fabrica_capsam(f->f, INCOLAE_CAPUT, P_PERSPICILLUM,
            P_PERSPICILLUM, _v((e.x + s * (corvus ? 0.50f : 0.60f) * c
                * f->p->facies) * 0.5f, e.y + 0.03f * c, (e.z - 0.18f
                    * c) * 0.5f), _v(0.016f, 0.0f, 0.0f), _v(0.0f,
                        0.020f, 0.0f), stereometria_scalare(
                            stereometria_subtrahere(e, _v(s * (corvus
                                ? 0.50f : 0.60f) * c * f->p->facies,
                                    e.y - 0.04f * c, -0.18f * c)),
                            0.5f));
    }
    /* pons arcuatus */
    per (j = ZEPHYRUM; j < V; j++)
    {
        StereometriaVector o = _oculum_locare(f, 1.0f);
                       f32 q = (f32)j * 0.5f - 1.0f;
                       f32 x = o.x
                           - r * (f32)cos((f64)g) + 0.02f;
                       f32 z = o.z
                           + r * (f32)sin((f64)g) + 0.02f;

        a[j].centrum  = _v(q * x, o.y + 0.02f + 0.085f * c * (1.0f
            - q * q), z + 0.03f * (1.0f - q * q));
        a[j].u       = _v(0.0f, 0.022f * c, 0.0f);
        a[j].v       = _v(0.0f, 0.0f, 0.026f * c);
        a[j].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_PERSPICILLUM, a, V, IV,
        -180.0f, 180.0f, NIHIL);
}

/* oculi per vitra visi: disci convexi */
interior vacuum
_oculos_auctos (
    Faber* f)
{
    IncolaRegio oculus;
            f32 g = (_corvus(f->p) ? 37.0f : 22.0f) * GRADUS;
            f32 r = 0.145f * f->p->caput;
            i32 k;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;
        f32 n = s * (f32)sin((f64)g);
        f32 z = (f32)cos((f64)g);

        incola_fabrica_globum(f->f, (s32)(INCOLAE_OCULUS_SINISTER + k),
            P_OCULUS, _oculum_locare(f, s), _v(r * z, 0.0f, -r * n),
            _v(0.0f, r, 0.0f), _v(0.04f * n, 0.0f, 0.04f * z), XII,
            &oculus);
    }
}

interior vacuum
_caput_corvi (
    Faber* f)
{
    hic_manens constans f32 SUPERIUS[VI][IV] = {
        /* z, rx, ry, y */
        { 0.30f, 0.200f, 0.180f, 0.020f },
        { 0.48f, 0.172f, 0.155f, 0.020f },
        { 0.68f, 0.110f, 0.110f, 0.000f },
        { 0.86f, 0.065f, 0.075f, -0.050f },
        { 0.98f, 0.030f, 0.040f, -0.115f },
        { 1.03f, 0.0f, 0.0f, -0.165f }
    };
    hic_manens constans f32 INFERIUS[IV][IV] = {
        { 0.30f, 0.150f, 0.075f, -0.115f },
        { 0.52f, 0.115f, 0.060f, -0.120f },
        { 0.74f, 0.060f, 0.040f, -0.125f },
        { 0.88f, 0.0f, 0.0f, -0.130f }
    };
    IncolaAnulus a[ANULI_CALVAE];
     IncolaRegio oculus;
             f32 c = f->p->caput;
             i32 k;

    per (k = ZEPHYRUM; k < ANULI_CALVAE; k++)
    {
        f32 y = CAPUT_Y + CALVA_CORVI[k].y * c;

        a[k] = _anulus(0.0f, y < 2.14f ? 2.14f : y, CALVA_CORVI[k].z
            * c, CALVA_CORVI[k].rx * c, CALVA_CORVI[k].radius_z * c);
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_PILUS, a, ANULI_CALVAE,
        XVI, -180.0f, 180.0f, NIHIL);
    /* plumae hirtae: ordines duo cuspidum */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 y = CAPUT_Y - (k ? 0.24f : 0.06f) * c;
        f32 r = k ? 0.435f : 0.465f;

        a[ZEPHYRUM]   = _anulus(0.0f, y + 0.08f * c, -0.01f, r * c, r
            * 0.97f * c);
        a[I]          = _anulus(0.0f, y - 0.04f * c, -0.01f, (r
            + 0.035f) * c, (r + 0.02f) * c);
        a[II]         = _anulus(0.0f, y - 0.15f * c, -0.01f, (r
            + 0.055f) * c, (r + 0.04f) * c);
        a[III]        = _anulus(0.0f, y - 0.10f * c, -0.01f, (r
            - 0.04f) * c, (r - 0.05f) * c);
        a[II].dentes  = -0.20f;
        /* frons rostro vacat */
        incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_PILUS, a, IV, XXVI,
            k ? 0.0f : 42.0f, k ? 360.0f : 318.0f, NIHIL);
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 z = SUPERIUS[k][ZEPHYRUM];

        z = z > 0.4f ? 0.4f + (z - 0.4f) * f->p->rostrum : z;
        a[k].centrum = _caput_locare(f, 0.0f, SUPERIUS[k][III], z);
        a[k].u = _v(SUPERIUS[k][I] * c, 0.0f, 0.0f);
        a[k].v = _v(0.0f, SUPERIUS[k][II] * c, 0.0f);
        a[k].dentes = 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_ROSTRUM_CORVI, a, VI,
        VIII, -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 z = INFERIUS[k][ZEPHYRUM];

        z = z > 0.4f ? 0.4f + (z - 0.4f) * f->p->rostrum : z;
        a[k].centrum = _caput_locare(f, 0.0f, INFERIUS[k][III], z);
        a[k].u = _v(INFERIUS[k][I] * c, 0.0f, 0.0f);
        a[k].v = _v(0.0f, INFERIUS[k][II] * c, 0.0f);
        a[k].dentes = 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_MANDIBULA, P_ROSTRUM_CORVI, a,
        IV, VIII, -180.0f, 180.0f, NIHIL);
    /* saetae ad radicem rostri */
    a[ZEPHYRUM].centrum  = _caput_locare(f, 0.0f, 0.02f, 0.36f);
    a[ZEPHYRUM].u        = _v(0.215f * c, 0.0f, 0.0f);
    a[ZEPHYRUM].v        = _v(0.0f, 0.19f * c, 0.0f);
    a[ZEPHYRUM].dentes   = 0.0f;
    a[I].centrum         = _caput_locare(f, 0.0f, 0.02f, 0.49f);
    a[I].u               = _v(0.185f * c, 0.0f, 0.0f);
    a[I].v               = _v(0.0f, 0.165f * c, 0.0f);
    a[I].dentes          = 0.12f;
    a[II]                = a[I];
    a[II].centrum.z      -= 0.09f * c;
    a[II].u.x            = 0.12f * c;
    a[II].v.y            = 0.10f * c;
    a[II].dentes         = 0.0f;
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_PILUS, a, III, XIV,
        -180.0f, 180.0f, NIHIL);
    si (f->p->vestes & INCOLAE_VESTIS_PERSPICILLA)
    {
        _oculos_auctos(f);
        redde;
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        incola_fabrica_globum(f->f, (s32)(INCOLAE_OCULUS_SINISTER + k),
            P_OCULUS, _oculum_locare(f, s), _v(0.052f * c, 0.0f, -s
                * 0.050f * c), _v(0.0f, 0.072f * c, 0.0f), _v(s * 0.036f
                    * c, 0.0f, 0.040f * c), VIII, &oculus);
    }
}

/* tibia tenuis, digiti tres ante, unus post */
interior vacuum
_crus_corvi (
          Faber* f,
            i32  latus,
    IncolaRegio* regiones)
{
    hic_manens constans f32 DIGITI[IV][II] = {
        { 0.0f, 0.30f }, { 34.0f, 0.26f }, { -34.0f, 0.26f },
        { 180.0f, 0.20f }
    };
    IncolaAnulus a[IV];
             f32 x =
                 (latus ? -COXA_CORVI_X : COXA_CORVI_X) * f->p->ambitus;
             s32 articulus = (s32)(INCOLAE_CRUS_SINISTRUM + latus);
             i32 k;

    si (!(f->p->vestes & (INCOLAE_VESTIS_BRACAE_BREVES
        | INCOLAE_VESTIS_BRACAE_AMPLAE)))
    {
        a[ZEPHYRUM]   = _anulus(x, 0.72f, 0.0f, 0.13f, 0.14f);
        a[I]          = _anulus(x, 0.52f, 0.0f, 0.13f, 0.14f);
        a[II]         = _anulus(x, 0.38f, 0.0f, 0.10f, 0.11f);
        a[III]        = _anulus(x, 0.42f, 0.0f, 0.0f, 0.0f);
        a[II].dentes  = -0.35f;
        incola_fabrica_anulos(f->f, articulus, P_PILUS, a, IV, X,
            -180.0f, 180.0f, &regiones[ZEPHYRUM]);
    }
    a[ZEPHYRUM]  = _anulus(x, 0.62f, 0.0f, 0.048f, 0.050f);
    a[I]         = _anulus(x, 0.12f, 0.0f, 0.042f, 0.046f);
    a[II]        = _anulus(x, 0.03f, 0.0f, 0.060f, 0.065f);
    a[III]       = _anulus(x, 0.0f, 0.0f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, articulus, P_PES, a, IV, VI, -180.0f,
        180.0f, &regiones[I]);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 g = DIGITI[k][ZEPHYRUM] * GRADUS;
        f32 l = DIGITI[k][I];
        i32 j;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            hic_manens constans f32 PASSUS[IV] = { 0.0f, 0.55f, 0.80f,
                1.0f };
            hic_manens constans f32 CRASSUM[IV] = { 0.042f, 0.040f,
                0.030f, 0.0f };
            f32 d = l * PASSUS[j];

            a[j].centrum  = _v(x + d * (f32)sin((f64)g), j == III
                ? 0.005f : 0.040f, d * (f32)cos((f64)g));
            a[j].u        = _v(CRASSUM[j] * (f32)cos((f64)g), 0.0f,
                -CRASSUM[j] * (f32)sin((f64)g));
            a[j].v       = _v(0.0f, CRASSUM[j], 0.0f);
            a[j].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f->f, (s32)(INCOLAE_PES_SINISTER
            + latus), P_PES, a, IV, VI, -180.0f, 180.0f, &regiones[II]);
    }
}

/* pennae quinque, ventilabrum */
interior vacuum
_caudam_corvi (
    Faber* f)
{
    IncolaRegio regio;
            i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < V; k++)
    {
        IncolaAnulus a[IV];
                 f32 m = (f32)k - 2.0f;
                 f32 b = m < 0.0f ? -m : m;
                 f32 q = f->p->cauda;
                 i32 j;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            hic_manens constans f32 LATA[IV] = { 0.06f, 0.125f, 0.120f,
                0.0f };
            f32 d = (f32)j / 3.0f;

            /* longior altius exit: apex terram non tangit */
            a[j].centrum  = _v(m * (0.03f + 0.10f * d) * (0.5f + 0.5f
                * q), 0.66f + (q - 1.0f) * 0.75f - (0.56f + (q - 1.0f)
                    * 0.75f - b * 0.05f) * d - b * 0.012f, -0.28f
                        - (0.68f - b * 0.06f) * q * d);
            a[j].u        = _v(LATA[j] * (0.5f + 0.5f * q), 0.0f,
                0.0f);
            a[j].v        = _v(0.0f, 0.018f * LATA[j] / 0.085f, -0.014f
                * LATA[j] / 0.085f);
            a[j].dentes   = 0.0f;
        }
        incola_fabrica_anulos(f->f, INCOLAE_CAUDA, P_PENNA, a, IV, VI,
            -180.0f, 180.0f, &regio);
    }
}

interior vacuum
_caput (
    Faber* f)
{
    IncolaAnulus a[ANULI_CALVAE];
     IncolaRegio oculus;
     IncolaRegio auris;
             f32 c = f->p->caput;
             b32 nudum = !(f->p->vestes & (INCOLAE_VESTIS_PILLEUS
                 | INCOLAE_VESTIS_STRAMINEUS
                 | INCOLAE_VESTIS_PILEOLUS));
             b32 mitra = (f->p->vestes & INCOLAE_VESTIS_MITRA)
                 != ZEPHYRUM;
             f32 e = c * f->p->aures;
             i32 k;

    per (k = ZEPHYRUM; k < ANULI_CALVAE; k++)
    {
        f32 y = CAPUT_Y + CALVA[k].y * c;

        /* collum in collari desinit, quantumcumque caput */
        a[k] = _anulus(0.0f, y < 2.14f ? 2.14f : y, CALVA[k].z * c,
            CALVA[k].rx * c * (y < 2.36f ? 1.0f : f->p->facies),
            CALVA[k].radius_z * c);
    }
    incola_fabrica_anulos(f->f, INCOLAE_CAPUT, P_CALVA, a, ANULI_CALVAE,
        XVI, -180.0f, 180.0f, NIHIL);
    _rostrum(f);
    si (f->p->vestes & INCOLAE_VESTIS_PERSPICILLA)
    {
        _oculos_auctos(f);
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    memset(&auris, ZEPHYRUM, magnitudo(auris));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        _iubam(f, s);
        /* oculus paulum extrorsum spectat */
        si (!(f->p->vestes & INCOLAE_VESTIS_PERSPICILLA))
        {
            incola_fabrica_globum(f->f, (s32)(INCOLAE_OCULUS_SINISTER
                + k), P_OCULUS, _caput_locare(f, s * 0.275f, 0.085f,
                    0.415f), _v(0.066f * c, 0.0f, -s * 0.030f * c),
                _v(0.0f, 0.072f * c, 0.0f), _v(s * 0.024f * c, 0.0f,
                    0.052f * c), VIII, &oculus);
        }
        incola_fabrica_globum(f->f, (s32)(INCOLAE_AURIS_SINISTRA + k),
            P_AURIS, _caput_locare(f, s * (mitra ? 0.60f : nudum ? 0.41f
                : 0.52f), mitra ? 0.60f : nudum ? 0.39f : 0.33f,
                    -0.04f),
            _v(0.135f * e, -s * 0.05f * e, -s * 0.05f * e),
            _v(s * 0.05f * e, 0.135f * e, 0.0f),
            _v(s * 0.02f * e, 0.0f, 0.075f * e), X, &auris);
    }
}

interior vacuum
_truncum (
    Faber* f)
{
    IncolaAnulus a[ANULI_CORPORIS];
             i32 k;

    /* pilus infra camisiam; sub bracis latet */
    si (!(f->p->vestes & (INCOLAE_VESTIS_BRACAE
        | INCOLAE_VESTIS_BRACAE_AMPLAE | INCOLAE_VESTIS_BRACAE_BREVES
        | INCOLAE_VESTIS_FEMORALIA | INCOLAE_VESTIS_SUBUCULA
        | INCOLAE_VESTIS_STOLA)))
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            a[k] = _anulus_corporis(f->p, _lineae_corporis(f->p)[II
                - k].y,
                0.0f);
        }
        a[III]    = _anulus(0.0f, 0.42f, 0.0f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_PILUS, a, IV, XVI,
            -180.0f, 180.0f, NIHIL);
    }
    per (k = ZEPHYRUM; k + II < ANULI_CORPORIS; k++)
    {
        a[k] = _anulus_corporis(f->p, _lineae_corporis(f->p)[
            ANULI_CORPORIS - I - k].y,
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
        { 0.88f, -0.42f, 0.09f, 0.7f }, { 0.78f, -0.58f, 0.165f, 0.7f },
        { 0.65f, -0.71f, 0.20f, 0.7f }, { 0.51f, -0.81f, 0.18f, 0.7f },
        { 0.40f, -0.88f, 0.11f, 0.7f }, { 0.33f, -0.92f, 0.0f, 0.7f }
    };
    IncolaAnulus a[VI];
             i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 r = CAUDA[k][II];
        f32 i = CAUDA[k][III];

        a[k].centrum  = _v(0.0f, CAUDA[k][ZEPHYRUM], CAUDA[k][I]
            - (f->p->ambitus - 1.0f) * 0.5f);
        a[k].u       = _v(r, 0.0f, 0.0f);
        a[k].v       = _v(0.0f, r * i, -r * (1.0f - i * 0.4f));
        a[k].dentes  = k > I ? -0.14f : 0.0f;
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
        a[ZEPHYRUM].dentes  = 0.0f;
        a[I]                = a[ZEPHYRUM];
        a[I].centrum         = stereometria_addere(a[I].centrum,
            deorsum ? _v(0.0f, -0.10f, 0.02f) : _v(0.0f, -0.035f,
                0.09f));
        a[I].u = _v(0.0f, 0.0f, 0.0f);
        a[I].v = a[I].u;
        incola_fabrica_anulos(f->f, articulus, P_UNGUIS, a, II, IV,
            -180.0f, 180.0f, NIHIL);
    }
}

/* corvi: digiti quattuor pennati, laxe pendentes, et pollex */
interior vacuum
_digitos (
    Faber* f,
      s32  articulus,
      f32  x,
      f32  s)
{
    IncolaRegio regio;
            i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < V; k++)
    {
        IncolaAnulus a[III];
                 b32 pollex = k == IV;
                 f32 z = pollex ? 0.20f : -0.04f + 0.075f * (f32)k;
                 f32 y = pollex ? 0.86f : 0.78f;
                 f32 l = pollex ? 0.15f : k == ZEPHYRUM || k == III
                     ? 0.14f : 0.17f;

        a[ZEPHYRUM]  = _anulus(x + (pollex ? -s * 0.05f : 0.0f), y, z,
            0.045f, 0.040f);
        a[I]         = _anulus(a[ZEPHYRUM].centrum.x, y - l * 0.6f, z
            + 0.02f, 0.042f, 0.038f);
        a[II]        = _anulus(a[ZEPHYRUM].centrum.x - s * 0.02f, y - l,
            z + 0.03f, 0.018f, 0.016f);
        incola_fabrica_anulos(f->f, articulus, P_PES, a, III, V,
            -180.0f, 180.0f, &regio);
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
             f32 x = s * _umerus_x(f->p);
             s32 superior = (s32)(latus ? INCOLAE_BRACCHIUM_DEXTRUM
                 : INCOLAE_BRACCHIUM_SINISTRUM);
             s32 inferior = superior + I;
             f32 d = f->p->vestes & (INCOLAE_VESTIS_LACERNA
                 | INCOLAE_VESTIS_AMICULUM
                 | INCOLAE_VESTIS_LAXA) || f->p->ornatus
                 & (INCOLAE_ORNATUS_PAENULA
                     | INCOLAE_ORNATUS_TUNICULA) || f->p->camisia
                 == INCOLAE_CAMISIA_STRIATA ? 0.20f : 0.0f;
             b32 nudum = f->p->camisia == INCOLAE_CAMISIA_NULLA;
             b32 laxa  = f->p->vestes & INCOLAE_VESTIS_LAXA
                 || f->p->ornatus & INCOLAE_ORNATUS_TUNICULA;
             /* manica ampla in risum angustum colligitur */
             b32 collecta = laxa || f->p->camisia
                 == INCOLAE_CAMISIA_STRIATA;
             f32 e = laxa ? 0.045f : 0.0f;

    /* manica superior */
    a[ZEPHYRUM]  = _anulus(x, 2.15f, 0.0f, 0.0f, 0.0f);
    a[I]         = _anulus(x, 2.11f, 0.0f, 0.13f, 0.15f);
    a[II]        = _anulus(x, 1.98f, 0.0f, 0.20f, 0.22f);
    a[III]       = _anulus(x, 1.75f, 0.0f, 0.225f + e, 0.24f + e);
    a[IV]        = _anulus(x, 1.47f, 0.0f, 0.235f + e, 0.25f + e);
    a[V]         = _anulus(x, 1.42f, 0.0f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, superior, P_MANICA, a, VI, X, -180.0f,
        180.0f, &regiones[ZEPHYRUM]);
    /* manica inferior et risus revolutus */
    a[ZEPHYRUM]  = _anulus(x, 1.56f, 0.0f, 0.18f, 0.19f);
    a[I]         = _anulus(x, 1.47f, 0.01f, 0.24f + e, 0.255f + e);
    a[II]        = _anulus(x, nudum ? 1.10f : 1.26f - d, 0.02f,
        nudum ? 0.175f : 0.25f, nudum ? 0.195f : 0.265f);
    si (collecta)
    {
        a[II]   = _anulus(x, 1.20f, 0.02f, 0.255f + e, 0.27f + e);
        a[III]  = _anulus(x, 1.10f, 0.02f, 0.19f, 0.205f);
    }
    incola_fabrica_anulos(f->f, inferior, P_MANICA, a, collecta ? IV
        : III, X, -180.0f, 180.0f, &regiones[I]);
    e            = collecta ? 0.065f : 0.0f;
    a[ZEPHYRUM]  = _anulus(x, 1.34f - d, 0.02f, 0.245f - e, 0.26f - e);
    a[I]         = _anulus(x, 1.33f - d, 0.02f, 0.29f - e, 0.305f - e);
    a[II]        = _anulus(x, 1.17f - d, 0.02f, 0.285f - e, 0.30f
        - e);
    a[III]       = _anulus(x, 1.16f - d, 0.02f, 0.15f, 0.16f);
    si (!nudum)
    {
        incola_fabrica_anulos(f->f, inferior, P_RISUS, a, IV, X,
            -180.0f, 180.0f, &regiones[II]);
    }
    si (f->p->ornatus & INCOLAE_ORNATUS_SINUS)
    {
        /* manus in sinibus: non finguntur, ne per paenulam emineant.
         * Quae bucinam sublatura est carpum in manica habet */
        si (latus && f->p->ornatus & INCOLAE_ORNATUS_BUCINA)
        {
            a[ZEPHYRUM]  = _anulus(x, 1.20f, 0.02f, 0.0f, 0.0f);
            a[I]         = _anulus(x, 1.04f, 0.02f, 0.17f, 0.18f);
            a[II]        = _anulus(x, 0.96f, 0.03f, 0.13f, 0.14f);
            a[III]       = _anulus(x, 0.80f, 0.06f, 0.075f, 0.08f);
            incola_fabrica_anulos(f->f, inferior, P_PILUS, a, IV, VIII,
                -180.0f, 180.0f, &regiones[III]);
        }
        redde;
    }
    /* antebracchium pilosum et manus */
    a[ZEPHYRUM]  = _anulus(x, 1.22f, 0.02f, 0.16f, 0.18f);
    a[I]         = _anulus(x, 1.04f, 0.03f, 0.165f, 0.185f);
    a[II]        = _anulus(x, 0.88f, 0.05f, 0.15f, 0.19f);
    a[III]       = _anulus(x, 0.76f, 0.07f, 0.12f, 0.16f);
    a[IV]        = _anulus(x, 0.70f, 0.08f, 0.0f, 0.0f);
    a[I].dentes  = 0.10f;
    incola_fabrica_anulos(f->f, inferior, P_PILUS, a, V, VIII, -180.0f,
        180.0f, &regiones[III]);
    si (f->p->vestes & INCOLAE_VESTIS_FASCIOLAE)
    {
        a[ZEPHYRUM]  = _anulus(x, 1.70f, 0.0f, 0.20f, 0.21f);
        a[I]         = _anulus(x, 1.69f, 0.0f, 0.250f, 0.265f);
        a[II]        = _anulus(x, 1.60f, 0.0f, 0.255f, 0.27f);
        a[III]       = _anulus(x, 1.59f, 0.0f, 0.20f, 0.21f);
        incola_fabrica_anulos(f->f, superior, P_RETINACULUM, a, IV, X,
            -180.0f, 180.0f, NIHIL);
    }
    si (_corvus(f->p))
    {
        si (!(f->p->vestes & INCOLAE_VESTIS_LACERNA))
        {
            _digitos(f, inferior, x, s);
        }
        redde;
    }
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
             s32 pes = (s32)(INCOLAE_PES_SINISTER + latus);

    si (_corvus(f->p) && !(f->p->vestes & INCOLAE_VESTIS_CALCEI))
    {
        _crus_corvi(f, latus, regiones);
        redde;
    }
    si (_corvus(f->p))
    {
        /* calcei angusti, talo alto */
        x            = (latus ? -COXA_CORVI_X : COXA_CORVI_X)
            * f->p->ambitus;
        a[ZEPHYRUM]  = _anulus(x, 0.62f, 0.0f, 0.10f, 0.10f);
        a[I]         = _anulus(x, 0.38f, 0.0f, 0.10f, 0.10f);
        incola_fabrica_anulos(f->f, articulus, P_PILUS, a, II, VIII,
            -180.0f, 180.0f, &regiones[II]);
        a[ZEPHYRUM]  = _anulus(x, 0.44f, 0.0f, 0.10f, 0.10f);
        a[I]         = _anulus(x, 0.46f, 0.0f, 0.145f, 0.15f);
        a[II]        = _anulus(x, 0.26f, 0.0f, 0.125f, 0.14f);
        a[III]       = _anulus(x, 0.17f, 0.06f, 0.135f, 0.21f);
        a[IV]        = _anulus(x, 0.08f, 0.11f, 0.15f, 0.27f);
        incola_fabrica_anulos(f->f, pes, P_CALCEUS, a, V, X, -180.0f,
            180.0f, &regiones[ZEPHYRUM]);
        a[ZEPHYRUM]  = _anulus(x, 0.09f, 0.11f, 0.13f, 0.25f);
        a[I]         = _anulus(x, 0.08f, 0.11f, 0.165f, 0.29f);
        a[II]        = _anulus(x, 0.0f, 0.15f, 0.155f, 0.24f);
        a[III]       = _anulus(x, 0.0f, 0.15f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, pes, P_SOLEA, a, IV, X, -180.0f,
            180.0f, &regiones[I]);
        incola_fabrica_capsam(f->f, pes, P_SOLEA, P_SOLEA, _v(x, 0.05f,
            -0.10f), _v(0.115f, 0.0f, 0.0f), _v(0.0f, 0.05f, 0.0f),
            _v(0.0f, 0.0f, 0.075f));
        redde;
    }
    si (f->p->vestes & INCOLAE_VESTIS_CALCEI)
    {
        a[ZEPHYRUM]  = _anulus(x, 0.62f, 0.0f, 0.16f, 0.16f);
        a[I]         = _anulus(x, 0.38f, 0.0f, 0.18f, 0.18f);
        incola_fabrica_anulos(f->f, articulus, P_PILUS, a, II, X,
            -180.0f, 180.0f, &regiones[II]);
        a[ZEPHYRUM]  = _anulus(x, 0.36f, 0.0f, 0.17f, 0.17f);
        a[I]         = _anulus(x, 0.41f, 0.0f, 0.23f, 0.23f);
        a[II]        = _anulus(x, 0.27f, 0.01f, 0.22f, 0.24f);
        a[III]       = _anulus(x, 0.20f, 0.08f, 0.22f, 0.31f);
        a[IV]        = _anulus(x, 0.10f, 0.12f, 0.24f, 0.37f);
        incola_fabrica_anulos(f->f, pes, P_CALCEUS, a, V, XII,
            -180.0f, 180.0f, &regiones[ZEPHYRUM]);
        a[ZEPHYRUM]  = _anulus(x, 0.11f, 0.12f, 0.22f, 0.35f);
        a[I]         = _anulus(x, 0.105f, 0.12f, 0.265f, 0.40f);
        a[II]        = _anulus(x, 0.0f, 0.12f, 0.265f, 0.40f);
        a[III]       = _anulus(x, 0.0f, 0.12f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, pes, P_SOLEA, a, IV, XII,
            -180.0f, 180.0f, &regiones[I]);
        redde;
    }
    si (!(f->p->vestes & INCOLAE_VESTIS_OCREAE))
    {
        a[ZEPHYRUM]   = _anulus(x, 0.66f, 0.0f, 0.20f, 0.20f);
        a[I]          = _anulus(x, 0.44f, 0.0f, 0.25f, 0.25f);
        a[II]         = _anulus(x, 0.24f, 0.01f, 0.235f, 0.24f);
        a[II].dentes  = 0.12f;
        a[III]        = _anulus(x, 0.14f, 0.02f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, articulus, P_PILUS, a, IV, X,
            -180.0f, 180.0f, &regiones[ZEPHYRUM]);
        a[ZEPHYRUM]  = _anulus(x, 0.30f, 0.0f, 0.18f, 0.18f);
        a[I]         = _anulus(x, 0.17f, 0.08f, 0.22f, 0.29f);
        a[II]        = _anulus(x, 0.07f, 0.12f, 0.25f, 0.34f);
        a[III]       = _anulus(x, 0.0f, 0.12f, 0.24f, 0.33f);
        a[IV]        = _anulus(x, 0.0f, 0.12f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, pes, P_PILUS, a, V, X, -180.0f,
            180.0f, &regiones[III]);
        _ungues(f, pes, x, 0.05f, 0.42f, 0.105f, IV, FALSUM);
        redde;
    }
    /* crus intra ocream: in gradu videtur */
    a[ZEPHYRUM]  = _anulus(x, 0.62f, 0.0f, 0.18f, 0.18f);
    a[I]         = _anulus(x, 0.32f, 0.0f, 0.18f, 0.18f);
    incola_fabrica_anulos(f->f, articulus, P_PILUS, a, II, VIII,
        -180.0f, 180.0f, &regiones[II]);
    /* ocrea gummea: tibia, pes, solea, lingula */
    a[ZEPHYRUM]  = _anulus(x, 0.30f, 0.0f, 0.20f, 0.20f);
    a[I]         = _anulus(x, 0.42f, 0.0f, 0.24f, 0.24f);
    a[II]        = _anulus(x, 0.42f, 0.0f, 0.27f, 0.27f);
    a[III]       = _anulus(x, 0.22f, 0.01f, 0.24f, 0.25f);
    a[IV]        = _anulus(x, 0.17f, 0.08f, 0.24f, 0.32f);
    a[V]         = _anulus(x, 0.06f, 0.12f, 0.26f, 0.38f);
    incola_fabrica_anulos(f->f, pes, P_GUMMI, a, VI, XII, -180.0f,
        180.0f, &regiones[ZEPHYRUM]);
    a[ZEPHYRUM]  = _anulus(x, 0.07f, 0.12f, 0.27f, 0.395f);
    a[I]         = _anulus(x, 0.0f, 0.12f, 0.27f, 0.395f);
    a[II]        = _anulus(x, 0.0f, 0.12f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, pes, P_SOLEA, a, III, XII,
        -180.0f, 180.0f, &regiones[I]);
    incola_fabrica_capsam(f->f, pes, P_CORIUM, P_CORIUM, _v(x,
        0.29f, 0.258f), _v(0.10f, 0.0f, 0.0f), _v(0.0f, 0.032f, 0.0f),
        _v(0.0f, 0.0f, 0.025f));
}


/* ==================================================
 * Vestes
 * ================================================== */

/* pannus inter angulos; intus: superficies interior */
interior vacuum
_pannum (
              Faber* f,
                s32  articulus,
                i32  genus,
    constans IncolaAnulus* a,
                i32  numerus,
                f32  angulus_a,
                f32  angulus_b,
                b32  intus,
        IncolaRegio* regio)
{
    IncolaCancellus c;
                f32 m = (angulus_a + angulus_b) * 0.5f * GRADUS;
                i32 o;
                i32 k;

    c.ordines   = numerus;
    c.columnae  = XIII;
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        f32 r = intus ? 0.975f : 1.0f;

        c.centra[o] = intus ? _v(CENTRUM_ULTRA * (f32)sin((f64)m),
            a[o].centrum.y, CENTRUM_ULTRA * (f32)cos((f64)m))
            : a[o].centrum;
        per (k = ZEPHYRUM; k < XIII; k++)
        {
            f32 g = (angulus_a + (angulus_b - angulus_a) * (f32)k
                / 12.0f) * GRADUS;

            c.puncta[o][k] = _v(a[o].u.x * r * (f32)sin((f64)g),
                a[o].centrum.y, a[o].centrum.z + a[o].v.z * r
                    * (f32)cos((f64)g));
        }
    }
    incola_fabrica_cancellum(f->f, articulus, genus, &c, regio);
}

/* pannus utrimque visibilis; interior eadem pictura */
interior vacuum
_pannum_utrimque (
                    Faber* f,
                      s32  articulus,
                      i32  genus,
    constans IncolaAnulus* a,
                      i32  numerus,
                      f32  angulus_a,
                      f32  angulus_b)
{
    IncolaRegio regio;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    _pannum(f, articulus, genus, a, numerus, angulus_a,
        angulus_b, FALSUM, &regio);
    _pannum(f, articulus, genus, a, numerus, angulus_a,
        angulus_b, VERUM, &regio);
}

/* idem circa centra anulorum (non corporis) */
interior vacuum
_pannum_circa (
              Faber* f,
                s32  articulus,
                i32  genus,
    constans IncolaAnulus* a,
                i32  numerus,
                f32  angulus_a,
                f32  angulus_b)
{
    IncolaCancellus c;
        IncolaRegio regio;
                f32 m = (angulus_a + angulus_b) * 0.5f * GRADUS;
                i32 o;
                i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    c.ordines   = numerus;
    c.columnae  = IX;
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        c.centra[o] = a[o].centrum;
        per (k = ZEPHYRUM; k < IX; k++)
        {
            f32 g = (angulus_a + (angulus_b - angulus_a) * (f32)k
                / 8.0f) * GRADUS;

            c.puncta[o][k] = _v(a[o].centrum.x + a[o].u.x
                * (f32)sin((f64)g), a[o].centrum.y, a[o].centrum.z
                    + a[o].v.z * (f32)cos((f64)g));
        }
    }
    incola_fabrica_cancellum(f->f, articulus, genus, &c, &regio);
    per (o = ZEPHYRUM; o < numerus; o++)
    {
        c.centra[o] = _v(CENTRUM_ULTRA * (f32)sin((f64)m),
            a[o].centrum.y, CENTRUM_ULTRA * (f32)cos((f64)m));
    }
    incola_fabrica_cancellum(f->f, articulus, genus, &c, &regio);
}

interior vacuum
_collare (
    Faber* f)
{
    IncolaAnulus a[III];
             f32 l = (_corvus(f->p) ? 0.84f : 1.0f) * (f->p->caput
                 > f->p->ambitus ? f->p->caput : f->p->ambitus);
             i32 k;

    si (f->p->vestes & (INCOLAE_VESTIS_SUBUCULA | INCOLAE_VESTIS_STOLA))
    {
        a[ZEPHYRUM]  = _anulus(0.0f, 2.23f, 0.0f, 0.42f * l, 0.36f * l);
        a[I]         = _anulus(0.0f, 2.25f, 0.0f, 0.50f * l, 0.43f * l);
        a[II]        = _anulus_corporis(f->p, 2.17f, 0.05f);
        incola_fabrica_anulos(f->f, INCOLAE_CORPUS, f->p->vestes
            & INCOLAE_VESTIS_STOLA ? P_STOLA : P_COLLARE, a, III, XVI,
            -180.0f, 180.0f, NIHIL);
        si (f->p->vestes & INCOLAE_VESTIS_SAGUM)
        {
            a[ZEPHYRUM]  = _anulus(0.0f, 2.26f, 0.0f, 0.45f * l, 0.39f
                * l);
            a[I]         = _anulus(0.0f, 2.31f, 0.0f, 0.53f * l, 0.46f
                * l);
            a[II]        = _anulus_corporis(f->p, 2.08f, 0.13f);
            _pannum_utrimque(f, INCOLAE_CORPUS, P_COLLARE, a, III,
                36.0f,
                324.0f);
        }
        redde;
    }
    a[ZEPHYRUM]  = _anulus(0.0f, 2.25f, 0.0f, 0.43f * l, 0.37f * l);
    a[I]         = _anulus(0.0f, 2.30f, 0.0f, 0.51f * l, 0.44f * l);
    a[II]        = _anulus_corporis(f->p, 2.11f, 0.07f);
    si (a[II].u.x < 0.50f * l)
    {
        /* caput grande, corpus parvum: collare collum tegat */
        a[II].u.x = 0.50f * l;
        a[II].v.z = 0.43f * l;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_COLLARE, a, III, XVI,
        28.0f, 332.0f, NIHIL);
    /* cuspides collaris */
    per (k = ZEPHYRUM; k < II; k++)
    {
        IncolaCancellus c;
                    f32 s = k ? -1.0f : 1.0f;

        c.ordines = III;
        c.columnae = II;
        c.centra[ZEPHYRUM] = _v(0.0f, 2.1f, 0.0f);
        c.centra[I] = c.centra[ZEPHYRUM];
        c.centra[II] = c.centra[ZEPHYRUM];
        c.puncta[ZEPHYRUM][ZEPHYRUM] = _v(s * 0.03f, 2.20f, 0.43f * l);
        c.puncta[ZEPHYRUM][I] = _v(s * 0.24f, 2.295f, 0.39f * l);
        c.puncta[I][ZEPHYRUM]        = _in_corpore(f->p, s * 12.0f,
            2.13f, 0.10f);
        c.puncta[I][I]               = _in_corpore(f->p, s * 44.0f,
            2.13f, 0.09f);
        c.puncta[II][ZEPHYRUM]       = _in_corpore(f->p, s * 25.0f,
            1.97f, 0.05f);
        c.puncta[II][I]              = _in_corpore(f->p, s * 27.0f,
            1.97f, 0.05f);
        incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_COLLARE, &c,
            NIHIL);
    }
}

interior vacuum
_nodum (
                 Faber* f,
                   i32  genus,
    StereometriaVector  m)
{
                   i32 k;

    incola_fabrica_globum(f->f, INCOLAE_CORPUS, genus, m, _v(0.065f,
        0.0f, 0.0f), _v(0.0f, 0.065f, 0.0f), _v(0.0f, 0.0f, 0.05f),
        VI, NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        IncolaAnulus a[III];
                 f32 s      = k % II ? -1.0f : 1.0f;
                 b32 cauda  = k > I;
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
            a[j].v       = _v(0.0f, 0.0f, r * 0.45f);
            a[j].dentes  = 0.0f;
        }
        incola_fabrica_anulos(f->f, INCOLAE_CORPUS, genus, a, III,
            VI, -180.0f, 180.0f, NIHIL);
    }
}

interior vacuum
_focale (
    Faber* f)
{
    _nodum(f, P_FOCALE, _in_corpore(f->p, 0.0f, 2.08f, 0.09f));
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
            k && decussata ? 0.05f : 0.038f, &regio, P_LORUM);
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
    a[ZEPHYRUM] = _anulus_corporis(f->p, CINGULUM_Y + 0.05f, 0.045f);
    a[I] = _anulus_corporis(f->p, 0.84f, 0.095f);
    a[II] = _anulus_corporis(f->p, 0.84f, 0.135f);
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

    b32 pectorale = (f->p->vestes & INCOLAE_VESTIS_BRACAE) != ZEPHYRUM;
    b32 subucula  = (f->p->vestes & INCOLAE_VESTIS_SUBUCULA)
        != ZEPHYRUM;
    f32 summum    = pectorale ? 1.42f : 1.10f;
    f32 ultra     = pectorale ? 0.045f : subucula || f->p->vestes
        & INCOLAE_VESTIS_PRAECINCTORIUM ? 0.012f : 0.03f;

    si (pectorale)
    {
        _pannum_pectoris(f, P_PECTORALE, 1.32f, 1.86f, 0.52f, 0.36f,
            0.045f);
        _pannum_pectoris(f, P_SACCULUS, 1.44f, 1.72f, 0.19f, 0.21f,
            0.075f);
        _lora(f, FALSUM);
    }
    a[ZEPHYRUM]  = _anulus_corporis(f->p, summum, 0.0f);
    a[I]         = _anulus_corporis(f->p, summum, ultra);
    a[II]        = _anulus_corporis(f->p, summum - 0.12f, ultra
        + 0.005f);
    a[III]  = _anulus_corporis(f->p, 0.90f, ultra + 0.02f);
    a[IV]   = _anulus_corporis(f->p, 0.66f, ultra + 0.015f);
    a[V]    = _anulus(0.0f, 0.50f, 0.0f, 0.40f, 0.34f);
    a[VI]   = _anulus(0.0f, 0.48f, 0.0f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, subucula ? P_SUBUCULA
        : pectorale ? P_TELA : P_BRACAE, a, VII, XVI,
        -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = (k ? -COXA_X : COXA_X) * f->p->ambitus;

        a[ZEPHYRUM]    = _anulus(x, 0.92f, 0.02f, 0.36f, 0.50f);
        a[I]           = _anulus(x, 0.66f, 0.02f, 0.395f, 0.485f);
        a[II]          = _anulus(x, 0.48f, 0.01f, 0.365f, 0.42f);
        a[III]         = _anulus(x, 0.37f, 0.0f, 0.30f, 0.32f);
        a[III].dentes  = -0.07f;
        a[IV]          = _anulus(x, 0.35f, 0.0f, 0.20f, 0.20f);
        incola_fabrica_anulos(f->f, (s32)(INCOLAE_CRUS_SINISTRUM + k),
            subucula ? P_SUBUCULA_CRUS : P_CRUS_BRACAE, a, V, XII,
            -180.0f, 180.0f, regiones);
        si (subucula)
        {
            /* costae super talum */
            a[ZEPHYRUM]  = _anulus(x, 0.36f, 0.0f, 0.24f, 0.25f);
            a[I]         = _anulus(x, 0.35f, 0.0f, 0.275f, 0.285f);
            a[II]        = _anulus(x, 0.23f, 0.0f, 0.27f, 0.28f);
            a[III]       = _anulus(x, 0.225f, 0.0f, 0.20f, 0.21f);
            incola_fabrica_anulos(f->f, (s32)(INCOLAE_CRUS_SINISTRUM
                + k), P_COSTAE, a, IV, XII, -180.0f, 180.0f, NIHIL);
        }
    }
}

interior vacuum
_colobium (
    Faber* f)
{
    /* altitudo, angulus marginis anterioris */
    hic_manens constans Punctum MARGO_COLOBII[VI] = {
        { 52.0f, 2.13f }, { 36.0f, 1.98f }, { 16.0f, 1.78f },
        { 4.0f, 1.64f }, { 3.0f, 1.30f }, { 5.0f, 1.00f }
    };
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = VI;
    c.columnae  = XXI;
    per (o = ZEPHYRUM; o < VI; o++)
    {
        f32 g = MARGO_COLOBII[o].angulus;

        c.centra[o] = _v(0.0f, MARGO_COLOBII[o].y, 0.0f);
        per (k = ZEPHYRUM; k < XXI; k++)
        {
            c.puncta[o][k] = _in_corpore(f->p, g + (360.0f - 2.0f * g)
                * (f32)k / 20.0f, MARGO_COLOBII[o].y, k == ZEPHYRUM
                    || k == XX ? 0.03f : o == V ? 0.075f : 0.05f);
        }
    }
    incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_COLOBIUM, &c,
        NIHIL);
}

interior vacuum
_pileolum (
    Faber* f)
{
    IncolaAnulus a[VI];
             f32 c = f->p->caput;
             f32 y = CAPUT_Y + (_corvus(f->p) ? 0.25f : 0.34f) * c;

    si (_corvus(f->p))
    {
        /* octo segmentis, turgidus, cum globulo */
        a[ZEPHYRUM]  = _anulus(0.0f, y, -0.02f * c, 0.42f * c, 0.42f
            * c);
        a[I]         = _anulus(0.0f, y + 0.05f * c, -0.05f * c, 0.56f
            * c, 0.55f * c);
        a[II]        = _anulus(0.0f, y + 0.20f * c, -0.09f * c, 0.60f
            * c, 0.57f * c);
        a[III]       = _anulus(0.0f, y + 0.36f * c, -0.08f * c, 0.46f
            * c, 0.46f * c);
        a[IV]        = _anulus(0.0f, y + 0.44f * c, -0.06f * c, 0.0f,
            0.0f);
        incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_PILLEUS, a, V,
            XVI, -180.0f, 180.0f, NIHIL);
        incola_fabrica_globum(f->f, INCOLAE_PILLEUS, P_PILLEUS, _v(0.0f,
            y + 0.445f * c, -0.06f * c), _v(0.06f * c, 0.0f, 0.0f),
            _v(0.0f, 0.035f * c, 0.0f), _v(0.0f, 0.0f, 0.06f * c), VIII,
            NIHIL);
        a[ZEPHYRUM]  = _anulus(0.0f, y + 0.08f * c, 0.0f, 0.38f * c,
            0.38f * c);
        a[I]         = _anulus(0.0f, y - 0.03f * c, 0.02f * c, 0.50f
            * c, 0.72f * c);
        a[II]        = _anulus(0.0f, y - 0.06f * c, 0.02f * c,
            0.50f * c, 0.72f
            * c);
        a[III]       = _anulus(0.0f, y + 0.02f * c, 0.0f, 0.38f * c,
            0.38f * c);
        incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_PILLEUS, a, IV,
            X, -55.0f, 55.0f, NIHIL);
        redde;
    }
    a[ZEPHYRUM]  = _anulus(0.0f, y, -0.03f * c, 0.49f * c, 0.42f * c);
    a[I]         = _anulus(0.0f, y + 0.06f * c, -0.02f * c, 0.52f * c,
        0.46f * c);
    a[II]        = _anulus(0.0f, y + 0.17f * c, 0.02f * c, 0.58f * c,
        0.53f * c);
    a[III]       = _anulus(0.0f, y + 0.25f * c, 0.0f, 0.46f * c, 0.42f
        * c);
    a[IV]        = _anulus(0.0f, y + 0.28f * c, 0.0f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_PILLEUS, a, V, XVI,
        -180.0f, 180.0f, NIHIL);
    /* umbraculum */
    a[ZEPHYRUM]  = _anulus(0.0f, y + 0.07f * c, -0.02f * c, 0.46f * c,
        0.40f * c);
    a[I]         = _anulus(0.0f, y + 0.01f * c, 0.02f * c, 0.56f * c,
        0.66f * c);
    a[II]        = _anulus(0.0f, y - 0.02f * c, 0.02f * c, 0.56f * c,
        0.66f * c);
    a[III]       = _anulus(0.0f, y + 0.02f * c, -0.02f * c, 0.46f * c,
        0.40f * c);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_PILLEUS, a, IV, X,
        -58.0f, 58.0f, NIHIL);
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
 * Vestes feminae, res gestae
 * ================================================== */

#define LINTEUM_Y      1.64f

/* STOLA: duae dimidiae ad coxam articulatae, in lateribus una alteram
 * tegit. Crus prorsum it, dimidia anterior cum eo; altera retro. */
interior IncolaAnulus
_anulus_stolae (
    constans IncolaePraescriptum* p,
                             f32  y,
                             f32  ultra)
{
    IncolaAnulus a = _anulus_corporis(p, y < 0.95f ? 0.95f : y, 0.02f
        + ultra + (y < 0.95f ? (0.95f - y) * 0.16f : 0.0f));

    si (p->vestes & INCOLAE_VESTIS_AMPLA && y < STOLA_AMPLA_Y)
    {
        /* sub pectore statim diffunditur */
        a.u.x += (STOLA_AMPLA_Y - y) * 0.20f;
        a.v.z += (STOLA_AMPLA_Y - y) * 0.17f;
    }
    a.centrum.y = y;
    redde a;
}

interior vacuum
_stolam (
    Faber* f)
{
    hic_manens constans f32 ALTA[V] = { 1.36f, 1.12f, 0.95f, 0.62f,
        0.29f };
    hic_manens constans f32 AMPLA[V] = { 1.53f, 1.30f, 1.00f, 0.62f,
        0.30f };
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        IncolaAnulus a[VII];
                 f32 g = k ? 180.0f : 0.0f;
                 i32 o;

        per (o = ZEPHYRUM; o < V; o++)
        {
            f32 y = f->p->vestes & INCOLAE_VESTIS_AMPLA ? AMPLA[o]
                : ALTA[o];

            a[o] = _anulus_stolae(f->p, y, k ? -0.012f : 0.0f);
            a[o].dentes = f->p->vestes & INCOLAE_VESTIS_AMPLA && o
                ? 0.045f : 0.0f;
        }
        a[V]      = a[IV];
        a[V].u.x  -= 0.04f;
        a[V].v.z  -= 0.04f;
        a[VI]          = _anulus(0.0f, a[IV].centrum.y + 0.04f, 0.0f,
            0.0f, 0.0f);
        incola_fabrica_anulos(f->f, (s32)(INCOLAE_STOLA_ANTERIOR + k),
            P_STOLA, a, VII, f->p->vestes & INCOLAE_VESTIS_AMPLA
                ? XXVIII : XVI, g - 128.0f, g + 128.0f, NIHIL);
    }
}

interior vacuum
_linteum (
    Faber* f)
{
    i32 k;

    /* pars summa in corpore, ima cum stola anteriore movetur */
    per (k = ZEPHYRUM; k < II; k++)
    {
        IncolaCancellus c;
                    i32 o;
                    i32 j;

        c.ordines   = k ? V : III;
        c.columnae  = VI;
        per (o = ZEPHYRUM; o < c.ordines; o++)
        {
            f32 m = (f32)o / (f32)(c.ordines - I);
            f32 y = k ? 1.31f - 0.79f * m : LINTEUM_Y - 0.36f * m;
            IncolaAnulus a = y > 1.36f ? _anulus_corporis(f->p, y,
                0.045f) : _anulus_stolae(f->p, y, 0.03f);

            c.centra[o] = a.centrum;
            per (j = ZEPHYRUM; j < VI; j++)
            {
                f32 g = (-23.0f + 46.0f * (f32)j / 5.0f) * GRADUS;
                f32 r = j % II ? 1.02f : 1.0f;

                c.puncta[o][j] = _v(a.u.x * r * (f32)sin((f64)g), y
                    - (k && o == IV && j % II ? 0.05f : 0.0f),
                    a.centrum.z + a.v.z * r * (f32)cos((f64)g));
            }
        }
        incola_fabrica_cancellum(f->f, (s32)(k ? INCOLAE_STOLA_ANTERIOR
            : INCOLAE_CORPUS), P_LINTEUM, &c, NIHIL);
    }
    _nodum(f, P_LINTEUM, _in_corpore(f->p, -10.0f, LINTEUM_Y, 0.08f));
}

interior vacuum
_sagum (
    Faber* f)
{
    /* angulus marginis, altitudo */
    hic_manens constans Punctum MARGO_SAGI[VII] = {
        { 42.0f, 2.13f }, { 36.0f, 1.98f }, { 31.0f, 1.75f },
        { 29.0f, 1.45f }, { 28.0f, 1.15f }, { 29.0f, 0.86f },
        { 29.0f, 0.86f }
    };
    IncolaCancellus c;
        IncolaRegio regio;
                i32 o;
                i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    c.ordines   = VII;
    c.columnae  = XXI;
    per (o = ZEPHYRUM; o < VII; o++)
    {
        f32 g = MARGO_SAGI[o].angulus;
        f32 y = MARGO_SAGI[o].y;
        f32 u = o == VI ? 0.05f : 0.075f + (2.13f - y) * 0.05f;

        si (f->p->vestes & INCOLAE_VESTIS_LAXA)
        {
            u += (2.13f - y) * 0.10f;
            y -= (2.13f - y) * 0.10f;
            g += 11.0f;
        }
        si (f->p->ornatus & INCOLAE_ORNATUS_TUNICULA)
        {
            /* supra zonam desinit */
            y = 2.13f - (2.13f - y) * 0.37f;
            u += (2.13f - y) * 0.13f;
        }
        alioquin si (f->p->vestes & INCOLAE_VESTIS_AMPLA)
        {
            y = 2.13f - (2.13f - y) * 0.82f;
            u += y < STOLA_AMPLA_Y ? (STOLA_AMPLA_Y - y) * 0.20f : 0.0f;
        }

        c.centra[o] = _v(0.0f, y, 0.0f);
        per (k = ZEPHYRUM; k < XXI; k++)
        {
            c.puncta[o][k] = _in_corpore(f->p, g + (360.0f - 2.0f * g)
                * (f32)k / 20.0f, y, k == ZEPHYRUM || k == XX ? 0.03f
                    : u);
        }
    }
    incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_SAGUM, &c, &regio);
    /* idem ab interiore parte */
    per (o = ZEPHYRUM; o < VII; o++)
    {
        c.centra[o].z = -CENTRUM_ULTRA;
    }
    incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_SAGUM, &c, &regio);
}

interior vacuum
_sudarium (
    Faber* f)
{
    IncolaAnulus a[IV];

    a[ZEPHYRUM]  = _anulus(0.0f, 2.34f, 0.0f, 0.36f, 0.33f);
    a[I]         = _anulus(0.0f, 2.35f, 0.01f, 0.43f, 0.40f);
    a[II]        = _anulus(0.0f, 2.22f, 0.02f, 0.45f, 0.42f);
    a[III]       = _anulus_corporis(f->p, 2.12f, 0.02f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_FOCALE, a, IV, XIV,
        -180.0f, 180.0f, NIHIL);
    /* nodus et lacinia pendens */
    a[ZEPHYRUM]  = _anulus(0.0f, 2.25f, 0.44f, 0.06f, 0.04f);
    a[I]         = _anulus(0.0f, 2.17f, 0.47f, 0.11f, 0.07f);
    a[II]        = _anulus(0.0f, 2.02f, 0.46f, 0.13f, 0.05f);
    a[III]       = _anulus(0.0f, 1.84f, 0.45f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_FOCALE, a, IV, VIII,
        -180.0f, 180.0f, NIHIL);
}

interior vacuum
_lacernam (
    Faber* f)
{
    IncolaAnulus a[V];
             i32 k;

    /* pars superior, ad corpus fixa */
    a[ZEPHYRUM]  = _anulus_corporis(f->p, 2.20f, 0.06f);
    a[I]         = _anulus_corporis(f->p, 2.00f, 0.09f);
    a[II]        = _anulus_corporis(f->p, 1.70f, 0.115f);
    a[III]       = _anulus_corporis(f->p, 1.40f, 0.135f);
    a[IV]        = _anulus_corporis(f->p, 1.20f, 0.15f);
    _pannum_utrimque(f, INCOLAE_CORPUS, P_LACERNA, a, V, 38.0f, 180.0f);
    _pannum_utrimque(f, INCOLAE_CORPUS, P_LACERNA, a, V, -38.0f,
        -180.0f);
    /* pars inferior: laciniae anteriores et tergum seorsum moventur */
    a[ZEPHYRUM]  = _anulus_corporis(f->p, 1.24f, 0.145f);
    a[I]         = _anulus_stolae(f->p, 0.95f, 0.16f);
    a[II]        = _anulus_stolae(f->p, 0.62f, 0.17f);
    a[III]       = _anulus_stolae(f->p, 0.32f, 0.17f);
    _pannum_utrimque(f, INCOLAE_STOLA_ANTERIOR, P_LACERNA, a, IV, 38.0f,
        112.0f);
    _pannum_utrimque(f, INCOLAE_STOLA_ANTERIOR, P_LACERNA, a, IV,
        -38.0f,
        -112.0f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        a[k].u.x -= 0.010f;
        a[k].v.z -= 0.010f;
    }
    _pannum(f, INCOLAE_STOLA_POSTERIOR, P_LACERNA, a, IV,
        84.0f, 276.0f, FALSUM, NIHIL);
    _pannum(f, INCOLAE_STOLA_POSTERIOR, P_LACERNA_INTUS, a,
        IV, 84.0f, 276.0f, VERUM, NIHIL);
    /* collare erectum, deinde revolutum */
    a[ZEPHYRUM]  = _anulus(0.0f, 2.24f, -0.02f, 0.42f, 0.38f);
    a[I]         = _anulus(0.0f, 2.42f, -0.05f, 0.51f, 0.48f);
    a[II]        = _anulus_corporis(f->p, 2.10f, 0.20f);
    _pannum_utrimque(f, INCOLAE_CORPUS, P_COLLARE, a, III, 44.0f,
        316.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        IncolaCancellus c;
            IncolaRegio regio;
                    f32 s = k ? -1.0f : 1.0f;
                    i32 o;

        memset(&regio, ZEPHYRUM, magnitudo(regio));
        c.ordines   = III;
        c.columnae  = II;
        per (o = ZEPHYRUM; o < III; o++)
        {
            c.centra[o] = _v(0.0f, 2.0f, 0.0f);
        }
        c.puncta[ZEPHYRUM][ZEPHYRUM]  = _in_corpore(f->p, s * 40.0f,
            2.20f, 0.12f);
        c.puncta[ZEPHYRUM][I]         = _in_corpore(f->p, s * 62.0f,
            2.16f, 0.14f);
        c.puncta[I][ZEPHYRUM]         = _in_corpore(f->p, s * 36.0f,
            1.92f, 0.13f);
        c.puncta[I][I]                = _in_corpore(f->p, s * 66.0f,
            1.94f, 0.17f);
        c.puncta[II][ZEPHYRUM]        = _in_corpore(f->p, s * 37.0f,
            1.58f, 0.13f);
        c.puncta[II][I]               = _in_corpore(f->p, s * 40.0f,
            1.60f, 0.14f);
        incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_COLLARE, &c,
            &regio);
        per (o = ZEPHYRUM; o < III; o++)
        {
            c.centra[o].z = CENTRUM_ULTRA;
        }
        incola_fabrica_cancellum(f->f, INCOLAE_CORPUS, P_COLLARE, &c,
            &regio);
    }
}

interior vacuum
_peram (
    Faber* f)
{
    hic_manens constans Punctum VIA[X] = {
        { 86.0f, 1.08f }, { 42.0f, 1.48f }, { 12.0f, 1.76f },
        { -16.0f, 2.00f }, { -48.0f, 2.17f }, { -100.0f, 2.21f },
        { -140.0f, 2.04f }, { -172.0f, 1.78f }, { -206.0f, 1.50f },
        { -256.0f, 1.08f }
    };
    f32 ultra  = f->p->vestes & INCOLAE_VESTIS_LACERNA ? 0.185f : 0.04f;
    f32 x      = _in_corpore(f->p, 90.0f, 1.05f, ultra).x + 0.10f;

    _lorum(f, VIA, X, 1.0f, 0.045f, ultra, NIHIL, P_PERAE_LORUM);
    incola_fabrica_capsam(f->f, INCOLAE_SACCUS, P_PERA, P_PERA, _v(x,
        0.80f, -0.26f), _v(0.10f, 0.0f, 0.0f), _v(0.0f, 0.28f, 0.0f),
        _v(0.0f, 0.0f, 0.36f));
    /* operculum cum bulla */
    incola_fabrica_capsam(f->f, INCOLAE_SACCUS, P_PERA, P_PERA, _v(x
        + 0.10f, 0.94f, -0.26f), _v(0.025f, 0.0f, 0.0f), _v(0.0f,
            0.165f, 0.0f), _v(0.0f, 0.0f, 0.375f));
    incola_fabrica_capsam(f->f, INCOLAE_SACCUS, P_AES, P_AES, _v(x
        + 0.130f, 0.82f, -0.26f), _v(0.012f, 0.0f, 0.0f), _v(0.0f,
            0.032f, 0.0f), _v(0.0f, 0.0f, 0.032f));
}

interior vacuum
_mitram (
    Faber* f)
{
    IncolaAnulus a[VI];
             f32 c = f->p->caput;
             f32 l = c * f->p->facies;
             f32 y = CAPUT_Y + 0.34f * c;
             f32 z = -0.06f * c;

    /* limbus rugatus, deorsum pendens */
    a[ZEPHYRUM]  = _anulus(0.0f, y - 0.01f * c, z, 0.54f * l, 0.48f
        * c);
    a[I]         = _anulus(0.0f, y - 0.21f * c, z, 0.70f * l, 0.62f
        * c);
    a[II]        = _anulus(0.0f, y - 0.20f * c, z, 0.73f * l, 0.65f
        * c);
    a[III]       = _anulus(0.0f, y + 0.02f * c, z, 0.585f * l, 0.525f
        * c);
    a[I].dentes   = 0.13f;
    a[II].dentes  = 0.13f;
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_MITRA_ALA, a, IV,
        XXXII, -180.0f, 180.0f, NIHIL);
    /* saccus mollis, turgidus */
    a[ZEPHYRUM]  = _anulus(0.0f, y - 0.01f * c, z, 0.57f * l, 0.51f
        * c);
    a[I]         = _anulus(0.0f, y + 0.10f * c, z - 0.02f * c, 0.66f
        * l, 0.60f * c);
    a[II]        = _anulus(0.0f, y + 0.25f * c, z - 0.03f * c, 0.66f
        * l, 0.60f * c);
    a[III]       = _anulus(0.0f, y + 0.39f * c, z - 0.03f * c, 0.53f
        * l, 0.49f * c);
    a[IV]        = _anulus(0.0f, y + 0.48f * c, z - 0.03f * c, 0.30f
        * l, 0.28f * c);
    a[V]         = _anulus(0.0f, y + 0.50f * c, z - 0.03f * c, 0.0f,
        0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_MITRA, a, VI, XVI,
        -180.0f, 180.0f, NIHIL);
}

interior f32
_manus_x (
    constans Faber* f,
               i32  latus)
{
    redde (latus ? -1.0f : 1.0f) * _umerus_x(f->p);
}

interior vacuum
_corbem (
    Faber* f,
      i32  latus)
{
    hic_manens constans f32 NUCES[VIII][II] = {
        { 0.0f, 0.0f }, { 0.12f, 0.03f }, { -0.12f, 0.02f },
        { 0.05f, 0.12f }, { -0.07f, 0.12f }, { 0.06f, -0.11f },
        { -0.06f, -0.12f }, { 0.15f, -0.08f }
    };
    IncolaAnulus a[IX];
     IncolaRegio nux;
             f32 s          = latus ? -1.0f : 1.0f;
             f32 x          = _manus_x(f, latus) + s * 0.13f;
             f32 z          = 0.10f;
             f32 os         = MANUS_Y - 0.33f;
             s32 articulus  = (s32)(INCOLAE_MANUS_SINISTRA + latus);
             i32 k;

    /* extra, labrum, intra ad nuces */
    a[ZEPHYRUM]  = _anulus(x, os - 0.36f, z, 0.0f, 0.0f);
    a[I]         = _anulus(x, os - 0.36f, z, 0.235f, 0.22f);
    a[II]        = _anulus(x, os - 0.04f, z, 0.305f, 0.285f);
    a[III]       = _anulus(x, os - 0.03f, z, 0.33f, 0.31f);
    a[IV]        = _anulus(x, os + 0.02f, z, 0.33f, 0.31f);
    a[V]         = _anulus(x, os + 0.02f, z, 0.275f, 0.255f);
    a[VI]        = _anulus(x, os - 0.03f, z, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, articulus, P_VIMEN, a, VII, XII,
        -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 g = STEREOMETRIA_PI * (f32)k / 8.0f;
        f32 c = (f32)cos((f64)g);
        f32 n = (f32)sin((f64)g);

        a[k].centrum  = _v(x + 0.305f * c, os + 0.33f * n, z);
        a[k].u        = _v(0.026f * c, 0.026f * n, 0.0f);
        a[k].v        = _v(0.0f, 0.0f, 0.032f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f->f, articulus, P_VIMEN, a, IX, VI, -180.0f,
        180.0f, NIHIL);
    memset(&nux, ZEPHYRUM, magnitudo(nux));
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        incola_fabrica_globum(f->f, articulus, P_NUX, _v(x
            + NUCES[k][ZEPHYRUM], os + (k ? 0.03f : 0.07f), z
            + NUCES[k][I]), _v(0.082f, 0.0f, 0.0f), _v(0.0f, 0.070f,
                0.0f), _v(0.0f, 0.0f, 0.068f), VI, &nux);
    }
}

interior vacuum
_carotas (
    Faber* f,
      i32  latus)
{
    IncolaRegio radix;
    IncolaRegio folium;
            f32 x         = _manus_x(f, latus) + (latus ? -0.05f
                : 0.05f);
            f32 z          = 0.08f;
            s32 articulus  = (s32)(INCOLAE_MANUS_SINISTRA + latus);
            i32 k;

    memset(&radix, ZEPHYRUM, magnitudo(radix));
    memset(&folium, ZEPHYRUM, magnitudo(folium));
    per (k = ZEPHYRUM; k < IX; k++)
    {
        IncolaAnulus a[V];
                 f32 g = k ? (f32)k * 45.0f * GRADUS : 0.0f;
                 f32 r = k ? 1.0f : 0.0f;
                 f32 h = (f32)sin((f64)g) * r;
                 f32 v = (f32)cos((f64)g) * r;
                 f32 y = 0.50f + (k % II ? 0.05f : 0.0f);

        a[ZEPHYRUM]  = _anulus(x + h * 0.08f, y, z + v * 0.07f, 0.0f,
            0.0f);
        a[I]         = _anulus(x + h * 0.09f, y - 0.02f, z + v * 0.08f,
            0.058f, 0.058f);
        a[II]        = _anulus(x + h * 0.14f, y - 0.18f, z + v * 0.12f,
            0.050f, 0.050f);
        a[III]       = _anulus(x + h * 0.20f, y - 0.40f, z + v * 0.17f,
            0.0f, 0.0f);
        incola_fabrica_anulos(f->f, articulus, P_CAROTA, a, IV, VI,
            -180.0f, 180.0f, &radix);
        /* caules a radice ad manum, frondes extra et sursum */
        a[ZEPHYRUM]  = _anulus(x + h * 0.08f, y - 0.01f, z + v * 0.07f,
            0.018f, 0.018f);
        a[I]         = _anulus(x + h * 0.03f, MANUS_Y - 0.10f, z + v
            * 0.03f, 0.022f, 0.022f);
        a[II]        = _anulus(x + h * 0.14f, MANUS_Y + 0.02f, z + v
            * 0.13f, 0.085f, 0.085f);
        a[III]       = _anulus(x + h * 0.24f, MANUS_Y + (k % II ? 0.13f
            : 0.06f), z + v * 0.22f, 0.105f, 0.105f);
        a[IV]        = _anulus(x + h * 0.33f, MANUS_Y + (k % II ? 0.24f
            : 0.08f), z + v * 0.30f, 0.0f, 0.0f);
        a[II].dentes   = -0.55f;
        a[III].dentes  = 0.70f;
        incola_fabrica_anulos(f->f, articulus, P_FOLIUM, a, V, VIII,
            -180.0f, 180.0f, &folium);
    }
}

/* umbella clausa: manubrium in manu, cuspis ad terram */
interior vacuum
_umbellam (
    Faber* f,
      i32  latus)
{
    hic_manens constans f32 PANNUS[VII][III] = {
        /* y a manu, radius, dentes */
        { -0.10f, 0.025f, 0.0f }, { -0.12f, 0.095f, 0.40f },
        { -0.21f, 0.055f, 0.0f }, { -0.28f, 0.090f, 0.16f },
        { -0.50f, 0.080f, 0.16f }, { -0.80f, 0.030f, 0.0f },
        { -0.82f, 0.0f, 0.0f }
    };
    IncolaAnulus a[VII];
             f32 x          = _manus_x(f, latus);
             f32 z          = 0.10f;
             s32 articulus  = (s32)(INCOLAE_MANUS_SINISTRA + latus);
             i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        a[k] = _anulus(x, MANUS_Y + PANNUS[k][ZEPHYRUM], z,
            PANNUS[k][I],
            PANNUS[k][I]);
        a[k].dentes = PANNUS[k][II];
    }
    incola_fabrica_anulos(f->f, articulus, P_UMBELLA, a, VII, XII,
        -180.0f, 180.0f, NIHIL);
    a[ZEPHYRUM]  = _anulus(x, MANUS_Y - 0.18f, z, 0.028f, 0.028f);
    a[I]         = _anulus(x, MANUS_Y + 0.06f, z, 0.028f, 0.028f);
    a[II]        = _anulus(x, MANUS_Y + 0.13f, z + 0.05f, 0.028f,
        0.028f);
    a[III]       = _anulus(x, MANUS_Y + 0.12f, z + 0.13f, 0.028f,
        0.024f);
    a[IV]        = _anulus(x, MANUS_Y + 0.05f, z + 0.16f, 0.028f,
        0.024f);
    a[V]         = _anulus(x, MANUS_Y + 0.04f, z + 0.16f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, articulus, P_LIGNUM, a, VI, VI, -180.0f,
        180.0f, NIHIL);
    a[ZEPHYRUM]  = _anulus(x, MANUS_Y - 0.78f, z, 0.020f, 0.020f);
    a[I]         = _anulus(x, MANUS_Y - 0.95f, z, 0.014f, 0.014f);
    a[II]        = _anulus(x, MANUS_Y - 0.95f, z, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, articulus, P_FERRUM, a, III, V, -180.0f,
        180.0f, NIHIL);
}

interior vacuum
_rem_ponere (
    Faber* f,
      i32  latus,
      i32  res)
{
    si (res == INCOLAE_RES_CORBIS)
    {
        _corbem(f, latus);
    }
    alioquin si (res == INCOLAE_RES_CAROTAE)
    {
        _carotas(f, latus);
    }
    alioquin si (res == INCOLAE_RES_UMBELLA)
    {
        _umbellam(f, latus);
    }
    alioquin si (res == INCOLAE_RES_DIARIUM)
    {
        incola_fabrica_capsam(f->f, (s32)(INCOLAE_MANUS_SINISTRA
            + latus), P_CHARTA, P_DIARIUM, _v(_manus_x(f, latus),
                MANUS_Y - 0.10f, 0.26f), _v(0.21f, 0.0f, 0.0f), _v(0.0f,
                    0.26f, 0.0f), _v(0.0f, 0.0f, 0.022f));
    }
}


/* ==================================================
 * Vestes scribae
 * ================================================== */

/* alte cinctae, plenae, super talum collectae */
interior vacuum
_bracas_amplas (
          Faber* f,
    IncolaRegio* regiones)
{
    IncolaAnulus a[VII];
             f32 coxa =
                 (_corvus(f->p) ? 0.28f : COXA_X) * f->p->ambitus;
             f32 e = _corvus(f->p) ? 0.0f : 0.05f;
             i32 k;

    a[ZEPHYRUM]    = _anulus_corporis(f->p, 1.46f, 0.02f);
    a[I]           = _anulus_corporis(f->p, 1.30f, 0.055f);
    a[II]          = _anulus_corporis(f->p, 1.05f, 0.075f);
    a[III]         = _anulus_corporis(f->p, 0.80f, 0.055f - e);
    a[IV]          = _anulus(0.0f, 0.60f, 0.02f, 0.44f + e, 0.36f + e);
    a[V]           = _anulus(0.0f, 0.55f, 0.0f, 0.0f, 0.0f);
    a[II].dentes   = 0.03f;
    a[III].dentes  = 0.03f;
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_BRACAE_AMPLAE, a, VI,
        XVIII, -180.0f, 180.0f, NIHIL);
    a[ZEPHYRUM]  = _anulus_corporis(f->p, 1.54f, 0.01f);
    a[I]         = _anulus_corporis(f->p, 1.54f, 0.05f);
    a[II]        = _anulus_corporis(f->p, 1.42f, 0.055f);
    a[III]       = _anulus_corporis(f->p, 1.42f, 0.01f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_ZONA, a, IV, XVI,
        -180.0f, 180.0f, NIHIL);
    incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_BALTEUS,
        _in_corpore(f->p, 0.0f, 1.48f, 0.06f), _v(0.042f, 0.0f, 0.0f),
        _v(0.0f, 0.042f, 0.0f), _v(0.0f, 0.0f, 0.02f), VIII, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x     = k ? -coxa : coxa;
        s32 crus  = (s32)(INCOLAE_CRUS_SINISTRUM + k);

        a[ZEPHYRUM]  = _anulus(x, 1.06f, 0.04f, 0.235f + 2.2f * e,
            0.43f + 3.0f * e);
        a[I]         = _anulus(x, 0.80f, 0.03f, 0.300f + 2.0f * e,
            0.455f + 3.0f * e);
        a[II]        = _anulus(x, 0.45f, 0.01f, 0.330f + 1.6f * e, 0.42f
            + 2.0f * e);
        a[III]         = _anulus(x, 0.33f, 0.0f, 0.28f + e, 0.33f + e);
        a[IV]          = _anulus(x, 0.26f, 0.0f, 0.185f + e, 0.20f + e);
        a[II].dentes   = 0.05f;
        a[III].dentes  = 0.10f;
        incola_fabrica_anulos(f->f, crus, P_BRACAE_AMPLAE, a, V, XIV,
            -180.0f, 180.0f, &regiones[ZEPHYRUM]);
        a[ZEPHYRUM]  = _anulus(x, 0.27f, 0.0f, 0.15f + e, 0.16f + e);
        a[I]         = _anulus(x, 0.27f, 0.0f, 0.20f + e, 0.215f + e);
        a[II]        = _anulus(x, 0.18f, 0.0f, 0.20f + e, 0.215f + e);
        a[III]       = _anulus(x, 0.19f, 0.0f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, crus, P_ZONA, a, IV, XII, -180.0f,
            180.0f, &regiones[I]);
    }
}

/* alte cinctae, rectae, genu tenus */
interior vacuum
_bracas_breves (
    Faber* f)
{
    IncolaAnulus a[VI];
             f32 coxa =
                 (_corvus(f->p) ? 0.27f : COXA_X) * f->p->ambitus;
             f32 e = _corvus(f->p) ? 0.0f : 0.06f;
             i32 k;

    a[ZEPHYRUM]  = _anulus_corporis(f->p, 1.50f, 0.01f);
    a[I]         = _anulus_corporis(f->p, 1.50f, 0.045f);
    a[II]        = _anulus_corporis(f->p, 1.20f, 0.055f);
    a[III]       = _anulus_corporis(f->p, 0.85f, 0.045f);
    a[IV]        = _anulus(0.0f, 0.66f, 0.02f, 0.44f + e, 0.36f + e);
    a[V]         = _anulus(0.0f, 0.62f, 0.0f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_BRACAE_BREVES, a, VI,
        XVI, -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? -coxa : coxa;

        a[ZEPHYRUM]  = _anulus(x, 1.00f, 0.03f, 0.23f + 2.2f * e, 0.42f
            + 2.0f * e);
        a[I]         = _anulus(x, 0.76f, 0.02f, 0.265f + 1.6f * e, 0.41f
            + 1.6f * e);
        a[II]   = _anulus(x, 0.42f, 0.01f, 0.285f + e, 0.39f + e);
        a[III]  = _anulus(x, 0.42f, 0.01f, 0.25f + e, 0.35f + e);
        a[IV]   = _anulus(x, 0.50f, 0.01f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, (s32)(INCOLAE_CRUS_SINISTRUM + k),
            P_BRACAE_BREVES, a, V, XIV, -180.0f, 180.0f, NIHIL);
    }
    /* globuli retinaculorum */
    per (k = ZEPHYRUM; k < II; k++)
    {
        incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_CORIUM,
            _in_corpore(f->p, k ? -33.0f : 33.0f, 1.44f, 0.05f),
            _v(0.042f, 0.0f, 0.0f), _v(0.0f, 0.042f, 0.0f), _v(0.0f,
                0.0f, 0.03f), VI, NIHIL);
    }
}

/* limbus lanae revolutus a fronte ad cervicem; saccus retro cadit */
interior vacuum
_cucupham (
    Faber* f)
{
    hic_manens constans f32 SACCUS[VII][V] = {
        /* y, z, rx, radius_z, vy */
        { 0.18f, -0.12f, 0.46f, 0.38f, 0.26f },
        { 0.27f, -0.15f, 0.52f, 0.42f, 0.26f },
        { 0.39f, -0.22f, 0.52f, 0.42f, 0.24f },
        { 0.49f, -0.31f, 0.43f, 0.35f, 0.20f },
        { 0.54f, -0.41f, 0.29f, 0.24f, 0.15f },
        { 0.55f, -0.48f, 0.15f, 0.12f, 0.08f },
        { 0.54f, -0.51f, 0.0f, 0.0f, 0.0f }
    };
    IncolaAnulus a[VII];
             f32 c = f->p->caput;
             f32 l = c * f->p->facies * (_corvus(f->p) ? 1.0f : 1.17f);
             i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        a[k] = _anulus(0.0f, CAPUT_Y + SACCUS[k][ZEPHYRUM] * c,
            SACCUS[k][I] * c, SACCUS[k][II] * l, SACCUS[k][III] * c);
        a[k].v.y     = SACCUS[k][IV] * c;
        a[k].dentes  = k == III || k == IV ? 0.07f : 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_CUCUPHA, a, VII, XVI,
        -180.0f, 180.0f, NIHIL);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        b32 extra  = k == I || k == II;
        f32 y      = k < II ? 0.23f : 0.09f;

        a[k] = _anulus(0.0f, CAPUT_Y + y * c, (k < II ? -0.13f : -0.08f)
            * c, (extra ? 0.555f : 0.47f) * l, (extra ? 0.475f : 0.38f)
                * c);
        a[k].v.y = 0.26f * c;
    }
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_CUCUPHAE_LIMBUS, a,
        IV, XX, -180.0f, 180.0f, NIHIL);
}

/* saccus mollis in coxa sinistra, diaria exstant */
interior vacuum
_saccum (
    Faber* f)
{
    hic_manens constans Punctum VIA[IX] = {
        { 62.0f, 1.02f }, { 55.0f, 1.50f }, { 52.0f, 1.90f },
        { 62.0f, 2.12f }, { 90.0f, 2.20f }, { 118.0f, 2.12f },
        { 128.0f, 1.90f }, { 124.0f, 1.50f }, { 114.0f, 1.02f }
    };
    hic_manens constans f32 FORMA[VI][III] = {
        /* y, rx, radius_z */
        { 1.10f, 0.09f, 0.34f }, { 0.94f, 0.16f, 0.42f },
        { 0.66f, 0.225f, 0.48f }, { 0.45f, 0.205f, 0.45f },
        { 0.36f, 0.12f, 0.34f }, { 0.36f, 0.0f, 0.0f }
    };
    IncolaAnulus a[VI];
     IncolaRegio charta;
             f32 ultra = f->p->vestes & INCOLAE_VESTIS_LAXA ? 0.215f
                 : 0.09f;
             f32 x     = _in_corpore(f->p, 90.0f, 1.0f, ultra).x
                 + 0.13f;
             i32 k;

    memset(&charta, ZEPHYRUM, magnitudo(charta));
    _lorum(f, VIA, IX, 1.0f, 0.050f, ultra - 0.03f, NIHIL,
        P_PERAE_LORUM);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        a[k] = _anulus(x, FORMA[k][ZEPHYRUM], -0.02f, FORMA[k][I],
            FORMA[k][II]);
    }
    a[II].dentes   = 0.05f;
    a[III].dentes  = 0.07f;
    incola_fabrica_anulos(f->f, INCOLAE_SACCUS, P_PERA, a, VI, XIV,
        -180.0f, 180.0f, NIHIL);
    /* operculum */
    a[ZEPHYRUM]  = _anulus(x - 0.03f, 1.12f, -0.02f, 0.08f, 0.33f);
    a[I]         = _anulus(x, 1.10f, -0.02f, 0.14f, 0.39f);
    a[II]        = _anulus(x, 0.92f, -0.02f, 0.215f, 0.46f);
    a[III]       = _anulus(x, 0.76f, -0.02f, 0.260f, 0.44f);
    _pannum_circa(f, INCOLAE_SACCUS, P_PERA, a, IV, 32.0f, 148.0f);
    incola_fabrica_globum(f->f, INCOLAE_SACCUS, P_BALTEUS, _v(x
        + 0.255f, 0.83f, -0.02f), _v(0.0f, 0.0f, 0.045f), _v(0.0f,
            0.045f, 0.0f), _v(0.025f, 0.0f, 0.0f), VIII, NIHIL);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 m = (f32)k - 1.0f;
        f32 g = m * 9.0f * GRADUS;

        incola_fabrica_capsam(f->f, INCOLAE_SACCUS, P_CHARTA, P_CHARTA,
            _v(x + 0.02f + m * 0.045f, 1.16f + (k == I ? 0.05f : 0.0f),
                0.24f + m * 0.07f), _v(0.020f, 0.0f, 0.0f), _v(0.0f,
                    0.17f * (f32)cos((f64)g), 0.17f * (f32)sin(
                        (f64)g)), _v(0.0f, -0.12f * (f32)sin((f64)g),
                            0.12f * (f32)cos((f64)g)));
    }
}

interior vacuum
_retinacula (
    Faber* f)
{
    hic_manens constans Punctum VIA[X] = {
        { 34.0f, 1.50f }, { 34.0f, 1.74f }, { 37.0f, 1.96f },
        { 47.0f, 2.11f }, { 70.0f, 2.19f }, { 102.0f, 2.20f },
        { 130.0f, 2.12f }, { 153.0f, 1.94f }, { 180.0f, 1.72f },
        { 206.0f, 1.50f }
    };
    IncolaRegio regio;
            i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < II; k++)
    {
        _lorum(f, VIA, X, k ? -1.0f : 1.0f, 0.036f, k ? 0.046f : 0.036f,
            &regio, P_RETINACULUM);
    }
}

/* taenia obliqua: fronte alta, occipite ima; ala sola in fronte */
interior IncolaAnulus
_taenia (
    constans Faber* f,
               f32  y,
               f32  ultra,
               f32  prorsum)
{
             f32 c = f->p->caput;
             b32 v = _corvus(f->p);
    IncolaAnulus a = _anulus(0.0f, CAPUT_Y + (y + 0.21f) * c, (-0.02f
        + prorsum * 0.5f) * c, ((v ? 0.455f : 0.545f) + ultra) * c
            * f->p->facies, ((v ? 0.43f : 0.44f) + ultra + prorsum
                * 0.5f) * c);

    a.v.y = 0.19f * c;
    redde a;
}

interior vacuum
_umbraculum (
    Faber* f)
{
    IncolaAnulus a[IV];

    a[ZEPHYRUM]  = _taenia(f, 0.03f, 0.0f, 0.0f);
    a[I]         = _taenia(f, 0.03f, 0.03f, 0.0f);
    a[II]        = _taenia(f, -0.03f, 0.03f, 0.0f);
    a[III]       = _taenia(f, -0.03f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_UMBRACULUM, a, IV,
        XVI, -180.0f, 180.0f, NIHIL);
    /* ala convexa: supra, margo, subter */
    a[ZEPHYRUM]  = _taenia(f, 0.05f, 0.01f, 0.0f);
    a[I]         = _taenia(f, 0.02f, 0.09f, 0.18f);
    a[II]        = _taenia(f, -0.07f, 0.13f, 0.32f);
    a[III]       = _taenia(f, -0.02f, 0.01f, 0.0f);
    a[I].v.y     = 0.19f * f->p->caput;
    a[II].v.y    = 0.17f * f->p->caput;
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_UMBRACULUM, a, IV,
        XIV, -84.0f, 84.0f, NIHIL);
}


/* ==================================================
 * Vestes viduae
 * ================================================== */

/* series filorum: columnae alternae longae */
interior vacuum
_fimbriam (
                 Faber* f,
                   s32  articulus,
    constans IncolaAnulus* margo,
                   f32  longitudo,
                   i32  columnae,
                   f32  angulus_a,
                   f32  angulus_b,
           IncolaRegio* regio)
{
    IncolaCancellus c;
                i32 o;
                i32 k;

    c.ordines   = III;
    c.columnae  = columnae;
    per (o = ZEPHYRUM; o < III; o++)
    {
        c.centra[o] = margo->centrum;
        per (k = ZEPHYRUM; k < columnae; k++)
        {
            f32 g = (angulus_a + (angulus_b - angulus_a) * (f32)k
                / (f32)(columnae - I)) * GRADUS;
            f32 y = o == ZEPHYRUM ? 0.03f : o == I ? -longitudo * 0.25f
                : k % II ? -longitudo : -longitudo * 0.30f;

            c.puncta[o][k] = _v(margo->centrum.x + margo->u.x
                * (f32)sin((f64)g), margo->centrum.y + y,
                    margo->centrum.z + margo->v.z * (f32)cos((f64)g));
        }
    }
    incola_fabrica_cancellum(f->f, articulus, P_FIMBRIA, &c, regio);
    per (o = ZEPHYRUM; o < III; o++)
    {
        f32 m = (angulus_a + angulus_b) * 0.5f * GRADUS;

        /* bracchii fimbria tota circumit: intus non spectatur */
        c.centra[o] = _v(CENTRUM_ULTRA * (f32)sin((f64)m),
            margo->centrum.y, CENTRUM_ULTRA * (f32)cos((f64)m));
    }
    si (articulus == INCOLAE_CORPUS)
    {
        incola_fabrica_cancellum(f->f, articulus, P_FIMBRIA, &c,
            regio);
    }
}

/* AMICULUM: tergum corpori haeret, umeri et bracchia propriis
 * tegumentis eiusdem velleris; ita gestus sequitur */
interior vacuum
_amiculum (
    Faber* f)
{
    IncolaAnulus a[VI];
     IncolaRegio regiones[IV];
             i32 k;

    a[ZEPHYRUM]  = _anulus_corporis(f->p, 2.27f, 0.10f);
    a[I]         = _anulus_corporis(f->p, 2.12f, 0.17f);
    a[II]        = _anulus_corporis(f->p, 1.80f, 0.19f);
    a[III]       = _anulus_corporis(f->p, 1.45f, 0.24f);
    a[IV]        = _anulus_corporis(f->p, 1.12f, 0.31f);
    _pannum_utrimque(f, INCOLAE_CORPUS, P_AMICULUM, a, V, 40.0f,
        180.0f);
    _pannum_utrimque(f, INCOLAE_CORPUS, P_AMICULUM, a, V, -40.0f,
        -180.0f);
    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    _fimbriam(f, INCOLAE_CORPUS, &a[IV], 0.30f, XL, 41.0f, 180.0f,
        &regiones[II]);
    _fimbriam(f, INCOLAE_CORPUS, &a[IV], 0.30f, XL, 180.0f, 319.0f,
        &regiones[II]);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = _manus_x(f, k);
        s32 superior = (s32)(k ? INCOLAE_BRACCHIUM_DEXTRUM
            : INCOLAE_BRACCHIUM_SINISTRUM);

        a[ZEPHYRUM]  = _anulus(x, 2.24f, 0.0f, 0.0f, 0.0f);
        a[I]         = _anulus(x, 2.19f, 0.0f, 0.20f, 0.23f);
        a[II]        = _anulus(x, 2.00f, 0.0f, 0.275f, 0.31f);
        a[III]       = _anulus(x, 1.72f, 0.0f, 0.300f, 0.335f);
        a[IV]        = _anulus(x, 1.46f, 0.0f, 0.310f, 0.345f);
        a[V]         = _anulus(x, 1.44f, 0.0f, 0.0f, 0.0f);
        incola_fabrica_anulos(f->f, superior, P_AMICULUM, a, VI, XII,
            -180.0f, 180.0f, &regiones[ZEPHYRUM]);
        a[ZEPHYRUM]  = _anulus(x, 1.60f, 0.0f, 0.27f, 0.30f);
        a[I]         = _anulus(x, 1.48f, 0.0f, 0.315f, 0.35f);
        a[II]        = _anulus(x, 1.22f, 0.02f, 0.335f, 0.37f);
        a[III]       = _anulus(x, 1.24f, 0.02f, 0.22f, 0.24f);
        incola_fabrica_anulos(f->f, superior + I, P_AMICULUM, a, IV,
            XII, -180.0f, 180.0f, &regiones[I]);
        _fimbriam(f, superior + I, &a[II], 0.24f, XXXIII, -180.0f,
            180.0f, &regiones[III]);
    }
}

/* CALAUTICA: anuli per axem frontis et occipitis, facies aperta */
interior vacuum
_calauticam (
    Faber* f)
{
    IncolaAnulus a[VI];
     IncolaRegio regio;
             f32 c = f->p->caput;
             f32 l = c * f->p->facies * (_corvus(f->p) ? 1.0f : 1.14f);
             i32 k;

    hic_manens constans f32 TECTUM[VI][IV] = {
        /* z, rx, ry, y */
        { 0.06f, 0.46f, 0.46f, 0.00f }, { 0.20f, 0.50f, 0.50f, 0.01f },
        { 0.14f, 0.555f, 0.55f, 0.01f }, { -0.14f, 0.56f, 0.56f,
            0.02f },
        { -0.40f, 0.44f, 0.45f, 0.02f }, { -0.55f, 0.0f, 0.0f, 0.02f }
    };

    per (k = ZEPHYRUM; k < VI; k++)
    {
        a[k].centrum  = _caput_locare(f, 0.0f, TECTUM[k][III],
            TECTUM[k][ZEPHYRUM]);
        a[k].u       = _v(TECTUM[k][I] * l, 0.0f, 0.0f);
        a[k].v       = _v(0.0f, TECTUM[k][II] * c, 0.0f);
        a[k].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_FOCALE, a, VI, XVIII,
        -180.0f, 180.0f, NIHIL);
    /* velum a vertice in cervicem */
    a[ZEPHYRUM]  = _anulus(0.0f, CAPUT_Y + 0.57f * c, -0.16f * c, 0.16f
        * l, 0.16f * c);
    a[I]         = _anulus(0.0f, CAPUT_Y + 0.44f * c, -0.14f * c, 0.46f
        * l, 0.42f * c);
    a[II]        = _anulus(0.0f, CAPUT_Y + 0.16f * c, -0.12f * c, 0.60f
        * l, 0.50f * c);
    a[III]       = _anulus(0.0f, CAPUT_Y - 0.18f * c, -0.12f * c, 0.64f
        * l, 0.53f * c);
    a[IV]        = _anulus(0.0f, CAPUT_Y - 0.50f * c, -0.14f * c, 0.76f
        * l, 0.62f * c);
    _pannum_utrimque(f, INCOLAE_PILLEUS, P_VELUM, a, V, 84.0f, 276.0f);
    /* nodulus */
    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 g = (f32)k * 90.0f * GRADUS;
        f32 r = k == IV ? 0.0f : 0.07f;

        incola_fabrica_globum(f->f, INCOLAE_PILLEUS, P_AMICULUM,
            _caput_locare(f, r * (f32)sin((f64)g), k == IV ? 0.64f
                : 0.60f, -0.13f + r * (f32)cos((f64)g)), _v(0.075f * c,
                    0.0f, 0.0f), _v(0.0f, 0.06f * c, 0.0f), _v(0.0f,
                        0.0f, 0.075f * c), VI, &regio);
    }
    /* taenia sub mento ligata */
    _nodum(f, P_FOCALE, _in_corpore(f->p, 24.0f, 2.13f, 0.11f));
}

interior vacuum
_fibulam (
    Faber* f)
{
    StereometriaVector m = _in_corpore(f->p, 0.0f, 2.10f, 0.10f);

    incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_AES, m, _v(0.082f,
        0.0f, 0.0f), _v(0.0f, 0.098f, 0.0f), _v(0.0f, 0.0f, 0.025f), X,
        NIHIL);
    m.z += 0.018f;
    incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_GEMMA, m, _v(0.055f,
        0.0f, 0.0f), _v(0.0f, 0.070f, 0.0f), _v(0.0f, 0.0f, 0.03f),
        VIII, NIHIL);
}

/* balteus sub pectore */
interior vacuum
_balteum (
    Faber* f)
{
    IncolaAnulus a[IV];

    a[ZEPHYRUM]  = _anulus_corporis(f->p, 1.59f, 0.01f);
    a[I]         = _anulus_corporis(f->p, 1.59f, 0.05f);
    a[II]        = _anulus_corporis(f->p, 1.49f, 0.05f);
    a[III]       = _anulus_corporis(f->p, 1.49f, 0.01f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_BALTEUS, a, IV, XVI,
        -180.0f, 180.0f, NIHIL);
}

/* vitta tenuis per puncta, plana ad frontem */
interior vacuum
_vittam (
                          Faber* f,
                            s32  articulus,
                            i32  genus,
    constans StereometriaVector* puncta,
                            i32  numerus,
                            f32  dimidia)
{
    IncolaAnulus a[INCOLA_ORDINES_MAXIMI];
             i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a[k].centrum  = puncta[k];
        a[k].u        = _v(dimidia, 0.0f, 0.0f);
        a[k].v        = _v(0.0f, 0.0f, 0.014f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f->f, articulus, genus, a, numerus, IV,
        -180.0f, 180.0f, NIHIL);
}

/* punctum ante stolam aut pectus */
interior StereometriaVector
_ante_stolam (
    constans Faber* f,
               f32  angulus,
               f32  y,
               f32  ultra)
{
    IncolaAnulus a = _anulus_stolae(f->p, y, ultra);

    redde _v(a.u.x * (f32)sin((f64)(angulus * GRADUS)), y,
        a.centrum.z + a.v.z * (f32)cos((f64)(angulus * GRADUS)));
}

/* ZONA: lata, ad sinistram nodata; caudae cum stola moventur */
interior vacuum
_zonam (
    Faber* f)
{
    hic_manens constans f32 LONGA[VI] = { 1.55f, 1.44f, 1.28f, 1.10f,
        0.92f, 0.76f };
          IncolaAnulus a[IV];
    StereometriaVector v[VI];
                   i32 cauda;
                   i32 k;

    a[ZEPHYRUM]  = _anulus_corporis(f->p, 1.64f, 0.01f);
    a[I]         = _anulus_corporis(f->p, 1.63f, 0.05f);
    a[II]        = _anulus_corporis(f->p, 1.47f, 0.055f);
    a[III]       = _anulus_corporis(f->p, 1.46f, 0.01f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_ZONA_FUSCA, a, IV,
        XVI, -180.0f, 180.0f, NIHIL);
    incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_ZONA_FUSCA,
        _in_corpore(f->p, 38.0f, 1.55f, 0.08f), _v(0.085f, 0.0f, 0.0f),
        _v(0.0f, 0.095f, 0.0f), _v(0.0f, 0.0f, 0.06f), VIII, NIHIL);
    per (cauda = ZEPHYRUM; cauda < II; cauda++)
    {
        per (k = ZEPHYRUM; k < VI; k++)
        {
            f32 y = cauda ? 1.55f - (1.55f - LONGA[k]) * 0.66f
                : LONGA[k];

            v[k] = _ante_stolam(f, cauda ? 33.0f : 40.0f - (f32)k
                * 1.2f, y, cauda ? 0.075f : 0.05f);
        }
        _vittam(f, INCOLAE_STOLA_ANTERIOR, P_ZONA_FUSCA, v, VI, cauda
            ? 0.075f : 0.095f);
    }
}

/* TAENIA MENSORIA: circa collum, extrema libere pendent */
interior vacuum
_mensoriam (
    Faber* f)
{
    hic_manens constans f32 ALTA[VII] = { 2.24f, 2.12f, 1.96f, 1.78f,
        1.62f, 0.0f, 0.0f };
    StereometriaVector v[VII];
                   i32 latus;
                   i32 k;

    per (latus = ZEPHYRUM; latus < II; latus++)
    {
        f32 s     = latus ? -1.0f : 1.0f;
        f32 imum  = latus ? 1.02f : 1.40f;

        per (k = ZEPHYRUM; k < VII; k++)
        {
            f32 y = k < V ? ALTA[k] : 1.62f - (1.62f - imum) * (f32)(k
                - IV) * 0.5f;
            f32 x = s * (0.30f - 0.05f * (f32)(k < II ? k : II));

            si (y > STOLA_AMPLA_Y)
            {
                v[k] = _in_corpore(f->p, s * (k == ZEPHYRUM ? 56.0f
                    : 36.0f), y, k == ZEPHYRUM ? 0.10f : 0.17f);
            }
            alioquin
            {
                v[k] = _ante_stolam(f, 0.0f, y, 0.09f);
            }
            v[k].x = x + (k > III && latus && k % II ? 0.018f : 0.0f);
        }
        _vittam(f, INCOLAE_SACCUS, P_MENSORIA, v, VII, 0.042f);
    }
}

/* MONILE: bacae in pectore, bulla e funiculo */
interior vacuum
_monile (
    Faber* f)
{
           IncolaRegio regio;
    StereometriaVector v[III];
                   i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    per (k = ZEPHYRUM; k < XV; k++)
    {
        f32 g = ((f32)k - 7.0f) * 6.4f;
        f32 m = g / 45.0f;

        incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_BACA,
            _in_corpore(f->p, g, 2.03f + 0.22f * m * m, 0.075f),
            _v(0.036f, 0.0f, 0.0f), _v(0.0f, 0.036f, 0.0f), _v(0.0f,
                0.0f, 0.036f), VI, &regio);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 s = k ? -1.0f : 1.0f;

        v[ZEPHYRUM]  = _in_corpore(f->p, s * 24.0f, 2.08f, 0.055f);
        v[I]         = _in_corpore(f->p, s * 13.0f, 1.95f, 0.055f);
        v[II]        = _in_corpore(f->p, s * 1.0f, 1.84f, 0.055f);
        _vittam(f, INCOLAE_CORPUS, P_BULLA, v, III, 0.014f);
    }
    incola_fabrica_globum(f->f, INCOLAE_CORPUS, P_BULLA,
        _in_corpore(f->p, 0.0f, 1.80f, 0.065f), _v(0.075f, 0.0f, 0.0f),
        _v(0.0f, 0.080f, 0.0f), _v(0.0f, 0.0f, 0.028f), VIII, NIHIL);
}

/* MITELLA: a fronte ad cervicem, magno nodo sinistrorsum a tergo */
interior vacuum
_mitellam (
    Faber* f)
{
    hic_manens constans f32 TECTUM[VII][V] = {
        /* y, z, rx, radius_z, vy */
        { 0.05f, -0.10f, 0.44f, 0.38f, 0.30f },
        { 0.04f, -0.11f, 0.52f, 0.45f, 0.34f },
        { 0.12f, -0.14f, 0.55f, 0.47f, 0.33f },
        { 0.27f, -0.18f, 0.53f, 0.44f, 0.28f },
        { 0.41f, -0.24f, 0.42f, 0.34f, 0.20f },
        { 0.50f, -0.29f, 0.23f, 0.19f, 0.10f },
        { 0.53f, -0.31f, 0.0f, 0.0f, 0.0f }
    };
    IncolaAnulus a[VII];
     IncolaRegio nodi;
     IncolaRegio flores;
     IncolaRegio folia;
             f32 c = f->p->caput;
             f32 l = c * f->p->facies * (_corvus(f->p) ? 1.0f : 1.17f);
             i32 k;

    per (k = ZEPHYRUM; k < VII; k++)
    {
        a[k] = _anulus(0.0f, CAPUT_Y + TECTUM[k][ZEPHYRUM] * c,
            TECTUM[k][I] * c, TECTUM[k][II] * l, TECTUM[k][III] * c);
        a[k].v.y     = TECTUM[k][IV] * c;
        a[k].dentes  = k > I && k < V ? 0.035f : 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_MITELLA, a, VII,
        XVIII, -180.0f, 180.0f, NIHIL);
    memset(&nodi, ZEPHYRUM, magnitudo(nodi));
    memset(&flores, ZEPHYRUM, magnitudo(flores));
    memset(&folia, ZEPHYRUM, magnitudo(folia));
    /* nodus: medium et quattuor sinus tumidi */
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 g = ((f32)k * 90.0f + 35.0f) * GRADUS;
        f32 r = k == IV ? 0.0f : 0.17f;
        f32 m = k == IV ? 0.12f : k % II ? 0.15f : 0.185f;

        incola_fabrica_globum(f->f, INCOLAE_PILLEUS, P_MITELLA,
            _v((0.27f + r * (f32)cos((f64)g)) * l, CAPUT_Y + (0.02f
                + r * (f32)sin((f64)g)) * c, (k == IV ? -0.76f
                    : -0.67f) * c), _v(m * c, 0.0f, 0.0f), _v(0.0f, m
                        * c, 0.0f), _v(0.0f, 0.0f, 0.12f * c), VIII,
            &nodi);
    }
    /* flores in margine sinistro */
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 g = (6.0f + 11.5f * (f32)k) * GRADUS;
        f32 e = k % II ? 0.07f : 0.0f;
        f32 m = k == ZEPHYRUM || k == VI ? 0.062f : 0.085f;
        StereometriaVector v = _v(0.56f * l * (f32)sin((f64)g), CAPUT_Y
            + (0.13f + e + 0.33f * (f32)cos((f64)g)) * c, (-0.13f - e
                + 0.49f * (f32)cos((f64)g)) * c);

        incola_fabrica_globum(f->f, INCOLAE_PILLEUS, P_FLOS, v, _v(m
            * c, 0.0f, 0.0f), _v(0.0f, m * c, 0.0f), _v(0.0f, 0.0f, m
                * c), VI, &flores);
        v.y -= (k % II ? -0.075f : 0.065f) * c;
        v.x += 0.035f * l;
        incola_fabrica_globum(f->f, INCOLAE_PILLEUS, P_FLORIS_FOLIUM, v,
            _v(0.060f * c, 0.02f * c, 0.0f), _v(0.0f, 0.040f * c, 0.0f),
            _v(0.0f, 0.0f, 0.045f * c), V, &folia);
    }
}

/* quantum bracchium quietum a corpore absit: res gestae vestem non
 * tangant */
interior f32
_gradus_bracchii (
    constans IncolaePraescriptum* p)
{
    si (   p->vestes & INCOLAE_VESTIS_AMPLA
        || p->ornatus & INCOLAE_ORNATUS_SINUS)
    {
        redde 29.0f;
    }
    redde p->laeva || p->dextra || p->vestes & INCOLAE_VESTIS_SACCUS
        ? 23.0f : INCLINATIO_BRACCHII;
}

interior StereometriaQuaternio
_inclinatio_quieta (
    constans IncolaePraescriptum* p,
                             i32  latus)
{
    redde stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), (latus
        ? -1.0f : 1.0f) * _gradus_bracchii(p) * GRADUS);
}


/* ==================================================
 * Vestes raedarii
 * ================================================== */

interior IncolaAnulus
_anulus_paenulae (
    constans IncolaePraescriptum* p,
                             f32  y)
{
    IncolaAnulus a = _anulus_corporis(p, y < 0.95f ? 0.95f : y, 0.05f
        + (2.20f - y) * 0.09f + (y < 1.30f ? (1.30f - y) * 0.16f
            : 0.0f));

    a.centrum.y = y;
    redde a;
}

interior vacuum
_paenulam (
    Faber* f)
{
    IncolaAnulus a[V];
             i32 k;

    a[ZEPHYRUM]  = _anulus_paenulae(f->p, 2.20f);
    a[I]         = _anulus_paenulae(f->p, 2.00f);
    a[II]        = _anulus_paenulae(f->p, 1.70f);
    a[III]       = _anulus_paenulae(f->p, 1.44f);
    a[IV]        = _anulus_paenulae(f->p, 1.22f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_PAENULA, a, V, XVIII,
        -180.0f, 180.0f, NIHIL);
    a[ZEPHYRUM]  = _anulus_paenulae(f->p, 1.27f);
    a[I]         = _anulus_paenulae(f->p, 0.95f);
    a[II]        = _anulus_paenulae(f->p, 0.62f);
    a[III]       = _anulus_paenulae(f->p, 0.30f);
    _pannum_utrimque(f, INCOLAE_STOLA_ANTERIOR, P_PAENULA, a, IV,
        -108.0f, 0.0f);
    _pannum_utrimque(f, INCOLAE_STOLA_ANTERIOR, P_PAENULA, a, IV, 0.0f,
        108.0f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        a[k].u.x -= 0.012f;
        a[k].v.z -= 0.012f;
    }
    _pannum_utrimque(f, INCOLAE_STOLA_POSTERIOR, P_PAENULA, a, IV,
        80.0f, 180.0f);
    _pannum_utrimque(f, INCOLAE_STOLA_POSTERIOR, P_PAENULA, a, IV,
        180.0f, 280.0f);
}

/* pars cucullionis cum bracchio dextro sublevanda: in quiete eadem
 * superficies ac cetera */
interior vacuum
_lacinia (
                 Faber* f,
    constans IncolaAnulus* a,
                   f32  angulus_a,
                   f32  angulus_b)
{
          IncolaCancellus c;
              IncolaRegio regio;
    StereometriaQuaternio q = _inclinatio_quieta(f->p, I);
       StereometriaVector s = _v(-_umerus_x(f->p), UMERUS_Y, 0.0f);
                      f32 m = (angulus_a + angulus_b) * 0.5f * GRADUS;
                      i32 facies;
                      i32 o;
                      i32 k;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    c.ordines   = IV;
    c.columnae  = XIII;
    per (facies = ZEPHYRUM; facies < II; facies++)
    {
        f32 r = facies ? 0.975f : 1.0f;

        per (o = ZEPHYRUM; o < IV; o++)
        {
            StereometriaVector v = facies ? _v(CENTRUM_ULTRA
                * (f32)sin((f64)m), a[o].centrum.y, CENTRUM_ULTRA
                    * (f32)cos((f64)m)) : a[o].centrum;

            c.centra[o] = stereometria_addere(s,
                stereometria_quaternio_revertere(q,
                    stereometria_subtrahere(v, s)));
            per (k = ZEPHYRUM; k < XIII; k++)
            {
                f32 g = (angulus_a + (angulus_b - angulus_a) * (f32)k
                    / 12.0f) * GRADUS;

                v = _v(a[o].u.x * r * (f32)sin((f64)g), a[o].centrum.y,
                    a[o].centrum.z + a[o].v.z * r * (f32)cos((f64)g));
                c.puncta[o][k] = stereometria_addere(s,
                    stereometria_quaternio_revertere(q,
                        stereometria_subtrahere(v, s)));
            }
        }
        incola_fabrica_cancellum(f->f, INCOLAE_BRACCHIUM_DEXTRUM,
            P_CUCULLIO, &c, &regio);
    }
}

/* bracchia tegit usque ad cubitos, ante aperta */
interior vacuum
_cucullionem (
    Faber* f)
{
    IncolaAnulus a[IV];
             f32 g = 0.35f + 0.65f * f->p->ambitus;
             f32 e = _corvus(f->p) ? 0.0f : 0.08f;

    a[ZEPHYRUM]  = _anulus(0.0f, 2.27f, 0.0f, (0.44f + e) * g, (0.40f
        + e) * g);
    a[I]         = _anulus(0.0f, 2.17f, 0.0f, (0.68f + e) * g, (0.52f
        + e) * g);
    a[II]        = _anulus(0.0f, 1.94f, 0.0f, (0.84f + e) * g, (0.62f
        + e) * g);
    a[III]       = _anulus(0.0f, 1.56f, 0.0f, (0.98f + e) * g, (0.76f
        + e) * g);
    _pannum_utrimque(f, INCOLAE_CORPUS, P_CUCULLIO, a, IV, 26.0f,
        180.0f);
    si (f->p->ornatus & INCOLAE_ORNATUS_BUCINA)
    {
        _pannum_utrimque(f, INCOLAE_CORPUS, P_CUCULLIO, a, IV, -26.0f,
            -52.0f);
        _lacinia(f, a, -52.0f, -122.0f);
        _pannum_utrimque(f, INCOLAE_CORPUS, P_CUCULLIO, a, IV, -122.0f,
            -180.0f);
        redde;
    }
    _pannum_utrimque(f, INCOLAE_CORPUS, P_CUCULLIO, a, IV, -26.0f,
        -180.0f);
}

interior vacuum
_involucrum (
    Faber* f)
{
    IncolaAnulus a[V];
             f32 l = _corvus(f->p) ? 1.0f : 1.16f;
             i32 k;

    a[ZEPHYRUM]  = _anulus(0.0f, 2.42f, 0.0f, 0.40f * l, 0.38f * l);
    a[I]         = _anulus(0.0f, 2.45f, 0.0f, 0.50f * l, 0.47f * l);
    a[II]        = _anulus(0.0f, 2.34f, 0.01f, 0.575f * l, 0.54f * l);
    a[III]       = _anulus(0.0f, 2.20f, 0.02f, 0.555f * l, 0.53f * l);
    a[IV]        = _anulus(0.0f, 2.14f, 0.01f, 0.40f * l, 0.38f * l);
    per (k = ZEPHYRUM; k < V; k++)
    {
        /* ante sub rostrum descendit */
        a[k].v.y = -0.05f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_INVOLUCRUM, a, V,
        XVIII, -180.0f, 180.0f, NIHIL);
    /* cuspis pectoralis */
    a[ZEPHYRUM]  = _anulus(0.0f, 2.28f, 0.44f * l, 0.30f, 0.12f);
    a[I]         = _anulus(0.0f, 2.14f, 0.47f * l, 0.26f, 0.12f);
    a[II]        = _anulus(0.0f, 1.99f, 0.48f * l, 0.13f, 0.08f);
    a[III]       = _anulus(0.0f, 1.90f, 0.48f * l, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_INVOLUCRUM, a, IV, X,
        -180.0f, 180.0f, NIHIL);
    /* finis fimbriatus a cervice extans */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        hic_manens constans f32 FINIS[IV][II] = {
            { 0.0f, 0.06f }, { 0.09f, 0.055f }, { 0.12f, 0.08f },
            { 0.27f, 0.13f }
        };
        f32 d = FINIS[k][ZEPHYRUM];
        f32 r = FINIS[k][I];

        a[k].centrum  = _v((0.36f + d * 0.72f) * l, 2.38f + d * 0.45f,
            (-0.36f - d * 0.60f) * l);
        a[k].u       = _v(r * 0.64f, 0.0f, r * 0.77f);
        a[k].v       = _v(-r * 0.3f, r * 0.9f, r * 0.25f);
        a[k].dentes  = k == III ? 0.35f : 0.0f;
    }
    a[IV]          = a[III];
    a[IV].centrum  = a[II].centrum;
    a[IV].u        = _v(0.0f, 0.0f, 0.0f);
    a[IV].v        = a[IV].u;
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_FIMBRIA, a, V, X,
        -180.0f, 180.0f, NIHIL);
}

interior vacuum
_cingulum_raedarii (
    Faber* f)
{
    IncolaAnulus a[IV];
             f32 ultra = 0.05f + (2.20f - 1.44f) * 0.09f + 0.03f;
             i32 k;

    a[ZEPHYRUM]  = _anulus_corporis(f->p, 1.51f, ultra - 0.06f);
    a[I]         = _anulus_corporis(f->p, 1.51f, ultra);
    a[II]        = _anulus_corporis(f->p, 1.37f, ultra + 0.01f);
    a[III]       = _anulus_corporis(f->p, 1.37f, ultra - 0.06f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_CORIUM, a, IV, XVIII,
        -180.0f, 180.0f, NIHIL);
    /* fibula quadrata: margines quattuor */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        StereometriaVector m = _in_corpore(f->p, 0.0f, 1.44f, ultra
            + 0.02f);
        f32 s = k % II ? 1.0f : -1.0f;

        incola_fabrica_capsam(f->f, INCOLAE_CORPUS, P_FERRUM, P_FERRUM,
            k < II ? _v(m.x + s * 0.085f, m.y, m.z) : _v(m.x, m.y + s
                * 0.085f, m.z), _v(k < II ? 0.018f : 0.10f, 0.0f, 0.0f),
            _v(0.0f, k < II ? 0.10f : 0.018f, 0.0f), _v(0.0f, 0.0f,
                0.018f));
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        _capsam_cinguli(f, P_CORIUM, P_MARSUPIUM, k ? 48.0f : 29.0f,
            1.38f, ultra + 0.08f, 0.115f, 0.145f, 0.07f);
    }
}

/* circulus elongatus: funis convolutus */
interior vacuum
_spiram (
                 Faber* f,
    StereometriaVector  m,
                   f32  rx,
                   f32  ry,
           IncolaRegio* regio)
{
    IncolaAnulus a[XIII];
             i32 k;

    per (k = ZEPHYRUM; k < XIII; k++)
    {
        f32 g = (f32)k * 30.0f * GRADUS;
        f32 c = (f32)cos((f64)g);
        f32 n = (f32)sin((f64)g);

        a[k].centrum  = _v(m.x + rx * c, m.y + ry * n, m.z);
        a[k].u        = _v(0.030f * c, 0.030f * n, 0.0f);
        a[k].v        = _v(0.0f, 0.0f, 0.030f);
        a[k].dentes   = 0.0f;
    }
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_UMBELLA, a, XIII, V,
        -180.0f, 180.0f, regio);
}

interior vacuum
_flagellum (
    Faber* f)
{
    StereometriaVector m = _in_corpore(f->p, -31.0f, 1.13f, 0.26f);
          IncolaAnulus a[IV];
           IncolaRegio regio;

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    _spiram(f, m, 0.105f, 0.25f, &regio);
    _spiram(f, _v(m.x + 0.02f, m.y - 0.02f, m.z + 0.045f), 0.075f,
        0.21f,
        &regio);
    _spiram(f, _v(m.x - 0.02f, m.y - 0.03f, m.z - 0.04f), 0.125f, 0.24f,
        &regio);
    /* lorum quo pendet, et finis nodosus */
    incola_fabrica_capsam(f->f, INCOLAE_CORPUS, P_UMBELLA, P_UMBELLA,
        _v(m.x, 1.42f, m.z - 0.02f), _v(0.035f, 0.0f, 0.0f), _v(0.0f,
            0.12f, 0.0f), _v(0.0f, 0.0f, 0.03f));
    a[ZEPHYRUM]  = _anulus(m.x + 0.05f, 0.92f, m.z + 0.02f, 0.022f,
        0.022f);
    a[I]         = _anulus(m.x + 0.06f, 0.76f, m.z + 0.04f, 0.022f,
        0.022f);
    a[II]        = _anulus(m.x + 0.06f, 0.72f, m.z + 0.04f, 0.045f,
        0.045f);
    a[III]       = _anulus(m.x + 0.07f, 0.56f, m.z + 0.05f, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_CORPUS, P_UMBELLA, a, IV, V,
        -180.0f, 180.0f, NIHIL);
}

/* bucina raedaria: longa, gracilis, ore late patente. @u x @v = @axis */
interior vacuum
_tubum (
                 Faber* f,
                   s32  articulus,
    StereometriaVector  origo,
    StereometriaVector  axis,
    StereometriaVector  u,
    StereometriaVector  v,
           IncolaRegio* regio)
{
    hic_manens constans f32 TUBUS[XIII][II] = {
        /* longitudo, radius */
        { 0.0f, 0.0f }, { 0.0f, 0.046f }, { 0.04f, 0.040f },
        { 0.07f, 0.022f }, { 0.52f, 0.030f }, { 0.53f, 0.044f },
        { 0.57f, 0.044f }, { 0.58f, 0.032f }, { 0.98f, 0.044f },
        { 1.12f, 0.066f }, { 1.21f, 0.112f }, { 1.26f, 0.168f },
        { 1.27f, 0.150f }
    };
    IncolaAnulus a[XIV];
             i32 k;

    per (k = ZEPHYRUM; k < XIV; k++)
    {
        f32 d = k < XIII ? TUBUS[k][ZEPHYRUM] : 1.08f;
        f32 r = k < XIII ? TUBUS[k][I] : 0.0f;

        a[k].centrum  = _v(origo.x + axis.x * d, origo.y + axis.y * d,
            origo.z + axis.z * d);
        a[k].u       = stereometria_scalare(u, r);
        a[k].v       = stereometria_scalare(v, r);
        a[k].dentes  = 0.0f;
    }
    incola_fabrica_anulos(f->f, articulus, P_BUCINA, a, XIV, X, -180.0f,
        180.0f, regio);
}

interior StereometriaVector
_bucinae_origo (
    constans IncolaePraescriptum* p)
{
    f32 g = 0.35f + 0.65f * p->ambitus;

    redde _v(0.10f * g, 1.66f, -0.66f * g + (_corvus(p) ? 0.0f
        : -0.07f));
}

/* bis fingitur: a tergo sub cingulo (SACCUS), et in manu dextra cum
 * pugno. Altera semper scalam 0 habet (incola_struere, cyclus "horn") */
interior vacuum
_bucinam (
    Faber* f)
{
           IncolaRegio regio;
    StereometriaVector m = _v(-_umerus_x(f->p), MANUS_Y, 0.07f);

    memset(&regio, ZEPHYRUM, magnitudo(regio));
    _tubum(f, INCOLAE_SACCUS, _bucinae_origo(f->p), _v(BUCINAE_AXIS_X,
        BUCINAE_AXIS_Y, BUCINAE_AXIS_Z), _v(0.0f, 0.0f, 1.0f),
        _v(-0.61f, 0.79f, 0.0f), &regio);
    _tubum(f, INCOLAE_MANUS_DEXTRA, _v(m.x, m.y, m.z
        - INCOLAE_BUCINAE_PREHENSIO), _v(0.0f, 0.0f, 1.0f), _v(1.0f,
            0.0f, 0.0f), _v(0.0f, 1.0f, 0.0f), &regio);
    incola_fabrica_globum(f->f, INCOLAE_MANUS_DEXTRA, P_PILUS, m,
        _v(0.125f, 0.0f, 0.0f), _v(0.0f, 0.135f, 0.0f), _v(0.0f, 0.0f,
            0.115f), VIII, NIHIL);
}

/* calvaria rotunda, ala sursum revoluta */
interior vacuum
_petasum (
    Faber* f)
{
    IncolaAnulus a[VI];
             f32 c = f->p->caput;
             f32 l = c * f->p->facies * (_corvus(f->p) ? 1.0f : 1.16f);
             f32 y = CAPUT_Y + (_corvus(f->p) ? 0.30f : 0.34f) * c;
             f32 z = -0.03f * c;

    a[ZEPHYRUM] = _anulus(0.0f, y - 0.01f * c, z, 0.42f * l,
        0.42f * c);
    a[I] = _anulus(0.0f, y - 0.05f * c, z, 0.57f * l,
        0.60f * c);
    a[II] = _anulus(0.0f, y + 0.05f * c, z, 0.64f * l,
        0.66f * c);
    a[III] = _anulus(0.0f, y + 0.13f * c, z, 0.63f * l,
        0.65f * c);
    a[IV] = _anulus(0.0f, y + 0.04f * c, z, 0.56f * l,
        0.59f * c);
    a[V] = _anulus(0.0f, y + 0.04f * c, z, 0.44f * l,
        0.44f * c);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_PILLEUS, a, VI, XX,
        -180.0f, 180.0f, NIHIL);
    a[ZEPHYRUM]  = _anulus(0.0f, y, z, 0.475f * l, 0.475f * c);
    a[I]         = _anulus(0.0f, y + 0.28f * c, z, 0.480f * l, 0.480f
        * c);
    a[II]        = _anulus(0.0f, y + 0.46f * c, z, 0.410f * l, 0.410f
        * c);
    a[III]  = _anulus(0.0f, y + 0.58f * c, z, 0.25f * l,
        0.25f * c);
    a[IV]   = _anulus(0.0f, y + 0.615f * c, z, 0.0f, 0.0f);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_PILLEUS, a, V, XVIII,
        -180.0f, 180.0f, NIHIL);
    a[ZEPHYRUM]  = _anulus(0.0f, y + 0.15f * c, z, 0.47f * l,
        0.47f * c);
    a[I]         = _anulus(0.0f, y + 0.14f * c, z, 0.495f * l, 0.495f
        * c);
    a[II]        = _anulus(0.0f, y + 0.03f * c, z, 0.495f * l, 0.495f
        * c);
    incola_fabrica_anulos(f->f, INCOLAE_PILLEUS, P_VITTA, a, III, XVIII,
        -180.0f, 180.0f, NIHIL);
}


/* ==================================================
 * Ossa et initium
 * ================================================== */

hic_manens constans character* constans TITULI[INCOLAE_ARTICULI] = {
    "radix", "corpus", "caput", "pilleus", "oculus_sin", "oculus_dex",
    "auris_sin", "auris_dex", "bracchium_sin", "antebracchium_sin",
    "bracchium_dex", "antebracchium_dex", "crus_sin", "crus_dex",
    "cauda", "manus_sin", "manus_dex", "stola_ant", "stola_post",
    "mandibula", "saccus", "pes_sin", "pes_dex"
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
        INCOLAE_CORPUS, INCOLAE_ANTEBRACCHIUM_SINISTRUM,
        INCOLAE_ANTEBRACCHIUM_DEXTRUM, INCOLAE_CORPUS, INCOLAE_CORPUS,
        INCOLAE_CAPUT, INCOLAE_CORPUS, INCOLAE_CRUS_SINISTRUM,
        INCOLAE_CRUS_DEXTRUM
    };
       StereometriaVector loci[INCOLAE_ARTICULI];
    StereometriaQuaternio rotationes[INCOLAE_ARTICULI];
    f32 x = _umerus_x(f->p);
    f32 g = f->p->ambitus;
    f32 l = (_corvus(f->p) ? COXA_CORVI_X : COXA_X) * g;
    f32 i = _gradus_bracchii(f->p) * GRADUS;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)INCOLAE_ARTICULI; k++)
    {
        rotationes[k] = stereometria_quaternio_identitas();
    }
    loci[INCOLAE_RADIX]   = _v(0.0f, 0.0f, 0.0f);
    loci[INCOLAE_CORPUS]  = _v(0.0f, COXA_Y, 0.0f);
    loci[INCOLAE_CAPUT]   = _v(0.0f, COLLUM_Y, 0.0f);
    loci[INCOLAE_PILLEUS]          = _caput_locare(f, 0.0f, 0.36f,
        -0.03f);
    loci[INCOLAE_OCULUS_SINISTER]  = _oculum_locare(f, 1.0f);
    loci[INCOLAE_OCULUS_DEXTER]    = _oculum_locare(f, -1.0f);
    loci[INCOLAE_AURIS_SINISTRA]   = _caput_locare(f, 0.47f, 0.22f,
        -0.04f);
    loci[INCOLAE_AURIS_DEXTRA]     = _caput_locare(f, -0.47f, 0.22f,
        -0.04f);
    loci[INCOLAE_BRACCHIUM_SINISTRUM] = _v(x, UMERUS_Y, 0.0f);
    loci[INCOLAE_ANTEBRACCHIUM_SINISTRUM] = _v(x, CUBITUS_Y, 0.0f);
    loci[INCOLAE_BRACCHIUM_DEXTRUM] = _v(-x, UMERUS_Y, 0.0f);
    loci[INCOLAE_ANTEBRACCHIUM_DEXTRUM] = _v(-x, CUBITUS_Y, 0.0f);
    loci[INCOLAE_CRUS_SINISTRUM] = _v(l, COXA_Y, 0.0f);
    loci[INCOLAE_CRUS_DEXTRUM] = _v(-l, COXA_Y, 0.0f);
    loci[INCOLAE_PES_SINISTER] = _v(l, _talus_y(f->p), 0.0f);
    loci[INCOLAE_PES_DEXTER] = _v(-l, _talus_y(f->p), 0.0f);
    loci[INCOLAE_CAUDA] = _v(0.0f, 0.82f, -0.42f * g);
    loci[INCOLAE_MANUS_SINISTRA] = _v(x, MANUS_Y, 0.07f);
    loci[INCOLAE_MANUS_DEXTRA] = _v(-x, MANUS_Y, 0.07f);
    loci[INCOLAE_STOLA_ANTERIOR] = _v(0.0f, STOLA_Y, 0.0f);
    loci[INCOLAE_STOLA_POSTERIOR] = _v(0.0f, STOLA_Y, 0.0f);
    loci[INCOLAE_MANDIBULA]        = _caput_locare(f, 0.0f, -0.09f,
        0.36f);
    loci[INCOLAE_SACCUS]           = _v(_in_corpore(f->p, 90.0f, 1.24f,
        0.16f).x, 1.24f, -0.10f);
    si (f->p->ornatus & INCOLAE_ORNATUS_MENSORIA)
    {
        loci[INCOLAE_SACCUS] = _v(0.0f, MENSORIAE_Y, MENSORIAE_Z);
    }
    /* manus contra bracchium gyrata: res recta pendet */
    rotationes[INCOLAE_MANUS_SINISTRA] =
        stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), -i);
    rotationes[INCOLAE_MANUS_DEXTRA] =
        stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), i);
    rotationes[INCOLAE_CAPUT] = stereometria_quaternio_ex_axe(_v(1.0f,
        0.0f, 0.0f), f->p->nutus * GRADUS);
    rotationes[INCOLAE_BRACCHIUM_SINISTRUM] =
        stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), i);
    rotationes[INCOLAE_BRACCHIUM_DEXTRUM] =
        stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f), -i);
    si (f->p->ornatus & INCOLAE_ORNATUS_SINUS)
    {
        /* cubiti extra, manus intra paenulam latent */
        per (k = ZEPHYRUM; k < II; k++)
        {
            rotationes[INCOLAE_ANTEBRACCHIUM_SINISTRUM + II * k] =
                stereometria_quaternio_multiplicare(
                    stereometria_quaternio_ex_axe(_v(0.0f, 0.0f, 1.0f),
                        (k ? 54.0f : -54.0f) * GRADUS),
                    stereometria_quaternio_ex_axe(_v(1.0f, 0.0f, 0.0f),
                        -24.0f * GRADUS));
        }
    }
    rotationes[INCOLAE_PILLEUS] =
        f->p->ornatus & INCOLAE_ORNATUS_MITELLA
        ? stereometria_quaternio_identitas()
        : f->p->ornatus & INCOLAE_ORNATUS_PETASUS
        ? stereometria_quaternio_ex_axe(_v(1.0f, 0.0f, 0.0f), -5.0f
            * GRADUS)
        : f->p->vestes
        & (INCOLAE_VESTIS_UMBRACULUM | INCOLAE_VESTIS_CALAUTICA
            | INCOLAE_VESTIS_CUCUPHA)
        ? stereometria_quaternio_identitas()
        : f->p->vestes & INCOLAE_VESTIS_STRAMINEUS
        ? stereometria_quaternio_ex_axe(_v(1.0f, 0.0f, 0.0f), -34.0f
            * GRADUS)
        : f->p->vestes & INCOLAE_VESTIS_MITRA
        ? stereometria_quaternio_ex_axe(_v(1.0f, 0.0f, 0.0f), -30.0f
            * GRADUS)
        : _corvus(f->p)
        ? stereometria_quaternio_ex_axe(_v(1.0f, 0.0f, 0.0f), -11.0f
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
    p->fascia   = 1.0f;
    p->facies   = 1.0f;
    p->aures    = 1.0f;
    p->cauda    = 1.0f;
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
    _tingere(p, INCOLAE_BRACARUM, 92u, 82u, 70u);
    _tingere(p, INCOLAE_COLOBII, 74u, 82u, 62u);
    _tingere(p, INCOLAE_STOLAE, 52u, 52u, 54u);
    _tingere(p, INCOLAE_SAGI_CAMPUS, 160u, 70u, 60u);
    _tingere(p, INCOLAE_SAGI_VIRGAE, 36u, 34u, 36u);
    _tingere(p, INCOLAE_LINTEI, 208u, 198u, 176u);
    _tingere(p, INCOLAE_LACERNAE, 82u, 82u, 70u);
    _tingere(p, INCOLAE_TRITURAE, 176u, 132u, 58u);
    _tingere(p, INCOLAE_PERSPICILLORUM, 108u, 100u, 98u);
    _tingere(p, INCOLAE_AMICULI, 46u, 44u, 48u);
    _tingere(p, INCOLAE_OCULORUM, 214u, 88u, 32u);
    _tingere(p, INCOLAE_AERIS, 186u, 134u, 68u);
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

vacuum
incola_subuculatus (
    IncolaePraescriptum* p)
{
    incola_ordinarius(p);
    p->vestes = INCOLAE_VESTIS_SUBUCULA;
    _tingere(p, INCOLAE_CAMISIAE_CAMPUS, 112u, 110u, 106u);
}

vacuum
incola_pistor (
    IncolaePraescriptum* p)
{
    incola_ordinarius(p);
    p->statura  = 1.02f;
    p->ambitus  = 1.14f;
    p->semen    = CLXIII;
    p->camisia  = INCOLAE_CAMISIA_STRIATA;
    p->vestes   = INCOLAE_VESTIS_FEMORALIA | INCOLAE_VESTIS_LINTEUM
        | INCOLAE_VESTIS_CUCUPHA | INCOLAE_VESTIS_FASCIOLAE;
    _tingere(p, INCOLAE_CAMISIAE_CAMPUS, 222u, 208u, 184u);
    _tingere(p, INCOLAE_CAMISIAE_VIRGAE, 132u, 146u, 164u);
    _tingere(p, INCOLAE_LINTEI, 236u, 230u, 214u);
    _tingere(p, INCOLAE_BRACARUM, 112u, 96u, 80u);
    _tingere(p, INCOLAE_PILLEI, 238u, 232u, 218u);
    _tingere(p, INCOLAE_VITTAE, 214u, 206u, 190u);
}

vacuum
incola_corvus (
    IncolaePraescriptum* p,
                    b32  vestitus)
{
    incola_ordinarius(p);
    p->genus    = INCOLAE_GENUS_CORVUS;
    p->statura  = 1.03f;
    p->semen    = CXXXVII;
    p->rostrum  = 1.18f;
    p->vestes   = ZEPHYRUM;
    p->camisia  = INCOLAE_CAMISIA_NULLA;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 44u, 47u, 62u);
    si (!vestitus)
    {
        redde;
    }
    p->vestes   = INCOLAE_VESTIS_PILEOLUS | INCOLAE_VESTIS_LACERNA
        | INCOLAE_VESTIS_SUDARIUM | INCOLAE_VESTIS_PERA;
    p->camisia  = INCOLAE_CAMISIA_FASCIATA;
    _tingere(p, INCOLAE_CAMISIAE_CAMPUS, 208u, 146u, 58u);
    _tingere(p, INCOLAE_CAMISIAE_VIRGAE, 82u, 58u, 38u);
    _tingere(p, INCOLAE_FOCALIS, 196u, 94u, 52u);
    _tingere(p, INCOLAE_PILLEI, 92u, 88u, 72u);
    _tingere(p, INCOLAE_CORII, 176u, 122u, 66u);
}

vacuum
incola_scriba (
    IncolaePraescriptum* p)
{
    incola_corvus(p, FALSUM);
    p->statura  = 0.97f;
    p->semen    = CLXXIX;
    p->rostrum  = 1.45f;
    p->cauda    = 1.38f;
    p->camisia  = INCOLAE_CAMISIA_STRIATA;
    p->vestes   = INCOLAE_VESTIS_BRACAE_AMPLAE
        | INCOLAE_VESTIS_FASCIOLAE | INCOLAE_VESTIS_RETINACULA
        | INCOLAE_VESTIS_PERSPICILLA | INCOLAE_VESTIS_UMBRACULUM;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 42u, 42u, 48u);
    _tingere(p, INCOLAE_CAMISIAE_CAMPUS, 214u, 148u, 122u);
    _tingere(p, INCOLAE_CAMISIAE_VIRGAE, 92u, 70u, 72u);
    _tingere(p, INCOLAE_PRAECINCTORII, 54u, 60u, 54u);
    _tingere(p, INCOLAE_BRACARUM, 88u, 90u, 76u);
    _tingere(p, INCOLAE_PILLEI, 100u, 104u, 86u);
}

vacuum
incola_diarius (
    IncolaePraescriptum* p)
{
    incola_corvus(p, FALSUM);
    p->statura  = 0.72f;
    p->ambitus  = 0.94f;
    p->caput    = 1.16f;
    p->rostrum  = 1.05f;
    p->cauda    = 0.62f;
    p->semen    = CCXXXIII;
    p->camisia  = INCOLAE_CAMISIA_FASCIATA;
    p->vestes   = INCOLAE_VESTIS_SAGUM | INCOLAE_VESTIS_LAXA
        | INCOLAE_VESTIS_BRACAE_BREVES | INCOLAE_VESTIS_RETINACULA
        | INCOLAE_VESTIS_CUCUPHA | INCOLAE_VESTIS_SACCUS;
    p->dextra   = INCOLAE_RES_DIARIUM;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 42u, 42u, 48u);
    _tingere(p, INCOLAE_OCULORUM, 92u, 62u, 44u);
    _tingere(p, INCOLAE_CAMISIAE_CAMPUS, 208u, 172u, 130u);
    _tingere(p, INCOLAE_CAMISIAE_VIRGAE, 88u, 58u, 46u);
    _tingere(p, INCOLAE_SAGI_CAMPUS, 176u, 118u, 98u);
    _tingere(p, INCOLAE_SAGI_VIRGAE, 58u, 52u, 50u);
    _tingere(p, INCOLAE_LINTEI, 226u, 182u, 146u);
    _tingere(p, INCOLAE_PRAECINCTORII, 142u, 90u, 72u);
    _tingere(p, INCOLAE_CORII, 132u, 96u, 82u);
    _tingere(p, INCOLAE_BRACARUM, 70u, 64u, 60u);
    _tingere(p, INCOLAE_PILLEI, 70u, 64u, 58u);
    _tingere(p, INCOLAE_VITTAE, 222u, 182u, 146u);
}

vacuum
incola_raedarius (
    IncolaePraescriptum* p)
{
    incola_corvus(p, FALSUM);
    p->statura  = 0.98f;
    p->ambitus  = 1.12f;
    p->rostrum  = 1.05f;
    p->semen    = LXXI;
    p->camisia  = INCOLAE_CAMISIA_SIMPLEX;
    p->ornatus  = INCOLAE_ORNATUS_PETASUS | INCOLAE_ORNATUS_PAENULA
        | INCOLAE_ORNATUS_CUCULLIO | INCOLAE_ORNATUS_INVOLUCRUM
        | INCOLAE_ORNATUS_CINGULUM | INCOLAE_ORNATUS_FLAGELLUM
        | INCOLAE_ORNATUS_BUCINA | INCOLAE_ORNATUS_SINUS;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 40u, 39u, 43u);
    _tingere(p, INCOLAE_OCULORUM, 104u, 70u, 50u);
    _tingere(p, INCOLAE_STOLAE, 122u, 101u, 80u);
    _tingere(p, INCOLAE_FOCALIS, 176u, 104u, 94u);
    _tingere(p, INCOLAE_SAGI_VIRGAE, 122u, 62u, 60u);
    _tingere(p, INCOLAE_AMICULI, 172u, 100u, 90u);
    _tingere(p, INCOLAE_CORII, 100u, 64u, 54u);
    _tingere(p, INCOLAE_PILLEI, 48u, 47u, 48u);
    _tingere(p, INCOLAE_VITTAE, 72u, 69u, 68u);
}

vacuum
incola_vidua (
    IncolaePraescriptum* p)
{
    incola_corvus(p, FALSUM);
    p->statura  = 0.93f;
    p->semen    = CCXI;
    p->rostrum  = 1.30f;
    p->camisia  = INCOLAE_CAMISIA_SIMPLEX;
    p->vestes   = INCOLAE_VESTIS_STOLA | INCOLAE_VESTIS_AMPLA
        | INCOLAE_VESTIS_SAGUM | INCOLAE_VESTIS_AMICULUM
        | INCOLAE_VESTIS_CALAUTICA | INCOLAE_VESTIS_FIBULA
        | INCOLAE_VESTIS_PERSPICILLA | INCOLAE_VESTIS_CALCEI;
    p->laeva    = INCOLAE_RES_UMBELLA;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 44u, 42u, 46u);
    _tingere(p, INCOLAE_STOLAE, 164u, 108u, 110u);
    _tingere(p, INCOLAE_SAGI_CAMPUS, 226u, 188u, 156u);
    _tingere(p, INCOLAE_SAGI_VIRGAE, 212u, 172u, 140u);
    _tingere(p, INCOLAE_FOCALIS, 44u, 42u, 46u);
    _tingere(p, INCOLAE_OCREARUM, 46u, 42u, 44u);
    _tingere(p, INCOLAE_PERSPICILLORUM, 150u, 92u, 62u);
}

vacuum
incola_sarcinatrix (
    IncolaePraescriptum* p)
{
    incola_corvus(p, FALSUM);
    p->statura  = 0.95f;
    p->ambitus  = 0.94f;
    p->semen    = 307u;
    p->rostrum  = 1.15f;
    p->camisia  = INCOLAE_CAMISIA_SIMPLEX;
    p->vestes   = INCOLAE_VESTIS_STOLA | INCOLAE_VESTIS_AMPLA
        | INCOLAE_VESTIS_SAGUM;
    p->ornatus  = INCOLAE_ORNATUS_TUNICULA | INCOLAE_ORNATUS_MITELLA
        | INCOLAE_ORNATUS_ZONA | INCOLAE_ORNATUS_MENSORIA
        | INCOLAE_ORNATUS_MONILE;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 40u, 39u, 42u);
    _tingere(p, INCOLAE_OCULORUM, 84u, 56u, 44u);
    _tingere(p, INCOLAE_STOLAE, 172u, 108u, 102u);
    _tingere(p, INCOLAE_CORII, 74u, 56u, 48u);
}

vacuum
incola_olitrix (
    IncolaePraescriptum* p)
{
    incola_ordinarius(p);
    p->statura  = 0.95f;
    p->ambitus  = 0.92f;
    p->facies   = 0.88f;
    p->aures    = 1.35f;
    p->nutus    = 9.0f;
    p->semen    = LXXXIII;
    p->vestes   = INCOLAE_VESTIS_STOLA | INCOLAE_VESTIS_SAGUM
        | INCOLAE_VESTIS_LINTEUM | INCOLAE_VESTIS_MITRA
        | INCOLAE_VESTIS_CALCEI;
    p->laeva   = INCOLAE_RES_CORBIS;
    p->dextra  = INCOLAE_RES_CAROTAE;
    _tingere(p, INCOLAE_PILUS_OBSCURUS, 46u, 43u, 44u);
    _tingere(p, INCOLAE_PILUS_CLARUS, 188u, 174u, 154u);
    _tingere(p, INCOLAE_PILLEI, 212u, 200u, 176u);
    _tingere(p, INCOLAE_OCREARUM, 78u, 66u, 54u);
}

nomen structura {
    constans character* titulus;
                   f32  statura;
                   f32  ambitus;
                   f32  caput;
                   f32  rostrum;
                   f32  fascia;
                   i32  vestes;
                   i32  camisia;
} Oppidanus;

nomen structura {
    i32 oppidanus;
    i32 color;
    i32 rgb;       /* 0xRRGGBB */
} Tinctura;

hic_manens constans Oppidanus OPPIDANI[INCOLAE_OPPIDANI] = {
    { "mercator", 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, INCOLAE_VESTIS_PILLEUS
        | INCOLAE_VESTIS_PRAECINCTORIUM | INCOLAE_VESTIS_MARSUPIA
        | INCOLAE_VESTIS_FOCALE, INCOLAE_CAMISIA_VIRGATA },
    { "agricola", 1.04f, 1.05f, 0.98f, 1.05f, 1.0f,
        INCOLAE_VESTIS_STRAMINEUS | INCOLAE_VESTIS_BRACAE
        | INCOLAE_VESTIS_OCREAE, INCOLAE_CAMISIA_VIRGATA },
    { "puer", 0.66f, 0.92f, 1.20f, 0.78f, 1.15f,
        INCOLAE_VESTIS_BRACAE, INCOLAE_CAMISIA_LINEATA },
    { "pistor", 0.94f, 1.18f, 1.0f, 0.90f, 1.2f,
        INCOLAE_VESTIS_PILEOLUS | INCOLAE_VESTIS_PRAECINCTORIUM
        | INCOLAE_VESTIS_FEMORALIA, INCOLAE_CAMISIA_SIMPLEX },
    { "faber", 1.12f, 1.10f, 0.94f, 1.0f, 0.75f,
        INCOLAE_VESTIS_PRAECINCTORIUM | INCOLAE_VESTIS_FEMORALIA
        | INCOLAE_VESTIS_MARSUPIA | INCOLAE_VESTIS_OCREAE,
        INCOLAE_CAMISIA_SIMPLEX },
    { "molitor", 1.0f, 1.14f, 1.0f, 1.05f, 1.0f,
        INCOLAE_VESTIS_COLOBIUM | INCOLAE_VESTIS_FEMORALIA
        | INCOLAE_VESTIS_PILEOLUS, INCOLAE_CAMISIA_VIRGATA },
    { "senex", 0.90f, 0.94f, 1.04f, 1.12f, 1.3f,
        INCOLAE_VESTIS_COLOBIUM | INCOLAE_VESTIS_FEMORALIA
        | INCOLAE_VESTIS_FOCALE, INCOLAE_CAMISIA_SIMPLEX },
    { "hortulana", 0.92f, 0.96f, 1.02f, 0.92f, 0.9f,
        INCOLAE_VESTIS_STRAMINEUS | INCOLAE_VESTIS_PRAECINCTORIUM
        | INCOLAE_VESTIS_OCREAE | INCOLAE_VESTIS_FEMORALIA,
        INCOLAE_CAMISIA_LINEATA },
    { "piscator", 1.05f, 0.92f, 0.97f, 1.10f, 0.85f,
        INCOLAE_VESTIS_BRACAE | INCOLAE_VESTIS_OCREAE
        | INCOLAE_VESTIS_PILEOLUS, INCOLAE_CAMISIA_LINEATA },
    { "tabellarius", 0.98f, 0.88f, 1.0f, 1.0f, 1.0f,
        INCOLAE_VESTIS_PILLEUS | INCOLAE_VESTIS_COLOBIUM
        | INCOLAE_VESTIS_FEMORALIA | INCOLAE_VESTIS_FOCALE
        | INCOLAE_VESTIS_OCREAE, INCOLAE_CAMISIA_SIMPLEX }
};

/* tantum quae ab ordinariis differunt */
hic_manens constans Tinctura TINCTURAE[] = {
    { I, INCOLAE_CAMISIAE_CAMPUS, 0xE8D4B4 },
    { I, INCOLAE_CAMISIAE_VIRGAE, 0x92463E },
    { I, INCOLAE_PRAECINCTORII, 0x526276 },
    { I, INCOLAE_PILLEI, 0xCEAA6A }, { I, INCOLAE_VITTAE, 0x703A2A },
    { II, INCOLAE_CAMISIAE_CAMPUS, 0xDCD0B4 },
    { II, INCOLAE_CAMISIAE_VIRGAE, 0x4E7078 },
    { II, INCOLAE_PRAECINCTORII, 0x7A5A3C },
    { III, INCOLAE_CAMISIAE_CAMPUS, 0xC4B49A },
    { III, INCOLAE_PRAECINCTORII, 0xC8BEA8 },
    { III, INCOLAE_PILLEI, 0xD2C8B4 },
    { III, INCOLAE_PILUS_OBSCURUS, 0x3E322E },
    { IV, INCOLAE_CAMISIAE_CAMPUS, 0x7C3E34 },
    { IV, INCOLAE_PRAECINCTORII, 0x5A3E2A },
    { IV, INCOLAE_BRACARUM, 0x40444C },
    { V, INCOLAE_CAMISIAE_CAMPUS, 0xDCD2BC },
    { V, INCOLAE_CAMISIAE_VIRGAE, 0x5C7494 },
    { V, INCOLAE_COLOBII, 0x8A6A3A }, { V, INCOLAE_PILLEI, 0x7C6C54 },
    { VI, INCOLAE_PILUS_OBSCURUS, 0x6A6A70 },
    { VI, INCOLAE_PILUS_CLARUS, 0xE6E2DA },
    { VI, INCOLAE_CAMISIAE_CAMPUS, 0xDCD6C6 },
    { VI, INCOLAE_COLOBII, 0x5A3440 },
    { VI, INCOLAE_FOCALIS, 0x2E4454 },
    { VII, INCOLAE_PILUS_OBSCURUS, 0x5C3A28 },
    { VII, INCOLAE_CAMISIAE_CAMPUS, 0xE0D4BC },
    { VII, INCOLAE_CAMISIAE_VIRGAE, 0xA8743C },
    { VII, INCOLAE_PRAECINCTORII, 0x506442 },
    { VII, INCOLAE_BRACARUM, 0x6E5C48 },
    { VII, INCOLAE_PILLEI, 0xD8BC84 },
    { VII, INCOLAE_VITTAE, 0x50683E },
    { VII, INCOLAE_OCREARUM, 0x4A5A3C },
    { VIII, INCOLAE_CAMISIAE_CAMPUS, 0xDAD6CA },
    { VIII, INCOLAE_CAMISIAE_VIRGAE, 0x2E405C },
    { VIII, INCOLAE_PRAECINCTORII, 0xA88838 },
    { VIII, INCOLAE_PILLEI, 0x2E3E54 },
    { VIII, INCOLAE_OCREARUM, 0xA08434 },
    { IX, INCOLAE_CAMISIAE_CAMPUS, 0xD6CEBC },
    { IX, INCOLAE_COLOBII, 0x2E4462 },
    { IX, INCOLAE_BRACARUM, 0x4C4E58 },
    { IX, INCOLAE_PILLEI, 0x34465E }, { IX, INCOLAE_VITTAE, 0xA8823C },
    { IX, INCOLAE_FOCALIS, 0x8C3A2E }
};

constans character*
incola_oppidanus (
    IncolaePraescriptum* p,
                    i32  index)
{
    constans Oppidanus* o;
                   i32  k;

    si (index >= INCOLAE_OPPIDANI)
    {
        redde NIHIL;
    }
    o = &OPPIDANI[index];
    incola_ordinarius(p);
    p->statura  = o->statura;
    p->ambitus  = o->ambitus;
    p->caput    = o->caput;
    p->rostrum  = o->rostrum;
    p->fascia   = o->fascia;
    p->vestes   = o->vestes;
    p->camisia  = o->camisia;
    p->semen    = index * XIII + I;
    per (k = ZEPHYRUM; k < (i32)(magnitudo(TINCTURAE)
        / magnitudo(TINCTURAE[ZEPHYRUM])); k++)
    {
        constans Tinctura* t = &TINCTURAE[k];

        si (t->oppidanus == index)
        {
            _tingere(p, t->color, t->rgb >> XVI, (t->rgb >> VIII)
                & CCLV, t->rgb & CCLV);
        }
    }
    redde o->titulus;
}

Statua*
incola_struere (
    constans IncolaePraescriptum* p,
                         Piscina* piscina)
{
         Statua* statua;
          Faber  f;
    IncolaRegio  regiones[X];
            i32  k;

    f.p = p;
    f.f = incola_fabrica_parvam_creare(piscina, _pingere, p);
    si (!f.f)
    {
        redde NIHIL;
    }
    _ossa(&f);
    si (_corvus(p))
    {
        _caput_corvi(&f);
    }
    alioquin
    {
        _caput(&f);
    }
    _truncum(&f);
    si (   p->vestes & INCOLAE_VESTIS_STOLA || p->ornatus
        & INCOLAE_ORNATUS_PAENULA)
    {
        /* cauda sub stola latet */
    }
    alioquin si (_corvus(p))
    {
        _caudam_corvi(&f);
    }
    alioquin
    {
        _caudam(&f);
    }
    memset(regiones, ZEPHYRUM, magnitudo(regiones));
    per (k = ZEPHYRUM; k < II; k++)
    {
        _bracchium(&f, k, regiones);
        _crus(&f, k, regiones + IV);
    }
    si (   p->camisia != INCOLAE_CAMISIA_NULLA && !(p->vestes
        & INCOLAE_VESTIS_LACERNA))
    {
        _collare(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_SUDARIUM)
    {
        _sudarium(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_LACERNA)
    {
        _lacernam(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_PERA)
    {
        _peram(&f);
    }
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
    si (p->vestes & (INCOLAE_VESTIS_BRACAE | INCOLAE_VESTIS_FEMORALIA
        | INCOLAE_VESTIS_SUBUCULA))
    {
        _bracas(&f, regiones + VIII);
    }
    si (p->vestes & INCOLAE_VESTIS_COLOBIUM)
    {
        _colobium(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_PILEOLUS)
    {
        _pileolum(&f);
    }
    si (p->vestes & (INCOLAE_VESTIS_PILLEUS
        | INCOLAE_VESTIS_STRAMINEUS))
    {
        _pilleum(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_STOLA)
    {
        _stolam(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_LINTEUM)
    {
        _linteum(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_SAGUM)
    {
        _sagum(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_MITRA)
    {
        _mitram(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_BRACAE_AMPLAE)
    {
        _bracas_amplas(&f, regiones + VIII);
    }
    si (p->vestes & INCOLAE_VESTIS_BRACAE_BREVES)
    {
        _bracas_breves(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_CUCUPHA)
    {
        _cucupham(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_SACCUS)
    {
        _saccum(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_RETINACULA)
    {
        _retinacula(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_PERSPICILLA)
    {
        _perspicilla(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_UMBRACULUM)
    {
        _umbraculum(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_ZONA)
    {
        _zonam(&f);
    }
    alioquin si (p->vestes & INCOLAE_VESTIS_AMPLA)
    {
        _balteum(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_AMICULUM)
    {
        _amiculum(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_CALAUTICA)
    {
        _calauticam(&f);
    }
    si (p->vestes & INCOLAE_VESTIS_FIBULA)
    {
        _fibulam(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_PAENULA)
    {
        _paenulam(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_CUCULLIO)
    {
        _cucullionem(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_INVOLUCRUM)
    {
        _involucrum(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_CINGULUM)
    {
        _cingulum_raedarii(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_FLAGELLUM)
    {
        _flagellum(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_BUCINA)
    {
        _bucinam(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_PETASUS)
    {
        _petasum(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_MITELLA)
    {
        _mitellam(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_MONILE)
    {
        _monile(&f);
    }
    si (p->ornatus & INCOLAE_ORNATUS_MENSORIA)
    {
        _mensoriam(&f);
    }
    _rem_ponere(&f, ZEPHYRUM, p->laeva);
    _rem_ponere(&f, I, p->dextra);
    statua = incola_fabrica_finire(f.f, SCALA_MUNDI * p->statura);
    si (statua && p->ornatus & INCOLAE_ORNATUS_BUCINA)
    {
        /* bucina in manu latet donec cyclus "horn" eam ostendat */
        statua->nodi[INCOLAE_MANUS_DEXTRA].scala = _v(0.0f, 0.0f, 0.0f);
    }
    redde statua;
}

vacuum
incola_mensurae (
    constans IncolaePraescriptum* p,
                 IncolaeMensurae* m)
{
    m->scala  = SCALA_MUNDI * p->statura;
    m->crus   = (COXA_Y - _talus_y(p)) * m->scala;
    m->os     = _corvus(p) ? _v(0.0f, CAPUT_Y - 0.13f * p->caput, (0.4f
        + 0.60f * p->rostrum) * p->caput) : _v(0.0f, CAPUT_Y - 0.17f
            * p->caput, 0.86f * p->caput);
    m->bucinae_origo  = _bucinae_origo(p);
    m->bucinae_axis   = _v(BUCINAE_AXIS_X, BUCINAE_AXIS_Y,
        BUCINAE_AXIS_Z);
}
