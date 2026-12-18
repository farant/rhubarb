/* pictrix_ordo.c - ordo transituum quadri. Vide pictrix_ordo.h et
 * lib/pictrix_ordo.worklog.md. */
#include "pictrix_ordo.h"
#include <string.h>

#define META_NULLA     (-I)
#define META_FENESTRA  (-II)

nomen structura {
         character titulus[PICTRIX_ORDO_TITULUS_MAXIMUS];
               i32 forma;
    PictrixTextura textura;
               i32 latitudo_fixa;  /* ZEPHYRUM: picturae */
               i32 altitudo_fixa;
               b32 scripta;        /* hoc quadro */
} Meta;

nomen structura {
                  character  titulus[PICTRIX_ORDO_TITULUS_MAXIMUS];
                        s32  legit[PICTRIX_ORDO_LECTAE_MAXIMAE];
                        s32  color;
                        s32  profunditas;
                        b32  colorem_purgat;
                        f32  purgatio[IV];
                        b32  profunditatem_purgat;
    PictrixTransitusFunctio  functio;
                     vacuum* contextus;
                        b32  activus;
                        b32  cucurrit;      /* quadro ultimo */
} Transitus;

structura PictrixOrdo {
             Pictrix* pictrix;
                 i32  horologium_primum;
                Meta  metae[PICTRIX_ORDO_METAE_MAXIMAE];
                 i32  metarum;
           Transitus  transitus[PICTRIX_ORDO_TRANSITUS_MAXIMI];
                 i32  transituum;
                 i32  latitudo;
                 i32  altitudo;
                 s32  monstrata;    /* index metae aut META_NULLA */
    PictrixApparatus  monstrator;
                 i32  cursus;
};

/* modus.x: 0 color ut est, 1 lux linearis in colores schirmi, 2
 * profunditas inversa ut cinereum */
nomen structura {
    f32 modus[IV];
} Monstratio;

/* FONS HLSL donec lingua umbratorum nostra adsit (gradus VI).
 * Triangulum unum totum visum tegit; sine verticibus. */
hic_manens constans character* constans FONS_MONSTRATORIS =
    "cbuffer Propria : register(b3) { float4 modus; };\n"
    "Texture2D imago : register(t0);\n"
    "SamplerState captor : register(s0);\n"
    "struct Vertex { float4 locus : SV_Position;\n"
    "    float2 uv : TEXCOORD; };\n"
    "Vertex vertices(uint index : SV_VertexID) {\n"
    "    Vertex v;\n"
    "    v.uv = float2((index << 1) & 2, index & 2);\n"
    "    v.locus = float4(v.uv.x * 2.0 - 1.0, 1.0 - v.uv.y * 2.0,\n"
    "        0.0, 1.0);\n"
    "    return v; }\n"
    "float3 in_schirmum(float3 c) {\n"
    "    c = saturate(c);\n"
    "    return lerp(c * 12.92,\n"
    "        1.055 * pow(max(c, 0.0001), 1.0 / 2.4) - 0.055,\n"
    "        step(0.0031308, c)); }\n"
    "float4 pixela(Vertex v) : SV_Target {\n"
    "    float4 c = imago.SampleLevel(captor, v.uv, 0.0);\n"
    "    if (modus.x > 1.5) {\n"
    "        float g = pow(saturate(c.r), 0.35);\n"
    "        return float4(g, g, g, 1.0); }\n"
    "    if (modus.x > 0.5) {\n"
    "        return float4(in_schirmum(c.rgb), 1.0); }\n"
    "    return float4(c.rgb, 1.0); }\n";

interior b32
_titulus_valet (
    constans character* titulus)
{
    memoriae_index longitudo;

    si (!titulus)
    {
        redde FALSUM;
    }
    longitudo = strlen(titulus);
    redde longitudo > ZEPHYRUM
        && longitudo < PICTRIX_ORDO_TITULUS_MAXIMUS;
}

