/* harena_vorago_pictura.c - vide harena_vorago_pictura.h */

#include "harena_vorago_pictura.h"
#include "fauces_pictura.h"
#include "harena_lateris_formae.h"
#include "harena_ludicrum_pictura.h"
#include "partes_faber.h"
#include "partes_hypogei.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI              3.14159265f
#define VARII           III       /* colores eiusdem rei */
#define LATERA          XVI
#define DEMISSIO        1.2f      /* murus anterior: ne quid tegat */
#define PORTAE_ALTAE    3.6f      /* quantum demergantur */
#define PLICAE          0.09f     /* lintei */
#define SEQUELA         4.0f      /* oculus foramen sequitur */
#define PERSONAE_PARS   0.6f      /* persona 1.6 m ad figuram */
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

/* mensa, camera, aula, conclave scalarum */
hic_manens constans Conspectus CONSPECTUS[IV] = {
    { HARENA_MENSAE_ALTA, HARENA_MENSAE_Z + 0.1f, 3.9f, 50.0f, 0.25f },
    { 0.0f, 0.3f, 11.4f, 55.0f, 0.07f },
    { 0.0f, -0.5f, 17.5f, 56.0f, 0.8f },
    { 0.4f, -0.6f, 9.0f, 48.0f, 0.0f }
};

/* ludus: atrium castelli e propinquo, deinde mensa cum ludentibus */
hic_manens constans Conspectus IN_ATRIO = { HARENA_MENSAE_ALTA + 0.1f,
    HARENA_MENSAE_Z + 0.1f, 1.2f, 56.0f, 0.6f };
hic_manens constans Conspectus LUDENTIUM = { HARENA_MENSAE_ALTA,
    HARENA_MENSAE_Z + 0.1f, 5.0f, 48.0f, 0.2f };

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
hic_manens constans FaucesStratum GRAMEN[] = {
    { 0.0f, 92.0f, 124.0f, 60.0f }, { 0.05f, 206.0f, 156.0f, 98.0f },
    { 0.4f, 150.0f, 104.0f, 62.0f }, { 0.9f, 88.0f, 58.0f, 38.0f },
    { 1.6f, 44.0f, 29.0f, 22.0f }, { 2.6f, 15.0f, 11.0f, 11.0f },
    { 3.8f, 3.0f, 2.0f, 4.0f }, { 8.0f, 0.0f, 0.0f, 0.0f }
};

/* MURI. @scaena: quando ponatur; @quartae: longitudo */
nomen enumeratio {
    LOCUS_CAMERAE = ZEPHYRUM,
    LOCUS_AULAE,
    LOCUS_PORTAE,                 /* in aula; cum recedimus demergitur */
    LOCUS_CONCLAVIS,
    LOCUS_OMNIS                   /* camera et aula */
} Locus;

nomen structura {
    Locus locus;
      i32 quartae;                /* ZEPHYRUM: angulus */
      f32 x;
      f32 z;
      s32 versus;                 /* quartae gyri: 0 +z, 1 +x, 2 -z */
      b32 demissus;
} Murus;

#define MURI_QUANTI  40u

hic_manens constans Murus MURI[MURI_QUANTI] = {
    { LOCUS_OMNIS, LXXII, 0.0f, -6.5f, ZEPHYRUM, FALSUM },
    { LOCUS_OMNIS, LXXII, 0.0f, 6.5f, II, VERUM },
    { LOCUS_OMNIS, ZEPHYRUM, -9.5f, -6.5f, ZEPHYRUM, FALSUM },
    { LOCUS_OMNIS, ZEPHYRUM, 9.5f, -6.5f, ZEPHYRUM, FALSUM },
    { LOCUS_OMNIS, ZEPHYRUM, -9.5f, 6.5f, ZEPHYRUM, FALSUM },
    { LOCUS_OMNIS, ZEPHYRUM, 9.5f, 6.5f, ZEPHYRUM, FALSUM },
    { LOCUS_OMNIS, XIV, -9.5f, -4.25f, I, FALSUM },
    { LOCUS_OMNIS, XIV, -9.5f, 4.25f, I, FALSUM },
    { LOCUS_OMNIS, XIV, 9.5f, -4.25f, -I, FALSUM },
    { LOCUS_OMNIS, XIV, 9.5f, 4.25f, -I, FALSUM },
    { LOCUS_CAMERAE, XX, -9.5f, 0.0f, I, FALSUM },
    { LOCUS_CAMERAE, XX, 9.5f, 0.0f, -I, FALSUM },
    { LOCUS_PORTAE, XX, -9.5f, 0.0f, I, FALSUM },
    { LOCUS_PORTAE, XX, 9.5f, 0.0f, -I, FALSUM },
    /* postes portarum */
    { LOCUS_AULAE, ZEPHYRUM, -9.5f, -2.6f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, -9.5f, 2.6f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, 9.5f, -2.6f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, 9.5f, 2.6f, ZEPHYRUM, FALSUM },
    /* aula gigantis */
    { LOCUS_AULAE, LXXXVIII, 21.0f, -9.5f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, LXXXVIII, 21.0f, 7.5f, II, VERUM },
    { LOCUS_AULAE, LXIV, 32.5f, -1.0f, -I, FALSUM },
    { LOCUS_AULAE, XII, 9.5f, -7.5f, I, FALSUM },
    { LOCUS_AULAE, IV, 9.5f, 6.5f, I, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, 9.5f, -9.5f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, 32.5f, -9.5f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, 9.5f, 7.5f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, 32.5f, 7.5f, ZEPHYRUM, FALSUM },
    /* cella scalarum */
    { LOCUS_AULAE, LXIV, -18.0f, -6.5f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, LXIV, -18.0f, 6.5f, II, VERUM },
    { LOCUS_AULAE, XLVIII, -26.5f, 0.0f, I, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, -26.5f, -6.5f, ZEPHYRUM, FALSUM },
    { LOCUS_AULAE, ZEPHYRUM, -26.5f, 6.5f, ZEPHYRUM, FALSUM },
    /* conclave ultimum */
    { LOCUS_CONCLAVIS, XL, 0.0f, -4.5f, ZEPHYRUM, FALSUM },
    { LOCUS_CONCLAVIS, XL, 0.0f, 4.5f, II, VERUM },
    { LOCUS_CONCLAVIS, XXXII, -5.5f, 0.0f, I, FALSUM },
    { LOCUS_CONCLAVIS, XXXII, 5.5f, 0.0f, -I, FALSUM },
    { LOCUS_CONCLAVIS, ZEPHYRUM, -5.5f, -4.5f, ZEPHYRUM, FALSUM },
    { LOCUS_CONCLAVIS, ZEPHYRUM, 5.5f, -4.5f, ZEPHYRUM, FALSUM },
    { LOCUS_CONCLAVIS, ZEPHYRUM, -5.5f, 4.5f, ZEPHYRUM, FALSUM },
    { LOCUS_CONCLAVIS, ZEPHYRUM, 5.5f, 4.5f, ZEPHYRUM, FALSUM }
};

