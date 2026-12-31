/* statua_textus.c - vide statua_textus.h */

#include "statua_textus.h"
#include <string.h>

#define PISCINA_LABORIS  ((memoriae_index)MXXIV * MXXIV)

/* Duae friationes simul, verbum (IV octeti) per gradum: contenta
 * magna sunt (pixela, vertices) et quaeque statua nova ea legit, etiam
 * tincta. Rotatio octetos summos deorsum fert, ne signa versa inter se
 * tollantur. Claves in memoria sola vivunt: ordo octetorum machinae
 * nihil refert. @datum: ad IV octetos ordinatum */
vacuum
statua_verba_miscere (
    constans vacuum* datum,
                i32  verborum,
                i32* friatio_a,
                i32* friatio_b)
{
    constans i32* v = (constans i32*)datum;
             i32  a = *friatio_a;
             i32  b = *friatio_b;
             i32  k;

    per (k = ZEPHYRUM; k < verborum; k++)
    {
        a = (a ^ v[k]) * 0x9E3779B1u;
        a = (a << XIII) | (a >> XIX);
        b = (b + v[k]) * 0x85EBCA77u;
        b ^= b >> XV;
    }
    *friatio_a = a;
    *friatio_b = b;
}

vacuum
statua_geometriam_friare (
    constans Statua* s,
                i32* friatio_a,
                i32* friatio_b)
{
    *friatio_a = I;
    *friatio_b = II;
    statua_verba_miscere(s->positiones, s->verticum * III, friatio_a,
        friatio_b);
    statua_verba_miscere(s->coordinatae, s->verticum * II, friatio_a,
        friatio_b);
    statua_verba_miscere(s->indices, s->indicum, friatio_a, friatio_b);
}

interior b32
_octeti_aequales (
    constans f32* a,
    constans f32* b,
             i32  numeri)
{
    redde memcmp(a, b, (memoriae_index)numeri * magnitudo(f32)) == 0;
}

/* CONIUNCTIO: vertex qui in statua pluries stat semel scribitur, ut
 * machina eum semel vertat. Triangula, ordo eorum et numeri omnes
 * manent, ergo pictura eadem est (octeti comparantur, non valores).
 * 'indices' bis indicum capit: primum statua ipsa, deinde eadem per
 * LOCA SOLA (vertex primus eiusdem loci, quaelibet uv): tabulae
 * umbrarum, quae uv non legit, multo pauciores vertices sufficiunt.
 * Redde: numerum verticum scriptorum; ZEPHYRUM si memoria deest */
