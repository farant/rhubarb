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
 * (statua_pictrix_scaenam_pingere) per ordinem transituum: umbrae
 * (tabula umbrarum solis), caelum, scaena in metam lucis linearis,
 * nebula, tonus in fenestram.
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
/* arca lucis supra sphaeram umbrarum ad solem producta, in radiis:
 * quod altum stat et extra sphaeram est umbram in eam iacit */
#define UMBRARUM_ALTITUDO    2.0f
/* profunditas accipientis ad lucem mota, in pixelis tabulae */
#define UMBRARUM_INCLINATIO  1.0f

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
    f32 umbrae_matrix[XVI]; /* spatium oculi -> tabula umbrarum */
    f32 umbrae_modus[IV];   /* [0] I si umbrae sunt; [1] pixelum
                             * tabulae in mundo; [2] inclinatio
                             * profunditatis; [3] latus tabulae */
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

/* b3 transitus nebulae */
nomen structura {
    f32 dexter[IV];     /* ut PropriaCaeli */
    f32 sursum[IV];
    f32 ante[IV];       /* [III] planum propinquum */
    f32 oculus[IV];     /* locus oculi in mundo; [III] densitas */
    f32 color[IV];      /* [III] casus per altitudinem */
    f32 varia[IV];      /* [0] altitudo ubi densitas plena */
} PropriaNebulae;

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
    PictrixApparatus  umbrosi[FACIES_NUMERUS];
    PictrixApparatus  caelum;
    PictrixApparatus  nebula;
    PictrixApparatus  tonus;
         PictrixOrdo* ordo;
        PictrixCopia  truncus;
        PictrixCopia  instantiae;
        PictrixCopia  truncus_umbrarum;
        PictrixCopia  instantiae_umbrarum;
           Geometria  geometriae[STATUA_PICTRIX_STATUAE_MAXIMAE];
       TexturaParata  texturae[STATUA_PICTRIX_TEXTURAE_MAXIMAE];
          Inscriptio  inscriptiones[STATUA_PICTRIX_STATUAE_MAXIMAE];
       PictrixPictio* pictiones;
             Propria* propria;
       PictrixPictio* pictiones_umbrarum;
             Propria* propria_umbrarum;
                Visa* visae;
                 f32* matrices;         /* ordine collectionis */
                 f32* matrices_ordinatae;
                 i32  pictionum_maximum;
                 /* quadrum lucis currens (transitus ea legunt) */
                 i32 pictionum;
                 i32 pictae;
                 i32 umbrantium;
        PropriaCaeli propria_caeli;
      PropriaNebulae propria_nebulae;
         PropriaToni propria_toni;
};

