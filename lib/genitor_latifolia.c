/* genitor_latifolia.c - fagus, fraxinus, tilia: vide
 * genitor_latifolia.h */
#include "genitor_latifolia.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* parametra omnium specierum eodem ordine */
enumeratio {
    PAR_AETAS = 0,
    PAR_APERTURA,
    PAR_ALTITUDO,
    PAR_CRASSITUDO,
    PAR_COMA_LATITUDO,
    PAR_RAMI,
    PAR_RAMI_ANGULUS,
    PAR_FOLIA_DENSITAS,
    PAR_FOLIA_MAGNITUDO,
    PAR_TABULATA,
    PAR_TRUNCI,
    PAR_HIEMS_FOLIA,
    PARAMETRA
};

#define PARAMETRA_COMMUNIA(rami, angulus, densitas, tabulata, trunci, \
    hiems) { \
    { "aetas", "age (sapling 0 .. old 1)", 0.0f, 1.0f, 0.6f, 0.05f }, \
    { "apertura", "openness (forest 0 .. field 1)", 0.0f, 1.0f, \
        0.4f, 0.05f }, \
    { "altitudo", "height scale", 0.7f, 1.4f, 1.0f, 0.05f }, \
    { "crassitudo", "trunk scale", 0.7f, 1.5f, 1.0f, 0.05f }, \
    { "coma_latitudo", "crown width scale", 0.6f, 1.5f, 1.0f, \
        0.05f }, \
    { "rami", "branches", 6.0f, 24.0f, rami, 1.0f }, \
    { "rami_angulus", "branch angle (up 20 .. level 90)", 20.0f, \
        90.0f, angulus, 1.0f }, \
    { "folia_densitas", "leaf density", 0.5f, 2.0f, densitas, 0.1f }, \
    { "folia_magnitudo", "leaf clump size", 0.5f, 1.8f, 1.0f, \
        0.05f }, \
    { "tabulata", "flat leaf layers (round 0 .. flat 1)", 0.0f, \
        1.0f, tabulata, 0.05f }, \
    { "trunci", "trunks", 1.0f, 5.0f, trunci, 1.0f }, \
    { "hiems_folia", "leaves kept in winter", 0.0f, 1.0f, hiems, \
        0.05f } \
}

hic_manens constans GenitorParametrum PARAMETRA_FAGI[PARAMETRA]
    = PARAMETRA_COMMUNIA(20.0f, 70.0f, 1.3f, 0.45f, 1.0f, 0.5f);
hic_manens constans GenitorParametrum PARAMETRA_FRAXINI[PARAMETRA]
    = PARAMETRA_COMMUNIA(16.0f, 44.0f, 1.0f, 0.05f, 1.0f, 0.0f);
hic_manens constans GenitorParametrum PARAMETRA_TILIAE[PARAMETRA]
    = PARAMETRA_COMMUNIA(16.0f, 52.0f, 1.0f, 0.05f, 2.0f, 0.0f);
hic_manens constans GenitorParametrum PARAMETRA_CORYLI[PARAMETRA]
    = PARAMETRA_COMMUNIA(12.0f, 34.0f, 0.8f, 0.0f, 5.0f, 0.0f);
hic_manens constans GenitorParametrum PARAMETRA_CASTANEA[PARAMETRA]
    = PARAMETRA_COMMUNIA(18.0f, 62.0f, 1.2f, 0.25f, 1.0f, 0.0f);
hic_manens constans GenitorParametrum PARAMETRA_ILEX[PARAMETRA]
    = PARAMETRA_COMMUNIA(18.0f, 54.0f, 1.4f, 0.0f, 1.0f, 0.0f);
hic_manens constans GenitorParametrum PARAMETRA_PINEA[PARAMETRA]
    = PARAMETRA_COMMUNIA(18.0f, 66.0f, 1.6f, 0.45f, 1.0f, 0.0f);
hic_manens constans GenitorParametrum PARAMETRA_GENISTA[PARAMETRA]
    = PARAMETRA_COMMUNIA(12.0f, 26.0f, 0.9f, 0.0f, 5.0f, 0.0f);

#define TRUNCI_PARTES     VII
#define TRUNCI_LATERA     VII
#define RAMI_PARTES       III
#define TEXTURA_LATITUDO  LXIV
#define TEXTURA_ALTITUDO  CCLVI
#define TEXTURA_UNITATES  6.0f
#define PI_NUMERUS        3.14159265f

/* rivi fortuitorum: structura a tempore anni non pendet */
#define RIVUS_STRUCTURAE  CLI
#define RIVUS_CORTICIS    CLII
#define RIVUS_LAPSUS      CLIII

enumeratio {
    CORTEX_LEVIS = 0,     /* fagus: rugae planae, maculae pallidae */
    CORTEX_RHOMBI,        /* fraxinus: sulci obliqui decussati */
    CORTEX_FISSUS         /* tilia: costae longae angustae */
};

