/* probatio_mores_ludi.c - mores hominis: lineae, mutatio, memoria */
#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "mores_ludi.h"
#include "piscina.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define PRIMUM  C

nomen structura {
    f32 oculus;
    b32 umbra;
} Mei;

hic_manens constans ConstitutioMos MEI[] = {
    { "ludus.oculus", CONSTITUTIO_FRACTUS, offsetof(Mei, oculus), "0.5",
      "2", "0.25", "Camera speed" },
    { "ludus.umbra", CONSTITUTIO_VERITAS, offsetof(Mei, umbra), NIHIL,
      NIHIL, NIHIL, "Shadows" }
};

interior constans character*
_via (
    CredoContextus* c)
{
    character via[DXII];

    sprintf(via, "%.300s/mores/tiro.volumen", credo_area(c));
    redde chorda_ut_cstr(chorda_ex_literis(via, c->piscina),
        c->piscina);
}

interior b32
_aperire (
    constans character* via,
             MoresLudi* m,
                   Mei* mei,
               Piscina* piscina)
{
    mei->oculus  = 1.0f;
    mei->umbra   = VERUM;
    redde mores_ludi_aperire(m, via, MEI, II, mei, piscina);
}

interior b32
_mutare (
    MoresLudi* m,
          i32  linea,
          s32  directio)
{
    IndexEventus e;

    e.iussum    = PRIMUM + linea;
    e.directio  = directio;
    redde mores_ludi_mutare(m, e, PRIMUM, 1000);
}

interior vacuum
_sectio_lineae (
    CredoContextus* c)
{
    MoresLudi m;
    IndexLudi p;
          Mei mei;

    CREDO_VERUM(_aperire(NIHIL, &m, &mei, c->piscina));
    index_ludi_incipere(&p, "Settings", ZEPHYRUM);
    mores_ludi_lineas_addere(&m, &p, PRIMUM);
    CREDO_AEQUALIS_I32(p.numerus, V);
    CREDO_VERUM(strcmp(p.lineae[ZEPHYRUM].textus, "Sound")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(p.lineae[ZEPHYRUM].valor, "8") == ZEPHYRUM);
    CREDO_VERUM(strcmp(p.lineae[II].valor, "off") == ZEPHYRUM);
    CREDO_VERUM(strcmp(p.lineae[III].textus, "Camera speed")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(p.lineae[III].valor, "1.00") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(p.lineae[IV].iussum, PRIMUM + IV);
    CREDO_GRADUS("sine via nihil meminit");
    CREDO_NIHIL(m.acta);
    CREDO_VERUM(_mutare(&m, ZEPHYRUM, -1));
    CREDO_AEQUALIS_I32(m.communes.sonus, VII);
    mores_ludi_claudere(&m);
}

interior vacuum
_sectio_memoria (
    CredoContextus* c)
{
    constans character* via = _via(c);
             MoresLudi  m;
                   Mei  mei;
          IndexEventus  e;
                   i32  k;

    CREDO_VERUM(_aperire(via, &m, &mei, c->piscina));
    CREDO_NON_NIHIL(m.acta);
    CREDO_VERUM(_mutare(&m, III, 1));
    CREDO_VERUM(_mutare(&m, IV, -1));
    CREDO_VERUM(mei.oculus == 1.25f);
    CREDO_FALSUM(mei.umbra);
    CREDO_GRADUS("in fine sistit");
    CREDO_VERUM(_mutare(&m, ZEPHYRUM, 1));
    CREDO_VERUM(_mutare(&m, ZEPHYRUM, 1));
    CREDO_FALSUM(_mutare(&m, ZEPHYRUM, 1));
    CREDO_AEQUALIS_I32(m.communes.sonus, X);
    CREDO_GRADUS("iussa aliena nihil mutant");
    e.iussum    = PRIMUM - I;
    e.directio  = 1;
    CREDO_FALSUM(mores_ludi_mutare(&m, e, PRIMUM, 1000));
    e.iussum = PRIMUM + V;
    CREDO_FALSUM(mores_ludi_mutare(&m, e, PRIMUM, 1000));
    mores_ludi_claudere(&m);

    per (k = ZEPHYRUM; k < II; k++)
    {
        CREDO_GRADUS("cursus proximus meminit");
        CREDO_VERUM(_aperire(via, &m, &mei, c->piscina));
        CREDO_VERUM(mei.oculus == 1.25f);
        CREDO_FALSUM(mei.umbra);
        CREDO_AEQUALIS_I32(m.communes.sonus, X);
        CREDO_AEQUALIS_I32(m.communes.musica, V);
        mores_ludi_claudere(&m);
    }
}

interior vacuum
_sectio_fracta (
    CredoContextus* c)
{
    constans character* via = _via(c);
             MoresLudi  m;
                   Mei  mei;
             character  sedes[DXII];

    sprintf(sedes, "%.300s/mores", credo_area(c));
    (vacuum)filum_directorium_creare(sedes);
    CREDO_VERUM(filum_scribere_literis(via, "non volumen"));
    CREDO_GRADUS("plagula laesa ludum non sistit, nec mutatur");
    CREDO_VERUM(_aperire(via, &m, &mei, c->piscina));
    CREDO_NIHIL(m.acta);
    CREDO_VERUM(m.causa.textus[ZEPHYRUM] != '\0');
    CREDO_AEQUALIS_I32(m.communes.sonus, VIII);
    CREDO_VERUM(_mutare(&m, ZEPHYRUM, 1));
    mores_ludi_claudere(&m);
    CREDO_VERUM(chorda_aequalis_literis(filum_legere_totum(via,
        c->piscina), "non volumen"));
    CREDO_GRADUS("lucrum");
    CREDO_VERUM(mores_ludi_lucrum(ZEPHYRUM) == 0.0f);
    CREDO_VERUM(mores_ludi_lucrum(X) == 1.0f);
    CREDO_VERUM(mores_ludi_lucrum(XX) == 1.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lineae", _sectio_lineae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "memoria", _sectio_memoria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fracta", _sectio_fracta, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mores_ludi", SECTIONES);
}
