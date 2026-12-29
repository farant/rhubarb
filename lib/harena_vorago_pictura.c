/* harena_vorago_pictura.c - vide harena_vorago_pictura.h */

#include "harena_vorago_pictura.h"
#include "fauces_pictura.h"
#include "harena_lateris_formae.h"
#include "partes_faber.h"
#include "partes_hypogei.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI              3.14159265f
#define VARII           III       /* colores eiusdem rei */
#define LATERA          XVI
#define DEMISSIO        1.2f      /* murus anterior: ne quid tegat */
#define PLICAE          0.09f     /* lintei */
#define SEQUELA         4.0f      /* oculus foramen sequitur */
#define ULTIMUM_VISUM   (-9.0f)   /* radii infra: tenebrae */

/* oculus: mensa, camera */
#define OCULI_CAMPUS    34.0f

nomen structura {
    f32 y;
    f32 z;
    f32 distantia;                /* secundum solum */
    f32 inclinatio;
    f32 sequela;                  /* pars viae foraminis */
} Conspectus;

hic_manens constans Conspectus CONSPECTUS[II] = {
    { HARENA_MENSAE_ALTA, HARENA_MENSAE_Z + 0.1f, 3.9f, 50.0f, 0.25f },
    { 0.0f, 0.3f, 11.4f, 55.0f, 0.07f }
};

hic_manens constans FaucesStratum LAPIS[] = {
    { 0.0f, 120.0f, 132.0f, 140.0f }, { 0.08f, 88.0f, 100.0f, 110.0f },
    { 0.4f, 66.0f, 78.0f, 90.0f }, { 0.8f, 48.0f, 58.0f, 70.0f },
    { 1.3f, 30.0f, 38.0f, 48.0f }, { 1.9f, 14.0f, 18.0f, 25.0f },
    { 2.5f, 4.0f, 5.0f, 8.0f }, { 3.4f, 0.0f, 0.0f, 0.0f },
    { 8.0f, 0.0f, 0.0f, 0.0f }
};
hic_manens constans FaucesStratum LINTEUM[] = {
    { 0.0f, 226.0f, 206.0f, 172.0f }, { 0.07f, 150.0f, 98.0f, 58.0f },
    { 0.4f, 112.0f, 70.0f, 42.0f }, { 0.9f, 70.0f, 43.0f, 30.0f },
    { 1.6f, 38.0f, 24.0f, 20.0f }, { 2.6f, 14.0f, 10.0f, 11.0f },
    { 3.8f, 3.0f, 2.0f, 4.0f }, { 8.0f, 0.0f, 0.0f, 0.0f }
};

/* status quem oculus vidit */
nomen structura {
          CorporaSitus situs[II][HARENA_VORAGO_RES];
                   b32 adest[II][HARENA_VORAGO_RES];
    StereometriaVector foramen;
                   f32 radius;
                   f32 recessus;       /* 0 mensa .. 1 camera */
                   f32 oculus_x;
                   f32 oculus_z;
} Visus;

structura HarenaVoragoPictura {
                  Piscina* piscina;
              HarenaForma  res[HARENA_RES_FORMAE][VARII];
              HarenaForma  mensa_aperta;    /* cum foramen in ea est */
              HarenaForma  solum;
              HarenaForma  murus_longus;
              HarenaForma  murus_latus;
              HarenaForma  angulus;
              HarenaForma  tenebrae;
              HarenaForma  lucernae;
              HarenaForma  putei[II];
    constans HarenaVorago* v;
                    Visus  prior;
                    Visus  nunc;
                      f32  pars;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior b32
_formare (
             Piscina* piscina,
     constans Statua* statua,
         HarenaForma* forma)
{
    si (!statua)
    {
        redde FALSUM;
    }
    forma->statua    = statua;
    forma->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}


/* ==================================================
 * Res in mensa
 * ================================================== */

interior PartesColor
_ex_tabula (
             PartesFaber* f,
            constans f32  colores[VARII][III],
                     i32  varietas,
                     f32  variatio)
{
    constans f32* c = colores[varietas % VARII];

    redde partes_color(f, c[ZEPHYRUM], c[I], c[II], variatio);
}

/* anuli circa axem rei, color unus */
interior vacuum
_tornare (
              PartesFaber* f,
              PartesColor  color,
    constans PartesAnulus* anuli,
                      i32  anulorum)
{
    partes_tornus(f, color, color, 0.0f, 0.0f, anuli, anulorum, LATERA,
        0.0f);
}

interior vacuum
_nummum_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus ANULI[] = {
        { 0.0f, 0.36f }, { 0.11f, 0.36f }, { 0.13f, 0.3f }
    };
    PartesColor aurum = partes_color(f, 246.0f, 196.0f, 70.0f, 0.05f);
    PartesColor umbra = partes_color(f, 196.0f, 138.0f, 40.0f, 0.04f);

    _tornare(f, aurum, ANULI, III);
    partes_lapis(f, umbra, 0.0f, 0.125f, 0.0f, 0.12f, 0.02f, 0.3f);
}

interior vacuum
_pomum_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 214.0f, 52.0f, 44.0f }, { 150.0f, 186.0f, 60.0f },
        { 232.0f, 142.0f, 48.0f }
    };
    hic_manens constans PartesAnulus ANULI[] = {
        { 0.0f, 0.18f }, { 0.12f, 0.31f }, { 0.32f, 0.38f },
        { 0.52f, 0.31f }, { 0.62f, 0.16f }, { 0.57f, 0.04f }
    };
    PartesColor cutis   = _ex_tabula(f, COLORES, varietas, 0.05f);
    PartesColor virga   = partes_color(f, 96.0f, 66.0f, 40.0f, 0.0f);
    PartesColor folium  = partes_color(f, 92.0f, 150.0f, 62.0f, 0.0f);

    _tornare(f, cutis, ANULI, VI);
    partes_lapis(f, virga, 0.0f, 0.55f, 0.0f, 0.05f, 0.2f, 0.05f);
    partes_lapis(f, folium, 0.11f, 0.68f, 0.0f, 0.2f, 0.03f, 0.1f);
}

