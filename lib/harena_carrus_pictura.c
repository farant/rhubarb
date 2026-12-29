/* harena_carrus_pictura.c - vide harena_carrus_pictura.h */

#include "harena_carrus_pictura.h"
#include "harena_lateris_formae.h"
#include "harena_saltus_campus.h"
#include "sors.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define FERRI_Z          0.55f
#define TIBICINUM_ALTUM  24.0f    /* infra quadrum etiam in montibus */
#define TRABIUM          VIII
#define TIGNORUM_PASSUS  0.7f
#define TIBICINUM_LATUS  3.25f
#define ROTAE_RADIUS     0.24f
#define ROTAE_X          0.58f
#define MURI_LATUS       16.0f
#define MURI_ALTUM       14.0f
#define MURI_Z           (-6.0f)
#define MURI_VARII       III
#define SAXA_VARIA       III
#define LUCERNAE_Z       (-1.3f)
#define INCLINATIO       9.0f
#define RECESSUS         1.12f    /* paulo longius quam saltator: via
                                   * praevideatur */
#define VISA_ULTRA       18.0f    /* ad amplitudinem I */
#define SCALAE_POST      7.0f     /* post metam */
#define CLIVI_CELERITAS  0.25f    /* carrus ad clivum se vertit */
#define FAVILLAE_ILLISUS XVIII    /* post saltum */
#define ARDOR_PLANI      0.45f    /* favillae per gradum */
#define ARDOR_CLIVI      2.2f

#define PI               3.14159265f
#define TERGI_DISTANTIA  8.5f     /* oculus post carrum */
#define TERGI_SECUNDI    3.5f     /* additur ubi carrus alter sequitur */
#define TERGI_INCLINATIO 19.0f
#define TERGI_CAMPUS     58.0f
#define TERGI_LIBRA      (-0.4f)  /* medium picturae humilius */
#define VISA_ANTE        96.0f    /* a tergo longe prospicitur */
#define MURUS_DEXTER_Z   7.0f
#define MURI_RECESSUS     30.0f    /* murus dexter dum oculus a latere */
#define MUROS_ANTE       V        /* additi, a tergo */
#define FUNDI_ANTE       110.0f
#define FUNDI_ALTUM      70.0f
#define FUNDI_LATUS      240.0f
#define FUNDI_INFRA      23.0f
#define APERTURAE_PARTES X
#define ARCUUM_PASSUS    24.0f
#define ARCUS_LATUS      4.7f
#define ARCUS_ALTUS      5.6f

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 clivus;                   /* angulus */
} Locus;

structura HarenaCarrusPictura {
                  Piscina* piscina;   /* soli huius; NIHIL: nullum */
    constans HarenaCarrus* c;
              HarenaForma  tractus[HARENA_CARRUS_TRACTUS];
              HarenaForma  carri[PUGNA_ATHLETAE];
              HarenaForma  rota;
              HarenaForma  saxa[SAXA_VARIA];
              HarenaForma  stalactites[SAXA_VARIA];
              HarenaForma  glans;
              HarenaForma  lucerna;
              HarenaForma  lucerna_accensa;
              HarenaForma  scala;
              HarenaForma  apertura;      /* ferra discedunt */
              HarenaForma  latera;        /* ferra duo, modulus unus */
              HarenaForma  arcus;
              HarenaForma  trabs;
              HarenaForma  fundum;
              HarenaForma  plaustrum;
              HarenaForma  muri[MURI_VARII];
                    Locus  prior[PUGNA_ATHLETAE];
                    Locus  nunc[PUGNA_ATHLETAE];
                      b32  abfuit[PUGNA_ATHLETAE];
                      f32  volvit[PUGNA_ATHLETAE];  /* gradu priore */
                      f32  favillae[PUGNA_ATHLETAE]; /* debitae */
                      i32  axis;            /* alternis */
                      f32  oculus_x_prior;
                      f32  oculus_y_prior;
                      f32  oculus_x;
                      f32  oculus_y;
                      f32  amplitudo_prior;
                      f32  amplitudo;
                      f32  amplitudo_nunc;   /* huius quadri */
                      f32  oculus_z_prior;
                      f32  oculus_z;
                      f32  conversio_prior;
                      f32  conversio;
                      f32  conversio_nunc;   /* huius quadri */
                      f32  secessus;         /* 0 .. TERGI_SECUNDI */
                      f32  pars;
                      f32  medium_x;
                      f32  medium_y;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}


/* ==================================================
 * Formae
 * ================================================== */

