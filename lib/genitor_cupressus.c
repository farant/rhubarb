/* genitor_cupressus.c - vide genitor_cupressus.h
 *
 * Coma: flamma una ex anulis, et circa eam cristae frondium erectae
 * quae supra eam paulum exstant: sic linea eius non laevis est. */
#include "genitor_cupressus.h"
#include "statua_structor.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>

enumeratio {
    PAR_AETAS = 0,
    PAR_APERTURA,
    PAR_ALTITUDO,
    PAR_LATITUDO,
    PAR_CRISTAE,
    PARAMETRA
};

hic_manens constans GenitorParametrum
PARAMETRA_CUPRESSI[PARAMETRA] = {
    { "aetas", "age (sapling 0 .. old 1)", 0.0f, 1.0f, 0.6f, 0.05f },
    { "apertura", "openness (forest 0 .. field 1)", 0.0f, 1.0f, 0.4f,
        0.05f },
    { "altitudo", "height scale", 0.7f, 1.4f, 1.0f, 0.05f },
    { "latitudo", "width scale", 0.6f, 1.8f, 1.0f, 0.05f },
    { "cristae", "upright sprays", 0.0f, 60.0f, 34.0f, 2.0f }
};

#define RIVUS_STRUCTURAE  CLXIII
#define ANULI             IX
#define LATERA            VIII
#define PI_NUMERUS        3.14159265f

/* ver, aestas, autumnus, hiems */
hic_manens constans f32 CLARA[IV][III] = {
    { 82.0f, 116.0f, 68.0f }, { 64.0f, 100.0f, 60.0f },
    { 62.0f, 94.0f, 58.0f },  { 62.0f, 90.0f, 62.0f }
};
hic_manens constans f32 OBSCURA[IV][III] = {
    { 54.0f, 86.0f, 54.0f },  { 44.0f, 76.0f, 50.0f },
    { 44.0f, 72.0f, 48.0f },  { 46.0f, 70.0f, 52.0f }
};

interior f32
_inter (
    Sors* sors,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(sors);
}

interior s32
_materia (
    StatuaStructor* structor,
      constans f32  colores[IV][III],
      constans f32* pondera)
{
    f32 c[III];
    s32 m;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < III; k++)
    {
        c[k] = 0.0f;
        per (j = ZEPHYRUM; j < IV; j++)
        {
            c[k] += colores[j][k] * pondera[j];
        }
    }
    m = statua_structor_materia(structor, c[ZEPHYRUM], c[I], c[II],
        FALSUM);
    (vacuum)statua_structor_materiam_ventilare(structor, m, 0.8f, 0.2f);
    redde m;
}

/* radius flammae, pars latissimi; t ab imo 0 ad summum 1 */
interior f32
_flamma (
    f32 t)
{
    redde t < 0.28f ? 0.42f + 0.58f * (f32)sin((f64)(t / 0.28f
        * PI_NUMERUS * 0.5f))
        : (f32)pow((f64)(1.0f - (t - 0.28f) / 0.72f), 0.62);
}

interior vacuum
_faciem_addere (
        StatuaStructor* structor,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus)
{
    statua_structor_triangulum(structor, materia, a, b, c, intus,
        NIHIL);
}