interior i32
_coniungere (
             Piscina* piscina,
     constans Statua* s,
                 f32* vertices,
                 i32* indices)
{
    memoriae_index  situlae = LXIV;
               i32* prima;      /* per situlam: vertex + I */
               i32* sequens;    /* catena eiusdem loci: vertex + I */
               i32* nova;       /* per verticem statuae: novus + I */
               i32  scripti = ZEPHYRUM;
               i32  k;

    dum (situlae < (memoriae_index)s->verticum * II)
    {
        situlae *= II;
    }
    prima = (i32*)piscina_conari_allocare(piscina,
        situlae * magnitudo(i32));
    sequens = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)s->verticum * magnitudo(i32));
    nova = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)s->verticum * magnitudo(i32));
    si (!prima || !sequens || !nova)
    {
        redde ZEPHYRUM;
    }
    memset(prima, ZEPHYRUM, situlae * magnitudo(i32));
    memset(nova, ZEPHYRUM,
        (memoriae_index)s->verticum * magnitudo(i32));
    per (k = ZEPHYRUM; k < s->indicum; k++)
    {
                   i32  v            = s->indices[k];
          constans f32* locus        = s->positiones + v * III;
          constans f32* coordinatae  = s->coordinatae + v * II;
        memoriae_index  situla;
                   i32  numeri[III];
                   i32  friatio;
                   i32  caput;
                   i32  j;

        si (nova[v])
        {
            indices[k] = nova[v] - I;
            perge;
        }
        memcpy(numeri, locus, magnitudo(numeri));
        friatio  = numeri[ZEPHYRUM] * 0x9E3779B1u;
        friatio  = (friatio ^ (friatio >> XV) ^ numeri[I])
            * 0x85EBCA77u;
        friatio  = (friatio ^ (friatio >> XIII) ^ numeri[II])
            * 0xC2B2AE3Du;
        friatio  ^= friatio >> XVI;
        situla   = (memoriae_index)friatio & (situlae - I);
        /* locus: situlae vicinae donec idem aut vacua */
        dum (   prima[situla]
             && !_octeti_aequales(vertices + (prima[situla] - I) * V,
                    locus, III))
        {
            situla = (situla + I) & (situlae - I);
        }
        caput = prima[situla];
        per (j = caput; j; j = sequens[j - I])
        {
            si (_octeti_aequales(vertices + (j - I) * V + III,
                coordinatae, II))
            {
                frange;
            }
        }
        si (!j)
        {
            memcpy(vertices + scripti * V, locus,
                III * magnitudo(f32));
            memcpy(vertices + scripti * V + III, coordinatae,
                II * magnitudo(f32));
            scripti++;
            j                     = scripti;
            sequens[scripti - I]  = ZEPHYRUM;
            si (caput)
            {
                /* post caput: caput vertex loci primus manet */
                sequens[scripti - I]  = sequens[caput - I];
                sequens[caput - I]    = scripti;
            }
            alioquin
            {
                prima[situla] = scripti;
            }
        }
        nova[v]     = j;
        indices[k]  = j - I;
    }
    /* loca sola: caput catenae per verticem novum ('nova' iterum) */
    per (k = ZEPHYRUM; (memoriae_index)k < situlae; k++)
    {
        i32 j;

        per (j = prima[k]; j; j = sequens[j - I])
        {
            nova[j - I] = prima[k];
        }
    }
    per (k = ZEPHYRUM; k < s->indicum; k++)
    {
        indices[s->indicum + k] = nova[indices[k]] - I;
    }
    redde scripti;
}

b32
statua_textum_struere (
    constans Statua* s,
            Piscina* piscina,
       StatuaTextus* textus)
{
    memset(textus, ZEPHYRUM, magnitudo(*textus));
    si (   !s || !piscina || s->verticum == ZEPHYRUM
        || s->indicum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    textus->vertices = (f32*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)s->verticum * V * magnitudo(f32), VIII);
    textus->indices = (i32*)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)s->indicum * II * magnitudo(i32), VIII);
    textus->verticum = textus->vertices && textus->indices
        ? _coniungere(piscina, s, textus->vertices, textus->indices)
        : ZEPHYRUM;
    redde textus->verticum > ZEPHYRUM;
}

b32
statua_texere (
     Statua* statua,
    Piscina* piscina)
{
    StatuaTextus  textus;
    StatuaTextus* e;
         Piscina* labor;
  memoriae_index  verticum;
  memoriae_index  indicum;

    si (!statua || !piscina)
    {
        redde FALSUM;
    }
    si (statua->textus)
    {
        redde VERUM;
    }
    labor = piscina_generare_dynamicum("textus: labor",
        PISCINA_LABORIS);
    si (!labor)
    {
        redde FALSUM;
    }
    si (!statua_textum_struere(statua, labor, &textus))
    {
        piscina_destruere(labor);
        redde FALSUM;
    }
    /* allocatio una quantum opus est, non quantum timebatur */
    verticum  = (memoriae_index)textus.verticum * V * magnitudo(f32);
    indicum   = (memoriae_index)statua->indicum * II * magnitudo(i32);
    e = (StatuaTextus*)piscina_conari_allocare_ordinatum(piscina,
        magnitudo(StatuaTextus) + verticum + indicum, VIII);
    si (e)
    {
        *e           = textus;
        e->vertices  = (f32*)(vacuum*)(e + I);
        e->indices   = (i32*)(vacuum*)((i8*)(vacuum*)(e + I)
            + verticum);
        memcpy(e->vertices, textus.vertices, verticum);
        memcpy(e->indices, textus.indices, indicum);
        statua_geometriam_friare(statua, &e->friatio_a, &e->friatio_b);
        statua->textus = e;
    }
    piscina_destruere(labor);
    redde e != NIHIL;
}
