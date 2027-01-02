/* probatio_umbrator_hlsl.c - emissores: HLSL, plagula C, lector
 * fontium
 *
 * LEX: (I) textus HLSL exemplaris parvi ad octetum asseritur; (II)
 * lineae: quaeque sententia in linea fontis sui stat ('#line' et
 * lineae vacuae computantur); (III) in Windows OMNIS textus emissus
 * per D3DCompile vertitur, monitis ut erroribus - umbratores veri et
 * exemplar quod omnem structuram linguae tangit; (IV) error
 * compilatoris machinae lineam FONTIS NOSTRI nominat.
 */

#include "umbrator_systema_d3d.h"   /* ANTE latina.h */
#include "latina.h"
#include "credo.h"
#include "umbrator_iudex.h"
#include "umbrator_typi.h"
#include "umbrator_hlsl.h"
#include "umbrator_metal.h"
#include "umbrator_c.h"
#include "umbrator_fontes.h"
#include "piscina.h"
#include "filum.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

#define NUMERUS(tabula) \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[0])))

#define DIRECTORIUM "umbrator/probationes/fixa/umbratores/"


/* ==================================================
 * Adiutores
 * ================================================== */

interior UmbratorIudicium*
_iudicare (
        CredoContextus* c,
    constans character* fons)
{
        UmbratorFons* tabula = (UmbratorFons*)piscina_allocare(
            c->piscina, magnitudo(UmbratorFons));
    UmbratorIudicium* x;
                 i32  k;

    tabula[0].via = "casus.umbrator";
    tabula[0].textus = fons;
    tabula[0].mensura = (s32)strlen(fons);
    x = umbrator_iudicare(c->piscina, tabula, I, "casus.umbrator");
    CREDO_NECESSE_NON_NIHIL(x);
    si (!x->sanum)
    {
        per (k = ZEPHYRUM; k < xar_numerus(x->culpae); k++)
        {
            UmbratorCulpa* e = (UmbratorCulpa*)xar_obtinere(x->culpae,
                k);

            imprimere("      %u:%u %s\n", e->linea, e->columna,
                umbrator_culpa_titulus(e->codex));
        }
    }
    CREDO_NECESSE(x->sanum);
    redde x;
}

/* textus HLSL cum octeto nullo terminante */
interior constans character*
_hlsl (
        CredoContextus* c,
      UmbratorIudicium* x)
{
       chorda  t = umbrator_hlsl_scribere(c->piscina, x);
    character* p;

    CREDO_NECESSE(t.mensura > ZEPHYRUM);
    p = (character*)piscina_allocare(c->piscina,
        (memoriae_index)t.mensura + I);
    memcpy(p, t.datum, (size_t)t.mensura);
    p[t.mensura] = '\0';
    redde p;
}

interior UmbratorIudicium*
_verum_iudicare (
        CredoContextus* c,
    constans character* titulus,
        UmbratorFontes* fontes)
{
           character via[CXXVIII];
    UmbratorIudicium* x;

    sprintf(via, DIRECTORIUM "%s.umbrator", titulus);
    CREDO_NECESSE(umbrator_fontes_legere(c->piscina, via, fontes));
    x = umbrator_iudicare(c->piscina, fontes->fontes, fontes->numerus,
        fontes->radix);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_NECESSE(x->sanum);
    redde x;
}

#ifdef _WIN32
/* VERUM = vertitur sine monitis; aliter textus compilatoris in
 * 'nuntius' */
interior b32
_d3d_vertere (
    constans character* fons,
    constans character* introitus,
    constans character* scopus,
             character* nuntius,
                   i32  nuntii_mensura)
{
    ID3DBlob* codex   = NIHIL;
    ID3DBlob* errores = NIHIL;
         b32  bene;

    nuntius[0] = '\0';
    (vacuum)D3DCompile(fons, strlen(fons), "probatio", NIHIL, NIHIL,
        introitus, scopus, D3DCOMPILE_WARNINGS_ARE_ERRORS, ZEPHYRUM,
        &codex, &errores);
    bene = codex != NIHIL;
    si (errores != NIHIL)
    {
        strncpy(nuntius,
            (constans character*)ID3D10Blob_GetBufferPointer(errores),
            (size_t)nuntii_mensura - I);
        nuntius[nuntii_mensura - I] = '\0';
        (vacuum)ID3D10Blob_Release(errores);
    }
    si (codex != NIHIL)
    {
        (vacuum)ID3D10Blob_Release(codex);
    }
    redde bene;
}
#endif

