/* statua_pictrix.c - vide include/statua_pictrix.h
 *
 * TRES TABULAE: inscriptiones (statua -> geometria et texturae eius),
 * geometriae (par copiarum, numerus tenentium) et texturae (numerus
 * tenentium). Geometria et textura per friationem contenti
 * agnoscuntur: duae friationes XXXII bitorum et mensurae. Tabulae
 * parvae sunt et ordine perlustrantur.
 *
 * PICTIONES: partes visae colliguntur, per clavem (facies, statua,
 * pars) ordinantur, et partes eiusdem clavis UNA pictio fiunt cum
 * instantiis - matrix rete -> oculus per instantiam in copia
 * mutabili una, semel per quadrum missa.
 *
 * NORMALIS faciei in umbratore pixelorum ex derivatis loci oculi fit:
 * semper ad oculum spectat, ut pictor programmatus tergum materiae
 * bilateralis vertit. Ergo copia verticum normales non fert.
 *
 * DUAE VIAE: plana (statua_pictrix_pingere), eadem pictura ac pictor
 * programmatus, in visum currentem; et lucis
 * (statua_pictrix_scaenam_pingere) per ordinem transituum: caelum,
 * scaena in metam lucis linearis, tonus in fenestram.
 *
 * UMBRATORES HLSL hic manu scripti (gradus VI consilii linguam unam
 * afferet). */
#include "statua_pictrix.h"
#include "stereometria.h"
#include "friatio.h"
#include "chorda.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

#define VERTEX_OCTETI     XX      /* locus III, s t II: f32 */
#define INSTANTIA_OCTETI  LXIV    /* matrix rete -> oculus */
#define SINE_INDICE       (-1)
#define HOROLOGIUM_ORDINIS  I     /* loci I .. XIII pictricis */

#define FACIES_ANTERIOR   ZEPHYRUM
#define FACIES_POSTERIOR  I
#define FACIES_AMBAE      II
#define FACIES_NUMERUS    III

nomen structura {
    i32 friatio_a;
    i32 friatio_b;
    i32 mensura_a;
    i32 mensura_b;
} Clavis;

nomen structura {
          Clavis clavis;
    PictrixCopia vertices;
    PictrixCopia indices;
             i32 tenentes;      /* 0: locus liber */
} Geometria;

nomen structura {
            Clavis clavis;
    PictrixTextura textura;
               i32 tenentes;
} TexturaParata;

nomen structura {
    constans Statua* statua;        /* NIHIL: locus liber */
                s32  geometria;     /* SINE_INDICE: nihil pingit */
                s32* texturae;      /* statua->texturarum indices */
                i32  texturarum;
} Inscriptio;

/* b0: truncus quadri. Via plana initium tantum legit. */
nomen structura {
    f32 proiectio[XVI]; /* oculus -> spatium machinae */
    f32 lux[IV];        /* ad lucem in spatio oculi; [III] lux fundi */
    f32 sol[IV];        /* lux solis linearis */
    f32 caelum[IV];     /* lux caeli desuper */
    f32 humus[IV];      /* lux ab humo, desubter */
    f32 sursum[IV];     /* sursum mundi in spatio oculi; [III]
                         * emissio */
} TruncusQuadri;

/* b3: propria pictionis (materia) */
nomen structura {
    f32 color[IV];
    f32 varia[IV];      /* limen alpha, sine luce */
    f32 involutio[IV];  /* repetit s t, speculat s t */
} Propria;

/* b3 transitus caeli */
nomen structura {
    f32 dexter[IV];     /* axes oculi in mundo; [III] tangens dimidii
                         * campi per axem */
    f32 sursum[IV];
    f32 ante[IV];
    f32 sol[IV];        /* ad solem in mundo; [III] vacat */
    f32 lux_solis[IV];
    f32 zenith[IV];
    f32 horizon[IV];
} PropriaCaeli;

/* b3 transitus toni */
nomen structura {
    f32 expositio[IV];
} PropriaToni;

/* pars visa ante ordinationem */
nomen structura {
    i32 clavis;         /* facies, inscriptio, pars */
    i32 ordo;           /* ordo collectionis: matrix, sors parium */
} Visa;

structura StatuaPictrix {
             Pictrix* pictrix;
             Piscina* piscina;
    PictrixApparatus  plani[FACIES_NUMERUS];
    PictrixApparatus  lucidi[FACIES_NUMERUS];
    PictrixApparatus  caelum;
    PictrixApparatus  tonus;
         PictrixOrdo* ordo;
        PictrixCopia  truncus;
        PictrixCopia  instantiae;
           Geometria  geometriae[STATUA_PICTRIX_STATUAE_MAXIMAE];
       TexturaParata  texturae[STATUA_PICTRIX_TEXTURAE_MAXIMAE];
          Inscriptio  inscriptiones[STATUA_PICTRIX_STATUAE_MAXIMAE];
       PictrixPictio* pictiones;
             Propria* propria;
                Visa* visae;
                 f32* matrices;         /* ordine collectionis */
                 f32* matrices_ordinatae;
                 i32  pictionum_maximum;
                 /* quadrum lucis currens (transitus ea legunt) */
                 i32 pictionum;
                 i32 pictae;
        PropriaCaeli propria_caeli;
         PropriaToni propria_toni;
};