/* SOLA perforabilia, quartis; medium in (x, z) */
nomen structura {
    Locus locus;
      i32 longitudo;
      i32 latitudo;
      f32 x;
      f32 z;
} Solum;

#define SOLA_QUANTA  X

hic_manens constans Solum SOLA[SOLA_QUANTA] = {
    { LOCUS_OMNIS, LXXII, XLVIII, 0.0f, 0.0f },
    { LOCUS_AULAE, LXXXVIII, LXIV, 21.0f, -1.0f },
    { LOCUS_AULAE, IV, XX, -9.5f, 0.0f },
    { LOCUS_AULAE, IV, XX, 9.5f, 0.0f },
    /* circa scalas: laeva, dextra, ante */
    { LOCUS_AULAE, XXVII, XLVIII, -22.625f, 0.0f },
    { LOCUS_AULAE, XXVII, XLVIII, -13.375f, 0.0f },
    { LOCUS_AULAE, X, XXXVIII, -18.0f, 1.25f },
    { LOCUS_CONCLAVIS, XV, XXXII, -3.125f, 0.0f },
    { LOCUS_CONCLAVIS, XV, XXXII, 3.125f, 0.0f },
    { LOCUS_CONCLAVIS, X, XXII, 0.0f, 1.25f }
};

/* tenebrae extra muros: capsae x, z, longitudo, latitudo */
hic_manens constans f32 TENEBRAE_AULAE[VI][IV] = {
    { 3.0f, -30.0f, 140.0f, 40.0f }, { 3.0f, 28.0f, 140.0f, 40.0f },
    { -47.0f, 0.0f, 40.0f, 60.0f }, { 53.0f, 0.0f, 40.0f, 60.0f },
    { -9.0f, -8.5f, 36.0f, 3.0f }, { -9.0f, 7.5f, 36.0f, 1.0f }
};

/* status quem oculus vidit */

nomen structura {
          CorporaSitus situs[III][HARENA_VORAGO_RES];
                   b32 adest[III][HARENA_VORAGO_RES];
    StereometriaVector foramen;
                   f32 radius;
                   f32 recessus;       /* 0 mensa, 1 camera, 2 aula */
                   f32 apertio;        /* ludus: 0 atrium, 1 mensa */
                   b32 conclave;       /* scalae: oculus transilit */
                   f32 oculus_x;
                   f32 oculus_z;
} Visus;

structura HarenaVoragoPictura {
                  Piscina* piscina;
              HarenaForma  res[HARENA_RES_FORMAE][VARII];
              HarenaForma  mensa_aperta;    /* cum foramen in ea est */
              HarenaForma  sola[SOLA_QUANTA];
              HarenaForma  muri[MURI_QUANTI]; /* communes: vide _muros */
              HarenaForma  scalae;
              HarenaForma  tenebrae[III];     /* camerae, aulae, conclavis */
              HarenaForma  lucerna;
              HarenaForma  putei[II];
    constans HarenaVorago* v;
                    Visus  prior;
                    Visus  nunc;
                      f32  pars;
    HarenaOculusLateralis  oculus;            /* ultimus */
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
 * Res in aula
 * ================================================== */

interior PartesColor
_lapis_color (
    PartesFaber* f,
            f32  vis)
{
    redde partes_color(f, 92.0f * vis, 90.0f * vis, 108.0f * vis,
        0.09f);
}

interior vacuum
_columnam_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus BASIS[] = {
        { 0.0f, 0.86f }, { 0.18f, 0.84f }, { 0.3f, 0.7f },
        { 0.4f, 0.66f }
    };
    hic_manens constans PartesAnulus SCAPUS[] = {
        { 0.36f, 0.6f }, { 1.2f, 0.56f }, { 2.02f, 0.54f },
        { 2.3f, 0.4f }
    };
    PartesColor lapis    = _lapis_color(f, 1.15f);
    PartesColor fractus  = _lapis_color(f, 1.45f);

    _tornare(f, lapis, BASIS, IV);
    partes_tornus(f, lapis, fractus, 0.0f, 0.0f, SCAPUS, IV, XII,
        0.03f);
    partes_lapis(f, lapis, 0.2f, 2.1f, -0.12f, 0.4f, 0.34f, 0.44f);
}

interior vacuum
_crystallum_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 COLORES[VARII][III] = {
        { 96.0f, 214.0f, 226.0f }, { 178.0f, 130.0f, 240.0f },
        { 120.0f, 232.0f, 168.0f }
    };
    hic_manens constans PartesAnulus PES[] = {
        { 0.0f, 0.6f }, { 0.2f, 0.5f }, { 0.3f, 0.2f }
    };
    constans f32* c      = COLORES[varietas % VARII];
             s32  lux    = partes_lucem(f, c[ZEPHYRUM], c[I], c[II]);
     PartesColor  color  = _ex_tabula(f, COLORES, varietas, 0.08f);
             i32  k;

    partes_tornus(f, _lapis_color(f, 0.8f), _lapis_color(f, 1.0f), 0.0f,
        0.0f, PES, III, IX, 0.1f);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f64 a     = (f64)k * 1.257;
        f32 r     = k ? 0.26f : 0.0f;
        f32 alta  = k ? 0.62f + partes_tremor(f, 0.2f) : 1.5f;
        f32 x     = r * (f32)cos(a);
        f32 z     = r * (f32)sin(a);

        statua_structor_tubus(f->s, k % II ? lux
            : partes_materia(f, color), _v(x, 0.1f, z), k ? 0.12f
            : 0.2f, _v(x * 1.9f, alta, z * 1.9f), 0.02f, V, 0.0f, 1.0f,
            FALSUM);
    }
}

interior vacuum
_saxum_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus ANULI[] = {
        { 0.0f, 0.5f }, { 0.35f, 0.84f }, { 0.85f, 0.95f },
        { 1.3f, 0.82f }, { 1.62f, 0.44f }
    };

    partes_tornus(f, _lapis_color(f, 1.05f), _lapis_color(f, 1.4f),
        0.0f, 0.0f, ANULI, V, IX, 0.1f);
}

