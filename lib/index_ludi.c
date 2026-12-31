/* index_ludi.c - vide index_ludi.h */

#include "index_ludi.h"
#include "chorda.h"
#include <stdio.h>
#include <string.h>

#define TITULI_Y      24
#define LINEARUM_Y    56
#define GRADUS_LINEAE 14
#define SINISTRA      60
#define DEXTRA        260
#define VALORIS_X     160       /* ultra: mus valorem tangit */
#define MARGO         6
#define MORA_PRIMA    400       /* ms ante iterationem */
#define MORA_ITERUM   110

#define UMBRA         RGB(X, XIV, XX)
#define VELUM         RGBA(XII, XVI, XXIV, CLXX)
#define ELECTI_FUNDUS RGB(L, LXVI, XC)
#define TITULI_COLOR  RGB(CCL, CCXL, CCX)
#define ELECTUS       RGB(CCLV, CCXX, CXX)
#define SOLITUS       RGB(CCX, CCXVI, CCXX)
#define SCRIPTI_COLOR RGB(CL, CLX, CLXX)

interior vacuum
_textum_ponere (
             character  meta[INDEX_LUDI_TEXTUS],
    constans character* textus)
{
    sprintf(meta, "%.*s", (integer)(INDEX_LUDI_TEXTUS - I), textus);
}

vacuum
index_ludi_incipere (
             IndexLudi* p,
    constans character* titulus,
                   i32  redeundi)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    _textum_ponere(p->titulus, titulus);
    p->redeundi = redeundi;
    /* clavis adhuc tenta in pagina nova non currit */
    p->mora = MORA_PRIMA;
}

interior b32
_addere (
             IndexLudi* p,
       IndexLineaGenus  genus,
                   i32  iussum,
    constans character* textus,
    constans character* valor)
{
    IndexLinea* linea;

    si (p->numerus >= INDEX_LUDI_LINEAE)
    {
        redde FALSUM;
    }
    linea          = &p->lineae[p->numerus];
    linea->genus   = genus;
    linea->iussum  = iussum;
    _textum_ponere(linea->textus, textus);
    _textum_ponere(linea->valor, valor);
    /* cursor in prima linea quae eligi potest */
    si (   p->lineae[p->electa].genus == INDEX_LINEA_SCRIPTUM
        && genus                      != INDEX_LINEA_SCRIPTUM)
    {
        p->electa = p->numerus;
    }
    p->numerus++;
    redde VERUM;
}

b32
index_ludi_bullam (
             IndexLudi* p,
                   i32  iussum,
    constans character* textus)
{
    redde _addere(p, INDEX_LINEA_BULLA, iussum, textus, "");
}

b32
index_ludi_valorem (
             IndexLudi* p,
                   i32  iussum,
    constans character* textus,
    constans character* valor)
{
    redde _addere(p, INDEX_LINEA_VALOR, iussum, textus, valor);
}

b32
index_ludi_scriptum (
             IndexLudi* p,
    constans character* textus)
{
    redde _addere(p, INDEX_LINEA_SCRIPTUM, ZEPHYRUM, textus, "");
}

/* estne aliquid quod eligi possit? */
interior b32
_eligibilis (
    constans IndexLudi* p,
                   i32  k)
{
    redde k < p->numerus && p->lineae[k].genus != INDEX_LINEA_SCRIPTUM;
}

/* electa semper videatur; ad summum scripta quoque supra eam */
interior vacuum
_volvere (
    IndexLudi* p)
{
    i32 summa = p->electa;

    dum (summa > ZEPHYRUM && !_eligibilis(p, summa - I))
    {
        summa--;
    }
    si (summa < p->prima)
    {
        p->prima = summa;
    }
    si (p->electa >= p->prima + INDEX_LUDI_VISAE)
    {
        p->prima = p->electa + I - INDEX_LUDI_VISAE;
    }
}

vacuum
index_ludi_eligere (
    IndexLudi* p,
          i32  iussum)
{
    i32 k;

    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        si (_eligibilis(p, k) && p->lineae[k].iussum == iussum)
        {
            p->electa = k;
            _volvere(p);
            redde;
        }
    }
}

IndexEventus
index_ludi_petere (
             IndexLudi* p,
    constans character* textus)
{
    IndexEventus e;
             i32 k;

    e.iussum    = ZEPHYRUM;
    e.directio  = 0;
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        si (   _eligibilis(p, k) && strncmp(p->lineae[k].textus, textus,
            strlen(textus)) == ZEPHYRUM)
        {
            p->electa   = k;
            _volvere(p);
            e.iussum    = p->lineae[k].iussum;
            e.directio  = p->lineae[k].genus == INDEX_LINEA_VALOR ? 1
                : 0;
            redde e;
        }
    }
    redde e;
}