#define FONS_COMMUNIS \
    "cbuffer Quadrum : register(b0) {\n" \
    "    float4x4 proiectio; float4 lux; float4 sol;\n" \
    "    float4 caelum; float4 humus; float4 sursum; };\n" \
    "cbuffer Propria : register(b3) {\n" \
    "    float4 color; float4 varia; float4 involutio; };\n" \
    "Texture2D imago : register(t0);\n" \
    "SamplerState captor : register(s0);\n" \
    "struct Vertex { float4 locus : SV_Position;\n" \
    "    float3 oculi : POSITION; float2 uv : TEXCOORD; };\n" \
    "Vertex vertices(float3 locus : ATTR0, float2 uv : ATTR1,\n" \
    "    float4 c0 : ATTR2, float4 c1 : ATTR3, float4 c2 : ATTR4,\n" \
    "    float4 c3 : ATTR5) {\n" \
    "    Vertex v;\n" \
    "    float4 o = c0 * locus.x + c1 * locus.y + c2 * locus.z\n" \
    "        + c3;\n" \
    "    v.locus = mul(proiectio, o);\n" \
    "    v.oculi = o.xyz;\n" \
    "    v.uv = uv; return v; }\n" \
    "float involvere(float u, float repetit, float speculat) {\n" \
    "    float bis = u - 2.0 * floor(u * 0.5);\n" \
    "    if (repetit < 0.5) return saturate(u);\n" \
    "    if (speculat > 0.5) return bis > 1.0 ? 2.0 - bis : bis;\n" \
    "    return u - floor(u); }\n" \
    "float4 materia(Vertex v) {\n" \
    "    float2 uv = float2(\n" \
    "        involvere(v.uv.x, involutio.x, involutio.z),\n" \
    "        involvere(v.uv.y, involutio.y, involutio.w));\n" \
    "    float4 c = imago.SampleLevel(captor, uv, 0.0);\n" \
    "    clip(c.a * color.a - varia.x);\n" \
    "    return c; }\n"

/* via plana: octeti texturae ut sunt, claritas pictoris programmati */
hic_manens constans character* constans FONS_PLANUS =
    FONS_COMMUNIS
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float4 c = materia(v);\n"
    "    float3 n = cross(ddy(v.oculi), ddx(v.oculi));\n"
    "    float longitudo = length(n);\n"
    "    float claritas = 1.0;\n"
    "    if (varia.y < 0.5 && longitudo > 0.0)\n"
    "        claritas = lux.w + (1.0 - lux.w)\n"
    "            * max(dot(n, lux.xyz) / longitudo, 0.0);\n"
    "    return float4(c.rgb * color.rgb * claritas, 1.0); }\n";

/* via lucis: color texturae in lucem linearem versus (pixelum
 * proximum legitur, ergo conversio in umbratore exacta est); sol
 * secundum cosinum, caelum et humus secundum normalem */
hic_manens constans character* constans FONS_LUCIDUS =
    FONS_COMMUNIS
    "float3 in_lucem(float3 c) {\n"
    "    return lerp(c / 12.92,\n"
    "        pow(max((c + 0.055) / 1.055, 0.0001), 2.4),\n"
    "        step(0.04045, c)); }\n"
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float4 c = materia(v);\n"
    "    float3 albedo = in_lucem(c.rgb) * color.rgb;\n"
    "    if (varia.y > 0.5)\n"
    "        return float4(albedo * sursum.w, 1.0);\n"
    "    float3 n = cross(ddy(v.oculi), ddx(v.oculi));\n"
    "    float longitudo = length(n);\n"
    "    if (longitudo <= 0.0)\n"
    "        return float4(albedo * caelum.rgb, 1.0);\n"
    "    n = n / longitudo;\n"
    "    if (dot(n, v.oculi) > 0.0) n = -n;\n"
    "    float3 directa = sol.rgb * max(dot(n, lux.xyz), 0.0);\n"
    "    float3 ambiens = lerp(humus.rgb, caelum.rgb,\n"
    "        0.5 + 0.5 * dot(n, sursum.xyz));\n"
    "    return float4(albedo * (directa + ambiens), 1.0); }\n";

#define FONS_TRIANGULI \
    "Texture2D imago : register(t0);\n" \
    "SamplerState captor : register(s0);\n" \
    "struct Vertex { float4 locus : SV_Position;\n" \
    "    float2 uv : TEXCOORD; };\n" \
    "Vertex vertices(uint index : SV_VertexID) {\n" \
    "    Vertex v;\n" \
    "    v.uv = float2((index << 1) & 2, index & 2);\n" \
    "    v.locus = float4(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0,\n" \
    "        0.0, 1.0);\n" \
    "    return v; }\n"

/* caelum: gradus ab horizonte ad zenith secundum radium visus, sub
 * horizonte obscurius; discus solis et aura eius */
hic_manens constans character* constans FONS_CAELI =
    "cbuffer Propria : register(b3) {\n"
    "    float4 dexter; float4 sursum; float4 ante; float4 sol;\n"
    "    float4 lux_solis; float4 zenith; float4 horizon; };\n"
    FONS_TRIANGULI
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float2 p = float2(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0);\n"
    "    float3 radius = normalize(ante.xyz\n"
    "        + dexter.xyz * (p.x * dexter.w)\n"
    "        + sursum.xyz * (p.y * sursum.w));\n"
    "    float altum = saturate(radius.y);\n"
    "    float3 c = lerp(horizon.rgb, zenith.rgb,\n"
    "        pow(max(altum, 0.0001), 0.45));\n"
    "    c = lerp(c, horizon.rgb * 0.45, saturate(-radius.y * 6.0));\n"
    "    float ad_solem = max(dot(radius, sol.xyz), 0.0);\n"
    "    c += lux_solis.rgb\n"
    "        * (pow(max(ad_solem, 0.0001), 3000.0) * 4.0\n"
    "        + pow(max(ad_solem, 0.0001), 24.0) * 0.06);\n"
    "    return float4(c, 1.0); }\n";

/* tonus: lux linearis sine fine in [0, 1] (curva ACES secundum
 * Narkowicz), deinde in colores schirmi */