#define FONS_COMMUNIS \
    "cbuffer Quadrum : register(b0) {\n" \
    "    float4x4 proiectio; float4 lux; float4 sol;\n" \
    "    float4 caelum; float4 humus; float4 sursum;\n" \
    "    float4x4 umbrae_matrix; float4 umbrae_modus; };\n" \
    "cbuffer Propria : register(b3) {\n" \
    "    float4 color; float4 varia; float4 involutio; };\n" \
    "Texture2D imago : register(t0);\n" \
    "Texture2D tabula_umbrarum : register(t1);\n" \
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
    /* quantum solis locum attingit: XVI pixela tabulae circa
     * locum, ponderibus mollibus (summa IX). Locus secundum normalem
     * motus est ne facies se ipsam umbret. Extra tabulam: lux. */
    "float sol_attingit(float3 locus, float3 n, float cosinus) {\n"
    "    if (umbrae_modus.x < 0.5) return 1.0;\n"
    "    float3 p = locus + n * (umbrae_modus.y\n"
    "        * (0.75 + 1.75 * (1.0 - cosinus)));\n"
    "    float4 q = mul(umbrae_matrix, float4(p, 1.0));\n"
    "    float ora = saturate((1.0 - max(abs(q.x), abs(q.y)))\n"
    "        * 10.0);\n"
    "    if (ora <= 0.0 || q.z <= 0.0 || q.z >= 1.0) return 1.0;\n"
    "    float2 t = float2(q.x * 0.5 + 0.5, 0.5 - q.y * 0.5)\n"
    "        * umbrae_modus.w - 0.5;\n"
    "    int2 basis = int2(floor(t));\n"
    "    float2 f = t - floor(t);\n"
    "    int ultimus = int(umbrae_modus.w) - 1;\n"
    "    float d = q.z + umbrae_modus.z;\n"
    "    float summa = 0.0;\n"
    "    for (int j = -1; j <= 2; j++) {\n"
    "        for (int i = -1; i <= 2; i++) {\n"
    "            float pondus = (i < 0 ? 1.0 - f.x : i > 1 ? f.x\n"
    "                : 1.0)\n"
    "                * (j < 0 ? 1.0 - f.y : j > 1 ? f.y : 1.0);\n"
    "            int2 l = clamp(basis + int2(i, j), 0, ultimus);\n"
    "            summa += pondus\n"
    "                * step(tabula_umbrarum.Load(int3(l, 0)).r, d);\n"
    "        }\n"
    "    }\n"
    "    return lerp(1.0, summa / 9.0, ora); }\n"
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
    "    float cosinus = max(dot(n, lux.xyz), 0.0);\n"
    "    float3 directa = sol.rgb * cosinus;\n"
    "    if (cosinus > 0.0)\n"
    "        directa *= sol_attingit(v.oculi, n, cosinus);\n"
    "    float3 ambiens = lerp(humus.rgb, caelum.rgb,\n"
    "        0.5 + 0.5 * dot(n, sursum.xyz));\n"
    "    return float4(albedo * (directa + ambiens), 1.0); }\n";

/* tabula umbrarum: profunditas sola; umbrator pixelorum nihil
 * reddit et tantum per alpha excidit (folia) */
hic_manens constans character* constans FONS_UMBROSUS =
    FONS_COMMUNIS
    "void pixela(Vertex v) { materia(v); }\n";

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

/* nebula: color nebulae super lucem mixtus secundum viam radii per
 * aerem. Densitas cum altitudine cadit (exp(-casus * (y - altitudo)));
 * integrale secundum radium clausum est. Caelum (profunditas
 * ZEPHYRA) non tangitur. imago hic profunditas scaenae est. */
hic_manens constans character* constans FONS_NEBULAE =
    "cbuffer Propria : register(b3) {\n"
    "    float4 dexter; float4 sursum; float4 ante; float4 oculus;\n"
    "    float4 color; float4 varia; };\n"
    FONS_TRIANGULI
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float d = imago.SampleLevel(captor, v.uv, 0.0).r;\n"
    "    if (d <= 0.0) return float4(0.0, 0.0, 0.0, 0.0);\n"
    "    float2 p = float2(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0);\n"
    "    float3 radius = ante.xyz + dexter.xyz * (p.x * dexter.w)\n"
    "        + sursum.xyz * (p.y * sursum.w);\n"
    "    float via = ante.w / d * length(radius);\n"
    "    float cadit = color.w * normalize(radius).y;\n"
    "    float densitas = oculus.w\n"
    "        * exp(clamp(-color.w * (oculus.y - varia.x),\n"
    "            -30.0, 30.0));\n"
    "    float opacitas = densitas * via;\n"
    "    if (abs(cadit) > 0.0001)\n"
    "        opacitas = densitas * (1.0\n"
    "            - exp(clamp(-cadit * via, -30.0, 30.0))) / cadit;\n"
    "    return float4(color.rgb,\n"
    "        1.0 - exp(-max(opacitas, 0.0))); }\n";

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
_transitus_umbrarum (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    si (sp->umbrantium > ZEPHYRUM)
    {
        (vacuum)pictrix_pingere(t->pictrix, sp->pictiones_umbrarum,
            sp->umbrantium);
    }
}

interior vacuum
_transitus_nebulae (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;

    si (sp->propria_nebulae.oculus[3] > 0.0f)
    {
        _triangulum_pingere(t, sp->nebula, &sp->propria_nebulae,
            (i32)magnitudo(sp->propria_nebulae));
    }
}

