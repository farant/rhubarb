/* oppidum_cedens.c - vide include/oppidum_cedens.h */
#include "oppidum_cedens.h"
#include "mundus_oculi_situs.h"
#include "oppidum_rete.h"
#include <math.h>

#define PUNCTA_LINEAE     XLVIII
#define SUBGRUNDA_VIAE    1.3f     /* ante facies ad vias */
#define SUBGRUNDA_LATERIS 0.12f    /* ad vicinum: paries eius manet */
#define SUPRA_SOLUM       0.25f

interior f32
_mundi (
    s32 valor,
    f32 origo)
{
    redde (f32)valor / (f32)OPPIDUM_UNITAS + origo;
}

/* domus cuius punctum mundi est, subgrundis computatis; -I nulla */
interior s32
_domus_puncti (
    constans Oppidum* o,
                 f32  x,
                 f32  z)
{
    hic_manens constans f32 GRADUS[V][II] = { { 0.0f, 0.0f },
        { 1.2f, 0.0f }, { -1.2f, 0.0f }, { 0.0f, 1.2f },
        { 0.0f, -1.2f } };
    i32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        s32 index = oppidum_in_aedificio(o, (s32)((x + GRADUS[k][
            ZEPHYRUM] - OPPIDUM_LOCUS_X) * (f32)OPPIDUM_UNITAS),
            (s32)((z + GRADUS[k][I] - OPPIDUM_LOCUS_Z)
                * (f32)OPPIDUM_UNITAS));

        si (index >= ZEPHYRUM)
        {
            redde index;
        }
    }
    redde -I;
}

/* domum petere: locus suus, aut vacuus, aut nullus */
interior vacuum
_domum_signare (
    OppidumCedentes* c,
                b32* petita,
                s32  index)
{
    i32 k;
    i32 vacuus = OPPIDUM_CEDENTES;

    per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
    {
        si (c->vires[k] > 0.0f && c->indices[k] == index)
        {
            petita[k] = VERUM;
            redde;
        }
        si (!(c->vires[k] > 0.0f) && vacuus == OPPIDUM_CEDENTES)
        {
            vacuus = k;
        }
    }
    si (vacuus < OPPIDUM_CEDENTES)
    {
        c->indices[vacuus]  = index;
        c->vires[vacuus]    = 0.0001f;
        petita[vacuus]      = VERUM;
    }
}

interior f32
_ad_finem (
    f32 vis,
    b32 crescit,
    f32 secundae)
{
    vis += crescit ? secundae / OPPIDUM_CEDENTIS_ORTUS
        : -secundae / OPPIDUM_CEDENTIS_REDITUS;
    redde vis < 0.0f ? 0.0f : vis > 1.0f ? 1.0f : vis;
}

