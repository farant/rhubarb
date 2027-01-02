/* probatio_sonus_plagula.c - plagula soni WAV aut QOA
 * (include/sonus_plagula.h): QOA vincit, quaeque sola sufficit, forma ex
 * octetis iudicatur */
#include "latina.h"
#include "piscina.h"
#include "chorda_aedificator.h"
#include "credo.h"
#include "filum.h"
#include "sonus_plagula.h"
#include "sonus_qoa.h"
#include "sonus_wav.h"
#include <stdio.h>
#include <string.h>

#define FREQUENTIA 8000
#define QUADRA     20000   /* 2.5 s */

interior f32*
_clivum_facere (
    CredoContextus* c,
               i32  canales)
{
    f32* x = (f32*)piscina_allocare(c->piscina,
        (memoriae_index)(QUADRA * canales) * magnitudo(f32));
    i32 k;

    per (k = ZEPHYRUM; k < QUADRA * canales; k++)
    {
        x[k] = (f32)(k % CC) / 400.0f;
    }
    redde x;
}

interior vacuum
_sectio_invenire (
    CredoContextus* c)
{
      BibliothecaRerum  b;
    constans character* area  = credo_area(c);
                   f32* x     = _clivum_facere(c, I);
             character  via[DXII];
             character  plagula[DXII];

    CREDO_VERUM (!sonus_plagulam_in_directorio_invenire(area, "tonus",
        via, (i32)magnitudo(via)));
    CREDO_VERUM (strstr(via, "/tonus.wav") != NIHIL);

    sprintf(plagula, "%s/tonus.wav", area);
    CREDO_VERUM (sonus_wav_scribere(plagula, x, QUADRA, I, FREQUENTIA,
        c->piscina));
    CREDO_VERUM (sonus_plagulam_in_directorio_invenire(area, "tonus",
        via, (i32)magnitudo(via)));
    CREDO_VERUM (strcmp(via, plagula) == ZEPHYRUM);

    CREDO_GRADUS ("per bibliothecam sine radice: directorium vetus");
    (vacuum)bibliotheca_rerum_aperire(&b, NIHIL, NIHIL,
        "directorium/quod/non/est");
    CREDO_VERUM (sonus_plagulam_invenire(&b, "tonus", area, via,
        (i32)magnitudo(via)));
    CREDO_VERUM (strcmp(via, plagula) == ZEPHYRUM);
    CREDO_VERUM (!sonus_plagulam_invenire(&b, "tonus", NIHIL, via,
        (i32)magnitudo(via)));
    CREDO_VERUM (!sonus_plagulam_invenire(NIHIL, "tonus", area, via,
        (i32)magnitudo(via)));

    CREDO_GRADUS ("QOA iuxta posita vincit");
    sprintf(plagula, "%s/tonus.qoa", area);
    CREDO_VERUM (sonus_qoa_scribere(plagula, x, QUADRA, I, FREQUENTIA,
        c->piscina));
    CREDO_VERUM (sonus_plagulam_in_directorio_invenire(area, "tonus",
        via, (i32)magnitudo(via)));
    CREDO_VERUM (strcmp(via, plagula) == ZEPHYRUM);

    CREDO_GRADUS ("via angusta");
    CREDO_VERUM (!sonus_plagulam_in_directorio_invenire(area, "tonus",
        via, VI));
}

interior vacuum
_sectio_legere (
    CredoContextus* c)
{
    ChordaAedificator* causa = chorda_aedificator_creare(c->piscina, C);
    constans character* area = credo_area(c);
                  f32* x = _clivum_facere(c, III);
            character  wav[DXII];
            character  qoa[DXII];
             SonusWav  a;
             SonusWav  q;
                  i32  k;
                  b32  prope = VERUM;

    sprintf(wav, "%s/a.wav", area);
    sprintf(qoa, "%s/b.wav", area); /* titulus mendax; octeti valent */
    CREDO_VERUM (sonus_wav_scribere(wav, x, QUADRA, II, FREQUENTIA,
        c->piscina));
    CREDO_VERUM (sonus_qoa_scribere(qoa, x, QUADRA, II, FREQUENTIA,
        c->piscina));
    CREDO_VERUM (sonus_plagulam_legere(wav, I, c->piscina, &a, NIHIL));
    CREDO_VERUM (sonus_plagulam_legere(qoa, I, c->piscina, &q, NIHIL));
    CREDO_VERUM (a.quadra == FREQUENTIA && q.quadra == FREQUENTIA);
    CREDO_VERUM (a.canales == II && q.canales == II
        && a.frequentia == FREQUENTIA && q.frequentia == FREQUENTIA);
    per (k = ZEPHYRUM; k < FREQUENTIA * II; k++)
    {
        f32 d = a.exempla[k] - q.exempla[k];

        prope = prope && d < 0.15f && d > -0.15f;
    }
    CREDO_VERUM (prope);

    CREDO_GRADUS ("0 = tota; plus quam adest = tota");
    CREDO_VERUM (sonus_plagulam_legere(qoa, ZEPHYRUM, c->piscina, &q,
        NIHIL));
    CREDO_AEQUALIS_I32 (q.quadra, QUADRA);
    CREDO_VERUM (sonus_plagulam_legere(qoa, XLV, c->piscina, &q,
        NIHIL));
    CREDO_AEQUALIS_I32 (q.quadra, QUADRA);
    CREDO_VERUM (sonus_plagulam_legere(wav, ZEPHYRUM, c->piscina, &a,
        NIHIL));
    CREDO_AEQUALIS_I32 (a.quadra, QUADRA);

    CREDO_GRADUS ("recusatio: absens, aliena, canales III");
    a.quadra = DCCLXXVII;
    sprintf(wav, "%s/abest.wav", area);
    CREDO_VERUM (!sonus_plagulam_legere(wav, ZEPHYRUM, c->piscina, &a,
        causa));
    sprintf(wav, "%s/aliena.qoa", area);
    CREDO_VERUM (filum_scribere(wav, chorda_ex_literis(
        "hoc non est sonus", c->piscina)));
    CREDO_VERUM (!sonus_plagulam_legere(wav, ZEPHYRUM, c->piscina, &a,
        causa));
    CREDO_VERUM (sonus_qoa_scribere(wav, x, QUADRA, III, FREQUENTIA,
        c->piscina));
    CREDO_VERUM (!sonus_plagulam_legere(wav, ZEPHYRUM, c->piscina, &a,
        causa));
    CREDO_AEQUALIS_I32 (a.quadra, DCCLXXVII);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "invenire", _sectio_invenire, NIHIL, NIHIL, NIHIL, NIHIL },
    { "legere", _sectio_legere, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sonus_plagula", SECTIONES);
}