interior vacuum
_transitus_scaenae (
    constans PictrixTransitus* t)
{
    StatuaPictrix* sp = (StatuaPictrix*)t->contextus;
              i32  k;

    /* tabula umbrarum: ansa eius ante cursum ordinis ignota est */
    per (k = ZEPHYRUM; k < sp->pictionum; k++)
    {
        sp->pictiones[k].texturae[1] = t->lectae[ZEPHYRUM];
    }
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
                   i32  facies,
                   b32  sine_colore)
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
    d.sine_colore         = sine_colore;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

/* apparatus sine verticibus: triangulum totum visum tegens */
interior PictrixApparatus
_apparatum_trianguli (
         StatuaPictrix* sp,
    constans character* titulus,
    constans character* fons,
                   i32  mixtio)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus  = titulus;
    d.fons     = fons;
    d.mixtio   = mixtio;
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
               PICTRIX_META_PROFUNDITAS)
        || !pictrix_ordo_metam_fixam_declarare(sp->ordo,
               STATUA_PICTRIX_META_UMBRARUM, PICTRIX_META_PROFUNDITAS,
               STATUA_PICTRIX_UMBRARUM_MENSURA,
               STATUA_PICTRIX_UMBRARUM_MENSURA))
    {
        redde FALSUM;
    }
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus               = STATUA_PICTRIX_TRANSITUS_UMBRARUM;
    d.profunditas           = STATUA_PICTRIX_META_UMBRARUM;
    d.profunditatem_purgat  = VERUM;
    d.functio               = _transitus_umbrarum;
    d.contextus             = sp;
    si (!pictrix_ordo_transitum_addere(sp->ordo, &d))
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
    d.legit[ZEPHYRUM]       = STATUA_PICTRIX_META_UMBRARUM;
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
    d.titulus          = STATUA_PICTRIX_TRANSITUS_NEBULAE;
    d.legit[ZEPHYRUM]  = STATUA_PICTRIX_META_PROFUNDITATIS;
    d.color            = STATUA_PICTRIX_META_LUCIS;
    d.functio          = _transitus_nebulae;
    d.contextus        = sp;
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
    hic_manens constans character* constans TITULI[III][FACIES_NUMERUS]
        = {
        { "statua: anterior", "statua: posterior",
          "statua: bilateralis" },
        { "statua lucis: anterior", "statua lucis: posterior",
          "statua lucis: bilateralis" },
        { "statua umbrae: anterior", "statua umbrae: posterior",
          "statua umbrae: bilateralis" }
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
    sp->pictiones_umbrarum = (PictrixPictio*)
        piscina_allocare_ordinatum(piscina,
            n * magnitudo(PictrixPictio), VIII);
    sp->propria_umbrarum = (Propria*)piscina_allocare_ordinatum(
        piscina, n * magnitudo(Propria), VIII);
    sp->visae = (Visa*)piscina_allocare_ordinatum(piscina,
        n * magnitudo(Visa), VIII);
    sp->matrices = (f32*)piscina_allocare_ordinatum(piscina,
        n * INSTANTIA_OCTETI, VIII);
    sp->matrices_ordinatae = (f32*)piscina_allocare_ordinatum(piscina,
        n * INSTANTIA_OCTETI, VIII);
    per (k = ZEPHYRUM; k < FACIES_NUMERUS; k++)
    {
        sp->plani[k] = _apparatum(sp, TITULI[ZEPHYRUM][k], FONS_PLANUS,
            FACIES[k], FALSUM);
        sp->lucidi[k] = _apparatum(sp, TITULI[I][k], FONS_LUCIDUS,
            FACIES[k], FALSUM);
        sp->umbrosi[k] = _apparatum(sp, TITULI[II][k], FONS_UMBROSUS,
            FACIES[k], VERUM);
        bene = bene && sp->plani[k].ansa != ZEPHYRUM
            && sp->lucidi[k].ansa != ZEPHYRUM
            && sp->umbrosi[k].ansa != ZEPHYRUM;
    }
    sp->caelum = _apparatum_trianguli(sp, "statua lucis: caelum",
        FONS_CAELI, PICTRIX_MIXTIO_NULLA);
    sp->nebula = _apparatum_trianguli(sp, "statua lucis: nebula",
        FONS_NEBULAE, PICTRIX_MIXTIO_ALPHA);
    sp->tonus = _apparatum_trianguli(sp, "statua lucis: tonus",
        FONS_TONI, PICTRIX_MIXTIO_NULLA);
    sp->truncus = pictrix_copiam_creare(pictrix,
        "statua: truncus quadri", PICTRIX_COPIA_PARAMETRORUM, NIHIL,
        (i32)magnitudo(TruncusQuadri), VERUM);
    sp->instantiae = pictrix_copiam_creare(pictrix,
        "statua: instantiae", PICTRIX_COPIA_VERTICUM, NIHIL,
        pictionum_maximum * INSTANTIA_OCTETI, VERUM);
    sp->truncus_umbrarum = pictrix_copiam_creare(pictrix,
        "statua: truncus umbrarum", PICTRIX_COPIA_PARAMETRORUM, NIHIL,
        (i32)magnitudo(TruncusQuadri), VERUM);
    sp->instantiae_umbrarum = pictrix_copiam_creare(pictrix,
        "statua: instantiae umbrarum", PICTRIX_COPIA_VERTICUM, NIHIL,
        pictionum_maximum * INSTANTIA_OCTETI, VERUM);
    si (   !bene || !sp->pictiones || !sp->propria || !sp->visae
        || !sp->pictiones_umbrarum || !sp->propria_umbrarum
        || sp->nebula.ansa == ZEPHYRUM
        || sp->truncus_umbrarum.ansa == ZEPHYRUM
        || sp->instantiae_umbrarum.ansa == ZEPHYRUM
        || !sp->matrices || !sp->matrices_ordinatae
        || sp->caelum.ansa == ZEPHYRUM || sp->tonus.ansa == ZEPHYRUM
        || sp->truncus.ansa == ZEPHYRUM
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
        pictrix_apparatum_solvere(sp->pictrix, sp->umbrosi[k]);
    }
    pictrix_apparatum_solvere(sp->pictrix, sp->nebula);
    pictrix_copiam_solvere(sp->pictrix, sp->truncus_umbrarum);
    pictrix_copiam_solvere(sp->pictrix, sp->instantiae_umbrarum);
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

/* Quo partes colliguntur. Bis per quadrum lucis: semel oculo, semel
 * soli (tabula umbrarum). */
nomen structura {
                PictrixPictio* pictiones;
                      Propria* propria;
                 PictrixCopia  instantiae;
                 PictrixCopia  truncus;
    constans PictrixApparatus* apparatus;   /* per faciem */
           StereometriaMatrix  visus;       /* mundus -> spatium */
        constans StatuaOculus* oculus;      /* NIHIL: arca iudicat */
                          i32  latitudo;
                          i32  altitudo;
                          f32  arca[V];     /* medium x y, dimidium,
                                             * z minimum et maximum */
                          b32 illuminatum;
                          b32 umbrans;     /* emissiva omittitur */
} Collectio;

nomen structura {
    i32 partes;
    i32 coacervatae;
    i32 praeteritae;
    i32 imparatae;
    i32 nimiae;
} Summa;

/* partes eiusdem clavis in pictionem unam */
interior vacuum
_pictionem_componere (
         StatuaPictrix* sp,
    constans Collectio* c,
                   i32  clavis,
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
                   Propria* propria  = &c->propria[locus];
             PictrixPictio* pictio   = &c->pictiones[locus];

    memset(propria, ZEPHYRUM, magnitudo(*propria));
    memset(pictio, ZEPHYRUM, magnitudo(*pictio));
    propria->color[0] = propria->color[1] = 1.0f;
    propria->color[2] = propria->color[3] = 1.0f;
    propria->varia[0] = -1.0f;
    propria->varia[1] = c->illuminatum ? 0.0f : 1.0f;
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
    pictio->apparatus        = c->apparatus[facies];
    pictio->captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio->vertices         = sp->geometriae[in->geometria].vertices;
    pictio->indices          = sp->geometriae[in->geometria].indices;
    pictio->primus           = pars->index_primus;
    pictio->numerus          = pars->indicum;
    pictio->trunci[0]        = c->truncus;
    pictio->propria          = propria;
    pictio->propria_mensura  = (i32)magnitudo(*propria);
    pictio->instantiae       = c->instantiae;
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

/* amplificatio maxima partis III x III */
interior f32
_amplificatio (
    StereometriaMatrix m)
{
    f32 maxima = 0.0f;
    f32 quadratum;
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        quadratum = m.e[k * IV] * m.e[k * IV]
            + m.e[k * IV + I] * m.e[k * IV + I]
            + m.e[k * IV + II] * m.e[k * IV + II];
        si (quadratum > maxima)
        {
            maxima = quadratum;
        }
    }
    redde (f32)sqrt((f64)maxima);
}

/* sphaera partis tota extra arcam lucis iacet */
interior b32
_extra_arcam (
        constans Collectio* c,
        StereometriaMatrix  m,
    constans StatuaSphaera* sphaera)
{
    StereometriaVector p = stereometria_punctum_transformare(m,
        stereometria_vector(sphaera->x, sphaera->y, sphaera->z),
        NIHIL);
                   f32 r = sphaera->radius * _amplificatio(m);

    redde p.x + r < c->arca[0] - c->arca[2]
        || p.x - r > c->arca[0] + c->arca[2]
        || p.y + r < c->arca[1] - c->arca[2]
        || p.y - r > c->arca[1] + c->arca[2]
        || p.z + r < c->arca[3] || p.z - r > c->arca[4];
}

/* partes intra visum collectionis colligere, ordinare, in pictiones
 * coacervare et matrices instantiarum mittere */
interior b32
_colligere (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
       constans Collectio* c,
                    Summa* summa)
{
       constans StatuaLocata* locata;
             constans Statua* s;
         constans StatuaRete* rete;
      constans StatuaMateria* materia;
          StereometriaMatrix  basis;
          StereometriaMatrix  m;
                         s32  inscriptio;
                         i32  k;
                         i32  nodus;
                         i32  j;
                         i32  cursus;

    memset(summa, ZEPHYRUM, magnitudo(*summa));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        locata      = &locatae[k];
        s           = locata->statua;
        inscriptio  = _inscriptionem_quaerere(sp, s);
        si (inscriptio < ZEPHYRUM)
        {
            summa->imparatae++;
            perge;
        }
        si (sp->inscriptiones[inscriptio].geometria < ZEPHYRUM)
        {
            perge;
        }
        basis = stereometria_multiplicare(c->visus, locata->locatio);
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
                    && (c->oculus
                        ? statua_sphaera_extra_visum(c->oculus,
                              c->latitudo, c->altitudo, m,
                              &locata->sphaerae[index])
                        : _extra_arcam(c, m,
                              &locata->sphaerae[index])))
                {
                    summa->praeteritae++;
                    perge;
                }
                si (pars->indicum == ZEPHYRUM)
                {
                    perge;
                }
                materia = pars->materia >= ZEPHYRUM
                    ? &s->materiae[pars->materia] : NIHIL;
                /* quod lucet umbram non iacit */
                si (c->umbrans && materia && materia->emissiva)
                {
                    perge;
                }
                si (   summa->partes >= sp->pictionum_maximum
                    || index > CLAVIS_PARS_MAXIMA)
                {
                    summa->nimiae++;
                    perge;
                }
                si (materia && materia->bilateralis)
                {
                    facies = FACIES_AMBAE;
                }
                sp->visae[summa->partes].clavis =
                      (facies << (CLAVIS_PARTIS_BITA + VIII))
                    | ((i32)inscriptio << CLAVIS_PARTIS_BITA) | index;
                sp->visae[summa->partes].ordo = summa->partes;
                memcpy(sp->matrices + summa->partes * XVI, m.e,
                    INSTANTIA_OCTETI);
                summa->partes++;
            }
        }
    }
    si (summa->partes == ZEPHYRUM)
    {
        redde VERUM;
    }
    qsort(sp->visae, (memoriae_index)summa->partes, magnitudo(Visa),
        _visas_comparare);
    cursus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < summa->partes; k++)
    {
        memcpy(sp->matrices_ordinatae + k * XVI,
            sp->matrices + sp->visae[k].ordo * XVI, INSTANTIA_OCTETI);
        si (   k + I                   == summa->partes
            || sp->visae[k + I].clavis != sp->visae[cursus].clavis)
        {
            _pictionem_componere(sp, c, sp->visae[cursus].clavis,
                cursus, k + I - cursus, summa->coacervatae);
            summa->coacervatae++;
            cursus = k + I;
        }
    }
    redde pictrix_copiam_renovare(sp->pictrix, c->instantiae,
        sp->matrices_ordinatae, summa->partes * INSTANTIA_OCTETI);
}

