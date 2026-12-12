/* json_instrumentum.c - vide json_instrumentum.h */
#include "json_instrumentum.h"
#include "json.h"
#include "chorda_aedificator.h"
#include "utf8.h"
#include <stdio.h>
#include <string.h>

#define CLAVIS_MAXIMA  CCLVI

interior s32
_defectus (
                chorda* causa,
    constans character* nuntius,
    constans character* res,
               Piscina* piscina)
{
    ChordaAedificator* a;

    a = chorda_aedificator_creare(piscina, (memoriae_index)CXXVIII);
    chorda_aedificator_appendere_literis(a, nuntius);
    si (res != NIHIL)
    {
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_literis(a, res);
    }
    *causa = chorda_aedificator_finire(a);
    redde JSON_INSTRUMENTUM_DEFECTUS;
}


/* ==================================================
 * Legere
 * ================================================== */

s32
json_instrumentum_legere (
                chorda  introitus,
    constans character* via,
    constans character* ordinarium,
                chorda* exitus,
                chorda* causa,
               Piscina* piscina)
{
         JsonResultus  resultus;
            JsonValor* valor;
    ChordaAedificator* a;

    exitus->datum    = NIHIL;
    exitus->mensura  = ZEPHYRUM;
    causa->datum     = NIHIL;
    causa->mensura   = ZEPHYRUM;

    resultus = json_legere(introitus, piscina);
    si (!resultus.successus)
    {
        character locus[LXIV];

        a = chorda_aedificator_creare(piscina, (memoriae_index)CXXVIII);
        chorda_aedificator_appendere_literis(a, "JSON invalidum: ");
        chorda_aedificator_appendere_chorda(a, resultus.error);
        sprintf(locus, " (linea %lu, columna %lu)",
            (insignatus longus)resultus.linea,
            (insignatus longus)resultus.columna);
        chorda_aedificator_appendere_literis(a, locus);
        *causa = chorda_aedificator_finire(a);
        redde JSON_INSTRUMENTUM_DEFECTUS;
    }

    valor  = json_via(resultus.radix, via);
    a      = chorda_aedificator_creare(piscina, (memoriae_index)CCLVI);
    si (valor == NIHIL || json_est_nullum(valor))
    {
        si (ordinarium == NIHIL)
        {
            redde JSON_INSTRUMENTUM_BENE;
        }
        chorda_aedificator_appendere_literis(a, ordinarium);
    }
    alioquin si (json_est_chorda(valor))
    {
        chorda_aedificator_appendere_chorda(a, json_ad_chorda(valor));
    }
    alioquin
    {
        chorda_aedificator_appendere_chorda(a,
            json_scribere(valor, piscina));
    }
    chorda_aedificator_appendere_character(a, '\n');
    *exitus = chorda_aedificator_finire(a);
    redde JSON_INSTRUMENTUM_BENE;
}


/* ==================================================
 * Condere
 * ================================================== */

/* Valor argumenti ut chorda UTF-8 VALIDA: octetus qui runam validam
 * non incipit in U+FFFD vertitur (scriptor JSON chordas ut datae
 * emittit, ergo octetus malus JSON invalidum faceret). */
interior chorda
_valor_sanus (
    constans character* textus,
               Piscina* piscina)
{
    ChordaAedificator* a;
          constans i8* cursor;
          constans i8* finis;

    a = chorda_aedificator_creare(piscina,
        (memoriae_index)(strlen(textus) + XVI));
    cursor  = (constans i8*)textus;
    finis   = cursor + strlen(textus);
    dum (cursor < finis)
    {
        constans i8* initium;
                s32  runa;

        initium  = cursor;
        runa     = utf8_decodere(&cursor, finis);
        si (runa < ZEPHYRUM || cursor <= initium)
        {
            chorda_aedificator_appendere_literis(a, "\xEF\xBF\xBD");
            cursor = initium + I;
            perge;
        }
        dum (initium < cursor)
        {
            chorda_aedificator_appendere_character(a,
                (character)*initium);
            initium++;
        }
    }
    redde chorda_aedificator_finire(a);
}

s32
json_instrumentum_condere (
                        integer   numerus,
    constans character* constans* paria,
                         chorda*  exitus,
                         chorda*  causa,
                        Piscina*  piscina)
{
            JsonValor* radix;
    ChordaAedificator* a;
              integer  i;

    exitus->datum    = NIHIL;
    exitus->mensura  = ZEPHYRUM;
    causa->datum     = NIHIL;
    causa->mensura   = ZEPHYRUM;

    radix = json_objectum_creare(piscina);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        constans character* par;
        constans character* aequale;
        constans character* segmentum;
                 JsonValor* locus;

        par      = paria[i];
        aequale  = strchr(par, '=');
        si (aequale == NIHIL)
        {
            redde _defectus(causa, "par sine '='", par, piscina);
        }
        locus      = radix;
        segmentum  = par;
        per (;;)
        {
            constans character* finis;
                     character  clavis[CLAVIS_MAXIMA];
                memoriae_index  longitudo;
                     JsonValor* filius;

            finis = segmentum;
            dum (finis < aequale && *finis != '.')
            {
                finis++;
            }
            longitudo = (memoriae_index)(finis - segmentum);
            si (longitudo == ZEPHYRUM)
            {
                redde _defectus(causa, "clavis aut segmentum vacuum",
                    par, piscina);
            }
            si (longitudo >= (memoriae_index)CLAVIS_MAXIMA)
            {
                redde _defectus(causa, "clavis nimis longa", par,
                    piscina);
            }
            memcpy(clavis, segmentum, longitudo);
            clavis[longitudo]  = '\0';
            filius             = json_objectum_capere(locus, clavis);

            si (finis == aequale)
            {
                /* folium: valor chorda */
                si (filius != NIHIL)
                {
                    redde _defectus(causa, "clavis bis posita", par,
                        piscina);
                }
                json_objectum_ponere(locus, clavis,
                    json_chorda_creare(piscina,
                    _valor_sanus(aequale + I, piscina)));
                frange;
            }
            /* ramus: objectum imbricatum */
            si (filius == NIHIL)
            {
                filius = json_objectum_creare(piscina);
                json_objectum_ponere(locus, clavis, filius);
            }
            alioquin si (!json_est_objectum(filius))
            {
                redde _defectus(causa,
                    "clavis et valorem et filios haberet", par,
                    piscina);
            }
            locus      = filius;
            segmentum  = finis + I;
        }
    }

    a = chorda_aedificator_creare(piscina, (memoriae_index)DXII);
    chorda_aedificator_appendere_chorda(a,
        json_scribere(radix, piscina));
    chorda_aedificator_appendere_character(a, '\n');
    *exitus = chorda_aedificator_finire(a);
    redde JSON_INSTRUMENTUM_BENE;
}