/* tumulus saxorum et trabium fractarum */
interior vacuum
_rudera_fingere (
    PartesFaber* f)
{
    PartesColor lignum = partes_color(f, 116.0f, 78.0f, 48.0f, 0.1f);
    PartesColor saxa[III];
            i32 k;

    saxa[ZEPHYRUM]  = _lapis_color(f, 0.9f);
    saxa[I]         = _lapis_color(f, 1.15f);
    saxa[II]        = _lapis_color(f, 1.4f);
    per (k = ZEPHYRUM; k < XCVI; k++)
    {
        f64 a = (f64)k * 2.39996;
        f32 r = 4.0f * (f32)sqrt((f64)k / 96.0);
        f32 y = 2.1f - r * r * 0.13f;

        partes_saxum(f, saxa[sors_intra(&f->sors, III)], r
            * (f32)cos(a), y > 0.0f ? y : 0.0f, r * (f32)sin(a),
            0.5f + sors_f32(&f->sors) * 0.32f);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        f64 a = (f64)k * 1.3 + 0.5;
        f32 x = (f32)cos(a);
        f32 z = (f32)sin(a);

        statua_structor_tubus(f->s, partes_materia(f, lignum),
            _v(x * 3.7f, 0.3f, z * 3.7f), 0.15f, _v(x * 0.6f - z, 3.1f,
            z * 0.6f + x), 0.13f, IV, 0.0f, 1.0f, FALSUM);
    }
}


/* ==================================================
 * Officina alchemistae
 * ================================================== */

hic_manens constans f32 LIQUORES[VARII][III] = {
    { 122.0f, 222.0f, 92.0f }, { 196.0f, 104.0f, 236.0f },
    { 84.0f, 190.0f, 240.0f }
};

/* ampulla parva: medium imi in (x, y, z) */
interior vacuum
_ampullam_ponere (
    PartesFaber* f,
    PartesColor  liquor,
            f32  x,
            f32  y,
            f32  z,
            f32  radius,
            f32  alta)
{
    PartesColor vitrum = partes_color(f, 206.0f, 226.0f, 232.0f, 0.03f);
    PartesColor cortex = partes_color(f, 168.0f, 122.0f, 78.0f, 0.05f);

    statua_structor_tubus(f->s, partes_materia(f, liquor), _v(x, y, z),
        radius * 0.8f, _v(x, y + alta * 0.55f, z), radius, VIII, 0.0f,
        1.0f, FALSUM);
    statua_structor_tubus(f->s, partes_materia(f, vitrum), _v(x,
        y + alta * 0.55f, z), radius, _v(x, y + alta * 0.85f, z),
        radius * 0.4f, VIII, 0.0f, 1.0f, FALSUM);
    statua_structor_tubus(f->s, partes_materia(f, cortex), _v(x,
        y + alta * 0.85f, z), radius * 0.42f, _v(x, y + alta, z),
        radius * 0.42f, VI, 0.0f, 1.0f, FALSUM);
}

/* vas ventrosum collo longo in latus flexo */
interior vacuum
_retortam_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans PartesAnulus SEDES[] = {
        { 0.0f, 0.34f }, { 0.1f, 0.34f }, { 0.12f, 0.24f }
    };
    hic_manens constans PartesAnulus LIQUOR[] = {
        { 0.08f, 0.26f }, { 0.2f, 0.46f }, { 0.38f, 0.56f },
        { 0.54f, 0.49f }
    };
    hic_manens constans PartesAnulus VITRUM[] = {
        { 0.54f, 0.49f }, { 0.64f, 0.38f }, { 0.74f, 0.2f }
    };
    PartesColor vitrum = partes_color(f, 206.0f, 226.0f, 232.0f, 0.03f);
    PartesColor aes = partes_color(f, 188.0f, 132.0f, 62.0f, 0.05f);
    constans f32* c = LIQUORES[varietas % VARII];
            s32 lux = partes_lucem(f, c[ZEPHYRUM], c[I], c[II]);

    _tornare(f, aes, SEDES, III);
    _tornare(f, _ex_tabula(f, LIQUORES, varietas, 0.05f), LIQUOR, IV);
    _tornare(f, vitrum, VITRUM, III);
    statua_structor_tubus(f->s, partes_materia(f, vitrum), _v(0.0f,
        0.72f, 0.0f), 0.2f, _v(0.5f, 0.74f, 0.0f), 0.12f, VIII, 0.0f,
        1.0f, FALSUM);
    statua_structor_tubus(f->s, partes_materia(f, vitrum), _v(0.46f,
        0.76f, 0.0f), 0.12f, _v(1.08f, 0.36f, 0.0f), 0.06f, VIII, 0.0f,
        1.0f, FALSUM);
    statua_structor_gleba(f->s, lux, _v(0.16f, 0.32f, 0.5f), _v(0.07f,
        0.07f, 0.05f), 0.0f, I);
    statua_structor_gleba(f->s, lux, _v(-0.2f, 0.24f, 0.46f), _v(0.05f,
        0.05f, 0.05f), 0.0f, II);
}

interior vacuum
_mortarium_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus CORPUS[] = {
        { 0.0f, 0.38f }, { 0.08f, 0.38f }, { 0.14f, 0.3f },
        { 0.4f, 0.54f }, { 0.62f, 0.62f }, { 0.62f, 0.48f },
        { 0.44f, 0.4f }
    };
    hic_manens constans PartesAnulus PULVIS[] = {
        { 0.4f, 0.1f }, { 0.5f, 0.44f }
    };
    PartesColor lapis = partes_color(f, 196.0f, 196.0f, 204.0f, 0.04f);

    _tornare(f, lapis, CORPUS, VII);
    _tornare(f, partes_color(f, 126.0f, 176.0f, 82.0f, 0.04f), PULVIS,
        II);
    statua_structor_tubus(f->s, partes_materia(f, lapis), _v(0.05f,
        0.44f, 0.0f), 0.14f, _v(0.5f, 1.0f, -0.1f), 0.08f, VIII, 0.0f,
        1.0f, FALSUM);
}

interior vacuum
_horologium_fingere (
    PartesFaber* f)
{
    hic_manens constans PartesAnulus IMUM[] = {
        { 0.0f, 0.44f }, { 0.12f, 0.44f }
    };
    hic_manens constans PartesAnulus SUMMUM[] = {
        { 1.18f, 0.44f }, { 1.3f, 0.44f }
    };
    hic_manens constans PartesAnulus VITRUM[] = {
        { 0.12f, 0.31f }, { 0.36f, 0.3f }, { 0.65f, 0.06f },
        { 0.94f, 0.3f }, { 1.18f, 0.31f }
    };
    hic_manens constans PartesAnulus SABULUM[] = {
        { 0.12f, 0.325f }, { 0.3f, 0.32f }, { 0.4f, 0.27f }
    };
    PartesColor lignum = partes_color(f, 132.0f, 82.0f, 48.0f, 0.06f);
            i32 k;

    _tornare(f, lignum, IMUM, II);
    _tornare(f, lignum, SUMMUM, II);
    _tornare(f, partes_color(f, 206.0f, 226.0f, 232.0f, 0.02f), VITRUM,
        V);
    _tornare(f, partes_color(f, 236.0f, 196.0f, 112.0f, 0.03f),
        SABULUM, III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f64 a = (f64)k * 2.0944 + 0.5;

        partes_lapis(f, lignum, 0.37f * (f32)cos(a), 0.1f, 0.37f
            * (f32)sin(a), 0.07f, 1.1f, 0.07f);
    }
}