/* partes oculo visas parare. Truncus quadri (proiectio, lux)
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
             Collectio c;
                 Summa summa;
    StereometriaMatrix proiectio;
    StereometriaVector lux;

    sp->pictionum   = ZEPHYRUM;
    sp->pictae      = ZEPHYRUM;
    sp->umbrantium  = ZEPHYRUM;
    memset(truncus, ZEPHYRUM, magnitudo(*truncus));
    memset(&c, ZEPHYRUM, magnitudo(c));
    c.pictiones    = sp->pictiones;
    c.propria      = sp->propria;
    c.instantiae   = sp->instantiae;
    c.truncus      = sp->truncus;
    c.apparatus    = lucida ? sp->lucidi : sp->plani;
    c.visus        = statua_oculi_matrix(oculus);
    c.oculus       = oculus;
    c.latitudo     = latitudo;
    c.altitudo     = altitudo;
    c.illuminatum  = oculus->illuminatum;
    proiectio = stereometria_perspectiva_inversa(
        oculus->campus * STEREOMETRIA_PI / 180.0f,
        (f32)latitudo / (f32)altitudo, oculus->prope);
    lux = statua_oculi_lux(oculus);
    memcpy(truncus->proiectio, proiectio.e, magnitudo(proiectio.e));
    truncus->lux[0] = lux.x;
    truncus->lux[1] = lux.y;
    truncus->lux[2] = lux.z;
    truncus->lux[3] = STATUA_LUX_FUNDI;
    /* sursum mundi in spatio oculi: columna secunda visus */
    truncus->sursum[0] = c.visus.e[IV];
    truncus->sursum[1] = c.visus.e[V];
    truncus->sursum[2] = c.visus.e[VI];
    si (!_colligere(sp, locatae, numerus, &c, &summa))
    {
        redde FALSUM;
    }
    n->pictiones    = summa.partes;
    n->coacervatae  = summa.coacervatae;
    n->praeteritae  = summa.praeteritae;
    n->imparatae    = summa.imparatae;
    n->nimiae       = summa.nimiae;
    sp->pictionum   = summa.coacervatae;
    redde VERUM;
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
        2.00f,                      /* emissio */
        36.0f,                      /* umbrarum distantia */
        { 0.55f, 0.70f, 0.90f },    /* nebula */
        0.005f,                     /* nebulae densitas */
        0.10f,                      /* nebulae casus */
        0.0f                        /* nebulae altitudo */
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

