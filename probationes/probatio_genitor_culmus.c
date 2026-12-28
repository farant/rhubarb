/* probatio_genitor_culmus.c - ammophila et typha: statua determinata,
 * figura per annum eadem, parametra singula quid mutent, ventus. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_culmus.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include <string.h>

#define CLARA    ZEPHYRUM
#define OBSCURA  I
#define SPICA    II

nomen structura {
    f32 imum[III];
    f32 summum[III];
    i32 triangula;
} Fines;

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_culmus",
        (memoriae_index)IV * MXXIV * MXXIV);
}

/* fines verticum materiae datae */
interior Fines
_fines (
    constans Statua* s,
                s32  materia)
{
    Fines f;
      i32 p;
      i32 k;
      i32 c;

    f.triangula = ZEPHYRUM;
    per (c = ZEPHYRUM; c < III; c++)
    {
        f.imum[c]    = 1000.0f;
        f.summum[c]  = -1000.0f;
    }
    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        si (s->partes[p].materia != materia)
        {
            perge;
        }
        f.triangula += s->partes[p].indicum / III;
        per (k = ZEPHYRUM; k < s->partes[p].indicum; k++)
        {
            constans f32* v = s->positiones
                + s->indices[s->partes[p].index_primus + k] * III;

            per (c = ZEPHYRUM; c < III; c++)
            {
                f.imum[c]    = v[c] < f.imum[c] ? v[c] : f.imum[c];
                f.summum[c]  = v[c] > f.summum[c] ? v[c] : f.summum[c];
            }
        }
    }
    redde f;
}

interior b32
_figurae_aequales (
    constans Statua* a,
    constans Statua* b)
{
    redde a && b && a->verticum == b->verticum
        && memcmp(a->positiones, b->positiones,
            (memoriae_index)a->verticum * III * magnitudo(f32))
            == ZEPHYRUM;
}

/* statua ordinaria cum parametro uno mutato */
interior Statua*
_cum_parametro (
      constans Genitor* g,
    constans character* titulus,
                   f32  valor,
               Piscina* piscina)
{
    GenitorPetitio p;

    genitor_petitio_ordinaria(g, &p);
    CREDO_VERUM (genitor_valorem_ponere(g, &p,
        genitor_parametrum_invenire(g, titulus), valor));
    redde genitor_gignere(g, &p, piscina);
}