nomen structura {
    /* altitudo iuvenis et incrementum; radius idem */
    f32 altitudo;
    f32 incrementum;
    f32 radius;
    f32 radii_incrementum;
    /* ubi coma incipiat, pars altitudinis: silvae, campi */
    f32 initium[II];
    /* radius comae, pars altitudinis: silvae, campi */
    f32 latitudo[II];
    f32 forma;            /* latissima: 0 supra medium .. 1 infra */
    b32 oppositi;         /* rami bini ex eodem nodo */
    i32 cortex;           /* CORTEX_* */
    f32 cortex_color[III];
    /* ver, aestas, autumnus, hiems */
    f32 exteriora[IV][III];
    f32 interiora[IV][III];
    f32 magnitudo_folii[IV];
    f32 lapsa[IV];
} Species;

hic_manens constans Species FAGUS = {
    5.0f, 14.5f, 0.10f, 0.58f,
    { 0.24f, 0.12f }, { 0.27f, 0.40f }, 0.55f,
    FALSUM, CORTEX_LEVIS, { 164.0f, 166.0f, 162.0f },
    { { 170.0f, 208.0f, 96.0f },  { 98.0f, 150.0f, 62.0f },
      { 212.0f, 152.0f, 58.0f },  { 218.0f, 172.0f, 122.0f } },
    { { 144.0f, 188.0f, 80.0f },  { 70.0f, 120.0f, 52.0f },
      { 184.0f, 116.0f, 48.0f },  { 200.0f, 150.0f, 102.0f } },
    { 0.80f, 1.0f, 0.95f, 0.58f }, { 0.05f, 0.0f, 0.15f, 1.0f }
};

hic_manens constans Species FRAXINUS = {
    6.0f, 17.0f, 0.10f, 0.50f,
    { 0.46f, 0.28f }, { 0.20f, 0.31f }, 0.15f,
    VERUM, CORTEX_RHOMBI, { 142.0f, 136.0f, 126.0f },
    { { 160.0f, 196.0f, 96.0f },  { 102.0f, 152.0f, 74.0f },
      { 150.0f, 82.0f, 92.0f },   { 120.0f, 100.0f, 80.0f } },
    { { 138.0f, 178.0f, 82.0f },  { 78.0f, 126.0f, 62.0f },
      { 214.0f, 172.0f, 72.0f },  { 110.0f, 92.0f, 74.0f } },
    { 0.60f, 1.0f, 0.90f, 0.0f }, { 0.20f, 0.0f, 0.35f, 1.0f }
};

hic_manens constans Species TILIA = {
    5.5f, 14.5f, 0.10f, 0.46f,
    { 0.30f, 0.16f }, { 0.25f, 0.36f }, 0.35f,
    FALSUM, CORTEX_FISSUS, { 128.0f, 120.0f, 108.0f },
    { { 164.0f, 206.0f, 100.0f }, { 84.0f, 142.0f, 66.0f },
      { 228.0f, 204.0f, 88.0f },  { 130.0f, 110.0f, 70.0f } },
    { { 140.0f, 186.0f, 84.0f },  { 60.0f, 114.0f, 54.0f },
      { 200.0f, 178.0f, 76.0f },  { 120.0f, 100.0f, 64.0f } },
    { 0.75f, 1.08f, 1.0f, 0.0f }, { 0.08f, 0.0f, 0.22f, 1.0f }
};

hic_manens constans Species CORYLUS = {
    1.5f, 2.4f, 0.035f, 0.05f,
    { 0.10f, 0.05f }, { 0.50f, 0.58f }, 0.65f,
    FALSUM, CORTEX_LEVIS, { 138.0f, 112.0f, 84.0f },
    { { 168.0f, 204.0f, 92.0f },  { 104.0f, 156.0f, 70.0f },
      { 224.0f, 190.0f, 78.0f },  { 130.0f, 110.0f, 70.0f } },
    { { 142.0f, 184.0f, 78.0f },  { 76.0f, 128.0f, 58.0f },
      { 198.0f, 158.0f, 66.0f },  { 120.0f, 100.0f, 64.0f } },
    { 0.70f, 1.0f, 0.92f, 0.0f }, { 0.08f, 0.0f, 0.25f, 1.0f }
};

hic_manens constans Species CASTANEA = {
    4.5f, 12.5f, 0.12f, 0.75f,
    { 0.34f, 0.16f }, { 0.36f, 0.52f }, 0.45f,
    FALSUM, CORTEX_FISSUS, { 116.0f, 98.0f, 80.0f },
    { { 172.0f, 204.0f, 86.0f },  { 96.0f, 148.0f, 58.0f },
      { 222.0f, 172.0f, 66.0f },  { 130.0f, 104.0f, 66.0f } },
    { { 146.0f, 182.0f, 74.0f },  { 68.0f, 118.0f, 48.0f },
      { 190.0f, 130.0f, 54.0f },  { 118.0f, 92.0f, 58.0f } },
    { 0.75f, 1.12f, 1.02f, 0.0f }, { 0.05f, 0.0f, 0.25f, 1.0f }
};