/* origo: initium tractus */
interior b32
_tractum_struere (
             HarenaCarrusPictura* p,
    constans HarenaCarrusTractus* t,
                     HarenaForma* forma)
{
    StatuaStructor* s        = statua_structor_creare(p->piscina);
               s32  ferrum   = statua_structor_materia(s, 150.0f,
                   164.0f,
                   180.0f, FALSUM);
               s32 ligna[II];
               s32 tibicen  = statua_structor_materia(s, 104.0f, 72.0f,
                   46.0f, FALSUM);
               f32 l       = t->x_finis - t->x_initii;
               f32 clivus  = (t->y_finis - t->y_initii) / l;
               f32 x;
               i32 k;

    ligna[ZEPHYRUM]  = statua_structor_materia(s, 150.0f, 104.0f, 62.0f,
        FALSUM);
    ligna[I]         = statua_structor_materia(s, 128.0f, 86.0f, 52.0f,
        FALSUM);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = k ? FERRI_Z : -FERRI_Z;

        /* summum ferri: y = 0; trabs sub eo totam viam portat */
        statua_structor_tubus(s, ferrum, _v(0.0f, -0.07f, z), 0.09f,
            _v(l, clivus * l - 0.07f, z), 0.09f, IV, 0.0f, 1.0f, VERUM);
        statua_structor_tubus(s, tibicen, _v(0.0f, -0.42f, z), 0.17f,
            _v(l, clivus * l - 0.42f, z), 0.17f, IV, 0.0f, 1.0f, VERUM);
    }
    /* tigna et tibicines in quadris mundi, ne in tractibus vicinis
     * geminentur aut desint */
    k = (i32)(s32)ceil((f64)((t->x_initii + 60.0f) / TIGNORUM_PASSUS));
    per (x = (f32)k * TIGNORUM_PASSUS - 60.0f - t->x_initii; x < l;
        x += TIGNORUM_PASSUS, k++)
    {
        si (   (t->liber_initio && x < 0.4f)
            || (t->liber_fine && x > l - 0.4f))
        {
            perge;                /* ibi trabs rubra est */
        }
        statua_structor_capsa(s, ligna[k % II], _v(x, clivus * x
            - 0.28f, 0.0f), _v(0.34f, 0.13f, 1.75f));
    }
    x = (f32)ceil((f64)(t->x_initii / TIBICINUM_LATUS))
        * TIBICINUM_LATUS - t->x_initii;
    per (; x < l; x += TIBICINUM_LATUS)
    {
        f32 y = clivus * x - 0.45f;

        per (k = ZEPHYRUM; k < II; k++)
        {
            statua_structor_capsa(s, tibicen, _v(x, y - TIBICINUM_ALTUM,
                k ? FERRI_Z : -FERRI_Z), _v(0.24f, TIBICINUM_ALTUM,
                0.24f));
        }
        per (k = ZEPHYRUM; k < TRABIUM; k++)
        {
            f32 h = y - 1.2f - (f32)k * 2.6f;

            statua_structor_capsa(s, ligna[k % II], _v(x, h, 0.0f),
                _v(0.16f, 0.18f, 1.5f));
            si (x + TIBICINUM_LATUS < l)
            {
                statua_structor_tubus(s, ligna[I], _v(x, h, FERRI_Z),
                    0.07f, _v(x + TIBICINUM_LATUS, h - 2.0f, FERRI_Z),
                    0.07f, IV, 0.0f, 1.0f, VERUM);
            }
        }
    }
    /* finis liber: trabs rubra, lacuna a longe legitur */
    per (k = ZEPHYRUM; k < II; k++)
    {
        si (k ? t->liber_fine : t->liber_initio)
        {
            statua_structor_capsa(s, statua_structor_materia(s, 214.0f,
                92.0f, 60.0f, FALSUM), _v(k ? l - 0.1f : 0.1f, (k
                ? clivus * l : 0.0f) - 0.3f, 0.0f), _v(0.2f, 0.2f,
                1.85f));
        }
    }
    redde harena_formam_finire(p->piscina, s, forma, -I);
}

/* origo: rotae in ferro. Latera humilia, ut persona videatur */
interior b32
_carrum_struere (
    HarenaCarrusPictura* p,
                    i32  lusor)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  lignum = statua_structor_materia(s, 162.0f, 104.0f,
                   62.0f, FALSUM);
               s32 tabula = statua_structor_materia(s, 132.0f, 82.0f,
                   50.0f, FALSUM);
               s32 ferrum = statua_structor_materia(s, 92.0f, 102.0f,
                   120.0f, FALSUM);
               s32 margo = lusor
                   ? statua_structor_materia(s, 92.0f, 168.0f, 236.0f,
                       FALSUM)
                   : statua_structor_materia(s, 232.0f, 94.0f, 78.0f,
                       FALSUM);
               i32 k;

    statua_structor_capsa(s, ferrum, _v(0.0f, 0.24f, 0.0f), _v(1.7f,
        0.14f, 1.1f));
    statua_structor_capsa(s, tabula, _v(0.0f, 0.36f, 0.0f), _v(1.6f,
        0.09f, 1.2f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 y = 0.4f + (f32)k * 0.2f;
        f32 l = 1.72f + (f32)k * 0.1f;
        i32 j;

        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 signum = j ? 1.0f : -1.0f;

            statua_structor_capsa(s, k % II ? tabula : lignum, _v(0.0f,
                y, signum * 0.62f), _v(l, 0.185f, 0.1f));
            statua_structor_capsa(s, k % II ? lignum : tabula,
                _v(signum * (l * 0.5f - 0.05f), y, 0.0f), _v(0.1f,
                0.185f, 1.2f));
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 signum = k ? 1.0f : -1.0f;

        statua_structor_capsa(s, margo, _v(0.0f, 0.79f, signum * 0.62f),
            _v(1.94f, 0.11f, 0.16f));
        statua_structor_capsa(s, margo, _v(signum * 0.91f, 0.79f, 0.0f),
            _v(0.14f, 0.11f, 1.24f));
        statua_structor_capsa(s, ferrum, _v(signum * 0.5f, 0.3f, 0.7f),
            _v(0.12f, 0.5f, 0.06f));
    }
    redde harena_formam_finire(p->piscina, s, &p->carri[lusor], -I);
}

/* origo: axis */
interior b32
_rotam_struere (
    HarenaCarrusPictura* p)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  ferrum = statua_structor_materia(s, 66.0f, 74.0f,
                   90.0f, FALSUM);
               s32 radii  = statua_structor_materia(s, 178.0f, 188.0f,
                   202.0f, FALSUM);
               i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = k ? FERRI_Z : -FERRI_Z;

        statua_structor_tubus(s, ferrum, _v(0.0f, 0.0f, z - 0.08f),
            ROTAE_RADIUS, _v(0.0f, 0.0f, z + 0.08f), ROTAE_RADIUS, X,
            0.0f, 1.0f, VERUM);
        statua_structor_capsa(s, radii, _v(0.0f, -0.17f, z + 0.1f),
            _v(0.07f, 0.34f, 0.06f));
        statua_structor_capsa(s, radii, _v(0.0f, -0.035f, z + 0.1f),
            _v(0.34f, 0.07f, 0.06f));
    }
    redde harena_formam_finire(p->piscina, s, &p->rota, -I);
}

