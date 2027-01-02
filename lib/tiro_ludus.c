/* tiro_ludus.c - vide tiro_ludus.h */

#include "tiro_ludus.h"
#include "sors.h"
#include <string.h>

#define CAPTUS            1.3f    /* quam prope lumen capiatur */
#define A_MEDIO           5.0f    /* persona in medio incipit */
#define INTER_LUMINA      4.0f
#define AB_ARCA           1.5f
#define TENTAMINA         LX
#define SECUNDAE_PRIMAE   VIII
#define SECUNDAE_LUMINIS  III     /* minus I post gyrum X */

constans TiroArca TIRO_ARCARUM[TIRO_ARCAE] = {
    { -8.0f, -7.0f, 3.0f, 1.6f }, { 9.0f, -10.0f, 4.0f, 3.0f },
    { 12.0f, 8.0f, 3.0f, 1.6f }, { -13.0f, 11.0f, 5.0f, 2.4f },
    { 1.0f, 15.0f, 2.0f, 1.2f }, { -17.0f, -16.0f, 3.0f, 3.6f }
};

interior b32
_prope (
    f32 x,
    f32 z,
    f32 alter_x,
    f32 alter_z,
    f32 distantia)
{
    f32 dx   = x - alter_x;
    f32 d_z  = z - alter_z;

    redde dx * dx + d_z * d_z < distantia * distantia;
}

interior b32
_locus_licet (
    constans TiroLudus* l,
                   f32  x,
                   f32  z)
{
    i32 k;

    si (_prope(x, z, 0.0f, 0.0f, A_MEDIO))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < l->luminum; k++)
    {
        si (_prope(x, z, l->lumina[k].x, l->lumina[k].z, INTER_LUMINA))
        {
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < TIRO_ARCAE; k++)
    {
        constans TiroArca* a = &TIRO_ARCARUM[k];
                      f32  r = a->latus * 0.5f + AB_ARCA;

        si (   x > a->x - r && x < a->x + r && z > a->z - r && z < a->z
            + r)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

vacuum
tiro_ludus_incipere (
    TiroLudus* l,
          i32  semen,
          i32  gyrus)
{
     s32 margo = (s32)TIRO_AREA - 2;
    Sors sors;
     i32 petita;
     i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    gyrus     = gyrus > ZEPHYRUM ? gyrus : I;
    l->gyrus  = gyrus < TIRO_GYRUS_MAXIMUS ? gyrus : TIRO_GYRUS_MAXIMUS;
    petita    = III + l->gyrus;
    petita    = petita < TIRO_LUMINA ? petita : TIRO_LUMINA;
    sors_seminare(&sors, (i64)semen, (i64)l->gyrus);
    per (k = ZEPHYRUM; k < petita * TENTAMINA && l->luminum < petita;
        k++)
    {
        f32 x = (f32)sors_inter(&sors, -margo, margo);
        f32 z = (f32)sors_inter(&sors, -margo, margo);

        si (_locus_licet(l, x, z))
        {
            l->lumina[l->luminum].x = x;
            l->lumina[l->luminum].z = z;
            l->luminum++;
        }
    }
    l->restat = (SECUNDAE_PRIMAE + l->luminum * (SECUNDAE_LUMINIS
        - (l->gyrus > X ? I : ZEPHYRUM))) * TIRO_GRADUS_PER_SECUNDAM;
}

i32
tiro_ludus_gradi (
    TiroLudus* l,
          f32  x,
          f32  z)
{
    i32 nova = ZEPHYRUM;
    i32 k;

    si (l->status != TIRO_LUDIT)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < l->luminum; k++)
    {
        TiroLumen* lumen = &l->lumina[k];

        si (!lumen->captum && _prope(x, z, lumen->x, lumen->z, CAPTUS))
        {
            lumen->captum = VERUM;
            nova++;
        }
    }
    l->capta += nova;
    /* lumen ultimum gradu ultimo captum valet */
    si (l->capta == l->luminum)
    {
        l->status = TIRO_PERFECIT;
        redde nova;
    }
    l->restat--;
    si (l->restat == ZEPHYRUM)
    {
        l->status = TIRO_SERUS;
    }
    redde nova;
}

i32
tiro_ludus_secundae (
    constans TiroLudus* l)
{
    redde (l->restat + TIRO_GRADUS_PER_SECUNDAM - I)
        / TIRO_GRADUS_PER_SECUNDAM;
}
