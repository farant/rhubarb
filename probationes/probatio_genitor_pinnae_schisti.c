/* probatio_genitor_pinnae_schisti.c - pinnae: tenues, altae, secundum
 * directionem longae, in semine constantes */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_pinnae_schisti.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "schistus.h"
#include <string.h>

/* extensio verticum qui altiores quam 'infra' sunt */
nomen structura {
    f32 imus[III];
    f32 summus[III];
} Extensio;

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_pinnae_schisti",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_pinnae_schisti(),
        titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_pinnae_schisti(), p, k,
        valor));
}

/* pinna una recta, craticula crassa, sine dorso et ruina */
interior vacuum
_unam_petere (
    GenitorPetitio* p)
{
    genitor_petitio_ordinaria(genitor_pinnae_schisti(), p);
    _ponere(p, "numerus", 1.0f);
    _ponere(p, "longitudo", 30.0f);
    _ponere(p, "altitudo", 20.0f);
    _ponere(p, "crassitudo", 2.5f);
    _ponere(p, "cella", 1.0f);
    _ponere(p, "inclinatio", 90.0f);
    /* pinna secundum x currit, foras z */
    _ponere(p, "directio", 90.0f);
    _ponere(p, "dorsum", 0.0f);
    _ponere(p, "acumen", 0.0f);
    _ponere(p, "ruina", 0.0f);
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_pinnae_schisti(), p, piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

interior Extensio
_extendere (
    constans Statua* s,
                f32  infra)
{
    Extensio e;
         i32 k;
         i32 a;

    per (a = ZEPHYRUM; a < III; a++)
    {
        e.imus[a]    = 1000.0f;
        e.summus[a]  = -1000.0f;
    }
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        constans f32* v = s->positiones + k * III;

        per (a = ZEPHYRUM; v[I] > infra && a < III; a++)
        {
            e.imus[a]    = v[a] < e.imus[a] ? v[a] : e.imus[a];
            e.summus[a]  = v[a] > e.summus[a] ? v[a] : e.summus[a];
        }
    }
    redde e;
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Genitores index;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "pinnae_schisti")
        == genitor_pinnae_schisti());
}

interior vacuum
_sectio_tenuis (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Statua* s;
            Statua* t;
          Extensio  e;
               f32  alta     = schistus_unitates(20.0f);
           Piscina* piscina  = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _unam_petere(&p);
    s = _gignere(&p, piscina);
    t = _gignere(&p, piscina);
    CREDO_VERUM (s->verticum == t->verticum
        && memcmp(s->positiones, t->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    e = _extendere(s, 1.0f);
    CREDO_VERUM (e.summus[I] > 0.6f * alta);
    /* tabula cristae ultra finem eminere potest, non multum */
    CREDO_VERUM (e.summus[I] < 1.4f * alta);
    /* secundum x longa, secundum z tenuis */
    CREDO_VERUM (e.summus[ZEPHYRUM] - e.imus[ZEPHYRUM]
        > 3.0f * (e.summus[II] - e.imus[II]));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_plures (
    CredoContextus* c)
{
    GenitorPetitio  p;
          Extensio  una;
          Extensio  quattuor;
           Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _unam_petere(&p);
    una = _extendere(_gignere(&p, piscina), 1.0f);
    _ponere(&p, "numerus", 4.0f);
    quattuor = _extendere(_gignere(&p, piscina), 1.0f);
    CREDO_VERUM (quattuor.summus[II] - quattuor.imus[II]
        > 3.0f * (una.summus[II] - una.imus[II]));
    piscina_destruere(piscina);
}

/* inclinatio infra L gradus pro L habetur */
interior vacuum
_sectio_arduae (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Statua* s;
            Statua* t;
           Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _unam_petere(&p);
    _ponere(&p, "inclinatio", 10.0f);
    s = _gignere(&p, piscina);
    _ponere(&p, "inclinatio", 50.0f);
    t = _gignere(&p, piscina);
    CREDO_VERUM (s->verticum == t->verticum
        && memcmp(s->positiones, t->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    piscina_destruere(piscina);
}

/* acumen: crista eadem fere altitudine, sed ad fines descendit */
interior vacuum
_sectio_acumen (
    CredoContextus* c)
{
    GenitorPetitio  p;
          Extensio  gradus;
          Extensio  acies;
               f32  alta     = schistus_unitates(20.0f);
           Piscina* piscina  = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _unam_petere(&p);
    _ponere(&p, "fractura", 0.0f);
    gradus = _extendere(_gignere(&p, piscina), 0.65f * alta);
    _ponere(&p, "acumen", 1.0f);
    acies = _extendere(_gignere(&p, piscina), 0.65f * alta);
    CREDO_VERUM (acies.summus[I] > 0.8f * alta);
    CREDO_VERUM (acies.summus[I] < 1.1f * alta);
    CREDO_VERUM (acies.summus[ZEPHYRUM] - acies.imus[ZEPHYRUM]
        < 0.9f * (gradus.summus[ZEPHYRUM] - gradus.imus[ZEPHYRUM]));
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tenuis", _sectio_tenuis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plures", _sectio_plures, NIHIL, NIHIL, NIHIL, NIHIL },
    { "arduae", _sectio_arduae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acumen", _sectio_acumen, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_pinnae_schisti", SECTIONES);
}