/* index metae; META_NULLA si ignota */
interior s32
_metam_quaerere (
    constans PictrixOrdo* ordo,
      constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; titulus && k < ordo->metarum; k++)
    {
        si (strcmp(ordo->metae[k].titulus, titulus) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde META_NULLA;
}

interior s32
_transitum_quaerere (
    constans PictrixOrdo* ordo,
      constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; titulus && k < ordo->transituum; k++)
    {
        si (strcmp(ordo->transitus[k].titulus, titulus) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

PictrixOrdo*
pictrix_ordo_creare (
    Piscina* piscina,
    Pictrix* pictrix,
        i32  horologium_primum)
{
    PictrixApparatusDescriptio  d;
                   PictrixOrdo* ordo;

    si (   !piscina || !pictrix
        || horologium_primum + PICTRIX_ORDO_TRANSITUS_MAXIMI + I
            > PICTRIX_HOROLOGIA)
    {
        redde NIHIL;
    }
    ordo = (PictrixOrdo*)piscina_allocare_ordinatum(piscina,
        magnitudo(PictrixOrdo), VIII);
    si (!ordo)
    {
        redde NIHIL;
    }
    memset(ordo, ZEPHYRUM, magnitudo(PictrixOrdo));
    ordo->pictrix            = pictrix;
    ordo->horologium_primum  = horologium_primum;
    ordo->monstrata          = META_NULLA;
    memset(&d, ZEPHYRUM, magnitudo(d));
    d.titulus         = "pictrix_ordo: monstrator";
    d.fons            = FONS_MONSTRATORIS;
    d.facies          = PICTRIX_FACIES_AMBAE;
    ordo->monstrator  = pictrix_apparatum_creare(pictrix, &d);
    si (ordo->monstrator.ansa == ZEPHYRUM)
    {
        redde NIHIL;
    }
    redde ordo;
}

interior vacuum
_metas_solvere (
    PictrixOrdo* ordo)
{
    i32 k;

    per (k = ZEPHYRUM; k < ordo->metarum; k++)
    {
        pictrix_texturam_solvere(ordo->pictrix,
            ordo->metae[k].textura);
        ordo->metae[k].textura.ansa  = ZEPHYRUM;
        ordo->metae[k].scripta       = FALSUM;
    }
    ordo->latitudo = ZEPHYRUM;
    ordo->altitudo = ZEPHYRUM;
}

vacuum
pictrix_ordo_destruere (
    PictrixOrdo* ordo)
{
    si (!ordo || !ordo->pictrix)
    {
        redde;
    }
    _metas_solvere(ordo);
    pictrix_apparatum_solvere(ordo->pictrix, ordo->monstrator);
    memset(ordo, ZEPHYRUM, magnitudo(PictrixOrdo));
}

interior b32
_metam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma,
                   i32  latitudo,
                   i32  altitudo)
{
    Meta* m;

    si (   !ordo || !ordo->pictrix || !_titulus_valet(titulus)
        || strcmp(titulus, PICTRIX_ORDO_FENESTRA) == ZEPHYRUM
        || ordo->metarum >= PICTRIX_ORDO_METAE_MAXIMAE
        || _metam_quaerere(ordo, titulus) != META_NULLA
        || (   forma != PICTRIX_META_RGBA8
            && forma != PICTRIX_META_RGBA16F
            && forma != PICTRIX_META_PROFUNDITAS))
    {
        redde FALSUM;
    }
    m = &ordo->metae[ordo->metarum++];
    memset(m, ZEPHYRUM, magnitudo(Meta));
    strcpy(m->titulus, titulus);
    m->forma          = forma;
    m->latitudo_fixa  = latitudo;
    m->altitudo_fixa  = altitudo;
    /* metae magnitudine sequenti creantur */
    si (ordo->latitudo != ZEPHYRUM)
    {
        _metas_solvere(ordo);
    }
    redde VERUM;
}

b32
pictrix_ordo_metam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma)
{
    redde _metam_declarare(ordo, titulus, forma, ZEPHYRUM, ZEPHYRUM);
}

b32
pictrix_ordo_metam_fixam_declarare (
           PictrixOrdo* ordo,
    constans character* titulus,
                   i32  forma,
                   i32  latitudo,
                   i32  altitudo)
{
    redde latitudo != ZEPHYRUM && altitudo != ZEPHYRUM
        && _metam_declarare(ordo, titulus, forma, latitudo, altitudo);
}

/* nomen metae scriptae in indicem; FALSUM si prava. profunda: locus
 * profunditatis (forma profunditatis poscitur, fenestra negatur) */
interior b32
_scriptam_solvere (
    constans PictrixOrdo* ordo,
      constans character* titulus,
                     b32  profunda,
                     s32* index)
{
    *index = META_NULLA;
    si (!titulus)
    {
        redde VERUM;
    }
    si (strcmp(titulus, PICTRIX_ORDO_FENESTRA) == ZEPHYRUM)
    {
        *index = META_FENESTRA;
        redde !profunda;
    }
    *index = _metam_quaerere(ordo, titulus);
    si (*index == META_NULLA)
    {
        redde FALSUM;
    }
    redde (ordo->metae[*index].forma == PICTRIX_META_PROFUNDITAS)
        == (profunda ? VERUM : FALSUM);
}

b32
pictrix_ordo_transitum_addere (
                           PictrixOrdo* ordo,
    constans PictrixTransitusDescriptio* d)
{
    Transitus t;
          i32 k;

    si (   !ordo || !ordo->pictrix || !d || !d->functio
        || !_titulus_valet(d->titulus)
        || ordo->transituum >= PICTRIX_ORDO_TRANSITUS_MAXIMI
        || _transitum_quaerere(ordo, d->titulus) >= 0)
    {
        redde FALSUM;
    }
    memset(&t, ZEPHYRUM, magnitudo(t));
    strcpy(t.titulus, d->titulus);
    si (   !_scriptam_solvere(ordo, d->color, FALSUM, &t.color)
        || !_scriptam_solvere(ordo, d->profunditas, VERUM,
            &t.profunditas)
        || (t.color == META_NULLA && t.profunditas == META_NULLA)
        || (t.color == META_FENESTRA && t.profunditas != META_NULLA)
        || (   t.color >= 0 && t.profunditas >= 0
            && (   ordo->metae[t.color].latitudo_fixa
                    != ordo->metae[t.profunditas].latitudo_fixa
                || ordo->metae[t.color].altitudo_fixa
                    != ordo->metae[t.profunditas].altitudo_fixa)))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < PICTRIX_ORDO_LECTAE_MAXIMAE; k++)
    {
        t.legit[k] = META_NULLA;
        si (!d->legit[k])
        {
            perge;
        }
        t.legit[k] = _metam_quaerere(ordo, d->legit[k]);
        si (   t.legit[k] == META_NULLA || t.legit[k] == t.color
            || t.legit[k] == t.profunditas)
        {
            redde FALSUM;
        }
    }
    t.colorem_purgat        = d->colorem_purgat;
    t.profunditatem_purgat  = d->profunditatem_purgat;
    memcpy(t.purgatio, d->purgatio, magnitudo(t.purgatio));
    t.functio                            = d->functio;
    t.contextus                          = d->contextus;
    t.activus                            = VERUM;
    ordo->transitus[ordo->transituum++]  = t;
    redde VERUM;
}