/* tripus, sub eo flamma, super eum ampulla bulliens */
interior vacuum
_foculum_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans PartesAnulus LUCERNA[] = {
        { 0.0f, 0.3f }, { 0.14f, 0.26f }, { 0.2f, 0.1f }
    };
    hic_manens constans PartesAnulus ANULUS[] = {
        { 0.64f, 0.42f }, { 0.72f, 0.42f }
    };
    hic_manens constans PartesAnulus LIQUOR[] = {
        { 0.72f, 0.4f }, { 0.94f, 0.36f }
    };
    hic_manens constans PartesAnulus VITRUM[] = {
        { 0.94f, 0.36f }, { 1.2f, 0.12f }, { 1.38f, 0.12f },
        { 1.4f, 0.18f }
    };
     PartesColor ferrum = partes_color(f, 76.0f, 80.0f, 96.0f, 0.05f);
     PartesColor aes = partes_color(f, 188.0f, 132.0f, 62.0f,
         0.05f);
    constans f32* c       = LIQUORES[varietas % VARII];
             s32  flamma  = partes_lucem(f, 255.0f, 176.0f, 84.0f);
             s32  lux     = partes_lucem(f, c[ZEPHYRUM], c[I], c[II]);
             i32  k;

    _tornare(f, aes, LUCERNA, III);
    statua_structor_gleba(f->s, flamma, _v(0.0f, 0.4f, 0.0f), _v(0.13f,
        0.22f, 0.13f), 0.1f, III);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f64 a = (f64)k * 2.0944 + 0.5;
        f32 x = (f32)cos(a);
        f32 z = (f32)sin(a);

        statua_structor_tubus(f->s, partes_materia(f, ferrum), _v(x
            * 0.6f, 0.0f, z * 0.6f), 0.05f, _v(x * 0.4f, 0.68f, z
            * 0.4f), 0.05f, V, 0.0f, 1.0f, FALSUM);
    }
    _tornare(f, ferrum, ANULUS, II);
    _tornare(f, _ex_tabula(f, LIQUORES, varietas, 0.04f), LIQUOR, II);
    _tornare(f, partes_color(f, 206.0f, 226.0f, 232.0f, 0.03f), VITRUM,
        IV);
    statua_structor_gleba(f->s, lux, _v(0.1f, 0.86f, 0.37f), _v(0.06f,
        0.06f, 0.04f), 0.0f, I);
    statua_structor_gleba(f->s, lux, _v(0.0f, 1.46f, 0.0f), _v(0.09f,
        0.08f, 0.09f), 0.0f, II);
}

/* fasciculus herbarum ligatus */
interior vacuum
_herbas_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans f32 FLORES[VARII][III] = {
        { 238.0f, 196.0f, 84.0f }, { 188.0f, 122.0f, 214.0f },
        { 236.0f, 120.0f, 132.0f }
    };
    PartesColor caulis  = partes_color(f, 104.0f, 152.0f, 74.0f, 0.12f);
    PartesColor folium  = partes_color(f, 84.0f, 136.0f, 70.0f, 0.12f);
    PartesColor flos    = _ex_tabula(f, FLORES, varietas, 0.05f);
            i32 k;

    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 u = ((f32)(k % III) - 1.0f) * 0.09f;
        f32 y = 0.07f + (f32)(k / III) * 0.08f;
        f32 e = u * 2.6f + partes_tremor(f, 0.05f);

        statua_structor_tubus(f->s, partes_materia(f, caulis),
            _v(-0.62f, y, u * 1.4f), 0.03f, _v(0.4f, y + 0.03f, e),
            0.025f, IV, 0.0f, 1.0f, FALSUM);
        statua_structor_gleba(f->s, partes_materia(f, k % II ? folium
            : flos), _v(0.42f + partes_tremor(f, 0.14f), y + 0.04f, e),
            _v(0.16f, 0.09f, 0.1f), 0.15f, k + I);
    }
    partes_lapis(f, partes_color(f, 200.0f, 164.0f, 108.0f, 0.03f),
        -0.2f, 0.0f, 0.0f, 0.12f, 0.31f, 0.4f);
}

/* lebes magnus, liquor lucens bullit */
interior vacuum
_lebetem_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans PartesAnulus CORPUS[] = {
        { 0.08f, 0.32f }, { 0.2f, 0.52f }, { 0.4f, 0.62f },
        { 0.62f, 0.56f }, { 0.68f, 0.6f }, { 0.76f, 0.6f },
        { 0.76f, 0.5f }, { 0.62f, 0.48f }
    };
    hic_manens constans PartesAnulus LIQUOR[] = {
        { 0.5f, 0.2f }, { 0.68f, 0.5f }
    };
     PartesColor  ferrum  = partes_color(f, 70.0f, 72.0f, 90.0f, 0.06f);
    constans f32* c       = LIQUORES[varietas % VARII];
             s32  lux     = partes_lucem(f, c[ZEPHYRUM], c[I], c[II]);
             i32  k;

    _tornare(f, ferrum, CORPUS, VIII);
    _tornare(f, _ex_tabula(f, LIQUORES, varietas, 0.03f), LIQUOR, II);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f64 a = (f64)k * 2.0944 + 0.5;

        partes_lapis(f, ferrum, 0.34f * (f32)cos(a), 0.0f, 0.34f
            * (f32)sin(a), 0.1f, 0.16f, 0.1f);
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        f64 a = (f64)k * 2.4;
        f32 r = 0.12f + 0.05f * (f32)k;

        statua_structor_gleba(f->s, lux, _v(r * (f32)cos(a), 0.69f, r
            * (f32)sin(a)), _v(0.05f + 0.012f * (f32)(k % III), 0.05f,
            0.06f), 0.0f, k + I);
    }
}

