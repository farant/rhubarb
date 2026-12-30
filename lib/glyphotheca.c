/* glyphotheca.c - vide glyphotheca.h */

#include "glyphotheca.h"
#include <string.h>

#define GRADUS_FRACTIONIS \
    (ATRAMENTUM_PIXELUM / GLYPHOTHECAE_FRACTIONES)

b32
glyphotheca_initiare (
    Glyphotheca* g,
        Piscina* piscina,
            i32  locorum,
            i32  octeti_maximi)
{
    memset(g, ZEPHYRUM, magnitudo(*g));
    si (locorum < II || (locorum & (locorum - I)) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    g->loci = (GlyphothecaLocus*)piscina_allocare(piscina,
        (memoriae_index)locorum * magnitudo(GlyphothecaLocus));
    g->tecturae  = piscina_generare_dynamicum("glyphotheca",
        LXIV * MXXIV);
    g->officina  = piscina_generare_dynamicum("glyphotheca officina",
        LXIV * MXXIV);
    si (!g->loci || !g->tecturae || !g->officina)
    {
        glyphotheca_destruere(g);
        redde FALSUM;
    }
    g->locorum        = locorum;
    g->octeti_maximi  = octeti_maximi;
    lineamenta_initiare(&g->semita, piscina);
    glyphotheca_vacare(g);
    g->vacationes = ZEPHYRUM;
    redde VERUM;
}

vacuum
glyphotheca_vacare (
    Glyphotheca* g)
{
    memset(g->loci, ZEPHYRUM, (memoriae_index)g->locorum
        * magnitudo(GlyphothecaLocus));
    piscina_vacare(g->tecturae);
    g->plena   = ZEPHYRUM;
    g->octeti  = ZEPHYRUM;
    g->vacationes++;
}

vacuum
glyphotheca_destruere (
    Glyphotheca* g)
{
    si (g->tecturae)
    {
        piscina_destruere(g->tecturae);
    }
    si (g->officina)
    {
        piscina_destruere(g->officina);
    }
    memset(g, ZEPHYRUM, magnitudo(*g));
}

interior i32
_dispersio (
    constans Fusura* f,
                i32  glypha,
                i32  mensura,
                i32  fractio)
{
    i32 d = (i32)((memoriae_index)f >> IV);

    d = (d ^ glypha) * 0x9E3779B1u;
    d = (d ^ (d >> XV) ^ mensura) * 0x85EBCA77u;
    d = (d ^ (d >> XIII) ^ fractio) * 0xC2B2AE3Du;
    redde d ^ (d >> XVI);
}

interior GlyphothecaLocus*
_locum_quaerere (
         Glyphotheca* g,
     constans Fusura* f,
                 i32  glypha,
                 i32  mensura,
                 i32  fractio)
{
    i32 k = _dispersio(f, glypha, mensura, fractio);

    /* tabula numquam plena est: vacuus semper invenitur */
    per (;; k++)
    {
        GlyphothecaLocus* l = &g->loci[k & (g->locorum - I)];

        si (!l->fons || (l->fons == f && l->glypha == glypha
            && l->mensura == mensura && l->fractio == fractio))
        {
            redde l;
        }
    }
}

constans Atramentum*
glyphotheca_petere (
        Glyphotheca* g,
    constans Fusura* f,
                i32  glypha,
                i32  mensura,
                s32  calamus,
                s32* x)
{
    GlyphothecaLocus* l;
          Atramentum  a;
                 i32  fractio;
                 i32  octeti;
                 s32  integrum;

    /* ad quartam proximam; pavimentum etiam negativis */
    calamus  += (s32)GRADUS_FRACTIONIS / II;
    integrum  = calamus / (s32)ATRAMENTUM_PIXELUM;
    si (integrum * (s32)ATRAMENTUM_PIXELUM > calamus)
    {
        integrum--;
    }
    fractio = (i32)(calamus - integrum * (s32)ATRAMENTUM_PIXELUM)
        / GRADUS_FRACTIONIS;
    *x      = integrum;
    l       = _locum_quaerere(g, f, glypha, mensura, fractio);
    si (l->fons)
    {
        redde &l->picta;
    }
    piscina_vacare(g->officina);
    si (   !lineamenta_glyphae(&g->semita, f, glypha)
        || !atramentum_pingere(&a, &g->semita, f->unitates, mensura,
            fractio * GRADUS_FRACTIONIS, g->officina))
    {
        redde NIHIL;
    }
    octeti = a.latitudo * a.altitudo;
    si (octeti > g->octeti_maximi)
    {
        redde NIHIL;
    }
    si (   g->plena >= g->locorum / IV * III
        || octeti > g->octeti_maximi - g->octeti)
    {
        glyphotheca_vacare(g);
        l = _locum_quaerere(g, f, glypha, mensura, fractio);
    }
    si (octeti > ZEPHYRUM)
    {
        i8* tectura = (i8*)piscina_allocare(g->tecturae, octeti);

        memcpy(tectura, a.tectura, octeti);
        a.tectura = tectura;
    }
    l->fons     = f;
    l->glypha   = glypha;
    l->mensura  = mensura;
    l->fractio  = fractio;
    l->picta    = a;
    g->octeti  += octeti;
    g->plena++;
    g->pictae++;
    redde &l->picta;
}