/* ferrum cum trabe et tignis inter puncta duo; @z ferri medium */
interior vacuum
_ferra_ducere (
       StatuaStructor* s,
         constans s32* materiae,       /* ferrum, trabs, tignum */
                  f32  x_initii,
                  f32  z_initii,
                  f32  x_finis,
                  f32  z_finis)
{
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 d = k ? FERRI_Z : -FERRI_Z;

        statua_structor_tubus(s, materiae[ZEPHYRUM], _v(x_initii,
            -0.07f,
            z_initii + d), 0.09f, _v(x_finis, -0.07f, z_finis + d),
            0.09f, IV, 0.0f,
            1.0f, VERUM);
        statua_structor_tubus(s, materiae[I], _v(x_initii, -0.42f,
            z_initii + d),
            0.17f, _v(x_finis, -0.42f, z_finis + d), 0.17f, IV, 0.0f,
            1.0f,
            VERUM);
    }
}

interior vacuum
_materiae_ferri (
    StatuaStructor* s,
               s32* materiae)
{
    materiae[ZEPHYRUM]  = statua_structor_materia(s, 150.0f, 164.0f,
        180.0f, FALSUM);
    materiae[I]         = statua_structor_materia(s, 104.0f, 72.0f,
        46.0f, FALSUM);
    materiae[II]        = statua_structor_materia(s, 140.0f, 96.0f,
        58.0f, FALSUM);
}

/* origo: medium ferri ubi latera discedere incipiunt */
interior b32
_aperturam_struere (
    HarenaCarrusPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  materiae[III];
               i32  j;
               i32  k;

    _materiae_ferri(s, materiae);
    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 signum = j ? HARENA_SEMITAE_LATITUDO
            : -HARENA_SEMITAE_LATITUDO;

        per (k = ZEPHYRUM; k < APERTURAE_PARTES; k++)
        {
            f32 a = (f32)k / (f32)APERTURAE_PARTES;
            f32 b = (f32)(k + I) / (f32)APERTURAE_PARTES;
            f32 z = b * b * (3.0f - 2.0f * b) * signum;

            _ferra_ducere(s, materiae, a * HARENA_SEMITAE_APERTURA,
                a * a * (3.0f - 2.0f * a) * signum,
                b * HARENA_SEMITAE_APERTURA, z);
            statua_structor_capsa(s, materiae[II], _v(b
                * HARENA_SEMITAE_APERTURA, -0.29f, z), _v(0.34f, 0.12f,
                1.75f));
        }
    }
    redde harena_formam_finire(p->piscina, s, &p->apertura, -I);
}

interior b32
_latera_struere (
    HarenaCarrusPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  materiae[III];
               i32  j;
               i32  k;

    _materiae_ferri(s, materiae);
    per (j = ZEPHYRUM; j < II; j++)
    {
        f32 z = j ? HARENA_SEMITAE_LATITUDO : -HARENA_SEMITAE_LATITUDO;

        _ferra_ducere(s, materiae, 0.0f, z, HARENA_SEMITAE_MODULUS, z);
        per (k = ZEPHYRUM; k < XVI; k++)
        {
            statua_structor_capsa(s, materiae[II], _v(((f32)k + 0.5f)
                * HARENA_SEMITAE_MODULUS / 16.0f, -0.28f, z), _v(0.34f,
                0.13f, 1.75f));
        }
        per (k = ZEPHYRUM; k < IV; k++)
        {
            statua_structor_capsa(s, materiae[I], _v(((f32)(k / II)
                + 0.5f) * HARENA_SEMITAE_MODULUS * 0.5f, -0.45f
                - TIBICINUM_ALTUM, z + (k % II ? FERRI_Z : -FERRI_Z)),
                _v(0.24f, TIBICINUM_ALTUM, 0.24f));
        }
    }
    redde harena_formam_finire(p->piscina, s, &p->latera, -I);
}

/* tigna fodinae super ferra tria: celeritatem ostendunt */
interior b32
_arcum_struere (
    HarenaCarrusPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lignum = statua_structor_materia(s, 122.0f, 82.0f,
                   50.0f, FALSUM);
               s32 lux = statua_structor_materia(s, 255.0f, 196.0f,
                   104.0f, FALSUM);
               i32 k;

    statua_structor_capsa(s, lignum, _v(0.0f, ARCUS_ALTUS, 0.0f),
        _v(0.5f, 0.5f, ARCUS_LATUS * 2.0f + 1.0f));
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = k ? ARCUS_LATUS : -ARCUS_LATUS;

        statua_structor_capsa(s, lignum, _v(0.0f, -TIBICINUM_ALTUM, z),
            _v(0.45f, TIBICINUM_ALTUM + ARCUS_ALTUS, 0.45f));
        statua_structor_tubus(s, lignum, _v(0.0f, ARCUS_ALTUS - 1.5f,
            z), 0.13f, _v(0.0f, ARCUS_ALTUS + 0.1f, z * 0.66f), 0.13f,
            IV, 0.0f, 1.0f, VERUM);
        statua_structor_gleba(s, lux, _v(-0.3f, ARCUS_ALTUS - 0.55f,
            z * 0.55f), _v(0.2f, 0.26f, 0.2f), 0.0f, k + I);
    }
    redde harena_formam_finire(p->piscina, s, &p->arcus, lux);
}