/* metas ad magnitudinem aptare; FALSUM si creari non possunt */
interior b32
_metas_aptare (
    PictrixOrdo* ordo,
            i32  latitudo,
            i32  altitudo)
{
    i32 k;

    si (ordo->latitudo == latitudo && ordo->altitudo == altitudo)
    {
        redde VERUM;
    }
    _metas_solvere(ordo);
    per (k = ZEPHYRUM; k < ordo->metarum; k++)
    {
        ordo->metae[k].textura = pictrix_metam_creare(ordo->pictrix,
            ordo->metae[k].titulus,
            ordo->metae[k].latitudo_fixa ? ordo->metae[k].latitudo_fixa
                : latitudo,
            ordo->metae[k].altitudo_fixa ? ordo->metae[k].altitudo_fixa
                : altitudo,
            ordo->metae[k].forma);
        si (ordo->metae[k].textura.ansa == ZEPHYRUM)
        {
            _metas_solvere(ordo);
            redde FALSUM;
        }
    }
    ordo->latitudo = latitudo;
    ordo->altitudo = altitudo;
    redde VERUM;
}

hic_manens constans f32 PURGATIO_NULLA[IV] = {
    0.0f, 0.0f, 0.0f, 0.0f
};

/* metam nondum scriptam vacuam facere: nihil ex quadro priore */
interior vacuum
_metam_vacuare (
    PictrixOrdo* ordo,
            s32  index)
{
              PictrixTextura  nulla;
                        Meta* m;

    si (index < 0 || ordo->metae[index].scripta)
    {
        redde;
    }
    m           = &ordo->metae[index];
    nulla.ansa  = ZEPHYRUM;
    si (m->forma == PICTRIX_META_PROFUNDITAS)
    {
        (vacuum)pictrix_metam_ponere(ordo->pictrix, nulla, m->textura,
            NIHIL, VERUM);
    }
    alioquin
    {
        (vacuum)pictrix_metam_ponere(ordo->pictrix, m->textura, nulla,
            PURGATIO_NULLA, FALSUM);
    }
    m->scripta = VERUM;
}