interior vacuum
_candelam_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus SCUTELLA[] = {
        { 0.0f, 0.36f }, { 0.12f, 0.45f }, { 0.12f, 0.38f },
        { 0.08f, 0.3f }
    };
    hic_manens constans PartesAnulus CERA[] = {
        { 0.05f, 0.2f }, { 0.9f, 0.17f }, { 1.02f, 0.13f }
    };
    PartesColor aes = partes_color(f, 178.0f, 122.0f, 58.0f, 0.06f);
    PartesColor cera = partes_color(f, 240.0f, 230.0f, 204.0f,
        0.03f);
            s32 flamma = partes_lucem(f, 255.0f, 206.0f, 104.0f);

    _tornare(f, aes, SCUTELLA, IV);
    _tornare(f, cera, CERA, III);
    partes_lapis(f, aes, 0.5f, 0.04f, 0.0f, 0.18f, 0.08f, 0.1f);
    statua_structor_gleba(f->s, flamma, _v(0.0f, 1.24f, 0.0f),
        _v(0.09f, 0.2f, 0.09f), 0.1f, V);
}

interior vacuum
_poculum_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 72.0f, 134.0f, 168.0f }, { 206.0f, 96.0f, 66.0f },
        { 104.0f, 150.0f, 92.0f }
    };
    hic_manens constans PartesAnulus EXTRA[] = {
        { 0.0f, 0.38f }, { 0.06f, 0.42f }, { 0.95f, 0.45f },
        { 0.95f, 0.37f }, { 0.78f, 0.36f }
    };
    hic_manens constans PartesAnulus FASCIA[] = {
        { 0.3f, 0.44f }, { 0.44f, 0.45f }
    };
    hic_manens constans PartesAnulus VINUM[] = {
        { 0.7f, 0.2f }, { 0.8f, 0.37f }
    };
    PartesColor argilla = _ex_tabula(f, COLORES, varietas, 0.04f);
    PartesColor fascia = partes_color(f, 238.0f, 226.0f, 200.0f,
        0.03f);
    PartesColor vinum = partes_color(f, 92.0f, 40.0f, 44.0f, 0.0f);

    _tornare(f, argilla, EXTRA, V);
    _tornare(f, fascia, FASCIA, II);
    _tornare(f, vinum, VINUM, II);
    partes_lapis(f, argilla, 0.54f, 0.68f, 0.0f, 0.26f, 0.1f, 0.13f);
    partes_lapis(f, argilla, 0.54f, 0.24f, 0.0f, 0.26f, 0.1f, 0.13f);
    partes_lapis(f, argilla, 0.63f, 0.3f, 0.0f, 0.1f, 0.42f, 0.13f);
}

interior vacuum
_potionem_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 226.0f, 62.0f, 92.0f }, { 72.0f, 150.0f, 238.0f },
        { 122.0f, 214.0f, 92.0f }
    };
    hic_manens constans PartesAnulus LIQUOR[] = {
        { 0.0f, 0.32f }, { 0.12f, 0.46f }, { 0.35f, 0.52f },
        { 0.55f, 0.42f }
    };
    hic_manens constans PartesAnulus VITRUM[] = {
        { 0.55f, 0.43f }, { 0.76f, 0.18f }, { 1.06f, 0.16f },
        { 1.08f, 0.23f }, { 1.15f, 0.23f }
    };
    hic_manens constans PartesAnulus CORTEX[] = {
        { 1.1f, 0.14f }, { 1.28f, 0.16f }
    };
    PartesColor liquor;
    PartesColor vitrum = partes_color(f, 206.0f, 226.0f, 232.0f, 0.03f);
    PartesColor cortex = partes_color(f, 168.0f, 122.0f, 78.0f, 0.05f);
    constans f32* c = COLORES[varietas % VARII];
            s32 lux = partes_lucem(f, c[ZEPHYRUM], c[I], c[II]);

    liquor = _ex_tabula(f, COLORES, varietas, 0.06f);
    _tornare(f, liquor, LIQUOR, IV);
    _tornare(f, vitrum, VITRUM, V);
    _tornare(f, cortex, CORTEX, II);
    /* bullae in liquore: ipsae lucent */
    statua_structor_gleba(f->s, lux, _v(0.2f, 0.42f, 0.42f),
        _v(0.07f, 0.1f, 0.05f), 0.0f, I);
    statua_structor_gleba(f->s, lux, _v(-0.18f, 0.24f, 0.46f),
        _v(0.05f, 0.05f, 0.05f), 0.0f, II);
}

interior vacuum
_lagenam_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 52.0f, 98.0f, 66.0f }, { 122.0f, 66.0f, 40.0f },
        { 54.0f, 76.0f, 112.0f }
    };
    hic_manens constans PartesAnulus VITRUM[] = {
        { 0.0f, 0.31f }, { 0.05f, 0.33f }, { 0.95f, 0.33f },
        { 1.12f, 0.26f }, { 1.25f, 0.12f }, { 1.66f, 0.11f }
    };
    hic_manens constans PartesAnulus PITTACIUM[] = {
        { 0.3f, 0.34f }, { 0.75f, 0.34f }
    };
    hic_manens constans PartesAnulus CORTEX[] = {
        { 1.6f, 0.13f }, { 1.76f, 0.13f }
    };

    _tornare(f, _ex_tabula(f, COLORES, varietas, 0.05f), VITRUM, VI);
    _tornare(f, partes_color(f, 236.0f, 220.0f, 184.0f, 0.03f),
        PITTACIUM, II);
    _tornare(f, partes_color(f, 172.0f, 50.0f, 48.0f, 0.04f), CORTEX,
        II);
}

interior vacuum
_patinam_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 70.0f, 120.0f, 170.0f }, { 186.0f, 84.0f, 66.0f },
        { 90.0f, 140.0f, 96.0f }
    };
    hic_manens constans PartesAnulus LABRUM[] = {
        { 0.0f, 0.52f }, { 0.04f, 0.6f }, { 0.15f, 0.95f }
    };
    hic_manens constans PartesAnulus MEDIUM[] = {
        { 0.1f, 0.6f }, { 0.165f, 0.7f }
    };
    PartesColor color = _ex_tabula(f, COLORES, varietas, 0.04f);

    _tornare(f, color, LABRUM, III);
    _tornare(f, partes_color(f, 246.0f, 242.0f, 232.0f, 0.02f), MEDIUM,
        II);
}