/* a tergo caelum in fine cavernae et sub via videretur */
interior b32
_fundum_struere (
    HarenaCarrusPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  atrum = statua_structor_materia(s, 14.0f, 17.0f,
                   24.0f, FALSUM);

    statua_structor_capsa(s, atrum, _v(FUNDI_ANTE, -FUNDI_ALTUM, 0.0f),
        _v(1.0f, FUNDI_ALTUM * 2.0f, FUNDI_LATUS));
    statua_structor_capsa(s, atrum, _v(FUNDI_ANTE * 0.5f, -FUNDI_INFRA,
        0.0f), _v(FUNDI_ANTE + 40.0f, 1.0f, FUNDI_LATUS));
    redde harena_formam_finire(p->piscina, s, &p->fundum, -I);
}

/* tabulae a summo pendent; ima rubra et alba: subeundum est */
interior b32
_trabem_struere (
    HarenaCarrusPictura* p)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  lignum = statua_structor_materia(s, 136.0f, 92.0f,
                   56.0f, FALSUM);
               s32 rubrum = statua_structor_materia(s, 226.0f, 74.0f,
                   58.0f, FALSUM);
               s32 album = statua_structor_materia(s, 238.0f, 232.0f,
                   214.0f, FALSUM);
               i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        statua_structor_capsa(s, lignum, _v(0.0f, -0.4f, k ? 1.03f
            : -1.03f), _v(0.2f, HARENA_SEMITAE_TRABIS_SUMMUM + 0.4f,
            0.18f));
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        statua_structor_capsa(s, k % II ? album : rubrum, _v(-0.03f,
            HARENA_SEMITAE_TRABIS_IMUM + 0.05f, ((f32)k - 2.0f) * 0.4f),
            _v(0.3f, 0.5f, 0.4f));
    }
    statua_structor_capsa(s, lignum, _v(0.0f, HARENA_SEMITAE_TRABIS_IMUM
        + 0.65f, 0.0f), _v(0.16f, 0.4f, 2.0f));
    redde harena_formam_finire(p->piscina, s, &p->trabs, -I);
}

/* plaustrum metallo oneratum; tergum rubrum: vitandum est */
interior b32
_plaustrum_struere (
    HarenaCarrusPictura* p,
                    i32  pallium)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
               s32  ferrum = statua_structor_materia(s, 86.0f, 94.0f,
                   110.0f, FALSUM);
               s32 costa = statua_structor_materia(s, 126.0f, 136.0f,
                   152.0f, FALSUM);
               s32 rubrum = statua_structor_materia(s, 226.0f, 74.0f,
                   58.0f, FALSUM);
               s32 lapis = harena_forma_lapis(s, pallium, 132.0f,
                   126.0f, 128.0f, 1.0f);
               s32 aurum = statua_structor_materia(s, 236.0f, 186.0f,
                   76.0f, FALSUM);
               f32 l = HARENA_SEMITAE_PLAUSTRI_DIMIDIUM;
              Sors sors;
               i32 k;

    sors_seminare(&sors, IX, LXXIII);
    statua_structor_capsa(s, ferrum, _v(0.0f, 0.4f, 0.0f), _v(l * 2.0f,
        1.5f, 1.7f));
    per (k = ZEPHYRUM; k < III; k++)
    {
        statua_structor_capsa(s, costa, _v(((f32)k - 1.0f) * l * 0.85f,
            0.36f, 0.0f), _v(0.16f, 1.6f, 1.84f));
    }
    statua_structor_capsa(s, costa, _v(0.0f, 1.82f, 0.0f), _v(l * 2.0f
        + 0.1f, 0.14f, 1.86f));
    /* crux rubra in tergo, quod lusor appropinquans videt */
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 z = k ? 0.68f : -0.68f;

        statua_structor_tubus(s, rubrum, _v(-l - 0.06f, 0.6f, z), 0.12f,
            _v(-l - 0.06f, 1.72f, -z), 0.12f, IV, 0.0f, 1.0f, VERUM);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = k / II ? l * 0.6f : -l * 0.6f;
        f32 z = k % II ? FERRI_Z : -FERRI_Z;

        statua_structor_tubus(s, ferrum, _v(x, 0.3f, z - 0.09f), 0.3f,
            _v(x, 0.3f, z + 0.09f), 0.3f, X, 0.0f, 1.0f, VERUM);
    }
    per (k = ZEPHYRUM; k < IX; k++)
    {
        f32 x = (sors_f32(&sors) - 0.5f) * l * 1.4f;
        f32 z = (sors_f32(&sors) - 0.5f) * 1.0f;
        f32 r = 0.3f + sors_f32(&sors) * 0.16f;

        statua_structor_gleba(s, k % III ? lapis : aurum, _v(x, 2.05f
            + sors_f32(&sors) * 0.25f, z), _v(r, r, r), 0.2f, k + I);
    }
    redde harena_formam_finire(p->piscina, s, &p->plaustrum, -I);
}

/* saxum cum cuspidibus rubris: periculum colore ut spinae */
interior b32
_saxum_struere (
    HarenaCarrusPictura* p,
                    i32  varietas,
                    i32  pallium)
{
    StatuaStructor* s     = statua_structor_creare(p->piscina);
               s32  lapis = harena_forma_lapis(s, pallium, 150.0f,
                   158.0f, 172.0f, 1.0f);
               s32 cuspis = statua_structor_materia(s, 226.0f, 88.0f,
                   66.0f, FALSUM);
              Sors sors;
               i32 k;

    sors_seminare(&sors, (i64)varietas + I, LXX);
    statua_structor_gleba(s, lapis, _v(0.0f, 0.22f, 0.0f), _v(0.46f,
        0.4f, 0.75f), 0.18f, varietas + I);
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 x = ((f32)k - 2.0f) * 0.15f;
        f32 z = (sors_f32(&sors) - 0.4f) * 0.9f;

        statua_structor_tubus(s, cuspis, _v(x * 0.7f, 0.3f, z * 0.7f),
            0.13f, _v(x * 1.5f, 0.68f + sors_f32(&sors) * 0.16f, z),
            0.015f, IV, 0.0f, 1.0f, VERUM);
    }
    redde harena_formam_finire(p->piscina, s, &p->saxa[varietas], -I);
}

