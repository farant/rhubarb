/* probatio_umbrator_metal.c - emissor Metal
 *
 * LEX: (I) textus Metal exemplaris parvi ad octetum asseritur; (II)
 * formae quae propriae Metal sunt in exemplari quod omnem structuram
 * linguae tangit; (III) res (trunci, texturae, captores) per
 * vocationes deorsum traduntur, ordine fixo; (IV) lineae: quaeque
 * sententia in linea fontis sui stat.
 *
 * NON HIC: compilatio. Compilator Metal systematis in Mac solo est
 * et haec suita eum non vocat; textus exemplarium et umbratorum
 * verorum in Mac manu compilati sunt (vide
 * umbrator/fontes/umbrator_metal.worklog.md).
 */

#include "latina.h"
#include "credo.h"
#include "umbrator_iudex.h"
#include "umbrator_metal.h"
#include "umbrator_fontes.h"
#include "piscina.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

#define NUMERUS(tabula) \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[0])))

#define VERI_DIRECTORIUM    "umbrator/probationes/fixa/umbratores/"
#define EMISSIO_DIRECTORIUM "umbrator/probationes/fixa/emissio/"


/* ==================================================
 * Adiutores
 * ================================================== */

interior constans character*
_terminare (
    CredoContextus* c,
            chorda  t)
{
    character* p;

    CREDO_NECESSE(t.mensura > ZEPHYRUM);
    p = (character*)piscina_allocare(c->piscina,
        (memoriae_index)t.mensura + I);
    memcpy(p, t.datum, (size_t)t.mensura);
    p[t.mensura] = '\0';
    redde p;
}

/* fons scriptus -> textus Metal cum octeto nullo terminante */
interior constans character*
_ex_textu (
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
    redde _terminare(c, umbrator_metal_scribere(c->piscina, x));
}

/* plagula ex disco -> textus Metal; fontes lectos in *fontes */
interior constans character*
_ex_plagula (
        CredoContextus* c,
    constans character* via,
        UmbratorFontes* fontes)
{
    UmbratorIudicium* x;

    CREDO_NECESSE(umbrator_fontes_legere(c->piscina, via, fontes));
    x = umbrator_iudicare(c->piscina, fontes->fontes, fontes->numerus,
        fontes->radix);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_NECESSE(x->sanum);
    redde _terminare(c, umbrator_metal_scribere(c->piscina, x));
}


/* ==================================================
 * I. exemplar parvum ad octetum
 * ================================================== */

hic_manens constans character* constans METAL_PARVUS =
    "/* GENERATUM ab umbratore ex parvus.umbrator - noli manu mutare "
    "*/\n"
    "#include <metal_stdlib>\n"
    "using namespace metal;\n"
    "struct Propria {\n"
    "    float4 color;\n"
    "    float4x4 forma;\n"
    "};\n"
    "struct Vertex {\n"
    "    float2 uv;\n"
    "    float4 locus [[position]];\n"
    "    float3 nor;\n"
    "};\n"
    "struct umbrator_ingressus_vertices {\n"
    "    float3 p [[attribute(0)]];\n"
    "    float2 uv [[attribute(1)]];\n"
    "};\n"
    "#line 14 \"parvus.umbrator\"\n"
    "vertex Vertex vertices(umbrator_ingressus_vertices umbrator_in "
    "[[stage_in]], constant Propria& propria [[buffer(3)]])\n"
    "{ float3 p = umbrator_in.p; float2 uv = umbrator_in.uv;\n"
    "    Vertex v;\n"
    "\n"
    "    v.locus = propria.forma * float4(p, 1.0);\n"
    "    v.uv = uv * 2.0;\n"
    "    v.nor = -p;\n"
    "    return v;\n"
    "}\n"
    "#line 23 \"parvus.umbrator\"\n"
    "fragment float4 pixela(Vertex v [[stage_in]], constant Propria& "
    "propria [[buffer(3)]], texture2d<float> imago [[texture(0)]], "
    "sampler proximus [[sampler(1)]])\n"
    "{\n"
    "    float4 c = imago.sample(proximus, v.uv);\n"
    "    if (c.a < 0.5) { { discard_fragment(); return float4(0); } }\n"
    "    else if (c.a > 2.0)\n"
    "    {\n"
    "        c.a = 1.0;\n"
    "    }\n"
    "    return mix(c, propria.color, 0.5);\n"
    "\n"
    "\n"
    "}\n";