hic_manens constans character* constans FONS_TONI =
    "cbuffer Propria : register(b3) { float4 expositio; };\n"
    FONS_TRIANGULI
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float3 x = imago.SampleLevel(captor, v.uv, 0.0).rgb\n"
    "        * expositio.x;\n"
    "    x = saturate((x * (2.51 * x + 0.03))\n"
    "        / (x * (2.43 * x + 0.59) + 0.14));\n"
    "    x = lerp(x * 12.92,\n"
    "        1.055 * pow(max(x, 0.0001), 1.0 / 2.4) - 0.055,\n"
    "        step(0.0031308, x));\n"
    "    return float4(x, 1.0); }\n";


/* ==================================================
 * Claves
 * ================================================== */

interior chorda
_octeti (
    constans vacuum* datum,
     memoriae_index  mensura)
{
    redde chorda_ex_buffer((i8*)(vacuum*)(memoriae_index)datum,
        (i32)mensura);
}

interior b32
_claves_aequales (
    constans Clavis* a,
    constans Clavis* b)
{
    redde a->friatio_a == b->friatio_a && a->friatio_b == b->friatio_b
        && a->mensura_a == b->mensura_a && a->mensura_b == b->mensura_b;
}

/* geometria: loci, coordinatae, indices */
interior Clavis
_clavis_geometriae (
    constans Statua* s)
{
    Clavis c;
    chorda loci = _octeti(s->positiones,
        (memoriae_index)s->verticum * III * magnitudo(f32));
    chorda coordinatae = _octeti(s->coordinatae,
        (memoriae_index)s->verticum * II * magnitudo(f32));
    chorda indices = _octeti(s->indices,
        (memoriae_index)s->indicum * magnitudo(i32));

    c.friatio_a  = friatio_fnv1a(loci) ^ (friatio_fnv1a(indices) * 31u);
    c.friatio_b  = friatio_djb2(coordinatae)
        ^ (friatio_djb2(loci) * 31u) ^ friatio_djb2(indices);
    c.mensura_a = s->verticum;
    c.mensura_b = s->indicum;
    redde c;
}

interior Clavis
_clavis_texturae (
    constans Imago* imago)
{
    Clavis c;
    chorda pixela = _octeti(imago->pixela,
        (memoriae_index)imago->latitudo * imago->altitudo * IV);

    c.friatio_a = friatio_fnv1a(pixela);
    c.friatio_b = friatio_djb2(pixela);
    c.mensura_a = imago->latitudo;
    c.mensura_b = imago->altitudo;
    redde c;
}


/* ==================================================
 * Tabulae
 * ================================================== */

interior s32
_inscriptionem_quaerere (
    constans StatuaPictrix* sp,
           constans Statua* statua)
{
    s32 k;

    per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        si (sp->inscriptiones[k].statua == statua)
        {
            redde k;
        }
    }
    redde SINE_INDICE;
}

interior vacuum
_texturam_dimittere (
    StatuaPictrix* sp,
              s32  index)
{
    TexturaParata* t;

    si (index < ZEPHYRUM)
    {
        redde;
    }
    t = &sp->texturae[index];
    si (t->tenentes > ZEPHYRUM && --t->tenentes == ZEPHYRUM)
    {
        pictrix_texturam_solvere(sp->pictrix, t->textura);
        memset(t, ZEPHYRUM, magnitudo(*t));
    }
}

interior vacuum
_geometriam_dimittere (
    StatuaPictrix* sp,
              s32  index)
{
    Geometria* g;

    si (index < ZEPHYRUM)
    {
        redde;
    }
    g = &sp->geometriae[index];
    si (g->tenentes > ZEPHYRUM && --g->tenentes == ZEPHYRUM)
    {
        pictrix_copiam_solvere(sp->pictrix, g->vertices);
        pictrix_copiam_solvere(sp->pictrix, g->indices);
        memset(g, ZEPHYRUM, magnitudo(*g));
    }
}

