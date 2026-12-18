/* pictrix_specimen - machina graphica in fenestra: color qui lente
 * mutatur, statua texturata quae vertitur, et super ea tabula
 * pixelorum cum textu (consilium: project-specs/pictura-gpu-spec.md,
 * gradus I et II).
 *
 * Usus:
 *
 *   pictrix_specimen [-fenestra] [-mollis] [-sine_mora]
 *                    [-altitudo N] [-secundae N] [-imago VIA]
 *                    [-statua VIA]
 *
 * -fenestra      fenestra ordinaria; aliter schirmus totus
 * -mollis        machina programmata, sine charta graphica
 * -sine_mora     schirmum non expectat (mensurae)
 * -altitudo N    pixela tabulae ab imo ad summum (ordinaria DXL)
 * -secundae N    post N secundas finit
 * -imago VIA     quadrum ultimum, ex machina relectum, ut PNG
 * -statua VIA    plagula GLB (ordinaria: fungus probationum); si
 *                legi non potest, sine statua pergit
 *
 * Claves: Esc exit; F plenam visionem commutat.
 * Codex exitus: 0 bene; 1 fractum (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/windows/instrumentum_struere.sh
 * pictrix_specimen */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/pictrix_specimen.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "tabula_pixelorum.h"
#include "imago.h"
#include "imago_png.h"
#include "pictrix.h"
#include "filum.h"
#include "stereometria.h"
#include "statua.h"
#include "statua_glb.h"
#include "provenientia.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALTITUDO_ORDINARIA   540
#define ALTITUDO_MINIMA      64
#define ALTITUDO_MAXIMA      4320
#define MENSURA_PISCINAE     (CCLVI * MXXIV * MXXIV)
#define FENESTRA_LATITUDO    960
#define FENESTRA_ALTITUDO    540
#define COLOR_TEXTUS         RGB(255, 255, 255)
#define COLOR_UMBRAE         RGBA(0, 0, 0, 160)
#define PERLUCIDUM           RGBA(0, 0, 0, 0)
#define STATUA_ORDINARIA     "probationes/fixa/statuae/fungus.glb"
#define VERTEX_OCTETI        XXXII    /* locus, normalis, s t */
#define CAMPUS_VISUS         0.70f    /* radiani, ab imo ad summum */
#define INCLINATIO_VISUS     0.35f
#define HOROLOGIUM_STATUAE   ZEPHYRUM
#define HOROLOGIUM_TABULAE   I

nomen structura {
    constans character* via_imaginis;
    constans character* via_statuae;
                   s64  altitudo;
                   s64  secundae;
                   b32  in_fenestra;
                   b32  mollis;
                   b32  sine_mora;
} Optiones;

nomen structura PropriaStatuae PropriaStatuae;

/* statua et res eius in machina */
nomen structura {
                Statua* statua;     /* NIHIL: sine statua */
          PictrixCopia  vertices;
          PictrixCopia  indices;
          PictrixCopia  lux;        /* truncus quadri */
        PictrixTextura* texturae;   /* ordine texturarum statuae */
      PictrixApparatus  unilateralis;
      PictrixApparatus  bilateralis;
    StereometriaMatrix* matrices;   /* nodorum */
         PictrixPictio* pictiones;
        PropriaStatuae* propria;
                   i32  pictionum_maximum;
                   i32  pictae;     /* quadro ultimo */
} Exemplar;

nomen structura {
            Piscina* piscina;
           Fenestra* fenestra;
            Pictrix* pictrix;
    TabulaPixelorum* tabula;
                i32  quadra;
                f64  ms_operis;     /* sine praesentatione */
                f64  ms_maximum;
                f64  ms_ultimum;
                i32  mutationes;    /* metae magnitudo mutata */
                i32  meta_lata;
                i32  meta_alta;
                f64  ms_finis;      /* tempus quadri ultimi */
                b32  exeundum;
           Exemplar  exemplar;
} Cursus;

externus constans ProvenientiaRelatio provenientia_pictrix_specimen;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: pictrix_specimen [-fenestra] [-mollis] [-sine_mora]\n"
        "                       [-altitudo N] [-secundae N]"
        " [-imago VIA]\n"
        "                       [-statua VIA]\n");
    redde II;
}

interior f64
_nunc_ms (vacuum)
{
    redde (f64)fenestra_tempus_obtinere_pulsus() * 1000.0
        / fenestra_tempus_obtinere_frequentiam();
}

