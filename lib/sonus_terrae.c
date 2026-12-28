/* sonus_terrae.c - Sonus terrae (sonus_terrae.h) */

#include "sonus_terrae.h"
#include <math.h>
#include <string.h>

#define SONUS_TERRAE_RADIUS  12.0f  /* unitates circa auditorem */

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
    hic_manens constans f32  RADII[III]  = { 6.0f, 14.0f, 24.0f };
     constans TerrenumRegio* r           = &s->regio;
                        f32  silva       = 0.0f;
                        f32  saxa        = 0.0f;
                        f32  aqua        = 0.0f;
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
    /* aqua: anulus proximus in quo solum sub aqua est (VIII
     * directiones); in aqua ipsa plena */
    si (terrenum_altitudo(r, x, z) < r->aqua)
    {
        aqua = 1.0f;
    }
    per (j = ZEPHYRUM; j < III && aqua == 0.0f; j++)
    {
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            f64 angulus    = (f64)k * 0.7853981633974483;
            f32 punctum_x  = x + RADII[j] * (f32)cos(angulus);
            f32 punctum_z  = z + RADII[j] * (f32)sin(angulus);

            si (terrenum_altitudo(r, punctum_x, punctum_z) < r->aqua)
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