vacuum
oppidum_cedentes_curare (
         OppidumCedentes*  c,
    constans OppidumLocus* locus,
     constans MundusSolum* solum,
       StereometriaVector  oculus,
    constans MundusCorpus* corpus,
                      f32  altitudo,
                      f32  secundae)
{
    b32 petita[OPPIDUM_CEDENTES];
    b32 ceterum = FALSUM;
    s32 propria;
    s32 linea;
    f32 d_x;
    f32 d_z;
    f32 longa;
    i32 k;

    si (!c || !locus || !locus->oppidum || !solum || !corpus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
    {
        petita[k] = FALSUM;
    }
    propria = oppidum_in_aedificio(locus->oppidum, (s32)((corpus->x
        - OPPIDUM_LOCUS_X) * (f32)OPPIDUM_UNITAS), (s32)((corpus->z
        - OPPIDUM_LOCUS_Z) * (f32)OPPIDUM_UNITAS));
    d_x    = corpus->x - oculus.x;
    d_z    = corpus->z - oculus.z;
    longa  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z)) + 0.001f;
    per (linea = -I; linea <= I; linea++)
    {
        f32 meta_x = corpus->x - d_z / longa * 0.3f * (f32)linea;
        f32 meta_z = corpus->z + d_x / longa * 0.3f * (f32)linea;
        f32 meta_y = corpus->y + altitudo * MUNDUS_OCULI_SCOPUS;
        f32 prior  = oculus.y;

        per (k = ZEPHYRUM; k < PUNCTA_LINEAE; k++)
        {
            f32 u   = (f32)k / (f32)PUNCTA_LINEAE;
            f32 x   = oculus.x + (meta_x - oculus.x) * u;
            f32 z   = oculus.z + (meta_z - oculus.z) * u;
            f32 alt = oculus.y + (meta_y - oculus.y) * u;
            f32 y   = 0.0f;
            s32 index;

            si (   !(mundus_solum_summum(solum, x, z, &y) && alt < y)
                && !(mundus_solum_lamina(solum, x, z, &y)
                    && (prior < y) != (alt < y)))
            {
                prior = alt;
                perge;
            }
            prior  = alt;
            index  = _domus_puncti(locus->oppidum, x, z);
            si (index >= ZEPHYRUM && index != propria)
            {
                _domum_signare(c, petita, index);
            }
            alioquin
            {
                ceterum = VERUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < OPPIDUM_CEDENTES; k++)
    {
        c->vires[k] = _ad_finem(c->vires[k], petita[k], secundae);
    }
    c->ceterum = _ad_finem(c->ceterum, ceterum, secundae);
}

b32
oppidum_cedentem_describere (
    constans OppidumCedentes* c,
       constans OppidumLocus* locus,
                         i32  k,
                         f32* anguli,
                         f32* planum)
{
    constans OppidumAedificium* a;
    f32 x[IV];
    f32 z[IV];
    f32 via_x;
    f32 via_z;
    f32 latus_x;
    f32 latus_z;
    f32 longa;
    f32 summum;
    f32 imum;
    f32 clivus;
    f32 area = 0.0f;
    s32 n;

    si (   !c || !locus || !locus->oppidum || !anguli || !planum
        || k >= OPPIDUM_CEDENTES || !(c->vires[k] > 0.0f))
    {
        redde FALSUM;
    }
    a = &locus->oppidum->aedificia[c->indices[k]];
    per (n = ZEPHYRUM; n < IV; n++)
    {
        x[n] = _mundi(a->x[n], OPPIDUM_LOCUS_X);
        z[n] = _mundi(a->z[n], OPPIDUM_LOCUS_Z);
    }
    /* ab via superiore ad inferiorem; a sinistro ad dextrum */
    via_x    = (x[II] + x[III] - x[ZEPHYRUM] - x[I]) * 0.5f;
    via_z    = (z[II] + z[III] - z[ZEPHYRUM] - z[I]) * 0.5f;
    longa    = (f32)sqrt((f64)(via_x * via_x + via_z * via_z)) + 0.001f;
    via_x    /= longa;
    via_z    /= longa;
    latus_x  = x[I] + x[II] - x[ZEPHYRUM] - x[III];
    latus_z  = z[I] + z[II] - z[ZEPHYRUM] - z[III];
    summum   = (f32)sqrt((f64)(latus_x * latus_x + latus_z * latus_z))
        + 0.001f;
    latus_x  /= summum;
    latus_z  /= summum;
    per (n = ZEPHYRUM; n < IV; n++)
    {
        f32 v = n < II ? -SUBGRUNDA_VIAE : SUBGRUNDA_VIAE;
        f32 l = n == ZEPHYRUM || n == III ? -SUBGRUNDA_LATERIS
            : SUBGRUNDA_LATERIS;

        anguli[n * II]      = x[n] + via_x * v + latus_x * l;
        anguli[n * II + I]  = z[n] + via_z * v + latus_z * l;
    }
    per (n = ZEPHYRUM; n < IV; n++)
    {
        s32 m = ((n + I) & III) * II;

        area += anguli[n * II] * anguli[m + I] - anguli[m]
            * anguli[n * II + I];
    }
    si (area < 0.0f)
    {
        /* anguli I et III permutantur: circuitus vertitur */
        f32 t;

        t            = anguli[II];
        anguli[II]   = anguli[VI];
        anguli[VI]   = t;
        t            = anguli[III];
        anguli[III]  = anguli[VII];
        anguli[VII]  = t;
    }
    summum  = _mundi(a->limen_superum, locus->libra);
    imum    = _mundi(a->limen_inferum, locus->libra);
    clivus  = (imum - summum) / longa;
    planum[ZEPHYRUM]  = via_x * clivus;
    planum[I]         = via_z * clivus;
    planum[II]        = summum + SUPRA_SOLUM - clivus * ((x[ZEPHYRUM]
        + x[I]) * 0.5f * via_x + (z[ZEPHYRUM] + z[I]) * 0.5f * via_z);
    redde VERUM;
}