interior vacuum
_librum_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 140.0f, 44.0f, 50.0f }, { 48.0f, 84.0f, 124.0f },
        { 74.0f, 104.0f, 62.0f }
    };
    hic_manens constans PartesAnulus ANULUS[] = {
        { 0.3f, 0.36f }, { 0.335f, 0.36f }
    };
    hic_manens constans PartesAnulus CAVUM[] = {
        { 0.3f, 0.27f }, { 0.34f, 0.27f }
    };
    hic_manens constans PartesAnulus GEMMA[] = {
        { 0.3f, 0.14f }, { 0.35f, 0.14f }
    };
    PartesColor corium = _ex_tabula(f, COLORES, varietas, 0.05f);
    PartesColor charta = partes_color(f, 236.0f, 224.0f, 194.0f,
        0.03f);
    PartesColor aurum = partes_color(f, 236.0f, 186.0f, 78.0f, 0.03f);

    partes_lapis(f, corium, 0.0f, 0.0f, 0.0f, 1.1f, 0.05f, 1.5f);
    partes_lapis(f, charta, 0.03f, 0.05f, 0.0f, 0.98f, 0.22f, 1.4f);
    partes_lapis(f, corium, 0.0f, 0.27f, 0.0f, 1.1f, 0.05f, 1.5f);
    partes_lapis(f, corium, -0.53f, 0.02f, 0.0f, 0.07f, 0.28f, 1.5f);
    /* anulus aureus, in medio gemma: nullum signum sacrum */
    partes_tornus(f, aurum, aurum, 0.05f, 0.0f, ANULUS, II, LATERA,
        0.0f);
    partes_tornus(f, corium, corium, 0.05f, 0.0f, CAVUM, II, LATERA,
        0.0f);
    partes_tornus(f, aurum, aurum, 0.05f, 0.0f, GEMMA, II, VI, 0.0f);
}

interior vacuum
_panem_fingere (
    PartesFaber* f)
{
    PartesColor crusta = partes_color(f, 196.0f, 128.0f, 64.0f, 0.08f);
    PartesColor mollis = partes_color(f, 240.0f, 208.0f, 150.0f,
        0.03f);
            i32 k;

    statua_structor_gleba(f->s, partes_materia(f, crusta), _v(0.0f,
        0.24f, 0.0f), _v(0.8f, 0.36f, 0.4f), 0.05f, III);
    statua_structor_gleba(f->s, partes_materia(f, crusta), _v(-0.3f,
        0.26f, 0.0f), _v(0.46f, 0.34f, 0.38f), 0.05f, IV);
    statua_structor_gleba(f->s, partes_materia(f, crusta), _v(0.3f,
        0.26f, 0.0f), _v(0.46f, 0.34f, 0.38f), 0.05f, V);
    per (k = ZEPHYRUM; k < III; k++)
    {
        partes_lapis(f, mollis, ((f32)k - 1.0f) * 0.36f, 0.5f, 0.0f,
            0.09f, 0.1f, 0.42f);
    }
}

interior vacuum
_caseum_fingere (
    PartesFaber* f)
{
    PartesColor caseus  = partes_color(f, 250.0f, 206.0f, 92.0f, 0.03f);
    PartesColor cutis   = partes_color(f, 224.0f, 148.0f, 56.0f, 0.04f);
    PartesColor cavum   = partes_color(f, 206.0f, 150.0f, 56.0f, 0.0f);
            i32 k;

    /* rota cui frustum exsectum est */
    per (k = ZEPHYRUM; k < XIII; k++)
    {
                       f64 a = (f64)k * 2.0 * (f64)PI / 16.0;
                       f64 b = (f64)(k + I) * 2.0 * (f64)PI / 16.0;
        StereometriaVector p = _v(0.78f * (f32)cos(a), 0.0f,
            0.78f * (f32)sin(a));
        StereometriaVector q = _v(0.78f * (f32)cos(b), 0.0f,
            0.78f * (f32)sin(b));
        StereometriaVector intus = _v((p.x + q.x) * 0.25f, 0.25f,
            (p.z + q.z) * 0.25f);
        s32 m = partes_materia(f, cutis);

        statua_structor_triangulum(f->s, m, p, q, _v(q.x, 0.5f, q.z),
            intus, NIHIL);
        statua_structor_triangulum(f->s, m, p, _v(q.x, 0.5f, q.z),
            _v(p.x, 0.5f, p.z), intus, NIHIL);
        statua_structor_triangulum(f->s, partes_materia(f, caseus),
            _v(p.x, 0.5f, p.z), _v(q.x, 0.5f, q.z), _v(0.0f, 0.5f,
            0.0f), intus, NIHIL);
        si (k == ZEPHYRUM || k == XII)
        {
            StereometriaVector e = k ? q : p;

            m = partes_materia(f, caseus);
            statua_structor_triangulum(f->s, m, _v(0.0f, 0.0f, 0.0f), e,
                _v(e.x, 0.5f, e.z), intus, NIHIL);
            statua_structor_triangulum(f->s, m, _v(0.0f, 0.0f, 0.0f),
                _v(e.x, 0.5f, e.z), _v(0.0f, 0.5f, 0.0f), intus, NIHIL);
        }
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f64 a = (f64)k * 1.2 + 0.4;

        statua_structor_gleba(f->s, partes_materia(f, cavum),
            _v(0.42f * (f32)cos(a), 0.5f, 0.42f * (f32)sin(a)),
            _v(0.09f, 0.02f, 0.09f), 0.0f, k + I);
    }
}

