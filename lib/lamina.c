/* lamina.c - vide lamina.h */

#include "lamina.h"
#include "lamina_umbratores.h"
#include <string.h>

b32
lamina_initiare (
    Lamina* l,
   Pictrix* pictrix)
{
    PictrixApparatusDescriptio d;

    memset(l, ZEPHYRUM, magnitudo(*l));
    memset(&d, ZEPHYRUM, magnitudo(d));
    l->pictrix    = pictrix;
    d.titulus     = "lamina";
    d.fons_hlsl   = UMBRATOR_LAMINA_HLSL;
    d.fons_metal  = UMBRATOR_LAMINA_METAL;
    d.mixtio      = PICTRIX_MIXTIO_ALPHA;
    d.facies      = PICTRIX_FACIES_AMBAE;
    l->apparatus  = pictrix_apparatum_creare(pictrix, &d);
    redde l->apparatus.ansa != ZEPHYRUM;
}

b32
lamina_restituere (
    Lamina* l)
{
    /* ansae veteres irritae: oblitae, non solutae */
    redde l->pictrix && lamina_initiare(l, l->pictrix);
}

vacuum
lamina_vacare (
    Lamina* l)
{
    /* machina texturam tenet donec quadrum praesentatum est */
    si (l->textura.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(l->pictrix, l->textura);
    }
    l->textura.ansa = ZEPHYRUM;
}

vacuum
lamina_solvere (
    Lamina* l)
{
    si (!l->pictrix)
    {
        redde;
    }
    lamina_vacare(l);
    pictrix_apparatum_solvere(l->pictrix, l->apparatus);
    memset(l, ZEPHYRUM, magnitudo(*l));
}

b32
lamina_plena (
    constans Lamina* l)
{
    redde l->textura.ansa != ZEPHYRUM;
}

b32
lamina_renovare (
                      Lamina* l,
    constans TabulaPixelorum* tabula,
                         s32  x,
                         s32  y,
                         i32  latitudo,
                         i32  altitudo,
                     Piscina* officina)
{
     s32  dextra  = x + (s32)latitudo;
     s32  imum    = y + (s32)altitudo;
     i32* pixela;
     i32  linea;

    lamina_vacare(l);
    x = x < ZEPHYRUM ? ZEPHYRUM : x;
    y = y < ZEPHYRUM ? ZEPHYRUM : y;
    dextra  = dextra > (s32)tabula->latitudo ? (s32)tabula->latitudo
        : dextra;
    imum    = imum > (s32)tabula->altitudo ? (s32)tabula->altitudo
        : imum;
    si (dextra <= x || imum <= y)
    {
        redde VERUM;
    }
    l->x         = (i32)x;
    l->y         = (i32)y;
    l->latitudo  = (i32)(dextra - x);
    l->altitudo  = (i32)(imum - y);
    pixela       = (i32*)piscina_allocare_ordinatum(officina,
        (memoriae_index)l->latitudo * l->altitudo * magnitudo(i32),
        VIII);
    si (!pixela)
    {
        redde FALSUM;
    }
    per (linea = ZEPHYRUM; linea < l->altitudo; linea++)
    {
        memcpy(pixela + linea * l->latitudo, tabula->pixela
            + (l->y + linea) * tabula->latitudo + l->x,
            l->latitudo * magnitudo(i32));
    }
    l->textura = pictrix_texturam_creare(l->pictrix, "lamina",
        l->latitudo, l->altitudo, PICTRIX_TEXTURA_RGBA8, FALSUM,
        pixela);
    redde l->textura.ansa != ZEPHYRUM;
}

vacuum
lamina_locare (
    Lamina* l,
       i32  x,
       i32  y)
{
    l->x = x;
    l->y = y;
}

vacuum
lamina_pingere (
    constans Lamina* l)
{
     PictrixPictio p;
    PictrixTextura fenestra;

    si (l->textura.ansa == ZEPHYRUM)
    {
        redde;
    }
    memset(&p, ZEPHYRUM, magnitudo(p));
    fenestra.ansa         = ZEPHYRUM;
    p.apparatus           = l->apparatus;
    p.numerus             = III;
    p.texturae[ZEPHYRUM]  = l->textura;
    p.captores[ZEPHYRUM]  = PICTRIX_CAPTOR_PUNCTUM;
    si (!pictrix_metam_ponere(l->pictrix, fenestra, fenestra, NIHIL,
        FALSUM))
    {
        redde;
    }
    pictrix_visum_ponere(l->pictrix, l->x, l->y, l->latitudo,
        l->altitudo);
    (vacuum)pictrix_pingere(l->pictrix, &p, I);
    pictrix_visum_ponere(l->pictrix, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
        ZEPHYRUM);
}
