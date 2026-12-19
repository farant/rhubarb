/* ferramenta.c - vide ferramenta.h */
#include "ferramenta.h"
#include "chorda_aedificator.h"
#include "horologium_instrumentum.h"
#include "infixum_instrumentum.h"
#include "json_instrumentum.h"
#include "sigillum_instrumentum.h"
#include "status_instrumentum.h"
#include <string.h>

nomen structura {
    constans character* titulus;
    constans character* usus;
    /* verba vocationis hic titulum ferramenti non iam habent */
    s32 (*exsequi)(constans FerramentaVocatio* vocatio,
        FerramentaResponsum* responsum, Piscina* piscina);
} Ferramentum;

/* a + b [+ ": " + cauda] + linea nova */
interior chorda
_iungere (
    constans character* a,
    constans character* b,
                chorda  cauda,
               Piscina* piscina)
{
    ChordaAedificator* aed;

    aed = chorda_aedificator_creare(piscina, (memoriae_index)CXXVIII);
    chorda_aedificator_appendere_literis(aed, a);
    chorda_aedificator_appendere_literis(aed, b);
    si (cauda.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(aed, ": ");
        chorda_aedificator_appendere_chorda(aed, cauda);
    }
    chorda_aedificator_appendere_character(aed, '\n');
    redde chorda_aedificator_finire(aed);
}


/* ==================================================
 * Ferramenta
 * ================================================== */

interior s32
_json (
    constans FerramentaVocatio* vocatio,
           FerramentaResponsum* responsum,
                       Piscina* piscina)
{
    constans character* constans* verba;
                          chorda causa;
                             s32 status;

    verba          = vocatio->verba;
    causa.datum    = NIHIL;
    causa.mensura  = ZEPHYRUM;
    si (   vocatio->numerus                  >= II
        && strcmp(verba[ZEPHYRUM], "legere") == ZEPHYRUM)
    {
        constans character* ordinarium;
                    chorda  introitus;

        ordinarium = NIHIL;
        si (   vocatio->numerus                 == IV
            && strcmp(verba[II], "-ordinarium") == ZEPHYRUM)
        {
            ordinarium = verba[III];
        }
        alioquin si (vocatio->numerus != II)
        {
            redde FERRAMENTA_USUS;
        }
        si (!vocatio->introitum_legere(&introitus, piscina))
        {
            responsum->nuntius = _iungere("json legere",
                ": introitus nimis magnus", causa, piscina);
            redde FERRAMENTA_NON;
        }
        status = json_instrumentum_legere(introitus, verba[I],
            ordinarium, &responsum->exitus, &causa, piscina);
    }
    alioquin si (   vocatio->numerus                   >= I
                 && strcmp(verba[ZEPHYRUM], "condere") == ZEPHYRUM)
    {
        status = json_instrumentum_condere(vocatio->numerus - I,
            verba + I, &responsum->exitus, &causa, piscina);
    }
    alioquin
    {
        redde FERRAMENTA_USUS;
    }
    si (status != JSON_INSTRUMENTUM_BENE)
    {
        responsum->nuntius = _iungere("json ", verba[ZEPHYRUM], causa,
            piscina);
        redde FERRAMENTA_NON;
    }
    redde FERRAMENTA_BENE;
}

interior s32
_horologium (
    constans FerramentaVocatio* vocatio,
           FerramentaResponsum* responsum,
                       Piscina* piscina)
{
    constans character* causa;
             character  exitus[HOROLOGIUM_EXITUS_MAXIMUS];
                chorda  nulla;
                   s32  status;

    causa   = NIHIL;
    status  = horologium_instrumentum_exsequi(vocatio->numerus,
        vocatio->verba, vocatio->tempus_nunc, exitus, &causa);
    si (status == HOROLOGIUM_INSTRUMENTUM_USUS)
    {
        nulla.datum    = NIHIL;
        nulla.mensura  = ZEPHYRUM;
        responsum->nuntius  = _iungere("horologium: ",
            causa != NIHIL ? causa : "usus", nulla, piscina);
        redde FERRAMENTA_USUS;
    }
    responsum->exitus = chorda_ex_literis(exitus, piscina);
    redde status == HOROLOGIUM_INSTRUMENTUM_NON
        ? FERRAMENTA_NON : FERRAMENTA_BENE;
}

interior s32
_infigere (
    constans FerramentaVocatio* vocatio,
           FerramentaResponsum* responsum,
                       Piscina* piscina)
{
    chorda introitus;
    chorda nulla;

    si (vocatio->numerus != ZEPHYRUM)
    {
        redde FERRAMENTA_USUS;
    }
    si (   !vocatio->introitum_legere(&introitus, piscina)
        || !infixum_instrumentum_octeti(introitus, &responsum->exitus,
                piscina))
    {
        nulla.datum    = NIHIL;
        nulla.mensura  = ZEPHYRUM;
        responsum->nuntius  = _iungere("infigere: ",
            "introitus nimis magnus", nulla, piscina);
        redde FERRAMENTA_NON;
    }
    redde FERRAMENTA_BENE;
}