interior vacuum
_ollam_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus CORPUS[] = {
        { 0.0f, 0.78f }, { 0.14f, 1.02f }, { 0.6f, 1.18f },
        { 1.0f, 1.08f }, { 1.08f, 1.16f }, { 1.2f, 1.16f },
        { 1.2f, 1.02f }, { 0.98f, 0.98f }
    };
    hic_manens constans PartesAnulus IUS[] = {
        { 0.9f, 0.6f }, { 1.02f, 1.0f }
    };
    PartesColor ferrum  = partes_color(f, 76.0f, 80.0f, 96.0f, 0.07f);
    PartesColor ius     = partes_color(f, 204.0f, 112.0f, 50.0f, 0.02f);
    PartesColor radix   = partes_color(f, 238.0f, 150.0f, 60.0f, 0.04f);
    PartesColor herba   = partes_color(f, 128.0f, 172.0f, 80.0f, 0.06f);
            i32 k;

    _tornare(f, ferrum, CORPUS, VIII);
    _tornare(f, ius, IUS, II);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f64 a = (f64)k * 0.9;
        f32 r = k % II ? 0.62f : 0.3f;

        statua_structor_gleba(f->s, partes_materia(f, k % III ? radix
            : herba), _v(r * (f32)cos(a), 1.04f, r * (f32)sin(a)),
            _v(0.15f, 0.07f, 0.13f), 0.15f, k + I);
    }
    partes_lapis(f, ferrum, 1.25f, 0.85f, 0.0f, 0.22f, 0.12f, 0.5f);
    partes_lapis(f, ferrum, -1.25f, 0.85f, 0.0f, 0.22f, 0.12f, 0.5f);
}


/* ==================================================
 * Res in camera
 * ================================================== */

interior vacuum
_situlam_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus ANULI[] = {
        { 0.0f, 0.2f }, { 0.45f, 0.28f }, { 0.45f, 0.24f },
        { 0.36f, 0.22f }
    };
    hic_manens constans PartesAnulus FERRUM[] = {
        { 0.1f, 0.225f }, { 0.16f, 0.236f }
    };
    hic_manens constans PartesAnulus AQUA[] = {
        { 0.3f, 0.1f }, { 0.37f, 0.23f }
    };
    PartesColor lignum = partes_color(f, 170.0f, 118.0f, 70.0f, 0.12f);
    PartesColor ferrum = partes_color(f, 82.0f, 86.0f, 100.0f, 0.05f);

    _tornare(f, lignum, ANULI, IV);
    _tornare(f, ferrum, FERRUM, II);
    _tornare(f, partes_color(f, 92.0f, 168.0f, 196.0f, 0.03f), AQUA,
        II);
}

interior vacuum
_scabellum_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus SEDES[] = {
        { 0.42f, 0.3f }, { 0.45f, 0.32f }, { 0.52f, 0.31f }
    };
    PartesColor lignum  = partes_color(f, 178.0f, 118.0f, 66.0f, 0.09f);
    PartesColor crura   = partes_color(f, 126.0f, 80.0f, 46.0f, 0.08f);
            i32 k;

    _tornare(f, lignum, SEDES, III);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = k & I ? 1.0f : -1.0f;
        f32 z = k & II ? 1.0f : -1.0f;

        statua_structor_tubus(f->s, partes_materia(f, crura),
            _v(x * 0.2f, 0.0f, z * 0.2f), 0.04f, _v(x * 0.15f, 0.44f,
            z * 0.15f), 0.045f, VI, 0.0f, 1.0f, FALSUM);
    }
}

interior vacuum
_sellam_fingere (
    PartesFaber* f)
{
    PartesColor lignum = partes_color(f, 158.0f, 98.0f, 54.0f, 0.08f);
    PartesColor pulvinus = partes_color(f, 172.0f, 58.0f, 56.0f, 0.04f);
            i32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        partes_lapis(f, lignum, k & I ? 0.2f : -0.2f, 0.0f, k & II
            ? 0.2f : -0.2f, 0.08f, 0.46f, 0.08f);
    }
    partes_lapis(f, lignum, 0.0f, 0.44f, 0.0f, 0.5f, 0.07f, 0.5f);
    partes_lapis(f, pulvinus, 0.0f, 0.5f, 0.02f, 0.4f, 0.06f, 0.4f);
    partes_lapis(f, lignum, -0.21f, 0.5f, -0.21f, 0.08f, 0.7f, 0.08f);
    partes_lapis(f, lignum, 0.21f, 0.5f, -0.21f, 0.08f, 0.7f, 0.08f);
    partes_lapis(f, lignum, 0.0f, 1.04f, -0.21f, 0.46f, 0.14f, 0.06f);
    partes_lapis(f, lignum, 0.0f, 0.78f, -0.21f, 0.4f, 0.1f, 0.05f);
}

interior vacuum
_urnam_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 196.0f, 108.0f, 70.0f }, { 84.0f, 138.0f, 150.0f },
        { 206.0f, 176.0f, 122.0f }
    };
    hic_manens constans PartesAnulus CORPUS[] = {
        { 0.0f, 0.16f }, { 0.2f, 0.29f }, { 0.4f, 0.35f },
        { 0.56f, 0.28f }, { 0.68f, 0.16f }, { 0.76f, 0.17f },
        { 0.82f, 0.24f }, { 0.82f, 0.17f }, { 0.7f, 0.12f }
    };
    hic_manens constans PartesAnulus FASCIA[] = {
        { 0.36f, 0.347f }, { 0.4f, 0.356f }, { 0.44f, 0.345f }
    };
    hic_manens constans PartesAnulus CAVUM[] = {
        { 0.66f, 0.05f }, { 0.72f, 0.165f }
    };

    _tornare(f, _ex_tabula(f, COLORES, varietas, 0.05f), CORPUS, IX);
    _tornare(f, partes_color(f, 240.0f, 224.0f, 190.0f, 0.03f), FASCIA,
        III);
    _tornare(f, partes_color(f, 30.0f, 24.0f, 24.0f, 0.0f), CAVUM, II);
}