/* color fundi: circuitus lentus, quo motus quadrorum videtur */
interior i32
_color_fundi (
    f64 ms)
{
    i32 gradus  = (i32)(ms / 20.0) % 512u;
    i32 valor   = gradus < 256u ? gradus : 511u - gradus;

    redde RGB(20u + valor / 4u, 40u + valor / 2u, 90u + valor / 2u);
}

interior vacuum
_lineam (
    Cursus* cursus,
       i32  y,
    constans character* textus)
{
    character copia[CC];
          i32 longitudo = (i32)strlen(textus);

    si (longitudo >= (i32)magnitudo(copia))
    {
        longitudo = (i32)magnitudo(copia) - I;
    }
    memcpy(copia, textus, longitudo);
    tabula_pixelorum_pingere_chordam(cursus->tabula, XVI, y,
        chorda_ex_buffer((i8*)copia, longitudo), COLOR_TEXTUS);
}

/* tabula perlucida cum tabella obscura et textu */
interior vacuum
_tabulam_pingere (
    Cursus* cursus)
{
    character linea[CC];
          i32 latitudo;
          i32 altitudo;
          i32 cellula_lata;
          i32 cellula_alta;
          i32 x;
          i32 y;

    tabula_pixelorum_vacare(cursus->tabula, PERLUCIDUM);
    tabula_pixelorum_cellula_textus(&cellula_lata, &cellula_alta);
    per (y = VIII; y < VIII + cellula_alta * VI
        && y < cursus->tabula->altitudo; y++)
    {
        per (x = VIII; x < VIII + cellula_lata * LVIII
            && x < cursus->tabula->latitudo; x++)
        {
            cursus->tabula->pixela[y * cursus->tabula->latitudo + x]
                = COLOR_UMBRAE;
        }
    }
    pictrix_magnitudo(cursus->pictrix, &latitudo, &altitudo);
    si (latitudo != cursus->meta_lata || altitudo != cursus->meta_alta)
    {
        cursus->mutationes++;
        cursus->meta_lata = latitudo;
        cursus->meta_alta = altitudo;
    }
    _lineam(cursus, XVI, "pictrix: Direct3D XI in fenestra");
    sprintf(linea, "meta %u x %u, tabula %u x %u%s",
        (insignatus integer)latitudo, (insignatus integer)altitudo,
        (insignatus integer)cursus->tabula->latitudo,
        (insignatus integer)cursus->tabula->altitudo,
        pictrix_vigilat(cursus->pictrix) ? ", vigil adest" : "");
    _lineam(cursus, XVI + cellula_alta, linea);
    sprintf(linea, "quadrum %u, opus %.2f ms",
        (insignatus integer)cursus->quadra, cursus->ms_ultimum);
    _lineam(cursus, XVI + cellula_alta * II, linea);
    sprintf(linea, "statua: %u pictiones, machina %.2f ms;"
        " tabula %.2f ms",
        (insignatus integer)cursus->exemplar.pictae,
        pictrix_horologium_ms(cursus->pictrix, HOROLOGIUM_STATUAE),
        pictrix_horologium_ms(cursus->pictrix, HOROLOGIUM_TABULAE));
    _lineam(cursus, XVI + cellula_alta * III, linea);
    _lineam(cursus, XVI + cellula_alta * IV,
        "Esc exit, F plenam visionem commutat");
}

interior vacuum
_eventa_tractare (
    Cursus* cursus)
{
    Eventus e;

    dum (fenestra_obtinere_eventus(cursus->fenestra, &e))
    {
        si (e.genus == EVENTUS_MUTARE_MAGNITUDINEM)
        {
            (vacuum)tabula_pixelorum_ad_fenestram(cursus->tabula,
                cursus->piscina,
                e.datum.mutare_magnitudinem.latitudo,
                e.datum.mutare_magnitudinem.altitudo);
            perge;
        }
        si (e.genus == EVENTUS_CLAUDERE)
        {
            cursus->exeundum = VERUM;
            perge;
        }
        si (e.genus != EVENTUS_CLAVIS_DEPRESSUS)
        {
            perge;
        }
        si ((i32)e.datum.clavis.codex == EVENTUS_CODEX_EFFUGIUM)
        {
            cursus->exeundum = VERUM;
        }
        alioquin si ((i32)e.datum.clavis.codex
                     == EVENTUS_CODEX_LITTERAE + ('F' - 'A'))
        {
            fenestra_commutare_plenam_visionem(cursus->fenestra);
        }
    }
}


