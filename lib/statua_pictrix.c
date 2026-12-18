/* statua_pictrix.c - vide include/statua_pictrix.h
 *
 * TRES TABULAE: inscriptiones (statua -> geometria et texturae eius),
 * geometriae (par copiarum, numerus tenentium) et texturae (numerus
 * tenentium). Geometria et textura per friationem contenti
 * agnoscuntur: duae friationes XXXII bitorum et mensurae. Tabulae
 * parvae sunt et ordine perlustrantur.
 *
 * NORMALIS faciei in umbratore pixelorum ex derivatis loci oculi fit:
 * semper ad oculum spectat, ut pictor programmatus tergum materiae
 * bilateralis vertit. Ergo copia verticum normales non fert.
 *
 * UMBRATOR HLSL hic manu scriptus (gradus VI consilii linguam unam
 * afferet). */
#include "statua_pictrix.h"
#include "stereometria.h"
#include "friatio.h"
#include "chorda.h"
#include <string.h>

#define VERTEX_OCTETI   XX      /* locus III, s t II: f32 */
#define SINE_INDICE     (-1)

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

/* b0: truncus quadri */
nomen structura {
    f32 lux[IV];        /* ad lucem in spatio oculi; [III] lux fundi */
} TruncusQuadri;

/* b3: propria pictionis */
nomen structura {
    f32 proiectio[XVI]; /* rete -> spatium machinae */
    f32 visio[XVI];     /* rete -> spatium oculi */
    f32 color[IV];
    f32 varia[IV];      /* limen alpha, sine luce */
    f32 involutio[IV];  /* repetit s t, speculat s t */
} Propria;

structura StatuaPictrix {
             Pictrix* pictrix;
             Piscina* piscina;
    PictrixApparatus  anterior;
    PictrixApparatus  posterior;
    PictrixApparatus  ambae;
        PictrixCopia  truncus;
           Geometria  geometriae[STATUA_PICTRIX_STATUAE_MAXIMAE];
       TexturaParata  texturae[STATUA_PICTRIX_TEXTURAE_MAXIMAE];
          Inscriptio  inscriptiones[STATUA_PICTRIX_STATUAE_MAXIMAE];
       PictrixPictio* pictiones;
             Propria* propria;
                 i32  pictionum_maximum;
};

hic_manens constans character* constans FONS =
    "cbuffer Quadrum : register(b0) { float4 lux; };\n"
    "cbuffer Propria : register(b3) {\n"
    "    float4x4 proiectio; float4x4 visio; float4 color;\n"
    "    float4 varia; float4 involutio; };\n"
    "Texture2D imago : register(t0);\n"
    "SamplerState captor : register(s0);\n"
    "struct Vertex { float4 locus : SV_Position;\n"
    "    float3 oculi : POSITION; float2 uv : TEXCOORD; };\n"
    "Vertex vertices(float3 locus : ATTR0, float2 uv : ATTR1) {\n"
    "    Vertex v;\n"
    "    v.locus = mul(proiectio, float4(locus, 1.0));\n"
    "    v.oculi = mul(visio, float4(locus, 1.0)).xyz;\n"
    "    v.uv = uv; return v; }\n"
    "float involvere(float u, float repetit, float speculat) {\n"
    "    float bis = u - 2.0 * floor(u * 0.5);\n"
    "    if (repetit < 0.5) return saturate(u);\n"
    "    if (speculat > 0.5) return bis > 1.0 ? 2.0 - bis : bis;\n"
    "    return u - floor(u); }\n"
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float2 uv = float2(\n"
    "        involvere(v.uv.x, involutio.x, involutio.z),\n"
    "        involvere(v.uv.y, involutio.y, involutio.w));\n"
    "    float4 c = imago.SampleLevel(captor, uv, 0.0);\n"
    "    clip(c.a * color.a - varia.x);\n"
    "    float3 n = cross(ddy(v.oculi), ddx(v.oculi));\n"
    "    float longitudo = length(n);\n"
    "    float claritas = 1.0;\n"
    "    if (varia.y < 0.5 && longitudo > 0.0)\n"
    "        claritas = lux.w + (1.0 - lux.w)\n"
    "            * max(dot(n, lux.xyz) / longitudo, 0.0);\n"
    "    return float4(c.rgb * color.rgb * claritas, 1.0); }\n";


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
 * Creatio / Destructio
 * ================================================== */

interior PictrixApparatus
_apparatum (
         StatuaPictrix* sp,
    constans character* titulus,
                   i32  facies)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus              = titulus;
    d.fons                 = FONS;
    d.attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d.attributa[1].forma   = PICTRIX_FORMA_F32_II;
    d.attributa[1].offset  = XII;
    d.attributorum         = II;
    d.gressus              = VERTEX_OCTETI;
    d.profunditas          = PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT;
    d.facies               = facies;
    redde pictrix_apparatum_creare(sp->pictrix, &d);
}

