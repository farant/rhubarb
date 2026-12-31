/* probatio_cursus_ludi.c - optiones communes, homo, horologium */
#include "latina.h"
#include "credo.h"
#include "cursus_ludi.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

interior b32
_legere (
    CursusLudi* c,
     character* a,
     character* b,
     character* d)
{
     OptionesPars  pars;
    OptionesCausa  causa;
        character* argv[IV];
        character  ludus[]  = "proba";
          integer  argc     = I;

    argv[ZEPHYRUM]  = ludus;
    argc            += a ? I : ZEPHYRUM;
    argc            += b ? I : ZEPHYRUM;
    argc            += d ? I : ZEPHYRUM;
    argv[I]         = a;
    argv[II]        = b;
    argv[III]       = d;
    cursus_ludi_initiare(c, "proba");
    pars = cursus_ludi_pars(c);
    redde optiones_ludi_legere(&pars, I, argc, argv, &causa);
}

interior vacuum
_sectio_homo (
    CredoContextus* c)
{
    CursusLudi cursus;
     character occulta[]   = "-occulta";
     character fixus[]     = "-fixus";
     character quadra[]    = "-quadra";
     character acta[]      = "-acta";
     character inscribe[]  = "-inscribe";
     character valor[]     = "10";

    (vacuum)c;
    CREDO_VERUM(_legere(&cursus, NIHIL, NIHIL, NIHIL));
    CREDO_VERUM(cursus_ludi_homo(&cursus));
    CREDO_AEQUALIS_I32(cursus.latera[ZEPHYRUM], 1280u);
    CREDO_VERUM(_legere(&cursus, occulta, NIHIL, NIHIL));
    CREDO_FALSUM(cursus_ludi_homo(&cursus));
    CREDO_VERUM(_legere(&cursus, fixus, NIHIL, NIHIL));
    CREDO_FALSUM(cursus_ludi_homo(&cursus));
    CREDO_VERUM(_legere(&cursus, quadra, valor, NIHIL));
    CREDO_FALSUM(cursus_ludi_homo(&cursus));
    CREDO_VERUM(_legere(&cursus, acta, valor, NIHIL));
    CREDO_FALSUM(cursus_ludi_homo(&cursus));
    CREDO_VERUM(_legere(&cursus, inscribe, valor, NIHIL));
    CREDO_FALSUM(cursus_ludi_homo(&cursus));
}

interior vacuum
_sectio_horologium (
    CredoContextus* c)
{
        CursusLudi cursus;
    HorologiumLudi tempus;
           Captura captura;
         character capturae[]  = "-capturae";
         character indices[]   = "3,5";
         character prava[]     = "5,3";
         character fixus[]     = "-fixus";
         character basis[DXII];
         character sedes[DXII];

    CREDO_VERUM(_legere(&cursus, NIHIL, NIHIL, NIHIL));
    CREDO_VERUM(cursus_ludi_horologium(&cursus, XVI, &tempus,
        &captura));
    CREDO_AEQUALIS_I32(tempus.genus, HOROLOGIUM_LUDI_VERUM);
    CREDO_VERUM(strcmp(captura.basis, "build/proba/quadrum")
        == ZEPHYRUM);
    CREDO_GRADUS("capturae sine -fixus recusantur, pravae quoque");
    CREDO_VERUM(_legere(&cursus, capturae, indices, NIHIL));
    CREDO_FALSUM(cursus_ludi_horologium(&cursus, XVI, &tempus,
        &captura));
    CREDO_VERUM(_legere(&cursus, fixus, capturae, prava));
    CREDO_FALSUM(cursus_ludi_horologium(&cursus, XVI, &tempus,
        &captura));
    CREDO_GRADUS("directorium capturarum creatur");
    sprintf(sedes, "%.300s/a/b", credo_area(c));
    sprintf(basis, "%.400s/quadrum", sedes);
    CREDO_VERUM(_legere(&cursus, fixus, capturae, indices));
    cursus.basis = basis;
    CREDO_VERUM(cursus_ludi_horologium(&cursus, XVI, &tempus,
        &captura));
    CREDO_AEQUALIS_I32(tempus.genus, HOROLOGIUM_LUDI_FIXUM);
    CREDO_VERUM(filum_directorium_existit(sedes));
}

interior vacuum
_sectio_domus (
    CredoContextus* c)
{
    CursusLudi cursus;
     character via[CURSUS_LUDI_VIA];
     character nimia[CURSUS_LUDI_VIA + I];
     character domus[]    = "-domus";
     character sedes[]    = "build/alibi";
     character occulta[]  = "-occulta";
     character elige[]    = "-elige";
     character linea[]    = "Play";

    (vacuum)c;
    CREDO_VERUM(_legere(&cursus, NIHIL, NIHIL, NIHIL));
    si (cursus_ludi_domus(&cursus, "servata/proba", via))
    {
        CREDO_VERUM(strstr(via, "/.rhubarb/servata/proba") != NIHIL);
    }
    memset(nimia, 'a', CURSUS_LUDI_VIA);
    nimia[CURSUS_LUDI_VIA] = '\0';
    CREDO_FALSUM(cursus_ludi_domus(&cursus, nimia, via));
    CREDO_VERUM(via[ZEPHYRUM] == '\0');
    CREDO_GRADUS("probatio domum hominis non accipit, datam semper");
    CREDO_VERUM(_legere(&cursus, occulta, NIHIL, NIHIL));
    CREDO_FALSUM(cursus_ludi_domus(&cursus, "servata/proba", via));
    CREDO_VERUM(via[ZEPHYRUM] == '\0');
    CREDO_VERUM(_legere(&cursus, elige, linea, NIHIL));
    CREDO_FALSUM(cursus_ludi_domus(&cursus, "servata/proba", via));
    CREDO_VERUM(_legere(&cursus, occulta, domus, sedes));
    CREDO_VERUM(cursus_ludi_domus(&cursus, "servata/proba", via));
    CREDO_VERUM(strcmp(via, "build/alibi/servata/proba") == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "homo", _sectio_homo, NIHIL, NIHIL, NIHIL, NIHIL },
    { "horologium", _sectio_horologium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "domus", _sectio_domus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("cursus_ludi", SECTIONES);
}