/* textura contenti dati: inventa aut creata; SINE_INDICE si negata */
interior s32
_texturam_tenere (
    StatuaPictrix* sp,
    constans Imago* imago)
{
    Clavis clavis;
       s32 liber = SINE_INDICE;
       s32 k;

    si (   !imago->pixela || imago->latitudo == ZEPHYRUM
        || imago->altitudo == ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    clavis = _clavis_texturae(imago);
    per (k = ZEPHYRUM; k < STATUA_PICTRIX_TEXTURAE_MAXIMAE; k++)
    {
        si (sp->texturae[k].tenentes == ZEPHYRUM)
        {
            si (liber < ZEPHYRUM)
            {
                liber = k;
            }
            perge;
        }
        si (_claves_aequales(&sp->texturae[k].clavis, &clavis))
        {
            sp->texturae[k].tenentes++;
            redde k;
        }
    }
    si (liber < ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    sp->texturae[liber].textura = pictrix_texturam_creare(sp->pictrix,
        "statua: textura", imago->latitudo, imago->altitudo,
        PICTRIX_TEXTURA_RGBA8, FALSUM,
        (constans i32*)(constans vacuum*)imago->pixela);
    si (sp->texturae[liber].textura.ansa == ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    sp->texturae[liber].clavis    = clavis;
    sp->texturae[liber].tenentes  = I;
    redde liber;
}

/* geometria statuae: inventa aut creata; SINE_INDICE si negata */
interior s32
_geometriam_tenere (
      StatuaPictrix* sp,
    constans Statua* s)
{
    Clavis  clavis = _clavis_geometriae(s);
       f32* vertices;
       s32  liber  = SINE_INDICE;
       s32  k;
       i32  v;

    per (k = ZEPHYRUM; k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        si (sp->geometriae[k].tenentes == ZEPHYRUM)
        {
            si (liber < ZEPHYRUM)
            {
                liber = k;
            }
            perge;
        }
        si (_claves_aequales(&sp->geometriae[k].clavis, &clavis))
        {
            sp->geometriae[k].tenentes++;
            redde k;
        }
    }
    si (liber < ZEPHYRUM)
    {
        redde SINE_INDICE;
    }
    /* vertices intexti in memoria temporaria: machina eos copiat */
    vertices = (f32*)piscina_allocare_ordinatum(sp->piscina,
        (memoriae_index)s->verticum * VERTEX_OCTETI, VIII);
    si (!vertices)
    {
        redde SINE_INDICE;
    }
    per (v = ZEPHYRUM; v < s->verticum; v++)
    {
        memcpy(vertices + v * V, s->positiones + v * III,
            III * magnitudo(f32));
        memcpy(vertices + v * V + III, s->coordinatae + v * II,
            II * magnitudo(f32));
    }
    sp->geometriae[liber].vertices = pictrix_copiam_creare(sp->pictrix,
        "statua: vertices", PICTRIX_COPIA_VERTICUM, vertices,
        s->verticum * VERTEX_OCTETI, FALSUM);
    sp->geometriae[liber].indices = pictrix_copiam_creare(sp->pictrix,
        "statua: indices", PICTRIX_COPIA_INDICUM, s->indices,
        s->indicum * (i32)magnitudo(i32), FALSUM);
    si (   sp->geometriae[liber].vertices.ansa == ZEPHYRUM
        || sp->geometriae[liber].indices.ansa  == ZEPHYRUM)
    {
        pictrix_copiam_solvere(sp->pictrix,
            sp->geometriae[liber].vertices);
        pictrix_copiam_solvere(sp->pictrix,
            sp->geometriae[liber].indices);
        memset(&sp->geometriae[liber], ZEPHYRUM, magnitudo(Geometria));
        redde SINE_INDICE;
    }
    sp->geometriae[liber].clavis    = clavis;
    sp->geometriae[liber].tenentes  = I;
    redde liber;
}


/* ==================================================
 * Transitus viae lucis
 * ================================================== */

interior vacuum
_triangulum_pingere (
    constans PictrixTransitus* t,
             PictrixApparatus  apparatus,
              constans vacuum* propria,
                          i32  mensura)
{
    PictrixPictio pictio;

    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus        = apparatus;
    pictio.numerus          = III;
    pictio.texturae[0]      = t->lectae[ZEPHYRUM];
    pictio.captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio.propria          = propria;
    pictio.propria_mensura  = mensura;
    (vacuum)pictrix_pingere(t->pictrix, &pictio, I);
}

interior vacuum
_transitus_caeli (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    _triangulum_pingere(t, sp->caelum, &sp->propria_caeli,
        (i32)magnitudo(sp->propria_caeli));
}

interior vacuum
_transitus_scaenae (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    si (sp->pictionum > ZEPHYRUM)
    {
        sp->pictae = pictrix_pingere(t->pictrix, sp->pictiones,
            sp->pictionum);
    }
}

interior vacuum
_transitus_toni (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    _triangulum_pingere(t, sp->tonus, &sp->propria_toni,
        (i32)magnitudo(sp->propria_toni));
}


/* ==================================================
 * Creatio / Destructio
 * ================================================== */

interior PictrixApparatus
_apparatum (
         StatuaPictrix* sp,
    constans character* titulus,
    constans character* fons,
                   i32  facies)
{
    PictrixApparatusDescriptio d;
                           i32 k;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus              = titulus;
    d.fons                 = fons;
    d.attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d.attributa[1].forma   = PICTRIX_FORMA_F32_II;
    d.attributa[1].offset  = XII;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        d.attributa[II + k].forma       = PICTRIX_FORMA_F32_IV;
        d.attributa[II + k].offset      = k * XVI;
        d.attributa[II + k].instantiae  = VERUM;
    }
    d.attributorum        = VI;
    d.gressus             = VERTEX_OCTETI;
    d.gressus_instantiae  = INSTANTIA_OCTETI;
    d.profunditas         = PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT;
    d.facies              = facies;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

/* apparatus sine verticibus: triangulum totum visum tegens */
interior PictrixApparatus
_apparatum_trianguli (
         StatuaPictrix* sp,
    constans character* titulus,
    constans character* fons)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus  = titulus;
    d.fons     = fons;
    d.facies   = PICTRIX_FACIES_AMBAE;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

interior b32
_ordinem_struere (
    StatuaPictrix* sp)
{
    PictrixTransitusDescriptio d;

    sp->ordo = pictrix_ordo_creare(sp->piscina, sp->pictrix,
        HOROLOGIUM_ORDINIS);
    si (   !sp->ordo
        || !pictrix_ordo_metam_declarare(sp->ordo,
               STATUA_PICTRIX_META_LUCIS, PICTRIX_META_RGBA16F)
        || !pictrix_ordo_metam_declarare(sp->ordo,
               STATUA_PICTRIX_META_PROFUNDITATIS,
               PICTRIX_META_PROFUNDITAS))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus         = STATUA_PICTRIX_TRANSITUS_CAELI;
    d.color           = STATUA_PICTRIX_META_LUCIS;
    d.colorem_purgat  = VERUM;
    d.functio         = _transitus_caeli;
    d.contextus       = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus               = STATUA_PICTRIX_TRANSITUS_SCAENAE;
    d.color                 = STATUA_PICTRIX_META_LUCIS;
    d.profunditas           = STATUA_PICTRIX_META_PROFUNDITATIS;
    d.profunditatem_purgat  = VERUM;
    d.functio               = _transitus_scaenae;
    d.contextus             = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus          = STATUA_PICTRIX_TRANSITUS_TONI;
    d.legit[ZEPHYRUM]  = STATUA_PICTRIX_META_LUCIS;
    d.color            = PICTRIX_ORDO_FENESTRA;
    d.functio          = _transitus_toni;
    d.contextus        = sp;
    redde pictrix_ordo_transitum_addere(sp->ordo, &d);
}

StatuaPictrix*
statua_pictrix_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  pictionum_maximum)
{
    hic_manens constans character* constans TITULI[II][FACIES_NUMERUS]
        = {
        { "statua: anterior", "statua: posterior",
          "statua: bilateralis" },
        { "statua lucis: anterior", "statua lucis: posterior",
          "statua lucis: bilateralis" }
    };
    hic_manens constans i32 FACIES[FACIES_NUMERUS] = {
        PICTRIX_FACIES_ANTERIOR, PICTRIX_FACIES_POSTERIOR,
        PICTRIX_FACIES_AMBAE
    };
     StatuaPictrix* sp;
    memoriae_index  n = (memoriae_index)pictionum_maximum;
               i32  k;
               b32  bene = VERUM;

    si (!piscina || !pictrix || pictionum_maximum == ZEPHYRUM)
    {
        redde NIHIL;
    }
    sp = (StatuaPictrix*)piscina_allocare_ordinatum(piscina,
        magnitudo(StatuaPictrix), VIII);
    si (!sp)
    {
        redde NIHIL;
    }
    memset(sp, ZEPHYRUM, magnitudo(StatuaPictrix));
    sp->pictrix            = pictrix;
    sp->piscina            = piscina;
    sp->pictionum_maximum  = pictionum_maximum;
    sp->pictiones = (PictrixPictio*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(PictrixPictio), VIII);
    sp->propria = (Propria*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(Propria), VIII);
    sp->visae = (Visa*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(Visa), VIII);
    sp->matrices = (f32*)piscina_allocare_ordinatum(piscina,
        n * INSTANTIA_OCTETI, VIII);
    sp->matrices_ordinatae = (f32*)piscina_allocare_ordinatum(piscina,
        n * INSTANTIA_OCTETI, VIII);
    per (k = ZEPHYRUM; k < FACIES_NUMERUS; k++)
    {
        sp->plani[k] = _apparatum(sp, TITULI[ZEPHYRUM][k], FONS_PLANUS,
            FACIES[k]);
        sp->lucidi[k] = _apparatum(sp, TITULI[I][k], FONS_LUCIDUS,
            FACIES[k]);
        bene = bene && sp->plani[k].ansa != ZEPHYRUM
            && sp->lucidi[k].ansa != ZEPHYRUM;
    }
    sp->caelum = _apparatum_trianguli(sp, "statua lucis: caelum",
        FONS_CAELI);
    sp->tonus = _apparatum_trianguli(sp, "statua lucis: tonus",
        FONS_TONI);
    sp->truncus = pictrix_copiam_creare(pictrix,
        "statua: truncus quadri", PICTRIX_COPIA_PARAMETRORUM, NIHIL,
        (i32)magnitudo(TruncusQuadri), VERUM);
    sp->instantiae = pictrix_copiam_creare(pictrix,
        "statua: instantiae", PICTRIX_COPIA_VERTICUM, NIHIL,
        pictionum_maximum * INSTANTIA_OCTETI, VERUM);
    si (   !bene || !sp->pictiones || !sp->propria || !sp->visae
        || !sp->matrices || !sp->matrices_ordinatae
        || sp->caelum.ansa     == ZEPHYRUM || sp->tonus.ansa == ZEPHYRUM
        || sp->truncus.ansa    == ZEPHYRUM
        || sp->instantiae.ansa == ZEPHYRUM || !_ordinem_struere(sp))
    {
        statua_pictrix_destruere(sp);
        redde NIHIL;
    }
    redde sp;
}

vacuum
statua_pictrix_destruere (
    StatuaPictrix* sp)
{
    i32 k;

    si (!sp || !sp->pictrix)
    {
        redde;
    }
    statua_pictrix_omnes_dimittere(sp);
    pictrix_ordo_destruere(sp->ordo);
    per (k = ZEPHYRUM; k < FACIES_NUMERUS; k++)
    {
        pictrix_apparatum_solvere(sp->pictrix, sp->plani[k]);
        pictrix_apparatum_solvere(sp->pictrix, sp->lucidi[k]);
    }
    pictrix_apparatum_solvere(sp->pictrix, sp->caelum);
    pictrix_apparatum_solvere(sp->pictrix, sp->tonus);
    pictrix_copiam_solvere(sp->pictrix, sp->truncus);
    pictrix_copiam_solvere(sp->pictrix, sp->instantiae);
    sp->pictrix = NIHIL;
}

PictrixOrdo*
statua_pictrix_ordo (
    StatuaPictrix* sp)
{
    redde sp && sp->pictrix ? sp->ordo : NIHIL;
}


/* ==================================================
 * Praeparatio
 * ================================================== */

b32
statua_pictrix_parare (
     StatuaPictrix* sp,
    constans Statua* statua)
{
    Inscriptio* in;
           s32  locus;
           i32  k;

    si (!sp || !sp->pictrix || !statua)
    {
        redde FALSUM;
    }
    si (_inscriptionem_quaerere(sp, statua) >= ZEPHYRUM)
    {
        redde VERUM;
    }
    locus = _inscriptionem_quaerere(sp, NIHIL);
    si (locus < ZEPHYRUM)
    {
        redde FALSUM;
    }
    in = &sp->inscriptiones[locus];
    memset(in, ZEPHYRUM, magnitudo(*in));
    in->geometria   = SINE_INDICE;
    in->texturarum  = statua->texturarum;
    in->texturae    = (s32*)piscina_allocare_ordinatum(sp->piscina,
        ((memoriae_index)statua->texturarum + I) * magnitudo(s32),
        VIII);
    si (!in->texturae)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < statua->texturarum; k++)
    {
        in->texturae[k] = SINE_INDICE;
    }
    in->statua = statua;
    si (statua->verticum > ZEPHYRUM && statua->indicum > ZEPHYRUM)
    {
        in->geometria = _geometriam_tenere(sp, statua);
        si (in->geometria < ZEPHYRUM)
        {
            statua_pictrix_dimittere(sp, statua);
            redde FALSUM;
        }
    }
    per (k = ZEPHYRUM; k < statua->texturarum; k++)
    {
        in->texturae[k] = _texturam_tenere(sp, &statua->texturae[k]);
        si (in->texturae[k] < ZEPHYRUM)
        {
            statua_pictrix_dimittere(sp, statua);
            redde FALSUM;
        }
    }
    redde VERUM;
}

vacuum
statua_pictrix_dimittere (
      StatuaPictrix* sp,
    constans Statua* statua)
{
    Inscriptio* in;
           s32  locus;
           i32  k;

    si (!sp || !sp->pictrix || !statua)
    {
        redde;
    }
    locus = _inscriptionem_quaerere(sp, statua);
    si (locus < ZEPHYRUM)
    {
        redde;
    }
    in = &sp->inscriptiones[locus];
    _geometriam_dimittere(sp, in->geometria);
    per (k = ZEPHYRUM; k < in->texturarum; k++)
    {
        _texturam_dimittere(sp, in->texturae[k]);
    }
    memset(in, ZEPHYRUM, magnitudo(*in));
}

vacuum
statua_pictrix_omnes_dimittere (
    StatuaPictrix* sp)
{
    s32 k;

    per (k = ZEPHYRUM; sp && sp->pictrix
        && k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        si (sp->inscriptiones[k].statua)
        {
            statua_pictrix_dimittere(sp, sp->inscriptiones[k].statua);
        }
    }
}

b32
statua_pictrix_parata (
    constans StatuaPictrix* sp,
           constans Statua* statua)
{
    redde sp && sp->pictrix && statua
        && _inscriptionem_quaerere(sp, statua) >= ZEPHYRUM;
}

i32
statua_pictrix_geometriae (
    constans StatuaPictrix* sp)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; sp && k < STATUA_PICTRIX_STATUAE_MAXIMAE; k++)
    {
        numerus += sp->geometriae[k].tenentes > ZEPHYRUM ? I : ZEPHYRUM;
    }
    redde numerus;
}

