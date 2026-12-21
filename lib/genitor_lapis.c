/* genitor_lapis.c - vide genitor_lapis.h */
#include "genitor_lapis.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "textura_genita.h"
#include <string.h>

/* parametra texturae primum, EODEM ORDINE quo textura_genita ea
 * numerat; deinde forma */
#define PAR_ALTITUDO    (TEXTURA_GENITA_PARAMETRA)
#define PAR_LATITUDO    (TEXTURA_GENITA_PARAMETRA + I)
#define PAR_CRASSITUDO  (TEXTURA_GENITA_PARAMETRA + II)
#define PAR_TEGULA      (TEXTURA_GENITA_PARAMETRA + III)
#define PAR_EMINENTIA     (TEXTURA_GENITA_PARAMETRA + IV)
#define PARAMETRA       (TEXTURA_GENITA_PARAMETRA + V)

#define SUB_HUMO  0.5f

hic_manens constans GenitorParametrum PARAMETRA_LAPIDIS[PARAMETRA] = {
    { "scala", "size of the pieces (0 large .. 1 small)",
        0.0f, 1.0f, 0.35f, 0.05f },
    { "asperitas", "depth of the relief", 0.0f, 1.0f, 0.6f, 0.05f },
    { "rimae", "cracks between the pieces", 0.0f, 1.0f, 0.6f, 0.05f },
    { "strata", "horizontal layering", 0.0f, 1.0f, 0.2f, 0.05f },
    { "granum", "fine grain", 0.0f, 1.0f, 0.5f, 0.05f },
    { "claritas", "brightness (0 dark .. 1 light)",
        0.0f, 1.0f, 0.5f, 0.05f },
    { "calor", "tint (0 cool grey .. 1 warm sand)",
        0.0f, 1.0f, 0.35f, 0.05f },
    { "maculae", "lichen patches", 0.0f, 1.0f, 0.15f, 0.05f },
    { "nitor", "polish of the raised parts",
        0.0f, 1.0f, 0.2f, 0.05f },
    { "altitudo", "height of the block", 0.5f, 24.0f, 3.0f, 0.5f },
    { "latitudo", "width of the block", 0.5f, 32.0f, 3.5f, 0.5f },
    { "crassitudo", "depth of the block", 0.5f, 16.0f, 2.5f, 0.5f },
    { "tegula", "world units covered by one texture tile",
        1.0f, 12.0f, 4.0f, 0.5f },
    { "eminentia", "strength of the relief map (0 flat)",
        0.0f, 3.0f, 1.0f, 0.25f }
};

/* facies quadrata: a imum sinistrum, b imum dextrum, c summum
 * dextrum, d summum sinistrum. Coordinatae ex loco mundi: in latere
 * u secundum x + z, v deorsum secundum altitudinem; in summo u
 * secundum x, v secundum z */
interior vacuum
_faciem_addere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus,
                   b32  summa,
                   f32  tegula)
{
    StereometriaVector anguli[IV];
                   f32 loci[IV][II];
                   f32 prima[VI];
                   f32 altera[VI];
                   i32 k;

    anguli[ZEPHYRUM]  = a;
    anguli[I]         = b;
    anguli[II]        = c;
    anguli[III]       = d;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        loci[k][ZEPHYRUM]  = summa ? anguli[k].x / tegula
            : (anguli[k].x + anguli[k].z) / tegula;
        loci[k][I]         = summa ? anguli[k].z / tegula
            : -anguli[k].y / tegula;
    }
    prima[ZEPHYRUM]   = loci[ZEPHYRUM][ZEPHYRUM];
    prima[I]          = loci[ZEPHYRUM][I];
    prima[II]         = loci[I][ZEPHYRUM];
    prima[III]        = loci[I][I];
    prima[IV]         = loci[II][ZEPHYRUM];
    prima[V]          = loci[II][I];
    altera[ZEPHYRUM]  = loci[ZEPHYRUM][ZEPHYRUM];
    altera[I]         = loci[ZEPHYRUM][I];
    altera[II]        = loci[II][ZEPHYRUM];
    altera[III]       = loci[II][I];
    altera[IV]        = loci[III][ZEPHYRUM];
    altera[V]         = loci[III][I];
    statua_structor_triangulum(s, materia, a, b, c, intus, prima);
    statua_structor_triangulum(s, materia, a, c, d, intus, altera);
}

interior Statua*
_gignere (
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
            constans f32* v = petitio->valores;
          StatuaStructor* s = statua_structor_creare(piscina);
    TexturaGenitaPetitio  textura;
           TexturaGenita  t;
      StereometriaVector  p[VIII];
      StereometriaVector  intus;
                     s32  materia;
                     f32  rx      = v[PAR_LATITUDO] * 0.5f;
                     f32  r_z     = v[PAR_CRASSITUDO] * 0.5f;
                     f32  h       = v[PAR_ALTITUDO];
                     f32  tegula  = v[PAR_TEGULA];
                     i32  k;

    si (!s)
    {
        redde NIHIL;
    }
    textura_genita_ordinaria(TEXTURA_GENITA_LAPIS, &textura);
    textura.semen = petitio->semen;
    per (k = ZEPHYRUM; k < TEXTURA_GENITA_PARAMETRA; k++)
    {
        textura.valores[k] = v[k];
    }
    si (!textura_genita_generare(&textura, piscina, &t))
    {
        redde NIHIL;
    }
    materia = statua_structor_materia_texturae(s, &t.color);
    si (   materia < ZEPHYRUM
        || !statua_structor_tabulam_normalium(s, materia, &t.normales,
            v[PAR_EMINENTIA])
        || !statua_structor_tabulam_physicam(s, materia, &t.physica,
            1.0f))
    {
        redde NIHIL;
    }
    intus = stereometria_vector(0.0f, h * 0.5f, 0.0f);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p[k] = stereometria_vector((k & I) ? rx : -rx,
            (k & IV) ? h : -SUB_HUMO, (k & II) ? r_z : -r_z);
    }
    _faciem_addere(s, materia, p[II], p[III], p[VII], p[VI], intus,
        FALSUM, tegula);                                    /* +z */
    _faciem_addere(s, materia, p[I], p[ZEPHYRUM], p[IV], p[V], intus,
        FALSUM, tegula);                                    /* -z */
    _faciem_addere(s, materia, p[III], p[I], p[V], p[VII], intus,
        FALSUM, tegula);                                    /* +x */
    _faciem_addere(s, materia, p[ZEPHYRUM], p[II], p[VI], p[IV],
        intus, FALSUM, tegula);                             /* -x */
    _faciem_addere(s, materia, p[VI], p[VII], p[V], p[IV], intus,
        VERUM, tegula);                                     /* +y */
    redde statua_structor_finire(s);
}

constans Genitor*
genitor_lapis (vacuum)
{
    hic_manens constans Genitor LAPIS = {
        "lapis", "stone (generated material on a block)",
        PARAMETRA_LAPIDIS, PARAMETRA, _gignere
    };

    redde &LAPIS;
}