/* fornax lateribus structa, os ignitum +z spectat */
interior vacuum
_fornacem_fingere (
    PartesFaber* f)
{
    PartesColor later = partes_color(f, 164.0f, 92.0f, 70.0f, 0.12f);
    PartesColor calx = partes_color(f, 120.0f, 112.0f, 118.0f, 0.06f);
    PartesColor umbra = partes_color(f, 34.0f, 24.0f, 26.0f, 0.0f);
            s32 pruna = partes_lucem(f, 255.0f, 132.0f, 48.0f);
            s32 flamma = partes_lucem(f, 255.0f, 206.0f, 104.0f);
            i32 k;
            i32 j;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 y = 0.12f + (f32)k * 0.18f;

        per (j = ZEPHYRUM; j < IV; j++)
        {
            /* os inter ordines I et III patet */
            si (k >= I && k <= III && (j == I || j == II))
            {
                perge;
            }
            partes_lapis(f, later, -0.51f + (f32)j * 0.34f, y, 0.46f,
                0.32f, 0.165f, 0.14f);
        }
        partes_lapis(f, later, 0.0f, y, -0.06f, 1.3f - 0.02f
            * (f32)(k % II), 0.17f, 0.9f);
    }
    partes_lapis(f, calx, 0.0f, 0.0f, 0.0f, 1.4f, 0.12f, 1.1f);
    partes_lapis(f, calx, 0.0f, 1.2f, 0.0f, 1.4f, 0.11f, 1.1f);
    partes_lapis(f, umbra, 0.0f, 0.3f, 0.4f, 0.68f, 0.54f, 0.02f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 x = ((f32)k - 2.0f) * 0.13f;

        statua_structor_gleba(f->s, pruna, _v(x, 0.35f, 0.47f),
            _v(0.09f, 0.06f, 0.07f), 0.15f, k + I);
        si (k % II)
        {
            statua_structor_gleba(f->s, flamma, _v(x, 0.5f, 0.46f),
                _v(0.07f, 0.15f, 0.05f), 0.15f, k + I);
        }
    }
    partes_lapis(f, later, 0.0f, 1.3f, -0.1f, 0.56f, 0.6f, 0.56f);
    partes_lapis(f, calx, 0.0f, 1.88f, -0.1f, 0.66f, 0.12f, 0.66f);
}

/* aheneum magnum, collum in vas minus flexum */
interior vacuum
_alembicum_fingere (
    PartesFaber* f,
            i32  varietas)
{
    hic_manens constans PartesAnulus CORPUS[] = {
        { 0.0f, 0.44f }, { 0.14f, 0.5f }, { 0.6f, 0.52f },
        { 0.88f, 0.42f }, { 0.94f, 0.26f }, { 1.0f, 0.24f },
        { 1.12f, 0.36f }, { 1.28f, 0.3f }, { 1.42f, 0.12f }
    };
    hic_manens constans PartesAnulus FASCIA[] = {
        { 0.3f, 0.525f }, { 0.4f, 0.53f }
    };
    PartesColor metallum = partes_color(f, 206.0f, 122.0f, 74.0f,
        0.05f);
    PartesColor aes = partes_color(f, 236.0f, 186.0f, 78.0f, 0.04f);

    _tornare(f, metallum, CORPUS, IX);
    _tornare(f, aes, FASCIA, II);
    statua_structor_tubus(f->s, partes_materia(f, metallum), _v(0.0f,
        1.36f, 0.0f), 0.13f, _v(0.52f, 1.3f, 0.0f), 0.09f, VIII, 0.0f,
        1.0f, FALSUM);
    statua_structor_tubus(f->s, partes_materia(f, metallum), _v(0.5f,
        1.32f, 0.0f), 0.09f, _v(0.86f, 0.56f, 0.0f), 0.05f, VIII, 0.0f,
        1.0f, FALSUM);
    _ampullam_ponere(f, _ex_tabula(f, LIQUORES, varietas, 0.04f), 0.86f,
        0.0f, 0.0f, 0.22f, 0.6f);
}

/* pluteus cuius tabulae ampullas ferunt */
interior vacuum
_vasarium_fingere (
    PartesFaber* f,
            i32  varietas)
{
    PartesColor lignum  = partes_color(f, 122.0f, 78.0f, 46.0f, 0.06f);
    PartesColor umbra   = partes_color(f, 58.0f, 38.0f, 28.0f, 0.0f);
    PartesColor liquores[V];
            i32 k;
            i32 j;

    per (k = ZEPHYRUM; k < III; k++)
    {
        liquores[k] = _ex_tabula(f, LIQUORES, k + varietas, 0.05f);
    }
    liquores[III]  = partes_color(f, 226.0f, 62.0f, 92.0f, 0.05f);
    liquores[IV]   = partes_color(f, 246.0f, 178.0f, 66.0f, 0.05f);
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
        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 radius = 0.09f + sors_f32(&f->sors) * 0.035f;

            si (sors_intra(&f->sors, VII) == ZEPHYRUM)
            {
                perge;
            }
            _ampullam_ponere(f, liquores[sors_intra(&f->sors, V)],
                -0.56f + (f32)j * 0.28f, (f32)k * 0.455f + 0.07f, 0.06f,
                radius, 0.24f + sors_f32(&f->sors) * 0.1f);
        }
    }
}


/* ==================================================
 * Mensa
 * ================================================== */

/* linteum: tabula plana, limbus, latera plicata usque ad solum */
interior Statua*
_mensam_fingere (
    PartesFaber* f,
            b32  officina,
            b32  ludus)
{
            PartesColor album = ludus
                ? partes_color(f, 114.0f, 152.0f, 70.0f, 0.015f)
                : officina
                ? partes_color(f, 92.0f, 70.0f, 124.0f, 0.02f)
                : partes_color(f, 236.0f, 222.0f, 192.0f, 0.015f);
            PartesColor rubrum = ludus
                ? partes_color(f, 222.0f, 206.0f, 160.0f, 0.02f)
                : officina
                ? partes_color(f, 226.0f, 178.0f, 82.0f, 0.03f)
                : partes_color(f, 176.0f, 60.0f, 54.0f, 0.03f);
            PartesColor latus = ludus
                ? partes_color(f, 124.0f, 60.0f, 54.0f, 0.04f)
                : officina
                ? partes_color(f, 80.0f, 60.0f, 110.0f, 0.03f)
                : partes_color(f, 224.0f, 206.0f, 174.0f, 0.03f);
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
                           s32 m = j == I ? rubrum.prima
                               : j && ludus ? latus.prima : album.prima;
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
    si (ludus)
    {
        harena_ludicri_tabulam_pingere(f, h);
    }
    redde partes_finire(f);
}