i32
statua_pictrix_texturae (
    constans StatuaPictrix* sp)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; sp && k < STATUA_PICTRIX_TEXTURAE_MAXIMAE; k++)
    {
        numerus += sp->texturae[k].tenentes > ZEPHYRUM ? I : ZEPHYRUM;
    }
    redde numerus;
}


/* ==================================================
 * Pictura
 * ================================================== */

/* determinans partis III x III negativus: matrix ordinem verticum
 * vertit */
interior b32
_speculat (
    StereometriaMatrix m)
{
    redde stereometria_productum(
        stereometria_vector(m.e[ZEPHYRUM], m.e[I], m.e[II]),
        stereometria_crux(
            stereometria_vector(m.e[IV], m.e[V], m.e[VI]),
            stereometria_vector(m.e[VIII], m.e[IX], m.e[X]))) < 0.0f;
}

/* clavis ordinationis: facies (II bita), inscriptio (VIII), pars
 * (XXII). Partes eiusdem clavis eandem geometriam, materiam et
 * apparatum habent: una pictio fiunt. */
#define CLAVIS_PARTIS_BITA   XXII
#define CLAVIS_PARS_MAXIMA   0x3FFFFFu

interior integer
_visas_comparare (
    constans vacuum* a,
    constans vacuum* b)
{
    constans Visa* x = (constans Visa*)a;
    constans Visa* y = (constans Visa*)b;

    si (x->clavis != y->clavis)
    {
        redde x->clavis < y->clavis ? -I : I;
    }
    si (x->ordo != y->ordo)
    {
        redde x->ordo < y->ordo ? -I : I;
    }
    redde ZEPHYRUM;
}

