/* vorago_tempora.c - vide vorago_tempora.h */

#include "vorago_tempora.h"
#include "chorda.h"
#include "sigillum.h"
#include "vorago_campi.h"
#include <stdio.h>
#include <string.h>

#define GENUS       "vorago.campus"
#define ID_MENSURA  LXIV

hic_manens constans LudusServatusForma FORMA = { "vorago", I, NIHIL };

hic_manens constans ConstitutioDeclaratio CAMPI[] = {
    { "optimum", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Best time, in steps of the game", NIHIL, I, VERUM },
    { "victoriae", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Times finished", NIHIL, I, VERUM },
    { "sigillum", CONSTITUTIO_TEXTUS, "", NIHIL, "64", NIHIL, NIHIL,
      "Which version of the level", NIHIL, I, VERUM }
};

b32
vorago_tempora_declarare (
         Constitutio* tabula,
    ConstitutioCausa* causa)
{
    ConstitutioGenusRecordi g;

    memset(&g, ZEPHYRUM, magnitudo(g));
    g.titulus      = GENUS;
    g.descriptio   = "Best time of one level";
    g.campi        = CAMPI;
    g.camporum     = (i32)(magnitudo(CAMPI)
        / magnitudo(CAMPI[ZEPHYRUM]));
    g.progreditur  = VERUM;
    redde constitutio_modulum_instituere(tabula, "vorago", I, causa)
        && constitutio_genus_declarare(tabula, "vorago", &g, causa);
}

interior chorda
_ch (
    constans character* literae)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)literae;
    c.mensura  = (i32)strlen(literae);
    redde c;
}

interior chorda
_id (
          i32 k,
    character id[ID_MENSURA])
{
    sprintf(id, "progressus:%.40s", vorago_campi_titulus(k));
    redde _ch(id);
}

interior chorda
_sigillum_campi (
          i32 k,
    character hex[SIGILLUM_HEX_MENSURA])
{
      chorda textus = vorago_campi_textus(k);
    Sigillum s = sigillum_computare(textus.datum,
        (memoriae_index)textus.mensura);

    sigillum_hex(&s, hex);
    redde _ch(hex);
}

/* ansa campi recordi vivi; ZEPHYRUM (valor neuter) si nullum */
interior i32
_ansa (
    constans VoragoTempora* t,
                       i32  k,
        constans character* campus)
{
    character id[ID_MENSURA];
          i32 r = constitutio_recordum(t->tabula, _id(k, id));

    si (   r == ZEPHYRUM
        || !constitutio_recordum_vivit(t->tabula, r))
    {
        redde ZEPHYRUM;
    }
    redde constitutio_campi_ansa(t->tabula, r, constitutio_campus(
        t->tabula, constitutio_genus(t->tabula, GENUS, NIHIL), campus,
        CONSTITUTIO_NULLUM, NIHIL));
}

b32
vorago_tempora_aperire (
           VoragoTempora* t,
      constans character* via,
             Constitutio* tabula,
                 Piscina* piscina,
    LudusServatusNotitia* notitia)
{
    character hex[SIGILLUM_HEX_MENSURA];
          i32 k;

    memset(t, ZEPHYRUM, magnitudo(*t));
    t->tabula  = tabula;
    t->s       = ludus_servatus_aperire(via, &FORMA, tabula, piscina,
        notitia);
    si (!t->s)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < vorago_campi_numerus()
        && k < VORAGO_TEMPORA_MAXIMA; k++)
    {
        t->victoriae[k] = (i32)constitutio_numerus(tabula, _ansa(t, k,
            "victoriae"));
        si (chorda_aequalis(constitutio_textus(tabula, _ansa(t, k,
            "sigillum")), _sigillum_campi(k, hex)))
        {
            t->optima[k] = (i32)constitutio_numerus(tabula, _ansa(t, k,
                "optimum"));
        }
    }
    redde VERUM;
}

interior b32
_scribere (
    VoragoTempora* t,
              i32  k,
              s64  tempus)
{
     LudusServatusIndex  index;
                Piscina* piscina;
        ConstitutioGrex* grex;
       ConstitutioCausa  causa;
              character  hex[SIGILLUM_HEX_MENSURA];
              character  id_literae[ID_MENSURA];
              character  summa[LXIV];
                 chorda  id = _id(k, id_literae);
                    i32  r = constitutio_recordum(t->tabula, id);
                    i32  perfecti = ZEPHYRUM;
                    i32  j;
                    b32  factum;

    piscina  = piscina_generare_dynamicum("vorago_tempora", LXIV * M);
    grex     = ludus_servatus_gregem_incipere(t->s, "", tempus,
        piscina);
    si (r == ZEPHYRUM || !constitutio_recordum_vivit(t->tabula, r))
    {
        constitutio_grex_recordum_addere(grex, GENUS, id);
    }
    constitutio_grex_campum_ponere(grex, id, "optimum",
        constitutio_valor_numerus((s32)t->optima[k]));
    constitutio_grex_campum_ponere(grex, id, "victoriae",
        constitutio_valor_numerus((s32)t->victoriae[k]));
    constitutio_grex_campum_ponere(grex, id, "sigillum",
        constitutio_valor_crudus(_sigillum_campi(k, hex)));
    per (j = ZEPHYRUM; j < VORAGO_TEMPORA_MAXIMA; j++)
    {
        perfecti += t->optima[j] > ZEPHYRUM ? I : ZEPHYRUM;
    }
    sprintf(summa, "levels finished %u/%u", perfecti,
        vorago_campi_numerus());
    index.campus    = _ch(vorago_campi_titulus(k));
    index.sigillum  = _ch(hex);
    index.summa     = _ch(summa);
    index.tempus    = tempus;
    factum = ludus_servatus_committere(t->s, grex, &index, &causa);
    piscina_destruere(piscina);
    redde factum;
}

b32
vorago_tempora_addere (
    VoragoTempora* t,
              i32  k,
              i32  gradus,
              s64  tempus,
              b32* servatum)
{
    b32 novum;

    si (servatum)
    {
        *servatum = VERUM;
    }
    si (k >= VORAGO_TEMPORA_MAXIMA || k >= vorago_campi_numerus())
    {
        redde FALSUM;
    }
    novum = t->optima[k] == ZEPHYRUM || gradus < t->optima[k];
    t->optima[k] = novum ? gradus : t->optima[k];
    t->victoriae[k]++;
    si (t->s && !_scribere(t, k, tempus) && servatum)
    {
        *servatum = FALSUM;
    }
    redde novum;
}

vacuum
vorago_tempora_claudere (
    VoragoTempora* t)
{
    ludus_servatus_claudere(t->s);
    t->s = NIHIL;
}
