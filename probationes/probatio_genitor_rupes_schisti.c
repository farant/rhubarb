/* probatio_genitor_rupes_schisti.c - rupes schisti: vultus ex nutu
 * nascitur; acervus ad pedem plerumque planus iacet. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_rupes_schisti.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "schistus.h"
#include "schistus_petra.h"
#include "schistus_ruina.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_rupes_schisti",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_rupes_schisti(),
        titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_rupes_schisti(), p, k,
        valor));
}

/* rupes parva, craticula crassa: probatio celeris */
interior vacuum
_parvam_petere (
    GenitorPetitio* p,
               f32  nutus)
{
    genitor_petitio_ordinaria(genitor_rupes_schisti(), p);
    _ponere(p, "longitudo", 40.0f);
    _ponere(p, "altitudo", 24.0f);
    _ponere(p, "cella", 1.0f);
    _ponere(p, "inclinatio", 60.0f);
    _ponere(p, "ruina", 0.0f);
    _ponere(p, "nutus", nutus);
    /* rupes ordinaria paulum obliqua stat: hic recta, ut normalis nota
     * sit */
    _ponere(p, "directio", 0.0f);
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_rupes_schisti(), p, piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

/* pars areae frontis (quae ad +z spectat) cuius normalis prope
 * directionem datam est */
interior f32
_pars_frontis (
      constans Statua* s,
   StereometriaVector  directio)
{
    f32 tota   = 0.0f;
    f32 versa  = 0.0f;
    i32 k;
    i32 a;

    per (k = ZEPHYRUM; k + II < s->indicum; k += III)
    {
        StereometriaVector p[III];
        StereometriaVector n;
                       f32 area;

        per (a = ZEPHYRUM; a < III; a++)
        {
            constans f32* v = s->positiones + s->indices[k + a] * III;

            p[a] = stereometria_vector(v[ZEPHYRUM], v[I], v[II]);
        }
        n = stereometria_crux(stereometria_subtrahere(p[I],
            p[ZEPHYRUM]), stereometria_subtrahere(p[II],
            p[ZEPHYRUM]));
        area = stereometria_longitudo(n);
        si (n.z > 0.2f * area)
        {
            tota += area;
            versa += stereometria_productum(n, directio)
                > 0.97f * area ? area : 0.0f;
        }
    }
    redde tota > 0.0f ? versa / tota : 0.0f;
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Genitores index;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "rupes_schisti")
        == genitor_rupes_schisti());
}

interior vacuum
_sectio_nutus (
    CredoContextus* c)
{
    /* inclinatio 60: planum laminae foras spectat (0, 1/2, r3/2);
     * margines fracti XXX gradus ab eo absunt, non eodem */
    StereometriaVector lamina = stereometria_normalizare(
        stereometria_vector(0.0f, 0.5f, 0.8660254f));
        GenitorPetitio  p;
                Statua* s;
                Statua* t;
                   f32  foras;
                   f32  latus;
                   f32  intus;
               Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvam_petere(&p, 0.0f);
    s      = _gignere(&p, piscina);
    t      = _gignere(&p, piscina);
    foras  = _pars_frontis(s, lamina);
    CREDO_VERUM (s->verticum == t->verticum
        && memcmp(s->positiones, t->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    _parvam_petere(&p, 90.0f);
    latus = _pars_frontis(_gignere(&p, piscina), lamina);
    _parvam_petere(&p, 180.0f);
    intus = _pars_frontis(_gignere(&p, piscina), lamina);
    /* foras: clivus lamina ipsa; alibi eo nihil fere spectat */
    CREDO_VERUM (foras > 0.5f);
    CREDO_VERUM (foras > 3.0f * latus);
    CREDO_VERUM (foras > 3.0f * intus);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_vestis (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Statua* nuda;
            Statua* cum_ruina;
            Statua* vestita;
           Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvam_petere(&p, 180.0f);
    nuda = _gignere(&p, piscina);
    _ponere(&p, "ruina", 0.6f);
    cum_ruina = _gignere(&p, piscina);
    _ponere(&p, "vestis", 1.0f);
    vestita = _gignere(&p, piscina);
    CREDO_AEQUALIS_I32 (nuda->materiarum, I);
    CREDO_AEQUALIS_I32 (vestita->materiarum, VI);
    CREDO_VERUM (cum_ruina->indicum > nuda->indicum);
    CREDO_AEQUALIS_I32 (cum_ruina->indicum, vestita->indicum);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_ruina (
    CredoContextus* c)
{
     constans Genitor* g = genitor_rupes_schisti();
       GenitorPetitio  p;
        SchistusPetra  petra;
       SchistusVestis  vestis;
        SchistusRuina  ruina;
       StatuaStructor* structor;
                  i32  n;
              Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    genitor_petitio_ordinaria(g, &p);
    CREDO_VERUM (schistus_petram_parare(p.valores, I, &petra));
    structor = statua_structor_creare(piscina);
    CREDO_VERUM (schistus_vestem_parare(&petra, VERUM, structor,
        piscina, &vestis));
    ruina.pes = stereometria_vector(0.0f, 0.0f, 0.0f);
    ruina.secundum = stereometria_vector(1.0f, 0.0f, 0.0f);
    ruina.foras = stereometria_vector(0.0f, 0.0f, 1.0f);
    ruina.longa = 10.0f;
    ruina.alta = 3.0f;
    ruina.tabula = 3.0f;
    ruina.semen = I;
    n = schistus_ruinam_struere(&ruina, &vestis, structor);
    CREDO_VERUM (n > XX);
    CREDO_VERUM (statua_structor_triangula(structor) > n * XX);
    ruina.alta = 0.0f;
    CREDO_AEQUALIS_I32 (schistus_ruinam_struere(&ruina, &vestis,
        structor), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (schistus_ruinam_struere(NIHIL, &vestis,
        structor), ZEPHYRUM);
    CREDO_FALSUM (schistus_petram_parare(p.valores, I, NIHIL));
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nutus", _sectio_nutus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vestis", _sectio_vestis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ruina", _sectio_ruina, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_rupes_schisti", SECTIONES);
}
