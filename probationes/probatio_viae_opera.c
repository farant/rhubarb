/* probatio_viae_opera.c - pontes, vada, miliaria: struuntur, idem
 * iterum reddunt, prava recusantur */

#include "latina.h"
#include "credo.h"
#include "viae_opera.h"
#include <math.h>
#include <string.h>

interior TerrenumViaeTransitus
_transitus (
    i32 genus,
    i32 via_genus,
    f32 longitudo,
    f32 profundum)
{
    TerrenumViaeTransitus t;

    memset(&t, ZEPHYRUM, magnitudo(t));
    t.x0         = 100.0f;
    t.z0         = 50.0f;
    t.y0         = 20.0f;
    t.x1         = 100.0f + longitudo * 0.6f;
    t.z1         = 50.0f + longitudo * 0.8f;
    t.y1         = 21.0f;
    t.aqua       = 20.0f - profundum;
    t.imum       = 19.2f - profundum;
    t.madida     = longitudo * 0.8f;
    t.dimidium   = 2.1f;
    t.genus      = genus;
    t.via_genus  = via_genus;
    redde t;
}

interior vacuum
_sectio_pontes (
    CredoContextus* c)
{
    hic_manens constans f32 CASUS[V][II] = {
        { 10.0f, 1.2f }, { 25.0f, 1.2f }, { 34.0f, 2.0f },
        { 24.0f, 40.0f }, { 4.0f, 1.2f }
    };
    s32 k;
    i32 g;

    per (k = ZEPHYRUM; k < V; k++)
    {
        per (g = (i32)ORBIS_VIA_CALLIS; g <= (i32)ORBIS_VIA_STRATA; g++)
        {
            TerrenumViaeTransitus t = _transitus(
                (i32)ORBIS_TRANSITUS_PONS, g, CASUS[k][ZEPHYRUM],
                CASUS[k][I]);
                         ViaeOpus a;
                         ViaeOpus b;

            CREDO_NECESSE(viae_pontem_struere(c->piscina, &t, NIHIL,
                &a));
            CREDO_NECESSE(viae_pontem_struere(c->piscina, &t, NIHIL,
                &b));
            CREDO_NON_NIHIL(a.pictura.statua);
            CREDO_NON_NIHIL(a.gressus);
            CREDO_VERUM(fabs((f64)viae_pontis_dorsum(&t, 0.0f))
                < 0.001);
            CREDO_VERUM(fabs((f64)(viae_pontis_dorsum(&t, 1.0f)
                - 1.0f)) < 0.001);
            CREDO_VERUM(viae_pontis_dorsum(&t, 0.5f) > 0.5f);
        }
    }
}

interior vacuum
_sectio_vada (
    CredoContextus* c)
{
    TerrenumViaeTransitus t = _transitus((i32)ORBIS_TRANSITUS_VADUM,
        (i32)ORBIS_VIA_COMMUNIS, 12.0f, 0.4f);
                 ViaeOpus o;

    CREDO_VERUM(viae_vadum_struere(c->piscina, &t, NIHIL, VII, &o));
    CREDO_NON_NIHIL(o.gressus);
    CREDO_GRADUS("vadum pons non est, nec contra");
    CREDO_FALSUM(viae_pontem_struere(c->piscina, &t, NIHIL, &o));
    t.genus = (i32)ORBIS_TRANSITUS_PONS;
    CREDO_FALSUM(viae_vadum_struere(c->piscina, &t, NIHIL, VII, &o));
}

interior vacuum
_sectio_miliaria (
    CredoContextus* c)
{
    ViaeOpus o;
         s32 k;

    per (k = I; k <= VIAE_MILIARIUM_MAXIMUM; k += VII)
    {
        CREDO_VERUM(viae_miliarium_struere(c->piscina, k, NIHIL, &o));
    }
    CREDO_FALSUM(viae_miliarium_struere(c->piscina, ZEPHYRUM, NIHIL,
        &o));
    CREDO_FALSUM(viae_miliarium_struere(c->piscina,
        VIAE_MILIARIUM_MAXIMUM + I, NIHIL, &o));
    CREDO_FALSUM(viae_miliarium_struere(NIHIL, I, NIHIL, &o));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "pontes", _sectio_pontes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vada", _sectio_vada, NIHIL, NIHIL, NIHIL, NIHIL },
    { "miliaria", _sectio_miliaria, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("viae_opera", SECTIONES);
}