/* quod ambobus commune est */
interior vacuum
_herbam_probare (
    constans Genitor* g,
             Piscina* piscina)
{
    GenitorPetitio  p;
            Statua* a;
            Statua* b;
             Fines  fa;
             Fines  fb;

    genitor_petitio_ordinaria(g, &p);
    a = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (a != NIHIL);
    CREDO_VERUM (_figurae_aequales(a, genitor_gignere(g, &p,
        piscina)));
    p.semen = V;
    CREDO_FALSUM (_figurae_aequales(a, genitor_gignere(g, &p,
        piscina)));

    CREDO_GRADUS("per annum: figura eadem, color alius");
    p.semen        = ZEPHYRUM;
    p.tempus_anni  = GENITOR_HIEMS;
    b              = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (b != NIHIL);
    CREDO_VERUM (_figurae_aequales(a, b));
    CREDO_VERUM (memcmp(a->materiae[CLARA].color,
        b->materiae[CLARA].color, magnitudo(a->materiae[CLARA].color))
        != ZEPHYRUM);
    CREDO_VERUM (a->materiae[CLARA].ventosa > 0.0f);

    CREDO_GRADUS("parametra: quidque quod dicit mutat");
    fa = _fines(a, CLARA);
    fb = _fines(_cum_parametro(g, "altitudo", 1.4f, piscina), CLARA);
    CREDO_VERUM (fb.summum[I] > fa.summum[I] * 1.2f);
    fa = _fines(_cum_parametro(g, "folia", 20.0f, piscina), CLARA);
    fb = _fines(_cum_parametro(g, "folia", 40.0f, piscina), CLARA);
    CREDO_AEQUALIS_I32 (fb.triangula, fa.triangula * II);
    fa = _fines(_cum_parametro(g, "arcus", 0.0f, piscina), CLARA);
    fb = _fines(_cum_parametro(g, "arcus", 1.0f, piscina), CLARA);
    CREDO_VERUM (fb.summum[I] < fa.summum[I] * 0.95f);
    CREDO_VERUM (fb.summum[II] > fa.summum[II]);
    fa = _fines(_cum_parametro(g, "diffusio", 1.0f, piscina), CLARA);
    fb = _fines(_cum_parametro(g, "diffusio", 3.0f, piscina), CLARA);
    CREDO_VERUM (fb.summum[II] > fa.summum[II] + 0.1f);
    CREDO_FALSUM (_figurae_aequales(a,
        _cum_parametro(g, "latitudo", 1.5f, piscina)));

    CREDO_GRADUS("spicae: nullae aut supra folia");
    fa = _fines(_cum_parametro(g, "spicae", 0.0f, piscina), SPICA);
    CREDO_AEQUALIS_I32 (fa.triangula, ZEPHYRUM);
    fa = _fines(_cum_parametro(g, "spicae", 0.5f, piscina), SPICA);
    fb = _fines(_cum_parametro(g, "spicae", 1.0f, piscina), SPICA);
    CREDO_VERUM (fa.triangula > ZEPHYRUM);
    CREDO_VERUM (fb.triangula > fa.triangula);

    CREDO_GRADUS("ventus ad +x flectit");
    fa = _fines(_cum_parametro(g, "ventus", 0.0f, piscina), CLARA);
    fb = _fines(_cum_parametro(g, "ventus", 1.0f, piscina), CLARA);
    CREDO_VERUM (fa.summum[ZEPHYRUM] < -fa.imum[ZEPHYRUM] * 1.4f);
    CREDO_VERUM (-fa.imum[ZEPHYRUM] < fa.summum[ZEPHYRUM] * 1.4f);
    CREDO_VERUM (fb.summum[ZEPHYRUM] > -fb.imum[ZEPHYRUM] * 2.0f);
    CREDO_VERUM (fb.summum[ZEPHYRUM] > fa.summum[ZEPHYRUM] + 0.2f);
    fa = _fines(_cum_parametro(g, "ventus", 0.0f, piscina), SPICA);
    fb = _fines(_cum_parametro(g, "ventus", 1.0f, piscina), SPICA);
    CREDO_VERUM (fb.summum[ZEPHYRUM] > fa.summum[ZEPHYRUM] + 0.2f);
}

interior vacuum
_sectio_ammophila (
    CredoContextus* c)
{
           Piscina* piscina = _piscina();
    GenitorPetitio  p;
             Fines  f;

    (vacuum)c;
    _herbam_probare(genitor_ammophila(), piscina);
    CREDO_GRADUS("ammophila: dimidia persona, ex harena surgit");
    genitor_petitio_ordinaria(genitor_ammophila(), &p);
    f = _fines(genitor_gignere(genitor_ammophila(), &p, piscina),
        CLARA);
    CREDO_VERUM (f.summum[I] > 0.6f && f.summum[I] < 1.4f);
    CREDO_VERUM (f.imum[I] < 0.0f && f.imum[I] > -0.5f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_typha (
    CredoContextus* c)
{
           Piscina* piscina = _piscina();
    GenitorPetitio  p;
             Fines  f;
             Fines  clava;

    (vacuum)c;
    _herbam_probare(genitor_typha(), piscina);
    CREDO_GRADUS("typha: persona fere, pes sub aqua, clava alta");
    genitor_petitio_ordinaria(genitor_typha(), &p);
    f = _fines(genitor_gignere(genitor_typha(), &p, piscina), CLARA);
    clava = _fines(genitor_gignere(genitor_typha(), &p, piscina),
        SPICA);
    CREDO_VERUM (f.summum[I] > 1.6f && f.summum[I] < 2.5f);
    CREDO_VERUM (f.imum[I] < -0.3f);
    CREDO_VERUM (clava.imum[I] > 1.0f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Genitores index;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "ammophila")
        == genitor_ammophila());
    CREDO_VERUM (genitores_invenire(&index, "typha")
        == genitor_typha());
    CREDO_VERUM (genitor_ammophila() != genitor_typha());
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ammophila", _sectio_ammophila, NIHIL, NIHIL, NIHIL, NIHIL },
    { "typha", _sectio_typha, NIHIL, NIHIL, NIHIL, NIHIL },
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_culmus", SECTIONES);
}
