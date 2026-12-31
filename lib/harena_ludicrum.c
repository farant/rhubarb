/* harena_ludicrum.c - vide harena_ludicrum.h */

#include "harena_ludicrum.h"
#include "sors.h"
#include <string.h>

#define RIVUS          XXXI
#define LONGUS         1.6f     /* later, cum intervallo */
#define ALTUS          0.8f     /* ordo */
#define TURRIS_X       4.84f
#define TURRIS_Z       3.24f
#define MURI_X         4.0f     /* dimidia longitudo inter turres */
#define MURI_Z         2.4f
#define ARCIS_Z        (-1.62f)
#define ALIMENTUM      0.1f     /* tigna magna sunt et multa */
#define TREMOR         0.12f

nomen structura {
    HarenaRes* res;
          i32  numerus;
         Sors  sors;
          f32  latus;           /* I aut -I: atrium in speculo */
} Faber;

/* res solutae; x in speculo verti potest */
nomen structura {
    HarenaResGenus genus;
               f32 x;
               f32 z;
} Locus;

hic_manens constans Locus LOCI[] = {
    /* atrium: heroes portam et arcem tenent */
    { HARENA_RES_HEROS, -1.3f, -0.2f },
    { HARENA_RES_HEROS, 1.3f, -0.2f },
    { HARENA_RES_HEROS, -2.3f, 1.5f },
    { HARENA_RES_HEROS, 1.5f, 2.1f },
    { HARENA_RES_HEROS, 3.7f, 0.9f },
    { HARENA_RES_HOSTIS, 0.1f, 2.3f },
    { HARENA_RES_HOSTIS, -1.1f, 2.2f },
    { HARENA_RES_HOSTIS, 2.4f, 1.3f },
    { HARENA_RES_HOSTIS, -3.5f, 2.2f },
    { HARENA_RES_ARBOR, -3.8f, 0.2f },
    { HARENA_RES_ARBOR, 3.8f, 2.2f },
    { HARENA_RES_ALEA, 2.7f, 0.1f },
    { HARENA_RES_NUMMUS, -0.5f, 0.0f },
    { HARENA_RES_NUMMUS, 0.6f, 0.0f },
    { HARENA_RES_NUMMUS, -2.9f, 0.7f },
    { HARENA_RES_ARBOR, -4.0f, 1.2f },
    { HARENA_RES_ARBOR, 3.9f, -0.2f },
    { HARENA_RES_NUMMUS, 2.8f, 2.2f },
    /* iuxta arcem */
    { HARENA_RES_ARBOR, -3.0f, -1.4f },
    { HARENA_RES_ARBOR, 3.1f, -1.9f },
    { HARENA_RES_ARBOR, 3.8f, -1.2f },
    /* obsidentes ante portam */
    { HARENA_RES_HOSTIS, -1.2f, 4.7f },
    { HARENA_RES_HOSTIS, 0.2f, 5.0f },
    { HARENA_RES_HOSTIS, 1.4f, 4.7f },
    { HARENA_RES_HOSTIS, -6.6f, -0.6f },
    { HARENA_RES_HOSTIS, 6.7f, -1.4f },
    { HARENA_RES_BALLISTA, -3.3f, 4.9f },
    { HARENA_RES_BALLISTA, 3.4f, 4.9f },
    { HARENA_RES_ARBOR, -6.6f, 2.6f },
    { HARENA_RES_ARBOR, 6.9f, 2.9f },
    { HARENA_RES_ARBOR, -6.5f, -3.0f },
    /* quae qui ludunt ipsi in mensa habent */
    { HARENA_RES_ALEA, -5.0f, 4.75f },
    { HARENA_RES_ALEA, 7.3f, 0.2f },
    { HARENA_RES_POCULUM, -7.7f, 0.9f },
    { HARENA_RES_POCULUM, 7.7f, 1.7f },
    { HARENA_RES_LIBER, -7.4f, -1.6f },
    { HARENA_RES_POMUM, 7.6f, -2.6f },
    { HARENA_RES_PANIS, -4.0f, -4.9f },
    { HARENA_RES_CANDELA, 4.6f, -4.9f },
    { HARENA_RES_CANDELA, 1.2f, -5.0f },
    { HARENA_RES_NUMMUS, -7.7f, 2.2f },
    { HARENA_RES_NUMMUS, -1.0f, -5.0f },
    { HARENA_RES_NUMMUS, 5.2f, 4.7f },
    { HARENA_RES_NUMMUS, 7.9f, -0.9f }
};