interior Statua*
_rem_fingere (
              Piscina* piscina,
    HarenaCameraGenus  camera,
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
        casus HARENA_RES_RETORTA:
            _retortam_fingere(&f, varietas);
            frange;
        casus HARENA_RES_MORTARIUM:
            _mortarium_fingere(&f);
            frange;
        casus HARENA_RES_HOROLOGIUM:
            _horologium_fingere(&f);
            frange;
        casus HARENA_RES_FOCULUS:
            _foculum_fingere(&f, varietas);
            frange;
        casus HARENA_RES_HERBAE:
            _herbas_fingere(&f, varietas);
            frange;
        casus HARENA_RES_LEBES:
            _lebetem_fingere(&f, varietas);
            frange;
        casus HARENA_RES_FORNAX:
            _fornacem_fingere(&f);
            frange;
        casus HARENA_RES_ALEMBICUM:
            _alembicum_fingere(&f, varietas);
            frange;
        casus HARENA_RES_VASARIUM:
            _vasarium_fingere(&f, varietas);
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
            redde _mensam_fingere(&f, camera
                == HARENA_CAMERA_OFFICINAE, camera
                == HARENA_CAMERA_LUDI);
        casus HARENA_RES_COLUMNA:
            _columnam_fingere(&f);
            frange;
        casus HARENA_RES_CRYSTALLUS:
            _crystallum_fingere(&f, varietas);
            frange;
        casus HARENA_RES_SAXUM:
            _saxum_fingere(&f);
            frange;
        casus HARENA_RES_RUDERA:
            _rudera_fingere(&f);
            frange;
        casus HARENA_RES_LATER:
        casus HARENA_RES_CUBUS:
        casus HARENA_RES_PINNA:
        casus HARENA_RES_TRABS:
        casus HARENA_RES_CONUS:
        casus HARENA_RES_TECTUM:
        casus HARENA_RES_ALEA:
        casus HARENA_RES_ARBOR:
        casus HARENA_RES_HEROS:
        casus HARENA_RES_HOSTIS:
        casus HARENA_RES_BALLISTA:
            si (!harena_ludicrum_fingere(&f, genus, varietas))
            {
                redde NIHIL;
            }
            frange;
        casus HARENA_RES_FORMAE:
        casus HARENA_RES_SPORA:
        casus HARENA_RES_GENERA:
        ordinarius:
            redde NIHIL;
    }
    redde partes_finire(&f);
}


/* ==================================================
 * Locus
 * ================================================== */

/* @longitudo, @latitudo: quartae */
interior b32
_partem_struere (
     HarenaVoragoPictura* p,
             PartisGenus  genus,
                     i32  longitudo,
                     i32  latitudo,
             HarenaForma* forma)
{
    PartisForma f = partes_hypogei_forma(genus);
    PartesThema thema = p->v->profunditas % II
        || p->v->genus == HARENA_CAMERA_OFFICINAE ? PARTES_CELLA
        : PARTES_CAVERNA;
         Statua* statua;

    f.longitudo = longitudo ? longitudo : f.longitudo;
    si (genus == PARS_SOLUM)
    {
        f.latitudo  = latitudo;
        f.imum      = -VIII;
    }
    statua = partes_hypogei_struere(p->piscina, thema, &f);
    si (statua && genus == PARS_SOLUM)
    {
        fauces_solum_aperire(statua);
    }
    redde _formare(p->piscina, statua, forma);
}

/* muri eiusdem longitudinis unam statuam habent */
interior b32
_muros_struere (
    HarenaVoragoPictura* p)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < MURI_QUANTI; k++)
    {
        per (j = ZEPHYRUM; j < k; j++)
        {
            si (MURI[j].quartae == MURI[k].quartae)
            {
                frange;
            }
        }
        si (j < k)
        {
            p->muri[k] = p->muri[j];
        }
        alioquin si (!_partem_struere(p, MURI[k].quartae ? PARS_MURUS
                     : PARS_ANGULUS, MURI[k].quartae, ZEPHYRUM,
                     &p->muri[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* scalae quae sub murum descendunt: aperti medium posterius in origine,
 * gradus ad -z; foramine perforantur */
interior b32
_scalas_struere (
    HarenaVoragoPictura* p)
{
    PartesFaber  f;
    PartesColor  lapis;
    PartesColor  ora;
            s32  nigra;
            s32  flamma;
         Statua* statua;
            f32  a = HARENA_SCALARUM_LATA;
            f32  c = HARENA_SCALARUM_LONGA;
            i32  k;

    si (!partes_fabrum_parare(&f, p->piscina, V))
    {
        redde FALSUM;
    }
    lapis   = _lapis_color(&f, 1.25f);
    ora     = _lapis_color(&f, 1.6f);
    nigra   = partes_lucem(&f, 4.0f, 5.0f, 8.0f);
    flamma  = partes_lucem(&f, 255.0f, 196.0f, 110.0f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 alta = 2.0f - 0.36f * (f32)(k + I);

        partes_lapis(&f, lapis, 0.0f, -2.2f, c - 0.25f - 0.5f * (f32)k,
            a * 2.0f, alta + 0.2f, 0.5f);
    }
    statua_structor_capsa(f.s, nigra, _v(0.0f, -2.2f, -0.65f),
        _v(a * 2.0f, 2.2f, 0.1f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = k ? a + 0.14f : -a - 0.14f;

        partes_lapis(&f, ora, x, 0.0f, c * 0.5f, 0.28f, 0.16f, c);
        partes_lapis(&f, ora, x, 0.0f, c + 0.05f, 0.4f, 0.95f, 0.4f);
        statua_structor_gleba(f.s, flamma, _v(x, 1.2f, c + 0.05f),
            _v(0.14f, 0.24f, 0.14f), 0.15f, k + I);
    }
    statua = partes_finire(&f);
    si (statua)
    {
        fauces_solum_aperire(statua);
    }
    redde _formare(p->piscina, statua, &p->scalae);
}

/* extra muros, ne puteus foris videatur */
interior b32
_tenebras_struere (
    HarenaVoragoPictura* p,
                    i32  scaena)
{
    PartesFaber f;
            f32 a = HARENA_CAMERAE_LONGA + 0.9f;
            f32 c = HARENA_CAMERAE_LATA + 0.9f;
            s32 nigra;
            i32 k;

    si (!partes_fabrum_parare(&f, p->piscina, III))
    {
        redde FALSUM;
    }
    nigra = partes_lucem(&f, 13.0f, 17.0f, 23.0f);
    per (k = ZEPHYRUM; scaena == I && k < VI; k++)
    {
        constans f32* t = TENEBRAE_AULAE[k];

        statua_structor_capsa(f.s, nigra, _v(t[ZEPHYRUM], -0.47f, t[I]),
            _v(t[II], 0.5f, t[III]));
    }
    per (k = ZEPHYRUM; scaena == ZEPHYRUM && k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        statua_structor_capsa(f.s, nigra, _v(u * (a + 20.0f), -0.47f,
            0.0f), _v(40.0f, 0.5f, 90.0f));
        statua_structor_capsa(f.s, nigra, _v(0.0f, -0.47f,
            u * (c + 20.0f)), _v(a * 2.0f, 0.5f, 40.0f));
    }
    si (scaena == II)
    {
        /* sub scalis: planum unum */
        statua_structor_capsa(f.s, nigra, _v(0.0f, -3.2f, 0.0f),
            _v(90.0f, 0.5f, 90.0f));
    }
    redde _formare(p->piscina, partes_finire(&f),
        &p->tenebrae[scaena]);
}

interior b32
_locum_struere (
    HarenaVoragoPictura* p)
{
    PartesFaber f;
    PartesColor ferrum;
            s32 flamma;
            i32 k;

    per (k = ZEPHYRUM; k < SOLA_QUANTA; k++)
    {
        si (!_partem_struere(p, PARS_SOLUM, SOLA[k].longitudo,
            SOLA[k].latitudo, &p->sola[k]))
        {
            redde FALSUM;
        }
    }
    si (   !_muros_struere(p) || !_scalas_struere(p)
        || !_tenebras_struere(p, ZEPHYRUM) || !_tenebras_struere(p, I)
        || !_tenebras_struere(p, II)
        || !partes_fabrum_parare(&f, p->piscina, IV))
    {
        redde FALSUM;
    }
    ferrum = partes_color(&f, 70.0f, 78.0f, 92.0f, 0.03f);
    flamma = partes_lucem(&f, 255.0f, 196.0f, 110.0f);
    partes_lapis(&f, ferrum, 0.0f, 0.75f, 0.12f, 0.3f, 0.12f, 0.3f);
    statua_structor_gleba(f.s, flamma, _v(0.0f, 1.05f, 0.12f),
        _v(0.13f, 0.2f, 0.13f), 0.15f, I);
    redde _formare(p->piscina, partes_finire(&f), &p->lucerna)
        && _formare(p->piscina, fauces_puteum_struere(p->piscina,
        p->v->genus == HARENA_CAMERA_LUDI ? GRAMEN : LINTEUM,
        (i32)(magnitudo(LINTEUM) / magnitudo(LINTEUM[ZEPHYRUM]))),
        &p->putei[ZEPHYRUM])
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
    i32 k;
    i32 j;

    si (!p->piscina)
    {
        redde;
    }
    _formas_dimittere(sp, &p->res[ZEPHYRUM][ZEPHYRUM],
        HARENA_RES_FORMAE * VARII);
    _formas_dimittere(sp, &p->mensa_aperta, I);
    _formas_dimittere(sp, p->sola, SOLA_QUANTA);
    per (k = ZEPHYRUM; k < MURI_QUANTI; k++)
    {
        per (j = ZEPHYRUM; j < k; j++)
        {
            si (p->muri[j].statua == p->muri[k].statua)
            {
                p->muri[k].statua = NIHIL;    /* communis: semel */
                frange;
            }
        }
    }
    _formas_dimittere(sp, p->muri, MURI_QUANTI);
    _formas_dimittere(sp, &p->scalae, I);
    _formas_dimittere(sp, p->tenebrae, III);
    _formas_dimittere(sp, &p->lucerna, I);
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
        n->adest[II][k] = v->phasis >= HARENA_VORAGO_RECESSUS
            && k < v->aula.scaena.numerus
            && harena_vorago_rei_situs(v, &v->aula.scaena, k,
            &n->situs[II][k]);
    }
    si (!harena_vorago_foramen(v, &n->foramen, &n->radius))
    {
        n->radius = 0.0f;
    }
    t = v->phasis == HARENA_VORAGO_TRANSITUS
        || v->phasis == HARENA_VORAGO_RECESSUS ? (f32)v->gradus
        / (f32)HARENA_VORAGO_TRANSITUS_GRADUS : 0.0f;
    n->recessus = t * t * (3.0f - 2.0f * t)
        + (v->phasis < HARENA_VORAGO_CAMERA ? 0.0f
        : v->phasis < HARENA_VORAGO_AULA ? 1.0f : 2.0f);
    n->conclave = harena_vorago_persona(v);
    t = v->apertio < HARENA_VORAGO_APERTIO_GRADUS ? (f32)v->apertio
        / (f32)HARENA_VORAGO_APERTIO_GRADUS : 1.0f;
    n->apertio   = t * t * (3.0f - 2.0f * t);
    n->oculus_x  += (n->foramen.x - n->oculus_x) * SEQUELA * PUGNA_DT;
    n->oculus_z  += (n->foramen.z - n->oculus_z) * SEQUELA * PUGNA_DT;
    si (n->conclave != p->prior.conclave)
    {
        p->prior = *n;                /* sub tenebris transilit */
    }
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
                v->genus, (HarenaResGenus)k, j), &p->res[k][j]))
            {
                redde FALSUM;
            }
        }
    }
    aperta = _rem_fingere(p->piscina, v->genus, HARENA_RES_MENSA,
        ZEPHYRUM);
    si (aperta)
    {
        fauces_solum_aperire(aperta);
    }
    si (   !_formare(p->piscina, aperta, &p->mensa_aperta)
        || !_locum_struere(p))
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