hic_manens constans Species ILEX = {
    3.0f, 7.5f, 0.10f, 0.42f,
    { 0.28f, 0.14f }, { 0.44f, 0.54f }, 0.55f,
    FALSUM, CORTEX_FISSUS, { 92.0f, 84.0f, 74.0f },
    { { 140.0f, 154.0f, 98.0f },  { 88.0f, 112.0f, 72.0f },
      { 82.0f, 106.0f, 70.0f },   { 80.0f, 102.0f, 72.0f } },
    { { 78.0f, 98.0f, 62.0f },    { 54.0f, 78.0f, 52.0f },
      { 52.0f, 74.0f, 50.0f },    { 52.0f, 72.0f, 54.0f } },
    { 1.05f, 1.05f, 1.05f, 1.02f }, { 0.0f, 0.0f, 0.0f, 0.0f }
};

hic_manens constans Species PINEA = {
    3.5f, 13.0f, 0.10f, 0.40f,
    { 0.72f, 0.62f }, { 0.34f, 0.46f }, 1.0f,
    FALSUM, CORTEX_FISSUS, { 158.0f, 108.0f, 78.0f },
    { { 112.0f, 152.0f, 74.0f },  { 88.0f, 134.0f, 66.0f },
      { 86.0f, 126.0f, 64.0f },   { 80.0f, 116.0f, 66.0f } },
    { { 66.0f, 104.0f, 54.0f },   { 52.0f, 90.0f, 48.0f },
      { 50.0f, 86.0f, 48.0f },    { 48.0f, 80.0f, 50.0f } },
    { 1.0f, 1.0f, 1.0f, 1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f }
};

hic_manens constans Species GENISTA = {
    0.9f, 1.3f, 0.02f, 0.03f,
    { 0.12f, 0.08f }, { 0.44f, 0.50f }, 0.10f,
    FALSUM, CORTEX_LEVIS, { 104.0f, 128.0f, 62.0f },
    { { 246.0f, 210.0f, 48.0f },  { 130.0f, 158.0f, 72.0f },
      { 122.0f, 146.0f, 70.0f },  { 112.0f, 134.0f, 70.0f } },
    { { 226.0f, 184.0f, 40.0f },  { 98.0f, 130.0f, 58.0f },
      { 94.0f, 122.0f, 56.0f },   { 90.0f, 112.0f, 58.0f } },
    { 0.8f, 0.6f, 0.55f, 0.45f }, { 0.0f, 0.0f, 0.0f, 0.0f }
};

/* folia hieme retenta: tantum infra hanc partem comae (iuvenis tota) */
#define RETENTA_SUMMA  0.45f

nomen structura {
    StereometriaVector pes;
    StereometriaVector latus;     /* curvaturae */
    StereometriaVector nutus;     /* per unitatem altitudinis */
                   f32 altitudo;
                   f32 radius;
                   f32 curva;
} Truncus;

nomen structura {
    f32 initium;
    f32 altitudo;
    f32 radius;
    f32 forma;
} Coma;

nomen structura {
      StatuaStructor* structor;
                 s32  cortex;
                 s32  virgae;
                 s32  exteriora;
                 s32  interiora;
                 f32  magnitudo_folii;
                 f32  lapsa;
                 f32  retenta;       /* hieme: sors sub qua manent */
                 f32  retenta_summa; /* altitudo comae ubi desinunt */
                 f32  planities;     /* scala erecta glebae */
                Sors  figura;
                Sors  lapsus;
} Opus;

interior f32
_miscere (
    f32 a,
    f32 b,
    f32 pondus)
{
    redde a + (b - a) * pondus;
}

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

interior StereometriaVector
_trunci_punctum (
    constans Truncus* t,
                 f32  pars)
{
    f32 curva = t->curva * (f32)sin((f64)(PI_NUMERUS * pars));
    f32 supra = t->altitudo * pars;

    redde stereometria_vector(
        t->pes.x + t->latus.x * curva + t->nutus.x * supra,
        t->pes.y + supra,
        t->pes.z + t->latus.z * curva + t->nutus.z * supra);
}

interior f32
_trunci_radius (
    constans Truncus* t,
                 f32  pars)
{
    redde t->radius * (0.06f
        + 0.94f * (f32)pow((f64)(1.0f - pars), 1.1)
        + 0.40f * (f32)exp((f64)(-pars * t->altitudo / 0.6f)));
}

/* LINEA COMAE: radius (0 .. 1) in altitudine t comae (0 imum, 1 apex);
 * forma: 0 supra medium latissima, 1 infra */