interior vacuum
_transitum_currere (
          PictrixOrdo* ordo,
                  i32  index,
                  i32  x,
                  i32  y,
      constans vacuum* quadrum)
{
           Transitus* t = &ordo->transitus[index];
    PictrixTransitus  status;
      PictrixTextura  color;
      PictrixTextura  profunditas;
                 s32  scripta;
                 b32  colorem_purgat;
                 b32  profunditatem_purgat;
                 i32  k;

    memset(&status, ZEPHYRUM, magnitudo(status));
    per (k = ZEPHYRUM; k < PICTRIX_ORDO_LECTAE_MAXIMAE; k++)
    {
        si (t->legit[k] >= 0)
        {
            _metam_vacuare(ordo, t->legit[k]);
            status.lectae[k] = ordo->metae[t->legit[k]].textura;
        }
    }
    color.ansa            = ZEPHYRUM;
    profunditas.ansa      = ZEPHYRUM;
    colorem_purgat        = FALSUM;
    profunditatem_purgat  = FALSUM;
    si (t->color >= 0)
    {
        color           = ordo->metae[t->color].textura;
        colorem_purgat  = t->colorem_purgat
            || !ordo->metae[t->color].scripta;
        ordo->metae[t->color].scripta = VERUM;
    }
    si (t->profunditas >= 0)
    {
        profunditas           = ordo->metae[t->profunditas].textura;
        profunditatem_purgat  = t->profunditatem_purgat
            || !ordo->metae[t->profunditas].scripta;
        ordo->metae[t->profunditas].scripta = VERUM;
    }
    si (!pictrix_metam_ponere(ordo->pictrix, color, profunditas,
        colorem_purgat ? (t->colorem_purgat ? t->purgatio
            : PURGATIO_NULLA) : NIHIL, profunditatem_purgat))
    {
        redde;
    }
    si (t->color == META_FENESTRA)
    {
        pictrix_visum_ponere(ordo->pictrix, x, y, ordo->latitudo,
            ordo->altitudo);
    }
    status.pictrix   = ordo->pictrix;
    status.latitudo  = ordo->latitudo;
    status.altitudo  = ordo->altitudo;
    scripta          = t->color >= 0 ? t->color : t->profunditas;
    status.metae_latitudo  = scripta >= 0
        && ordo->metae[scripta].latitudo_fixa != ZEPHYRUM
        ? ordo->metae[scripta].latitudo_fixa : ordo->latitudo;
    status.metae_altitudo  = scripta >= 0
        && ordo->metae[scripta].altitudo_fixa != ZEPHYRUM
        ? ordo->metae[scripta].altitudo_fixa : ordo->altitudo;
    status.contextus  = t->contextus;
    status.quadrum    = quadrum;
    pictrix_horologium_incipere(ordo->pictrix,
        ordo->horologium_primum + index);
    t->functio(&status);
    pictrix_horologium_finire(ordo->pictrix,
        ordo->horologium_primum + index);
    t->cucurrit = VERUM;
    ordo->cursus++;
}

interior vacuum
_metam_monstrare (
    PictrixOrdo* ordo,
            i32  x,
            i32  y)
{
     PictrixTextura  nulla;
      PictrixPictio  pictio;
         Monstratio  propria;
               Meta* m = &ordo->metae[ordo->monstrata];

    _metam_vacuare(ordo, ordo->monstrata);
    nulla.ansa = ZEPHYRUM;
    si (!pictrix_metam_ponere(ordo->pictrix, nulla, nulla, NIHIL,
        FALSUM))
    {
        redde;
    }
    pictrix_visum_ponere(ordo->pictrix, x, y, ordo->latitudo,
        ordo->altitudo);
    memset(&propria, ZEPHYRUM, magnitudo(propria));
    propria.modus[0] = m->forma == PICTRIX_META_PROFUNDITAS ? 2.0f
        : m->forma == PICTRIX_META_RGBA16F ? 1.0f : 0.0f;
    memset(&pictio, ZEPHYRUM, magnitudo(pictio));
    pictio.apparatus        = ordo->monstrator;
    pictio.numerus          = III;
    pictio.texturae[0]      = m->textura;
    pictio.captores[0]      = PICTRIX_CAPTOR_PUNCTUM;
    pictio.propria          = &propria;
    pictio.propria_mensura  = (i32)magnitudo(propria);
    pictrix_horologium_incipere(ordo->pictrix,
        ordo->horologium_primum + PICTRIX_ORDO_TRANSITUS_MAXIMI);
    (vacuum)pictrix_pingere(ordo->pictrix, &pictio, I);
    pictrix_horologium_finire(ordo->pictrix,
        ordo->horologium_primum + PICTRIX_ORDO_TRANSITUS_MAXIMI);
}

