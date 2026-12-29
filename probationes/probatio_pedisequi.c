/* probatio_pedisequi.c - agmen laxum: sequuntur, distant, spatiantur;
 * laxitas nulla stat; semen idem, itinera eadem */

#include "latina.h"
#include "credo.h"
#include "pedisequi.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define COMITES  XII
#define TEMPUS   (1.0f / 60.0f)

nomen structura {
     Pedisequus c[COMITES];
    PedisequiDux dux;
    PedisequiMores mores;
            f32 paries;          /* x ultra quam nemo it */
} Campus;

interior vacuum
_incipere (
    Campus* a,
       f32  laxitas,
       i64  semen)
{
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->dux.ante_x       = 1.0f;
    a->mores.laxitas    = laxitas;
    a->mores.celeritas  = 8.0f;
    a->paries           = 1.0e6f;
    per (k = ZEPHYRUM; k < COMITES; k++)
    {
        pedisequi_incipere(&a->c[k], semen, k, &a->dux,
            -1.0f - (f32)(k / IV) * 0.8f, (f32)(k % IV) * 0.8f - 1.2f);
    }
}

interior vacuum
_gradus (
    Campus* a,
       f32  vx,
       f32  vz,
       i32  numerus)
{
    f32 x[COMITES];
    f32 z[COMITES];
    i32 n;
    i32 k;

    per (n = ZEPHYRUM; n < numerus; n++)
    {
        a->dux.x += vx * TEMPUS;
        a->dux.z += vz * TEMPUS;
        si (vx * vx + vz * vz > 0.0f)
        {
            f32 l = (f32)sqrt((f64)(vx * vx + vz * vz));

            a->dux.ante_x = vx / l;
            a->dux.ante_z = vz / l;
        }
        per (k = ZEPHYRUM; k < COMITES; k++)
        {
            pedisequi_sentire(&a->c[k], &a->dux, a->mores.laxitas,
                TEMPUS);
            pedisequi_velle(a->c, COMITES, k, &a->dux, k, &a->mores,
                TEMPUS, &x[k], &z[k]);
            x[k] = a->c[k].x + x[k] * TEMPUS;
            z[k] = a->c[k].z + z[k] * TEMPUS;
            x[k] = x[k] > a->paries ? a->paries : x[k];
            pedisequi_renuntiare(&a->c[k], x[k], z[k], TEMPUS);
        }
    }
}

interior f32
_a_duce (
    constans Campus* a,
                i32  k)
{
    f32 x = a->c[k].x - a->dux.x;
    f32 z = a->c[k].z - a->dux.z;

    redde (f32)sqrt((f64)(x * x + z * z));
}

/* paria propiora quam 'spatium' */
interior i32
_pressa (
    constans Campus* a,
                f32  spatium)
{
    i32 numerus = ZEPHYRUM;
    i32 j;
    i32 k;

    per (j = ZEPHYRUM; j < COMITES; j++)
    {
        per (k = j + I; k < COMITES; k++)
        {
            f32 x = a->c[j].x - a->c[k].x;
            f32 z = a->c[j].z - a->c[k].z;

            numerus += x * x + z * z < spatium * spatium ? I : ZEPHYRUM;
        }
    }
    redde numerus;
}

interior i32
_remoti (
    constans Campus* a,
                f32  longe)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < COMITES; k++)
    {
        numerus += _a_duce(a, k) > longe ? I : ZEPHYRUM;
    }
    redde numerus;
}

interior vacuum
_sectio_sequuntur (
    CredoContextus* c)
{
    Campus a;

    (vacuum)c;
    CREDO_GRADUS("currentem sequuntur nec in unum coeunt");
    _incipere(&a, 0.7f, VII);
    _gradus(&a, 6.4f, 0.0f, CCC);
    CREDO_AEQUALIS_I32(_remoti(&a, 5.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32(_pressa(&a, 0.2f), ZEPHYRUM);
    _gradus(&a, 0.0f, 6.4f, C);
    CREDO_AEQUALIS_I32(_remoti(&a, 5.5f), ZEPHYRUM);

    CREDO_GRADUS("relictus duce celeriore redit");
    a.c[III].x -= 7.0f;
    _gradus(&a, 0.0f, 6.4f, CC);
    CREDO_VERUM(_a_duce(&a, III) < 5.5f);
}

interior vacuum
_sectio_otium (
    CredoContextus* c)
{
    Campus a;
    Campus b;
       f32 iter;
       i32 moti = ZEPHYRUM;
       i32 versi = ZEPHYRUM;
       i32 k;

    (vacuum)c;
    CREDO_GRADUS("duce stante spatiantur et circumspiciunt, prope");
    _incipere(&a, 0.7f, VII);
    _gradus(&a, 6.4f, 0.0f, CC);
    _gradus(&a, 0.0f, 0.0f, CXX);
    b = a;
    _gradus(&a, 0.0f, 0.0f, DC);
    per (k = ZEPHYRUM; k < COMITES; k++)
    {
        iter   = a.c[k].iter - b.c[k].iter;
        moti   += iter > 0.4f ? I : ZEPHYRUM;
        versi  += a.c[k].ante_x * b.c[k].ante_x
            + a.c[k].ante_z * b.c[k].ante_z < 0.9f ? I : ZEPHYRUM;
        /* spatiantur, non currunt */
        CREDO_VERUM(iter < 14.0f);
    }
    CREDO_VERUM(moti >= VIII);
    CREDO_VERUM(versi >= VI);
    CREDO_AEQUALIS_I32(_remoti(&a, 5.0f), ZEPHYRUM);

    CREDO_GRADUS("laxitas nulla: stant");
    _incipere(&a, 0.0f, VII);
    _gradus(&a, 6.4f, 0.0f, CC);
    _gradus(&a, 0.0f, 0.0f, CXX);
    b = a;
    _gradus(&a, 0.0f, 0.0f, DC);
    per (k = ZEPHYRUM; k < COMITES; k++)
    {
        CREDO_VERUM(a.c[k].iter - b.c[k].iter < 0.1f);
    }

    CREDO_GRADUS("paries: nemo ad eum perpetuo nititur");
    _incipere(&a, 1.0f, VII);
    a.paries = 0.6f;
    _gradus(&a, 0.0f, 0.0f, 1200u);
    per (k = ZEPHYRUM; k < COMITES; k++)
    {
        CREDO_VERUM(pedisequi_haeret(&a.c[k]) < 0.5f);
    }
}

interior vacuum
_sectio_determinatus (
    CredoContextus* c)
{
    Campus a;
    Campus b;

    (vacuum)c;
    CREDO_GRADUS("semen idem, itinera eadem; aliud, alia");
    _incipere(&a, 0.7f, VII);
    _incipere(&b, 0.7f, VII);
    _gradus(&a, 6.4f, 0.0f, CC);
    _gradus(&b, 6.4f, 0.0f, CC);
    _gradus(&a, 0.0f, 0.0f, CCC);
    _gradus(&b, 0.0f, 0.0f, CCC);
    CREDO_VERUM(memcmp(a.c, b.c, magnitudo(a.c)) == 0);
    _incipere(&b, 0.7f, VIII);
    _gradus(&b, 6.4f, 0.0f, CC);
    _gradus(&b, 0.0f, 0.0f, CCC);
    CREDO_FALSUM(memcmp(a.c, b.c, magnitudo(a.c)) == 0);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sequuntur", _sectio_sequuntur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "otium", _sectio_otium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "determinatus", _sectio_determinatus, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("pedisequi", SECTIONES);
}