interior f32
_lineae_radius (
    f32 t,
    f32 forma)
{
    f32 medium = 0.58f - 0.30f * forma;
    f32 u;

    si (t >= 1.0f)
    {
        redde 0.0f;
    }
    t = t < 0.0f ? 0.0f : t;
    si (t < medium)
    {
        u = t / medium;
        redde 0.45f + 0.55f * (f32)sin((f64)(0.5f * PI_NUMERUS * u));
    }
    u = (t - medium) / (1.0f - medium);
    redde (f32)sqrt((f64)(1.0f - u * u * u));
}

interior vacuum
_mensurare (
              constans Species* s,
       constans GenitorPetitio* petitio,
      GenitorLatifoliaMensurae* mensurae)
{
    constans f32* v;
             f32  aetas;
             f32  apertura;

    si (!petitio || !mensurae)
    {
        redde;
    }
    v         = petitio->valores;
    aetas     = v[PAR_AETAS];
    apertura  = v[PAR_APERTURA];
    mensurae->altitudo = (s->altitudo + s->incrementum
        * (f32)pow((f64)aetas, 0.8)) * (1.0f - 0.20f * apertura)
        * v[PAR_ALTITUDO];
    mensurae->radius_trunci = (s->radius + s->radii_incrementum
        * (f32)pow((f64)aetas, 1.3)) * (1.0f + 0.30f * apertura)
        * v[PAR_CRASSITUDO];
    si (v[PAR_TRUNCI] >= 1.5f)
    {
        /* fasciculus truncorum tenuiorum circa pedem communem */
        mensurae->radius_trunci *= 1.45f;
    }
    mensurae->coma_initium = mensurae->altitudo
        * _miscere(s->initium[ZEPHYRUM] * (0.6f + 0.5f * aetas),
            s->initium[I], apertura);
    mensurae->coma_radius = mensurae->altitudo
        * _miscere(s->latitudo[ZEPHYRUM], s->latitudo[I], apertura)
        * v[PAR_COMA_LATITUDO];
}


/* ==================================================
 * Cortex
 * ================================================== */

interior vacuum
_pixelum (
            Imago* imago,
              s32  x,
              s32  y,
     constans f32* color,
              f32  lux)
{
     i8* p = imago->pixela + ((memoriae_index)y * imago->latitudo
         + (memoriae_index)x) * IV;
    i32 c;

    per (c = ZEPHYRUM; c < III; c++)
    {
        f32 valor = color[c] * lux + 0.5f;

        p[c] = (i8)(valor < 0.0f ? 0.0f
            : (valor > 255.0f ? 255.0f : valor));
    }
    p[III] = (i8)255;
}

/* distantia in circulo latitudinis texturae */
interior f32
_circuli_distantia (
    f32 a,
    f32 b,
    f32 circulus)
{
    f32 d = (f32)fmod((f64)(a - b), (f64)circulus);

    d = d < 0.0f ? -d : d;
    redde d > 0.5f * circulus ? circulus - d : d;
}

#define MACULAE  XIV

