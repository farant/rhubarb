/* probatio_superficies.c - tabula stratorum: creatio, mixtio per
 * velum, illuminatio, et finis in tres imagines (color, relevum ex
 * altitudine cum repetitione, physica). */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "superficies.h"
#include "fixus.h"

#define UNUM   FIXUS_UNUM
#define LATUS  XVI

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_superficies",
        (memoriae_index)II * MXXIV * MXXIV);
}

interior s32
_octetus (
    constans Imago* imago,
               i32  x,
               i32  y,
               i32  canalis)
{
    redde (s32)imago->pixela[((memoriae_index)y * imago->latitudo + x)
        * IV + canalis];
}

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
            Piscina* piscina   = _piscina();
        Superficies* s;
       constans s32  ruber[III]  = { UNUM, ZEPHYRUM, UNUM / IV };
       constans s32  extra[III]  = { UNUM * III, -UNUM, UNUM / II };
     memoriae_index  locus       = (memoriae_index)V * LATUS + III;

    (vacuum)c;
    CREDO_NIHIL (superficies_creare(NIHIL, LATUS));
    CREDO_NIHIL (superficies_creare(piscina, ZEPHYRUM));
    CREDO_NIHIL (superficies_creare(piscina, VIII));
    CREDO_NIHIL (superficies_creare(piscina, XXIV));
    CREDO_NIHIL (superficies_creare(piscina, MXXIV));
    s = superficies_creare(piscina, LATUS);
    CREDO_NON_NIHIL (s);
    si (!s)
    {
        piscina_destruere(piscina);
        redde;
    }
    CREDO_AEQUALIS_S32 ((s32)s->latus, LATUS);
    CREDO_AEQUALIS_S32 (s->color[locus * III], UNUM / II);
    CREDO_AEQUALIS_S32 (s->altitudo[locus], UNUM / II);
    CREDO_AEQUALIS_S32 (s->asperitas[locus], UNUM);
    CREDO_AEQUALIS_S32 (s->apertura[LATUS * LATUS - I], UNUM);
    /* velum plenum tegit */
    superficies_miscere(s, III, V, ruber, UNUM / IV, UNUM / V,
        UNUM / X, UNUM);
    CREDO_AEQUALIS_S32 (s->color[locus * III], UNUM);
    CREDO_AEQUALIS_S32 (s->color[locus * III + I], ZEPHYRUM);
    CREDO_AEQUALIS_S32 (s->color[locus * III + II], UNUM / IV);
    CREDO_AEQUALIS_S32 (s->altitudo[locus], UNUM / IV);
    CREDO_AEQUALIS_S32 (s->asperitas[locus], UNUM / V);
    CREDO_AEQUALIS_S32 (s->apertura[locus], UNUM / X);
    /* vicinus intactus */
    CREDO_AEQUALIS_S32 (s->color[(locus + I) * III], UNUM / II);
    /* velum dimidium: medium inter prius et novum */
    superficies_miscere(s, IV, V, ruber, ZEPHYRUM, ZEPHYRUM, ZEPHYRUM,
        UNUM / II);
    CREDO_AEQUALIS_S32 (s->color[(locus + I) * III], (UNUM * III) / IV);
    CREDO_AEQUALIS_S32 (s->color[(locus + I) * III + I], UNUM / IV);
    CREDO_AEQUALIS_S32 (s->altitudo[locus + I], UNUM / IV);
    CREDO_AEQUALIS_S32 (s->asperitas[locus + I], UNUM / II);
    /* velum nullum nihil mutat; velum et valores extra fines
     * coguntur */
    superficies_miscere(s, III, V, extra, UNUM, UNUM, UNUM, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (s->color[locus * III + I], ZEPHYRUM);
    superficies_miscere(s, III, V, extra, UNUM * II, -V, UNUM * IX,
        UNUM * V);
    CREDO_AEQUALIS_S32 (s->color[locus * III], UNUM);
    CREDO_AEQUALIS_S32 (s->color[locus * III + I], ZEPHYRUM);
    CREDO_AEQUALIS_S32 (s->color[locus * III + II], UNUM / II);
    CREDO_AEQUALIS_S32 (s->altitudo[locus], UNUM);
    CREDO_AEQUALIS_S32 (s->asperitas[locus], ZEPHYRUM);
    CREDO_AEQUALIS_S32 (s->apertura[locus], UNUM);
    /* illuminatio colorem solum ducit, et cogit */
    superficies_illuminare(s, III, V, UNUM / II);
    CREDO_AEQUALIS_S32 (s->color[locus * III], UNUM / II);
    CREDO_AEQUALIS_S32 (s->color[locus * III + II], UNUM / IV);
    CREDO_AEQUALIS_S32 (s->altitudo[locus], UNUM);
    superficies_illuminare(s, III, V, UNUM * III);
    CREDO_AEQUALIS_S32 (s->color[locus * III], UNUM);
    CREDO_AEQUALIS_S32 (s->color[locus * III + II], (UNUM * III) / IV);
    /* extra tabulam et NIHIL: nihil fit, nulla ruina */
    superficies_miscere(s, LATUS, ZEPHYRUM, ruber, UNUM, UNUM, UNUM,
        UNUM);
    superficies_miscere(s, ZEPHYRUM, LATUS, ruber, UNUM, UNUM, UNUM,
        UNUM);
    superficies_miscere(s, I, I, NIHIL, UNUM, UNUM, UNUM, UNUM);
    superficies_miscere(NIHIL, I, I, ruber, UNUM, UNUM, UNUM, UNUM);
    superficies_illuminare(s, LATUS, I, ZEPHYRUM);
    superficies_illuminare(NIHIL, I, I, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (s->color[III], UNUM / II);
    CREDO_AEQUALIS_S32 (s->color[(LATUS + I) * III], UNUM / II);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_finis (
    CredoContextus* c)
{
          Piscina* piscina  = _piscina();
      Superficies* s        = superficies_creare(piscina, LATUS);
    TexturaGenita  t;
    TexturaGenita  plana;
     constans s32  color[III] = { UNUM, UNUM / II, ZEPHYRUM };
              i32  x;
              i32  y;

    (vacuum)c;
    CREDO_NON_NIHIL (s);
    si (!s)
    {
        piscina_destruere(piscina);
        redde;
    }
    CREDO_FALSUM (superficies_finire(NIHIL, UNUM / L, piscina, &t));
    CREDO_FALSUM (superficies_finire(s, UNUM / L, NIHIL, &t));
    CREDO_FALSUM (superficies_finire(s, UNUM / L, piscina, NIHIL));
    /* tabula intacta: color cinereus, relevum planum, physica
     * plena */
    CREDO_VERUM (superficies_finire(s, UNUM / L, piscina, &t));
    CREDO_AEQUALIS_S32 ((s32)t.color.latitudo, LATUS);
    CREDO_AEQUALIS_S32 ((s32)t.normales.altitudo, LATUS);
    CREDO_AEQUALIS_S32 ((s32)t.physica.latitudo, LATUS);
    CREDO_AEQUALIS_S32 (_octetus(&t.color, II, II, ZEPHYRUM), CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&t.color, II, II, III), CCLV);
    CREDO_AEQUALIS_S32 (_octetus(&t.normales, II, II, ZEPHYRUM),
        CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&t.normales, II, II, I), CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&t.normales, II, II, II), CCLV);
    CREDO_AEQUALIS_S32 (_octetus(&t.physica, II, II, ZEPHYRUM), CCLV);
    CREDO_AEQUALIS_S32 (_octetus(&t.physica, II, II, I), CCLV);
    CREDO_AEQUALIS_S32 (_octetus(&t.physica, II, II, II), CCLV);
    /* dimidium dextrum altum: clivus in columnis VII et VIII et
     * (per repetitionem) in XV et 0; alibi planum */
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            superficies_miscere(s, x, y, color,
                x >= VIII ? UNUM : ZEPHYRUM, UNUM / IV, UNUM / II,
                UNUM);
        }
    }
    CREDO_VERUM (superficies_finire(s, UNUM / L, piscina, &t));
    CREDO_AEQUALIS_S32 (_octetus(&t.color, V, IX, ZEPHYRUM), CCLV);
    CREDO_AEQUALIS_S32 (_octetus(&t.color, V, IX, I), CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&t.color, V, IX, II), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (_octetus(&t.physica, V, IX, ZEPHYRUM),
        CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&t.physica, V, IX, I), LXIV);
    /* altitudo ad dextram crescit: normalis ad sinistram vergit
     * (x minus dimidio); ubi decrescit, ad dextram */
    CREDO_VERUM (_octetus(&t.normales, VII, IV, ZEPHYRUM) < CXV);
    CREDO_VERUM (_octetus(&t.normales, VIII, IV, ZEPHYRUM) < CXV);
    CREDO_VERUM (_octetus(&t.normales, XV, IV, ZEPHYRUM) > CXLI);
    CREDO_VERUM (_octetus(&t.normales, ZEPHYRUM, IV, ZEPHYRUM) > CXLI);
    CREDO_AEQUALIS_S32 (_octetus(&t.normales, III, IV, ZEPHYRUM),
        CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&t.normales, XII, IV, ZEPHYRUM),
        CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&t.normales, VII, IV, I), CXXVIII);
    CREDO_VERUM (_octetus(&t.normales, VII, IV, II) < CCLV);
    /* clivus symmetricus */
    x = (i32)(_octetus(&t.normales, VII, IV, ZEPHYRUM)
        + _octetus(&t.normales, XV, IV, ZEPHYRUM));
    CREDO_VERUM (x == CCLV || x == CCLVI);
    /* vis maior, normalis magis inclinata; vis nulla, plana */
    CREDO_VERUM (superficies_finire(s, UNUM / X, piscina, &plana));
    CREDO_VERUM (_octetus(&plana.normales, VII, IV, ZEPHYRUM)
        < _octetus(&t.normales, VII, IV, ZEPHYRUM));
    CREDO_VERUM (superficies_finire(s, ZEPHYRUM, piscina, &plana));
    CREDO_AEQUALIS_S32 (_octetus(&plana.normales, VII, IV, ZEPHYRUM),
        CXXVIII);
    CREDO_AEQUALIS_S32 (_octetus(&plana.normales, VII, IV, II), CCLV);
    /* dimidium imum altum: viride SURSUM imaginis. Altitudo deorsum
     * (y maior) crescit, ergo normalis sursum vergit: viride supra
     * dimidium */
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            superficies_miscere(s, x, y, color,
                y >= VIII ? UNUM : ZEPHYRUM, UNUM, UNUM, UNUM);
        }
    }
    CREDO_VERUM (superficies_finire(s, UNUM / L, piscina, &t));
    CREDO_VERUM (_octetus(&t.normales, IV, VII, I) > CXLI);
    CREDO_VERUM (_octetus(&t.normales, IV, XV, I) < CXV);
    CREDO_AEQUALIS_S32 (_octetus(&t.normales, IV, VII, ZEPHYRUM),
        CXXVIII);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finis", _sectio_finis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("superficies", SECTIONES);
}