b32
harena_vorago_punctum_visum (
    constans HarenaVoragoPictura* p,
                             f32  aspectus,
                             f32  mundi_x,
                             f32  mundi_y,
                             f32  mundi_z,
                             f32* x,
                             f32* y)
{
    constans HarenaOculusLateralis* o = &p->oculus;
                               f64  angulus = (f64)(o->inclinatio * PI
                                   / 180.0f);
                               f32 c = (f32)cos(angulus);
                               f32 s = (f32)sin(angulus);
                               f32 tangens = (f32)tan((f64)(o->campus
                                   * 0.5f * PI / 180.0f));
                               f32 d_x = mundi_x - o->x;
                               f32 d_y = mundi_y - o->y - o->distantia
                                   * s / c;
                               f32 d_z = mundi_z - o->z - o->distantia;
                               f32 ante = -d_y * s - d_z * c;

    si (ante < 0.1f)
    {
        redde FALSUM;
    }
    *x = 0.5f + 0.5f * d_x / (ante * tangens * aspectus);
    *y = 0.5f - 0.5f * (d_y * c - d_z * s) / (ante * tangens);
    redde VERUM;
}

vacuum
harena_vorago_oculus (
      HarenaVoragoPictura* p,
                      f32  pars,
    HarenaOculusLateralis* o)
{
                    f32 r = _inter(p->prior.recessus, p->nunc.recessus,
                        pars);
                    i32 basis = p->nunc.conclave ? III
                        : r >= 1.0f ? I : ZEPHYRUM;
    constans Conspectus* a = &CONSPECTUS[basis];
    constans Conspectus* b = basis == III ? a : a + I;
             Conspectus  ludi;
                    f32  sequela;
                    f32  x = _inter(p->prior.oculus_x, p->nunc.oculus_x,
                        pars);
                    f32 z = _inter(p->prior.oculus_z, p->nunc.oculus_z,
                        pars);

    si (basis == ZEPHYRUM && p->v->genus == HARENA_CAMERA_LUDI)
    {
        f32 t = _inter(p->prior.apertio, p->nunc.apertio, pars);

        ludi.y = _inter(IN_ATRIO.y, LUDENTIUM.y, t);
        ludi.z = _inter(IN_ATRIO.z, LUDENTIUM.z, t);
        ludi.distantia = _inter(IN_ATRIO.distantia, LUDENTIUM.distantia,
            t);
        ludi.inclinatio = _inter(IN_ATRIO.inclinatio,
            LUDENTIUM.inclinatio, t);
        ludi.sequela  = _inter(IN_ATRIO.sequela, LUDENTIUM.sequela, t);
        a             = &ludi;
    }
    r        = basis == III ? 0.0f : r - (f32)basis;
    sequela  = _inter(a->sequela, b->sequela, r);
    p->pars  = pars;
    o->x     = x * sequela;
    o->y     = _inter(a->y, b->y, r);
    o->z           = _inter(a->z, b->z, r) + (z - HARENA_MENSAE_Z)
        * sequela;
    o->distantia   = _inter(a->distantia, b->distantia, r);
    o->inclinatio  = _inter(a->inclinatio, b->inclinatio, r);
    o->campus      = OCULI_CAMPUS;
    o->sine_solo   = FALSUM;
    o->gyrus       = 0.0f;
    o->tenebrae    = 0.0f;
    p->oculus      = *o;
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

interior StereometriaMatrix
_rei_locatio (
    constans HarenaVoragoPictura* p,
                             i32  s,
                             i32  k,
                             f32  scala)
{
    constans CorporaSitus* nunc   = &p->nunc.situs[s][k];
    constans CorporaSitus* prior  = p->prior.adest[s][k]
        ? &p->prior.situs[s][k] : nunc;

    redde stereometria_ex_trs(stereometria_miscere(prior->positio,
        nunc->positio, p->pars), stereometria_quaternio_slerp(
        prior->versio, nunc->versio, p->pars), _v(scala, scala, scala));
}

b32
harena_vorago_heros_visus (
    constans HarenaVoragoPictura* p,
                             i32  index,
              StereometriaMatrix* locus,
                             i32* varietas)
{
    constans HarenaVoragoScaena* s = &p->v->mensa;
                            i32  k;

    si (p->v->phasis > HARENA_VORAGO_TRANSITUS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        si (s->res[k].genus != HARENA_RES_HEROS || index-- > ZEPHYRUM)
        {
            perge;
        }
        si (   !p->nunc.adest[ZEPHYRUM][k]
            || p->nunc.situs[ZEPHYRUM][k].positio.y
            < HARENA_MENSAE_ALTA + ULTIMUM_VISUM * p->nunc.radius)
        {
            redde FALSUM;
        }
        *varietas = s->res[k].varietas;
        *locus = stereometria_multiplicare(_rei_locatio(p, ZEPHYRUM, k,
            HARENA_VORAGO_SCALA), stereometria_ex_trs(_v(0.0f,
            HARENA_BASIS_ALTA, 0.0f),
            stereometria_quaternio_identitas(),
            _v(PERSONAE_PARS, PERSONAE_PARS, PERSONAE_PARS)));
        redde VERUM;
    }
    redde FALSUM;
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
        _locare(index, forma, _rei_locatio(p, s, k, scala));
    }
}