/* ==================================================
 * Exemplar: statua una per interfaciem machinae (gradus II)
 * ================================================== */

/* b0, truncus quadri: directio AD lucem in spatio visus */
nomen structura {
    f32 lux[IV];
} TruncusQuadri;

/* b3, propria pictionis */
structura PropriaStatuae {
    f32 proiectio[XVI];     /* locus statuae -> spatium machinae */
    f32 visio[XVI];         /* locus statuae -> spatium visus */
    f32 color[IV];
    f32 varia[IV];          /* limen alpha, emissiva */
};

hic_manens constans character* constans FONS_STATUAE =
    "cbuffer Quadrum : register(b0) { float4 lux; };\n"
    "cbuffer Propria : register(b3) {\n"
    "    float4x4 proiectio; float4x4 visio;\n"
    "    float4 color; float4 varia; };\n"
    "Texture2D imago : register(t0);\n"
    "SamplerState captor : register(s0);\n"
    "struct Vertex { float4 locus : SV_Position;\n"
    "    float3 normalis : NORMAL; float2 uv : TEXCOORD; };\n"
    "Vertex vertices(float3 locus : ATTR0, float3 normalis : ATTR1,\n"
    "    float2 uv : ATTR2) {\n"
    "    Vertex v;\n"
    "    v.locus = mul(proiectio, float4(locus, 1.0));\n"
    "    v.normalis = mul((float3x3)visio, normalis);\n"
    "    v.uv = uv; return v; }\n"
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float4 c = imago.Sample(captor, v.uv) * color;\n"
    "    clip(c.a - varia.x);\n"
    "    float l = 0.35 + 0.65 * saturate(\n"
    "        dot(normalize(v.normalis), lux.xyz));\n"
    "    if (varia.y > 0.5) l = 1.0;\n"
    "    return float4(c.rgb * l, 1.0); }\n";

interior vacuum
_exemplar_solvere (
    Cursus* cursus)
{
    Exemplar* e = &cursus->exemplar;
         i32  k;

    si (!e->statua)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < e->statua->texturarum; k++)
    {
        pictrix_texturam_solvere(cursus->pictrix, e->texturae[k]);
    }
    pictrix_copiam_solvere(cursus->pictrix, e->vertices);
    pictrix_copiam_solvere(cursus->pictrix, e->indices);
    pictrix_copiam_solvere(cursus->pictrix, e->lux);
    pictrix_apparatum_solvere(cursus->pictrix, e->unilateralis);
    pictrix_apparatum_solvere(cursus->pictrix, e->bilateralis);
    e->statua = NIHIL;
}

interior PictrixApparatus
_exemplaris_apparatus (
                Cursus* cursus,
    constans character* titulus,
                   i32  facies)
{
    PictrixApparatusDescriptio d;

    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus              = titulus;
    d.fons                 = FONS_STATUAE;
    d.attributa[0].forma   = PICTRIX_FORMA_F32_III;
    d.attributa[1].forma   = PICTRIX_FORMA_F32_III;
    d.attributa[1].offset  = XII;
    d.attributa[2].forma   = PICTRIX_FORMA_F32_II;
    d.attributa[2].offset  = XXIV;
    d.attributorum         = III;
    d.gressus              = VERTEX_OCTETI;
    d.profunditas          = PICTRIX_PROFUNDITAS_PROBAT_SCRIBIT;
    d.facies               = facies;
    redde pictrix_apparatum_creare(cursus->pictrix, &d);
}

/* statuam legere et res machinae eius semel creare. FALSUM: causa
 * iam dicta, programma sine statua pergit */