/* omnes introitus unitatis per D3DCompile (extra Windows: nihil) */
interior vacuum
_omnes_vertere (
        CredoContextus* c,
      UmbratorIudicium* x,
    constans character* hlsl,
                   i32* versi)
{
#ifdef _WIN32
    character nuntius[MMXLVIII];
    character introitus[CXXVIII];
          i32 k;

    per (k = ZEPHYRUM; k < xar_numerus(x->functiones); k++)
    {
        UmbratorFunctio* f = (UmbratorFunctio*)xar_obtinere(
            x->functiones, k);
                    b32  bene;

        si (f->gradus == (i32)UMBRATOR_GRADUS_NULLUS)
        {
            perge;
        }
        sprintf(introitus, "%.*s", (integer)f->titulus.mensura,
            (constans character*)f->titulus.datum);
        bene = _d3d_vertere(hlsl, introitus,
            f->gradus == (i32)UMBRATOR_GRADUS_VERTEX
                ? "vs_5_0" : "ps_5_0", nuntius, MMXLVIII);
        si (!bene)
        {
            imprimere("    %s NON VERTITUR:\n%s\n%s\n", introitus,
                nuntius, hlsl);
        }
        CREDO_VERUM(bene);
        (*versi)++;
    }
#else
    (vacuum)c;
    (vacuum)x;
    (vacuum)hlsl;
    (vacuum)versi;
#endif
}


/* ==================================================
 * I. exemplar ad octetum
 * ================================================== */

hic_manens constans character* constans FONS_PARVUS =
    "truncus Propria : propria {\n"
    "    f4 color;\n"
    "    m4 forma;\n"
    "}\n"
    "textura2 imago : 0;\n"
    "captor proximus : 1;\n"
    "structura Vertex {\n"
    "    f2 uv;\n"
    "    f4 locus : positio;\n"
    "    f3 nor;\n"
    "}\n"
    "\n"
    "/* commentum */\n"
    "vertex Vertex vertices (f3 p, f2 uv)\n"
    "{\n"
    "    Vertex v;\n"
    "\n"
    "    v.locus = propria.forma * f4(p, 1);\n"
    "    v.uv = uv * 2;\n"
    "    v.nor = -p;\n"
    "    redde v;\n"
    "}\n"
    "pixelum f4 pixela (Vertex v)\n"
    "{\n"
    "    f4 c = lege(imago, proximus, v.uv);\n"
    "    si (c.a < 0.5) { excide; }\n"
    "    alioquin si (c.a > 2.0)\n"
    "    {\n"
    "        c.a = 1;\n"
    "    }\n"
    "    redde misce(c,\n"
    "        propria.color,\n"
    "        0.5);\n"
    "}\n";

hic_manens constans character* constans HLSL_PARVUS =
    "/* GENERATUM ab umbratore ex casus.umbrator - noli manu mutare"
    " */\n"
    "struct Propria {\n"
    "    float4 color;\n"
    "    float4x4 forma;\n"
    "};\n"
    "cbuffer Propria : register(b3) { Propria propria; };\n"
    "Texture2D imago : register(t0);\n"
    "SamplerState proximus : register(s1);\n"
    "struct Vertex {\n"
    "    float2 uv : TEXCOORD0;\n"
    "    float4 locus : SV_Position;\n"
    "    float3 nor : TEXCOORD1;\n"
    "};\n"
    "#line 14 \"casus.umbrator\"\n"
    "Vertex vertices(float3 p : ATTR0, float2 uv : ATTR1)\n"
    "{\n"
    "    Vertex v;\n"
    "\n"
    "    v.locus = mul(propria.forma, float4(p, 1.0));\n"
    "    v.uv = uv * 2.0;\n"
    "    v.nor = -p;\n"
    "    return v;\n"
    "}\n"
    "#line 23 \"casus.umbrator\"\n"
    "float4 pixela(Vertex v) : SV_Target\n"
    "{\n"
    "    float4 c = imago.Sample(proximus, v.uv);\n"
    "    if (c.a < 0.5) { discard; }\n"
    "    else if (c.a > 2.0)\n"
    "    {\n"
    "        c.a = 1.0;\n"
    "    }\n"
    "    return lerp(c, propria.color, 0.5);\n"
    "\n"
    "\n"
    "}\n";

interior vacuum
_exemplar_probare (
    CredoContextus* c)
{
      UmbratorIudicium* x      = _iudicare(c, FONS_PARVUS);
    constans character* h      = _hlsl(c, x);
                   i32  versi  = ZEPHYRUM;
                chorda  nulla;

    si (strcmp(h, HLSL_PARVUS) != ZEPHYRUM)
    {
        imprimere("---- emissum ----\n%s---- exspectatum ----\n%s", h,
            HLSL_PARVUS);
    }
    CREDO_VERUM(strcmp(h, HLSL_PARVUS) == ZEPHYRUM);
    _omnes_vertere(c, x, h, &versi);

    CREDO_GRADUS("hiatus magnus: signum lineae");
    {
        /* \x27redde\x27 in linea XII fontis: hiatus VIII linearum */
        UmbratorIudicium* y = _iudicare(c,
            "f32 g (f32 a)\n"
            "{\n"
            "    f32 b = a;\n"
            "\n\n\n\n\n\n\n\n"
            "    redde b;\n"
            "}\n");
        constans character* t = _hlsl(c, y);

        CREDO_NON_NIHIL(strstr(t,
            "#line 1 \"casus.umbrator\"\n"
            "float g(float a)\n"
            "{\n"
            "    float b = a;\n"
            "#line 12\n"
            "    return b;\n"
            "}\n"));
    }

    CREDO_GRADUS("index verticis primus: attributa ab ATTR0");
    {
        UmbratorIudicium* y = _iudicare(c,
            "structura V { f4 locus : positio; }\n"
            "vertex V vertices (i32 k : index_verticis, f3 p, f2 q)\n"
            "{\n"
            "    V v;\n"
            "    v.locus = f4(p, f32(k)) + f4(q, q);\n"
            "    redde v;\n"
            "}\n");
        constans character* t      = _hlsl(c, y);
                       i32  versi  = ZEPHYRUM;

        CREDO_NON_NIHIL(strstr(t, "V vertices(uint umbrator_k : "
            "SV_VertexID, float3 p : ATTR0, float2 q : ATTR1)"));
        _omnes_vertere(c, y, t, &versi);
    }

    CREDO_GRADUS("iudicium NIHIL aut non sanum recusatur");
    nulla = umbrator_hlsl_scribere(c->piscina, NIHIL);
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    nulla = umbrator_hlsl_scribere(NIHIL, x);
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    {
        UmbratorFons t[I];
        UmbratorIudicium* pravum;

        t[0].via      = "p";
        t[0].textus   = "f32 g () { redde abest; }";
        t[0].mensura  = (s32)strlen(t[0].textus);
        pravum        = umbrator_iudicare(c->piscina, t, I, "p");
        CREDO_NECESSE_NON_NIHIL(pravum);
        CREDO_FALSUM(pravum->sanum);
        nulla = umbrator_hlsl_scribere(c->piscina, pravum);
        CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    }
}


