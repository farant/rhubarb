/* moderamen_fons_forma.c - valores platformae in formam lectionis
 * (moderamen_fons_forma.h)
 */
#include "latina.h"
#include "moderamen_fons_forma.h"
#include <string.h>

s16
moderamen_forma_axis (
    f32 valor)
{
    f64 plenus;

    /* non-numerus sibi ipsi par non est */
    si (valor != valor)
    {
        redde ZEPHYRUM;
    }
    si (valor >= 1.0f)
    {
        redde (s16)MODERAMEN_AXIS_MAXIMUS;
    }
    si (valor <= -1.0f)
    {
        redde (s16)(-MODERAMEN_AXIS_MAXIMUS);
    }
    plenus = (f64)valor * (f64)MODERAMEN_AXIS_MAXIMUS;
    /* -0 hic "minor quam nihil" non est: nihil dat */
    si (plenus < 0.0)
    {
        redde (s16)(plenus - 0.5);
    }
    redde (s16)(plenus + 0.5);
}

i8
moderamen_forma_trahens (
    f32 valor)
{
    si (valor != valor || valor <= 0.0f)
    {
        redde ZEPHYRUM;
    }
    si (valor >= 1.0f)
    {
        redde (i8)MODERAMEN_TRAHENS_MAXIMUS;
    }
    redde (i8)((f64)valor * (f64)MODERAMEN_TRAHENS_MAXIMUS + 0.5);
}

i32
moderamen_forma_bullae (
    i32 bullae,
     i8 trahens_sinister,
     i8 trahens_dexter)
{
    i32 sinistra  = (i32)I << MODERAMEN_BULLA_TRAHENS_SINISTER;
    i32 dextra    = (i32)I << MODERAMEN_BULLA_TRAHENS_DEXTER;

    bullae &= ~(sinistra | dextra);
    si (trahens_sinister >= MODERAMEN_LIMEN_TRAHENTIS)
    {
        bullae |= sinistra;
    }
    si (trahens_dexter >= MODERAMEN_LIMEN_TRAHENTIS)
    {
        bullae |= dextra;
    }
    redde bullae;
}

/* littera ASCII magna in parvam */
interior character
_parva (
    character littera)
{
    si (littera >= 'A' && littera <= 'Z')
    {
        redde (character)(littera - 'A' + 'a');
    }
    redde littera;
}

/* an genus verbum (litteris parvis datum) contineat */
interior b32
_continet (
    constans character* genus,
    constans character* verbum)
{
    constans character* initium;

    per (initium = genus; *initium != '\0'; initium++)
    {
        i32 k = ZEPHYRUM;

        dum (verbum[k] != '\0' && _parva(initium[k]) == verbum[k])
        {
            k++;
        }
        si (verbum[k] == '\0')
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

ModeramenFamilia
moderamen_forma_familia (
    constans character* genus)
{
    si (genus == NIHIL || genus[ZEPHYRUM] == '\0')
    {
        redde MODERAMEN_FAMILIA_IGNOTA;
    }
    si (_continet(genus, "xbox"))
    {
        redde MODERAMEN_FAMILIA_XBOX;
    }
    si (   _continet(genus, "dualshock")
        || _continet(genus, "dualsense")
        || _continet(genus, "playstation"))
    {
        redde MODERAMEN_FAMILIA_PLAYSTATION;
    }
    si (   _continet(genus, "switch") || _continet(genus, "joy-con")
        || _continet(genus, "nintendo"))
    {
        redde MODERAMEN_FAMILIA_NINTENDO;
    }
    redde MODERAMEN_FAMILIA_ALIA;
}

i32
moderamen_forma_titulus (
    constans character* fons,
             character* titulus)
{
    i32 longitudo = ZEPHYRUM;

    si (titulus == NIHIL)
    {
        redde ZEPHYRUM;
    }
    memset(titulus, ZEPHYRUM, MODERAMEN_TITULI_MAXIMI);
    si (fons == NIHIL)
    {
        redde ZEPHYRUM;
    }
    dum (longitudo < MODERAMEN_TITULI_MAXIMI && fons[longitudo] != '\0')
    {
        longitudo++;
    }
    /* octetus sequens continuationis (10xxxxxx): truncati in media
     * littera sumus; ad initium eius recede (finis chordae
     * continuatio non est) */
    dum (longitudo > ZEPHYRUM && ((i8)fons[longitudo] & 0xC0) == 0x80)
    {
        longitudo--;
    }
    memcpy(titulus, fons, longitudo);
    redde longitudo;
}