interior vacuum
_exemplar_probare (
    CredoContextus* c)
{
        UmbratorFontes* fontes = (UmbratorFontes*)piscina_allocare(
            c->piscina, magnitudo(UmbratorFontes));
    constans character* t = _ex_plagula(c,
        EMISSIO_DIRECTORIUM "parvus.umbrator", fontes);

    si (strcmp(t, METAL_PARVUS) != ZEPHYRUM)
    {
        imprimere("---- emissum ----\n%s---- exspectatum ----\n%s", t,
            METAL_PARVUS);
    }
    CREDO_VERUM(strcmp(t, METAL_PARVUS) == ZEPHYRUM);

    CREDO_GRADUS("recusatio");
    {
        chorda r = umbrator_metal_scribere(NIHIL, NIHIL);

        CREDO_AEQUALIS_I32(r.mensura, ZEPHYRUM);
        r = umbrator_metal_scribere(c->piscina, NIHIL);
        CREDO_AEQUALIS_I32(r.mensura, ZEPHYRUM);
    }
    {
        /* unitas non sana: nihil emittitur */
              UmbratorFons* tabula = (UmbratorFons*)piscina_allocare(
                  c->piscina, magnitudo(UmbratorFons));
          UmbratorIudicium* x;
                    chorda  r;

        tabula[0].via = "casus.umbrator";
        tabula[0].textus = "f32 g () { redde ignotum; }\n";
        tabula[0].mensura = (s32)strlen(tabula[0].textus);
        x = umbrator_iudicare(c->piscina, tabula, I, "casus.umbrator");
        CREDO_NECESSE_NON_NIHIL(x);
        CREDO_FALSUM(x->sanum);
        r = umbrator_metal_scribere(c->piscina, x);
        CREDO_AEQUALIS_I32(r.mensura, ZEPHYRUM);
    }
}


/* ==================================================
 * II. omnis structura linguae
 * ================================================== */

