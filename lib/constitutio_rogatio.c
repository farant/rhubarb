/* constitutio_rogatio.c - vide include/constitutio_rogatio.h */
#include "constitutio_rogatio.h"
#include "chorda.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

/* locus lineae ultimae "... desunt" */
#define CAUDA_RESPONSI  LXIV

/* lineas quae @praefixo incipiunt transcribere, dum locus est */
interior vacuum
_lineas_dare (
                 chorda  textus,
     constans character* praefixum,
              character* responsum,
                    i32  capacitas)
{
    i32 longitudo  = (i32)strlen(praefixum);
    i32 usus       = ZEPHYRUM;
    i32 desunt     = ZEPHYRUM;
    i32 i          = ZEPHYRUM;

    dum (i < textus.mensura)
    {
        constans character* linea = (constans character*)textus.datum
            + i;
                       i32 mensura = ZEPHYRUM;

        dum (   i + mensura < textus.mensura
             && linea[mensura] != '\n')
        {
            mensura++;
        }
        i += mensura + I;
        si (   mensura < longitudo
            || memcmp(linea, praefixum, (size_t)longitudo) != ZEPHYRUM)
        {
            perge;
        }
        si (   desunt > ZEPHYRUM
            || usus + mensura + I + CAUDA_RESPONSI > capacitas)
        {
            desunt++;
            perge;
        }
        memcpy(responsum + usus, linea, (size_t)mensura);
        usus               += mensura;
        responsum[usus++]  = '\n';
    }
    responsum[usus] = '\0';
    si (desunt > ZEPHYRUM)
    {
        sprintf(responsum + usus,
            "... lineae %u desunt: praefixum da\n",
            (insignatus integer)desunt);
    }
    alioquin si (usus == ZEPHYRUM)
    {
        sprintf(responsum, "error: nihil sub hoc praefixo\n");
    }
}

interior vacuum
_valorem_describere (
    Constitutio* tabula,
            i32  ansa,
      character* responsum,
            i32  capacitas,
        Piscina* piscina)
{
    ConstitutioDescriptio d;
         ConstitutioValor v = constitutio_valor_ansae(tabula, ansa);
                character textus[MMXLVIII];
                   chorda nunc;
                   chorda praestitutum;
                   chorda minimum;
                   chorda maximum;

    si (!constitutio_describere(tabula, ansa, &d))
    {
        sprintf(responsum, "error: valor describi non potest\n");
        redde;
    }
    nunc          = constitutio_valorem_scribere(&v, piscina);
    praestitutum  = constitutio_valorem_scribere(&d.praestitutum,
        piscina);
    minimum       = d.forma.habet_minimum
        ? constitutio_valorem_scribere(&d.forma.minimum, piscina)
        : chorda_ex_literis("-", piscina);
    maximum       = d.forma.habet_maximum
        ? constitutio_valorem_scribere(&d.forma.maximum, piscina)
        : chorda_ex_literis("-", piscina);
    sprintf(textus, "%.*s = %.*s\ngenus %s\npraestitutum %.*s\n"
        "fines %.*s %.*s\n%.*s\n",
        (integer)(d.titulus.mensura), (character*)d.titulus.datum,
        (integer)(nunc.mensura > CCLVI ? CCLVI : nunc.mensura),
        (character*)nunc.datum,
        constitutio_genus_titulus(d.forma.genus),
        (integer)(praestitutum.mensura > CCLVI ? CCLVI
            : praestitutum.mensura), (character*)praestitutum.datum,
        (integer)minimum.mensura, (character*)minimum.datum,
        (integer)maximum.mensura, (character*)maximum.datum,
        (integer)(d.descriptio.mensura > DXII ? DXII
            : d.descriptio.mensura), (character*)d.descriptio.datum);
    _lineas_dare(chorda_ex_literis(textus, piscina), "", responsum,
        capacitas);
}

b32
constitutio_rogationi_respondere (
            Constitutio* tabula,
     constans character* linea,
              character* responsum,
                    i32  capacitas)
{
    ConstitutioCausa  causa;
             Piscina* piscina;
                 b32  explica = strncmp(linea, "explica ", VIII)
                     == ZEPHYRUM;
                 b32 omnia   = strcmp(linea, "valores") == ZEPHYRUM
                     || strncmp(linea, "valores ", VIII) == ZEPHYRUM;
                 i32 ansa;

    si (   !tabula
        || (!explica && !omnia
            && strncmp(linea, "valor ", VI) != ZEPHYRUM))
    {
        redde FALSUM;
    }
    piscina = piscina_generare_dynamicum("constitutio_rogatio", 65536);
    si (!piscina)
    {
        sprintf(responsum, "error: memoria deest\n");
        redde VERUM;
    }
    si (omnia)
    {
        _lineas_dare(constitutio_tabulam_scribere(tabula, piscina),
            linea[VII] == ' ' ? linea + VIII : "", responsum,
            capacitas);
    }
    alioquin
    {
        ansa = constitutio_ansa(tabula,
            linea + (explica ? VIII : VI), CONSTITUTIO_NULLUM, &causa);
        si (ansa == ZEPHYRUM)
        {
            sprintf(responsum, "error: %s\n", causa.textus);
        }
        alioquin si (explica)
        {
            _lineas_dare(constitutio_explicationem_scribere(tabula,
                ansa, piscina), "", responsum, capacitas);
        }
        alioquin
        {
            _valorem_describere(tabula, ansa, responsum, capacitas,
                piscina);
        }
    }
    piscina_destruere(piscina);
    redde VERUM;
}
