/* umbrator_typi.c - vide umbrator_typi.h */

#include "umbrator_typi.h"

#define FT  UMBRATOR_FORMA_T
#define FTS UMBRATOR_FORMA_T_VEL_SCALARE
#define F0  UMBRATOR_FORMA_NULLA

constans UmbratorInsita UMBRATOR_INSITAE[] = {
    { "lege",
        { UMBRATOR_FORMA_TEXTURA2, UMBRATOR_FORMA_CAPTOR,
            UMBRATOR_FORMA_F2, F0 },
        III, UMBRATOR_CLASSIS_NULLA, UMBRATOR_FORMA_F4, VERUM,
        "%1.Sample(%2, %3)", "%1.sample(%2, %3)" },
    { "lege_gradu",
        { UMBRATOR_FORMA_TEXTURA2, UMBRATOR_FORMA_CAPTOR,
            UMBRATOR_FORMA_F2, UMBRATOR_FORMA_F32 },
        IV, UMBRATOR_CLASSIS_NULLA, UMBRATOR_FORMA_F4, FALSUM,
        "%1.SampleLevel(%2, %3, %4)", "%1.sample(%2, %3, level(%4))" },
    { "onera",
        { UMBRATOR_FORMA_TEXTURA2, UMBRATOR_FORMA_I2, F0, F0 },
        II, UMBRATOR_CLASSIS_NULLA, UMBRATOR_FORMA_F4, FALSUM,
        "%1.Load(int3(%2, 0))", "%1.read(uint2(%2), 0)" },
    { "misce", { FT, FT, FTS, F0 },
        III, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "lerp(%1, %2, %3)", "mix(%1, %2, %3)" },
    { "satura", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "saturate(%1)", "saturate(%1)" },
    { "coerce", { FT, FTS, FTS, F0 },
        III, UMBRATOR_CLASSIS_NUMERICA, FT, FALSUM,
        "clamp(%1, %2, %3)", "clamp(%1, %2, %3)" },
    { "limen", { FTS, FT, F0, F0 },
        II, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "step(%1, %2)", "step(%1, %2)" },
    { "scalare", { FT, FT, F0, F0 },
        II, UMBRATOR_CLASSIS_VECTOR, UMBRATOR_FORMA_F32, FALSUM,
        "dot(%1, %2)", "dot(%1, %2)" },
    { "crux", { UMBRATOR_FORMA_F3, UMBRATOR_FORMA_F3, F0, F0 },
        II, UMBRATOR_CLASSIS_NULLA, UMBRATOR_FORMA_F3, FALSUM,
        "cross(%1, %2)", "cross(%1, %2)" },
    { "mensura", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_VECTOR, UMBRATOR_FORMA_F32, FALSUM,
        "length(%1)", "length(%1)" },
    { "norma", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_VECTOR, FT, FALSUM,
        "normalize(%1)", "normalize(%1)" },
    { "potentia", { FT, FTS, F0, F0 },
        II, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "pow(%1, %2)", "pow(%1, %2)" },
    { "exp", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "exp(%1)", "exp(%1)" },
    { "radix", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "sqrt(%1)", "sqrt(%1)" },
    { "pavimentum", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "floor(%1)", "floor(%1)" },
    { "absolutum", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_NUMERICA, FT, FALSUM,
        "abs(%1)", "abs(%1)" },
    { "maximum", { FT, FTS, F0, F0 },
        II, UMBRATOR_CLASSIS_NUMERICA, FT, FALSUM,
        "max(%1, %2)", "max(%1, %2)" },
    { "minimum", { FT, FTS, F0, F0 },
        II, UMBRATOR_CLASSIS_NUMERICA, FT, FALSUM,
        "min(%1, %2)", "min(%1, %2)" },
    { "derivata_x", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, VERUM,
        "ddx(%1)", "dfdx(%1)" },
    { "derivata_y", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, VERUM,
        "ddy(%1)", "dfdy(%1)" }
};

constans i32 UMBRATOR_INSITAE_NUMERUS =
    (i32)(magnitudo(UMBRATOR_INSITAE) / magnitudo(UMBRATOR_INSITAE[0]));

/* ordo = UmbratorTypus usque ad CAPTOR */
hic_manens constans character* constans TYPI[] = {
    "?", "vacuum", "b32", "i32", "i2", "i3", "i4", "f32", "f2", "f3",
    "f4", "m4", "textura2", "captor"
};

hic_manens constans character* constans SEDES[UMBRATOR_SEDES_NUMERUS] =
    {
    "quadrum", "transitus", "materia", "propria"
};

constans UmbratorInsita*
umbrator_insita_quaerere (
    chorda titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < UMBRATOR_INSITAE_NUMERUS; k++)
    {
        si (chorda_aequalis_literis(titulus,
            UMBRATOR_INSITAE[k].titulus))
        {
            redde &UMBRATOR_INSITAE[k];
        }
    }
    redde NIHIL;
}

i32
umbrator_typus_ex_nomine (
    chorda titulus)
{
    i32 k;

    per (k = (i32)UMBRATOR_TYPUS_VACUUM;
         k <= (i32)UMBRATOR_TYPUS_CAPTOR; k++)
    {
        si (chorda_aequalis_literis(titulus, TYPI[k]))
        {
            redde k;
        }
    }
    redde (i32)UMBRATOR_TYPUS_NULLUS;
}

constans character*
umbrator_typus_titulus (
    i32 typus)
{
    si (typus <= (i32)UMBRATOR_TYPUS_CAPTOR)
    {
        redde TYPI[typus];
    }
    si (typus == (i32)UMBRATOR_TYPUS_LITTERA)
    {
        redde "integer";
    }
    si (typus < (i32)UMBRATOR_TYPUS_STRUCTURA)
    {
        redde "sedes";
    }
    redde "structura";
}

i32
umbrator_typus_basis (
    i32 typus)
{
    si (   typus >= (i32)UMBRATOR_TYPUS_I32
        && typus <= (i32)UMBRATOR_TYPUS_I4)
    {
        redde (i32)UMBRATOR_TYPUS_I32;
    }
    si (   typus >= (i32)UMBRATOR_TYPUS_F32
        && typus <= (i32)UMBRATOR_TYPUS_F4)
    {
        redde (i32)UMBRATOR_TYPUS_F32;
    }
    redde (i32)UMBRATOR_TYPUS_NULLUS;
}

i32
umbrator_typus_partes (
    i32 typus)
{
    i32 basis = umbrator_typus_basis(typus);

    si (basis == (i32)UMBRATOR_TYPUS_NULLUS)
    {
        redde ZEPHYRUM;
    }
    redde typus - basis + I;
}

i32
umbrator_typus_componere (
    i32 basis,
    i32 partes)
{
    redde basis + partes - I;
}

s32
umbrator_sedes_ex_nomine (
    chorda titulus)
{
    s32 k;

    per (k = ZEPHYRUM; k < (s32)UMBRATOR_SEDES_NUMERUS; k++)
    {
        si (chorda_aequalis_literis(titulus, SEDES[k]))
        {
            redde k;
        }
    }
    redde -I;
}

constans character*
umbrator_sedes_titulus (
    i32 sedes)
{
    redde sedes < (i32)UMBRATOR_SEDES_NUMERUS ? SEDES[sedes] : "?";
}