interior vacuum
_candelabrum_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus PES[] = {
        { 0.0f, 0.28f }, { 0.05f, 0.27f }, { 0.12f, 0.1f },
        { 0.2f, 0.05f }, { 1.4f, 0.04f }
    };
    PartesColor aes = partes_color(f, 188.0f, 132.0f, 62.0f, 0.06f);
    PartesColor cera = partes_color(f, 240.0f, 230.0f, 204.0f,
        0.02f);
            s32 flamma = partes_lucem(f, 255.0f, 206.0f, 104.0f);
            i32 k;

    _tornare(f, aes, PES, V);
    partes_lapis(f, aes, 0.0f, 1.36f, 0.0f, 0.56f, 0.06f, 0.07f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 x = ((f32)k - 1.0f) * 0.25f;

        partes_lapis(f, aes, x, 1.4f, 0.0f, 0.15f, 0.05f, 0.15f);
        partes_candela(f, cera, flamma, x, 1.44f, 0.0f, k == I ? 0.26f
            : 0.18f);
    }
}

interior vacuum
_cistam_fingere (
    PartesFaber* f)
{
    PartesColor tabula  = partes_color(f, 178.0f, 128.0f, 76.0f, 0.1f);
    PartesColor trabs   = partes_color(f, 126.0f, 84.0f, 48.0f, 0.06f);
            i32 k;
            i32 j;

    per (k = ZEPHYRUM; k < V; k++)
    {
        partes_lapis(f, tabula, 0.0f, 0.02f + (f32)k * 0.166f, 0.0f,
            0.8f, 0.152f, 0.8f);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = k & I ? 0.38f : -0.38f;
        f32 z = k & II ? 0.38f : -0.38f;

        partes_lapis(f, trabs, x, 0.0f, z, 0.1f, 0.86f, 0.1f);
    }
    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 y = j ? 0.76f : 0.0f;

        per (k = ZEPHYRUM; k < II; k++)
        {
            f32 d = k ? 0.38f : -0.38f;

            partes_lapis(f, trabs, 0.0f, y, d, 0.68f, 0.1f, 0.1f);
            partes_lapis(f, trabs, d, y, 0.0f, 0.1f, 0.1f, 0.68f);
        }
    }
}

interior vacuum
_pluteum_fingere (
    PartesFaber* f)
{
    hic_manens constans f32 DORSA[VI][III] = {
        { 150.0f, 52.0f, 52.0f }, { 56.0f, 96.0f, 132.0f },
        { 88.0f, 124.0f, 72.0f }, { 200.0f, 156.0f, 74.0f },
        { 112.0f, 72.0f, 122.0f }, { 208.0f, 190.0f, 156.0f }
    };
    PartesColor lignum  = partes_color(f, 122.0f, 78.0f, 46.0f, 0.06f);
    PartesColor umbra   = partes_color(f, 58.0f, 38.0f, 28.0f, 0.0f);
    PartesColor dorsa[VI];
            i32 k;
            i32 j;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        dorsa[k] = partes_color(f, DORSA[k][ZEPHYRUM], DORSA[k][I],
            DORSA[k][II], 0.05f);
    }
    partes_lapis(f, umbra, 0.0f, 0.0f, -0.19f, 1.5f, 1.86f, 0.06f);
    partes_lapis(f, lignum, -0.76f, 0.0f, 0.0f, 0.08f, 1.9f, 0.46f);
    partes_lapis(f, lignum, 0.76f, 0.0f, 0.0f, 0.08f, 1.9f, 0.46f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        partes_lapis(f, lignum, 0.0f, (f32)k * 0.455f, 0.0f, 1.5f,
            0.07f, 0.46f);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = -0.7f;

        per (j = ZEPHYRUM; j < XVI && x < 0.6f; j++)
        {
            f32 lata   = 0.07f + sors_f32(&f->sors) * 0.07f;
            f32 alta   = 0.24f + sors_f32(&f->sors) * 0.12f;
            i32 color  = sors_intra(&f->sors, VI);

            si (sors_intra(&f->sors, VIII) != ZEPHYRUM)
            {
                partes_lapis(f, dorsa[color], x + lata * 0.5f,
                    (f32)k * 0.455f + 0.07f, 0.03f, lata - 0.01f, alta,
                    0.3f);
            }
            x += lata;
        }
    }
}


/* ==================================================
 * Mensa
 * ================================================== */

/* linteum: tabula plana, limbus, latera plicata usque ad solum */
interior Statua*
_mensam_fingere (
    PartesFaber* f)
{
            PartesColor album = partes_color(f, 236.0f, 222.0f, 192.0f,
                0.015f);
            PartesColor rubrum = partes_color(f, 176.0f, 60.0f, 54.0f,
                0.03f);
            PartesColor latus = partes_color(f, 224.0f, 206.0f, 174.0f,
                0.03f);
                    f32 a = HARENA_MENSAE_LONGA;
                    f32 c = HARENA_MENSAE_LATA;
                    f32 s = HARENA_MENSAE_ANGULUS;
                    f32 h = HARENA_MENSAE_ALTA;
     StereometriaVector p[VIII];
     StereometriaVector infra = _v(0.0f, -5.0f, 0.0f);
                    i32 k;
                    i32 j;

    p[ZEPHYRUM]  = _v(a, h, c - s);
    p[I]         = _v(a - s, h, c);
    p[II]        = _v(s - a, h, c);
    p[III]       = _v(-a, h, c - s);
    p[IV]        = _v(-a, h, s - c);
    p[V]         = _v(s - a, h, -c);
    p[VI]        = _v(a - s, h, -c);
    p[VII]       = _v(a, h, s - c);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StereometriaVector q = p[(k + I) % VIII];
                       i32 partes;
                       f32 longa = stereometria_longitudo(
                           stereometria_subtrahere(q, p[k]));

        /* zonae a medio ad oram: alba, rubra, alba */
        per (j = ZEPHYRUM; j < III; j++)
        {
            hic_manens constans f32 ZONAE[IV] = { 0.0f, 0.84f, 0.9f,
                1.0f };
                           f32 u = ZONAE[j];
                           f32 w = ZONAE[j + I];
                           s32 m = j == I ? rubrum.prima : album.prima;
            StereometriaVector i_i = _v(p[k].x * u, h, p[k].z * u);
            StereometriaVector i_e = _v(p[k].x * w, h, p[k].z * w);
            StereometriaVector n_i = _v(q.x * u, h, q.z * u);
            StereometriaVector n_e = _v(q.x * w, h, q.z * w);

            statua_structor_triangulum(f->s, m, i_i, i_e, n_e, infra,
                NIHIL);
            si (j)
            {
                statua_structor_triangulum(f->s, m, i_i, n_e, n_i,
                    infra, NIHIL);
            }
        }
        /* plicae */
        partes = II * (i32)(longa / 0.32f + 0.5f);
        per (j = ZEPHYRUM; j < partes; j++)
        {
                           f32 u    = (f32)j / (f32)partes;
                           f32 w    = (f32)(j + I) / (f32)partes;
                           f32 n_x  = (q.z - p[k].z) / longa;
                           f32 n_z  = (p[k].x - q.x) / longa;
                           f32 e;
                           f32 g;
            StereometriaVector b = stereometria_miscere(p[k], q, u);
            StereometriaVector d = stereometria_miscere(p[k], q, w);
            StereometriaVector b_i;
            StereometriaVector d_i;

            /* extra versum */
            si (n_x * b.x + n_z * b.z < 0.0f)
            {
                n_x = -n_x;
                n_z = -n_z;
            }
            e    = j % II ? PLICAE : 0.0f;
            g    = j % II ? 0.0f : PLICAE;
            b_i  = _v(b.x + n_x * e, 0.0f, b.z + n_z * e);
            d_i  = _v(d.x + n_x * g, 0.0f, d.z + n_z * g);
            {
                               s32 m       =
                                   partes_materia(f, latus);
                StereometriaVector medium  = _v(0.0f, 0.5f, 0.0f);

                statua_structor_triangulum(f->s, m, b, d, d_i, medium,
                    NIHIL);
                statua_structor_triangulum(f->s, m, b, d_i, b_i, medium,
                    NIHIL);
            }
        }
    }
    redde partes_finire(f);
}