/* textura circum truncum et per altitudinem sine sutura */
interior b32
_corticem_pingere (
               Imago* imago,
    constans Species* s,
                 f32  aetas,
                 i32  semen,
             Piscina* piscina)
{
    Sors sors;
     f32 maculae[MACULAE][IV];
     f32 costae[TEXTURA_LATITUDO];
     f32 latus = (f32)TEXTURA_LATITUDO;
     f32 altum = (f32)TEXTURA_ALTITUDO;
     s32 x;
     s32 y;
     i32 k;

    imago->latitudo = TEXTURA_LATITUDO;
    imago->altitudo = TEXTURA_ALTITUDO;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)TEXTURA_LATITUDO * TEXTURA_ALTITUDO * IV);
    si (!imago->pixela)
    {
        redde FALSUM;
    }
    sors_seminare(&sors, (i64)semen, (i64)RIVUS_CORTICIS);
    per (k = ZEPHYRUM; k < MACULAE; k++)
    {
        maculae[k][ZEPHYRUM]  = _inter(&sors, 0.0f, latus);
        maculae[k][I]         = _inter(&sors, 0.0f, altum);
        maculae[k][II]        = _inter(&sors, 5.0f, 13.0f);
        maculae[k][III]       = _inter(&sors, -0.10f, 0.13f);
    }
    per (k = ZEPHYRUM; k < TEXTURA_LATITUDO; k++)
    {
        costae[k] = _inter(&sors, -0.06f, 0.06f);
    }
    per (y = ZEPHYRUM; y < (s32)TEXTURA_ALTITUDO; y++)
    {
        f32 ruga   = _inter(&sors, 0.0f, 1.0f);
        f32 gyrus  = 2.0f * PI_NUMERUS * (f32)y / altum;

        per (x = ZEPHYRUM; x < (s32)TEXTURA_LATITUDO; x++)
        {
            f32 lux = 1.0f + _inter(&sors, -0.025f, 0.025f);

            si (s->cortex == CORTEX_LEVIS)
            {
                /* maculae lichenum latae; rugae planae tenues */
                per (k = ZEPHYRUM; k < MACULAE; k++)
                {
                    f32 dx  = _circuli_distantia((f32)x,
                        maculae[k][ZEPHYRUM], latus)
                        / maculae[k][II];
                    f32 dy  = _circuli_distantia((f32)y,
                        maculae[k][I], altum) / (1.6f * maculae[k][II]);
                    f32 d   = dx * dx + dy * dy;

                    lux += d < 1.0f ? maculae[k][III] : 0.0f;
                }
                si (   ruga > 0.93f
                    && (x + y * VII) % XVI < (s32)(VI + (i32)(ruga
                        * 60.0f) % VI))
                {
                    lux -= 0.12f + 0.08f * aetas;
                }
            }
            alioquin si (s->cortex == CORTEX_RHOMBI)
            {
                /* sulci obliqui duo ordines: rhombi alti */
                f32 flexus = 2.0f * (f32)sin((f64)(3.0f * gyrus))
                    + 1.5f * (f32)sin((f64)(7.0f * gyrus));
                f32 a  = _circuli_distantia((f32)x + flexus
                    + (f32)y * 0.25f, 0.0f, 16.0f);
                f32 b  = _circuli_distantia((f32)x + flexus
                    - (f32)y * 0.25f, 8.0f, 16.0f);
                f32 d         = a < b ? a : b;
                f32 profunda  = 0.20f + 0.32f * aetas;

                lux += costae[x];
                lux += d < 1.2f ? -profunda : (d < 2.4f
                    ? 0.10f * aetas : 0.0f);
            }
            alioquin
            {
                /* costae longae: sulci fere erecti, paulum undantes */
                f32 flexus = 1.6f * (f32)sin((f64)(2.0f * gyrus
                    + (f32)(x / VIII)));
                f32 d = _circuli_distantia((f32)x + flexus, 0.0f,
                    5.333333f);

                lux += costae[(i32)x / III];
                lux += d < 0.9f ? -0.16f - 0.24f * aetas
                    : (d < 1.8f ? 0.06f : 0.0f);
            }
            _pixelum(imago, x, y, s->cortex_color, lux);
        }
    }
    redde VERUM;
}


/* ==================================================
 * Rami et folia
 * ================================================== */

/* gleba: fortuita SEMPER trahuntur (arbor eadem omni tempore) */
interior vacuum
_glebam_foliorum (
                  Opus* o,
    StereometriaVector  centrum,
                   f32  mensura,
                   f32  planities,
                   b32  exterior,
                   b32  in_ramo)
{
    f32 m      = mensura * _inter(&o->figura, 0.8f, 1.2f);
    b32 versa  = sors_f32(&o->figura) < 0.25f;
    i32 semen  = (i32)sors_intra(&o->figura, 1000000);
    f32 fatum  = sors_f32(&o->lapsus);
    b32 manet   = fatum >= o->lapsa || (in_ramo
        && fatum < o->retenta && centrum.y < o->retenta_summa);

    m *= o->magnitudo_folii;
    si (m < 0.05f || !manet)
    {
        redde;
    }
    exterior = versa ? !exterior : exterior;
    statua_structor_gleba(o->structor,
        exterior ? o->exteriora : o->interiora, centrum,
        stereometria_vector(m, m * planities, m), 0.5f, semen);
}

/* directionem circa axem erectum vertere */
interior StereometriaVector
_gyrare (
    StereometriaVector v,
                   f32 angulus)
{
    f32 cosinus  = (f32)cos((f64)angulus);
    f32 sinus    = (f32)sin((f64)angulus);

    redde stereometria_vector(v.x * cosinus - v.z * sinus, v.y,
        v.x * sinus + v.z * cosinus);
}

/* ramus: ad lineam comae; surculi alterni in eodem plano utrimque
 * exeunt, gleba in quoque apice */