/* partes eiusdem clavis in pictionem unam */
interior vacuum
_pictionem_componere (
       StatuaPictrix* sp,
                 i32  clavis,
                 b32  lucida,
                 b32  illuminatum,
                 i32  instantia_prima,
                 i32  instantiarum,
                 i32  locus)
{
       constans Inscriptio* in = &sp->inscriptiones[
           (clavis >> CLAVIS_PARTIS_BITA) & 0xFFu];
          constans Statua* s   = in->statua;
      constans StatuaPars* pars =
          &s->partes[clavis & CLAVIS_PARS_MAXIMA];
    constans StatuaMateria* materia = pars->materia >= ZEPHYRUM
        ? &s->materiae[pars->materia] : NIHIL;
                       i32 facies = clavis >> (CLAVIS_PARTIS_BITA
                           + VIII);
                   Propria* propria  = &sp->propria[locus];
             PictrixPictio* pictio   = &sp->pictiones[locus];

    memset(propria, ZEPHYRUM, magnitudo(*propria));
    memset(pictio, ZEPHYRUM, magnitudo(*pictio));
    propria->color[0] = propria->color[1] = 1.0f;
    propria->color[2] = propria->color[3] = 1.0f;
    propria->varia[0] = -1.0f;
    propria->varia[1] = illuminatum ? 0.0f : 1.0f;
    si (materia)
    {
        memcpy(propria->color, materia->color,
            magnitudo(propria->color));
        propria->varia[0] = materia->limen_alpha;
        si (materia->emissiva)
        {
            propria->varia[1] = 1.0f;
        }
        propria->involutio[0] = materia->repetit_s ? 1.0f : 0.0f;
        propria->involutio[1] = materia->repetit_t ? 1.0f : 0.0f;
        propria->involutio[2] = materia->speculat_s ? 1.0f : 0.0f;
        propria->involutio[3] = materia->speculat_t ? 1.0f : 0.0f;
        si (   materia->textura               >= ZEPHYRUM
            && in->texturae[materia->textura] >= ZEPHYRUM)
        {
            pictio->texturae[0] =
                sp->texturae[in->texturae[materia->textura]].textura;
        }
    }
    pictio->apparatus        = lucida ? sp->lucidi[facies]
        : sp->plani[facies];
    pictio->captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio->vertices         = sp->geometriae[in->geometria].vertices;
    pictio->indices          = sp->geometriae[in->geometria].indices;
    pictio->primus           = pars->index_primus;
    pictio->numerus          = pars->indicum;
    pictio->trunci[0]        = sp->truncus;
    pictio->propria          = propria;
    pictio->propria_mensura  = (i32)magnitudo(*propria);
    pictio->instantiae       = sp->instantiae;
    pictio->instantia_prima  = instantia_prima;
    pictio->instantiarum     = instantiarum;
}

