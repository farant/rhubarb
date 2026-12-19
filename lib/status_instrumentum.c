/* status_instrumentum.c - vide status_instrumentum.h */
#include "status_instrumentum.h"
#include "chorda_aedificator.h"
#include <string.h>

#define CAMPI_MAXIMI  VIII

nomen enumeratio {
    CAMPUS_VIA = 0,
    CAMPUS_NODUS,
    CAMPUS_TEMPUS,
    CAMPUS_MENSURA,
    CAMPUS_MODUS,
    CAMPI_NUMERUS
} Campus;

hic_manens constans character* constans CAMPI[CAMPI_NUMERUS] = {
    "-via", "-inodus", "-tempus", "-mensura", "-modus"
};

/* CAMPI_NUMERUS si ignotus */
interior Campus
_campum_invenire (
    constans character* verbum)
{
    integer i;

    per (i = ZEPHYRUM; i < (integer)CAMPI_NUMERUS; i++)
    {
        si (strcmp(verbum, CAMPI[i]) == ZEPHYRUM)
        {
            frange;
        }
    }
    redde (Campus)i;
}

interior vacuum
_numerum_appendere (
    ChordaAedificator* aed,
                  i64  valor,
                  i32  basis)
{
    character digiti[LXVI];
          i32 n;

    n = ZEPHYRUM;
    fac
    {
        digiti[n++]  = (character)('0' + (integer)(valor % (i64)basis));
        valor        /= (i64)basis;
    } dum (valor > ZEPHYRUM);
    dum (n > ZEPHYRUM)
    {
        chorda_aedificator_appendere_character(aed, digiti[--n]);
    }
}

interior vacuum
_campum_appendere (
           ChordaAedificator* aed,
                      Campus  campus,
          constans character* via,
     constans StatusPlagulae* status)
{
    commutatio (campus)
    {
        casus CAMPUS_VIA:
            chorda_aedificator_appendere_literis(aed, via);
            frange;
        casus CAMPUS_NODUS:
            _numerum_appendere(aed, status->inodus, X);
            frange;
        casus CAMPUS_TEMPUS:
            si (status->tempus < ZEPHYRUM)
            {
                chorda_aedificator_appendere_character(aed, '-');
                _numerum_appendere(aed,
                    (i64)ZEPHYRUM - (i64)status->tempus, X);
            }
            alioquin
            {
                _numerum_appendere(aed, (i64)status->tempus, X);
            }
            frange;
        casus CAMPUS_MENSURA:
            _numerum_appendere(aed, status->mensura, X);
            frange;
        casus CAMPUS_MODUS:
            _numerum_appendere(aed, (i64)status->modus, VIII);
            frange;
        casus CAMPI_NUMERUS:
        ordinarius:
            frange;
    }
}

s32
status_instrumentum_exsequi (
                        integer   numerus,
    constans character* constans* verba,
                   StatusLector   lector,
                          chorda* exitus,
                          chorda* nuntius,
                         Piscina* piscina)
{
    ChordaAedificator* lineae;
    ChordaAedificator* querelae;
               Campus  campi[CAMPI_MAXIMI];
              integer  campi_n;
              integer  i;
              integer  k;
                  s32  reditus;

    campi_n = ZEPHYRUM;
    per (i = ZEPHYRUM; i < numerus && verba[i][ZEPHYRUM] == '-'; i++)
    {
        Campus campus;

        campus = _campum_invenire(verba[i]);
        si (campus == CAMPI_NUMERUS || campi_n == CAMPI_MAXIMI)
        {
            redde STATUS_INSTRUMENTUM_USUS;
        }
        campi[campi_n++] = campus;
    }
    si (campi_n == ZEPHYRUM || i == numerus)
    {
        redde STATUS_INSTRUMENTUM_USUS;
    }

    lineae    = chorda_aedificator_creare(piscina,
        (memoriae_index)DXII);
    querelae  = chorda_aedificator_creare(piscina,
        (memoriae_index)CXXVIII);
    reditus   = STATUS_INSTRUMENTUM_BENE;
    per (; i < numerus; i++)
    {
        constans character* causa;
            StatusPlagulae  status;

        causa = "legi nequit";
        si (!lector(verba[i], &status, &causa))
        {
            chorda_aedificator_appendere_literis(querelae, "status: ");
            chorda_aedificator_appendere_literis(querelae, verba[i]);
            chorda_aedificator_appendere_literis(querelae, ": ");
            chorda_aedificator_appendere_literis(querelae, causa);
            chorda_aedificator_appendere_character(querelae, '\n');
            reditus = STATUS_INSTRUMENTUM_NON;
            perge;
        }
        per (k = ZEPHYRUM; k < campi_n; k++)
        {
            si (k > ZEPHYRUM)
            {
                chorda_aedificator_appendere_character(lineae, ' ');
            }
            _campum_appendere(lineae, campi[k], verba[i], &status);
        }
        chorda_aedificator_appendere_character(lineae, '\n');
    }
    *exitus   = chorda_aedificator_finire(lineae);
    *nuntius  = chorda_aedificator_finire(querelae);
    redde reditus;
}