interior vacuum
_omnia_probare (
    CredoContextus* c)
{
        UmbratorFontes* fontes = (UmbratorFontes*)piscina_allocare(
            c->piscina, magnitudo(UmbratorFontes));
    constans character* t = _ex_plagula(c,
        EMISSIO_DIRECTORIUM "omnia.umbrator", fontes);

    CREDO_GRADUS("caput et structurae");
    CREDO_VERUM(strstr(t, "#include <metal_stdlib>\n"
        "using namespace metal;\n") != NIHIL);
    CREDO_NON_NIHIL(strstr(t, "struct Quadrum {\n"
        "    float4x4 pm;\n"
        "    float4 pv;\n"
        "};\n"));
    CREDO_NON_NIHIL(strstr(t, "    float4 locus [[position]];\n"
        "    float2 uv;\n"
        "    float3 nor;\n"
        "    float unus;\n"
        "    float4 col;\n"));

    CREDO_GRADUS("vertex: attributa in structura, index seorsum");
    CREDO_NON_NIHIL(strstr(t, "struct umbrator_ingressus_vertices {\n"
        "    float3 locus [[attribute(0)]];\n"
        "    float2 uv [[attribute(1)]];\n"
        "    float4 col [[attribute(2)]];\n"
        "};\n"));
    CREDO_NON_NIHIL(strstr(t, "vertex Vertex vertices("
        "umbrator_ingressus_vertices umbrator_in [[stage_in]], "
        "uint umbrator_k [[vertex_id]], "
        "constant Quadrum& quadrum [[buffer(0)]], "
        "constant Transitus& transitus [[buffer(1)]], "
        "constant Materia& materia [[buffer(2)]], "
        "constant Propria& propria [[buffer(3)]], "
        "texture2d<float> tex [[texture(0)]], "
        "texture2d<float> alt [[texture(3)]], "
        "sampler lin [[sampler(2)]])\n"));
    CREDO_NON_NIHIL(strstr(t, "{ float3 locus = umbrator_in.locus; "
        "float2 uv = umbrator_in.uv; float4 col = umbrator_in.col; "
        "int k = (int)umbrator_k;\n"));

    CREDO_GRADUS("pixelum et adiutrices");
    /* introitus solas res accipit quas adhibet */
    CREDO_NON_NIHIL(strstr(t, "fragment float4 pixela("
        "Vertex v [[stage_in]], "
        "constant Propria& propria [[buffer(3)]], "
        "texture2d<float> tex [[texture(0)]], "
        "texture2d<float> alt [[texture(3)]], "
        "sampler cap [[sampler(0)]], "
        "sampler lin [[sampler(2)]])\n"));
    CREDO_NON_NIHIL(strstr(t, "fragment void excisor("
        "Vertex v [[stage_in]], "
        "texture2d<float> tex [[texture(0)]], "
        "sampler cap [[sampler(0)]])\n"));
    CREDO_NON_NIHIL(strstr(t, "static float adiutor(float a, int n, "
        "bool b, float2 v)\n"));
    CREDO_NON_NIHIL(strstr(t,
        "static void nihil_agit() { return; }\n"));
    CREDO_NON_NIHIL(strstr(t, "nihil_agit();"));
    CREDO_NON_NIHIL(strstr(t, "adiutor(uv.x, k, k > 2, uv)"));

    CREDO_GRADUS("expressiones");
    CREDO_NON_NIHIL(strstr(t, "quadrum.pm * (propria.pb * "
        "float4(locus, 1.0))"));
    CREDO_NIHIL(strstr(t, "mul("));
    CREDO_NON_NIHIL(strstr(t, "tex.read(uint2(int2(uv)), 0).g"));
    CREDO_NON_NIHIL(strstr(t, "alt.sample(lin, uv, level(0.0)).r"));
    CREDO_NON_NIHIL(strstr(t, "alt.sample(lin, v.uv, gradient2d("
        "(v.col + c).xy, (v.col + c).zw))"));
    CREDO_NON_NIHIL(strstr(t, "tex.sample(cap, v.uv)"));
    CREDO_NON_NIHIL(strstr(t, "dfdx(v.unus) + dfdy(v.unus)"));
    CREDO_NON_NIHIL(strstr(t, "mix(c.rgb, q, saturate(s))"));
    CREDO_NON_NIHIL(strstr(t, "sin(s) + cos(s)"));
    CREDO_NON_NIHIL(strstr(t,
        "{ { discard_fragment(); return float4(0); } }"));
    CREDO_NON_NIHIL(strstr(t, "r = - -r;"));
    CREDO_NON_NIHIL(strstr(t, "r > 0.0 ? r : j > 0 ? 1.0 : 2.0;"));
    CREDO_NON_NIHIL(strstr(t, "for (i = -2; i <= 3; i++)"));
    CREDO_NON_NIHIL(strstr(t, "r -= 1.0; r *= 2.0; r /= 3.0;"));

    CREDO_GRADUS("nihil Latini, nihil HLSL");
    CREDO_NIHIL(strstr(t, "redde"));
    CREDO_NIHIL(strstr(t, "excide"));
    CREDO_NIHIL(strstr(t, "alioquin"));
    CREDO_NIHIL(strstr(t, "lege"));
    CREDO_NIHIL(strstr(t, "f32"));
    CREDO_NIHIL(strstr(t, "cbuffer"));
    CREDO_NIHIL(strstr(t, "register("));
    CREDO_NIHIL(strstr(t, "SV_"));
    CREDO_NIHIL(strstr(t, "TEXCOORD"));
    CREDO_NIHIL(strstr(t, "Texture2D"));
    CREDO_NIHIL(strstr(t, "discard;"));
}


/* ==================================================
 * III. res deorsum traduntur
 * ================================================== */

hic_manens constans character* constans FONS_RERUM =
    "truncus Luces : transitus { f4 lux; }\n"
    "truncus Colores : propria { f4 color; }\n"
    "textura2 secunda : 2;\n"
    "textura2 prima : 0;\n"
    "captor lenis : 1;\n"
    "captor durus : 0;\n"
    "structura Vertex {\n"
    "    f4 locus : positio;\n"
    "    f2 uv;\n"
    "}\n"
    "f32 nuda (f32 a)\n"
    "{\n"
    "    redde a * 2.0;\n"
    "}\n"
    "f4 ima (f2 u)\n"
    "{\n"
    "    redde lege(secunda, lenis, u);\n"
    "}\n"
    "f4 sine_parametris ()\n"
    "{\n"
    "    redde propria.color;\n"
    "}\n"
    "f4 media (f2 u)\n"
    "{\n"
    "    redde ima(u) * transitus.lux + sine_parametris();\n"
    "}\n"
    "vertex Vertex vertices (f3 p)\n"
    "{\n"
    "    Vertex v;\n"
    "    v.locus = f4(p, nuda(1.0));\n"
    "    v.uv = p.xy;\n"
    "    redde v;\n"
    "}\n"
    "pixelum f4 pixela (Vertex v)\n"
    "{\n"
    "    redde media(v.uv) + lege(prima, durus, v.uv);\n"
    "}\n";