/* ==================================================
 * II. omnis structura linguae per compilatorem machinae
 * ================================================== */

hic_manens constans character* constans FONS_OMNIA =
    "truncus Quadrum : quadrum { m4 pm; f4 pv; }\n"
    "truncus Transitus : transitus { f4 ta; }\n"
    "truncus Materia : materia { f4 ma; }\n"
    "truncus Propria : propria { f4 pa; m4 pb; f4 ps[3]; }\n"
    "textura2 tex : 0;\n"
    "textura2 alt : 3;\n"
    "captor cap : 0;\n"
    "captor lin : 2;\n"
    "structura Vertex {\n"
    "    f4 locus : positio;\n"
    "    f2 uv;\n"
    "    f3 nor;\n"
    "    f32 unus;\n"
    "    f4 col;\n"
    "}\n"
    "f32 adiutor (f32 a, i32 n, b32 b, f2 v)\n"
    "{\n"
    "    f32 r = a;\n"
    "    i32 i;\n"
    "    i32 j = n;\n"
    "    i2 w = i2(n, 2);\n"
    "    i3 w3 = i3(w, 1);\n"
    "    i4 w4 = i4(w3, n);\n"
    "    b32 d = !b && a < 1.0 || n >= 2 && n != 5;\n"
    "    per (i = -2; i <= 3; i++)\n"
    "    {\n"
    "        r += f32(i) * 0.25 + propria.ps[(i + 2) & 1].y;\n"
    "        j++;\n"
    "    }\n"
    "    per (i = 0; i < 2; i++) { j--; r -= 1; r *= 2; r /= 3; }\n"
    "    j = (j << 1) & 6 | n >> 1;\n"
    "    j = -j + w.x * w4.w - w3.z / 2;\n"
    "    si (d == b) { r = r + v.x; } alioquin { r = - -r; }\n"
    "    {\n"
    "        f32 intus = r > 0.0 ? r : j > 0 ? 1.0 : 2;\n"
    "        r = intus;\n"
    "    }\n"
    "    redde r + f32(j) + f2(w).y;\n"
    "}\n"
    "vacuum nihil_agit () { redde; }\n"
    "vertex Vertex vertices (f3 locus, f2 uv, f4 col,\n"
    "    i32 k : index_verticis)\n"
    "{\n"
    "    Vertex v;\n"
    "    v.locus = quadrum.pm * (propria.pb * f4(locus, 1.0));\n"
    "    v.uv = uv + f2((k << 1) & 2, k & 2) + quadrum.pv.xy;\n"
    "    v.nor = norma(locus + 0.001);\n"
    "    v.unus = adiutor(uv.x, k, k > 2, uv)\n"
    "        + lege_gradu(alt, lin, uv, 0).r\n"
    "        + onera(tex, i2(uv)).g;\n"
    "    v.col = col * transitus.ta + materia.ma;\n"
    "    nihil_agit();\n"
    "    redde v;\n"
    "}\n"
    "pixelum f4 pixela (Vertex v)\n"
    "{\n"
    "    f4 c = lege(tex, cap, v.uv);\n"
    "    f3 n = crux(v.nor, f3(0, 1, 0));\n"
    "    f32 s = scalare(n, v.nor) + mensura(v.uv);\n"
    "    f2 p = pavimentum(v.uv) + absolutum(v.uv);\n"
    "    f3 q = potentia(absolutum(v.nor) + 0.1, 2.0);\n"
    "    c.rgb = misce(c.rgb, q, satura(s));\n"
    "    c.rg += maximum(p, 0.0) + minimum(p, f2(1, 1));\n"
    "    c.b = coerce(c.b, 0.0, 1) + limen(0.5, s) + exp(-s)\n"
    "        + radix(absolutum(s) + 1.0) + sinus(s) + cosinus(s);\n"
    "    c.a = derivata_x(v.unus) + derivata_y(v.unus)\n"
    "        + onera(alt, i2(1, 2)).a;\n"
    "    si (c.a < propria.pa.x) { excide; }\n"
    "    redde c * v.col + lege_gradu(alt, lin, v.uv, 1.0)\n"
    "        + lege_derivatis(alt, lin, v.uv, v.col + c)\n"
    "        + propria.pb * c;\n"
    "}\n"
    "pixelum vacuum excisor (Vertex v)\n"
    "{\n"
    "    si (lege(tex, cap, v.uv).a < 0.5) { excide; }\n"
    "}\n";

