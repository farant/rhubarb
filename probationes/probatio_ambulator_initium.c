/* probatio_ambulator_initium.c - verba memoriae et mundi ante lineam
 * mandati: quid vincat, quid taceat, quid intactum maneat */
#include "latina.h"
#include "ambulator_constitutio.h"
#include "ambulator_initium.h"
#include "constitutio.h"
#include "credo.h"
#include "piscina.h"
#include <stdio.h>
#include <string.h>

#define VERBORUM  XXXII

/* linea mandati ex textu, spatiis divisa */
interior integer
_lineam (
        CredoContextus*  c,
    constans character*  textus,
             character** argv)
{
    character* p = (character*)piscina_allocare(c->piscina,
        strlen(textus) + I);
      integer n = 0;

    strcpy(p, textus);
    per (p = strtok(p, " "); p; p = strtok(NIHIL, " "))
    {
        argv[n++] = p;
    }
    redde n;
}

interior b32
_fit (
                    CredoContextus* c,
    constans AmbulatorInitiiMundus* mundus,
                constans character* memoria,
                constans character* data,
                constans character* exspectata)
{
                    character* argv[VERBORUM];
    AmbulatorInitiumDilatatum  d;
                    character  linea[D];
                      integer  argc = _lineam(c, data, argv);
                      integer  k;

    linea[ZEPHYRUM] = '\0';
    si (!ambulator_initium_dilatare(&d, mundus, memoria, argc, argv,
        c->piscina))
    {
        redde FALSUM;
    }
    per (k = 0; k < d.argc; k++)
    {
        strcat(linea, k ? " " : "");
        strcat(linea, d.argv[k]);
    }
    si (strcmp(linea, exspectata) != ZEPHYRUM)
    {
        imprimere("    fit: %s\n", linea);
        redde FALSUM;
    }
    redde d.argv[d.argc] == NIHIL;
}

interior vacuum
_sectio_dilatatio (
    CredoContextus* c)
{
    constans AmbulatorInitiiMundus m = { "Alibi",
        "-terrenum 7 -hora 11",
        AMBULATOR_MUNDUS_ALIUS };
    constans character* memoria
        = "-fenestra\n-possessiones\ns/a b.volumen\n-electio\n1";

    CREDO_GRADUS("sine memoria et mundo linea eadem manet");
    CREDO_VERUM(_fit(c, NIHIL, "", "p -hora 3", "p -hora 3"));

    CREDO_GRADUS("memoria ante optiones scriptas stat: hae vincunt");
    CREDO_VERUM(_fit(c, NIHIL, memoria, "p -schirmus",
        "p -fenestra -possessiones s/a b.volumen -electio 1"
        " -schirmus"));

    CREDO_GRADUS("servatum scriptum aut officina: memoria de eo tacet");
    CREDO_VERUM(_fit(c, NIHIL, memoria, "p -possessiones x",
        "p -fenestra -possessiones x"));
    CREDO_VERUM(_fit(c, NIHIL, memoria, "p -genitor betula",
        "p -fenestra -genitor betula"));

    CREDO_GRADUS("mundus electus insulam scriptam et memoratam vincit,"
        " horam scriptam non vincit");
    CREDO_VERUM(_fit(c, &m, "-insula\n0\n-fenestra",
        "p -insula 0 -hora 20",
        "p -fenestra -terrenum 7 -hora 11 -hora 20"));
}

interior vacuum
_sectio_mundi (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    CREDO_GRADUS("insula tacita ordinaria est, 0 vetus");
    CREDO_VERUM(ambulator_initii_mundus(ambulator_initii_mundus_insulae(
        AMBULATOR_INSULA_TACITA))->communis
        == AMBULATOR_MUNDUS_ORDINARIUS);
    CREDO_VERUM(ambulator_initii_mundus(ambulator_initii_mundus_insulae(
        ZEPHYRUM))->communis == AMBULATOR_MUNDUS_VETUS);
    CREDO_NIHIL(ambulator_initii_mundus(ambulator_initii_mundorum()));

    CREDO_GRADUS("linea XXXIII litteras capit: tituli breves");
    per (k = ZEPHYRUM; k < ambulator_initii_mundorum(); k++)
    {
        CREDO_VERUM(strlen(ambulator_initii_mundus(k)->titulus)
            <= XVI);
    }
}

interior vacuum
_sectio_memoria (
    CredoContextus* c)
{
             character* argv[VERBORUM];
      ConstitutioCausa  causa;
           Constitutio* t = constitutio_creare(c->piscina);
               integer  n;

    CREDO_NECESSE(t != NIHIL);
    CREDO_VERUM(*ambulator_initii_verba(t, c->piscina) == '\0');
    CREDO_NECESSE(ambulator_initium_instituere(t, &causa));
    CREDO_VERUM(*ambulator_initii_verba(t, c->piscina) == '\0');

    CREDO_GRADUS("-memora ipsum non meminit; sola memoriam delet");
    n = _lineam(c, "p -fenestra -memora -possessiones a/b.volumen",
        argv);
    CREDO_VERUM(ambulator_initium_memorare(t, n, argv, C, c->piscina,
        &causa));
    CREDO_VERUM(strcmp(ambulator_initii_verba(t, c->piscina),
        "-fenestra\n-possessiones\na/b.volumen") == ZEPHYRUM);
    n = _lineam(c, "p -memora", argv);
    CREDO_VERUM(ambulator_initium_memorare(t, n, argv, C, c->piscina,
        &causa));
    CREDO_VERUM(*ambulator_initii_verba(t, c->piscina) == '\0');
    constitutio_destruere(t);
}

/* in plagula editionum, inter editiones ceteras */
interior vacuum
_sectio_plagula (
    CredoContextus* c)
{
            AmbulatorConstitutio* a;
    AmbulatorConstitutioOptiones  o;
                ConstitutioCausa  causa;
                       character* argv[VERBORUM];
                       character  via[DCC];
                             Xar* vitia;
                         integer  n;
                             i32  k;

    a = (AmbulatorConstitutio*)piscina_allocare(c->piscina,
        magnitudo(*a));
    sprintf(via, "%.400s/editiones.volumen", credo_area(c));
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.via_editionum = via;
    n = _lineam(c, "p -possessiones D:/ludi/mei%.volumen -electio 1",
        argv);
    CREDO_GRADUS("post claudere et iterum aperire eadem verba");
    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_NECESSE(ambulator_constitutionem_creare(a, &o, c->piscina,
            &vitia));
        CREDO_NECESSE(a->acta != NIHIL);
        CREDO_AEQUALIS_I32(xar_numerus(vitia), ZEPHYRUM);
        si (k == ZEPHYRUM)
        {
            CREDO_VERUM(ambulator_initium_memorare(a->tabula, n, argv,
                C,
                c->piscina, &causa));
        }
        CREDO_VERUM(strcmp(ambulator_initii_verba(a->tabula,
            c->piscina), "-possessiones\nD:/ludi/mei%.volumen\n-electio"
            "\n1") == ZEPHYRUM);
        ambulator_constitutionem_destruere(a);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "dilatatio", _sectio_dilatatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mundi", _sectio_mundi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "memoria", _sectio_memoria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagula", _sectio_plagula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_initium", SECTIONES);
}