/* origo: cuspis ima; sursum extra visum pergit */
interior b32
_stalactitem_struere (
    HarenaCarrusPictura* p,
                    i32  varietas,
                    i32  pallium)
{
    StatuaStructor* s     = statua_structor_creare(p->piscina);
               s32  lapis = harena_forma_lapis(s, pallium, 104.0f,
                   116.0f, 134.0f, 1.0f);
               s32 cuspis = statua_structor_materia(s, 226.0f, 88.0f,
                   66.0f, FALSUM);
              Sors sors;
               i32 k;

    sors_seminare(&sors, (i64)varietas + I, LXXI);
    statua_structor_tubus(s, cuspis, _v(0.0f, 0.0f, 0.0f), 0.03f,
        _v(0.0f, 0.9f, 0.0f), 0.3f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, lapis, _v(0.0f, 0.9f, 0.0f), 0.3f,
        _v(0.0f, 3.2f, 0.0f), 0.62f, VI, 0.0f, 1.0f, VERUM);
    statua_structor_tubus(s, lapis, _v(0.0f, 3.2f, 0.0f), 0.62f,
        _v(0.0f, 24.0f, 0.0f), 2.4f, VII, 0.0f, 1.0f, VERUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = ((f32)k - 1.5f) * 0.62f;
        f32 y = 0.7f + sors_f32(&sors) * 1.2f + (k == ZEPHYRUM
            || k == III ? 1.3f : 0.0f);
        f32 z = (sors_f32(&sors) - 0.5f) * 1.2f;

        statua_structor_tubus(s, lapis, _v(x, y, z), 0.03f, _v(x,
            y + 6.0f, z), 0.55f, V, 0.0f, 1.0f, VERUM);
    }
    redde harena_formam_finire(p->piscina, s, &p->stalactites[varietas],
        -I);
}

interior b32
_glandem_struere (
    HarenaCarrusPictura* p)
{
    StatuaStructor* s      = statua_structor_creare(p->piscina);
               s32  corpus = statua_structor_materia(s, 244.0f, 170.0f,
                   66.0f, FALSUM);
               s32 cupula = statua_structor_materia(s, 132.0f, 84.0f,
                   46.0f, FALSUM);

    statua_structor_gleba(s, corpus, _v(0.0f, 0.0f, 0.0f), _v(0.26f,
        0.34f, 0.26f), 0.0f, I);
    statua_structor_gleba(s, cupula, _v(0.0f, 0.19f, 0.0f), _v(0.31f,
        0.17f, 0.31f), 0.0f, II);
    statua_structor_capsa(s, cupula, _v(0.0f, 0.3f, 0.0f), _v(0.09f,
        0.2f, 0.09f));
    redde harena_formam_finire(p->piscina, s, &p->glans, corpus);
}

/* rupes longinqua: glebae magnae, crystalli lucentes */
interior b32
_murum_struere (
    HarenaCarrusPictura* p,
                    i32  varietas,
                    i32  pallium)
{
    StatuaStructor* s = statua_structor_creare(p->piscina);
              Sors  sors;
               s32  lapides[III];
               s32  tenebra;
               s32  crystallus;
               i32  k;

    sors_seminare(&sors, (i64)varietas + I, LXXII);
    per (k = ZEPHYRUM; k < III; k++)
    {
        lapides[k] = harena_forma_lapis(s, pallium, 48.0f, 56.0f, 70.0f,
            0.78f + (f32)k * 0.2f);
    }
    tenebra     = harena_forma_lapis(s, pallium, 24.0f, 29.0f, 38.0f,
        1.0f);
    crystallus  = statua_structor_materia(s, 84.0f, 196.0f, 214.0f,
        FALSUM);
    statua_structor_capsa(s, tenebra, _v(0.0f, 0.0f, -1.2f),
        _v(MURI_LATUS, MURI_ALTUM, 0.2f));
    per (k = ZEPHYRUM; k < XVIII; k++)
    {
        f32 x = ((f32)(k % VI) + 0.2f + sors_f32(&sors) * 0.6f)
            * MURI_LATUS / 6.0f - MURI_LATUS * 0.5f;
        f32 y = ((f32)(k / VI) + 0.2f + sors_f32(&sors) * 0.6f)
            * MURI_ALTUM / 3.0f;
        f32 r = 1.3f + sors_f32(&sors) * 1.2f;

        statua_structor_gleba(s, lapides[sors_intra(&sors, III)], _v(x,
            y, -1.3f), _v(r * 1.25f, r, 0.8f + sors_f32(&sors) * 0.7f),
            0.22f, k + varietas * XX);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 x = (sors_f32(&sors) - 0.5f) * (MURI_LATUS - 3.0f);
        f32 y = 2.0f + (f32)k * 6.0f + sors_f32(&sors) * 3.0f;
        i32 j;

        per (j = ZEPHYRUM; j < V; j++)
        {
            f32 dx = ((f32)j - 2.0f) * 0.32f;

            statua_structor_tubus(s, crystallus, _v(x + dx * 0.4f, y,
                0.0f), 0.14f, _v(x + dx * 1.5f, y + 0.6f
                + sors_f32(&sors) * 0.8f, 0.5f), 0.02f, V, 0.0f, 1.0f,
                VERUM);
        }
    }
    redde harena_formam_finire(p->piscina, s, &p->muri[varietas],
        crystallus);
}


/* ==================================================
 * Initium et finis
 * ================================================== */

