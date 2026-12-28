/* probatio_arboretum.c - formae arborum per tempora, saxa, tabula
 * longinqua; tempora et genera ignota */

#include "latina.h"
#include "credo.h"
#include "ambulator_silva.h"
#include "arboretum.h"
#include <string.h>

hic_manens constans i32 GENERA[V] = {
    AMBULATOR_ARBOR_BETULA, AMBULATOR_ARBOR_LUTEA, AMBULATOR_ARBOR_ACER,
    AMBULATOR_ARBOR_PICEA, AMBULATOR_ARBOR_PINUS
};

interior f32
_altitudo (
    constans Statua* s)
{
    f32 summum = 0.0f;
    i32 k;

    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 y = s->positiones[(memoriae_index)k * III + I];

        si (y > summum)
        {
            summum = y;
        }
    }
    redde summum;
}

interior vacuum
_sectio_formae (
    CredoContextus* c,
         Arboretum* a)
{
    i32 g;
    i32 t;
    i32 k;

    CREDO_GRADUS("genus omne aestate et hieme formas totidem habet");
    per (g = ZEPHYRUM; g < V; g++)
    {
        i32 aestate = arboretum_genus_gignere(a, c->piscina, GENERA[g],
            I);
        i32 hieme = arboretum_genus_gignere(a, c->piscina, GENERA[g],
            III);

        CREDO_VERUM (aestate > ZEPHYRUM);
        CREDO_AEQUALIS_I32 (aestate, hieme);
        CREDO_AEQUALIS_I32 (a->numeri[I][GENERA[g]], aestate);
        per (t = I; t < IV; t += II)
        {
            per (k = ZEPHYRUM; k < aestate; k++)
            {
                CREDO_VERUM (a->formae[t][GENERA[g]][k].statua
                    != NIHIL);
                CREDO_VERUM (a->formae[t][GENERA[g]][k].truncus > 0.0f);
            }
        }
    }

    CREDO_GRADUS("ordo aetatis: prima humilior quam ultima gradus");
    per (g = ZEPHYRUM; g < V; g++)
    {
        i32 n = a->numeri[I][GENERA[g]] / a->species[GENERA[g]].gradus;

        CREDO_VERUM (_altitudo(a->formae[I][GENERA[g]][ZEPHYRUM].statua)
            < _altitudo(a->formae[I][GENERA[g]][n - I].statua));
    }
    CREDO_AEQUALIS_I32 (a->species[AMBULATOR_ARBOR_BETULA].gradus, I);
    CREDO_AEQUALIS_I32 (a->species[AMBULATOR_ARBOR_ACER].gradus, II);
}

interior vacuum
_sectio_longinquae (
    Arboretum* a)
{
    TerrenumArboresLonginquae aestas;
    TerrenumArboresLonginquae hiems;
                          i32 g;

    arboretum_longinquas_legere(a, I, &aestas);
    arboretum_longinquas_legere(a, III, &hiems);
    CREDO_VERUM (aestas.maximae > ZEPHYRUM);

    CREDO_GRADUS("mensurae per tempora eaedem, iuvenis humilior");
    per (g = ZEPHYRUM; g < V; g++)
    {
        constans TerrenumArborLonginqua* x = &aestas.genera[GENERA[g]];
        constans TerrenumArborLonginqua* y = &hiems.genera[GENERA[g]];

        CREDO_VERUM (x->adest && y->adest);
        CREDO_VERUM (memcmp(x->altitudo, y->altitudo,
            magnitudo(x->altitudo)) == ZEPHYRUM);
        CREDO_VERUM (memcmp(x->latitudo, y->latitudo,
            magnitudo(x->latitudo)) == ZEPHYRUM);
        CREDO_VERUM (x->altitudo[ZEPHYRUM] < x->altitudo[I]);
    }

    CREDO_GRADUS("hieme latae nudae, coniferae nive albidae");
    CREDO_FALSUM (aestas.genera[AMBULATOR_ARBOR_BETULA].nuda);
    CREDO_VERUM (hiems.genera[AMBULATOR_ARBOR_BETULA].nuda);
    CREDO_FALSUM (hiems.genera[AMBULATOR_ARBOR_PICEA].nuda);
    CREDO_VERUM (hiems.genera[AMBULATOR_ARBOR_PICEA].color[II]
        > aestas.genera[AMBULATOR_ARBOR_PICEA].color[II] + 0.3f);
    CREDO_VERUM (aestas.genera[AMBULATOR_ARBOR_PICEA].nivalis);
    CREDO_FALSUM (aestas.genera[AMBULATOR_ARBOR_BETULA].nivalis);
}

interior vacuum
_sectio_limites (
    CredoContextus* c,
         Arboretum* a)
{
    TerrenumArboresLonginquae tabula;

    CREDO_GRADUS("genus et tempus ignota: nihil");
    CREDO_AEQUALIS_I32 (arboretum_genus_gignere(a, c->piscina,
        AMBULATOR_SPECIERUM, I), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (arboretum_genus_gignere(a, c->piscina,
        AMBULATOR_ARBOR_BETULA, ARBORETUM_TEMPORA), ZEPHYRUM);

    CREDO_GRADUS("tempus non genitum: arbor longinqua nulla");
    arboretum_longinquas_legere(a, ZEPHYRUM, &tabula);
    CREDO_FALSUM (tabula.genera[AMBULATOR_ARBOR_BETULA].adest);
    arboretum_longinquas_legere(a, ARBORETUM_TEMPORA, &tabula);
    CREDO_FALSUM (tabula.genera[AMBULATOR_ARBOR_BETULA].adest);
    arboretum_tesseris_dare(a, I, NIHIL);
}

interior vacuum
_sectio_saxa (
    CredoContextus* c,
         Arboretum* a)
{
    i32 k;

    CREDO_GRADUS("saxa omnia nata, nullum vacuum");
    CREDO_AEQUALIS_I32 (arboretum_saxa_gignere(a, c->piscina),
        ARBORETUM_SAXA);
    CREDO_AEQUALIS_I32 (a->saxorum, ARBORETUM_SAXA);
    per (k = ZEPHYRUM; k < a->saxorum; k++)
    {
        CREDO_VERUM (a->saxa[k] != NIHIL && a->saxa[k]->verticum
            > ZEPHYRUM);
    }
}

/* formae semel gignuntur: sectiones omnes idem arboretum legunt */
interior vacuum
_sectio_omnia (
    CredoContextus* c)
{
    Arboretum* a = (Arboretum*)piscina_allocare(c->piscina,
        magnitudo(Arboretum));

    arboretum_initiare(a, AMBULATOR_SPECIES,
        AMBULATOR_SPECIERUM);
    CREDO_AEQUALIS_I32 (a->saxorum, ZEPHYRUM);
    _sectio_formae(c, a);
    _sectio_longinquae(a);
    _sectio_limites(c, a);
    _sectio_saxa(c, a);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "arboretum", _sectio_omnia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arboretum", SECTIONES);
}
