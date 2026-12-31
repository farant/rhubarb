/* probatio_umbrator_metal_machina.c - textus Metal emissus per
 * compilatorem SYSTEMATIS
 *
 * LEX: in Mac OMNIS textus Metal quem emissor ex umbratoribus veris
 * (lib/umbratores) et ex exemplaribus emissionis scribit compilatur
 * sine monitis, et quodque par vertex + pixelum in apparatum picturae
 * ligatur. Compilator ipse probatur: textus pravus recusatur et locum
 * FONTIS NOSTRI nominat; par non congruens non ligatur.
 *
 * Extra Mac compilator non est: ibi emissio sola probatur et
 * umbrator_metal_machina_adest FALSUM reddere debet. NIHIL pingitur
 * usquam (substratum Metal nondum est).
 */

#include "latina.h"
#include "credo.h"
#include "umbrator_iudex.h"
#include "umbrator_metal.h"
#include "umbrator_metal_machina.h"
#include "umbrator_fontes.h"
#include "piscina.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

#define NUMERUS(tabula) \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[0])))

#define NUNTIUS_MENSURA MMXLVIII

nomen structura {
    constans character* via;
    constans character* vertex;      /* NIHIL = compilatio sola */
    constans character* pixelum;
} Casus;

/* OMNES plagulae lib/umbratores (plagula nova hic addenda est; porta
 * eas tegit), umbratores probationum machinae et exemplaria
 * emissionis */
hic_manens constans Casus CASUS[] = {
    { "lib/umbratores/planus.umbrator", "vertices", "pixela" },
    { "lib/umbratores/umbrosus.umbrator", "vertices", "pixela" },
    { "lib/umbratores/lucidus.umbrator", "vertices", "pixela" },
    { "lib/umbratores/antrum.umbrator", "vertices", "pixela" },
    { "lib/umbratores/apertus.umbrator", "vertices", "pixela" },
    { "lib/umbratores/caelum.umbrator", "vertices", "pixela" },
    { "lib/umbratores/nebula.umbrator", "vertices", "pixela" },
    { "lib/umbratores/tonus.umbrator", "vertices", "pixela" },
    { "lib/umbratores/monstrator.umbrator", "vertices", "pixela" },
    { "lib/umbratores/specimen.umbrator", "vertices", "pixela" },
    { "lib/umbratores/cascadae_facies.umbrator", "vertices", "pixela" },
    { "lib/umbratores/cascadae_radii.umbrator", "vertices", "pixela" },
    { "lib/umbratores/cascadae_summa.umbrator", "vertices", "pixela" },
    { "lib/umbratores/reticulum.umbrator", "vertices", "pixela" },
    { "lib/umbratores/purgator.umbrator", "vertices", "pixela" },
    { "lib/umbratores/imago_schirmi.umbrator", "vertices", "pixela" },
    { "lib/umbratores/lamina.umbrator", "vertices", "pixela" },
    { "lib/umbratores/communis.umbrator", NIHIL, NIHIL },
    { "lib/umbratores/triangulum.umbrator", NIHIL, NIHIL },
    { "probationes/fixa/pictrix/basis.umbrator", "vertices", "pixela" },
    { "probationes/fixa/pictrix/excisor.umbrator", "vertices",
        "pixela" },
    { "probationes/fixa/pictrix/instantiae.umbrator", "vertices",
        "pixela" },
    { "probationes/fixa/pictrix/ordinis.umbrator", "vertices",
        "pixela" },
    { "umbrator/probationes/fixa/emissio/parvus.umbrator", "vertices",
        "pixela" },
    { "umbrator/probationes/fixa/emissio/omnia.umbrator", "vertices",
        "pixela" },
    { "umbrator/probationes/fixa/emissio/omnia.umbrator", "vertices",
        "excisor" }
};

/* plagula ex disco -> textus Metal cum octeto nullo terminante */
interior constans character*
_emittere (
        CredoContextus* c,
    constans character* via)
{
      UmbratorFontes* fontes = (UmbratorFontes*)piscina_allocare(
          c->piscina, magnitudo(UmbratorFontes));
    UmbratorIudicium* x;
              chorda  t;
           character* p;

    CREDO_NECESSE(umbrator_fontes_legere(c->piscina, via, fontes));
    x = umbrator_iudicare(c->piscina, fontes->fontes, fontes->numerus,
        fontes->radix);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_NECESSE(x->sanum);
    t = umbrator_metal_scribere(c->piscina, x);
    CREDO_NECESSE(t.mensura > ZEPHYRUM);
    p = (character*)piscina_allocare(c->piscina,
        (memoriae_index)t.mensura + I);
    memcpy(p, t.datum, (size_t)t.mensura);
    p[t.mensura] = '\0';
    redde p;
}