interior vacuum
_ramum_struere (
                  Opus* o,
         constans Coma* coma,
    StereometriaVector  origo,
    StereometriaVector  directio,
                   f32  radius,
                   f32  arcus,
                   f32  gleba,
                   i32  surculi)
{
    StereometriaVector puncta[RAMI_PARTES + I];
                   f32 foras = (f32)sqrt((f64)(directio.x * directio.x
                       + directio.z * directio.z));
                   f32 longitudo  = 0.0f;
                   f32 passus     = coma->radius / 16.0f;
                   f32 gradus;
                   i32 k;

    per (k = ZEPHYRUM; k < LXIV; k++)
    {
        f32 t = (origo.y + longitudo * directio.y - coma->initium)
            / coma->altitudo;

        si (   t >= 0.97f
            || longitudo * foras >= 0.95f * coma->radius
                * _lineae_radius(t, coma->forma))
        {
            frange;
        }
        longitudo += passus;
    }
    longitudo *= _inter(&o->figura, 0.82f, 1.08f);
    longitudo = longitudo < 2.0f * passus ? 2.0f * passus : longitudo;
    gradus = longitudo / (f32)RAMI_PARTES;
    puncta[ZEPHYRUM] = origo;
    per (k = ZEPHYRUM; k < RAMI_PARTES; k++)
    {
        f32 pars_a = (f32)k / (f32)RAMI_PARTES;
        f32 pars_b = (f32)(k + I) / (f32)RAMI_PARTES;

        puncta[k + I] = stereometria_addere(puncta[k],
            stereometria_scalare(directio, gradus));
        statua_structor_tubus(o->structor,
            k == ZEPHYRUM ? o->cortex : o->virgae, puncta[k],
            radius * (1.0f - 0.8f * pars_a), puncta[k + I],
            radius * (1.0f - 0.8f * pars_b), IV,
            (f32)k * gradus / TEXTURA_UNITATES,
            (f32)(k + I) * gradus / TEXTURA_UNITATES, FALSUM);
        directio.y  += arcus;
        directio    = stereometria_normalizare(directio);
    }
    _glebam_foliorum(o, puncta[RAMI_PARTES], gleba * 1.05f,
        o->planities, VERUM, VERUM);
    _glebam_foliorum(o, stereometria_miscere(puncta[I], puncta[II],
        0.6f), gleba * 0.95f, o->planities, FALSUM, VERUM);
    per (k = ZEPHYRUM; k < surculi; k++)
    {
        f32 pars   = 0.30f + 0.55f * ((f32)k + 0.5f) / (f32)surculi;
        f32 locus  = pars * (f32)RAMI_PARTES;
        i32 nodus  = (i32)locus;
        f32 angulus  = ((k & I) ? 1.0f : -1.0f)
            * _inter(&o->figura, 0.65f, 1.0f);
        f32 longa    = longitudo * (1.05f - pars)
            * _inter(&o->figura, 0.65f, 0.95f);
        StereometriaVector d;
        StereometriaVector a;
        StereometriaVector b;

        nodus = nodus >= RAMI_PARTES ? RAMI_PARTES - I : nodus;
        a  = stereometria_miscere(puncta[nodus], puncta[nodus + I],
            locus - (f32)nodus);
        d  = _gyrare(stereometria_normalizare(stereometria_subtrahere(
            puncta[nodus + I], puncta[nodus])), angulus);
        b  = stereometria_addere(a, stereometria_scalare(d, longa));
        statua_structor_tubus(o->structor, o->virgae, a,
            radius * 0.36f, b, radius * 0.08f, III, 0.0f, 1.0f,
            FALSUM);
        _glebam_foliorum(o, b, gleba * 0.92f, o->planities,
            (k & I) == ZEPHYRUM, VERUM);
    }
}

interior s32
_materiam_temporis (
    StatuaStructor* structor,
      constans f32  colores[IV][III],
      constans f32* pondera)
{
    f32 color[III];
    s32 materia;
    i32 c;
    i32 k;

    per (c = ZEPHYRUM; c < III; c++)
    {
        color[c] = 0.0f;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            color[c] += colores[k][c] * pondera[k];
        }
    }
    materia = statua_structor_materia(structor, color[ZEPHYRUM],
        color[I], color[II], FALSUM);
    (vacuum)statua_structor_materiam_ventilare(structor, materia,
        1.0f, 1.0f);
    redde materia;
}

interior vacuum
_truncum_struere (
                Opus* o,
    constans Truncus* t)
{
    i32 k;

    per (k = ZEPHYRUM; k < TRUNCI_PARTES; k++)
    {
        f32 p0 = (f32)k / (f32)TRUNCI_PARTES;
        f32 p1 = (f32)(k + I) / (f32)TRUNCI_PARTES;

        /* pars ima brevis: radices dilatatae solum prope humum */
        p0 = p0 * p0 * 0.6f + p0 * 0.4f;
        p1 = p1 * p1 * 0.6f + p1 * 0.4f;
        statua_structor_tubus(o->structor, o->cortex,
            _trunci_punctum(t, p0), _trunci_radius(t, p0),
            _trunci_punctum(t, p1), _trunci_radius(t, p1),
            TRUNCI_LATERA, p0 * t->altitudo / TEXTURA_UNITATES,
            p1 * t->altitudo / TEXTURA_UNITATES,
            k == TRUNCI_PARTES - I);
    }
}

