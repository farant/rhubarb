/* moderamen_instrumentum.c - pars pura instrumenti bin/moderamen
 * (moderamen_instrumentum.h)
 */
#include "latina.h"
#include "moderamen_instrumentum.h"
#include <stdio.h>
#include <string.h>

/* latitudo campi bullarum in linea MUTATAE */
#define CAMPUS_BULLARUM  XVII

hic_manens constans character* constans NOMINA_BULLARUM[] = {
    "A", "B", "X", "Y", "US", "UD", "TS", "TD", "SEL", "INI", "BS",
    "BD", "Csu", "Cde", "Csi", "Cdx", "DOM"
};

interior constans character*
_familia (
    ModeramenFamilia familia)
{
    commutatio (familia)
    {
        casus MODERAMEN_FAMILIA_XBOX:
            redde "xbox";
        casus MODERAMEN_FAMILIA_PLAYSTATION:
            redde "playstation";
        casus MODERAMEN_FAMILIA_NINTENDO:
            redde "nintendo";
        casus MODERAMEN_FAMILIA_ALIA:
            redde "alia";
        casus MODERAMEN_FAMILIA_IGNOTA:
        ordinarius:
            redde "ignota";
    }
}

/* Redde: longitudo addita */
interior i32
_conexa (
    constans ModeramenIdentitas* identitas,
                      character* linea)
{
    i32 longitudo = (i32)sprintf(linea, "CONEXA");
    i32 tituli;
    i32 k;

    si (identitas == NIHIL)
    {
        redde longitudo;
    }
    longitudo += (i32)sprintf(linea + longitudo, " %s",
        _familia(identitas->familia));
    tituli = identitas->tituli_longitudo;
    si (tituli > MODERAMEN_TITULI_MAXIMI)
    {
        tituli = MODERAMEN_TITULI_MAXIMI;
    }
    si (tituli == ZEPHYRUM)
    {
        redde longitudo;
    }
    linea[longitudo++] = ' ';
    linea[longitudo++] = '\'';
    per (k = ZEPHYRUM; k < tituli; k++)
    {
        insignatus character littera
            = (insignatus character)identitas->titulus[k];

        linea[longitudo++] = (littera < 0x20 || littera == 0x7F)
            ? '?' : (character)littera;
    }
    linea[longitudo++]  = '\'';
    linea[longitudo]    = '\0';
    redde longitudo;
}

/* Redde: longitudo addita */
interior i32
_mutata (
    constans ModeramenLectio* lectio,
                   character* linea)
{
    i32 longitudo = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)MODERAMEN_BULLAE_OMNES; k++)
    {
        si (((lectio->bullae >> k) & I) == ZEPHYRUM)
        {
            perge;
        }
        si (longitudo > ZEPHYRUM)
        {
            linea[longitudo++] = '+';
        }
        si (k < (i32)MODERAMEN_BULLAE_NOTAE)
        {
            longitudo += (i32)sprintf(linea + longitudo, "%s",
                NOMINA_BULLARUM[k]);
        } alioquin
        {
            longitudo += (i32)sprintf(linea + longitudo, "E%u",
                (insignatus)k);
        }
    }
    si (longitudo == ZEPHYRUM)
    {
        linea[longitudo++] = '-';
    }
    dum (longitudo < CAMPUS_BULLARUM)
    {
        linea[longitudo++] = ' ';
    }
    longitudo += (i32)sprintf(linea + longitudo,
        " S %6d %6d  D %6d %6d  T %3u %3u",
        (integer)lectio->sinister_x, (integer)lectio->sinister_y,
        (integer)lectio->dexter_x, (integer)lectio->dexter_y,
        (insignatus)lectio->trahens_sinister,
        (insignatus)lectio->trahens_dexter);
    redde longitudo;
}

i32
moderamen_instrumentum_linea (
      constans ModeramenNotitia* notitia,
    constans ModeramenIdentitas* identitas,
                            s64  initium_ms,
                      character* linea)
{
    i32 longitudo;

    si (linea == NIHIL)
    {
        redde ZEPHYRUM;
    }
    linea[ZEPHYRUM] = '\0';
    si (   notitia == NIHIL
        || (   notitia->genus != MODERAMEN_NOTITIA_CONEXA
            && notitia->genus != MODERAMEN_NOTITIA_SEIUNCTA
            && notitia->genus != MODERAMEN_NOTITIA_MUTATA))
    {
        redde ZEPHYRUM;
    }
    longitudo = (i32)sprintf(linea, "[%6ld] sedes %u ",
        (longus)(notitia->tempus_ms - initium_ms),
        (insignatus)notitia->sedes);
    si (notitia->genus == MODERAMEN_NOTITIA_CONEXA)
    {
        redde longitudo + _conexa(identitas, linea + longitudo);
    }
    si (notitia->genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        redde longitudo + (i32)sprintf(linea + longitudo, "SEIUNCTA");
    }
    redde longitudo + _mutata(&notitia->lectio, linea + longitudo);
}

vacuum
moderamen_instrumentum_signa_substituere (
        Xar* capta,
    Piscina* piscina)
{
    i64* visa;
    i32  visa_numerus = ZEPHYRUM;
    i32  numerus;
    i32  k;

    /* capta NIHIL: numerus 0. Custodia numeri 0 plantae aequivalens
     * est (piscina 0 octetos tolerat); manet ne piscina tangatur */
    numerus = xar_numerus(capta);
    si (numerus == ZEPHYRUM || piscina == NIHIL)
    {
        redde;
    }
    visa = (i64*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(i64));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ModeramenCaptum* captum
            = (ModeramenCaptum*)xar_obtinere(capta, k);
                    i32 j;

        si (!captum->identitas.signum_adest)
        {
            perge;
        }
        per (j = ZEPHYRUM; j < visa_numerus; j++)
        {
            si (visa[j] == captum->identitas.signum)
            {
                frange;
            }
        }
        si (j == visa_numerus)
        {
            visa[visa_numerus++] = captum->identitas.signum;
        }
        captum->identitas.signum = (i64)j + I;
    }
}

vacuum
moderamen_instrumentum_tempora_reducere (
    Xar* capta)
{
    ModeramenCaptum* primum_captum;
                s64  primum;
                i32  numerus;
                i32  k;

    /* NIHIL si capta NIHIL est aut vacua */
    primum_captum = (ModeramenCaptum*)xar_obtinere(capta, ZEPHYRUM);
    si (primum_captum == NIHIL)
    {
        redde;
    }
    primum   = primum_captum->tempus_ms;
    numerus  = xar_numerus(capta);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        ((ModeramenCaptum*)xar_obtinere(capta, k))->tempus_ms
            -= primum;
    }
}