interior Statua*
_rem_fingere (
           Piscina* piscina,
    HarenaResGenus  genus,
               i32  varietas)
{
    PartesFaber f;

    si (!partes_fabrum_parare(&f, piscina, (i32)genus * XVII
        + varietas))
    {
        redde NIHIL;
    }
    commutatio (genus)
    {
        casus HARENA_RES_NUMMUS:
            _nummum_fingere(&f);
            frange;
        casus HARENA_RES_POMUM:
            _pomum_fingere(&f, varietas);
            frange;
        casus HARENA_RES_CANDELA:
            _candelam_fingere(&f);
            frange;
        casus HARENA_RES_POCULUM:
            _poculum_fingere(&f, varietas);
            frange;
        casus HARENA_RES_POTIO:
            _potionem_fingere(&f, varietas);
            frange;
        casus HARENA_RES_LAGENA:
            _lagenam_fingere(&f, varietas);
            frange;
        casus HARENA_RES_PATINA:
            _patinam_fingere(&f, varietas);
            frange;
        casus HARENA_RES_LIBER:
            _librum_fingere(&f, varietas);
            frange;
        casus HARENA_RES_PANIS:
            _panem_fingere(&f);
            frange;
        casus HARENA_RES_CASEUS:
            _caseum_fingere(&f);
            frange;
        casus HARENA_RES_OLLA:
            _ollam_fingere(&f);
            frange;
        casus HARENA_RES_SITULA:
            _situlam_fingere(&f);
            frange;
        casus HARENA_RES_SCABELLUM:
            _scabellum_fingere(&f);
            frange;
        casus HARENA_RES_SELLA:
            _sellam_fingere(&f);
            frange;
        casus HARENA_RES_URNA:
            _urnam_fingere(&f, varietas);
            frange;
        casus HARENA_RES_CANDELABRUM:
            _candelabrum_fingere(&f);
            frange;
        casus HARENA_RES_DOLIUM:
            partes_dolium(&f);
            frange;
        casus HARENA_RES_CISTA:
            _cistam_fingere(&f);
            frange;
        casus HARENA_RES_ARCA:
            partes_arca(&f);
            frange;
        casus HARENA_RES_PLUTEUS:
            _pluteum_fingere(&f);
            frange;
        casus HARENA_RES_MENSA:
            redde _mensam_fingere(&f);
        casus HARENA_RES_FORMAE:
        casus HARENA_RES_SPORA:
        casus HARENA_RES_GENERA:
        ordinarius:
            redde NIHIL;
    }
    redde partes_finire(&f);
}


/* ==================================================
 * Camera
 * ================================================== */

/* @longitudo, @latitudo: quartae */
interior b32
_partem_struere (
     HarenaVoragoPictura* p,
             PartisGenus  genus,
                     i32  longitudo,
                     i32  latitudo,
                     b32  perforabile,
             HarenaForma* forma)
{
    PartisForma f = partes_hypogei_forma(genus);
    PartesThema thema = p->v->profunditas % II ? PARTES_CELLA
        : PARTES_CAVERNA;
         Statua* statua;

    f.longitudo = longitudo ? longitudo : f.longitudo;
    si (genus == PARS_SOLUM)
    {
        f.latitudo  = latitudo;
        f.imum      = -VIII;
    }
    statua = partes_hypogei_struere(p->piscina, thema, &f);
    si (statua && perforabile)
    {
        fauces_solum_aperire(statua);
    }
    redde _formare(p->piscina, statua, forma);
}

