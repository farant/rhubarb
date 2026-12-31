/* probatio_lamina.c - lamina eadem pixela dat ac tabula tota */
#include "latina.h"
#include "lamina.h"
#include "fenestra.h"
#include "piscina.h"
#include "pictrix.h"
#include "proscaenium.h"
#include "delineare_mandata.h"
#include "credo.h"
#include <string.h>

#define LATITUDO    CCCXX
#define ALTITUDO    CC
#define FUNDUS      RGB(80, 120, 70)

nomen structura {
        Proscaenium  pro;
    TabulaPixelorum* tabula;
                i32* exspectata;
                i32* relecta;
} Scaena;

interior b32
_aperire (
    CredoContextus* c,
            Scaena* s,
               i32  amissio)
{
    ProscaeniumOptiones o;
   FenestraConfiguratio f;
         memoriae_index mensura = LATITUDO * ALTITUDO * magnitudo(i32);

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&f, ZEPHYRUM, magnitudo(f));
    memset(&o, ZEPHYRUM, magnitudo(o));
    f.titulus                = "probatio_lamina";
    f.latitudo               = LATITUDO;
    f.altitudo               = ALTITUDO;
    f.vexilla                = FENESTRA_RETRO | FENESTRA_OCCULTA;
    o.pictrix.mollis         = VERUM;
    o.pictrix.vigil          = VERUM;
    o.pictrix.sine_mora      = VERUM;
    o.pictrix.amissio_ficta  = amissio;
    o.pictrix.latitudo       = LATITUDO;
    o.pictrix.altitudo       = ALTITUDO;
    o.pictiones              = C;
    o.locatae                = X;
    s->tabula      = tabula_pixelorum_creare_nuda(c->piscina, LATITUDO,
        ALTITUDO);
    s->exspectata  = (i32*)piscina_allocare_ordinatum(c->piscina,
        mensura, VIII);
    s->relecta     = (i32*)piscina_allocare_ordinatum(c->piscina,
        mensura, VIII);
    si (   proscaenium_fenestram_aperire(&s->pro, c->piscina, &f)
        && proscaenium_pictricem_aperire(&s->pro, c->piscina, &o))
    {
        redde VERUM;
    }
#if defined(_WIN32) || defined(__APPLE__)
    CREDO_CULPA("pictrix hic creari debet");
#endif
    CREDO_AEQUALIS_I32(proscaenium_claudere(&s->pro), ZEPHYRUM);
    redde FALSUM;
}

/* rectangulum omnium alpharum, extra id nihil */
interior vacuum
_implere (
    TabulaPixelorum* t,
                s32  x,
                s32  y,
                i32  latitudo,
                i32  altitudo)
{
    s32 px;
    s32 py;

    tabula_pixelorum_vacare(t, ZEPHYRUM);
    per (py = ZEPHYRUM; py < (s32)t->altitudo; py++)
    {
        per (px = ZEPHYRUM; px < (s32)t->latitudo; px++)
        {
            si (   px >= x && py >= y && px < x + (s32)latitudo
                && py < y + (s32)altitudo)
            {
                t->pixela[(i32)py * t->latitudo + (i32)px] =
                    (i32)(px * 2654435 + py * 40503) * 2654435761u;
            }
        }
    }
}

interior b32
_legere (
    Scaena* s,
       i32* pixela)
{
    i32 latitudo;
    i32 altitudo;

    redde pictrix_quadrum_legere(s->pro.pictrix, pixela,
        LATITUDO * ALTITUDO, &latitudo, &altitudo)
        && latitudo == LATITUDO && altitudo == ALTITUDO;
}

