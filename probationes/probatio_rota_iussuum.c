/* probatio_rota_iussuum.c - rota: sectiones, tactus, recusatio */
#include "latina.h"
#include "credo.h"
#include "rota_iussuum.h"
#include <string.h>

#define NEGATIO "Not while swimming"

hic_manens RotaIussuum R;

interior vacuum
_parare (
    i32 numerus)
{
    i32 k;

    rota_vacare(&R);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)rota_addere(&R, "Iussum", NIHIL,
            k == I ? NEGATIO : NIHIL, (s32)(k + X));
    }
    (vacuum)rota_aperire(&R);
}

interior vacuum
_sectio_iussa (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    CREDO_GRADUS("sine iussis non patet; undecimum recusatur");
    rota_vacare(&R);
    CREDO_FALSUM(rota_aperire(&R));
    CREDO_FALSUM(rota_patet(&R));
    CREDO_FALSUM(rota_addere(&R, NIHIL, NIHIL, NIHIL, I));
    CREDO_FALSUM(rota_addere(&R, "Iussum", NIHIL, NIHIL, -1));
    per (k = ZEPHYRUM; k < ROTAE_IUSSA_MAXIMA; k++)
    {
        CREDO_VERUM(rota_addere(&R, "Iussum", NIHIL, NIHIL, (s32)k));
    }
    CREDO_FALSUM(rota_addere(&R, "Iussum", NIHIL, NIHIL, 9));
    CREDO_AEQUALIS_I32(R.numerus, ROTAE_IUSSA_MAXIMA);
}

interior vacuum
_sectio_directio (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("quattuor: sursum, dextra, deorsum, sinistra");
    _parare(IV);
    rota_dirigere(&R, 0.0f, 1.0f);
    CREDO_AEQUALIS_S32(R.electum, 0);
    rota_dirigere(&R, 1.0f, 0.0f);
    CREDO_AEQUALIS_S32(R.electum, 1);
    rota_dirigere(&R, 0.0f, -1.0f);
    CREDO_AEQUALIS_S32(R.electum, 2);
    rota_dirigere(&R, -1.0f, 0.0f);
    CREDO_AEQUALIS_S32(R.electum, 3);
    /* paulum a sinistra sursum: adhuc prima */
    rota_dirigere(&R, -0.3f, 0.9f);
    CREDO_AEQUALIS_S32(R.electum, 0);

    CREDO_GRADUS("inclinatio parva nihil eligit");
    _parare(IV);
    rota_dirigere(&R, 0.3f, 0.0f);
    CREDO_AEQUALIS_S32(R.electum, ROTA_NULLA);

    CREDO_GRADUS("unum iussum: quaevis directio");
    _parare(I);
    rota_dirigere(&R, -0.2f, -1.0f);
    CREDO_AEQUALIS_S32(R.electum, 0);

    CREDO_GRADUS("mus colligitur nec ultra orbem exit");
    _parare(IV);
    rota_murem_movere(&R, 0.3f, 0.0f);
    CREDO_AEQUALIS_S32(R.electum, ROTA_NULLA);
    rota_murem_movere(&R, 5.0f, 0.0f);
    CREDO_AEQUALIS_S32(R.electum, 1);
    rota_murem_movere(&R, -1.0f, 0.0f);
    CREDO_AEQUALIS_S32(R.electum, ROTA_NULLA);
    rota_murem_movere(&R, -1.0f, 0.0f);
    CREDO_AEQUALIS_S32(R.electum, 3);
    /* mus quiescens electionem tenet */
    rota_promovere(&R, 2000);
    CREDO_AEQUALIS_S32(rota_solvere(&R), 13);
}

interior vacuum
_sectio_solutio (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("tenta, inclinata, soluta: actio");
    _parare(IV);
    rota_promovere(&R, 400);
    rota_dirigere(&R, 0.0f, -1.0f);
    CREDO_AEQUALIS_S32(rota_solvere(&R), 12);
    CREDO_FALSUM(rota_patet(&R));
    CREDO_AEQUALIS_S32(rota_solvere(&R), ROTA_NULLA);

    CREDO_GRADUS("pollex paulo ante bullam solutus non nocet");
    _parare(IV);
    rota_promovere(&R, 400);
    rota_dirigere(&R, 0.0f, -1.0f);
    rota_dirigere(&R, 0.0f, 0.0f);
    rota_promovere(&R, 100);
    CREDO_AEQUALIS_S32(rota_solvere(&R), 12);

    CREDO_GRADUS("in medio diu: nihil, et clauditur");
    _parare(IV);
    rota_dirigere(&R, 0.0f, -1.0f);
    rota_dirigere(&R, 0.0f, 0.0f);
    rota_promovere(&R, 400);
    CREDO_AEQUALIS_S32(rota_solvere(&R), ROTA_NULLA);
    CREDO_FALSUM(rota_patet(&R));

    CREDO_GRADUS("tactus brevis: fixa, electio manet, confirmatur");
    _parare(IV);
    rota_promovere(&R, 80);
    CREDO_AEQUALIS_S32(rota_solvere(&R), ROTA_NULLA);
    CREDO_VERUM(R.status == ROTA_FIXA);
    CREDO_AEQUALIS_S32(rota_confirmare(&R), ROTA_NULLA);
    CREDO_VERUM(rota_patet(&R));
    rota_dirigere(&R, 1.0f, 0.0f);
    rota_dirigere(&R, 0.0f, 0.0f);
    rota_promovere(&R, 5000);
    CREDO_AEQUALIS_S32(R.electum, 1);
    rota_eligere(&R, 3);
    CREDO_AEQUALIS_S32(rota_confirmare(&R), 13);
    CREDO_FALSUM(rota_patet(&R));
}

interior vacuum
_sectio_recusatio (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("recusatum causam dicit, deinde tacet");
    _parare(IV);
    rota_eligere(&R, 1);
    CREDO_AEQUALIS_S32(rota_solvere(&R), ROTA_NULLA);
    CREDO_FALSUM(rota_patet(&R));
    CREDO_NON_NIHIL(R.monitum);
    CREDO_VERUM(strcmp(R.monitum, NEGATIO) == ZEPHYRUM);
    rota_promovere(&R, 2000);
    CREDO_NON_NIHIL(R.monitum);
    rota_promovere(&R, 1000);
    CREDO_NIHIL(R.monitum);

    CREDO_GRADUS("index extra fines nihil eligit; clausa surda est");
    _parare(II);
    rota_eligere(&R, 7);
    CREDO_AEQUALIS_S32(R.electum, ROTA_NULLA);
    rota_claudere(&R);
    rota_dirigere(&R, 1.0f, 0.0f);
    rota_eligere(&R, 0);
    CREDO_AEQUALIS_S32(R.electum, ROTA_NULLA);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "iussa", _sectio_iussa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "directio", _sectio_directio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solutio", _sectio_solutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusatio", _sectio_recusatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("rota_iussuum", SECTIONES);
}