interior Statua*
_cupressum_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
          constans f32* v         = petitio->valores;
        StatuaStructor* structor  = statua_structor_creare(piscina);
    StereometriaVector  anuli[ANULI][LATERA];
    StereometriaVector  apex;
                  Sors  sors;
                   f32  pondera[IV];
                   f32  altitudo;
                   f32  radius;
                   f32  pes;
                   s32  clara;
                   s32  obscura;
                   s32  cortex;
                   i32  cristae = (i32)(v[PAR_CRISTAE] + 0.5f);
                   i32  k;
                   i32  j;

    si (!structor)
    {
        redde NIHIL;
    }
    genitor_temporum_pondera(petitio->tempus_anni, pondera);
    clara    = _materia(structor, CLARA, pondera);
    obscura  = _materia(structor, OBSCURA, pondera);
    cortex    = statua_structor_materia(structor, 112.0f, 96.0f, 80.0f,
        FALSUM);
    altitudo  = (3.0f + 11.0f * (f32)pow((f64)v[PAR_AETAS], 0.8))
        * v[PAR_ALTITUDO];
    radius    = (0.32f + 0.055f * altitudo)
        * (0.9f + 0.25f * v[PAR_APERTURA]) * v[PAR_LATITUDO];
    pes       = 0.25f + 0.035f * altitudo;
    sors_seminare(&sors, (i64)petitio->semen, (i64)RIVUS_STRUCTURAE);
    statua_structor_tubus(structor, cortex, stereometria_vector(0.0f,
        -0.3f, 0.0f), radius * 0.30f, stereometria_vector(0.0f,
        pes + 0.4f, 0.0f), radius * 0.24f, VI, 0.0f, 1.0f, FALSUM);

    per (k = ZEPHYRUM; k < ANULI; k++)
    {
        f32 t = (f32)k / (f32)ANULI;

        per (j = ZEPHYRUM; j < LATERA; j++)
        {
            f32 a = 2.0f * PI_NUMERUS * ((f32)j + (k & I ? 0.5f
                : 0.0f)) / (f32)LATERA;
            f32 r = radius * _flamma(t) * 0.88f
                * _inter(&sors, 0.86f, 1.12f);

            anuli[k][j] = stereometria_vector(r * (f32)cos((f64)a),
                pes + (altitudo - pes) * t + altitudo * 0.02f
                    * _inter(&sors, -1.0f, 1.0f),
                r * (f32)sin((f64)a));
        }
    }
    /* sortes singulae, singulis sententiis: ordo argumentorum in
     * machinis differt */
    apex    = stereometria_vector(0.0f, altitudo, 0.0f);
    apex.x  = _inter(&sors, -0.1f, 0.1f);
    apex.z  = _inter(&sors, -0.1f, 0.1f);
    per (k = ZEPHYRUM; k < ANULI; k++)
    {
        per (j = ZEPHYRUM; j < LATERA; j++)
        {
                           i32 l = (j + I) % LATERA;
            StereometriaVector intus = stereometria_vector(0.0f,
                anuli[k][j].y, 0.0f);

            si (k == ZEPHYRUM)
            {
                _faciem_addere(structor, obscura, anuli[k][j],
                    anuli[k][l], intus, stereometria_vector(0.0f,
                        intus.y + 1.0f, 0.0f));
            }
            si (k + I == ANULI)
            {
                _faciem_addere(structor, clara, anuli[k][j],
                    anuli[k][l], apex, intus);
                perge;
            }
            /* anuli alterni dimidio latere gyrati */
            si (k & I)
            {
                _faciem_addere(structor, obscura, anuli[k][j],
                    anuli[k + I][l], anuli[k + I][j], intus);
                _faciem_addere(structor, (j + k) % III ? obscura
                    : clara, anuli[k][j], anuli[k][l],
                    anuli[k + I][l], intus);
            }
            alioquin
            {
                _faciem_addere(structor, obscura, anuli[k][j],
                    anuli[k][l], anuli[k + I][j], intus);
                _faciem_addere(structor, (j + k) % III ? obscura
                    : clara, anuli[k][l], anuli[k + I][l],
                    anuli[k + I][j], intus);
            }
        }
    }
    /* cristae: laminae erectae, apice sursum */
    per (k = ZEPHYRUM; k < cristae; k++)
    {
        f32 t = 0.04f + 0.86f * ((f32)k + sors_f32(&sors))
            / (f32)cristae;
        f32 a      = 2.39996f * (f32)k + _inter(&sors, -0.3f, 0.3f);
        f32 r      = radius * _flamma(t);
        f32 longa  = altitudo * _inter(&sors, 0.10f, 0.17f);
        f32 lata   = radius * _inter(&sors, 0.22f, 0.36f);
        f32 summa  = t + longa / (altitudo - pes);
        f32 c      = (f32)cos((f64)a);
        f32 s      = (f32)sin((f64)a);
        f32 y      = pes + (altitudo - pes) * t;
        f32 p = radius * _flamma(summa > 0.97f ? 0.97f : summa)
            * 1.06f;
        StereometriaVector intus = stereometria_vector(0.0f, y, 0.0f);
        StereometriaVector imum = stereometria_vector(c * r * 0.80f,
            y, s * r * 0.80f);
        StereometriaVector costa = stereometria_vector(c * r * 1.10f,
            y + longa * 0.40f, s * r * 1.10f);
        StereometriaVector dextra = stereometria_vector(
            c * r * 0.86f - s * lata, y + longa * 0.45f,
            s * r * 0.86f + c * lata);
        StereometriaVector sinistra = stereometria_vector(
            c * r * 0.86f + s * lata, y + longa * 0.45f,
            s * r * 0.86f - c * lata);
        StereometriaVector summum = stereometria_vector(c * p,
            y + longa, s * p);

        _faciem_addere(structor, obscura, imum, dextra, costa, intus);
        _faciem_addere(structor, obscura, imum, costa, sinistra,
            intus);
        _faciem_addere(structor, clara, costa, dextra, summum, intus);
        _faciem_addere(structor, clara, costa, summum, sinistra,
            intus);
    }
    redde statua_structor_finire(structor);
}

constans Genitor*
genitor_cupressus (vacuum)
{
    hic_manens constans Genitor GENITOR = {
        "cupressus", "Italian cypress", PARAMETRA_CUPRESSI, PARAMETRA,
        _cupressum_gignere, NIHIL, NIHIL, FALSUM
    };

    redde &GENITOR;
}
