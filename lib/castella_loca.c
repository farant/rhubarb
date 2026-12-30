/* castella_loca.c - vide castella_loca.h */

#include "castella_loca.h"
#include "castella_situs.h"
#include <string.h>

nomen structura {
                   b32  lecta;
                   s32  cella_x;
                   s32  cella_z;
                   i32  usus;       /* ordo usus ultimi */
               Piscina* piscina;    /* castelli; NIHIL sine situ */
         TerrenumForma  forma;
} LociCella;

structura CastellaLoca {
    TerrenumRegio nuda;
    TerrenumRegio quaerenda;
              i32 usus;
        LociCella cellae[CASTELLA_LOCA_CELLAE];
};

CastellaLoca*
castella_loca_creare (
                   Piscina* piscina,
    constans TerrenumRegio* regio)
{
    CastellaLoca* loca;

    si (!piscina || !regio)
    {
        redde NIHIL;
    }
    loca = (CastellaLoca*)piscina_conari_allocare(piscina,
        magnitudo(CastellaLoca));
    si (!loca)
    {
        redde NIHIL;
    }
    memset(loca, ZEPHYRUM, magnitudo(*loca));
    loca->nuda = *regio;
    memset(loca->nuda.formae, ZEPHYRUM, magnitudo(loca->nuda.formae));
    redde loca;
}

interior vacuum
_solvere (
    LociCella* c)
{
    si (c->piscina)
    {
        piscina_destruere(c->piscina);
    }
    memset(c, ZEPHYRUM, magnitudo(*c));
}

vacuum
castella_loca_destruere (
    CastellaLoca* loca)
{
    i32 k;

    per (k = ZEPHYRUM; loca && k < CASTELLA_LOCA_CELLAE; k++)
    {
        _solvere(&loca->cellae[k]);
    }
}

/* cella in memoria, aut NIHIL */
interior LociCella*
_invenire (
    CastellaLoca* loca,
             s32  cella_x,
             s32  cella_z)
{
    i32 k;

    per (k = ZEPHYRUM; k < CASTELLA_LOCA_CELLAE; k++)
    {
        LociCella* c = &loca->cellae[k];

        si (c->lecta && c->cella_x == cella_x && c->cella_z == cella_z)
        {
            redde c;
        }
    }
    redde NIHIL;
}

/* cella nova loco vetustissimae. Memoria deficiente
 * sine castello legitur (hospes numquam in aeternum exspectat) */
interior LociCella*
_legere (
    CastellaLoca* loca,
             s32  cella_x,
             s32  cella_z)
{
             LociCella* c = &loca->cellae[ZEPHYRUM];
    CastellaSitusLocus  locus;
                   i32  k;

    per (k = I; k < CASTELLA_LOCA_CELLAE; k++)
    {
        si (loca->cellae[k].usus < c->usus)
        {
            c = &loca->cellae[k];
        }
    }
    _solvere(c);
    c->piscina = piscina_generare_dynamicum("castella_loca", 262144);
    si (   c->piscina
        && castella_situs_struere(c->piscina, &loca->nuda, NIHIL,
            cella_x, cella_z, &locus))
    {
        c->forma = locus.forma;
    }
    alioquin si (c->piscina)
    {
        piscina_destruere(c->piscina);
        c->piscina = NIHIL;
    }
    c->lecta    = VERUM;
    c->cella_x  = cella_x;
    c->cella_z  = cella_z;
    redde c;
}

constans TerrenumRegio*
castella_loca_regio (
    CastellaLoca* loca,
             f32  minimum_x,
             f32  minimum_z,
             f32  maximum_x,
             f32  maximum_z)
{
    s32 prima_x;
    s32 prima_z;
    s32 ultima_x;
    s32 ultima_z;
    s32 i;
    s32 j;
    i32 numerus  = ZEPHYRUM;
    b32 nova     = FALSUM;

    si (!loca)
    {
        redde NIHIL;
    }
    castella_situs_cellam(minimum_x - CASTELLA_LOCA_MARGO,
        minimum_z - CASTELLA_LOCA_MARGO, &prima_x, &prima_z);
    castella_situs_cellam(maximum_x + CASTELLA_LOCA_MARGO,
        maximum_z + CASTELLA_LOCA_MARGO, &ultima_x, &ultima_z);
    si (   (ultima_x - prima_x + I) * (ultima_z - prima_z + I)
        > (s32)TERRENUM_FORMAE_MAXIMAE)
    {
        redde NIHIL;
    }
    loca->quaerenda = loca->nuda;
    per (j = prima_z; j <= ultima_z; j++)
    {
        per (i = prima_x; i <= ultima_x; i++)
        {
            LociCella* c = _invenire(loca, i, j);

            si (!c)
            {
                si (nova)
                {
                    redde NIHIL;
                }
                nova  = VERUM;
                c     = _legere(loca, i, j);
            }
            loca->usus++;
            c->usus = loca->usus;
            si (c->piscina)
            {
                loca->quaerenda.formae[numerus++] = c->forma;
            }
        }
    }
    redde &loca->quaerenda;
}

constans TerrenumRegio*
castella_loca_cellae (
              CastellaLoca* loca,
    constans TerrenumRegio* ceterum,
                       f32  latus,
                       s32  cella_x,
                       s32  cella_z)
{
    si (!loca)
    {
        redde ceterum;
    }
    redde castella_loca_regio(loca, (f32)cella_x * latus,
        (f32)cella_z * latus, (f32)(cella_x + I) * latus,
        (f32)(cella_z + I) * latus);
}