interior vacuum
_omnia_probare (
    CredoContextus* c)
{
      UmbratorIudicium* x      = _iudicare(c, FONS_OMNIA);
    constans character* h      = _hlsl(c, x);
                   i32  versi  = ZEPHYRUM;

    /* forma quae propria HLSL est */
    CREDO_NON_NIHIL(strstr(h, "cbuffer Quadrum : register(b0) "
        "{ Quadrum quadrum; };"));
    CREDO_NON_NIHIL(strstr(h, "cbuffer Transitus : register(b1) "
        "{ Transitus transitus; };"));
    CREDO_NON_NIHIL(strstr(h, "cbuffer Materia : register(b2) "
        "{ Materia materia; };"));
    CREDO_NON_NIHIL(strstr(h, "Texture2D alt : register(t3);"));
    CREDO_NON_NIHIL(strstr(h, "SamplerState lin : register(s2);"));
    CREDO_NON_NIHIL(strstr(h, "sin(s) + cos(s)"));
    CREDO_NON_NIHIL(strstr(h, "float unus : TEXCOORD2;"));
    CREDO_NON_NIHIL(strstr(h, "float4 col : TEXCOORD3;"));
    /* index verticis: uint in signatura, int in corpore; attributa
     * sine eo numerantur */
    CREDO_NON_NIHIL(strstr(h, "Vertex vertices(float3 locus : ATTR0, "
        "float2 uv : ATTR1, float4 col : ATTR2, "
        "uint umbrator_k : SV_VertexID)"));
    CREDO_NON_NIHIL(strstr(h, "{ int k = (int)umbrator_k;"));
    CREDO_NON_NIHIL(strstr(h, "void excisor(Vertex v)\n"));
    CREDO_NIHIL(strstr(h, "excisor(Vertex v) : SV_Target"));
    CREDO_NON_NIHIL(strstr(h, "mul(quadrum.pm, (mul(propria.pb, "
        "float4(locus, 1.0))))"));
    CREDO_NON_NIHIL(strstr(h, "r = - -r;"));
    CREDO_NON_NIHIL(strstr(h, "tex.Load(int3(int2(uv), 0)).g"));
    CREDO_NON_NIHIL(strstr(h, "alt.SampleLevel(lin, uv, 0.0).r"));
    CREDO_NON_NIHIL(strstr(h, "alt.SampleGrad(lin, v.uv, "
        "(v.col + c).xy, (v.col + c).zw)"));
    CREDO_NON_NIHIL(strstr(h, "r > 0.0 ? r : j > 0 ? 1.0 : 2.0;"));
    CREDO_NON_NIHIL(strstr(h, "for (i = -2; i <= 3; i++)"));
    CREDO_NON_NIHIL(strstr(h, "r -= 1.0; r *= 2.0; r /= 3.0;"));
    /* nihil Latini in corporibus manet */
    CREDO_NIHIL(strstr(h, "redde"));
    CREDO_NIHIL(strstr(h, "excide"));
    CREDO_NIHIL(strstr(h, "alioquin"));
    CREDO_NIHIL(strstr(h, "lege"));
    CREDO_NIHIL(strstr(h, "f32"));

    _omnes_vertere(c, x, h, &versi);
#ifdef _WIN32
    CREDO_AEQUALIS_I32(versi, III);
#endif
}


/* ==================================================
 * III. umbratores veri: lineae et compilator machinae
 * ================================================== */

hic_manens constans character* constans VERI[] = {
    "planus", "umbrosus", "lucidus", "caelum", "nebula", "tonus"
};

nomen structura {
    constans character* hlsl;      /* verbum in effusione */
    constans character* fons;      /* verbum in linea fontis */
} Par;

hic_manens constans Par PARIA[] = {
    { "return", "redde" },
    { "discard;", "excide" },
    { "for (", "per (" },
    { "if (", "si (" }
};

/* linea 'numerus' (I-basata) plagulae; mensura in *m; NIHIL = extra */
interior constans character*
_linea_fontis (
    constans UmbratorFons* f,
                      i32  numerus,
                      i32* m)
{
    constans character* p      = f->textus;
    constans character* finis  = f->textus + f->mensura;
    constans character* q;
                   i32  k = I;

    dum (p < finis && k < numerus)
    {
        si (*p == '\n')
        {
            k++;
        }
        p++;
    }
    si (k != numerus || p >= finis)
    {
        redde NIHIL;
    }
    q = p;
    dum (q < finis && *q != '\n')
    {
        q++;
    }
    *m = (i32)(q - p);
    redde p;
}