/* in circulum: ab ultima ad primam */
interior vacuum
_movere (
    IndexLudi* p,
          s32  directio)
{
    i32 k = p->electa;
    i32 n;

    per (n = ZEPHYRUM; n < p->numerus; n++)
    {
        k = directio > 0 ? (k + I) % p->numerus
            : (k + p->numerus - I) % p->numerus;
        si (_eligibilis(p, k))
        {
            p->electa = k;
            frange;
        }
    }
    _volvere(p);
}

interior IndexEventus
_eventus (
    i32 iussum,
    s32 directio)
{
    IndexEventus e;

    e.iussum    = iussum;
    e.directio  = directio;
    redde e;
}

/* ictus, aut iteratio dum tenetur */
interior b32
_agit (
     IndexLudi* p,
      Ligamina* ligamina,
           i32  prima,
           i32  actio,
           s64  ms)
{
    i32 nota = actio + I;

    si (ligamina_ictum(ligamina, prima + actio))
    {
        p->iterata  = nota;
        p->mora     = MORA_PRIMA;
        redde VERUM;
    }
    si (p->iterata != nota)
    {
        redde FALSUM;
    }
    si (!ligamina_tenta(ligamina, prima + actio))
    {
        p->iterata = ZEPHYRUM;
        redde FALSUM;
    }
    p->mora -= ms;
    si (p->mora > 0)
    {
        redde FALSUM;
    }
    p->mora = MORA_ITERUM;
    redde VERUM;
}

IndexEventus
index_ludi_curare (
    IndexLudi* p,
     Ligamina* ligamina,
          i32  prima,
          s64  ms)
{
    constans IndexLinea* linea;
                    b32  eligit;
                    s32  latus;

    si (_agit(p, ligamina, prima, INDEX_SURSUM, ms))
    {
        _movere(p, -1);
    }
    si (_agit(p, ligamina, prima, INDEX_DEORSUM, ms))
    {
        _movere(p, 1);
    }
    latus = _agit(p, ligamina, prima, INDEX_DEXTRORSUM, ms) ? 1 : 0;
    latus -= _agit(p, ligamina, prima, INDEX_SINISTRORSUM, ms) ? 1 : 0;
    eligit = ligamina_ictum(ligamina, prima + INDEX_ELIGERE);
    si (ligamina_ictum(ligamina, prima + INDEX_REDIRE) && p->redeundi)
    {
        redde _eventus(p->redeundi, 0);
    }
    si (!_eligibilis(p, p->electa))
    {
        redde _eventus(ZEPHYRUM, 0);
    }
    linea = &p->lineae[p->electa];
    si (linea->genus == INDEX_LINEA_VALOR && (eligit || latus))
    {
        redde _eventus(linea->iussum, eligit ? 1 : latus);
    }
    redde _eventus(linea->genus == INDEX_LINEA_BULLA && eligit
        ? linea->iussum : ZEPHYRUM, 0);
}

/* linea eligibilis sub puncto; numerus si nulla */
interior i32
_sub (
    constans IndexLudi* p,
                   s32  x,
                   s32  y)
{
    i32 k;

    si (   x < SINISTRA || x >= DEXTRA || y < LINEARUM_Y
        || y >= LINEARUM_Y + GRADUS_LINEAE * (s32)INDEX_LUDI_VISAE)
    {
        redde p->numerus;
    }
    k = p->prima + (i32)((y - LINEARUM_Y) / GRADUS_LINEAE);
    redde _eligibilis(p, k) ? k : p->numerus;
}

vacuum
index_ludi_murem_movere (
    IndexLudi* p,
          s32  x,
          s32  y)
{
    i32 k = _sub(p, x, y);

    si (k < p->numerus)
    {
        p->electa = k;
    }
}

vacuum
index_ludi_murem_premere (
    IndexLudi* p,
          s32  x,
          s32  y)
{
    i32 k = _sub(p, x, y);

    index_ludi_murem_movere(p, x, y);
    p->pressa = k < p->numerus ? k + I : ZEPHYRUM;
}

IndexEventus
index_ludi_murem_solvere (
    IndexLudi* p,
          s32  x,
          s32  y)
{
    i32 k      = _sub(p, x, y);
    b32 eadem  = p->pressa && p->pressa == k + I;

    p->pressa = ZEPHYRUM;
    si (!eadem)
    {
        redde _eventus(ZEPHYRUM, 0);
    }
    si (p->lineae[k].genus == INDEX_LINEA_VALOR)
    {
        /* valoris pars sinistra minuit, cetera augent */
        redde _eventus(p->lineae[k].iussum, x >= VALORIS_X
            && x < (VALORIS_X + DEXTRA) / 2 ? -1 : 1);
    }
    redde _eventus(p->lineae[k].iussum, 0);
}

