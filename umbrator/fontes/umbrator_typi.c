/* umbrator_typi.c - vide umbrator_typi.h */

#include "umbrator_typi.h"
#include <string.h>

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
    /* derivatae datae: xy secundum x schermi, zw secundum y. In ramo
     * condicionis licet, ubi 'lege' derivatas suas non habet */
    { "lege_derivatis",
        { UMBRATOR_FORMA_TEXTURA2, UMBRATOR_FORMA_CAPTOR,
            UMBRATOR_FORMA_F2, UMBRATOR_FORMA_F4 },
        IV, UMBRATOR_CLASSIS_NULLA, UMBRATOR_FORMA_F4, FALSUM,
        "%1.SampleGrad(%2, %3, (%4).xy, (%4).zw)",
        "%1.sample(%2, %3, gradient2d((%4).xy, (%4).zw))" },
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
    { "sinus", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "sin(%1)", "sin(%1)" },
    { "cosinus", { FT, F0, F0, F0 },
        I, UMBRATOR_CLASSIS_FLUITANS, FT, FALSUM,
        "cos(%1)", "cos(%1)" },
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

/* verba et functiones HLSL et Metal (C++) quae nomen declaratum
 * esse non possunt. Typi 'float4', 'int2' cet. per praefixum infra. */
hic_manens constans character* constans RESERVATA[] = {
    "asm", "asm_fragment", "bool", "break", "buffer", "case",
    "cbuffer", "centroid", "class", "column_major", "compile",
    "compile_fragment", "const", "continue", "default", "discard",
    "do", "double", "dword", "else", "export", "extern", "false",
    "float", "for", "fxgroup", "groupshared", "half", "if", "in",
    "inline", "inout", "int", "interface", "line", "lineadj",
    "linear", "matrix", "min10float", "min12int", "min16float",
    "min16int", "min16uint", "namespace", "nointerpolation",
    "noperspective", "null", "out", "packoffset", "pass",
    "pixelfragment", "pixelshader", "point", "precise", "register",
    "return", "row_major", "sample", "sampler", "shared", "snorm",
    "stateblock", "static", "string", "struct", "switch", "tbuffer",
    "technique", "texture", "triangle", "triangleadj", "typedef",
    "uint", "uniform", "unorm", "unsigned", "vector",
    "vertexfragment", "vertexshader", "void", "volatile", "while",
    "abs", "acos", "all", "any", "asin", "atan", "atan2", "ceil",
    "clamp", "clip", "cos", "cosh", "cross", "ddx", "ddy", "degrees",
    "determinant", "distance", "dot", "exp", "exp2", "faceforward",
    "floor", "fmod", "frac", "frexp", "fwidth", "isinf", "isnan",
    "ldexp", "length", "lerp", "lit", "log", "log10", "log2", "mad",
    "max", "min", "modf", "mul", "noise", "normalize", "pow",
    "radians", "rcp", "reflect", "refract", "round", "rsqrt",
    "saturate", "sign", "sin", "sincos", "sinh", "smoothstep", "sqrt",
    "step", "tan", "tanh", "transpose", "trunc", "alignas", "alignof",
    "and", "auto", "bitand", "bitor", "catch", "char", "compl",
    "constexpr", "decltype", "delete", "dynamic_cast", "enum",
    "explicit", "friend", "goto", "long", "mutable", "new",
    "noexcept", "not", "nullptr", "operator", "or", "private",
    "protected", "public", "reinterpret_cast", "short", "signed",
    "sizeof", "static_assert", "static_cast", "template", "this",
    "throw", "true", "try", "typeid", "typename", "union", "using",
    "virtual", "wchar_t", "xor", "kernel", "vertex", "fragment",
    "constant", "device", "thread", "access", "level", "bias",
    "gradient2d", "mix", "fract", "dfdx", "dfdy", "main", "metal",
    "half2", "half3", "half4", "uchar", "ushort", "ulong", "size_t",
    "ptrdiff_t"
};

/* praefixum quodlibet sequatur */
hic_manens constans character* constans RESERVATA_PRAEFIXA[] = {
    "Texture", "Sampler", "RWTexture", "SV_", "umbrator_", "texture",
    "sampler", "packed_", "gl_"
};

/* typi machinae: praefixum cum NUMERO sequente (float4, int2x2,
 * half3); 'intus' et 'inter' libera manent */
hic_manens constans character* constans RESERVATA_TYPORUM[] = {
    "float", "int", "uint", "bool", "half", "double", "min16float",
    "min16int", "short", "ushort", "char", "uchar", "long", "ulong"
};

interior b32
_incipit (
                chorda  titulus,
    constans character* praefixum)
{
    i32 m = (i32)strlen(praefixum);

    redde titulus.mensura >= m
        && memcmp(titulus.datum, praefixum, (size_t)m) == ZEPHYRUM;
}

b32
umbrator_nomen_reservatum (
    chorda titulus)
{
    i32 k;

    si (titulus.mensura == ZEPHYRUM || titulus.datum[0] == '_')
    {
        redde VERUM;
    }
    per (k = I; k < (i32)titulus.mensura; k++)
    {
        si (titulus.datum[k] == '_' && titulus.datum[k - I] == '_')
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM;
         k < (i32)(magnitudo(RESERVATA) / magnitudo(RESERVATA[0])); k++)
    {
        si (chorda_aequalis_literis(titulus, RESERVATA[k]))
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM;
         k < (i32)(magnitudo(RESERVATA_PRAEFIXA)
             / magnitudo(RESERVATA_PRAEFIXA[0])); k++)
    {
        si (_incipit(titulus, RESERVATA_PRAEFIXA[k]))
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM;
         k < (i32)(magnitudo(RESERVATA_TYPORUM)
             / magnitudo(RESERVATA_TYPORUM[0])); k++)
    {
        i32 m = (i32)strlen(RESERVATA_TYPORUM[k]);

        si (   _incipit(titulus, RESERVATA_TYPORUM[k])
            && (   titulus.mensura == m
                || (   titulus.datum[m] >= '0'
                    && titulus.datum[m] <= '9')))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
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
    si (   typus == (i32)UMBRATOR_TYPUS_SERIES_F4
        || typus == (i32)UMBRATOR_TYPUS_SERIES_M4)
    {
        redde "series";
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
