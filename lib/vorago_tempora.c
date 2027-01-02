/* vorago_tempora.c - vide vorago_tempora.h */

#include "vorago_tempora.h"
#include "chorda.h"
#include "sigillum.h"
#include "vorago_campi.h"
#include "vorago_soni.h"
#include "vorago_umbra.h"
#include <stdio.h>
#include <string.h>

#define GENUS       "vorago.campus"
#define ID_MENSURA  LXIV

hic_manens constans LudusServatusForma FORMA = { "vorago", I, NIHIL };

#define VALOR_UMBRAE  "vorago.umbra"
#define VALOR_SONI    "vorago.sonus"

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { VALOR_UMBRAE, CONSTITUTIO_VERITAS, "verum", NIHIL, NIHIL, NIHIL,
      NIHIL, "Show the ghost of the best run", NIHIL, I, VERUM },
    { VALOR_SONI, CONSTITUTIO_NUMERUS, "2", "0", "3", NIHIL,
      NIHIL, "How loud: 0 is off, 3 is full", NIHIL, I, VERUM }
};

hic_manens constans ConstitutioDeclaratio CAMPI[] = {
    { "optimum", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Best time, in steps of the game", NIHIL, I, VERUM },
    { "victoriae", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Times finished", NIHIL, I, VERUM },
    { "sigillum", CONSTITUTIO_TEXTUS, "", NIHIL, "64", NIHIL, NIHIL,
      "Which version of the level", NIHIL, I, VERUM },
    { "acta", CONSTITUTIO_TEXTUS, "", NIHIL, "600000", NIHIL, NIHIL,
      "Steering of the best run, for the ghost", NIHIL, I, VERUM }
};

b32
vorago_tempora_declarare (
         Constitutio* tabula,
    ConstitutioCausa* causa)
{
    ConstitutioGenusRecordi g;

    memset(&g, ZEPHYRUM, magnitudo(g));
    g.titulus     = GENUS;
    g.descriptio  = "Best time of one level";
    g.campi       = CAMPI;
    g.camporum     = (i32)(magnitudo(CAMPI)
        / magnitudo(CAMPI[ZEPHYRUM]));
    g.progreditur  = VERUM;
    redde constitutio_modulum_instituere(tabula, "vorago", I, causa)
        && constitutio_valores_declarare(tabula, "vorago", VALORES,
            (i32)(magnitudo(VALORES) / magnitudo(VALORES[ZEPHYRUM])),
            causa)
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

chorda
vorago_tempora_sigillum_campi (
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

interior vacuum
_acta_ponere (
    VoragoTempora* t,
              i32  k,
           chorda  acta)
{
    t->actorum_gradus[k]  = vorago_umbra_gradus(acta);
    t->acta[k]            = chorda_transcribere(acta, t->piscina);
}

vacuum
vorago_tempora_vacare (
    VoragoTempora* t,
          Piscina* piscina)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
    t->piscina  = piscina;
    t->umbra    = VERUM;
    t->sonus    = VORAGO_SONI_ORDINARIUM;
}

LudusExemplarConditio
vorago_tempora_exemplar_condere (
    constans character* via)
{
    redde ludus_exemplar_condere(via, &FORMA);
}

LudusExemplarInventio
vorago_tempora_exemplar_quaerere (
    constans character* via,
               Piscina* piscina,
         LudusExemplar* exemplar)
{
    redde ludus_exemplar_quaerere(via, &FORMA, piscina, exemplar);
}

LudusRestitutio
vorago_tempora_restituere (
        constans character* via,
    constans LudusExemplar* exemplar,
                   Piscina* piscina,
                    chorda* laesa)
{
    redde ludus_exemplar_restituere(via, exemplar->via, &FORMA,
        piscina, laesa);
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

    vorago_tempora_vacare(t, piscina);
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
            "sigillum")), vorago_tempora_sigillum_campi(k, hex)))
        {
            t->optima[k] = (i32)constitutio_numerus(tabula, _ansa(t, k,
                "optimum"));
            _acta_ponere(t, k, constitutio_textus(tabula, _ansa(t, k,
                "acta")));
        }
    }
    t->umbra = constitutio_veritas(tabula, constitutio_ansa(tabula,
        VALOR_UMBRAE, CONSTITUTIO_VERITAS, NIHIL));
    t->sonus = (i32)constitutio_numerus(tabula, constitutio_ansa(
        tabula, VALOR_SONI, CONSTITUTIO_NUMERUS, NIHIL));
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
    si (!chorda_aequalis(t->acta[k], constitutio_textus(t->tabula,
        _ansa(t, k, "acta"))))
    {
        constitutio_grex_campum_ponere(grex, id, "acta",
            constitutio_valor_textus(t->acta[k]));
    }
    constitutio_grex_campum_ponere(grex, id, "sigillum",
        constitutio_valor_crudus(vorago_tempora_sigillum_campi(k,
        hex)));
    per (j = ZEPHYRUM; j < VORAGO_TEMPORA_MAXIMA; j++)
    {
        perfecti += t->optima[j] > ZEPHYRUM ? I : ZEPHYRUM;
    }
    sprintf(summa, "levels finished %u/%u", perfecti,
        vorago_campi_numerus());
    index.campus = _ch(vorago_campi_titulus(k));
    index.sigillum = _ch(hex);
    index.summa = _ch(summa);
    index.tempus = tempus;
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
           chorda  acta,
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
    novum         = t->optima[k] == ZEPHYRUM || gradus < t->optima[k];
    t->optima[k]  = novum ? gradus : t->optima[k];
    t->victoriae[k]++;
    si (   acta.mensura > ZEPHYRUM && (gradus < t->actorum_gradus[k]
        || t->actorum_gradus[k] == ZEPHYRUM))
    {
        _acta_ponere(t, k, acta);
    }
    si (t->s && !_scribere(t, k, tempus) && servatum)
    {
        *servatum = FALSUM;
    }
    redde novum;
}

