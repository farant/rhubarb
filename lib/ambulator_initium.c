/* ambulator_initium.c - vide ambulator_initium.h */

#include "ambulator_initium.h"
#include "chorda.h"
#include <string.h>

#define POSSESSOR  "initium"

hic_manens constans AmbulatorInitiiMundus MUNDI[] = {
    { "New island", "-insula 1", AMBULATOR_MUNDUS_NOVUS },
    { "Old island", "-insula 0", AMBULATOR_MUNDUS_VETUS },
    /* oppidum in solo probationis, sine loco servato: cum in insula
     * nova stabit, haec linea tollenda est */
    { "Hill town", "-terrenum 7 -oppidum 1 -vestita -machina -liber"
        " -hora 11 -initium-x -5 -initium-z -138 -gyrus 90 -electio 1",
      AMBULATOR_MUNDUS_ALIUS }
};

hic_manens constans ConstitutioDeclaratio VALORES[] = {
    { AMBULATOR_INITII_VALOR, CONSTITUTIO_TEXTUS, "", NIHIL, "4000",
      NIHIL, NIHIL, "Start options this computer remembers", NIHIL, I,
      FALSUM }
};

i32
ambulator_initii_mundorum (vacuum)
{
    redde (i32)(magnitudo(MUNDI) / magnitudo(MUNDI[ZEPHYRUM]));
}

constans AmbulatorInitiiMundus*
ambulator_initii_mundus (
    i32 k)
{
    redde k < ambulator_initii_mundorum() ? &MUNDI[k] : NIHIL;
}

i32
ambulator_initii_mundus_insulae (
    s64 insula)
{
    AmbulatorMundus communis = ambulator_mundus_petitus(insula);
                i32 k;

    per (k = ZEPHYRUM; k < ambulator_initii_mundorum(); k++)
    {
        si (MUNDI[k].communis == communis)
        {
            redde k;
        }
    }
    redde ZEPHYRUM;
}

/* exemplar NUL terminatum; chorda vacua "" fit, non NIHIL */
interior character*
_exemplar (
      chorda  s,
    Piscina* piscina)
{
    character* textus = (character*)piscina_allocare(piscina,
        (memoriae_index)s.mensura + I);

    si (textus)
    {
        si (s.mensura > ZEPHYRUM)
        {
            memcpy(textus, s.datum, s.mensura);
        }
        textus[s.mensura] = '\0';
    }
    redde textus;
}

b32
ambulator_initium_instituere (
         Constitutio* tabula,
    ConstitutioCausa* causa)
{
    redde constitutio_modulum_instituere(tabula, POSSESSOR, I, causa)
        && constitutio_valores_declarare(tabula, POSSESSOR, VALORES,
            (i32)(magnitudo(VALORES) / magnitudo(VALORES[ZEPHYRUM])),
            causa);
}

constans character*
ambulator_initii_verba (
    constans Constitutio* tabula,
                 Piscina* piscina)
{
    ConstitutioCausa causa;
                 i32 ansa = tabula ? constitutio_ansa(tabula,
                     AMBULATOR_INITII_VALOR, CONSTITUTIO_TEXTUS, &causa)
                     : ZEPHYRUM;

    redde ansa == ZEPHYRUM ? ""
        : _exemplar(constitutio_textus(tabula, ansa), piscina);
}

