/* tiro_servata.c - vide tiro_servata.h */

#include "tiro_servata.h"
#include "chorda.h"
#include <stdio.h>
#include <string.h>

constans LudusServatusForma TIRO_SERVATI_FORMA = { "tiro", I, NIHIL };

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { "tiro.gyrus", CONSTITUTIO_NUMERUS, "1", "1", NIHIL, NIHIL, NIHIL,
      "Round to play next", NIHIL, I, VERUM },
    { "tiro.optimus", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL,
      NIHIL, "Highest round finished", NIHIL, I, VERUM },
    { "tiro.lumina", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Lights gathered in all rounds", NIHIL, I, VERUM }
};

TiroProgressus
tiro_progressus_novus (
    vacuum)
{
    TiroProgressus p;

    p.gyrus    = I;
    p.optimus  = ZEPHYRUM;
    p.lumina   = ZEPHYRUM;
    redde p;
}

interior i32
_legere (
    constans TiroServata* servata,
      constans character* titulus)
{
    redde (i32)constitutio_numerus(servata->tabula, constitutio_ansa(
        servata->tabula, titulus, CONSTITUTIO_NUMERUS, NIHIL));
}

b32
tiro_servata_aperire (
            TiroServata* servata,
     constans character* via,
         TiroProgressus* progressus,
    LudusServatusStatus* status)
{
    LudusServatusNotitia notitia;

    memset(servata, ZEPHYRUM, magnitudo(*servata));
    *status      = LUDUS_SERVATUS_INACCESSUS;
    *progressus  = tiro_progressus_novus();
    servata->piscina  = piscina_generare_dynamicum("tiro.servata",
        LXIV * M);
    servata->tabula   = servata->piscina
        ? constitutio_creare(servata->piscina) : NIHIL;
    si (   !servata->tabula
        || !constitutio_modulum_instituere(servata->tabula, "tiro", I,
            NIHIL)
        || !constitutio_valores_declarare(servata->tabula, "tiro",
            VALORES, (i32)(magnitudo(VALORES)
            / magnitudo(VALORES[ZEPHYRUM])), NIHIL))
    {
        tiro_servata_claudere(servata);
        redde FALSUM;
    }
    servata->s  = ludus_servatus_aperire(via, &TIRO_SERVATI_FORMA,
        servata->tabula, servata->piscina, &notitia);
    *status     = notitia.status;
    si (!servata->s)
    {
        tiro_servata_claudere(servata);
        redde FALSUM;
    }
    progressus->gyrus    = _legere(servata, "tiro.gyrus");
    progressus->optimus  = _legere(servata, "tiro.optimus");
    progressus->lumina   = _legere(servata, "tiro.lumina");
    redde VERUM;
}

b32
tiro_servata_scribere (
                TiroServata* servata,
    constans TiroProgressus* progressus,
                        s64  tempus)
{
    LudusServatusIndex  index;
       ConstitutioGrex* grex;
               Piscina* piscina;
             character  summa[LXIV];
                   b32  factum;

    si (!servata->s)
    {
        redde VERUM;
    }
    piscina = piscina_generare_dynamicum("tiro.scriptio", IV * M);
    si (!piscina)
    {
        redde FALSUM;
    }
    grex = ludus_servatus_gregem_incipere(servata->s, "", tempus,
        piscina);
    constitutio_grex_ponere(grex, "tiro.gyrus",
        constitutio_valor_numerus((s32)progressus->gyrus));
    constitutio_grex_ponere(grex, "tiro.optimus",
        constitutio_valor_numerus((s32)progressus->optimus));
    constitutio_grex_ponere(grex, "tiro.lumina",
        constitutio_valor_numerus((s32)progressus->lumina));
    sprintf(summa, "Round %u, %u lights", progressus->gyrus,
        progressus->lumina);
    memset(&index, ZEPHYRUM, magnitudo(index));
    index.campus    = chorda_ex_literis("", piscina);
    index.sigillum  = index.campus;
    index.summa     = chorda_ex_literis(summa, piscina);
    index.tempus    = tempus;
    factum = grex && ludus_servatus_committere(servata->s, grex, &index,
        NIHIL);
    piscina_destruere(piscina);
    redde factum;
}

vacuum
tiro_servata_claudere (
    TiroServata* servata)
{
    ludus_servatus_claudere(servata->s);
    si (servata->tabula)
    {
        constitutio_destruere(servata->tabula);
    }
    si (servata->piscina)
    {
        piscina_destruere(servata->piscina);
    }
    memset(servata, ZEPHYRUM, magnitudo(*servata));
}