interior s32
_sigillum (
    constans FerramentaVocatio* vocatio,
           FerramentaResponsum* responsum,
                       Piscina* piscina)
{
    s32 status;

    status = sigillum_instrumentum_exsequi(vocatio->numerus,
        vocatio->verba, vocatio->fluxus, &responsum->exitus,
        &responsum->nuntius, piscina);
    si (status == SIGILLUM_INSTRUMENTUM_USUS)
    {
        redde FERRAMENTA_USUS;
    }
    redde status == SIGILLUM_INSTRUMENTUM_BENE
        ? FERRAMENTA_BENE : FERRAMENTA_NON;
}

interior s32
_status (
    constans FerramentaVocatio* vocatio,
           FerramentaResponsum* responsum,
                       Piscina* piscina)
{
    s32 status;

    status = status_instrumentum_exsequi(vocatio->numerus,
        vocatio->verba, vocatio->statum_legere, &responsum->exitus,
        &responsum->nuntius, piscina);
    si (status == STATUS_INSTRUMENTUM_USUS)
    {
        redde FERRAMENTA_USUS;
    }
    redde status == STATUS_INSTRUMENTUM_BENE
        ? FERRAMENTA_BENE : FERRAMENTA_NON;
}


/* ==================================================
 * Tabula
 * ================================================== */

hic_manens constans Ferramentum FERRAMENTA[] = {
    { "horologium",
        "  ferramenta horologium nunc [-ms]\n"
        "  ferramenta horologium differentia A B...\n"
        "  ferramenta horologium minor A B\n"
        "  ferramenta horologium quotiens A B [N]\n",
        _horologium },
    { "infigere",
        "  ferramenta infigere  < plagula\n",
        _infigere },
    { "json",
        "  ferramenta json legere <via> [-ordinarium <textus>]"
        "  < introitus\n"
        "  ferramenta json condere <clavis=valor>...\n",
        _json },
    { "sigillum",
        "  ferramenta sigillum [-256|-1|-5] [-nudum] [plagula...]\n",
        _sigillum },
    { "status",
        "  ferramenta status -via|-inodus|-tempus|-mensura|-modus..."
        " plagula...\n",
        _status },
    { NIHIL, NIHIL, NIHIL }
};

/* nuntium servat, deinde usum addit: ferramenti unius, aut omnium si
 * 'unum' NIHIL est */
interior vacuum
_usum_addere (
    constans Ferramentum* unum,
     FerramentaResponsum* responsum,
                 Piscina* piscina)
{
       ChordaAedificator* aed;
    constans Ferramentum* f;

    aed = chorda_aedificator_creare(piscina, (memoriae_index)DXII);
    si (responsum->nuntius.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_chorda(aed, responsum->nuntius);
    }
    chorda_aedificator_appendere_literis(aed, "usus:\n");
    per (f = FERRAMENTA; f->titulus != NIHIL; f++)
    {
        si (unum == NIHIL || unum == f)
        {
            chorda_aedificator_appendere_literis(aed, f->usus);
        }
    }
    responsum->nuntius = chorda_aedificator_finire(aed);
}

s32
ferramenta_exsequi (
    constans FerramentaVocatio* vocatio,
           FerramentaResponsum* responsum,
                       Piscina* piscina)
{
    constans Ferramentum* f;
                  chorda  nulla;

    memset(responsum, ZEPHYRUM, magnitudo(*responsum));
    si (vocatio->numerus < I)
    {
        _usum_addere(NIHIL, responsum, piscina);
        redde FERRAMENTA_USUS;
    }
    per (f = FERRAMENTA; f->titulus != NIHIL; f++)
    {
        FerramentaVocatio interna;
                      s32 status;

        si (strcmp(vocatio->verba[ZEPHYRUM], f->titulus) != ZEPHYRUM)
        {
            perge;
        }
        interna          = *vocatio;
        interna.numerus  = vocatio->numerus - I;
        interna.verba    = vocatio->verba + I;
        status           = f->exsequi(&interna, responsum, piscina);
        si (status == FERRAMENTA_USUS)
        {
            _usum_addere(f, responsum, piscina);
        }
        redde status;
    }
    nulla.datum    = NIHIL;
    nulla.mensura  = ZEPHYRUM;
    responsum->nuntius  = _iungere("ferramentum ignotum: ",
        vocatio->verba[ZEPHYRUM], nulla, piscina);
    /* scripta nova cum binario vetere: causa frequentissima */
    responsum->nuntius  = _iungere(
        chorda_ut_cstr(responsum->nuntius, piscina),
        "si bin/ferramenta vetus est: ./tools/ferramenta_struere.sh",
        nulla, piscina);
    _usum_addere(NIHIL, responsum, piscina);
    redde FERRAMENTA_USUS;
}
