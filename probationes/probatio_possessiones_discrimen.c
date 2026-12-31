/* probatio_possessiones_discrimen.c - quid inter duo servata differat;
 * nullus octetus mutatus tacetur */
#include "latina.h"
#include "credo.h"
#include "possessiones.h"
#include "possessiones_discrimen.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>

/* magnae: non in acervo */
hic_manens Possessiones A;
hic_manens Possessiones B;

nomen structura {
    character clavis[LXIV];     /* ultima */
    character a[C];
    character b[C];
} Ultimum;

interior vacuum
_notare (
                vacuum* contextus,
    constans character* clavis,
    constans character* a,
    constans character* b)
{
    Ultimum* u = (Ultimum*)contextus;

    sprintf(u->clavis, "%.60s", clavis);
    sprintf(u->a, "%.90s", a);
    sprintf(u->b, "%.90s", b);
}

interior i32
_conferre (
    Ultimum* u)
{
    memset(u, ZEPHYRUM, magnitudo(*u));
    redde possessiones_discernere(&A, &B, _notare, u);
}

interior vacuum
_sectio_valores (
    CredoContextus* c)
{
    Ultimum u;

    (vacuum)c;
    possessiones_incipere(&A);
    B = A;
    CREDO_AEQUALIS_I32(_conferre(&u), ZEPHYRUM);
    CREDO_AEQUALIS_I32(possessiones_discernere(&A, &B, NIHIL, NIHIL),
        ZEPHYRUM);

    CREDO_GRADUS("numerus cum clave et valoribus ambobus");
    B.peculium.nummi = A.peculium.nummi + V;
    CREDO_AEQUALIS_I32(_conferre(&u), I);
    CREDO_LITERAE_AEQUALES(u.clavis, "peculium.nummi");
    CREDO_LITERAE_AEQUALES(u.a, "0");
    CREDO_LITERAE_AEQUALES(u.b, "5");

    CREDO_GRADUS("numerus negativus");
    B                  = A;
    B.locus_insulae.x  = -CC;
    CREDO_AEQUALIS_I32(_conferre(&u), I);
    CREDO_LITERAE_AEQUALES(u.clavis, "locus_insulae.x");
    CREDO_LITERAE_AEQUALES(u.b, "-200");

    CREDO_GRADUS("persona et titulus");
    B = A;
    possessiones_nominare(&B, "lepus", "Anna");
    CREDO_AEQUALIS_I32(_conferre(&u), II);
    CREDO_LITERAE_AEQUALES(u.b, "Anna");

    CREDO_GRADUS("charta: quadrata mutata numerantur");
    B                         = A;
    B.charta_insulae.bini[X]  = 0x05;
    CREDO_AEQUALIS_I32(_conferre(&u), I);
    CREDO_LITERAE_AEQUALES(u.clavis, "charta_insulae.quadrata.mutata");
    CREDO_LITERAE_AEQUALES(u.b, "2");

    CREDO_GRADUS("verba");
    B = A;
    strcpy(B.eruditio.linguae[ZEPHYRUM].verba, "glans");
    CREDO_AEQUALIS_I32(_conferre(&u), I);
    CREDO_LITERAE_AEQUALES(u.clavis, "eruditio.0.verba");
}

/* octetus quisque structurae mutatus clamat */
interior vacuum
_sectio_octeti (
    CredoContextus* c)
{
    character* octeti = (character*)&B;
          i32  taciti = ZEPHYRUM;
          i32  k;

    (vacuum)c;
    possessiones_incipere(&A);
    B = A;
    per (k = ZEPHYRUM; k < (i32)magnitudo(B); k += XIII)
    {
        character prior = octeti[k];

        octeti[k]  = (character)(prior ^ I);
        taciti    += possessiones_discernere(&A, &B, NIHIL, NIHIL)
            == ZEPHYRUM;
        octeti[k]  = prior;
    }
    /* gradus XIII campum quattuor octetorum transilire potest: artes
     * dense */
    per (k = (i32)offsetof(Possessiones, artes);
        k < (i32)(offsetof(Possessiones, artes) + magnitudo(B.artes));
        k += IV)
    {
        character prior = octeti[k];

        octeti[k]  = (character)(prior ^ I);
        taciti    += possessiones_discernere(&A, &B, NIHIL, NIHIL)
            == ZEPHYRUM;
        octeti[k]  = prior;
    }
    CREDO_AEQUALIS_I32(taciti, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "valores", _sectio_valores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "octeti", _sectio_octeti, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("possessiones_discrimen", SECTIONES);
}