interior b32
_cameram_struere (
    HarenaVoragoPictura* p)
{
            i32 longa  = (i32)(HARENA_CAMERAE_LONGA * 8.0f);
            i32 lata   = (i32)(HARENA_CAMERAE_LATA * 8.0f);
            f32 a      = HARENA_CAMERAE_LONGA + 0.9f;
            f32 c      = HARENA_CAMERAE_LATA + 0.9f;
    PartesFaber f;
    PartesColor ferrum;
            s32 flamma;
            s32 nigra;
            i32 k;

    si (   !_partem_struere(p, PARS_SOLUM, longa, lata, VERUM,
        &p->solum)
        || !_partem_struere(p, PARS_MURUS, longa, ZEPHYRUM, FALSUM,
        &p->murus_longus)
        || !_partem_struere(p, PARS_MURUS, lata, ZEPHYRUM, FALSUM,
        &p->murus_latus)
        || !_partem_struere(p, PARS_ANGULUS, ZEPHYRUM, ZEPHYRUM, FALSUM,
        &p->angulus))
    {
        redde FALSUM;
    }

    /* extra muros: tenebrae, ne puteus foris videatur */
    si (!partes_fabrum_parare(&f, p->piscina, III))
    {
        redde FALSUM;
    }
    nigra = partes_lucem(&f, 13.0f, 17.0f, 23.0f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        statua_structor_capsa(f.s, nigra, _v(u * (a + 20.0f), -0.6f,
            0.0f), _v(40.0f, 0.5f, 90.0f));
        statua_structor_capsa(f.s, nigra, _v(0.0f, -0.6f,
            u * (c + 20.0f)), _v(a * 2.0f, 0.5f, 40.0f));
    }
    si (!_formare(p->piscina, partes_finire(&f), &p->tenebrae))
    {
        redde FALSUM;
    }

    si (!partes_fabrum_parare(&f, p->piscina, IV))
    {
        redde FALSUM;
    }
    ferrum = partes_color(&f, 70.0f, 78.0f, 92.0f, 0.03f);
    flamma = partes_lucem(&f, 255.0f, 196.0f, 110.0f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = ((f32)k - 1.5f) * 4.4f;

        partes_lapis(&f, ferrum, x, 0.75f, 0.12f - HARENA_CAMERAE_LATA,
            0.3f, 0.12f, 0.3f);
        statua_structor_gleba(f.s, flamma, _v(x, 1.05f,
            0.12f - HARENA_CAMERAE_LATA), _v(0.13f, 0.2f, 0.13f), 0.15f,
            k + I);
    }
    redde _formare(p->piscina, partes_finire(&f), &p->lucernae)
        && _formare(p->piscina, fauces_puteum_struere(p->piscina,
        LINTEUM, (i32)(magnitudo(LINTEUM)
        / magnitudo(LINTEUM[ZEPHYRUM]))), &p->putei[ZEPHYRUM])
        && _formare(p->piscina, fauces_puteum_struere(p->piscina, LAPIS,
        (i32)(magnitudo(LAPIS) / magnitudo(LAPIS[ZEPHYRUM]))),
        &p->putei[I]);
}

HarenaVoragoPictura*
harena_vorago_pictura_creare (
    Piscina* piscina)
{
    HarenaVoragoPictura* p = (HarenaVoragoPictura*)
        piscina_allocare_ordinatum(piscina, magnitudo(*p), VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
    }
    redde p;
}

interior vacuum
_formas_dimittere (
    StatuaPictrix* sp,
      HarenaForma* formae,
              i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (formae[k].statua)
        {
            statua_pictrix_dimittere(sp, formae[k].statua);
        }
    }
}

vacuum
harena_vorago_picturam_dimittere (
    HarenaVoragoPictura* p,
          StatuaPictrix* sp)
{
    si (!p->piscina)
    {
        redde;
    }
    _formas_dimittere(sp, &p->res[ZEPHYRUM][ZEPHYRUM],
        HARENA_RES_FORMAE * VARII);
    _formas_dimittere(sp, &p->mensa_aperta, I);
    _formas_dimittere(sp, &p->solum, I);
    _formas_dimittere(sp, &p->murus_longus, I);
    _formas_dimittere(sp, &p->murus_latus, I);
    _formas_dimittere(sp, &p->angulus, I);
    _formas_dimittere(sp, &p->tenebrae, I);
    _formas_dimittere(sp, &p->lucernae, I);
    _formas_dimittere(sp, p->putei, II);
    piscina_destruere(p->piscina);
    memset(p, ZEPHYRUM, magnitudo(*p));
}

vacuum
harena_vorago_picturam_gradui (
    HarenaVoragoPictura* p)
{
    constans HarenaVorago* v = p->v;
                    Visus* n = &p->nunc;
                      f32  t;
                      i32  k;

    p->prior = p->nunc;
    per (k = ZEPHYRUM; k < HARENA_VORAGO_RES; k++)
    {
        n->adest[ZEPHYRUM][k] = k < v->mensa.numerus
            && harena_vorago_rei_situs(v, &v->mensa, k,
            &n->situs[ZEPHYRUM][k]);
        n->adest[I][k] = k < v->camera.numerus
            && harena_vorago_rei_situs(v, &v->camera, k,
            &n->situs[I][k]);
    }
    si (!harena_vorago_foramen(v, &n->foramen, &n->radius))
    {
        n->radius = 0.0f;
    }
    t = v->phasis == HARENA_VORAGO_MENSA ? 0.0f
        : v->phasis == HARENA_VORAGO_TRANSITUS ? (f32)v->gradus
        / (f32)HARENA_VORAGO_TRANSITUS_GRADUS : 1.0f;
    n->recessus = t * t * (3.0f - 2.0f * t);
    n->oculus_x += (n->foramen.x - n->oculus_x) * SEQUELA * PUGNA_DT;
    n->oculus_z += (n->foramen.z - n->oculus_z) * SEQUELA * PUGNA_DT;
}