interior b32
_continet (
    constans character* p,
                   i32  m,
    constans character* verbum)
{
    i32 v = (i32)strlen(verbum);
    i32 k;

    per (k = ZEPHYRUM; k + v <= m; k++)
    {
        si (memcmp(p + k, verbum, (size_t)v) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* quaeque linea effusionis quae verbum sententiae fert in linea
 * fontis stat quae verbum Latinum respondens fert; reddit numerum
 * linearum sic probatarum */
interior i32
_lineas_probare (
          CredoContextus* c,
    constans UmbratorFontes* fontes,
      constans character* hlsl)
{
       constans character* p         = hlsl;
    constans UmbratorFons* plagula   = NIHIL;
                      i32  linea     = ZEPHYRUM;
                      i32  probatae  = ZEPHYRUM;

    (vacuum)c;
    dum (*p != '\0')
    {
        constans character* finis = strchr(p, '\n');
                       i32  m = finis != NIHIL ? (i32)(finis - p)
                           : (i32)strlen(p);
                       i32 k;

        si (m > VI && memcmp(p, "#line ", VI) == ZEPHYRUM)
        {
            integer n = ZEPHYRUM;
          character via[CXXVIII];

            via[0] = '\0';
            (vacuum)sscanf(p, "#line %d \"%127[^\"]\"", &n, via);
            si (via[0] != '\0')
            {
                plagula = NIHIL;
                per (k = ZEPHYRUM; k < fontes->numerus; k++)
                {
                    si (strcmp(fontes->fontes[k].via, via) == ZEPHYRUM)
                    {
                        plagula = &fontes->fontes[k];
                    }
                }
                CREDO_NON_NIHIL(plagula);
            }
            linea = (i32)n - I;    /* linea SEQUENS est n */
        }
        alioquin
        {
            linea++;
            per (k = ZEPHYRUM; plagula != NIHIL && k < NUMERUS(PARIA);
                 k++)
            {
                si (_continet(p, m, PARIA[k].hlsl))
                {
                    constans character* f;
                                   i32  fontis_mensura = ZEPHYRUM;

                    f = _linea_fontis(plagula, linea, &fontis_mensura);
                    si (   f == NIHIL
                        || !_continet(f, fontis_mensura, PARIA[k].fons))
                    {
                        imprimere("    linea %u (%s): '%.*s'\n"
                            "      fons: '%.*s'\n", linea, plagula->via,
                            (integer)m, p, (integer)fontis_mensura,
                            f != NIHIL ? f : "");
                    }
                    CREDO_NON_NIHIL(f);
                    CREDO_VERUM(f != NIHIL
                        && _continet(f, fontis_mensura, PARIA[k].fons));
                    probatae++;
                }
            }
        }
        si (finis == NIHIL)
        {
            frange;
        }
        p = finis + I;
    }
    redde probatae;
}

interior vacuum
_veros_probare (
    CredoContextus* c)
{
    i32 versi   = ZEPHYRUM;
    i32 lineae  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(VERI); k++)
    {
            UmbratorFontes* fontes = (UmbratorFontes*)piscina_allocare(
                c->piscina, magnitudo(UmbratorFontes));
          UmbratorIudicium* x = _verum_iudicare(c, VERI[k], fontes);
        constans character* h = _hlsl(c, x);

        lineae += _lineas_probare(c, fontes, h);
        _omnes_vertere(c, x, h, &versi);
        CREDO_NON_NIHIL(umbrator_c_introitus(x, "vertices",
            (i32)UMBRATOR_GRADUS_VERTEX));
        CREDO_NON_NIHIL(umbrator_c_introitus(x, "pixela",
            (i32)UMBRATOR_GRADUS_PIXELUM));
    }
    imprimere("  umbratores %u, introitus versi %u, lineae %u\n",
        k, versi, lineae);
    CREDO_MAIOR_I32(lineae, L);
#ifdef _WIN32
    CREDO_AEQUALIS_I32(versi, XII);
#endif
}


/* ==================================================
 * IV. error compilatoris machinae lineam fontis nostri nominat
 * ================================================== */

interior vacuum
_errorem_probare (
    CredoContextus* c)
{
    /* iudex noster usum localis ante assignationem NON probat;
     * compilator machinae eum recusat (X3578): hoc ad lineam XIV
     * fontis referri debet */
    hic_manens constans character* constans FONS =
        "structura Vertex {\n"
        "    f4 locus : positio;\n"
        "}\n"
        "\n"
        "\n"
        "\n"
        "\n"
        "/* commentum longum\n"
        " * quod lineas\n"
        " * occupat */\n"
        "pixelum f4 pixela (Vertex v)\n"
        "{\n"
        "    f4 c;\n"
        "    redde c + v.locus;\n"
        "}\n";
      UmbratorIudicium* x = _iudicare(c, FONS);
    constans character* h = _hlsl(c, x);

    /* ubique: functio lineam XI fontis nominat et sententiae lineas
     * XIII et XIV tenent */
    CREDO_NON_NIHIL(strstr(h,
        "#line 11 \"casus.umbrator\"\n"
        "float4 pixela(Vertex v) : SV_Target\n"
        "{\n"
        "    float4 c;\n"
        "    return c + v.locus;\n"
        "}\n"));
#ifdef _WIN32
    {
        character nuntius[MMXLVIII];

        CREDO_FALSUM(_d3d_vertere(h, "pixela", "ps_5_0", nuntius,
            MMXLVIII));
        si (strstr(nuntius, "casus.umbrator(14,") == NIHIL)
        {
            imprimere("    nuntius: %s\n", nuntius);
        }
        CREDO_NON_NIHIL(strstr(nuntius, "casus.umbrator(14,"));
    }
#endif
}


/* ==================================================
 * V. lector fontium
 * ================================================== */

interior vacuum
_fontes_probare (
    CredoContextus* c)
{
    UmbratorFontes* f = (UmbratorFontes*)piscina_allocare(c->piscina,
        magnitudo(UmbratorFontes));

    CREDO_NECESSE(umbrator_fontes_legere(c->piscina,
        DIRECTORIUM "lucidus.umbrator", f));
    CREDO_AEQUALIS_I32(f->numerus, II);
    CREDO_VERUM(strcmp(f->radix, "lucidus.umbrator") == ZEPHYRUM);
    CREDO_VERUM(strcmp(f->fontes[0].via, "lucidus.umbrator")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(f->fontes[I].via, "communis.umbrator")
        == ZEPHYRUM);
    CREDO_MAIOR_I32((i32)f->fontes[I].mensura, C);

    CREDO_NECESSE(umbrator_fontes_legere(c->piscina,
        DIRECTORIUM "tonus.umbrator", f));
    CREDO_AEQUALIS_I32(f->numerus, II);
    CREDO_VERUM(strcmp(f->fontes[I].via, "triangulum.umbrator")
        == ZEPHYRUM);

    CREDO_GRADUS("circulus et plagula bis inclusa: quaeque semel");
    CREDO_NECESSE(umbrator_fontes_legere(c->piscina,
        "umbrator/probationes/fixa/inclusiones/a.umbrator", f));
    CREDO_AEQUALIS_I32(f->numerus, III);
    CREDO_VERUM(strcmp(f->fontes[0].via, "a.umbrator") == ZEPHYRUM);
    CREDO_VERUM(strcmp(f->fontes[I].via, "b.umbrator") == ZEPHYRUM);
    CREDO_VERUM(strcmp(f->fontes[II].via, "c.umbrator") == ZEPHYRUM);

    CREDO_GRADUS("radix absens");
    CREDO_FALSUM(umbrator_fontes_legere(c->piscina,
        DIRECTORIUM "abest.umbrator", f));
    CREDO_AEQUALIS_I32(f->numerus, ZEPHYRUM);
    CREDO_FALSUM(umbrator_fontes_legere(c->piscina, NIHIL, f));
    CREDO_FALSUM(umbrator_fontes_legere(NIHIL, "a", f));
    CREDO_FALSUM(umbrator_fontes_legere(c->piscina, "a", NIHIL));
}


/* ==================================================
 * VI. plagula C
 * ================================================== */

/* litteras C constantis 'titulus' ex corpore in textum reddit */
interior constans character*
_constantem_legere (
        CredoContextus* c,
                chorda  corpus,
    constans character* titulus)
{
    character* fons = (character*)piscina_allocare(c->piscina,
        (memoriae_index)corpus.mensura + I);
    character* exitus = (character*)piscina_allocare(c->piscina,
        (memoriae_index)corpus.mensura + I);
    character* p;
    character* e            = exitus;
          b32  in_litteris  = FALSUM;

    memcpy(fons, corpus.datum, (size_t)corpus.mensura);
    fons[corpus.mensura]  = '\0';
    p                     = strstr(fons, titulus);
    CREDO_NECESSE_NON_NIHIL(p);
    p = strchr(p, '=');
    CREDO_NECESSE_NON_NIHIL(p);
    per (p++; *p != '\0'; p++)
    {
        si (!in_litteris)
        {
            si (*p == ';')
            {
                frange;
            }
            in_litteris = *p == '"';
            perge;
        }
        si (*p == '"')
        {
            in_litteris = FALSUM;
        }
        alioquin si (*p == '\\' && p[I] == 'n')
        {
            *e++ = '\n';
            p++;
        }
        alioquin si (*p == '\\')
        {
            *e++ = p[I];
            p++;
        }
        alioquin
        {
            *e++ = *p;
        }
    }
    *e = '\0';
    redde exitus;
}

interior i32
_vices (
                chorda  textus,
    constans character* verbum)
{
    i32 v = (i32)strlen(verbum);
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k + v <= (i32)textus.mensura; k++)
    {
        si (memcmp(textus.datum + k, verbum, (size_t)v) == ZEPHYRUM)
        {
            n++;
        }
    }
    redde n;
}

interior vacuum
_plagulam_probare (
    CredoContextus* c)
{
    UmbratorOpus opera[III];
          chorda caput;
          chorda corpus;
          chorda nulla;
             i32 k;
             i32 longissima  = ZEPHYRUM;
             i32 in_linea    = ZEPHYRUM;

    hic_manens constans character* constans TITULI[] = {
        "lucidus", "planus", "tonus"
    };

    per (k = ZEPHYRUM; k < III; k++)
    {
        UmbratorFontes* fontes = (UmbratorFontes*)piscina_allocare(
            c->piscina, magnitudo(UmbratorFontes));

        opera[k].titulus   = TITULI[k];
        opera[k].iudicium  = _verum_iudicare(c, TITULI[k], fontes);
        opera[k].hlsl     = umbrator_hlsl_scribere(c->piscina,
            opera[k].iudicium);
        opera[k].metal    = umbrator_metal_scribere(c->piscina,
            opera[k].iudicium);
        opera[k].vertex   = "vertices";
        opera[k].pixelum  = "pixela";
    }
    caput = umbrator_c_caput_scribere(c->piscina, opera, III,
        "umbratores_generati.h");
    corpus = umbrator_c_corpus_scribere(c->piscina, opera, III,
        "umbratores_generati.c", "umbratores_generati.h");
    CREDO_NECESSE(caput.mensura > ZEPHYRUM);
    CREDO_NECESSE(corpus.mensura > ZEPHYRUM);

    CREDO_GRADUS("caput: linea prima, custos, structurae");
    CREDO_VERUM(memcmp(caput.datum, "/* umbratores_generati.h - "
        "GENERATUM, NE MANU EDITES\n", LII) == ZEPHYRUM);
    CREDO_AEQUALIS_I32(_vices(caput,
        "#ifndef UMBRATORES_GENERATI_H\n"
        "#define UMBRATORES_GENERATI_H\n"), I);
    CREDO_AEQUALIS_I32(_vices(caput, "\n#endif\n"), I);
    /* truncus plagulae communis SEMEL, quamquam duo eam includunt */
    CREDO_AEQUALIS_I32(_vices(caput,
        "} UmbratorCommunisQuadrum;"), I);
    CREDO_AEQUALIS_I32(_vices(caput,
        "} UmbratorCommunisPropria;"), I);
    CREDO_AEQUALIS_I32(_vices(caput,
        "UmbratorCommunisQuadrum (supra)"), I);
    CREDO_AEQUALIS_I32(_vices(caput, "} UmbratorTonusTonus;"),
        I);
    CREDO_AEQUALIS_I32(_vices(caput,
        "nomen structura {\n"
        "    f32 proiectio[XVI];\n"
        "    f32 lux[IV];\n"
        "    f32 sol[IV];\n"
        "    f32 caelum[IV];\n"
        "    f32 humus[IV];\n"
        "    f32 sursum[IV];\n"
        "    f32 umbrae_matrix[XVI];\n"
        "    f32 umbrae_modus[IV];\n"
        "} UmbratorCommunisQuadrum;\n"), I);

    CREDO_GRADUS("caput: nomina, larvae");
    CREDO_AEQUALIS_I32(_vices(caput,
        "#define UMBRATOR_LUCIDUS_VERTEX \"vertices\"\n"
        "#define UMBRATOR_LUCIDUS_PIXELUM \"pixela\"\n"), I);
    CREDO_AEQUALIS_I32(_vices(caput,
        "#define UMBRATOR_LUCIDUS_TRUNCI 9\n"
        "#define UMBRATOR_LUCIDUS_TEXTURAE 3\n"
        "#define UMBRATOR_LUCIDUS_CAPTORES 1\n"), I);
    CREDO_AEQUALIS_I32(_vices(caput,
        "#define UMBRATOR_PLANUS_TRUNCI 9\n"
        "#define UMBRATOR_PLANUS_TEXTURAE 1\n"
        "#define UMBRATOR_PLANUS_CAPTORES 1\n"), I);
    CREDO_AEQUALIS_I32(_vices(caput,
        "#define UMBRATOR_TONUS_TRUNCI 8\n"), I);
    CREDO_AEQUALIS_I32(_vices(caput,
        "externus constans character* constans UMBRATOR_TONUS_HLSL;\n"
        "externus constans character* constans "
        "UMBRATOR_TONUS_METAL;\n"),
        I);

    CREDO_GRADUS("corpus: textus HLSL ad octetum redit");
    CREDO_AEQUALIS_I32(_vices(corpus,
        "#include \"umbratores_generati.h\"\n"), I);
    per (k = ZEPHYRUM; k < III; k++)
    {
                 character  titulus[LXIV];
        constans character* redditus;

        sprintf(titulus, "UMBRATOR_%s_HLSL =",
            k == ZEPHYRUM ? "LUCIDUS" : k == I ? "PLANUS" : "TONUS");
        redditus = _constantem_legere(c, corpus, titulus);
        CREDO_AEQUALIS_I32((i32)strlen(redditus),
            (i32)opera[k].hlsl.mensura);
        CREDO_VERUM(strlen(redditus) == (size_t)opera[k].hlsl.mensura
            && memcmp(redditus, opera[k].hlsl.datum,
                (size_t)opera[k].hlsl.mensura) == ZEPHYRUM);

        /* item textus Metal */
        sprintf(titulus, "UMBRATOR_%s_METAL =",
            k == ZEPHYRUM ? "LUCIDUS" : k == I ? "PLANUS" : "TONUS");
        redditus = _constantem_legere(c, corpus, titulus);
        CREDO_AEQUALIS_I32((i32)strlen(redditus),
            (i32)opera[k].metal.mensura);
        CREDO_VERUM(strlen(redditus) == (size_t)opera[k].metal.mensura
            && memcmp(redditus, opera[k].metal.datum,
                (size_t)opera[k].metal.mensura) == ZEPHYRUM);
    }
    /* lineae plagulae generatae LXXII non excedunt */
    per (k = ZEPHYRUM; k < (i32)corpus.mensura; k++)
    {
        si (corpus.datum[k] == '\n')
        {
            si (in_linea > longissima)
            {
                longissima = in_linea;
            }
            in_linea = ZEPHYRUM;
        }
        alioquin
        {
            in_linea++;
        }
    }
    CREDO_MINOR_I32(longissima, LXXIII);
    CREDO_MAIOR_I32(longissima, XL);

    CREDO_GRADUS("opus pravum recusatur");
    nulla = umbrator_c_caput_scribere(c->piscina, opera, ZEPHYRUM,
        "a.h");
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    nulla = umbrator_c_caput_scribere(c->piscina, NIHIL, I, "a.h");
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    nulla = umbrator_c_caput_scribere(c->piscina, opera, III, NIHIL);
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    opera[I].titulus = "lucidus";              /* bis */
    nulla = umbrator_c_caput_scribere(c->piscina, opera, III, "a.h");
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    nulla = umbrator_c_corpus_scribere(c->piscina, opera, III, "a.c",
        "a.h");
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    opera[I].titulus = "Planus";               /* littera maior */
    nulla = umbrator_c_caput_scribere(c->piscina, opera, III, "a.h");
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    opera[I].titulus = "planus";
    opera[I].pixelum = "vertices";             /* gradus alius */
    nulla = umbrator_c_caput_scribere(c->piscina, opera, III, "a.h");
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    opera[I].pixelum = "abest";
    nulla = umbrator_c_caput_scribere(c->piscina, opera, III, "a.h");
    CREDO_AEQUALIS_I32((i32)nulla.mensura, ZEPHYRUM);
    opera[I].pixelum = "pixela";
    nulla = umbrator_c_caput_scribere(c->piscina, opera, III, "a.h");
    CREDO_MAIOR_I32((i32)nulla.mensura, ZEPHYRUM);

    CREDO_GRADUS("introitus");
    CREDO_NIHIL(umbrator_c_introitus(opera[0].iudicium, "materia",
        (i32)UMBRATOR_GRADUS_PIXELUM));
    CREDO_NIHIL(umbrator_c_introitus(NIHIL, "pixela",
        (i32)UMBRATOR_GRADUS_PIXELUM));
    CREDO_NIHIL(umbrator_c_introitus(opera[0].iudicium, NIHIL,
        (i32)UMBRATOR_GRADUS_PIXELUM));
}


/* ==================================================
 * VII. nomina reservata
 * ================================================== */

interior vacuum
_reservata_probare (
    CredoContextus* c)
{
    hic_manens constans character* constans RESERVATA[] = {
        "float", "float4", "int2", "return", "lerp", "mul", "discard",
        "sample", "line", "in", "out", "class", "template", "main",
        "mix", "Texture2D", "SamplerState", "SV_Target", "umbrator_k",
        "_a", "a__b", "half", "uint", "texture2d", "sampler", "",
        "int2x2", "half3", "double", "bool4", "uint3", "ushort",
            "uchar",
        "ulong", "min16float", "min16int4"
    };
    hic_manens constans character* constans LIBERA[] = {
        "a", "locus", "sol", "lux", "index", "tabula_umbrarum", "a_b",
        "interna", "flos", "Vertex", "inter", "outis", "mulus", "intus",
        "floatus", "boolus", "halfa"
    };
    i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(RESERVATA); k++)
    {
        si (!umbrator_nomen_reservatum(chorda_ex_literis(RESERVATA[k],
                c->piscina)))
        {
            imprimere("    non reservatum: '%s'\n", RESERVATA[k]);
        }
        CREDO_VERUM(umbrator_nomen_reservatum(chorda_ex_literis(
            RESERVATA[k], c->piscina)));
    }
    per (k = ZEPHYRUM; k < NUMERUS(LIBERA); k++)
    {
        si (umbrator_nomen_reservatum(chorda_ex_literis(LIBERA[k],
                c->piscina)))
        {
            imprimere("    reservatum: '%s'\n", LIBERA[k]);
        }
        CREDO_FALSUM(umbrator_nomen_reservatum(chorda_ex_literis(
            LIBERA[k], c->piscina)));
    }
}


/* ==================================================
 * Sectiones
 * ================================================== */

hic_manens constans CredoSectio SECTIONES[] = {
    { "exemplar", _exemplar_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "omnia", _omnia_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "veri", _veros_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "error", _errorem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fontes", _fontes_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagula", _plagulam_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reservata", _reservata_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_hlsl", SECTIONES);
}
