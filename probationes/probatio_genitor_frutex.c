/* probatio_genitor_frutex.c - vaccinium: tapes et frutex, tempora
 * anni, bacae, ventus, parametra singula. */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_frutex.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include <string.h>

/* ordo materiarum genitoris */
#define VIRGAE   ZEPHYRUM
#define CLARA    I
#define OBSCURA  II
#define BACAE    III

nomen structura {
    f32 imum[III];
    f32 summum[III];
    i32 triangula;
} Fines;

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_genitor_frutex",
        (memoriae_index)IV * MXXIV * MXXIV);
}

/* fines verticum materiarum prima .. ultima */
interior Fines
_fines (
    constans Statua* s,
                s32  prima,
                s32  ultima)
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
        si (   s->partes[p].materia < prima
            || s->partes[p].materia > ultima)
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

/* vaccinium ordinarium cum parametro uno et tempore datis */
interior Statua*
_vaccinium (
    constans character* titulus,
                   f32  valor,
                   f32  tempus_anni,
               Piscina* piscina)
{
    constans Genitor* g = genitor_vaccinium();
      GenitorPetitio  p;
              Statua* s;

    genitor_petitio_ordinaria(g, &p);
    p.tempus_anni = tempus_anni;
    CREDO_VERUM (genitor_valorem_ponere(g, &p,
        genitor_parametrum_invenire(g, titulus), valor));
    s = genitor_gignere(g, &p, piscina);
    CREDO_NECESSE (s != NIHIL);
    redde s;
}

interior b32
_fines_aequales (
    Fines a,
    Fines b)
{
    redde memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM;
}