interior b32
_argumenta_valent (
     constans StatuaPictrix* sp,
      constans StatuaLocata* locatae,
                        i32  numerus,
      constans StatuaOculus* oculus,
                        i32  latitudo,
                        i32  altitudo)
{
    i32 k;

    si (   !sp || !sp->pictrix || !oculus || (numerus && !locatae)
        || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || !(oculus->prope > 0.0f)
        || !(oculus->campus >= STATUA_OCULI_CAMPUS_MINIMUS)
        || !(oculus->campus <= STATUA_OCULI_CAMPUS_MAXIMUS))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   !locatae[k].statua
            || (locatae[k].statua->nodorum && !locatae[k].matrices))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* partes visas colligere, ordinare, in pictiones coacervare et
 * matrices instantiarum mittere. Truncus quadri (proiectio, lux)
 * impletur sed NON mittitur: vocans reliqua addit. */
interior b32
_pictiones_parare (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
                      b32  lucida,
            TruncusQuadri* truncus,
      StatuaPictrixNumeri* n)
{
    constans StatuaLocata* locata;
          constans Statua* s;
      constans StatuaRete* rete;
       StereometriaMatrix  proiectio;
       StereometriaMatrix  visus;
       StereometriaMatrix  basis;
       StereometriaMatrix  m;
       StereometriaVector  lux;
                      s32  inscriptio;
                      i32  k;
                      i32  nodus;
                      i32  j;
                      i32  cursus;

    sp->pictionum  = ZEPHYRUM;
    sp->pictae     = ZEPHYRUM;
    memset(truncus, ZEPHYRUM, magnitudo(*truncus));
    visus      = statua_oculi_matrix(oculus);
    proiectio  = stereometria_perspectiva_inversa(
        oculus->campus * STEREOMETRIA_PI / 180.0f,
        (f32)latitudo / (f32)altitudo, oculus->prope);
    lux        = statua_oculi_lux(oculus);
    memcpy(truncus->proiectio, proiectio.e, magnitudo(proiectio.e));
    truncus->lux[0] = lux.x;
    truncus->lux[1] = lux.y;
    truncus->lux[2] = lux.z;
    truncus->lux[3] = STATUA_LUX_FUNDI;
    /* sursum mundi in spatio oculi: columna secunda visus */
    truncus->sursum[0] = visus.e[IV];
    truncus->sursum[1] = visus.e[V];
    truncus->sursum[2] = visus.e[VI];
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        locata      = &locatae[k];
        s           = locata->statua;
        inscriptio  = _inscriptionem_quaerere(sp, s);
        si (inscriptio < ZEPHYRUM)
        {
            n->imparatae++;
            perge;
        }
        si (sp->inscriptiones[inscriptio].geometria < ZEPHYRUM)
        {
            perge;
        }
        basis = stereometria_multiplicare(visus, locata->locatio);
        per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
        {
            b32 speculum;

            si (s->nodi[nodus].rete < ZEPHYRUM)
            {
                perge;
            }
            rete      = &s->retia[s->nodi[nodus].rete];
            m         = stereometria_multiplicare(basis,
                locata->matrices[nodus]);
            speculum  = _speculat(m);
            per (j = ZEPHYRUM; j < rete->partium; j++)
            {
                           i32  index      = rete->pars_prima + j;
                constans StatuaPars* pars  = &s->partes[index];
                           i32  facies = speculum ? FACIES_POSTERIOR
                               : FACIES_ANTERIOR;

                si (   locata->sphaerae
                    && statua_sphaera_extra_visum(oculus, latitudo,
                           altitudo, m, &locata->sphaerae[index]))
                {
                    n->praeteritae++;
                    perge;
                }
                si (pars->indicum == ZEPHYRUM)
                {
                    perge;
                }
                si (   n->pictiones >= sp->pictionum_maximum
                    || index > CLAVIS_PARS_MAXIMA)
                {
                    n->nimiae++;
                    perge;
                }
                si (   pars->materia >= ZEPHYRUM
                    && s->materiae[pars->materia].bilateralis)
                {
                    facies = FACIES_AMBAE;
                }
                sp->visae[n->pictiones].clavis =
                      (facies << (CLAVIS_PARTIS_BITA + VIII))
                    | ((i32)inscriptio << CLAVIS_PARTIS_BITA) | index;
                sp->visae[n->pictiones].ordo = n->pictiones;
                memcpy(sp->matrices + n->pictiones * XVI, m.e,
                    INSTANTIA_OCTETI);
                n->pictiones++;
            }
        }
    }
    si (n->pictiones == ZEPHYRUM)
    {
        redde VERUM;
    }
    qsort(sp->visae, (memoriae_index)n->pictiones, magnitudo(Visa),
        _visas_comparare);
    cursus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < n->pictiones; k++)
    {
        memcpy(sp->matrices_ordinatae + k * XVI,
            sp->matrices + sp->visae[k].ordo * XVI, INSTANTIA_OCTETI);
        si (   k + I                   == n->pictiones
            || sp->visae[k + I].clavis != sp->visae[cursus].clavis)
        {
            _pictionem_componere(sp, sp->visae[cursus].clavis, lucida,
                oculus->illuminatum, cursus, k + I - cursus,
                n->coacervatae);
            n->coacervatae++;
            cursus = k + I;
        }
    }
    sp->pictionum = n->coacervatae;
    redde pictrix_copiam_renovare(sp->pictrix, sp->instantiae,
        sp->matrices_ordinatae, n->pictiones * INSTANTIA_OCTETI);
}

