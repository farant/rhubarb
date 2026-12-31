/* loquela.c - vide loquela.h */

#include "loquela.h"
#include "utf8.h"
#include <string.h>

#define GLYPHAE_LOCI     MMXLVIII
#define GLYPHAE_OCTETI   (IV * M * M)

/* partes altitudinis schirmi: DCCXX pixela litteras XXXII dant */
#define SCHIRMI_LINEAE   XXII
#define LITTERA_MINIMA   XVIII
/* linea longissima, in quadratis litterarum */
#define LINEAE_QUADRATA  XVII

hic_manens constans i32 COLORES[DICTUM_GENERUM] = {
    0x1D1A16u, 0x5B5348u, 0x9A3B26u, 0x1F6F78u, 0x1F6F78u
};

b32
loquela_initiare (
    Loquela* l,
     chorda  fons,
    Piscina* piscina)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    si (   fusura_aperire(&l->fons, fons.datum, fons.mensura, ZEPHYRUM)
           != FUSURA_BONA
        || !glyphotheca_initiare(&l->glyphae, piscina, GLYPHAE_LOCI,
            GLYPHAE_OCTETI))
    {
        redde FALSUM;
    }
    l->piscina   = piscina_generare_dynamicum("loquela", LXIV * MXXIV);
    l->officina  = piscina_generare_dynamicum("loquela officina",
        CCLVI * MXXIV);
    si (!l->piscina || !l->officina)
    {
        loquela_destruere(l);
        redde FALSUM;
    }
    redde VERUM;
}