interior vacuum
_sectio_statura (
    CredoContextus* c)
{
           Piscina* piscina = _piscina();
    GenitorPetitio  p;
             Fines  tapes;
             Fines  frutex;
            Statua* a;
            Statua* b;

    (vacuum)c;
    tapes = _fines(_vaccinium("statura", 0.0f, GENITOR_AESTAS,
        piscina), VIRGAE, OBSCURA);
    frutex = _fines(_vaccinium("statura", 1.0f, GENITOR_AESTAS,
        piscina), VIRGAE, OBSCURA);
    /* tapes: infra genu, latior quam altus */
    CREDO_VERUM (tapes.summum[I] < 0.7f);
    CREDO_VERUM (tapes.summum[ZEPHYRUM] - tapes.imum[ZEPHYRUM]
        > tapes.summum[I] * 1.8f);
    /* frutex: statura personae */
    CREDO_VERUM (frutex.summum[I] > 1.6f && frutex.summum[I] < 2.8f);
    CREDO_VERUM (frutex.imum[I] < 0.0f && frutex.imum[I] > -0.2f);

    CREDO_GRADUS("determinatum; semen aliud, frutex alius");
    genitor_petitio_ordinaria(genitor_vaccinium(), &p);
    a = genitor_gignere(genitor_vaccinium(), &p, piscina);
    b = genitor_gignere(genitor_vaccinium(), &p, piscina);
    CREDO_NECESSE (a != NIHIL && b != NIHIL);
    CREDO_AEQUALIS_I32 (a->verticum, b->verticum);
    CREDO_VERUM (memcmp(a->positiones, b->positiones,
        (memoriae_index)a->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    p.semen  = V;
    b        = genitor_gignere(genitor_vaccinium(), &p, piscina);
    CREDO_FALSUM (_fines_aequales(_fines(a, VIRGAE, VIRGAE),
        _fines(b, VIRGAE, VIRGAE)));
    piscina_destruere(piscina);
}

interior vacuum
_sectio_tempora (
    CredoContextus* c)
{
     Piscina* piscina = _piscina();
      Statua* ver = _vaccinium("bacae", 1.0f, GENITOR_VER, piscina);
      Statua* aestas  = _vaccinium("bacae", 1.0f, GENITOR_AESTAS,
          piscina);
      Statua* autumnus = _vaccinium("bacae", 1.0f, GENITOR_AUTUMNUS,
          piscina);
      Statua* hiems   = _vaccinium("bacae", 1.0f, GENITOR_HIEMS,
          piscina);
       Fines folia;
       Fines bacae;

    (vacuum)c;
    CREDO_GRADUS("folia: aestate plena, vere rara, hieme nulla");
    folia = _fines(aestas, CLARA, OBSCURA);
    CREDO_VERUM (_fines(ver, CLARA, OBSCURA).triangula
        < folia.triangula);
    CREDO_VERUM (_fines(ver, CLARA, OBSCURA).triangula > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_fines(hiems, CLARA, OBSCURA).triangula,
        ZEPHYRUM);

    CREDO_GRADUS("autumnus ruber, aestas viridis");
    CREDO_VERUM (autumnus->materiae[CLARA].color[ZEPHYRUM]
        > autumnus->materiae[CLARA].color[I] * 2.0f);
    CREDO_VERUM (aestas->materiae[CLARA].color[I]
        > aestas->materiae[CLARA].color[ZEPHYRUM]);

    CREDO_GRADUS("virgae per annum eaedem");
    CREDO_VERUM (_fines_aequales(_fines(aestas, VIRGAE, VIRGAE),
        _fines(hiems, VIRGAE, VIRGAE)));
    CREDO_VERUM (_fines_aequales(_fines(aestas, VIRGAE, VIRGAE),
        _fines(ver, VIRGAE, VIRGAE)));

    CREDO_GRADUS("bacae: aestate solum, in coma non in aere");
    bacae = _fines(aestas, BACAE, BACAE);
    CREDO_VERUM (bacae.triangula > ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_fines(ver, BACAE, BACAE).triangula,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_fines(autumnus, BACAE, BACAE).triangula,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_fines(hiems, BACAE, BACAE).triangula,
        ZEPHYRUM);
    CREDO_VERUM (bacae.summum[ZEPHYRUM]
        < folia.summum[ZEPHYRUM] + 0.08f);
    CREDO_VERUM (bacae.imum[ZEPHYRUM] > folia.imum[ZEPHYRUM] - 0.08f);
    CREDO_VERUM (bacae.summum[I] < folia.summum[I] + 0.08f);
    CREDO_AEQUALIS_I32 (_fines(_vaccinium("bacae", 0.0f,
        GENITOR_AESTAS, piscina), BACAE, BACAE).triangula, ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_parametra (
    CredoContextus* c)
{
     Piscina* piscina = _piscina();
       Fines  a;
       Fines  b;

    (vacuum)c;
    a = _fines(_vaccinium("altitudo", 1.0f, GENITOR_HIEMS, piscina),
        VIRGAE, VIRGAE);
    b = _fines(_vaccinium("altitudo", 1.5f, GENITOR_HIEMS, piscina),
        VIRGAE, VIRGAE);
    CREDO_F32_PROXIMUS (b.summum[I], a.summum[I] * 1.5f, 0.01f);
    b = _fines(_vaccinium("latitudo", 1.5f, GENITOR_HIEMS, piscina),
        VIRGAE, VIRGAE);
    CREDO_VERUM (b.summum[ZEPHYRUM] > a.summum[ZEPHYRUM] * 1.35f);
    a = _fines(_vaccinium("caules", 6.0f, GENITOR_HIEMS, piscina),
        VIRGAE, VIRGAE);
    b = _fines(_vaccinium("caules", 12.0f, GENITOR_HIEMS, piscina),
        VIRGAE, VIRGAE);
    CREDO_AEQUALIS_I32 (b.triangula, a.triangula * II);
    a = _fines(_vaccinium("folia_densitas", 0.6f, GENITOR_AESTAS,
        piscina), CLARA, OBSCURA);
    b = _fines(_vaccinium("folia_densitas", 1.5f, GENITOR_AESTAS,
        piscina), CLARA, OBSCURA);
    CREDO_AEQUALIS_I32 (b.triangula, a.triangula);
    CREDO_VERUM (b.summum[II] > a.summum[II] + 0.1f);

    CREDO_GRADUS("ventus ad +x flectit, omnia simul");
    a = _fines(_vaccinium("ventus", 0.0f, GENITOR_AESTAS, piscina),
        VIRGAE, VIRGAE);
    b = _fines(_vaccinium("ventus", 1.0f, GENITOR_AESTAS, piscina),
        VIRGAE, VIRGAE);
    CREDO_VERUM (b.summum[ZEPHYRUM] > a.summum[ZEPHYRUM] + 0.3f);
    CREDO_VERUM (_vaccinium("ventus", 0.0f, GENITOR_AESTAS, piscina)
        ->materiae[VIRGAE].ventosa > 0.0f);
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
    CREDO_VERUM (genitores_invenire(&index, "vaccinium")
        == genitor_vaccinium());
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "statura", _sectio_statura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _sectio_tempora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "parametra", _sectio_parametra, NIHIL, NIHIL, NIHIL, NIHIL },
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_frutex", SECTIONES);
}