b32
statua_pictrix_pingere (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
      StatuaPictrixNumeri* numeri)
{
    StatuaPictrixNumeri n;
          TruncusQuadri truncus;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (   !_argumenta_valent(sp, locatae, numerus, oculus, latitudo,
               altitudo)
        || !_pictiones_parare(sp, locatae, numerus, oculus, latitudo,
               altitudo, FALSUM, &truncus, &n)
        || !pictrix_copiam_renovare(sp->pictrix, sp->truncus, &truncus,
               (i32)magnitudo(truncus)))
    {
        redde FALSUM;
    }
    si (sp->pictionum > ZEPHYRUM)
    {
        pictrix_horologium_incipere(sp->pictrix,
            STATUA_PICTRIX_HOROLOGIUM);
        n.pictae = pictrix_pingere(sp->pictrix, sp->pictiones,
            sp->pictionum);
        pictrix_horologium_finire(sp->pictrix,
            STATUA_PICTRIX_HOROLOGIUM);
    }
    si (numeri)
    {
        *numeri = n;
    }
    redde VERUM;
}

StatuaPictrixLux
statua_pictrix_lux_ordinaria (vacuum)
{
    hic_manens constans StatuaPictrixLux ORDINARIA = {
        { 2.60f, 2.45f, 2.15f },    /* sol */
        { 0.30f, 0.40f, 0.60f },    /* caelum */
        { 0.16f, 0.14f, 0.10f },    /* humus */
        { 0.12f, 0.28f, 0.70f },    /* zenith */
        { 0.55f, 0.70f, 0.90f },    /* horizon */
        0.45f,                      /* expositio */
        2.00f                       /* emissio */
    };

    redde ORDINARIA;
}

interior vacuum
_tria_ponere (
             f32* scopus,
    constans f32* fons,
             f32  quartum)
{
    scopus[0] = fons[0];
    scopus[1] = fons[I];
    scopus[2] = fons[II];
    scopus[3] = quartum;
}

b32
statua_pictrix_scaenam_pingere (
                StatuaPictrix* sp,
        constans StatuaLocata* locatae,
                          i32  numerus,
        constans StatuaOculus* oculus,
                          i32  x,
                          i32  y,
                          i32  latitudo,
                          i32  altitudo,
    constans StatuaPictrixLux* lux,
          StatuaPictrixNumeri* numeri)
{
    StatuaPictrixNumeri n;
          TruncusQuadri truncus;
       StatuaPictrixLux l;
     StereometriaMatrix visus;
                    f32 tangens;
                    f32 sol[III];
                    i32 k;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
    si (   !_argumenta_valent(sp, locatae, numerus, oculus, latitudo,
               altitudo)
        || !_pictiones_parare(sp, locatae, numerus, oculus, latitudo,
               altitudo, VERUM, &truncus, &n))
    {
        redde FALSUM;
    }
    l = lux ? *lux : statua_pictrix_lux_ordinaria();
    _tria_ponere(truncus.sol, l.sol, 0.0f);
    _tria_ponere(truncus.caelum, l.caelum, 0.0f);
    _tria_ponere(truncus.humus, l.humus, 0.0f);
    truncus.sursum[3] = l.emissio;
    si (!pictrix_copiam_renovare(sp->pictrix, sp->truncus, &truncus,
        (i32)magnitudo(truncus)))
    {
        redde FALSUM;
    }
    /* caelum: axes oculi in mundo sunt lineae partis gyrantis visus;
     * directio ad solem ex spatio oculi in mundum redit */
    visus    = statua_oculi_matrix(oculus);
    tangens  = (f32)tan((f64)(oculus->campus * STEREOMETRIA_PI
        / 360.0f));
    memset(&sp->propria_caeli, ZEPHYRUM, magnitudo(sp->propria_caeli));
    per (k = ZEPHYRUM; k < III; k++)
    {
        sp->propria_caeli.dexter[k]  = visus.e[k * IV];
        sp->propria_caeli.sursum[k]  = visus.e[k * IV + I];
        sp->propria_caeli.ante[k]    = -visus.e[k * IV + II];
        sol[k] = visus.e[k * IV] * truncus.lux[0]
            + visus.e[k * IV + I] * truncus.lux[1]
            + visus.e[k * IV + II] * truncus.lux[2];
    }
    sp->propria_caeli.dexter[3] = tangens * (f32)latitudo
        / (f32)altitudo;
    sp->propria_caeli.sursum[3] = tangens;
    _tria_ponere(sp->propria_caeli.sol, sol, 0.0f);
    _tria_ponere(sp->propria_caeli.lux_solis, l.sol, 0.0f);
    _tria_ponere(sp->propria_caeli.zenith, l.zenith, 0.0f);
    _tria_ponere(sp->propria_caeli.horizon, l.horizon, 0.0f);
    memset(&sp->propria_toni, ZEPHYRUM, magnitudo(sp->propria_toni));
    sp->propria_toni.expositio[0] = l.expositio;
    si (!pictrix_ordo_currere(sp->ordo, x, y, latitudo, altitudo,
        NIHIL))
    {
        redde FALSUM;
    }
    n.pictae = sp->pictae;
    si (numeri)
    {
        *numeri = n;
    }
    redde VERUM;
}
