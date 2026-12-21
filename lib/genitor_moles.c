/* genitor_moles.c - vide genitor_moles.h */
#include "genitor_moles.h"
#include "stereometria.h"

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

vacuum
genitor_moles_addere (
    StatuaStructor* s,
               s32  materia,
               f32  latitudo,
               f32  altitudo,
               f32  crassitudo,
               f32  tegula)
{
    StereometriaVector p[VIII];
    StereometriaVector intus;
                   f32 rx   = latitudo * 0.5f;
                   f32 r_z  = crassitudo * 0.5f;
                   f32 h    = altitudo;
                   i32 k;

    si (!s || !(tegula > 0.0f))
    {
        redde;
    }
    intus = stereometria_vector(0.0f, h * 0.5f, 0.0f);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p[k] = stereometria_vector((k & I) ? rx : -rx,
            (k & IV) ? h : -GENITOR_MOLES_SUB_HUMO,
            (k & II) ? r_z : -r_z);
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
}
