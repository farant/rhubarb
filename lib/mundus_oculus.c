/* mundus_oculus.c - mundus ex oculo libero (vide mundus_oculus.h) */

#include "mundus_oculus.h"
#include "dithering.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

structura MundusOculiLocus {
       constans Statua* statua;
    StereometriaMatrix* matrices;   /* quies */
         StatuaSphaera* sphaerae;
};

MundusOculiLocus*
mundus_oculi_locus_creare (
    constans Statua* locus,
            Piscina* piscina)
{
    MundusOculiLocus* l;

    si (!locus || !piscina)
    {
        redde NIHIL;
    }
    l = (MundusOculiLocus*)piscina_allocare(piscina,
        magnitudo(MundusOculiLocus));
    si (!l)
    {
        redde NIHIL;
    }
    l->statua    = locus;
    l->matrices  = (StereometriaMatrix*)piscina_allocare(piscina,
        ((memoriae_index)locus->nodorum + I)
            * magnitudo(StereometriaMatrix));
    l->sphaerae  = statua_sphaerae_partium(locus, piscina);
    si (!l->matrices || !l->sphaerae)
    {
        redde NIHIL;
    }
    statua_positura(locus, -I, 0.0f, l->matrices);
    redde l;
}

i32
mundus_oculi_locatas_parare (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
                 StatuaLocata* locatae,
                          i32  capacitas,
                          s32* corpora,
                      Piscina* piscina)
{
    constans MundusCorpus* c;
                      i32  numerus = I;
                      i32  k;

    si (   !locus || !mundus || !locatae || !piscina
        || capacitas == ZEPHYRUM
        || (mundus->corporum && !mundus->corpora)
        || (formarum && !formae))
    {
        redde ZEPHYRUM;
    }
    locatae[ZEPHYRUM].statua    = locus->statua;
    locatae[ZEPHYRUM].matrices  = locus->matrices;
    locatae[ZEPHYRUM].sphaerae  = locus->sphaerae;
    locatae[ZEPHYRUM].locatio   = stereometria_identitas();
    si (corpora)
    {
        corpora[ZEPHYRUM] = -I;
    }
    per (k = ZEPHYRUM; k < mundus->corporum
        && k < MUNDUS_OCULI_CORPORA_MAXIMA && numerus < capacitas; k++)
    {
        c = &mundus->corpora[k];
        si (   c->forma < ZEPHYRUM || (i32)c->forma >= formarum
            || !formae[c->forma].statua)
        {
            perge;
        }
        si (!mundus_corpus_locare(c, &formae[c->forma],
                &locatae[numerus], piscina))
        {
            redde ZEPHYRUM;
        }
        si (corpora)
        {
            corpora[numerus] = (s32)k;
        }
        numerus++;
    }
    redde numerus;
}

b32
mundus_oculi_scaenam_pingere (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
        constans StatuaOculus* oculus,
                          i32  latitudo,
                          i32  altitudo,
          StatuaScaenaPictura* exitus,
                      Piscina* piscina)
{
    StatuaLocata* locatae;
             s32* corpora;
              i8* dominus;
  memoriae_index  pixela;
  memoriae_index  p;
             i32  numerus;
             i32  k;

    si (!locus || !mundus || !oculus || !exitus || !piscina)
    {
        redde FALSUM;
    }
    locatae = (StatuaLocata*)piscina_allocare(piscina,
        ((memoriae_index)mundus->corporum + I)
            * magnitudo(StatuaLocata));
    corpora = (s32*)piscina_allocare(piscina,
        ((memoriae_index)mundus->corporum + I) * magnitudo(s32));
    /* dominus[n]: quid locata n in tectum scribat */
    dominus = (i8*)piscina_allocare(piscina,
        (memoriae_index)mundus->corporum + II);
    si (!locatae || !corpora || !dominus)
    {
        redde FALSUM;
    }
    numerus = mundus_oculi_locatas_parare(locus, mundus, formae,
        formarum, locatae, mundus->corporum + I, corpora, piscina);
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    dominus[ZEPHYRUM]  = ZEPHYRUM;
    dominus[I]         = (i8)MUNDUS_OCULI_TECTUM_LOCI;
    per (k = I; k < numerus; k++)
    {
        dominus[k + I] = (i8)(MUNDUS_OCULI_TECTUM_CORPORIS
            + corpora[k]);
    }
    si (!statua_scaenam_pingere_oculo(locatae, numerus, oculus,
            latitudo, altitudo, exitus, piscina))
    {
        redde FALSUM;
    }
    pixela = (memoriae_index)latitudo * altitudo;
    per (p = ZEPHYRUM; p < pixela; p++)
    {
        exitus->tectum[p] = dominus[exitus->tectum[p]];
    }
    redde VERUM;
}

b32
mundus_oculi_picturam_redigere (
    constans StatuaScaenaPictura* pictura,
                    constans b32* activi,
                              i8  fundus,
                              i8* indices,
                         Piscina* piscina)
{
    DitheringFructus fructus;
      memoriae_index pixela;
      memoriae_index p;

    si (!pictura || !activi || !indices || !piscina)
    {
        redde FALSUM;
    }
    si (pictura->latitudo == ZEPHYRUM || pictura->altitudo == ZEPHYRUM)
    {
        redde VERUM;
    }
    si (!pictura->rgba || !pictura->tectum)
    {
        redde FALSUM;
    }
    fructus = dithering_atkinson_colorum(pictura->rgba,
        pictura->latitudo, pictura->altitudo, activi, piscina);
    si (!fructus.successus || !fructus.indices)
    {
        redde FALSUM;
    }
    pixela = (memoriae_index)pictura->latitudo * pictura->altitudo;
    per (p = ZEPHYRUM; p < pixela; p++)
    {
        indices[p] = pictura->tectum[p] ? fructus.indices[p] : fundus;
    }
    redde VERUM;
}

b32
mundus_oculi_quadrum_pingere (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
        constans StatuaOculus* oculus,
                 constans b32* activi,
                           i8  fundus,
                          i32  latitudo,
                          i32  altitudo,
                           i8* indices,
                      Piscina* piscina)
{
    StatuaScaenaPictura pictura;

    si (!activi || !indices)
    {
        redde FALSUM;
    }
    redde mundus_oculi_scaenam_pingere(locus, mundus, formae, formarum,
            oculus, latitudo, altitudo, &pictura, piscina)
        && mundus_oculi_picturam_redigere(&pictura, activi, fundus,
               indices, piscina);
}