vacuum
loquela_destruere (
    Loquela* l)
{
    glyphotheca_destruere(&l->glyphae);
    si (l->piscina)
    {
        piscina_destruere(l->piscina);
    }
    si (l->officina)
    {
        piscina_destruere(l->officina);
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
}

b32
loquela_dicere (
                  Loquela* l,
                   chorda  textus,
    constans DictumVerbum* verba,
                      i32  verborum,
                      i32  latitudo,
                      i32  altitudo)
{
    DictumForma forma;
            i32 spatium;

    si (!l->patet || !chorda_aequalis(l->textus, textus))
    {
        l->tempus = ZEPHYRUM;
    }
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.fons          = &l->fons;
    forma.fons_glossae  = &l->fons;
    forma.pixela        = altitudo / SCHIRMI_LINEAE;
    forma.pixela            = forma.pixela < LITTERA_MINIMA
        ? LITTERA_MINIMA : forma.pixela;
    forma.pixela_lectionis  = forma.pixela * XI / XXV;
    forma.pixela_glossae    = forma.pixela * XIII / XXV;
    forma.pixela_soni       = forma.pixela * V / XII;
    forma.kana              = l->kana;
    forma.soni_lectionis    = l->soni_lectionis;
    forma.latitudo          = forma.pixela * LINEAE_QUADRATA;
    /* margines schirmi et bullae */
    spatium                 = forma.pixela * III;
    si (latitudo > spatium && forma.latitudo > latitudo - spatium)
    {
        forma.latitudo = latitudo - spatium;
    }
    piscina_vacare(l->piscina);
    l->textus    = textus;
    l->altitudo  = altitudo;
    l->picta     = FALSUM;
    l->patet     = dictum_componere(&l->dictum, textus, verba, verborum,
        &forma, l->piscina);
    redde l->patet;
}

vacuum
loquela_claudere (
    Loquela* l)
{
    l->patet   = FALSUM;
    l->picta   = FALSUM;
    l->tempus  = ZEPHYRUM;
}

vacuum
loquela_gradui (
    Loquela* l,
        i32  ms)
{
    si (l->patet)
    {
        l->tempus += ms;
    }
}

/* octeti textus nudi iam dicti */
interior i32
_dicti (
    constans Loquela* l)
{
              chorda  nudus  = l->dictum.nudus;
         constans i8* q      = nudus.datum;
         constans i8* finis  = nudus.datum + nudus.mensura;
                 i64  runae = l->tempus * LOQUELAE_RUNAE_PER_SECUNDAM
                     / M;

    si (runae >= nudus.mensura)
    {
        redde nudus.mensura;
    }
    dum (runae > ZEPHYRUM && q < finis)
    {
        (vacuum)utf8_decodere(&q, finis);
        runae--;
    }
    redde (i32)(q - nudus.datum);
}

b32
loquela_finita (
    constans Loquela* l)
{
    redde !l->patet || _dicti(l) >= l->dictum.nudus.mensura;
}

vacuum
loquela_complere (
    Loquela* l)
{
    /* octeti plures quam runae sunt: satis est */
    l->tempus = ((i64)l->dictum.nudus.mensura + I) * M
        / LOQUELAE_RUNAE_PER_SECUNDAM + I;
}

b32
loquela_mutata (
    constans Loquela* l,
                 s32  os_x,
                 s32  os_y)
{
    redde !l->picta || (l->patet && (l->bulla.cauda_x != os_x
        || l->bulla.cauda_y != os_y || l->picti != _dicti(l)));
}

interior s32
_coercere (
    s32 v,
    s32 minimum,
    s32 maximum)
{
    v = v > maximum ? maximum : v;
    redde v < minimum ? minimum : v;
}

vacuum
loquela_pingere (
            Loquela* l,
    TabulaPixelorum* tabula,
                s32  os_x,
                s32  os_y)
{
    Bulla* b        = &l->bulla;
      s32  em       = (s32)l->dictum.forma.pixela;
      s32  margo    = em / II;
      s32  cauda    = em * II / III;
      s32  intus_x  = em * III / IV;
      s32  intus_y  = em * II / V;

    l->picta = VERUM;
    si (!l->patet)
    {
        redde;
    }
    l->picti       = _dicti(l);
    b->latitudo    = l->dictum.latitudo + (i32)intus_x * II;
    b->altitudo    = l->dictum.altitudo + (i32)intus_y * II;
    b->radius      = (i32)em / II;
    b->crassitudo  = (i32)(em + VIII) / XV;
    b->x           = _coercere(os_x - (s32)b->latitudo / II, margo,
        (s32)tabula->latitudo - margo - (s32)b->latitudo);
    b->y           = _coercere(os_y - cauda - (s32)b->altitudo, margo,
        (s32)tabula->altitudo - margo - (s32)b->altitudo);
    b->cauda_x     = os_x;
    b->cauda_y     = os_y;
    b->color       = 0xFBF8F1u;
    b->color_orae  = 0x3A2A1Cu;
    b->opacitas    = 252u;
    l->dictum_x    = b->x + intus_x;
    l->dictum_y    = b->y + intus_y;
    piscina_vacare(l->officina);
    (vacuum)bulla_pingere(b, (i8*)tabula->pixela,
        (i32)tabula->latitudo, (i32)tabula->altitudo, l->officina);
    dictum_pingere(&l->dictum, &l->glyphae, (i8*)tabula->pixela,
        (i32)tabula->latitudo, (i32)tabula->altitudo, l->dictum_x,
        l->dictum_y, COLORES, l->picti);
}

b32
loquela_area (
    constans Loquela* l,
                 s32* x,
                 s32* y,
                 i32* latitudo,
                 i32* altitudo)
{
    constans Bulla* b       = &l->bulla;
               s32  dextra  = b->x + (s32)b->latitudo;
               s32  imum    = b->y + (s32)b->altitudo;

    si (!l->patet || !l->picta || b->latitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *x      = b->cauda_x < b->x ? b->cauda_x : b->x;
    *y      = b->cauda_y < b->y ? b->cauda_y : b->y;
    dextra  = b->cauda_x > dextra ? b->cauda_x : dextra;
    imum    = b->cauda_y > imum ? b->cauda_y : imum;
    /* I: margo litterarum lenitarum */
    *x         -= I;
    *y         -= I;
    *latitudo  = (i32)(dextra + I - *x);
    *altitudo  = (i32)(imum + I - *y);
    redde VERUM;
}

constans DictumLocus*
loquela_locus (
    constans Loquela* l,
                 s32  x,
                 s32  y)
{
    i32 k;

    x -= l->dictum_x;
    y -= l->dictum_y;
    per (k = ZEPHYRUM; l->patet && k < l->dictum.locorum; k++)
    {
        constans DictumLocus* q = &l->dictum.loci[k];

        si (   q->id.mensura > ZEPHYRUM && x >= q->x && y >= q->y
            && x < q->x + (s32)q->latitudo
            && y < q->y + (s32)q->altitudo)
        {
            redde q;
        }
    }
    redde NIHIL;
}
