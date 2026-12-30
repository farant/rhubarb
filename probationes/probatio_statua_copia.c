/* probatio_statua_copia.c - copia compacta: eadem ad octetum, sine
 * vinculo ad fontem; pixela communia mutuata
 */
#include "latina.h"
#include "credo.h"
#include "genitor.h"
#include "genitor_betula.h"
#include "statua_copia.h"
#include "statua_structor.h"
#include <stdio.h>
#include <string.h>

#define IDEM(a, b, numerus)                                            \
    (memcmp((a), (b), (memoriae_index)(numerus) * magnitudo(*(a)))     \
        == ZEPHYRUM)

interior vacuum
_sectio_arbor (
    CredoContextus* c)
{
     constans Genitor* g     = genitor_betula();
       GenitorPetitio  petitio;
              Piscina* fons  = piscina_generare_dynamicum("fons",
                  (memoriae_index)MXXIV * MXXIV);
              Piscina* arta  = piscina_generare_dynamicum("arta",
                  (memoriae_index)MXXIV);
               Statua* a;
               Statua* b;
                  i32  k;
       memoriae_index  mensura;

    (vacuum)c;
    CREDO_NECESSE(g && fons && arta);
    genitor_petitio_ordinaria(g, &petitio);
    a = genitor_gignere(g, &petitio, fons);
    CREDO_NECESSE(a != NIHIL);

    CREDO_GRADUS("copia eadem est, alibi iacet");
    b = statua_copiare(a, NIHIL, ZEPHYRUM, arta);
    CREDO_NECESSE(b != NIHIL);
    CREDO_AEQUALIS_I32(b->verticum, a->verticum);
    CREDO_AEQUALIS_I32(b->indicum, a->indicum);
    CREDO_VERUM(b->positiones != a->positiones);
    CREDO_VERUM(b->indices != a->indices);
    CREDO_VERUM(IDEM(a->positiones, b->positiones, a->verticum * III));
    CREDO_VERUM(IDEM(a->normales, b->normales, a->verticum * III));
    CREDO_VERUM(IDEM(a->coordinatae, b->coordinatae,
        a->verticum * II));
    CREDO_VERUM(IDEM(a->indices, b->indices, a->indicum));
    CREDO_VERUM(IDEM(a->nodi, b->nodi, a->nodorum));
    CREDO_VERUM(IDEM(a->ordo, b->ordo, a->nodorum));
    CREDO_VERUM(IDEM(a->partes, b->partes, a->partium));
    CREDO_VERUM(IDEM(a->materiae, b->materiae, a->materiarum));
    CREDO_VERUM(a->radius == b->radius);
    per (k = ZEPHYRUM; k < a->texturarum; k++)
    {
        CREDO_VERUM(a->texturae[k].pixela != b->texturae[k].pixela);
        CREDO_VERUM(IDEM(a->texturae[k].pixela, b->texturae[k].pixela,
            a->texturae[k].latitudo * a->texturae[k].altitudo * IV));
    }

    CREDO_GRADUS("minor est quam labor genitoris");
    mensura = statua_copiae_mensura(a, NIHIL, ZEPHYRUM);
    imprimere("    labor %lu, copia %lu octeti\n",
        (insignatus longus)piscina_summa_usus(fons),
        (insignatus longus)mensura);
    CREDO_VERUM(mensura < piscina_summa_usus(fons));

    CREDO_GRADUS("fonte destructo copia vivit");
    piscina_destruere(fons);
    CREDO_VERUM(statua_finire(b, arta));
    piscina_destruere(arta);
}

interior vacuum
_sectio_communia (
    CredoContextus* c)
{
           StatuaStructor* structor =
               statua_structor_creare(c->piscina);
                       i8  pixela[LXIV];
              constans i8* communia[I];
                    Imago  imago;
                   Statua* a;
                   Statua* b;
                      s32  materia;
       StereometriaVector  sursum = stereometria_vector(0.0f, 1.0f,
           0.0f);

    memset(pixela, CC, magnitudo(pixela));
    imago.pixela    = pixela;
    imago.latitudo  = IV;
    imago.altitudo  = IV;
    materia = statua_structor_materia_texturae(structor,
        &imago);
    CREDO_NECESSE(materia >= ZEPHYRUM);
    statua_structor_triangulum(structor, materia,
        stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(1.0f, 0.0f, 0.0f), sursum,
        stereometria_vector(0.0f, 0.0f, -1.0f), NIHIL);
    a = statua_structor_finire(structor);
    CREDO_NECESSE(a && a->texturarum == I);
    a->texturae[ZEPHYRUM].pixela = pixela;

    CREDO_GRADUS("pixela nominata mutuantur, cetera copiantur");
    communia[ZEPHYRUM]  = pixela;
    b                   = statua_copiare(a, communia, I, c->piscina);
    CREDO_NECESSE(b != NIHIL);
    CREDO_VERUM(b->texturae[ZEPHYRUM].pixela == pixela);
    CREDO_VERUM(statua_copiae_mensura(a, communia, I)
        < statua_copiae_mensura(a, NIHIL, ZEPHYRUM));
    b = statua_copiare(a, NIHIL, ZEPHYRUM, c->piscina);
    CREDO_NECESSE(b != NIHIL);
    CREDO_VERUM(b->texturae[ZEPHYRUM].pixela != pixela);

    CREDO_GRADUS("nihil ex nihilo");
    CREDO_NIHIL(statua_copiare(NIHIL, NIHIL, ZEPHYRUM, c->piscina));
    CREDO_VERUM(statua_copiae_mensura(NIHIL, NIHIL, ZEPHYRUM)
        == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "arbor", _sectio_arbor, NIHIL, NIHIL, NIHIL, NIHIL },
    { "communia", _sectio_communia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_copia", SECTIONES);
}
