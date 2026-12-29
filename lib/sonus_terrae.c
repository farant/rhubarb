/* sonus_terrae.c - Sonus terrae (sonus_terrae.h) */

#include "sonus_terrae.h"
#include <math.h>
#include <string.h>

#define SONUS_TERRAE_RADIUS  12.0f  /* unitates circa auditorem */

/* solum in puncto sub aqua quae ibi stat aut fluit */
interior b32
_aqua_tegit (
    constans TerrenumRegio* r,
                       f32  x,
                       f32  z)
{
    f32 aqua = terrenum_aqua_loci(r, x, z);

    /* nulla aqua (-1000): altitudo cara non quaeritur */
    redde aqua > -500.0f && terrenum_altitudo(r, x, z) < aqua;
}

vacuum
sonus_terrae_initiare (
               SonusTerrae* s,
    constans TerrenumRegio* regio)
{
    s->regio = *regio;
    s->vices = ZEPHYRUM;
}

vacuum
sonus_terrae_locum_legere (
       SonusTerrae* s,
               f32  x,
               f32  z,
    SonusLociLocus* locus)
{
    hic_manens constans f32 PUNCTA[V][II] = {
        { 0.0f, 0.0f }, { 1.0f, 0.0f }, { -1.0f, 0.0f },
        { 0.0f, 1.0f }, { 0.0f, -1.0f }
    };
    /* anuli densi: rivus angustus inter eos non lateat */
    hic_manens constans f32 RADII[VIII] = {
        3.0f, 6.0f, 9.0f, 12.0f, 15.0f, 18.0f, 21.0f, 24.0f
    };
     constans TerrenumRegio* r      = &s->regio;
                        f32  silva  = 0.0f;
                        f32  saxa   = 0.0f;
                        f32  aqua   = 0.0f;
                        i32  j;
                        i32  k;

    /* pars arborum latifoliarum: cellae circa personam (quaque
     * altera, radio XV unitatum), semel in secunda */
    si (s->vices % IV == ZEPHYRUM)
    {
        s32 cx       = (s32)floor((f64)(x / TERRENUM_CELLA));
        s32 c_z      = (s32)floor((f64)(z / TERRENUM_CELLA));
        i32 arbores  = ZEPHYRUM;
        i32 latae    = ZEPHYRUM;
        s32 a;
        s32 b;

        per (a = -VI; a <= VI; a += II)
        {
            per (b = -VI; b <= VI; b += II)
            {
                TerrenumRes res;

                si (   terrenum_res_cellae(r, cx + a, c_z + b, &res)
                    && res.genus == TERRENUM_RES_ARBOR)
                {
                    constans TerrenumSpecies* species
                        = terrenum_species(r, res.arbor);

                    arbores++;
                    si (species && species->lata)
                    {
                        latae++;
                    }
                }
            }
        }
        locus->factores[SONUS_LOCI_FRONDES] = arbores
            ? (f32)latae / (f32)arbores : 0.0f;
    }
    s->vices++;
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 punctum_x = x + PUNCTA[k][ZEPHYRUM] * SONUS_TERRAE_RADIUS;
        f32 punctum_z = z + PUNCTA[k][I] * SONUS_TERRAE_RADIUS;

        silva  += terrenum_silva(r, punctum_x, punctum_z) * 0.2f;
        saxa   += terrenum_saxetum(r, punctum_x, punctum_z) * 0.2f;
    }
    /* aqua: anulus proximus in quo solum sub aqua LOCI est (mare,
     * lacus, flumen), XII directiones, anulus quisque paulum versus;
     * in aqua ipsa plena */
    si (_aqua_tegit(r, x, z))
    {
        aqua = 1.0f;
    }
    per (j = ZEPHYRUM; j < VIII && aqua == 0.0f; j++)
    {
        per (k = ZEPHYRUM; k < XII; k++)
        {
            f64 angulus    = ((f64)k + (f64)j * 0.4)
                * 0.5235987755982988;
            f32 punctum_x = x + RADII[j] * (f32)cos(angulus);
            f32 punctum_z = z + RADII[j] * (f32)sin(angulus);

            si (_aqua_tegit(r, punctum_x, punctum_z))
            {
                aqua = 1.0f - RADII[j] / 30.0f;
                frange;
            }
        }
    }
    locus->factores[SONUS_LOCI_SILVA]    = silva;
    locus->factores[SONUS_LOCI_AQUA]     = aqua;
    locus->factores[SONUS_LOCI_SAXETUM]  = saxa;
}
