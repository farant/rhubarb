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
    /* opus unum: castellum cellae petitae */
          Opifices* opifices;
   OpificisTessera  tessera;
               s32  petita_x;
               s32  petita_z;
               i32  tenentes;
               i32  tenenda_ab;   /* usus hoc recentior: tenetur */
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

nomen structura {
    TerrenumRegio nuda;
              s32 cella_x;
              s32 cella_z;
} LociIngressus;

nomen structura {
              b32 adest;
    TerrenumForma forma;
} LociExitus;

interior vacuum*
_struere_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans LociIngressus* i = (constans LociIngressus*)ingressus;
        CastellaSitusLocus  locus;
                LociExitus* e;

    (vacuum)contextus;
    e = (LociExitus*)piscina_conari_allocare(piscina, magnitudo(*e));
    si (!e)
    {
        redde NIHIL;
    }
    memset(e, ZEPHYRUM, magnitudo(*e));
    si (castella_situs_struere(piscina, &i->nuda, NIHIL, i->cella_x,
        i->cella_z, &locus))
    {
        e->adest = VERUM;
        e->forma = locus.forma;
    }
    redde e;
}

interior LociCella*
_vetustissima (
    CastellaLoca* loca)
{
    LociCella* c = &loca->cellae[ZEPHYRUM];
          i32  k;

    per (k = I; k < CASTELLA_LOCA_CELLAE; k++)
    {
        si (loca->cellae[k].usus < c->usus)
        {
            c = &loca->cellae[k];
        }
    }
    redde c;
}

/* locus vetustissimae vacuus est, aut nemo eum tenet */
interior b32
_locus_cedit (
    CastellaLoca* loca)
{
    constans LociCella* c = _vetustissima(loca);

    redde loca->tenentes == ZEPHYRUM || !c->lecta
        || c->usus <= loca->tenenda_ab;
}

/* locus vetustissimae solvitur; cella ibi sine castello lecta est */
interior LociCella*
_locum_parare (
    CastellaLoca* loca,
             s32  cella_x,
             s32  cella_z)
{
    LociCella* c = _vetustissima(loca);

    _solvere(c);
    c->lecta    = VERUM;
    c->cella_x  = cella_x;
    c->cella_z  = cella_z;
    redde c;
}

/* cella nova loco vetustissimae. Memoria deficiente
 * sine castello legitur (hospes numquam in aeternum exspectat) */
interior LociCella*
_legere (
    CastellaLoca* loca,
             s32  cella_x,
             s32  cella_z)
{
             LociCella* c = _locum_parare(loca, cella_x, cella_z);
    CastellaSitusLocus  locus;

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
    redde c;
}

/* castellum in filo operario petere, aut paratum recipere */
interior vacuum
_petere (
    CastellaLoca* loca,
             s32  cella_x,
             s32  cella_z)
{
    LociIngressus ingressus;

    si (loca->tessera)
    {
           vacuum* exitus   = NIHIL;
          Piscina* piscina  = NIHIL;
        LociCella* c;

        si (   !_locus_cedit(loca)
            || !opifices_metere(loca->opifices, loca->tessera, &exitus,
                &piscina))
        {
            redde;
        }
        loca->tessera = ZEPHYRUM;
        c = _locum_parare(loca, loca->petita_x, loca->petita_z);
        /* recens petita non statim vetustissima sit */
        loca->usus++;
        c->usus = loca->usus;
        si (exitus && ((constans LociExitus*)exitus)->adest)
        {
            c->forma    = ((constans LociExitus*)exitus)->forma;
            c->piscina  = piscina;
        }
        alioquin si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde;
    }
    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.nuda     = loca->nuda;
    ingressus.cella_x  = cella_x;
    ingressus.cella_z  = cella_z;
    loca->tessera      = opifices_mittere(loca->opifices, _struere_opus,
        &ingressus, magnitudo(ingressus), 262144);
    loca->petita_x = cella_x;
    loca->petita_z = cella_z;
}

vacuum
castella_loca_opifices_ponere (
    CastellaLoca* loca,
        Opifices* opifices)
{
    si (!loca)
    {
        redde;
    }
    si (loca->tessera)
    {
        opifices_abicere(loca->opifices, loca->tessera);
        loca->tessera = ZEPHYRUM;
    }
    loca->opifices = opifices;
}

Opifices*
castella_loca_opifices (
    constans CastellaLoca* loca)
{
    redde loca ? loca->opifices : NIHIL;
}

vacuum
castella_loca_tenere (
    CastellaLoca* loca)
{
    si (loca)
    {
        /* castella regionis modo redditae ultima sunt quae usa sunt */
        si (loca->tenentes == ZEPHYRUM)
        {
            loca->tenenda_ab = loca->usus > TERRENUM_FORMAE_MAXIMAE
                ? loca->usus - TERRENUM_FORMAE_MAXIMAE : ZEPHYRUM;
        }
        loca->tenentes++;
    }
}

vacuum
castella_loca_dimittere (
    CastellaLoca* loca)
{
    si (loca && loca->tenentes > ZEPHYRUM)
    {
        loca->tenentes--;
    }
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
                si (loca->opifices)
                {
                    _petere(loca, i, j);
                    c = _invenire(loca, i, j);
                    si (!c)
                    {
                        redde NIHIL;
                    }
                }
                alioquin si (!_locus_cedit(loca))
                {
                    redde NIHIL;
                }
                alioquin
                {
                    c = _legere(loca, i, j);
                }
                nova = VERUM;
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