/* inversa matricis RIGIDAE (rotatio et translatio) */
interior StereometriaMatrix
_rigidam_invertere (
    StereometriaMatrix m)
{
    StereometriaMatrix r = stereometria_identitas();
                   i32 i;
                   i32 j;

    per (i = ZEPHYRUM; i < III; i++)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            r.e[j * IV + i] = m.e[i * IV + j];
        }
    }
    per (i = ZEPHYRUM; i < III; i++)
    {
        r.e[XII + i] = -(r.e[i] * m.e[XII] + r.e[IV + i] * m.e[XIII]
            + r.e[VIII + i] * m.e[XIV]);
    }
    redde r;
}

/* Tabula umbrarum: sol scaenam recte (sine perspectiva) videt, in
 * quadrato lateris II * radii circa punctum ante oculum. Medium ad
 * pixela tabulae integra ponitur, ne umbrae oculo moto tremant.
 * Partes quae in arcam cadunt colliguntur (non eae quas oculus
 * videt: quod extra visum stat umbram intra visum iacit). */
interior b32
_umbras_parare (
            StatuaPictrix* sp,
    constans StatuaLocata* locatae,
                      i32  numerus,
       StereometriaMatrix  inversa,    /* oculus -> mundus */
       StereometriaVector  sol,        /* ad solem, in mundo */
                      f32  radius,
            TruncusQuadri* truncus,
      StatuaPictrixNumeri* n)
{
             Collectio c;
                 Summa summa;
         TruncusQuadri truncus_solis;
    StereometriaMatrix visus      = stereometria_identitas();
    StereometriaMatrix proiectio  = stereometria_identitas();
    StereometriaMatrix m;
    StereometriaVector dexter;
    StereometriaVector sursum;
    StereometriaVector medium;
                   f32 pixelum = radius * 2.0f
                       / (f32)STATUA_PICTRIX_UMBRARUM_MENSURA;
                   f32 prope;
                   f32 procul;

    sursum = fabs((f64)sol.y) > 0.99
        ? stereometria_vector(0.0f, 0.0f, 1.0f)
        : stereometria_vector(0.0f, 1.0f, 0.0f);
    dexter = stereometria_normalizare(stereometria_crux(sursum, sol));
    sursum = stereometria_crux(sol, dexter);
    /* lineae: dexter, sursum, ad solem (sol secundum -z spectat) */
    visus.e[ZEPHYRUM]  = dexter.x;
    visus.e[IV]        = dexter.y;
    visus.e[VIII]      = dexter.z;
    visus.e[I]         = sursum.x;
    visus.e[V]         = sursum.y;
    visus.e[IX]        = sursum.z;
    visus.e[II]        = sol.x;
    visus.e[VI]        = sol.y;
    visus.e[X]         = sol.z;
    /* medium: dimidio radii ante oculum */
    medium = stereometria_punctum_transformare(visus,
        stereometria_vector(
            inversa.e[XII] - inversa.e[VIII] * radius * 0.5f,
            inversa.e[XIII] - inversa.e[IX] * radius * 0.5f,
            inversa.e[XIV] - inversa.e[X] * radius * 0.5f), NIHIL);
    medium.x  = (f32)floor((f64)(medium.x / pixelum) + 0.5) * pixelum;
    medium.y  = (f32)floor((f64)(medium.y / pixelum) + 0.5) * pixelum;
    procul    = medium.z - radius;
    prope     = medium.z + radius + radius * UMBRARUM_ALTITUDO;
    /* profunditas inversa: prope I, procul ZEPHYRUM */
    proiectio.e[ZEPHYRUM]  = 1.0f / radius;
    proiectio.e[V]         = 1.0f / radius;
    proiectio.e[X]         = 1.0f / (prope - procul);
    proiectio.e[XII]       = -medium.x / radius;
    proiectio.e[XIII]      = -medium.y / radius;
    proiectio.e[XIV]       = -procul / (prope - procul);

    memset(&c, ZEPHYRUM, magnitudo(c));
    c.pictiones    = sp->pictiones_umbrarum;
    c.propria      = sp->propria_umbrarum;
    c.instantiae   = sp->instantiae_umbrarum;
    c.truncus      = sp->truncus_umbrarum;
    c.apparatus    = sp->umbrosi;
    c.visus        = visus;
    c.arca[0]      = medium.x;
    c.arca[1]      = medium.y;
    c.arca[2]      = radius;
    c.arca[3]      = procul;
    c.arca[4]      = prope;
    c.illuminatum  = VERUM;
    c.umbrans      = VERUM;
    memset(&truncus_solis, ZEPHYRUM, magnitudo(truncus_solis));
    memcpy(truncus_solis.proiectio, proiectio.e,
        magnitudo(proiectio.e));
    si (   !_colligere(sp, locatae, numerus, &c, &summa)
        || !pictrix_copiam_renovare(sp->pictrix, sp->truncus_umbrarum,
               &truncus_solis, (i32)magnitudo(truncus_solis)))
    {
        redde FALSUM;
    }
    sp->umbrantium  = summa.coacervatae;
    n->umbrantes    = summa.partes;
    n->nimiae       += summa.nimiae;
    m = stereometria_multiplicare(proiectio,
        stereometria_multiplicare(visus, inversa));
    memcpy(truncus->umbrae_matrix, m.e, magnitudo(m.e));
    truncus->umbrae_modus[0] = 1.0f;
    truncus->umbrae_modus[1] = pixelum;
    truncus->umbrae_modus[2] = pixelum * UMBRARUM_INCLINATIO
        / (prope - procul);
    truncus->umbrae_modus[3] = (f32)STATUA_PICTRIX_UMBRARUM_MENSURA;
    redde VERUM;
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
     StereometriaMatrix inversa;
     StereometriaVector sol;
                    f32 tangens;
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
    /* axes oculi in mundo sunt columnae inversae visus; directio ad
     * solem ex spatio oculi in mundum redit */
    visus    = statua_oculi_matrix(oculus);
    inversa  = _rigidam_invertere(visus);
    sol      = stereometria_normalizare(
        stereometria_directionem_transformare(inversa,
            stereometria_vector(truncus.lux[0], truncus.lux[1],
                truncus.lux[2])));
    si (   l.umbrarum_distantia > 0.0f && oculus->illuminatum
        && !_umbras_parare(sp, locatae, numerus, inversa, sol,
               l.umbrarum_distantia, &truncus, &n))
    {
        redde FALSUM;
    }
    si (!pictrix_copiam_renovare(sp->pictrix, sp->truncus, &truncus,
        (i32)magnitudo(truncus)))
    {
        redde FALSUM;
    }
    tangens  = (f32)tan((f64)(oculus->campus * STEREOMETRIA_PI
        / 360.0f));
    memset(&sp->propria_caeli, ZEPHYRUM, magnitudo(sp->propria_caeli));
    memset(&sp->propria_nebulae, ZEPHYRUM,
        magnitudo(sp->propria_nebulae));
    per (k = ZEPHYRUM; k < III; k++)
    {
        sp->propria_caeli.dexter[k]    = inversa.e[k];
        sp->propria_caeli.sursum[k]    = inversa.e[IV + k];
        sp->propria_caeli.ante[k]      = -inversa.e[VIII + k];
        sp->propria_nebulae.oculus[k]  = inversa.e[XII + k];
    }
    sp->propria_caeli.dexter[3] = tangens * (f32)latitudo
        / (f32)altitudo;
    sp->propria_caeli.sursum[3]  = tangens;
    sp->propria_caeli.sol[0]     = sol.x;
    sp->propria_caeli.sol[1]     = sol.y;
    sp->propria_caeli.sol[2]     = sol.z;
    _tria_ponere(sp->propria_caeli.lux_solis, l.sol, 0.0f);
    _tria_ponere(sp->propria_caeli.zenith, l.zenith, 0.0f);
    _tria_ponere(sp->propria_caeli.horizon, l.horizon, 0.0f);
    memcpy(sp->propria_nebulae.dexter, sp->propria_caeli.dexter,
        magnitudo(sp->propria_nebulae.dexter));
    memcpy(sp->propria_nebulae.sursum, sp->propria_caeli.sursum,
        magnitudo(sp->propria_nebulae.sursum));
    memcpy(sp->propria_nebulae.ante, sp->propria_caeli.ante,
        magnitudo(sp->propria_nebulae.ante));
    sp->propria_nebulae.ante[3]    = oculus->prope;
    sp->propria_nebulae.oculus[3]  = l.nebulae_densitas;
    _tria_ponere(sp->propria_nebulae.color, l.nebula, l.nebulae_casus);
    sp->propria_nebulae.varia[0]   = l.nebulae_altitudo;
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