interior b32
_exemplar_parare (
                Cursus* cursus,
    constans character* via)
{
    TruncusQuadri  truncus;
    StatuaFructus  fructus;
         Exemplar* e = &cursus->exemplar;
           Statua* s;
           chorda  octeti;
              f32* vertices;
              i32  k;

    octeti = filum_legere_totum(via, cursus->piscina);
    si (octeti.mensura == ZEPHYRUM)
    {
        fprintf(stderr, "pictrix_specimen: statua '%s' legi non"
            " potest; sine statua pergo\n", via);
        redde FALSUM;
    }
    fructus = statua_glb_legere(octeti, cursus->piscina);
    si (!fructus.successus || !fructus.statua)
    {
        fprintf(stderr, "pictrix_specimen: statua '%s': %.*s\n", via,
            (integer)fructus.error.mensura,
            (constans character*)fructus.error.datum);
        redde FALSUM;
    }
    s = fructus.statua;
    per (k = ZEPHYRUM; k < s->nodorum; k++)
    {
        si (s->nodi[k].rete >= 0)
        {
            e->pictionum_maximum += s->retia[s->nodi[k].rete].partium;
        }
    }
    vertices = (f32*)piscina_allocare_ordinatum(cursus->piscina,
        (memoriae_index)(s->verticum + I) * VERTEX_OCTETI, VIII);
    e->texturae = (PictrixTextura*)piscina_allocare_ordinatum(
        cursus->piscina, (memoriae_index)(s->texturarum + I)
            * magnitudo(PictrixTextura), VIII);
    e->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
        cursus->piscina, (memoriae_index)(s->nodorum + I)
            * magnitudo(StereometriaMatrix), VIII);
    e->pictiones = (PictrixPictio*)piscina_allocare_ordinatum(
        cursus->piscina, (memoriae_index)(e->pictionum_maximum + I)
            * magnitudo(PictrixPictio), VIII);
    e->propria = (PropriaStatuae*)piscina_allocare_ordinatum(
        cursus->piscina, (memoriae_index)(e->pictionum_maximum + I)
            * magnitudo(PropriaStatuae), VIII);
    si (   !vertices || !e->texturae || !e->matrices || !e->pictiones
        || !e->propria || s->verticum == ZEPHYRUM
        || s->indicum == ZEPHYRUM)
    {
        fprintf(stderr, "pictrix_specimen: statua '%s' vacua aut"
            " memoria deest\n", via);
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        memcpy(vertices + k * VIII, s->positiones + k * III,
            III * magnitudo(f32));
        memcpy(vertices + k * VIII + III, s->normales + k * III,
            III * magnitudo(f32));
        memcpy(vertices + k * VIII + VI, s->coordinatae + k * II,
            II * magnitudo(f32));
    }
    /* lux a sinistra superiore, ante statuam; longitudo I */
    memset(&truncus, ZEPHYRUM, magnitudo(truncus));
    truncus.lux[0]  = -0.40f;
    truncus.lux[1]  = 0.70f;
    truncus.lux[2]  = 0.59f;
    e->statua       = s;
    e->vertices = pictrix_copiam_creare(cursus->pictrix,
        "statua: vertices", PICTRIX_COPIA_VERTICUM, vertices,
        s->verticum * VERTEX_OCTETI, FALSUM);
    e->indices = pictrix_copiam_creare(cursus->pictrix,
        "statua: indices", PICTRIX_COPIA_INDICUM, s->indices,
        s->indicum * (i32)magnitudo(i32), FALSUM);
    e->lux = pictrix_copiam_creare(cursus->pictrix,
        "truncus quadri", PICTRIX_COPIA_PARAMETRORUM, &truncus,
        (i32)magnitudo(truncus), FALSUM);
    e->unilateralis = _exemplaris_apparatus(cursus,
        "statua: unilateralis", PICTRIX_FACIES_ANTERIOR);
    e->bilateralis = _exemplaris_apparatus(cursus,
        "statua: bilateralis", PICTRIX_FACIES_AMBAE);
    per (k = ZEPHYRUM; k < s->texturarum; k++)
    {
        e->texturae[k] = pictrix_texturam_creare(cursus->pictrix,
            "statua: textura", s->texturae[k].latitudo,
            s->texturae[k].altitudo, PICTRIX_TEXTURA_RGBA8, VERUM,
            (constans i32*)(constans vacuum*)s->texturae[k].pixela);
    }
    si (pictrix_errores(cursus->pictrix) > ZEPHYRUM)
    {
        fprintf(stderr, "pictrix_specimen: statua '%s': %s\n", via,
            pictrix_error_ultimus(cursus->pictrix));
        _exemplar_solvere(cursus);
        redde FALSUM;
    }
    redde VERUM;
}

/* pictiones quadri huius ex statua componere et machinae dare:
 * statua circa axem suum lente vertitur */