/* truncus unus cum ramis suis et nucleo comae */
interior vacuum
_caulem_vestire (
                Opus* o,
    constans Species* s,
    constans Truncus* t,
       constans Coma* coma,
        constans f32* v,
                 i32  rami,
                 f32  gleba)
{
    f32 gyrus      = _inter(&o->figura, 0.0f, 2.0f * PI_NUMERUS);
    i32 per_nodum  = s->oppositi ? II : I;
    i32 nodi       = (rami + per_nodum - I) / per_nodum;
    i32 surculi    = (i32)(3.0f * v[PAR_FOLIA_DENSITAS] + 0.5f);
    i32 k;

    surculi = surculi < I ? I : surculi;
    per (k = ZEPHYRUM; k < nodi; k++)
    {
        f32 locus   = 0.02f + 0.88f * ((f32)k
            + _inter(&o->figura, 0.0f, 0.5f)) / (f32)nodi;
        f32 altum  = coma->initium + locus * coma->altitudo;
        f32 pars   = (altum - t->pes.y) / t->altitudo;
        f32 versus = gyrus + (f32)k * (s->oppositi
            ? 0.5f * PI_NUMERUS : 2.39996f)
            + _inter(&o->figura, -0.3f, 0.3f);
        i32 r;

        /* coma altissima (pinea) supra truncum exstat: rami summi ex
         * apice eius oriuntur */
        pars = pars > 1.0f ? 1.0f : pars;
        per (r = ZEPHYRUM; r < per_nodum; r++)
        {
            f32 a = versus + (f32)r * PI_NUMERUS;
            /* superiores rectiores */
            f32 angulus = (v[PAR_RAMI_ANGULUS] * (1.0f - 0.45f * locus)
                + _inter(&o->figura, -6.0f, 6.0f))
                * PI_NUMERUS / 180.0f;
            f32 radius = _trunci_radius(t, pars) * 0.46f;

            radius = radius < 0.035f ? 0.035f : radius;
            _ramum_struere(o, coma, _trunci_punctum(t, pars),
                stereometria_vector(
                    (f32)cos((f64)a) * (f32)sin((f64)angulus),
                    (f32)cos((f64)angulus),
                    (f32)sin((f64)a) * (f32)sin((f64)angulus)),
                radius, 0.02f + 0.08f * locus, gleba, surculi);
        }
        /* nucleus: coma circa truncum non pellucet */
        si (k % II == I)
        {
            f32 latus = coma->radius * 0.5f
                * _lineae_radius(locus, coma->forma);

            _glebam_foliorum(o, _trunci_punctum(t, pars),
                latus < 0.45f ? 0.45f : latus,
                0.5f + 0.4f * o->planities, FALSUM, FALSUM);
        }
    }
    {
        StereometriaVector apex = _trunci_punctum(t, 1.0f);

        _glebam_foliorum(o, apex, gleba * 1.1f, 0.8f, VERUM, FALSUM);
    }
}

interior Statua*
_gignere (
           constans Species* s,
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
                constans f32* v = petitio->valores;
    GenitorLatifoliaMensurae  mensurae;
                        Opus  o;
                       Imago  cortex;
                     Truncus  t;
                        Coma  coma;
                         f32  pondera[IV];
                         f32  aetas   = v[PAR_AETAS];
                         i32  trunci  = (i32)(v[PAR_TRUNCI] + 0.5f);
                         i32  rami;
                         f32  gleba;
                         f32  gyrus;
                         i32  k;

    memset(&o, ZEPHYRUM, magnitudo(o));
    _mensurare(s, petitio, &mensurae);
    trunci      = trunci < I ? I : trunci;
    o.structor  = statua_structor_creare(piscina);
    si (   !o.structor || !_corticem_pingere(&cortex, s, aetas,
        petitio->semen, piscina))
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        o.magnitudo_folii  += s->magnitudo_folii[k] * pondera[k];
        o.lapsa            += s->lapsa[k] * pondera[k];
    }
    /* iuvenis folia sicca ubique retinet, vetus in ramis imis */
    o.retenta = pondera[III] * v[PAR_HIEMS_FOLIA]
        * (1.2f - 0.6f * aetas);
    o.retenta_summa = mensurae.altitudo * (aetas < 0.35f ? 1.0f
        : RETENTA_SUMMA + mensurae.coma_initium / mensurae.altitudo
            * 0.5f);
    o.planities  = _miscere(0.85f, 0.30f, v[PAR_TABULATA]);
    o.cortex     = statua_structor_materia_texturae(o.structor,
        &cortex);
    o.virgae     = statua_structor_materia(o.structor,
        s->cortex_color[ZEPHYRUM] * 0.72f, s->cortex_color[I] * 0.70f,
        s->cortex_color[II] * 0.68f, FALSUM);
    (vacuum)statua_structor_materiam_ventilare(o.structor, o.cortex,
        1.0f, 0.0f);
    (vacuum)statua_structor_materiam_ventilare(o.structor, o.virgae,
        1.0f, 0.0f);
    o.exteriora  = _materiam_temporis(o.structor, s->exteriora,
        pondera);
    o.interiora  = _materiam_temporis(o.structor, s->interiora,
        pondera);
    sors_seminare(&o.figura, (i64)petitio->semen,
        (i64)RIVUS_STRUCTURAE);
    sors_seminare(&o.lapsus, (i64)petitio->semen, (i64)RIVUS_LAPSUS);

    coma.initium   = mensurae.coma_initium;
    coma.altitudo  = mensurae.altitudo - mensurae.coma_initium;
    coma.forma     = s->forma;
    coma.radius    = mensurae.coma_radius
        * (trunci > I ? 0.78f : 1.0f);
    rami   = (i32)(v[PAR_RAMI] * (0.55f + 0.45f * aetas)
        * (trunci > I ? 0.62f : 1.0f) + 0.5f);
    rami   = rami < IV ? IV : rami;
    gleba  = coma.radius * 0.27f;
    gleba  = (gleba < 0.5f ? 0.5f : gleba) * v[PAR_FOLIA_MAGNITUDO]
        * (1.0f + 0.25f * v[PAR_TABULATA]);

    gyrus = _inter(&o.figura, 0.0f, 2.0f * PI_NUMERUS);
    per (k = ZEPHYRUM; k < trunci; k++)
    {
        f32 versus = gyrus + 2.0f * PI_NUMERUS * (f32)k / (f32)trunci
            + _inter(&o.figura, -0.3f, 0.3f);
        f32 c = (f32)cos((f64)versus);
        f32 z = (f32)sin((f64)versus);
        f32 scala    = trunci > I
            ? _inter(&o.figura, 0.82f, 1.0f) : 1.0f;
        f32 radius   = mensurae.radius_trunci
            * (trunci > I ? 0.5f : 1.0f);
        f32 spatium  = trunci > I ? radius * 0.9f : 0.0f;
        f32 nutus    = trunci > I ? _inter(&o.figura, 0.07f, 0.13f)
            : 0.0f;
        Coma sua     = coma;

        memset(&t, ZEPHYRUM, magnitudo(t));
        t.pes       = stereometria_vector(c * spatium, -0.3f,
            z * spatium);
        t.latus     = stereometria_vector(-z, 0.0f, c);
        t.nutus     = stereometria_vector(c * nutus, 0.0f, z * nutus);
        t.altitudo  = (mensurae.altitudo * 0.94f + 0.3f) * scala;
        t.radius    = radius * scala;
        t.curva     = mensurae.altitudo * 0.02f
            * _inter(&o.figura, -1.0f, 1.0f);
        sua.altitudo = (coma.initium + coma.altitudo) * scala
            - coma.initium;
        _truncum_struere(&o, &t);
        _caulem_vestire(&o, s, &t, &sua, v, rami, gleba);
    }
    redde statua_structor_finire(o.structor);
}