b32
harena_vorago_picturam_incipere (
     HarenaVoragoPictura* p,
           StatuaPictrix* sp,
   constans HarenaVorago* v)
{
    Statua* aperta;
       i32  k;
       i32  j;

    harena_vorago_picturam_dimittere(p, sp);
    p->piscina = piscina_generare_dynamicum("harena_vorago_pictura",
        M * M);
    si (!p->piscina)
    {
        redde FALSUM;
    }
    p->v = v;
    per (k = ZEPHYRUM; k < HARENA_RES_FORMAE; k++)
    {
        per (j = ZEPHYRUM; j < VARII; j++)
        {
            si (!_formare(p->piscina, _rem_fingere(p->piscina,
                (HarenaResGenus)k, j), &p->res[k][j]))
            {
                redde FALSUM;
            }
        }
    }
    aperta = _rem_fingere(p->piscina, HARENA_RES_MENSA, ZEPHYRUM);
    si (aperta)
    {
        fauces_solum_aperire(aperta);
    }
    si (   !_formare(p->piscina, aperta, &p->mensa_aperta)
        || !_cameram_struere(p))
    {
        redde FALSUM;
    }
    (vacuum)harena_vorago_foramen(v, &p->nunc.foramen, &p->nunc.radius);
    p->nunc.oculus_x = p->nunc.foramen.x;
    p->nunc.oculus_z = p->nunc.foramen.z;
    harena_vorago_picturam_gradui(p);
    harena_vorago_picturam_gradui(p);     /* prior idem ac nunc */
    redde VERUM;
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior f32
_inter (
    f32 a,
    f32 b,
    f32 pars)
{
    redde a + (b - a) * pars;
}

vacuum
harena_vorago_oculus (
      HarenaVoragoPictura* p,
                      f32  pars,
    HarenaOculusLateralis* o)
{
    constans Conspectus* a = &CONSPECTUS[ZEPHYRUM];
    constans Conspectus* b = &CONSPECTUS[I];
                    f32  r = _inter(p->prior.recessus, p->nunc.recessus,
                        pars);
                    f32 sequela = _inter(a->sequela, b->sequela, r);
                    f32 x = _inter(p->prior.oculus_x, p->nunc.oculus_x,
                        pars);
                    f32 z = _inter(p->prior.oculus_z, p->nunc.oculus_z,
                        pars);

    p->pars  = pars;
    o->x     = _inter(HARENA_MENSAE_X, 0.0f, r) + x * sequela;
    o->y     = _inter(a->y, b->y, r);
    o->z           = _inter(a->z, b->z, r) + (z - HARENA_MENSAE_Z)
        * sequela;
    o->distantia   = _inter(a->distantia, b->distantia, r);
    o->inclinatio  = _inter(a->inclinatio, b->inclinatio, r);
    o->campus      = OCULI_CAMPUS;
}

/* clausum aut in alio solo: non interpolatur */
interior b32
_foramen (
    constans HarenaVoragoPictura* p,
              StereometriaVector* locus,
                             f32* radius)
{
    *locus   = p->nunc.foramen;
    *radius  = p->nunc.radius;
    si (p->nunc.radius <= 0.0f)
    {
        redde FALSUM;
    }
    si (   p->prior.radius > 0.0f
        && p->prior.foramen.y == p->nunc.foramen.y)
    {
        *locus = stereometria_miscere(p->prior.foramen, p->nunc.foramen,
            p->pars);
        *radius = _inter(p->prior.radius, p->nunc.radius, p->pars);
    }
    redde VERUM;
}

vacuum
harena_vorago_foramen_visum (
    constans HarenaVoragoPictura* p,
                             f32* x,
                             f32* z,
                             f32* radius)
{
    StereometriaVector locus;

    si (!_foramen(p, &locus, radius))
    {
        *radius = 0.0f;
    }
    *x = locus.x;
    *z = locus.z;
}

interior vacuum
_locare (
           StatuaLocatae* index,
    constans HarenaForma* forma,
      StereometriaMatrix  locatio)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = locatio;
    (vacuum)statua_locatae_addere(index, &l);
}

interior vacuum
_res_locare (
             HarenaVoragoPictura* p,
                   StatuaLocatae* index,
                             i32  s,
    constans HarenaVoragoScaena* scaena,
                             f32  scala)
{
    i32 k;

    per (k = ZEPHYRUM; k < scaena->numerus; k++)
    {
           constans HarenaRes* r     = &scaena->res[k];
        constans CorporaSitus* nunc  = &p->nunc.situs[s][k];
        constans CorporaSitus* prior = p->prior.adest[s][k]
            ? &p->prior.situs[s][k] : nunc;
         constans HarenaForma* forma;

        si (   !p->nunc.adest[s][k] || r->genus >= HARENA_RES_FORMAE
            || nunc->positio.y < ULTIMUM_VISUM * (p->nunc.radius
            > 0.5f ? p->nunc.radius : 0.5f))
        {
            perge;
        }
        forma = &p->res[r->genus][r->varietas % VARII];
        si (   r->genus == HARENA_RES_MENSA
            && p->nunc.foramen.y > 0.0f)
        {
            forma = &p->mensa_aperta;
        }
        _locare(index, forma, stereometria_ex_trs(
            stereometria_miscere(prior->positio, nunc->positio,
            p->pars), stereometria_quaternio_slerp(prior->versio,
            nunc->versio, p->pars), _v(scala, scala, scala)));
    }
}

vacuum
harena_vorago_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaVoragoPictura* p = (HarenaVoragoPictura*)datum;
                    f32  a = HARENA_CAMERAE_LONGA + 0.5f;
                    f32  c = HARENA_CAMERAE_LATA + 0.5f;
     StereometriaVector  locus;
                    f32  radius;

    (vacuum)mundi;
    si (!p->v)
    {
        redde;
    }
    harena_formam_locare(index, &p->solum, 0.0f, 0.0f, 0.0f, 0.0f);
    harena_formam_locare(index, &p->tenebrae, 0.0f, 0.0f, 0.0f, 0.0f);
    harena_formam_locare(index, &p->lucernae, 0.0f, 0.0f, 0.0f, 0.0f);
    harena_formam_locare(index, &p->murus_longus, 0.0f, 0.0f, -c, 0.0f);
    harena_formam_locare(index, &p->murus_longus, 0.0f, -DEMISSIO, c,
        PI);
    harena_formam_locare(index, &p->murus_latus, -a, 0.0f, 0.0f,
        PI * 0.5f);
    harena_formam_locare(index, &p->murus_latus, a, 0.0f, 0.0f,
        -PI * 0.5f);
    harena_formam_locare(index, &p->angulus, -a, 0.0f, -c, 0.0f);
    harena_formam_locare(index, &p->angulus, a, 0.0f, -c, 0.0f);
    harena_formam_locare(index, &p->angulus, -a, 0.0f, c, 0.0f);
    harena_formam_locare(index, &p->angulus, a, 0.0f, c, 0.0f);
    _res_locare(p, index, ZEPHYRUM, &p->v->mensa, HARENA_VORAGO_SCALA);
    _res_locare(p, index, I, &p->v->camera, 1.0f);
    si (_foramen(p, &locus, &radius))
    {
        _locare(index, &p->putei[locus.y > 0.0f ? ZEPHYRUM : I],
            fauces_putei_situs(locus.x, locus.y, locus.z, radius));
    }
}