vacuum
index_ludi_ictus_devorare (
    Ligamina* ligamina)
{
    i32 k;

    per (k = ZEPHYRUM; k < ligamina->actionum; k++)
    {
        (vacuum)ligamina_ictum(ligamina, k);
    }
}


/* ==================================================
 * Pictura
 * ================================================== */

interior vacuum
_scribere (
       TabulaPixelorum* tabula,
                   i32  x,
                   i32  y,
    constans character* textus,
                   i32  color,
                   i32  scala,
               Piscina* piscina)
{
    chorda c = chorda_ex_literis(textus, piscina);

    tabula_pixelorum_pingere_chordam_scalatam(tabula, x + I, y + I, c,
        UMBRA, scala);
    tabula_pixelorum_pingere_chordam_scalatam(tabula, x, y, c, color,
        scala);
}

interior i32
_latitudo (
    constans character* textus,
                   i32  scala,
               Piscina* piscina)
{
    redde fons_latitudo_chordae(chorda_ex_literis(textus, piscina),
        scala);
}

/* textus latior quam tabula a margine incipit */
interior i32
_medium (
    constans character* textus,
                   i32  scala,
               Piscina* piscina)
{
    i32 latitudo = _latitudo(textus, scala, piscina);

    redde latitudo < INDEX_LUDI_LATITUDO
        ? (INDEX_LUDI_LATITUDO - latitudo) / II : ZEPHYRUM;
}

interior vacuum
_lineam_pingere (
     constans IndexLudi* p,
        TabulaPixelorum* tabula,
                    i32  k,
                Piscina* piscina)
{
    constans IndexLinea* linea  = &p->lineae[k];
                    i32  y      = LINEARUM_Y + (k - p->prima)
                                      * GRADUS_LINEAE;
                    b32 electa  = k == p->electa && _eligibilis(p, k);
                    i32 color   = electa ? ELECTUS : SOLITUS;
              character valor[INDEX_LUDI_TEXTUS + VIII];
                    i32 i;
                    i32 j;

    si (linea->genus == INDEX_LINEA_SCRIPTUM)
    {
        _scribere(tabula, _medium(linea->textus, I, piscina), y + III,
            linea->textus, SCRIPTI_COLOR, I, piscina);
        redde;
    }
    per (j = y; electa && j < y + GRADUS_LINEAE - I; j++)
    {
        per (i = SINISTRA; i < DEXTRA; i++)
        {
            tabula_pixelorum_ponere_pixelum(tabula, i, j,
                ELECTI_FUNDUS);
        }
    }
    si (linea->genus == INDEX_LINEA_BULLA)
    {
        _scribere(tabula, _medium(linea->textus, I, piscina), y + III,
            linea->textus, color, I, piscina);
        redde;
    }
    sprintf(valor, electa ? "< %s >" : "%s  ", linea->valor);
    _scribere(tabula, SINISTRA + MARGO, y + III, linea->textus, color,
        I, piscina);
    i = _latitudo(valor, I, piscina);
    _scribere(tabula, i < DEXTRA - MARGO - SINISTRA ? DEXTRA - MARGO - i
        : SINISTRA, y + III, valor, color, I, piscina);
}

vacuum
index_ludi_pingere (
    constans IndexLudi* p,
       TabulaPixelorum* tabula,
               Piscina* piscina)
{
    i32 k;

    tabula_pixelorum_vacare(tabula, VELUM);
    _scribere(tabula, _medium(p->titulus, II, piscina), TITULI_Y,
        p->titulus, TITULI_COLOR, II, piscina);
    per (k = p->prima; k < p->numerus && k < p->prima
        + INDEX_LUDI_VISAE; k++)
    {
        _lineam_pingere(p, tabula, k, piscina);
    }
    /* plura supra aut infra */
    si (p->prima > ZEPHYRUM)
    {
        _scribere(tabula, _medium("...", I, piscina), LINEARUM_Y - IX,
            "...", SCRIPTI_COLOR, I, piscina);
    }
    si (p->prima + INDEX_LUDI_VISAE < p->numerus)
    {
        _scribere(tabula, _medium("...", I, piscina), LINEARUM_Y
            + GRADUS_LINEAE * INDEX_LUDI_VISAE, "...", SCRIPTI_COLOR, I,
            piscina);
    }
}