interior vacuum
_veros_probare (
    CredoContextus* c)
{
    character nuntius[NUNTIUS_MENSURA];
          i32 probati = ZEPHYRUM;
          i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(CASUS); k++)
    {
        constans character* t = _emittere(c, CASUS[k].via);

        CREDO_NON_NIHIL(strstr(t, "#include <metal_stdlib>"));
        si (umbrator_metal_machina_adest())
        {
            b32 bene = umbrator_metal_machina_probare(t,
                CASUS[k].vertex, CASUS[k].pixelum, nuntius,
                NUNTIUS_MENSURA);

            si (!bene)
            {
                imprimere("    %s (%s, %s):\n%s\n", CASUS[k].via,
                    CASUS[k].vertex != NIHIL ? CASUS[k].vertex : "-",
                    CASUS[k].pixelum != NIHIL ? CASUS[k].pixelum : "-",
                    nuntius);
            }
            CREDO_VERUM(bene);
            probati++;
        }
    }
    imprimere("  textus Metal %u, per compilatorem systematis %u\n",
        NUMERUS(CASUS), probati);
#ifdef __APPLE__
    /* in Mac compilator ADESSE debet: porta tacite vacua non sit */
    CREDO_AEQUALIS_I32(probati, NUMERUS(CASUS));
#else
    CREDO_AEQUALIS_I32(probati, ZEPHYRUM);
#endif
}

/* textus Metal manu scripti: compilator ipse probatur */
hic_manens constans character* constans TEXTUS_SANUS =
    "#include <metal_stdlib>\n"
    "using namespace metal;\n"
    "struct Vertex { float4 locus [[position]]; float2 uv; };\n"
    "struct Alius { float4 locus [[position]]; float3 color; };\n"
    "vertex Vertex vertices(uint k [[vertex_id]])\n"
    "{\n"
    "    Vertex v;\n"
    "    v.uv = float2(float(k), 0.0);\n"
    "    v.locus = float4(v.uv, 0.0, 1.0);\n"
    "    return v;\n"
    "}\n"
    "fragment float4 pixela(Vertex v [[stage_in]])\n"
    "{\n"
    "    return float4(v.uv, 0.0, 1.0);\n"
    "}\n"
    "fragment float4 discors(Alius v [[stage_in]])\n"
    "{\n"
    "    return float4(v.color, 1.0);\n"
    "}\n";

hic_manens constans character* constans TEXTUS_PRAVUS =
    "#include <metal_stdlib>\n"
    "using namespace metal;\n"
    "#line 14 \"casus.umbrator\"\n"
    "fragment float4 pixela()\n"
    "{\n"
    "    return float4(ignotum, 1.0);\n"
    "}\n";

interior vacuum
_compilatorem_probare (
    CredoContextus* c)
{
    character nuntius[NUNTIUS_MENSURA];

    (vacuum)c;
    si (!umbrator_metal_machina_adest())
    {
        /* suggestus: nihil probari potest, et hoc dicit */
        nuntius[0] = '\0';
        CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_SANUS,
            "vertices", "pixela", nuntius, NUNTIUS_MENSURA));
        CREDO_VERUM(nuntius[0] != '\0');
        CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_SANUS,
            NIHIL, NIHIL, NIHIL, ZEPHYRUM));
        redde;
    }

    CREDO_GRADUS("textus sanus: compilatur et ligatur");
    CREDO_VERUM(umbrator_metal_machina_probare(TEXTUS_SANUS, NIHIL,
        NIHIL, nuntius, NUNTIUS_MENSURA));
    CREDO_VERUM(umbrator_metal_machina_probare(TEXTUS_SANUS,
        "vertices", "pixela", nuntius, NUNTIUS_MENSURA));
    CREDO_VERUM(nuntius[0] == '\0');

    CREDO_GRADUS("error compilatoris locum fontis nostri nominat");
    CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_PRAVUS, NIHIL,
        NIHIL, nuntius, NUNTIUS_MENSURA));
    si (strstr(nuntius, "casus.umbrator:16") == NIHIL)
    {
        imprimere("    nuntius: %s\n", nuntius);
    }
    CREDO_NON_NIHIL(strstr(nuntius, "casus.umbrator:16"));
    CREDO_NON_NIHIL(strstr(nuntius, "ignotum"));

    CREDO_GRADUS("introitus absens, gradus falsus, par discors");
    CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_SANUS,
        "vertices", "abest", nuntius, NUNTIUS_MENSURA));
    CREDO_NON_NIHIL(strstr(nuntius, "abest"));
    CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_SANUS,
        "pixela", "pixela", nuntius, NUNTIUS_MENSURA));
    CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_SANUS,
        "vertices", "discors", nuntius, NUNTIUS_MENSURA));
    CREDO_VERUM(nuntius[0] != '\0');

    CREDO_GRADUS("argumenta prava");
    CREDO_FALSUM(umbrator_metal_machina_probare(NIHIL, NIHIL, NIHIL,
        nuntius, NUNTIUS_MENSURA));
    CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_SANUS,
        "vertices", NIHIL, nuntius, NUNTIUS_MENSURA));
    /* nuntius NIHIL licet */
    CREDO_FALSUM(umbrator_metal_machina_probare(TEXTUS_PRAVUS, NIHIL,
        NIHIL, NIHIL, ZEPHYRUM));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "veri", _veros_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "compilator", _compilatorem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_metal_machina", SECTIONES);
}