interior vacuum
_exemplar_pingere (
    Cursus* cursus,
       f64  ms)
{
    StereometriaMatrix  proiectio;
    StereometriaMatrix  visus;
              Exemplar* e       = &cursus->exemplar;
                Statua* s       = e->statua;
                   f32  tempus  = (f32)(ms / 1000.0);
                   f32  radius;
                   f32  distantia;
                   i32  latitudo;
                   i32  altitudo;
                   i32  numerus = ZEPHYRUM;
                   i32  k;
                   i32  q;

    si (!s)
    {
        redde;
    }
    pictrix_magnitudo(cursus->pictrix, &latitudo, &altitudo);
    radius     = s->radius > 0.001f ? s->radius : 1.0f;
    distantia  = radius * 3.3f;
    proiectio  = stereometria_perspectiva(CAMPUS_VISUS,
        (f32)latitudo / (f32)altitudo, distantia - radius * 1.6f,
        distantia + radius * 1.6f);
    /* PROFUNDITAS INVERSA (regula VII): stereometria prope in -w,
     * procul in +w ponit; machina prope in w, procul in 0 vult */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        proiectio.e[k * IV + II] = 0.5f * (proiectio.e[k * IV + III]
            - proiectio.e[k * IV + II]);
    }
    visus = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(0.0f, 0.0f,
            -distantia)),
        stereometria_multiplicare(
            stereometria_rotatio_x(INCLINATIO_VISUS),
            stereometria_multiplicare(
                stereometria_rotatio_y(tempus * 0.6f),
                stereometria_translatio(stereometria_vector(
                    -s->centrum.x, -s->centrum.y, -s->centrum.z)))));
    statua_positura(s, s->cyclorum > ZEPHYRUM ? 0 : -1, tempus,
        e->matrices);
    per (k = ZEPHYRUM; k < s->nodorum; k++)
    {
        constans StatuaRete* rete;
         StereometriaMatrix  visio;
         StereometriaMatrix  tota;

        si (s->nodi[k].rete < 0)
        {
            perge;
        }
        rete   = &s->retia[s->nodi[k].rete];
        visio  = stereometria_multiplicare(visus, e->matrices[k]);
        tota   = stereometria_multiplicare(proiectio, visio);
        per (q = ZEPHYRUM; q < rete->partium; q++)
        {
               constans StatuaPars* pars =
                   &s->partes[rete->pars_prima + q];
            constans StatuaMateria* materia = pars->materia >= 0
                ? &s->materiae[pars->materia] : NIHIL;
                    PropriaStatuae* propria  = &e->propria[numerus];
                     PictrixPictio* pictio   = &e->pictiones[numerus];

            memset(propria, ZEPHYRUM, magnitudo(*propria));
            memset(pictio, ZEPHYRUM, magnitudo(*pictio));
            memcpy(propria->proiectio, tota.e, magnitudo(tota.e));
            memcpy(propria->visio, visio.e, magnitudo(visio.e));
            propria->color[0]    = propria->color[1] = 1.0f;
            propria->color[2]    = propria->color[3] = 1.0f;
            propria->varia[0]    = -1.0f;
            pictio->apparatus    = e->unilateralis;
            pictio->captores[0]  = PICTRIX_CAPTOR_LINEARIS;
            si (materia)
            {
                memcpy(propria->color, materia->color,
                    magnitudo(propria->color));
                propria->varia[0] = materia->limen_alpha;
                propria->varia[1] = materia->emissiva ? 1.0f : 0.0f;
                si (materia->bilateralis)
                {
                    pictio->apparatus = e->bilateralis;
                }
                si (materia->repetit_s || materia->repetit_t)
                {
                    pictio->captores[0] =
                        PICTRIX_CAPTOR_LINEARIS_REPETENS;
                }
                si (materia->textura >= 0)
                {
                    pictio->texturae[0] =
                        e->texturae[materia->textura];
                }
            }
            pictio->vertices         = e->vertices;
            pictio->indices          = e->indices;
            pictio->primus           = pars->index_primus;
            pictio->numerus          = pars->indicum;
            pictio->trunci[0]        = e->lux;
            pictio->propria          = propria;
            pictio->propria_mensura  = (i32)magnitudo(*propria);
            numerus++;
        }
    }
    pictrix_horologium_incipere(cursus->pictrix, HOROLOGIUM_STATUAE);
    e->pictae = pictrix_pingere(cursus->pictrix, e->pictiones,
        numerus);
    pictrix_horologium_finire(cursus->pictrix, HOROLOGIUM_STATUAE);
}

