/* lamina_umbratores.c - GENERATUM, NE MANU EDITES
 *
 * Ab bin/umbrator ex fontibus linguae umbratorum:
 * lamina.
 */

#include "lamina_umbratores.h"

constans character* constans UMBRATOR_LAMINA_HLSL =
    "/* GENERATUM ab umbratore ex lamina.umbrator - noli manu mut"
    "are */\n"
    "Texture2D imago : register(t0);\n"
    "SamplerState proximus : register(s0);\n"
    "struct Vertex {\n"
    "    float4 locus : SV_Position;\n"
    "    float2 uv : TEXCOORD0;\n"
    "};\n"
    "#line 12 \"triangulum.umbrator\"\n"
    "Vertex vertices(uint umbrator_index : SV_VertexID)\n"
    "{ int index = (int)umbrator_index;\n"
    "    Vertex v;\n"
    "\n"
    "    v.uv = float2((index << 1) & 2, index & 2);\n"
    "    v.locus = float4(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0,"
    " 0.0, 1.0);\n"
    "    return v;\n"
    "}\n"
    "#line 6 \"lamina.umbrator\"\n"
    "float4 pixela(Vertex v) : SV_Target\n"
    "{\n"
    "    return imago.SampleLevel(proximus, v.uv, 0.0);\n"
    "}\n"
    ;

constans character* constans UMBRATOR_LAMINA_METAL =
    "/* GENERATUM ab umbratore ex lamina.umbrator - noli manu mut"
    "are */\n"
    "#include <metal_stdlib>\n"
    "using namespace metal;\n"
    "struct Vertex {\n"
    "    float4 locus [[position]];\n"
    "    float2 uv;\n"
    "};\n"
    "#line 12 \"triangulum.umbrator\"\n"
    "vertex Vertex vertices(uint umbrator_index [[vertex_id]])\n"
    "{ int index = (int)umbrator_index;\n"
    "    Vertex v;\n"
    "\n"
    "    v.uv = float2((index << 1) & 2, index & 2);\n"
    "    v.locus = float4(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0,"
    " 0.0, 1.0);\n"
    "    return v;\n"
    "}\n"
    "#line 6 \"lamina.umbrator\"\n"
    "fragment float4 pixela(Vertex v [[stage_in]], texture2d<floa"
    "t> imago [[texture(0)]], sampler proximus [[sampler(0)]])\n"
    "{\n"
    "    return imago.sample(proximus, v.uv, level(0.0));\n"
    "}\n"
    ;