HarenaCarrusPictura*
harena_carrus_pictura_creare (
    Piscina* piscina)
{
    HarenaCarrusPictura* p = (HarenaCarrusPictura*)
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
    constans HarenaForma* formae,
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
harena_carrus_picturam_dimittere (
    HarenaCarrusPictura* p,
          StatuaPictrix* sp)
{
    si (!p->piscina)
    {
        redde;
    }
    _formas_dimittere(sp, p->tractus, HARENA_CARRUS_TRACTUS);
    _formas_dimittere(sp, p->carri, PUGNA_ATHLETAE);
    _formas_dimittere(sp, &p->rota, I);
    _formas_dimittere(sp, p->saxa, SAXA_VARIA);
    _formas_dimittere(sp, p->stalactites, SAXA_VARIA);
    _formas_dimittere(sp, &p->glans, I);
    _formas_dimittere(sp, &p->lucerna, I);
    _formas_dimittere(sp, &p->lucerna_accensa, I);
    _formas_dimittere(sp, &p->scala, I);
    _formas_dimittere(sp, &p->apertura, I);
    _formas_dimittere(sp, &p->latera, I);
    _formas_dimittere(sp, &p->arcus, I);
    _formas_dimittere(sp, &p->trabs, I);
    _formas_dimittere(sp, &p->fundum, I);
    _formas_dimittere(sp, &p->plaustrum, I);
    _formas_dimittere(sp, p->muri, MURI_VARII);
    piscina_destruere(p->piscina);
    memset(p, ZEPHYRUM, magnitudo(*p));
}

/* in ferro clivum sequitur, in aere paulum ad motum se vertit */
interior f32
_clivus (
              constans HarenaCarrus* c,
        constans HarenaCarrusCorpus* corpus)
{
    constans HarenaCarrusTractus* t
        = &c->campus.tractus[corpus->tractus];

    si (!corpus->in_ferro)
    {
        redde corpus->vy * 0.02f;
    }
    redde (f32)atan2((f64)(t->y_finis - t->y_initii), (f64)(t->x_finis
        - t->x_initii));
}

vacuum
harena_carrus_picturam_gradui (
    HarenaCarrusPictura* p)
{
    i32 k;

    si (!p->c)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        constans HarenaCarrusCorpus* corpus  = &p->c->corpora[k];
                              Locus* l       = &p->nunc[k];

        p->prior[k]  = *l;
        l->x         = corpus->x;
        l->y         = corpus->y;
        l->z         = p->c->latera[k].z;
        l->clivus    += (_clivus(p->c, corpus) - l->clivus)
            * CLIVI_CELERITAS;
        si (p->abfuit[k] || corpus->x < p->prior[k].x)
        {
            p->prior[k] = *l;          /* reditus: non labitur */
        }
        p->abfuit[k] = p->c->abest[k];
    }
    p->oculus_x_prior   = p->oculus_x;
    p->oculus_y_prior   = p->oculus_y;
    p->amplitudo_prior  = p->amplitudo;
    p->amplitudo        = p->c->oculus_amplitudo;
    p->oculus_x         = p->c->oculus_x;
    p->oculus_y         = p->c->oculus_y;
    p->oculus_z_prior   = p->oculus_z;
    p->oculus_z         = p->c->oculus_z;
    p->conversio_prior  = p->conversio;
    p->conversio        = p->c->conversio;
    p->secessus         += ((p->c->abest[I] ? 0.0f : TERGI_SECUNDI)
        - p->secessus) * 0.04f;
}

/* quot favillae per gradum: in plano rarae, celeritate crescunt, post
 * metam rotae retentae fundunt */
interior f32
_ardor (
    constans HarenaCarrus* c,
                      i32  k)
{
    f32 vis    = harena_carrus_rotae(c, k);
    f32 ratio  = c->corpora[k].velocitas / c->campus.celeritas;

    si (!(vis > 0.0f))
    {
        redde 0.0f;
    }
    si (c->finis > ZEPHYRUM)
    {
        redde ARDOR_CLIVI * vis;
    }
    ratio = (ratio - 1.0f) * 8.0f;
    redde ARDOR_PLANI + (ratio < 0.0f ? 0.0f : ratio > ARDOR_CLIVI
        ? ARDOR_CLIVI : ratio);
}

vacuum
harena_carrus_picturam_scintillare (
    HarenaCarrusPictura* p,
          HarenaPictura* pictura)
{
    i32 k;

    si (!p->c)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        constans Locus* l    = &p->nunc[k];
                   f32  vis  = harena_carrus_rotae(p->c, k);
                   f32  c    = (f32)cos((f64)l->clivus);
                   f32  s    = (f32)sin((f64)l->clivus);
                   i32  numerus;
                   f32  impetus[III];
                   i32  j;

        impetus[ZEPHYRUM]  = p->c->corpora[k].velocitas * 0.35f;
        impetus[I]         = 0.0f;
        impetus[II]        = 0.0f;
        p->favillae[k]     += _ardor(p->c, k);
        numerus            = (i32)p->favillae[k];
        p->favillae[k]     -= (f32)numerus;
        /* in ferrum recidit: rotae ambae */
        si (   vis > 0.0f && !(p->volvit[k] > 0.0f)
            && l->x - p->prior[k].x > 0.02f)
        {
            numerus += FAVILLAE_ILLISUS;
        }
        p->volvit[k] = vis;
        per (j = ZEPHYRUM; j < numerus; j++)
        {
            f32 r = p->axis % II ? ROTAE_X : -ROTAE_X;

            p->axis++;
            harena_picturam_favillas_iacere(pictura, l->x + r * c,
                l->y + r * s + 0.04f, l->z + (p->axis % (p->conversio
                > 0.5f ? II : IV) ? FERRI_Z + 0.12f : -FERRI_Z), I,
                impetus);
        }
    }
}