StatuaPictrix*
statua_pictrix_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  pictionum_maximum)
{
    StatuaPictrix* sp;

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
        (memoriae_index)pictionum_maximum * magnitudo(PictrixPictio),
        VIII);
    sp->propria = (Propria*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)pictionum_maximum * magnitudo(Propria), VIII);
    sp->anterior   = _apparatum(sp, "statua: anterior",
        PICTRIX_FACIES_ANTERIOR);
    sp->posterior  = _apparatum(sp, "statua: posterior",
        PICTRIX_FACIES_POSTERIOR);
    sp->ambae      = _apparatum(sp, "statua: bilateralis",
        PICTRIX_FACIES_AMBAE);
    sp->truncus    = pictrix_copiam_creare(pictrix,
        "statua: truncus quadri", PICTRIX_COPIA_PARAMETRORUM, NIHIL,
        (i32)magnitudo(TruncusQuadri), VERUM);
    si (   !sp->pictiones || !sp->propria
        || sp->anterior.ansa == ZEPHYRUM
        || sp->posterior.ansa == ZEPHYRUM
        || sp->ambae.ansa == ZEPHYRUM || sp->truncus.ansa == ZEPHYRUM)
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
    si (!sp || !sp->pictrix)
    {
        redde;
    }
    statua_pictrix_omnes_dimittere(sp);
    pictrix_apparatum_solvere(sp->pictrix, sp->anterior);
    pictrix_apparatum_solvere(sp->pictrix, sp->posterior);
    pictrix_apparatum_solvere(sp->pictrix, sp->ambae);
    pictrix_copiam_solvere(sp->pictrix, sp->truncus);
    sp->pictrix = NIHIL;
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

/* pars una in pictionem */
interior vacuum
_pictionem_componere (
               StatuaPictrix* sp,
         constans Inscriptio* in,
             constans Statua* s,
         constans StatuaPars* pars,
          StereometriaMatrix  proiectio,
          StereometriaMatrix  visio,
                         b32  speculum,
                         b32  illuminatum,
                         i32  locus)
{
    constans StatuaMateria* materia = pars->materia >= ZEPHYRUM
        ? &s->materiae[pars->materia] : NIHIL;
                   Propria* propria  = &sp->propria[locus];
             PictrixPictio* pictio   = &sp->pictiones[locus];

    memset(propria, ZEPHYRUM, magnitudo(*propria));
    memset(pictio, ZEPHYRUM, magnitudo(*pictio));
    memcpy(propria->proiectio, proiectio.e, magnitudo(proiectio.e));
    memcpy(propria->visio, visio.e, magnitudo(visio.e));
    propria->color[0] = propria->color[1] = 1.0f;
    propria->color[2] = propria->color[3] = 1.0f;
    propria->varia[0] = -1.0f;
    propria->varia[1] = illuminatum ? 0.0f : 1.0f;
    pictio->apparatus = speculum ? sp->posterior : sp->anterior;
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
        si (materia->bilateralis)
        {
            pictio->apparatus = sp->ambae;
        }
        si (   materia->textura               >= ZEPHYRUM
            && in->texturae[materia->textura] >= ZEPHYRUM)
        {
            pictio->texturae[0] =
                sp->texturae[in->texturae[materia->textura]].textura;
        }
    }
    pictio->captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio->vertices         = sp->geometriae[in->geometria].vertices;
    pictio->indices          = sp->geometriae[in->geometria].indices;
    pictio->primus           = pars->index_primus;
    pictio->numerus          = pars->indicum;
    pictio->trunci[0]        = sp->truncus;
    pictio->propria          = propria;
    pictio->propria_mensura  = (i32)magnitudo(*propria);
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
    constans StatuaLocata* locata;
          constans Statua* s;
      constans StatuaRete* rete;
      StatuaPictrixNumeri  n;
       StereometriaMatrix  proiectio;
       StereometriaMatrix  visus;
       StereometriaMatrix  basis;
       StereometriaMatrix  m;
       StereometriaVector  lux;
            TruncusQuadri  truncus;
                      s32  inscriptio;
                      i32  k;
                      i32  nodus;
                      i32  j;

    memset(&n, ZEPHYRUM, magnitudo(n));
    si (numeri)
    {
        *numeri = n;
    }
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
    lux             = statua_oculi_lux(oculus);
    truncus.lux[0]  = lux.x;
    truncus.lux[1]  = lux.y;
    truncus.lux[2]  = lux.z;
    truncus.lux[3]  = STATUA_LUX_FUNDI;
    si (!pictrix_copiam_renovare(sp->pictrix, sp->truncus, &truncus,
        (i32)magnitudo(truncus)))
    {
        redde FALSUM;
    }
    visus      = statua_oculi_matrix(oculus);
    proiectio  = stereometria_perspectiva_inversa(
        oculus->campus * STEREOMETRIA_PI / 180.0f,
        (f32)latitudo / (f32)altitudo, oculus->prope);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        locata      = &locatae[k];
        s           = locata->statua;
        inscriptio  = _inscriptionem_quaerere(sp, s);
        si (inscriptio < ZEPHYRUM)
        {
            n.imparatae++;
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
                constans StatuaPars* pars =
                    &s->partes[rete->pars_prima + j];

                si (   locata->sphaerae
                    && statua_sphaera_extra_visum(oculus, latitudo,
                           altitudo, m,
                           &locata->sphaerae[rete->pars_prima + j]))
                {
                    n.praeteritae++;
                    perge;
                }
                si (pars->indicum == ZEPHYRUM)
                {
                    perge;
                }
                si (n.pictiones >= sp->pictionum_maximum)
                {
                    n.nimiae++;
                    perge;
                }
                _pictionem_componere(sp,
                    &sp->inscriptiones[inscriptio], s, pars,
                    stereometria_multiplicare(proiectio, m), m,
                    speculum, oculus->illuminatum, n.pictiones);
                n.pictiones++;
            }
        }
    }
    si (n.pictiones > ZEPHYRUM)
    {
        pictrix_horologium_incipere(sp->pictrix,
            STATUA_PICTRIX_HOROLOGIUM);
        n.pictae = pictrix_pingere(sp->pictrix, sp->pictiones,
            n.pictiones);
        pictrix_horologium_finire(sp->pictrix,
            STATUA_PICTRIX_HOROLOGIUM);
    }
    si (numeri)
    {
        *numeri = n;
    }
    redde VERUM;
}