/* praesensne locus hic est? */
interior b32
_locus_patet (
    constans HarenaVoragoPictura* p,
                           Locus  locus)
{
    b32 aula = p->v->phasis >= HARENA_VORAGO_RECESSUS;

    si (p->v->phasis == HARENA_VORAGO_SCALAE)
    {
        redde locus == LOCUS_CONCLAVIS;
    }
    commutatio (locus)
    {
        casus LOCUS_CAMERAE:
            redde !aula;
        casus LOCUS_AULAE:
            redde aula;
        casus LOCUS_PORTAE:
            redde p->v->phasis == HARENA_VORAGO_RECESSUS;
        casus LOCUS_OMNIS:
            redde VERUM;
        casus LOCUS_CONCLAVIS:
        ordinarius:
            redde FALSUM;
    }
}

vacuum
harena_vorago_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    /* x, z (muri frons) */
    hic_manens constans f32 LUCERNAE[][II] = {
        { -6.6f, -6.0f }, { -2.2f, -6.0f }, { 2.2f, -6.0f },
        { 6.6f, -6.0f }, { 13.0f, -9.0f }, { 18.5f, -9.0f },
        { 25.5f, -9.0f }, { 30.5f, -9.0f }, { -24.0f, -6.0f },
        { -12.0f, -6.0f }, { -3.4f, -4.0f }, { 3.4f, -4.0f }
    };
    HarenaVoragoPictura* p = (HarenaVoragoPictura*)datum;
     StereometriaVector  locus;
                    f32  radius;
                    f32  mersio;
                    b32  aula;
                    b32  conclave;
                    i32  k;

    (vacuum)mundi;
    si (!p->v)
    {
        redde;
    }
    conclave  = p->v->phasis == HARENA_VORAGO_SCALAE;
    aula      = !conclave && p->v->phasis >= HARENA_VORAGO_RECESSUS;
    mersio    = (_inter(p->prior.recessus, p->nunc.recessus, p->pars)
        - 1.0f) * PORTAE_ALTAE;
    per (k = ZEPHYRUM; k < SOLA_QUANTA; k++)
    {
        si (_locus_patet(p, SOLA[k].locus))
        {
            harena_formam_locare(index, &p->sola[k], SOLA[k].x, 0.0f,
                SOLA[k].z, 0.0f);
        }
    }
    per (k = ZEPHYRUM; k < MURI_QUANTI; k++)
    {
        constans Murus* m = &MURI[k];

        si (_locus_patet(p, m->locus))
        {
            harena_formam_locare(index, &p->muri[k], m->x, m->demissus
                ? -DEMISSIO : m->locus == LOCUS_PORTAE ? -mersio : 0.0f,
                m->z, (f32)m->versus * PI * 0.5f);
        }
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(LUCERNAE)
        / magnitudo(LUCERNAE[ZEPHYRUM])); k++)
    {
        si (conclave ? k >= X : k < (aula ? (i32)X : (i32)IV))
        {
            harena_formam_locare(index, &p->lucerna,
                LUCERNAE[k][ZEPHYRUM], 0.0f, LUCERNAE[k][I], 0.0f);
        }
    }
    harena_formam_locare(index, &p->tenebrae[conclave ? II : aula ? I
        : ZEPHYRUM], 0.0f, 0.0f, 0.0f, 0.0f);
    si (aula)
    {
        harena_formam_locare(index, &p->scalae, HARENA_RUDERUM_X, 0.0f,
            -HARENA_CAMERAE_LATA, 0.0f);
        _res_locare(p, index, II, &p->v->aula.scaena, 1.0f);
    }
    alioquin si (conclave)
    {
        harena_formam_locare(index, &p->scalae, 0.0f, 0.0f,
            -HARENA_CONCLAVIS_LATA, 0.0f);
    }
    alioquin
    {
        _res_locare(p, index, ZEPHYRUM, &p->v->mensa,
            HARENA_VORAGO_SCALA);
        _res_locare(p, index, I, &p->v->camera, 1.0f);
    }
    si (_foramen(p, &locus, &radius))
    {
        _locare(index, &p->putei[locus.y > 0.0f ? ZEPHYRUM : I],
            fauces_putei_situs(locus.x, locus.y, locus.z, radius));
    }
}