b32
harena_carrus_picturam_incipere (
     HarenaCarrusPictura* p,
           StatuaPictrix* sp,
   constans HarenaCarrus* c)
{
               i32 pallium = (i32)(c->profunditas > ZEPHYRUM
                   ? c->profunditas - I : ZEPHYRUM) % HARENA_PALLIA;
    StatuaStructor* s;
               s32  lucens;
               b32  bene = VERUM;
               i32  k;

    harena_carrus_picturam_dimittere(p, sp);
    p->piscina = piscina_generare_dynamicum("harena_carrus_pictura",
        M * M);
    si (!p->piscina)
    {
        redde FALSUM;
    }
    p->c = c;
    per (k = ZEPHYRUM; k < c->campus.tractuum && bene; k++)
    {
        bene = _tractum_struere(p, &c->campus.tractus[k],
            &p->tractus[k]);
    }
    per (k = ZEPHYRUM; k < SAXA_VARIA && bene; k++)
    {
        bene = _saxum_struere(p, k, pallium)
            && _stalactitem_struere(p, k, pallium);
    }
    per (k = ZEPHYRUM; k < MURI_VARII && bene; k++)
    {
        bene = _murum_struere(p, k, pallium);
    }
    s = statua_structor_creare(p->piscina);
    si (!bene || !s)
    {
        redde FALSUM;
    }
    lucens  = harena_formam_scalae(s, pallium);
    bene    = harena_formam_finire(p->piscina, s, &p->scala, lucens)
        && _carrum_struere(p, ZEPHYRUM) && _carrum_struere(p, I)
        && _rotam_struere(p) && _glandem_struere(p)
        && _aperturam_struere(p) && _latera_struere(p)
        && _arcum_struere(p) && _trabem_struere(p)
        && _plaustrum_struere(p, pallium) && _fundum_struere(p)
        && harena_formam_lucernae(p->piscina, &p->lucerna, FALSUM)
        && harena_formam_lucernae(p->piscina, &p->lucerna_accensa,
            VERUM);
    harena_carrus_picturam_gradui(p);
    harena_carrus_picturam_gradui(p);     /* prior idem ac nunc */
    redde bene;
}


/* ==================================================
 * Quadrum
 * ================================================== */

vacuum
harena_carrus_oculus (
      HarenaCarrusPictura* p,
                      f32  pars,
    HarenaOculusLateralis* o)
{
    SaltatorMores mores = harena_saltus_mores_corporis();
              f32 t = p->conversio_prior + (p->conversio
                  - p->conversio_prior) * pars;

    p->pars        = pars;
    p->medium_x    = p->oculus_x_prior + (p->oculus_x
        - p->oculus_x_prior) * pars;
    p->medium_y    = p->oculus_y_prior + (p->oculus_y
        - p->oculus_y_prior) * pars;
    p->amplitudo_nunc = p->amplitudo_prior + (p->amplitudo
        - p->amplitudo_prior) * pars;
    p->conversio_nunc  = t;
    o->x               = p->medium_x;
    o->y               = p->medium_y + TERGI_LIBRA * t;
    o->z = (p->oculus_z_prior + (p->oculus_z - p->oculus_z_prior)
        * pars) * t;
    o->distantia   = mores.oculi_distantia * RECESSUS
        * p->amplitudo_nunc;
    o->distantia   += (TERGI_DISTANTIA + p->secessus
        - o->distantia) * t;
    o->inclinatio  = INCLINATIO + (TERGI_INCLINATIO - INCLINATIO) * t;
    o->campus      = mores.oculi_campus + (TERGI_CAMPUS
        - mores.oculi_campus) * t;
    o->sine_solo  = VERUM;
    o->gyrus      = 90.0f * t;
    o->tenebrae   = t;
}

interior vacuum
_muros_locare (
    HarenaCarrusPictura* p,
          StatuaLocatae* index)
{
    s32 cx = (s32)floor((f64)(p->medium_x / MURI_LATUS));
    s32 cy = (s32)floor((f64)(p->medium_y / MURI_ALTUM));
    s32 x;
    s32 y;

    s32 finis = cx + II + (p->conversio_nunc > 0.0f ? MUROS_ANTE
        : ZEPHYRUM);

    si (p->conversio_nunc > 0.0f)
    {
        harena_formam_locare(index, &p->fundum, p->medium_x,
            p->medium_y,
            0.0f, 0.0f);
    }
    per (x = cx - II; x <= finis; x++)
    {
        per (y = cy - II; y <= cy + II; y++)
        {
            s32 k = (x * II + y) % MURI_VARII;

            harena_formam_locare(index, &p->muri[k < ZEPHYRUM
                ? k + MURI_VARII : k], ((f32)x + 0.5f) * MURI_LATUS,
                (f32)y * MURI_ALTUM, MURI_Z, 0.0f);
            /* murus dexter a tergo solum videtur: oculus lateralis
             * post eum staret, ergo dum vertitur accedit */
            si (p->conversio_nunc > 0.0f)
            {
                harena_formam_locare(index, &p->muri[(k + MURI_VARII
                    + I) % MURI_VARII], ((f32)x + 0.5f) * MURI_LATUS,
                    (f32)y * MURI_ALTUM, MURUS_DEXTER_Z + MURI_RECESSUS
                    * (1.0f - p->conversio_nunc), PI);
            }
        }
    }
}