/* quartae: 0 secundum x, I secundum z */
interior HarenaRes*
_ponere (
             Faber* f,
    HarenaResGenus  genus,
               f32  x,
               f32  y,
               f32  z,
               i32  quartae)
{
    HarenaRes* r = &f->res[f->numerus];

    si (f->numerus >= HARENA_VORAGO_RES)
    {
        redde &f->res[HARENA_VORAGO_RES - I];
    }
    f->numerus++;
    r->genus     = genus;
    r->varietas  = sors_intra(&f->sors, XII);
    r->x         = x;
    r->y         = y;
    r->z         = z;
    r->versio    = stereometria_quaternio_identitas();
    si (quartae)
    {
        r->versio.y  = 0.70710678f;
        r->versio.w  = 0.70710678f;
    }
    redde r;
}

/* ordines nexu currente; @ad_z: murus secundum z, medio in (x, z) */
interior vacuum
_murum_ponere (
    Faber* f,
      f32  x,
      f32  z,
      f32  dimidium,
      i32  ordines,
      b32  ad_z)
{
    i32 n = (i32)(dimidium * 2.0f / LONGUS + 0.5f);
    i32 h;
    i32 k;

    per (h = ZEPHYRUM; h < ordines; h++)
    {
        b32 impar = h & I;

        per (k = ZEPHYRUM; k < n + (impar ? I : ZEPHYRUM); k++)
        {
            f32 s      = -dimidium + LONGUS * ((f32)k + 0.5f);
            b32 finis  = impar && (k == ZEPHYRUM || k == n);

            si (impar)
            {
                s -= LONGUS * 0.5f;
                s += k == ZEPHYRUM ? LONGUS * 0.25f
                    : k == n ? -LONGUS * 0.25f : 0.0f;
            }
            (vacuum)_ponere(f, finis ? HARENA_RES_CUBUS
                : HARENA_RES_LATER, ad_z ? x : x + s, ALTUS * (f32)h,
                ad_z ? z + s : z, ad_z ? I : ZEPHYRUM);
        }
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 s = -dimidium + LONGUS * ((f32)k + 0.5f);

        (vacuum)_ponere(f, HARENA_RES_PINNA, ad_z ? x : x + s,
            ALTUS * (f32)ordines, ad_z ? z + s : z, ZEPHYRUM);
    }
}

/* lateres bini, alterna vice transversi */
interior vacuum
_turrim_ponere (
    Faber* f,
      f32  x,
      f32  z,
      i32  ordines)
{
    HarenaRes* r;
          i32  h;

    per (h = ZEPHYRUM; h < ordines; h++)
    {
        f32 d = LONGUS * 0.25f;

        (vacuum)_ponere(f, HARENA_RES_LATER, h & I ? x - d : x,
            ALTUS * (f32)h, h & I ? z : z - d, h & I);
        (vacuum)_ponere(f, HARENA_RES_LATER, h & I ? x + d : x,
            ALTUS * (f32)h, h & I ? z : z + d, h & I);
    }
    r = _ponere(f, HARENA_RES_CONUS, x, ALTUS * (f32)ordines, z,
        ZEPHYRUM);
    r->varietas = x > 0.0f ? I : ZEPHYRUM;
}

/* murus humilis cum porta: ne atrium tegat */
interior vacuum
_frontem_ponere (
    Faber* f)
{
    i32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 u = k ? 1.0f : -1.0f;

        (vacuum)_ponere(f, HARENA_RES_LATER, u * 3.2f, 0.0f, TURRIS_Z,
            ZEPHYRUM);
        (vacuum)_ponere(f, HARENA_RES_LATER, u * 1.6f, 0.0f, TURRIS_Z,
            ZEPHYRUM);
        (vacuum)_ponere(f, HARENA_RES_PINNA, u * 3.5f, ALTUS, TURRIS_Z,
            ZEPHYRUM);
        (vacuum)_ponere(f, HARENA_RES_PINNA, u * 2.45f, ALTUS, TURRIS_Z,
            ZEPHYRUM);
        (vacuum)_ponere(f, HARENA_RES_PINNA, u * 1.1f, ALTUS * 1.5f,
            TURRIS_Z, ZEPHYRUM);
    }
    (vacuum)_ponere(f, HARENA_RES_TRABS, 0.0f, ALTUS, TURRIS_Z,
        ZEPHYRUM);
}