b32
pictrix_ordo_currere (
         PictrixOrdo* ordo,
                 i32  x,
                 i32  y,
                 i32  latitudo,
                 i32  altitudo,
     constans vacuum* quadrum)
{
    i32 k;

    si (   !ordo || !ordo->pictrix || latitudo == ZEPHYRUM
        || altitudo == ZEPHYRUM
        || !_metas_aptare(ordo, latitudo, altitudo))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < ordo->metarum; k++)
    {
        ordo->metae[k].scripta = FALSUM;
    }
    per (k = ZEPHYRUM; k < ordo->transituum; k++)
    {
        ordo->transitus[k].cucurrit = FALSUM;
        si (   !ordo->transitus[k].activus
            || (   ordo->monstrata != META_NULLA
                && ordo->transitus[k].color == META_FENESTRA))
        {
            perge;
        }
        _transitum_currere(ordo, k, x, y, quadrum);
    }
    si (ordo->monstrata != META_NULLA)
    {
        _metam_monstrare(ordo, x, y);
    }
    redde VERUM;
}

b32
pictrix_ordo_transitum_ponere (
           PictrixOrdo* ordo,
    constans character* titulus,
                   b32  activus)
{
    s32 index;

    si (!ordo || !ordo->pictrix)
    {
        redde FALSUM;
    }
    index = _transitum_quaerere(ordo, titulus);
    si (index < 0)
    {
        redde FALSUM;
    }
    ordo->transitus[index].activus = activus ? VERUM : FALSUM;
    redde VERUM;
}

b32
pictrix_ordo_transitus_activus (
     constans PictrixOrdo* ordo,
       constans character* titulus)
{
    s32 index;

    si (!ordo || !ordo->pictrix)
    {
        redde FALSUM;
    }
    index = _transitum_quaerere(ordo, titulus);
    redde index >= 0 && ordo->transitus[index].activus;
}

b32
pictrix_ordo_monstrare (
           PictrixOrdo* ordo,
    constans character* titulus)
{
    s32 index;

    si (!ordo || !ordo->pictrix)
    {
        redde FALSUM;
    }
    si (!titulus)
    {
        ordo->monstrata = META_NULLA;
        redde VERUM;
    }
    index = _metam_quaerere(ordo, titulus);
    si (index == META_NULLA)
    {
        redde FALSUM;
    }
    ordo->monstrata = index;
    redde VERUM;
}

constans character*
pictrix_ordo_monstrata (
    constans PictrixOrdo* ordo)
{
    si (!ordo || !ordo->pictrix || ordo->monstrata == META_NULLA)
    {
        redde NIHIL;
    }
    redde ordo->metae[ordo->monstrata].titulus;
}

i32
pictrix_ordo_transitus (
    constans PictrixOrdo* ordo)
{
    redde ordo && ordo->pictrix ? ordo->transituum : ZEPHYRUM;
}

constans character*
pictrix_ordo_transitus_titulus (
    constans PictrixOrdo* ordo,
                     i32  index)
{
    si (!ordo || !ordo->pictrix || index >= ordo->transituum)
    {
        redde NIHIL;
    }
    redde ordo->transitus[index].titulus;
}

f64
pictrix_ordo_transitus_ms (
    constans PictrixOrdo* ordo,
                     i32  index)
{
    si (   !ordo || !ordo->pictrix || index >= ordo->transituum
        || !ordo->transitus[index].cucurrit)
    {
        redde -1.0;
    }
    redde pictrix_horologium_ms(ordo->pictrix,
        ordo->horologium_primum + index);
}

i32
pictrix_ordo_metae (
    constans PictrixOrdo* ordo)
{
    redde ordo && ordo->pictrix ? ordo->metarum : ZEPHYRUM;
}

constans character*
pictrix_ordo_metae_titulus (
    constans PictrixOrdo* ordo,
                     i32  index)
{
    si (!ordo || !ordo->pictrix || index >= ordo->metarum)
    {
        redde NIHIL;
    }
    redde ordo->metae[index].titulus;
}

PictrixTextura
pictrix_ordo_meta (
    constans PictrixOrdo* ordo,
      constans character* titulus)
{
    PictrixTextura nulla;
               s32 index;

    nulla.ansa = ZEPHYRUM;
    si (!ordo || !ordo->pictrix)
    {
        redde nulla;
    }
    index = _metam_quaerere(ordo, titulus);
    redde index == META_NULLA ? nulla : ordo->metae[index].textura;
}

i32
pictrix_ordo_cursus (
    constans PictrixOrdo* ordo)
{
    redde ordo && ordo->pictrix ? ordo->cursus : ZEPHYRUM;
}