interior vacuum
_carros_locare (
    HarenaCarrusPictura* p,
          StatuaLocatae* index,
                    i32  numerus)
{
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Locus* a = &p->prior[k];
        constans Locus* b = &p->nunc[k];
                   f32  x = a->x + (b->x - a->x) * p->pars;
                   f32  y = a->y + (b->y - a->y) * p->pars;
                   f32  z = a->z + (b->z - a->z) * p->pars;
                   f32  clivus = a->clivus + (b->clivus - a->clivus)
                       * p->pars;
                   f32 c = (f32)cos((f64)clivus);
                   f32 s = (f32)sin((f64)clivus);
                   i32 j;

        si (p->c->abest[k])
        {
            perge;
        }
        harena_formam_inclinare(index, &p->carri[k], x, y, z, clivus);
        per (j = ZEPHYRUM; j < II; j++)
        {
            f32 r = j ? ROTAE_X : -ROTAE_X;

            harena_formam_inclinare(index, &p->rota, x + r * c
                - ROTAE_RADIUS * s, y + r * s + ROTAE_RADIUS * c, z,
                -x / ROTAE_RADIUS);
        }
    }
}

interior b32
_videtur (
    constans HarenaCarrusPictura* p,
                             f32  x_initii,
                             f32  x_finis)
{
    f32 ultra = VISA_ULTRA * p->amplitudo_nunc;

    redde x_finis > p->medium_x - ultra
        && x_initii < p->medium_x + ultra + (VISA_ANTE - ultra)
        * p->conversio_nunc;
}

interior vacuum
_semitas_locare (
       HarenaCarrusPictura* p,
             StatuaLocatae* index,
    constans HarenaSemitae* s)
{
    f32 x;
    i32 k;

    si (_videtur(p, s->x_aperta - HARENA_SEMITAE_APERTURA, s->x_aperta))
    {
        harena_formam_locare(index, &p->apertura, s->x_aperta
            - HARENA_SEMITAE_APERTURA, s->y, 0.0f, 0.0f);
    }
    si (_videtur(p, s->x_clausa, s->x_clausa + HARENA_SEMITAE_APERTURA))
    {
        /* eadem, a fine spectata */
        harena_formam_locare(index, &p->apertura, s->x_clausa
            + HARENA_SEMITAE_APERTURA, s->y, 0.0f, PI);
    }
    per (x = s->x_aperta; x < s->x_clausa - 1.0f;
        x += HARENA_SEMITAE_MODULUS)
    {
        si (_videtur(p, x, x + HARENA_SEMITAE_MODULUS))
        {
            harena_formam_locare(index, &p->latera, x, s->y, 0.0f,
                0.0f);
        }
    }
    per (x = s->x_aperta; x < s->x_clausa + 1.0f; x += ARCUUM_PASSUS)
    {
        si (_videtur(p, x, x))
        {
            harena_formam_locare(index, &p->arcus, x, s->y, 0.0f, 0.0f);
        }
    }
    per (k = ZEPHYRUM; k < s->impedimentorum; k++)
    {
        constans HarenaImpedimentum* i = &s->impedimenta[k];

        si (_videtur(p, i->x, i->x))
        {
            harena_formam_locare(index, i->genus
                == HARENA_IMPEDIMENTUM_TRABS ? &p->trabs : i->genus
                == HARENA_IMPEDIMENTUM_PLAUSTRUM ? &p->plaustrum
                : &p->saxa[k % SAXA_VARIA], i->x, s->y, (f32)i->semita
                * HARENA_SEMITAE_LATITUDO, 0.0f);
        }
    }
}

vacuum
harena_carrus_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
            HarenaCarrusPictura* p = (HarenaCarrusPictura*)datum;
    constans HarenaCarrusCampus* c;
                            i32  k;

    si (!p->c)
    {
        redde;
    }
    c = &p->c->campus;
    _muros_locare(p, index);
    _carros_locare(p, index, PUGNA_ATHLETAE);
    per (k = ZEPHYRUM; k < c->tractuum; k++)
    {
        constans HarenaCarrusTractus* t = &c->tractus[k];

        si (_videtur(p, t->x_initii, t->x_finis))
        {
            harena_formam_locare(index, &p->tractus[k], t->x_initii,
                t->y_initii, 0.0f, 0.0f);
        }
    }
    per (k = ZEPHYRUM; k < c->obicum; k++)
    {
        constans HarenaCarrusObex* o = &c->obices[k];

        si (_videtur(p, o->x, o->x))
        {
            harena_formam_locare(index, o->genus == HARENA_OBEX_SAXUM
                ? &p->saxa[k % SAXA_VARIA]
                : &p->stalactites[k % SAXA_VARIA], o->x, o->y, 0.0f,
                0.0f);
        }
    }
    per (k = ZEPHYRUM; k < c->glandium; k++)
    {
        si (   !p->c->captae[k] && _videtur(p, c->glandes[k].x,
            c->glandes[k].x))
        {
            harena_formam_locare(index, &p->glans, c->glandes[k].x,
                c->glandes[k].y + 0.08f * (f32)sin((f64)(mundi * 3.0f
                + (f32)k)), c->glandes[k].z, mundi * 1.6f);
        }
    }
    per (k = ZEPHYRUM; k < c->semitarum; k++)
    {
        _semitas_locare(p, index, &c->semitae[k]);
    }
    per (k = ZEPHYRUM; k < c->stationum; k++)
    {
        si (_videtur(p, c->stationes[k].x, c->stationes[k].x))
        {
            harena_formam_locare(index, k <= p->c->statio
                ? &p->lucerna_accensa : &p->lucerna, c->stationes[k].x,
                c->stationes[k].y - 0.2f, LUCERNAE_Z, 0.0f);
        }
    }
    si (_videtur(p, c->finis_x + SCALAE_POST, c->finis_x + SCALAE_POST))
    {
        harena_formam_locare(index, &p->scala, c->finis_x + SCALAE_POST,
            c->tractus[c->tractuum - I].y_initii - 0.2f, -0.6f, 0.0f);
    }
}
