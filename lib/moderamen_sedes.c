/* moderamen_sedes.c - sedes moderaminum (moderamen_sedes.h) */
#include "latina.h"
#include "moderamen_sedes.h"
#include <string.h>

/* familia et titulus eadem (signum non spectatur) */
interior b32
_eadem_forma (
    constans ModeramenIdentitas* a,
    constans ModeramenIdentitas* b)
{
    si (a->familia != b->familia)
    {
        redde FALSUM;
    }
    si (a->tituli_longitudo != b->tituli_longitudo)
    {
        redde FALSUM;
    }
    redde memcmp(a->titulus, b->titulus,
        (size_t)a->tituli_longitudo) == ZEPHYRUM;
}

/* Sedes memorata quae moderamen hoc exspectat.
 * Redde: VERUM et *electa, aut FALSUM */
interior b32
_memorata (
      constans ModeramenSedilia* sedilia,
    constans ModeramenIdentitas* identitas,
                            i32* electa)
{
    b32 inventa = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        constans ModeramenSedes* sedes = &sedilia->sedes[k];

        /* sedes numquam usa memoriam vacuam tenet: si congruit,
         * eadem est quam regula 3 daret */
        si (sedes->occupata)
        {
            perge;
        }
        si (identitas->signum_adest)
        {
            si (   sedes->identitas.signum_adest
                && sedes->identitas.signum == identitas->signum)
            {
                *electa = k;
                redde VERUM;
            }
            perge;
        }
        si (sedes->identitas.signum_adest)
        {
            perge;
        }
        si (!_eadem_forma(&sedes->identitas, identitas))
        {
            perge;
        }
        si (   !inventa
            || sedes->vacatio > sedilia->sedes[*electa].vacatio)
        {
            *electa = k;
            inventa = VERUM;
        }
    }
    redde inventa;
}

vacuum
moderamen_sedilia_initiare (
    ModeramenSedilia* sedilia)
{
    si (sedilia == NIHIL)
    {
        redde;
    }
    memset(sedilia, ZEPHYRUM, magnitudo(*sedilia));
}

s32
moderamen_sedilia_assidere (
                ModeramenSedilia* sedilia,
     constans ModeramenIdentitas* identitas)
{
    ModeramenSedes* sedes;
               b32  inventa;
               i32  electa = ZEPHYRUM;
               i32  k;

    si (   sedilia == NIHIL || identitas == NIHIL
        || identitas->tituli_longitudo > MODERAMEN_TITULI_MAXIMI)
    {
        redde -1;
    }
    inventa = _memorata(sedilia, identitas, &electa);
    per (k = ZEPHYRUM; !inventa && k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        si (!sedilia->sedes[k].usa)
        {
            electa   = k;
            inventa  = VERUM;
        }
    }
    per (k = ZEPHYRUM; !inventa && k < MODERAMEN_SEDES_MAXIMAE; k++)
    {
        si (!sedilia->sedes[k].occupata)
        {
            electa   = k;
            inventa  = VERUM;
        }
    }
    si (!inventa)
    {
        sedilia->neglecta++;
        redde -1;
    }
    sedes             = &sedilia->sedes[electa];
    sedes->usa        = VERUM;
    sedes->occupata   = VERUM;
    sedes->identitas  = *identitas;
    redde (s32)electa;
}

b32
moderamen_sedilia_surgere (
    ModeramenSedilia* sedilia,
                 i32  sedes)
{
    si (   sedilia == NIHIL || sedes >= MODERAMEN_SEDES_MAXIMAE
        || !sedilia->sedes[sedes].occupata)
    {
        redde FALSUM;
    }
    sedilia->vacationes++;
    sedilia->sedes[sedes].occupata  = FALSUM;
    sedilia->sedes[sedes].vacatio   = sedilia->vacationes;
    redde VERUM;
}

b32
moderamen_sedilia_occupata (
    constans ModeramenSedilia* sedilia,
                          i32  sedes)
{
    si (sedilia == NIHIL || sedes >= MODERAMEN_SEDES_MAXIMAE)
    {
        redde FALSUM;
    }
    redde sedilia->sedes[sedes].occupata;
}

constans ModeramenIdentitas*
moderamen_sedilia_identitas (
    constans ModeramenSedilia* sedilia,
                          i32  sedes)
{
    si (   sedilia == NIHIL || sedes >= MODERAMEN_SEDES_MAXIMAE
        || !sedilia->sedes[sedes].usa)
    {
        redde NIHIL;
    }
    redde &sedilia->sedes[sedes].identitas;
}