/* ==================================================
 * Genitores
 * ================================================== */

interior Statua*
_fagum_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&FAGUS, petitio, piscina);
}

interior Statua*
_fraxinum_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&FRAXINUS, petitio, piscina);
}

interior Statua*
_tiliam_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&TILIA, petitio, piscina);
}

interior Statua*
_corylum_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&CORYLUS, petitio, piscina);
}

interior Statua*
_castanea_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&CASTANEA, petitio, piscina);
}

interior Statua*
_ilex_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&ILEX, petitio, piscina);
}

interior Statua*
_pinea_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&PINEA, petitio, piscina);
}

interior Statua*
_genista_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    redde _gignere(&GENISTA, petitio, piscina);
}

vacuum
genitor_fagus_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae)
{
    _mensurare(&FAGUS, petitio, mensurae);
}

vacuum
genitor_fraxinus_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae)
{
    _mensurare(&FRAXINUS, petitio, mensurae);
}

vacuum
genitor_tilia_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae)
{
    _mensurare(&TILIA, petitio, mensurae);
}

vacuum
genitor_castanea_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae)
{
    _mensurare(&CASTANEA, petitio, mensurae);
}

vacuum
genitor_ilex_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae)
{
    _mensurare(&ILEX, petitio, mensurae);
}

vacuum
genitor_pinea_mensurae (
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae)
{
    _mensurare(&PINEA, petitio, mensurae);
}

constans Genitor*
genitor_fagus (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "fagus", "American beech", PARAMETRA_FAGI, PARAMETRA,
        _fagum_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_fraxinus (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "fraxinus", "white ash", PARAMETRA_FRAXINI, PARAMETRA,
        _fraxinum_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_tilia (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "tilia", "American basswood", PARAMETRA_TILIAE, PARAMETRA,
        _tiliam_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_corylus (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "corylus", "hazel (shrub)", PARAMETRA_CORYLI, PARAMETRA,
        _corylum_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_castanea (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "castanea", "sweet chestnut", PARAMETRA_CASTANEA, PARAMETRA,
        _castanea_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_ilex (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "ilex", "holm oak (evergreen)", PARAMETRA_ILEX, PARAMETRA,
        _ilex_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_pinea (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "pinea", "umbrella pine", PARAMETRA_PINEA, PARAMETRA,
        _pinea_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}

constans Genitor*
genitor_genista (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "genista", "broom (yellow in spring)", PARAMETRA_GENISTA,
            PARAMETRA,
        _genista_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}