vacuum
vorago_tempora_acta_abicere (
    VoragoTempora* t,
              i32  k)
{
    si (k < VORAGO_TEMPORA_MAXIMA)
    {
        t->actorum_gradus[k]  = ZEPHYRUM;
        t->acta[k].mensura    = ZEPHYRUM;
    }
}

interior b32
_morem_scribere (
          VoragoTempora* t,
     constans character* titulus,
       ConstitutioValor  valor,
                    s64  tempus)
{
    LudusServatusIndex  index;
               Piscina* piscina;
       ConstitutioGrex* grex;
                   b32  factum;

    si (!t->s)
    {
        redde VERUM;
    }
    piscina  = piscina_generare_dynamicum("vorago_mores", LXIV * M);
    grex     = ludus_servatus_gregem_incipere(t->s, "", tempus,
        piscina);
    constitutio_grex_ponere(grex, titulus, valor);
    index.campus = _ch("");
    index.sigillum = _ch("");
    index.summa = _ch("settings");
    index.tempus = tempus;
    factum = ludus_servatus_committere(t->s, grex, &index, NIHIL);
    piscina_destruere(piscina);
    redde factum;
}

b32
vorago_tempora_umbram_ponere (
    VoragoTempora* t,
              b32  umbra,
              s64  tempus)
{
    t->umbra = umbra;
    redde _morem_scribere(t, VALOR_UMBRAE,
        constitutio_valor_veritas(umbra), tempus);
}

b32
vorago_tempora_sonum_ponere (
    VoragoTempora* t,
              i32  sonus,
              s64  tempus)
{
    t->sonus = sonus;
    redde _morem_scribere(t, VALOR_SONI,
        constitutio_valor_numerus((s32)sonus), tempus);
}

vacuum
vorago_tempora_claudere (
    VoragoTempora* t)
{
    ludus_servatus_claudere(t->s);
    t->s = NIHIL;
}
