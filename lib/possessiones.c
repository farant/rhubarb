/* possessiones.c - vide possessiones.h */

#include "possessiones.h"
#include "chorda.h"
#include "constitutio.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define POSSESSOR        "possessiones"
#define FORMAE_TITULUS   "possessiones.formae"
#define FORMAE_MENSURA   LXIV
#define ARTES_TITULUS    "possessiones.artes"
#define SCHEDA           LXIV

#define VALOR_NUMERUS(titulus, descriptio) \
    { titulus, CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL, \
      descriptio, NIHIL, I, VERUM }
#define VALOR_TEXTUS(titulus, maximum, descriptio) \
    { titulus, CONSTITUTIO_TEXTUS, "", NIHIL, maximum, NIHIL, NIHIL, \
      descriptio, NIHIL, I, VERUM }

/* additur solum, nec quidquam renominatur: plagulae hominum sunt */
hic_manens constans ConstitutioDeclaratio VALORES[] = {
    VALOR_NUMERUS("possessiones.nummi", "Acorns in the purse"),
    VALOR_NUMERUS("possessiones.crystalli", "Dash crystals"),
    VALOR_NUMERUS("possessiones.caligae", "High jump boots"),
    VALOR_NUMERUS("possessiones.pinnae", "Feathers"),
    VALOR_NUMERUS("possessiones.calcei", "Pairs of swift shoes"),
    VALOR_NUMERUS("possessiones.asseclae", "Pets"),
    VALOR_TEXTUS(FORMAE_TITULUS, "63", "What each pet has grown into"),
    VALOR_TEXTUS(ARTES_TITULUS, "255", "The skill tree")
};

nomen structura {
    constans character* titulus;
           PeculiumRes  res;
} ResServata;

/* cetera peculii statim consumuntur aut in formis sunt */
hic_manens constans ResServata RES[] = {
    { "possessiones.crystalli", PECULIUM_CRYSTALLUS },
    { "possessiones.caligae",   PECULIUM_CALIGAE },
    { "possessiones.pinnae",    PECULIUM_PINNA },
    { "possessiones.calcei",    PECULIUM_CALCEI },
    { "possessiones.asseclae",  PECULIUM_ASSECLA }
};

#define RERUM    ((i32)(magnitudo(RES) / magnitudo(RES[ZEPHYRUM])))

hic_manens constans LudusServatusForma FORMA = {
    POSSESSOR, I, NIHIL
};

structura PossessionesServatae {
    LudusServatus* s;
      Constitutio* tabula;
     Possessiones  ultimae;          /* ut in plagula sunt */
};

vacuum
possessiones_incipere (
    Possessiones* p)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    peculium_incipere(&p->peculium, ZEPHYRUM);
    artes_incipere(&p->artes);
}


/* ==================================================
 * Formae bestiolarum: littera una cuique
 * ================================================== */

interior vacuum
_formas_scribere (
    constans Peculium* p,
            character  textus[FORMAE_MENSURA])
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        textus[k] = (character)('0' + (integer)p->formae[k]);
    }
    textus[ASSECLAE_MAXIMUS] = '\0';
}

/* forma ignota (plagula novior): simplex */
interior vacuum
_formas_legere (
    Peculium* p,
      chorda  textus)
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        i32 forma = k < textus.mensura && textus.datum[k] >= (i8)'0'
            ? (i32)textus.datum[k] - (i32)'0' : (i32)ASSECLA_SIMPLEX;

        p->formae[k] = forma < (i32)ASSECLAE_FORMAE
            ? (AsseclaForma)forma : ASSECLA_SIMPLEX;
    }
}


/* ==================================================
 * Legere
 * ================================================== */

interior s32
_numerus (
    constans PossessionesServatae* s,
               constans character* titulus)
{
    redde (s32)constitutio_numerus(s->tabula, constitutio_ansa(
        s->tabula, titulus, CONSTITUTIO_NUMERUS, NIHIL));
}

/* textus vacuus aut pravus: artes primae manent */
interior vacuum
_artes_legere (
     Artes* a,
    chorda  textus)
{
    character linea[ARTES_LINEA_MAXIMA];

    si (   textus.mensura > ZEPHYRUM
        && textus.mensura < (i32)ARTES_LINEA_MAXIMA)
    {
        memcpy(linea, textus.datum, (size_t)textus.mensura);
        linea[textus.mensura] = '\0';
        (vacuum)artes_legere(a, linea);
    }
}

interior vacuum
_legere (
    constans PossessionesServatae* s,
                     Possessiones* p)
{
    Peculium* c = &p->peculium;
         i32  k;

    possessiones_incipere(p);
    peculium_nummos_addere(c, _numerus(s, "possessiones.nummi"));
    per (k = ZEPHYRUM; k < RERUM; k++)
    {
        c->res[RES[k].res] = _numerus(s, RES[k].titulus);
    }
    si (c->res[PECULIUM_ASSECLA] > (s32)ASSECLAE_MAXIMUS)
    {
        c->res[PECULIUM_ASSECLA] = (s32)ASSECLAE_MAXIMUS;
    }
    _formas_legere(c, constitutio_textus(s->tabula, constitutio_ansa(
        s->tabula, FORMAE_TITULUS, CONSTITUTIO_TEXTUS, NIHIL)));
    _artes_legere(&p->artes, constitutio_textus(s->tabula,
        constitutio_ansa(s->tabula, ARTES_TITULUS, CONSTITUTIO_TEXTUS,
            NIHIL)));
}

