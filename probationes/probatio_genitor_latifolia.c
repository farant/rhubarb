/* probatio_genitor_latifolia.c - fagus, fraxinus, tilia, corylus,
 * hedera et filices:
 * statua determinata, structura per annum eadem, folia hieme retenta,
 * mensurae cum aetate crescunt. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_cupressus.h"
#include "genitor_filix.h"
#include "genitor_hedera.h"
#include "genitor_latifolia.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include <string.h>

nomen vacuum (*Mensurator)(
      constans GenitorPetitio* petitio,
     GenitorLatifoliaMensurae* mensurae);

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_latifolia",
        (memoriae_index)IV * MXXIV * MXXIV);
}

interior i32
_triangula (
    constans Statua* s)
{
    i32 summa = ZEPHYRUM;
    i32 p;

    per (p = ZEPHYRUM; s && p < s->partium; p++)
    {
        summa += s->partes[p].indicum / III;
    }
    redde summa;
}

interior b32
_aequales (
    constans Statua* a,
    constans Statua* b)
{
    redde a && b && a->verticum == b->verticum
        && memcmp(a->positiones, b->positiones,
            (memoriae_index)a->verticum * III * magnitudo(f32))
            == ZEPHYRUM;
}

interior vacuum
_valorem (
     constans Genitor* g,
       GenitorPetitio* p,
   constans character* titulus,
                  f32  valor)
{
    CREDO_VERUM (genitor_valorem_ponere(g, p,
        genitor_parametrum_invenire(g, titulus), valor));
}

/* idem semen eadem statua; aliud alia */
/* numeri omnes finiti: comparatio cum NaN falsa est, et arbor nulla
 * C unitates excedit */
interior b32
_finita (
    constans Statua* a)
{
    i32 k;

    per (k = ZEPHYRUM; k < a->verticum * III; k++)
    {
        si (   !(a->positiones[k] > -100.0f)
            || !(a->positiones[k] < 100.0f))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_determinatum_probare (
    constans Genitor* g,
             Piscina* piscina)
{
    GenitorPetitio  p;
            Statua* a;
               i32  k;

    genitor_petitio_ordinaria(g, &p);
    a = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (a != NIHIL);
    CREDO_VERUM (_triangula(a) > C);
    CREDO_VERUM (_aequales(a, genitor_gignere(g, &p, piscina)));
    p.semen = V;
    CREDO_FALSUM (_aequales(a, genitor_gignere(g, &p, piscina)));

    /* omnes aetates, clausae et apertae (parametra I et II) */
    per (k = ZEPHYRUM; k < XII; k++)
    {
        genitor_petitio_ordinaria(g, &p);
        p.semen = k;
        si (strcmp(g->parametra[ZEPHYRUM].titulus, "aetas")
            == ZEPHYRUM)
        {
            p.valores[ZEPHYRUM]  = (f32)(k % VI) * 0.2f;
            p.valores[I]         = k < VI ? 0.0f : 1.0f;
        }
        a = genitor_gignere(g, &p, piscina);
        CREDO_VERUM (a && _finita(a));
    }
}

interior vacuum
_arborem_probare (
    constans Genitor* g,
          Mensurator  mensurator,
                 b32  retinet,
             Piscina* piscina)
{
              GenitorPetitio p;
    GenitorLatifoliaMensurae iuvenis;
    GenitorLatifoliaMensurae vetus;
                         i32 nuda;
                         i32 hieme;
                         i32 aestate;

    _determinatum_probare(g, piscina);

    CREDO_GRADUS("mensurae cum aetate crescunt");
    genitor_petitio_ordinaria(g, &p);
    _valorem(g, &p, "aetas", 0.1f);
    mensurator(&p, &iuvenis);
    _valorem(g, &p, "aetas", 1.0f);
    mensurator(&p, &vetus);
    CREDO_VERUM (vetus.altitudo > 1.8f * iuvenis.altitudo);
    CREDO_VERUM (vetus.radius_trunci > 2.0f * iuvenis.radius_trunci);
    CREDO_VERUM (vetus.coma_initium > 0.0f
        && vetus.coma_initium < vetus.altitudo);

    CREDO_GRADUS("folia: aestate plena, hieme nulla aut retenta");
    genitor_petitio_ordinaria(g, &p);
    p.tempus_anni  = GENITOR_AESTAS;
    aestate        = _triangula(genitor_gignere(g, &p, piscina));
    p.tempus_anni  = GENITOR_HIEMS;
    hieme          = _triangula(genitor_gignere(g, &p, piscina));
    _valorem(g, &p, "hiems_folia", 0.0f);
    nuda = _triangula(genitor_gignere(g, &p, piscina));
    CREDO_VERUM (nuda > ZEPHYRUM);
    CREDO_VERUM (aestate > hieme);
    CREDO_VERUM ((hieme > nuda) == retinet);
}

interior vacuum
_sectio_arbores (
    CredoContextus* contextus)
{
    Piscina* piscina = _piscina();

    (vacuum)contextus;
    CREDO_NECESSE (piscina != NIHIL);
    _arborem_probare(genitor_fagus(), genitor_fagus_mensurae, VERUM,
        piscina);
    _arborem_probare(genitor_fraxinus(), genitor_fraxinus_mensurae,
        FALSUM, piscina);
    _arborem_probare(genitor_tilia(), genitor_tilia_mensurae, FALSUM,
        piscina);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_filices (
    CredoContextus* contextus)
{
    Piscina* piscina = _piscina();

    (vacuum)contextus;
    CREDO_NECESSE (piscina != NIHIL);
    _determinatum_probare(genitor_athyrium(), piscina);
    _determinatum_probare(genitor_polystichum(), piscina);
    _determinatum_probare(genitor_phyllitis(), piscina);
    _determinatum_probare(genitor_hedera(), piscina);
    _determinatum_probare(genitor_corylus(), piscina);
    _determinatum_probare(genitor_castanea(), piscina);
    _determinatum_probare(genitor_ilex(), piscina);
    _determinatum_probare(genitor_pinea(), piscina);
    _determinatum_probare(genitor_cupressus(), piscina);
    _determinatum_probare(genitor_genista(), piscina);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "arbores", _sectio_arbores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "filices", _sectio_filices, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_latifolia", SECTIONES);
}
