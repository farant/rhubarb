/* dicta_tabula.c - vide dicta_tabula.h */

#include "dicta_tabula.h"
#include <string.h>

/* linea proxima; FALSUM in fine */
interior b32
_lineam_capere (
    chorda  plagula,
       i32* locus,
    chorda* linea)
{
    i32 k = *locus;

    si (k >= plagula.mensura)
    {
        redde FALSUM;
    }
    dum (k < plagula.mensura && plagula.datum[k] != '\n')
    {
        k++;
    }
    linea->datum    = plagula.datum + *locus;
    linea->mensura  = k - *locus;
    si (   linea->mensura > ZEPHYRUM && linea->datum[linea->mensura - I]
        == '\r')
    {
        linea->mensura--;
    }
    *locus = k + I;
    redde VERUM;
}

interior i32
_lineas_numerare (
    chorda plagula)
{
    i32 n = I;
    i32 k;

    per (k = ZEPHYRUM; k < plagula.mensura; k++)
    {
        n += plagula.datum[k] == '\n' ? I : ZEPHYRUM;
    }
    redde n;
}

/* paria in campos; FALSUM si linea *numerus TAB caret */
interior b32
_paria_legere (
        chorda  plagula,
    DictaLinea* paria,
           i32* parium,
           i32* numerus)
{
       i32 locus = ZEPHYRUM;
    chorda linea;

    *parium = ZEPHYRUM;
    dum (_lineam_capere(plagula, &locus, &linea))
    {
        DictaLinea* p = &paria[*parium];
               i32  k = ZEPHYRUM;

        (*numerus)++;
        si (linea.mensura == ZEPHYRUM || linea.datum[ZEPHYRUM] == '#')
        {
            perge;
        }
        dum (k < linea.mensura && linea.datum[k] != '\t')
        {
            k++;
        }
        si (k == linea.mensura)
        {
            redde FALSUM;
        }
        p->textus          = linea;
        p->textus.mensura  = k;
        p->sensus.datum    = linea.datum + k + I;
        p->sensus.mensura  = linea.mensura - k - I;
        (*parium)++;
    }
    redde VERUM;
}

b32
dicta_tabulam_legere (
    DictaTabula* t,
         chorda  verba,
         chorda  dicta,
            i32* mala,
        Piscina* piscina)
{
    i32 maximum   = _lineas_numerare(verba);
    i32 linearum  = _lineas_numerare(dicta);
    i32 k;

    memset(t, ZEPHYRUM, magnitudo(*t));
    *mala    = ZEPHYRUM;
    maximum  = linearum > maximum ? linearum : maximum;
    t->lineae  = (DictaLinea*)piscina_allocare(piscina,
        (memoriae_index)maximum * magnitudo(DictaLinea));
    t->verba   = (DictumVerbum*)piscina_allocare(piscina,
        (memoriae_index)maximum * magnitudo(DictumVerbum));
    si (   !t->lineae || !t->verba
        || !_paria_legere(verba, t->lineae, &t->verborum, mala))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < t->verborum; k++)
    {
        t->verba[k].id        = t->lineae[k].textus;
        t->verba[k].sensus    = t->lineae[k].sensus;
        t->verba[k].inventum  = FALSUM;
    }
    redde _paria_legere(dicta, t->lineae, &t->linearum, mala);
}

s32
dicta_verbum_invenire (
    constans DictaTabula* t,
                  chorda  id)
{
    i32 k;

    per (k = ZEPHYRUM; k < t->verborum; k++)
    {
        si (chorda_aequalis(t->verba[k].id, id))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

b32
dicta_verba_discere (
           DictaTabula* t,
    constans character* indices,
                chorda* malum)
{
    i32 k;

    si (strcmp(indices, "all") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < t->verborum; k++)
        {
            t->verba[k].inventum = VERUM;
        }
        redde VERUM;
    }
    dum (*indices)
    {
        i32 mensura = (i32)strcspn(indices, ",");
        s32 verbum;

        malum->datum    = (i8*)(memoriae_index)indices;
        malum->mensura  = mensura;
        verbum          = dicta_verbum_invenire(t, *malum);
        si (verbum < ZEPHYRUM)
        {
            redde FALSUM;
        }
        t->verba[verbum].inventum  = VERUM;
        indices                    += mensura;
        indices                    += *indices == ',' ? I : ZEPHYRUM;
    }
    redde VERUM;
}