/* quadrum totum praeter praesentationem: fundus, statua, tabula */
interior b32
_quadrum_pingere (
    Cursus* cursus,
       f64  ms)
{
    si (!pictrix_quadrum_incipere(cursus->pictrix, _color_fundi(ms)))
    {
        redde FALSUM;
    }
    _exemplar_pingere(cursus, ms);
    _tabulam_pingere(cursus);
    pictrix_horologium_incipere(cursus->pictrix, HOROLOGIUM_TABULAE);
    (vacuum)pictrix_tabulam_pingere(cursus->pictrix, cursus->tabula,
        VERUM);
    pictrix_horologium_finire(cursus->pictrix, HOROLOGIUM_TABULAE);
    redde VERUM;
}

/* quadrum ultimum ex machina relectum, ut PNG */
interior b32
_imaginem_scribere (
                Cursus* cursus,
    constans character* via)
{
    Imago imago;
      i32 latitudo;
      i32 altitudo;
      i32 capacitas;

    pictrix_magnitudo(cursus->pictrix, &latitudo, &altitudo);
    capacitas = latitudo * altitudo;
    memset(&imago, ZEPHYRUM, magnitudo(imago));
    imago.pixela = (i8*)piscina_allocare_ordinatum(cursus->piscina,
        (memoriae_index)capacitas * magnitudo(i32), VIII);
    si (   !imago.pixela
        || !_quadrum_pingere(cursus, cursus->ms_finis)
        || !pictrix_quadrum_legere(cursus->pictrix,
            (i32*)(vacuum*)imago.pixela, capacitas, &latitudo,
            &altitudo))
    {
        redde FALSUM;
    }
    imago.latitudo = latitudo;
    imago.altitudo = altitudo;
    redde imago_png_scribere(&imago, via, cursus->piscina).successus;
}

interior b32
_currere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones pictricis;
                     f64 initium;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "pictrix_specimen";
    configuratio.latitudo  = FENESTRA_LATITUDO;
    configuratio.altitudo  = FENESTRA_ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_CENTRATA;
    si (!optiones->in_fenestra)
    {
        configuratio.vexilla |= FENESTRA_PLENA_VISIO;
    }
    cursus->fenestra = fenestra_creare(cursus->piscina, &configuratio);
    si (!cursus->fenestra)
    {
        fprintf(stderr, "pictrix_specimen: fenestra aperiri non"
            " potest\n");
        redde FALSUM;
    }
    fenestra_perscrutari_eventus(cursus->fenestra);
    cursus->tabula = fenestra_creare_tabulam_pixelorum(cursus->piscina,
        cursus->fenestra, (i32)optiones->altitudo);
    memset(&pictricis, ZEPHYRUM, magnitudo(pictricis));
    pictricis.mollis     = optiones->mollis;
    pictricis.vigil      = VERUM;
    pictricis.sine_mora  = optiones->sine_mora;
    cursus->pictrix = pictrix_creare(cursus->piscina, cursus->fenestra,
        &pictricis);
    si (!cursus->tabula || !cursus->pictrix)
    {
        fprintf(stderr, "pictrix_specimen: %s\n", cursus->tabula
            ? "machina graphica hic non adest"
            : "tabula pixelorum deest");
        fenestra_destruere(cursus->fenestra);
        redde FALSUM;
    }
    (vacuum)_exemplar_parare(cursus, optiones->via_statuae);
    fenestra_focus(cursus->fenestra);
    initium = _nunc_ms();
    dum (!cursus->exeundum)
    {
        f64 nunc = _nunc_ms();
        f64 opus;

        si (   optiones->secundae > ZEPHYRUM
            && nunc - initium >= (f64)optiones->secundae * 1000.0)
        {
            frange;
        }
        fenestra_perscrutari_eventus(cursus->fenestra);
        _eventa_tractare(cursus);
        cursus->ms_finis = nunc - initium;
        si (!_quadrum_pingere(cursus, cursus->ms_finis))
        {
            /* fenestra minuta: nihil pingendum */
            fenestra_dormire(16000);
            perge;
        }
        opus                = _nunc_ms() - nunc;
        cursus->ms_ultimum  = opus;
        cursus->ms_operis   += opus;
        cursus->ms_maximum  = opus > cursus->ms_maximum
            ? opus : cursus->ms_maximum;
        cursus->quadra++;
        si (!pictrix_praesentare(cursus->pictrix))
        {
            fprintf(stderr, "pictrix_specimen: praesentatio"
                " fracta\n");
            frange;
        }
    }
    imprimere("pictrix_specimen: finis: quadra %u in %.1f s"
        " (%.1f per secundam), opus medium %.2f ms, maximum"
        " %.2f ms\n",
        (insignatus integer)cursus->quadra,
        (_nunc_ms() - initium) / 1000.0,
        (f64)cursus->quadra * 1000.0 / (_nunc_ms() - initium + 0.001),
        cursus->quadra > ZEPHYRUM
            ? cursus->ms_operis / (f64)cursus->quadra : 0.0,
        cursus->ms_maximum);
    redde VERUM;
}