b32
ambulator_initium_memorare (
           Constitutio*  tabula,
               integer   argc,
             character** argv,
                   s64   tempus,
               Piscina*  piscina,
      ConstitutioCausa*  causa)
{
    ConstitutioAuctor  auctor;
            character* textus;
       memoriae_index  mensura = I;
              integer  k;

    per (k = I; k < argc; k++)
    {
        mensura += strlen(argv[k]) + I;
    }
    textus = (character*)piscina_allocare(piscina, mensura);
    si (!textus)
    {
        redde FALSUM;
    }
    textus[ZEPHYRUM] = '\0';
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], AMBULATOR_INITII_MEMORIA) == ZEPHYRUM)
        {
            perge;
        }
        si (textus[ZEPHYRUM])
        {
            strcat(textus, "\n");
        }
        strcat(textus, argv[k]);
    }
    auctor.auctor        = chorda_ex_literis("homo", piscina);
    auctor.additamentum  = chorda_ex_literis("", piscina);
    auctor.tempus        = tempus;
    redde constitutio_ponere(tabula, CONSTITUTIO_MANUS, &auctor,
        AMBULATOR_INITII_VALOR,
        constitutio_valor_textus(chorda_ex_literis(textus, piscina)),
        causa);
}


/* ==================================================
 * Dilatatio
 * ================================================== */

/* optio quae valorem secum fert et tacenda est? */
interior b32
_tacenda (
    constans character* verbum,
                   b32  sine_servato,
                   b32  sine_insula)
{
    redde (sine_servato
            && (strcmp(verbum, "-possessiones") == ZEPHYRUM
                || strcmp(verbum, "-electio") == ZEPHYRUM))
        || (sine_insula && strcmp(verbum, "-insula") == ZEPHYRUM);
}

/* verba divisa addere; plagula ipsa scinditur */
interior vacuum
_verba_addere (
    AmbulatorInitiumDilatatum* d,
                    character* verba,
                    character  divisor,
                          b32  sine_servato,
                          b32  sine_insula)
{
    character* p = verba;

    dum (p && *p)
    {
        character* finis = strchr(p, divisor);

        si (finis)
        {
            *finis++ = '\0';
        }
        si (_tacenda(p, sine_servato, sine_insula))
        {
            /* cum valore suo */
            p = finis ? strchr(finis, divisor) : NIHIL;
            p = p ? p + I : NIHIL;
            perge;
        }
        d->argv[d->argc++]  = p;
        p                   = finis;
    }
}

interior i32
_verborum (
    constans character* verba,
             character  divisor)
{
    i32 n = I;

    per (; *verba; verba++)
    {
        n += *verba == divisor ? I : ZEPHYRUM;
    }
    redde n;
}

b32
ambulator_initium_dilatare (
         AmbulatorInitiumDilatatum*  d,
    constans AmbulatorInitiiMundus*  mundus,
                constans character*  memoria,
                           integer   argc,
                         character** argv,
                           Piscina*  piscina)
{
    character* servata;
    character* mundi         = NIHIL;
          b32  sine_servato  = FALSUM;
          i32  n             = (i32)argc + _verborum(memoria, '\n') + I;
      integer  k;

    per (k = I; k < argc; k++)
    {
        si (   strcmp(argv[k], "-possessiones") == ZEPHYRUM
            || strcmp(argv[k], "-genitor")      == ZEPHYRUM)
        {
            sine_servato = VERUM;
        }
    }
    servata = _exemplar(chorda_ex_literis(memoria, piscina), piscina);
    si (mundus)
    {
        n += _verborum(mundus->verba, ' ');
        mundi = _exemplar(chorda_ex_literis(mundus->verba, piscina),
            piscina);
    }
    d->argc  = ZEPHYRUM;
    d->argv  = (character**)piscina_allocare_ordinatum(piscina,
        (memoriae_index)n * magnitudo(character*), VIII);
    si (!servata || !d->argv || (mundus && !mundi))
    {
        redde FALSUM;
    }
    si (argc > ZEPHYRUM)
    {
        d->argv[d->argc++] = argv[ZEPHYRUM];
    }
    _verba_addere(d, servata, '\n', sine_servato, mundus != NIHIL);
    _verba_addere(d, mundi, ' ', FALSUM, FALSUM);
    per (k = I; k < argc; k++)
    {
        si (mundus && _tacenda(argv[k], FALSUM, VERUM))
        {
            k++;
            perge;
        }
        d->argv[d->argc++] = argv[k];
    }
    d->argv[d->argc] = NIHIL;
    redde VERUM;
}
