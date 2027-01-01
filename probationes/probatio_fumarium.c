/* probatio_fumarium.c - fumus e fumariis: vis, distantia, terminus
 * copiae, ventus, finis */

#include "latina.h"
#include "credo.h"
#include "fumarium.h"
#include <string.h>

#define FONTES_MULTI  C

interior vacuum
_currere (
    Fumarium* f,
         f32  x,
         f32  ventus,
         i32  secundae)
{
    i32 k;

    per (k = ZEPHYRUM; k < secundae * LXII; k++)
    {
        (vacuum)fumarium_curare(f, x, 0.0f, ventus, XVI);
    }
}

/* nebulae vivae post viginti secundas fontis unius */
interior i32
_vivae (
    CredoContextus* c,
               f32  vis,
               f32  x)
{
        Fumarium f;
    FumariumFons q;

    q.x    = 0.0f;
    q.y    = 10.0f;
    q.z    = 0.0f;
    q.vis  = vis;
    CREDO_NECESSE (fumarium_initiare(&f, c->piscina));
    fumarium_fontes_ponere(&f, &q, I);
    _currere(&f, x, 0.1f, XX);
    redde particulae_numerus(f.particulae);
}

interior vacuum
_sectio_vis (
    CredoContextus* c)
{
    Fumarium f;
         i32 plena;

    CREDO_GRADUS ("structura vacua valet");
    memset(&f, ZEPHYRUM, magnitudo(f));
    CREDO_FALSUM (fumarium_curare(&f, 0.0f, 0.0f, 0.1f, XVI));
    CREDO_AEQUALIS_I32 (fumarium_vapores(&f, NIHIL, X), ZEPHYRUM);

    CREDO_GRADUS ("copia vim ignis et distantiam sequitur");
    plena = _vivae(c, 1.0f, 0.0f);
    CREDO_VERUM (plena > XXV && plena < L);
    CREDO_VERUM (_vivae(c, 0.4f, 0.0f) < plena * II / III);
    CREDO_AEQUALIS_I32 (_vivae(c, 0.0f, 0.0f), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_vivae(c, 1.0f, FUMARIUM_PROCUL + 1.0f),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32 (_vivae(c, 1.0f, 0.0f), plena);
}

interior vacuum
_sectio_cursus (
    CredoContextus* c)
{
        Fumarium  f;
    FumariumFons  q[FONTES_MULTI];
     StatuaVapor* v         = (StatuaVapor*)piscina_allocare(c->piscina,
         (memoriae_index)FUMARIUM_MAXIMA * magnitudo(StatuaVapor));
             f32 medium_x  = 0.0f;
             f32 summum    = 0.0f;
             i32 n;
             i32 k;
             s32 mali      = ZEPHYRUM;

    per (k = ZEPHYRUM; k < FONTES_MULTI; k++)
    {
        q[k].x    = 0.0f;
        q[k].y    = 10.0f;
        q[k].z    = 0.0f;
        q[k].vis  = 1.0f;
    }
    CREDO_NECESSE (fumarium_initiare(&f, c->piscina));

    CREDO_GRADUS ("fumus surgit et cum vento it");
    fumarium_fontes_ponere(&f, q, I);
    _currere(&f, 0.0f, 0.2f, XX);
    n = fumarium_vapores(&f, v, FUMARIUM_MAXIMA);
    CREDO_VERUM (n > ZEPHYRUM);
    per (k = ZEPHYRUM; k < n; k++)
    {
        medium_x  += v[k].x / (f32)n;
        summum    = v[k].y > summum ? v[k].y : summum;
        mali += v[k].y < 9.0f || v[k].candor < 0.0f
            || v[k].candor > 0.5f
            || !(v[k].radius > 0.0f);
    }
    CREDO_AEQUALIS_S32 (mali, ZEPHYRUM);
    CREDO_VERUM (medium_x > 1.0f);
    CREDO_VERUM (summum > 14.0f);
    CREDO_AEQUALIS_I32 (fumarium_vapores(&f, v, III), III);

    CREDO_GRADUS ("igne exstincto fumus vivus vitam suam finit");
    q[ZEPHYRUM].vis = 0.0f;
    CREDO_VERUM (fumarium_curare(&f, 0.0f, 0.0f, 0.2f, XVI));
    _currere(&f, 0.0f, 0.2f, XII);
    CREDO_AEQUALIS_I32 (particulae_numerus(f.particulae), ZEPHYRUM);

    CREDO_GRADUS ("multi copiam pari parte dividunt, nihil omittitur");
    q[ZEPHYRUM].vis = 1.0f;
    fumarium_fontes_ponere(&f, q, FONTES_MULTI);
    _currere(&f, 0.0f, 0.2f, XX);
    CREDO_VERUM (particulae_numerus(f.particulae)
        > FUMARIUM_MAXIMA * III
        / IV);
    CREDO_AEQUALIS_I32 (particulae_omissae(f.particulae), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (f.ardentes, FONTES_MULTI);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vis", _sectio_vis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cursus", _sectio_cursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fumarium", SECTIONES);
}