/* numerus positivus intra fines; aliter FALSUM */
interior b32
_numerum_legere (
    constans character* textus,
                   s64  minimum,
                   s64  maximum,
                   s64* valor)
{
    character* finis;

    *valor = (s64)strtol(textus, &finis, X);
    redde finis != textus && *finis == '\0' && *valor >= minimum
        && *valor <= maximum;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  optiones)
{
    integer k;

    memset(optiones, ZEPHYRUM, magnitudo(*optiones));
    optiones->altitudo     = ALTITUDO_ORDINARIA;
    optiones->via_statuae  = STATUA_ORDINARIA;
    per (k = I; k < argc; k++)
    {
        constans character* valor  = k + I < argc ? argv[k + I] : NIHIL;
                       b32  bene   = FALSUM;

        si (strcmp(argv[k], "-fenestra") == ZEPHYRUM)
        {
            optiones->in_fenestra = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-mollis") == ZEPHYRUM)
        {
            optiones->mollis = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine_mora") == ZEPHYRUM)
        {
            optiones->sine_mora = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-altitudo") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ALTITUDO_MINIMA,
                ALTITUDO_MAXIMA, &optiones->altitudo);
        }
        alioquin si (strcmp(argv[k], "-secundae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->secundae);
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            optiones->via_imaginis  = valor;
            bene                    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-statua") == ZEPHYRUM)
        {
            optiones->via_statuae  = valor;
            bene                   = VERUM;
        }
        si (!bene)
        {
            redde FALSUM;
        }
        k++;
    }
    redde VERUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    character monitum[CCLVI];
     Optiones optiones;
       Cursus cursus;
          b32 bene;
          i32 monita;
          i32 errores;
          i32 viva;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_pictrix_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &optiones))
    {
        redde usum_imprimere();
    }
    memset(&cursus, ZEPHYRUM, magnitudo(cursus));
    cursus.piscina = piscina_generare_dynamicum("pictrix_specimen",
        MENSURA_PISCINAE);
    si (!cursus.piscina)
    {
        fprintf(stderr, "pictrix_specimen: memoria deest\n");
        redde I;
    }
    bene = _currere(&cursus, &optiones);
    si (!bene)
    {
        piscina_destruere(cursus.piscina);
        redde I;
    }
    si (   optiones.via_imaginis
        && !_imaginem_scribere(&cursus, optiones.via_imaginis))
    {
        fprintf(stderr, "pictrix_specimen: imago '%s' scribi non"
            " potest\n", optiones.via_imaginis);
        bene = FALSUM;
    }
    _exemplar_solvere(&cursus);
    errores = pictrix_errores(cursus.pictrix);
    si (errores > ZEPHYRUM)
    {
        fprintf(stderr, "pictrix_specimen: error usus: %s\n",
            pictrix_error_ultimus(cursus.pictrix));
    }
    monita = pictrix_monita(cursus.pictrix);
    si (pictrix_monitum_legere(cursus.pictrix, ZEPHYRUM, monitum,
        (i32)magnitudo(monitum)) > ZEPHYRUM)
    {
        fprintf(stderr, "pictrix_specimen: vigil: %s\n", monitum);
    }
    viva = pictrix_destruere(cursus.pictrix);
    fenestra_destruere(cursus.fenestra);
    imprimere("pictrix_specimen: monita vigilis %u, errores usus %u,"
        " res vivae %u, meta %u x %u, mutationes %u\n",
        (insignatus integer)monita, (insignatus integer)errores,
        (insignatus integer)viva,
        (insignatus integer)cursus.meta_lata,
        (insignatus integer)cursus.meta_alta,
        (insignatus integer)cursus.mutationes);
    piscina_destruere(cursus.piscina);
    redde bene && monita == ZEPHYRUM && errores == ZEPHYRUM
        && viva == ZEPHYRUM ? ZEPHYRUM : I;
}