interior vacuum
_arcem_ponere (
    Faber* f)
{
    HarenaRes* r;
          i32  h;
          i32  k;

    per (h = ZEPHYRUM; h < IV; h++)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            f32 u = k & I ? 0.5f : -0.5f;
            f32 w = k & II ? 0.5f : -0.5f;

            /* ordo impar: lateres transversi */
            si (h & I)
            {
                (vacuum)_ponere(f, HARENA_RES_LATER, ((f32)k - 1.5f)
                    * ALTUS, ALTUS * (f32)h, ARCIS_Z, I);
            }
            alioquin
            {
                (vacuum)_ponere(f, HARENA_RES_LATER, u * LONGUS, ALTUS
                    * (f32)h, ARCIS_Z + w * ALTUS, ZEPHYRUM);
            }
        }
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        r = _ponere(f, HARENA_RES_TECTUM, k ? LONGUS * 0.5f
            : LONGUS * -0.5f, ALTUS * (f32)IV, ARCIS_Z, ZEPHYRUM);
        r->varietas = II;
    }
}

i32
harena_ludicrum_instruere (
    HarenaRes* res,
          i64  semen)
{
    Faber f;
      i32 heroes  = ZEPHYRUM;
      i32 primus;
      i32 k;

    memset(res, ZEPHYRUM, HARENA_VORAGO_RES * magnitudo(*res));
    f.res      = res;
    f.numerus  = ZEPHYRUM;
    sors_seminare(&f.sors, semen, RIVUS);
    f.latus  = sors_intra(&f.sors, II) ? 1.0f : -1.0f;
    primus   = sors_intra(&f.sors, HARENA_HEROES);
    per (k = ZEPHYRUM; k < (i32)(magnitudo(LOCI)
        / magnitudo(LOCI[ZEPHYRUM])); k++)
    {
        HarenaRes* r = _ponere(&f, LOCI[k].genus, LOCI[k].x * f.latus,
            0.0f, LOCI[k].z, ZEPHYRUM);

        r->x += (sors_f32(&f.sors) * 2.0f - 1.0f) * TREMOR;
        r->z += (sors_f32(&f.sors) * 2.0f - 1.0f) * TREMOR;
        si (r->genus == HARENA_RES_HEROS)
        {
            r->varietas = (primus + heroes) % HARENA_HEROES;
            heroes++;
        }
        alioquin si (r->genus != HARENA_RES_HOSTIS)
        {
            /* pars gyri fortuita; figurae spectatorem vident */
            r->versio.y  = sors_f32(&f.sors) * 0.8f - 0.4f;
            r->versio.w  = 1.0f;
            r->versio    = stereometria_quaternio_normalizare(
                r->versio);
        }
    }
    _murum_ponere(&f, 0.0f, -TURRIS_Z, MURI_X, III, FALSUM);
    _murum_ponere(&f, -TURRIS_X, 0.0f, MURI_Z, II, VERUM);
    _murum_ponere(&f, TURRIS_X, 0.0f, MURI_Z, II, VERUM);
    _frontem_ponere(&f);
    _turrim_ponere(&f, -TURRIS_X, -TURRIS_Z, V);
    _turrim_ponere(&f, TURRIS_X, -TURRIS_Z, V);
    _turrim_ponere(&f, -TURRIS_X, TURRIS_Z, III);
    _turrim_ponere(&f, TURRIS_X, TURRIS_Z, III);
    _arcem_ponere(&f);
    redde f.numerus;
}

b32
harena_ludicri_in_atrio (
    f32 x,
    f32 z)
{
    redde x > -HARENA_ATRII_LONGA && x < HARENA_ATRII_LONGA
        && z > HARENA_ATRII_POSTICUM && z < HARENA_ATRII_ANTICUM;
}

b32
harena_ludicri_tignum (
    HarenaResGenus genus)
{
    redde genus >= HARENA_RES_LATER && genus <= HARENA_RES_TECTUM;
}

f32
harena_ludicri_alimentum (
    HarenaResGenus genus)
{
    redde harena_ludicri_tignum(genus) ? ALIMENTUM : 1.0f;
}