PossessionesServatae*
possessiones_aperire (
    constans character* via,
               Piscina* piscina,
          Possessiones* p,
   LudusServatusStatus* status)
{
    PossessionesServatae* s;
    LudusServatusNotitia  notitia;

    possessiones_incipere(p);
    *status  = LUDUS_SERVATUS_INACCESSUS;
    s        = (PossessionesServatae*)piscina_allocare_ordinatum(
        piscina, magnitudo(*s), VIII);
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->tabula = constitutio_creare(piscina);
    si (   !s->tabula
        || !constitutio_modulum_instituere(s->tabula, POSSESSOR, I,
               NIHIL)
        || !constitutio_valores_declarare(s->tabula, POSSESSOR, VALORES,
               (i32)(magnitudo(VALORES) / magnitudo(VALORES[ZEPHYRUM])),
               NIHIL))
    {
        redde NIHIL;
    }
    memset(&notitia, ZEPHYRUM, magnitudo(notitia));
    s->s = ludus_servatus_aperire(via, &FORMA, s->tabula, piscina,
        &notitia);
    *status = notitia.status;
    si (!s->s)
    {
        constitutio_destruere(s->tabula);
        redde NIHIL;
    }
    _legere(s, p);
    s->ultimae = *p;
    redde s;
}

vacuum
possessiones_claudere (
    PossessionesServatae* s)
{
    si (!s)
    {
        redde;
    }
    ludus_servatus_claudere(s->s);
    constitutio_destruere(s->tabula);
}


/* ==================================================
 * Scribere
 * ================================================== */

interior chorda
_ch (
    constans character* literae)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)literae;
    c.mensura  = (i32)strlen(literae);
    redde c;
}

b32
possessiones_servare (
     PossessionesServatae* s,
    constans Possessiones* p,
                      s64  tempus)
{
      constans Peculium* c = &p->peculium;
     LudusServatusIndex  index;
                Piscina* scheda;
        ConstitutioGrex* grex;
              character  formae[FORMAE_MENSURA];
              character  artes[ARTES_LINEA_MAXIMA];
              character  summa[CXXVIII];
                    b32  factum;
                    i32  k;

    si (!s || memcmp(p, &s->ultimae, magnitudo(*p)) == ZEPHYRUM)
    {
        redde VERUM;
    }
    scheda = piscina_generare_dynamicum("possessiones", SCHEDA * M);
    si (!scheda)
    {
        redde FALSUM;
    }
    grex = ludus_servatus_gregem_incipere(s->s, "", tempus, scheda);
    constitutio_grex_ponere(grex, "possessiones.nummi",
        constitutio_valor_numerus(c->nummi));
    per (k = ZEPHYRUM; k < RERUM; k++)
    {
        constitutio_grex_ponere(grex, RES[k].titulus,
            constitutio_valor_numerus(c->res[RES[k].res]));
    }
    _formas_scribere(c, formae);
    constitutio_grex_ponere(grex, FORMAE_TITULUS,
        constitutio_valor_crudus(_ch(formae)));
    artes_scribere(&p->artes, artes);
    constitutio_grex_ponere(grex, ARTES_TITULUS,
        constitutio_valor_crudus(_ch(artes)));
    sprintf(summa, "%d %s, %d pets", (integer)c->nummi,
        peculium_nummi_titulus(c->nummi),
        (integer)c->res[PECULIUM_ASSECLA]);
    memset(&index, ZEPHYRUM, magnitudo(index));
    index.summa   = _ch(summa);
    index.tempus  = tempus;
    factum = ludus_servatus_committere(s->s, grex, &index, NIHIL);
    si (factum)
    {
        s->ultimae = *p;
    }
    piscina_destruere(scheda);
    redde factum;
}


/* ==================================================
 * Transferre
 * ================================================== */

b32
possessiones_transferre (
    constans character* vetus,
    constans character* nova,
               Piscina* piscina,
                   s64  tempus)
{
    PossessionesServatae* s;
            Possessiones  data;
            Possessiones  vacuae;
     LudusServatusStatus  status;
                     b32  factum;

    si (filum_existit(nova) || !filum_existit(vetus))
    {
        redde FALSUM;
    }
    s = possessiones_aperire(vetus, piscina, &data, &status);
    si (!s)
    {
        redde FALSUM;
    }
    possessiones_claudere(s);
    s = possessiones_aperire(nova, piscina, &vacuae, &status);
    si (!s)
    {
        redde FALSUM;
    }
    factum = possessiones_servare(s, &data, tempus);
    possessiones_claudere(s);
    redde factum;
}