interior vacuum
_sectio_pixela (
    CredoContextus* c)
{
    hic_manens constans s32 LOCI[IV][IV] = {
        { 37, 21, 150, 90 }, { -20, -9, 77, 41 },
        { 290, 180, 100, 100 }, { 0, 0, 320, 200 }
    };
    Scaena s;
    Lamina l;
       i32 k;
       i32 quadrum;

    si (!_aperire(c, &s, ZEPHYRUM))
    {
        redde;
    }
    CREDO_VERUM(lamina_initiare(&l, s.pro.pictrix));
    CREDO_FALSUM(lamina_plena(&l));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        constans s32* q = LOCI[k];

        _implere(s.tabula, q[ZEPHYRUM], q[I], (i32)q[II], (i32)q[III]);
        CREDO_VERUM(pictrix_quadrum_incipere(s.pro.pictrix, FUNDUS));
        CREDO_VERUM(pictrix_tabulam_pingere(s.pro.pictrix, s.tabula,
            VERUM));
        CREDO_VERUM(_legere(&s, s.exspectata));
        (vacuum)pictrix_praesentare(s.pro.pictrix);

        CREDO_VERUM(lamina_renovare(&l, s.tabula, q[ZEPHYRUM], q[I],
            (i32)q[II], (i32)q[III], c->piscina));
        CREDO_VERUM(lamina_plena(&l));
        /* tabula ipsa post renovare non iam legitur */
        tabula_pixelorum_vacare(s.tabula, 0xFFFFFFFFu);
        per (quadrum = ZEPHYRUM; quadrum < III; quadrum++)
        {
            CREDO_VERUM(pictrix_quadrum_incipere(s.pro.pictrix,
                FUNDUS));
            lamina_pingere(&l);
            CREDO_VERUM(_legere(&s, s.relecta));
            (vacuum)pictrix_praesentare(s.pro.pictrix);
            CREDO_VERUM(memcmp(s.relecta, s.exspectata, LATITUDO
                * ALTITUDO * magnitudo(i32)) == ZEPHYRUM);
        }
    }
    CREDO_GRADUS("extra tabulam: vacua, nihil pingitur");
    CREDO_VERUM(lamina_renovare(&l, s.tabula, LATITUDO, ZEPHYRUM, X, X,
        c->piscina));
    CREDO_FALSUM(lamina_plena(&l));
    lamina_solvere(&l);
    lamina_solvere(&l);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pro.pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(proscaenium_claudere(&s.pro), ZEPHYRUM);
}

interior vacuum
_sectio_restituta (
    CredoContextus* c)
{
    Scaena s;
    Lamina l;

    si (!_aperire(c, &s, I))
    {
        redde;
    }
    CREDO_VERUM(lamina_initiare(&l, s.pro.pictrix));
    _implere(s.tabula, XX, X, C, L);
    CREDO_VERUM(lamina_renovare(&l, s.tabula, XX, X, C, L,
        c->piscina));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pro.pictrix, FUNDUS));
    lamina_pingere(&l);
    CREDO_VERUM(_legere(&s, s.exspectata));
    CREDO_FALSUM(pictrix_praesentare(s.pro.pictrix));

    CREDO_GRADUS("machina amissa et refecta: lamina vacua, deinde"
        " eadem");
    CREDO_VERUM(proscaenium_machinam_restituere(&s.pro, "Lamina"));
    CREDO_VERUM(lamina_restituere(&l));
    CREDO_FALSUM(lamina_plena(&l));
    CREDO_VERUM(lamina_renovare(&l, s.tabula, XX, X, C, L,
        c->piscina));
    CREDO_VERUM(pictrix_quadrum_incipere(s.pro.pictrix, FUNDUS));
    lamina_pingere(&l);
    CREDO_VERUM(_legere(&s, s.relecta));
    CREDO_VERUM(memcmp(s.relecta, s.exspectata, LATITUDO * ALTITUDO
        * magnitudo(i32)) == ZEPHYRUM);
    lamina_solvere(&l);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pro.pictrix), ZEPHYRUM);
    CREDO_AEQUALIS_I32(proscaenium_claudere(&s.pro), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "restituta", _sectio_restituta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pixela", _sectio_pixela, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("lamina", SECTIONES);
}