interior vacuum
_res_probare (
    CredoContextus* c)
{
    constans character* t = _ex_textu(c, FONS_RERUM);

    CREDO_GRADUS("functio sine rebus: nihil additur");
    CREDO_NON_NIHIL(strstr(t, "static float nuda(float a)\n"));
    CREDO_NON_NIHIL(strstr(t, "float4(p, nuda(1.0))"));

    CREDO_GRADUS("functio res suas accipit");
    CREDO_NON_NIHIL(strstr(t, "static float4 ima(float2 u, "
        "texture2d<float> secunda, sampler lenis)\n"));
    CREDO_NON_NIHIL(strstr(t, "static float4 sine_parametris("
        "constant Colores& propria)\n"));

    CREDO_GRADUS("res vocatarum quoque: trunci per sedem, deinde "
        "texturae, deinde captores");
    CREDO_NON_NIHIL(strstr(t, "static float4 media(float2 u, "
        "constant Luces& transitus, constant Colores& propria, "
        "texture2d<float> secunda, sampler lenis)\n"));
    CREDO_NON_NIHIL(strstr(t, "return ima(u, secunda, lenis) * "
        "transitus.lux + sine_parametris(propria);"));

    CREDO_GRADUS("introitus: sedes machinae, ordo per indicem non "
        "per declarationem");
    CREDO_NON_NIHIL(strstr(t, "fragment float4 pixela("
        "Vertex v [[stage_in]], "
        "constant Luces& transitus [[buffer(1)]], "
        "constant Colores& propria [[buffer(3)]], "
        "texture2d<float> prima [[texture(0)]], "
        "texture2d<float> secunda [[texture(2)]], "
        "sampler durus [[sampler(0)]], "
        "sampler lenis [[sampler(1)]])\n"));
    CREDO_NON_NIHIL(strstr(t, "return media(v.uv, transitus, propria, "
        "secunda, lenis) + prima.sample(durus, v.uv);"));
    /* vertex res nullas adhibet */
    CREDO_NON_NIHIL(strstr(t, "vertex Vertex vertices("
        "umbrator_ingressus_vertices umbrator_in [[stage_in]])\n"));
    CREDO_NON_NIHIL(strstr(t, "{ float3 p = umbrator_in.p;\n"));
}


/* ==================================================
 * IV. umbratores veri: lineae
 * ================================================== */

hic_manens constans character* constans VERI[] = {
    "planus", "umbrosus", "lucidus", "caelum", "nebula", "tonus"
};

nomen structura {
    constans character* metal;     /* verbum in effusione */
    constans character* fons;      /* verbum in linea fontis */
} Par;

hic_manens constans Par PARIA[] = {
    { "return", "redde" },
    { "discard_fragment();", "excide" },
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
         constans character* metal)
{
       constans character* p         = metal;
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
                /* 'return' in linea excisionis ('excide' functionem
                 * quoque finit) verbum 'redde' fontis non habet */
                si (   k == ZEPHYRUM
                    && _continet(p, m, "discard_fragment"))
                {
                    perge;
                }
                si (_continet(p, m, PARIA[k].metal))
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
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(VERI); k++)
    {
               character  via[CXXVIII];
          UmbratorFontes* fontes = (UmbratorFontes*)piscina_allocare(
              c->piscina, magnitudo(UmbratorFontes));
      constans character* t;

        sprintf(via, VERI_DIRECTORIUM "%s.umbrator", VERI[k]);
        t = _ex_plagula(c, via, fontes);
        CREDO_NON_NIHIL(strstr(t, "vertex Vertex vertices("));
        CREDO_NON_NIHIL(strstr(t, "fragment "));
        CREDO_NIHIL(strstr(t, "redde"));
        summa += _lineas_probare(c, fontes, t);

        si (strcmp(VERI[k], "lucidus") == ZEPHYRUM)
        {
            /* materia() texturam, captorem et truncum adhibet: spec
             * par. IV punctum I */
            CREDO_NON_NIHIL(strstr(t, "static float4 materia(Vertex v, "
                "constant Propria& propria, texture2d<float> imago, "
                "sampler proximus)\n"));
            CREDO_NON_NIHIL(strstr(t, "materia(v, propria, imago, "
                "proximus)"));
            CREDO_NON_NIHIL(strstr(t,
                "texture2d<float> tabula_umbrarum [[texture(1)]]"));
        }
    }
    /* sex umbratores: multae sententiae loco probatae */
    CREDO_MAIOR_I32(summa, XL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exemplar", _exemplar_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "omnia", _omnia_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "res", _res_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "veri", _veros_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_metal", SECTIONES);
}
