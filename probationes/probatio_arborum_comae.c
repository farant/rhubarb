/* probatio_arborum_comae.c - forma comae ex statua, et quid tangatur
 *
 * Arbor ficta: truncus tenuis ab 0 ad 4, supra eum conus a radio 3 ad
 * cacumen in 12; ramus unus longe exstat.
 */
#include "latina.h"
#include "arborum_comae.h"
#include "credo.h"
#include "mundus_locus_fictus.h"
#include "statua.h"
#include "stereometria.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define ORDINES    XL
#define ANGULI     XII
#define VERTICES   (ORDINES * ANGULI + III)

interior f32
_conus (
    f32 y)
{
    redde y < 4.0f ? 0.2f : 3.0f * (12.0f - y) / 8.0f;
}

interior Statua*
_arbor (
    CredoContextus* c)
{
        Statua* s = (Statua*)loci_ficti_memoria(c, magnitudo(Statua));
           i32  k;
           i32  j;

    (vacuum)loci_ficti_locus;
    (vacuum)loci_ficti_quadratum;
    (vacuum)loci_ficti_statua;
    s->nodi        = (StatuaNodus*)loci_ficti_memoria(c,
        magnitudo(StatuaNodus));
    s->nodorum     = I;
    s->retia       = (StatuaRete*)loci_ficti_memoria(c,
        magnitudo(StatuaRete));
    s->retium      = I;
    s->partes      = (StatuaPars*)loci_ficti_memoria(c,
        magnitudo(StatuaPars));
    s->partium     = I;
    s->positiones  = (f32*)loci_ficti_memoria(c, VERTICES * III
        * magnitudo(f32));
    s->normales    = (f32*)loci_ficti_memoria(c, VERTICES * III
        * magnitudo(f32));
    s->coordinatae = (f32*)loci_ficti_memoria(c, VERTICES * II
        * magnitudo(f32));
    s->indices     = (i32*)loci_ficti_memoria(c, VERTICES
        * magnitudo(i32));
    s->verticum                  = VERTICES;
    s->indicum                   = VERTICES;
    s->retia[ZEPHYRUM].partium   = I;
    s->partes[ZEPHYRUM].indicum  = VERTICES;
    s->partes[ZEPHYRUM].materia  = -I;
    s->nodi[ZEPHYRUM].parens     = -I;
    s->nodi[ZEPHYRUM].rotatio    = stereometria_quaternio_identitas();
    s->nodi[ZEPHYRUM].scala = stereometria_vector(1.0f, 1.0f,
        1.0f);
    per (k = ZEPHYRUM; k < VERTICES; k++)
    {
        s->indices[k] = k;
    }
    per (k = ZEPHYRUM; k < ORDINES; k++)
    {
        f32 y = 12.0f * ((f32)k + 0.5f) / (f32)ORDINES;

        per (j = ZEPHYRUM; j < ANGULI; j++)
        {
            f32* p = &s->positiones[(k * ANGULI + j) * III];
            f64  r = (f64)j * 6.283185 / (f64)ANGULI;

            p[ZEPHYRUM]  = _conus(y) * (f32)sin(r);
            p[I]         = y;
            p[II]        = _conus(y) * (f32)cos(r);
        }
    }
    /* ramus exstans */
    per (k = ORDINES * ANGULI; k < VERTICES; k++)
    {
        s->positiones[k * III]      = 6.0f;
        s->positiones[k * III + I]  = 7.0f;
    }
    CREDO_VERUM(statua_finire(s, c->piscina));
    redde s;
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
                Statua* s = _arbor(c);
    StereometriaMatrix  m = stereometria_identitas();
      ArborumComaForma  f;

    CREDO_VERUM(arborum_comam_metiri(s, &m, &f));
    CREDO_GRADUS("truncus coma non est; ramus unus non numeratur");
    CREDO_VERUM(f.radii[ZEPHYRUM] == 0.0f);
    CREDO_VERUM(f.radii[III] == 0.0f);
    CREDO_VERUM(f.latissima > 2.5f && f.latissima < 3.6f);
    CREDO_VERUM(f.radii[VI] > f.radii[XII]);
    CREDO_GRADUS("sine statua nihil");
    CREDO_VERUM(!arborum_comam_metiri(NIHIL, &m, &f));
}

interior vacuum
_sectio_tactus (
    CredoContextus* c)
{
    ArborumComae* comae = (ArborumComae*)loci_ficti_memoria(c,
        magnitudo(ArborumComae));
    StereometriaMatrix m = stereometria_identitas();
    StereometriaVector n;
          StatuaLocata l[II];
                   f32 altum;

    arborum_comae_initiare(comae);
    memset(l, ZEPHYRUM, magnitudo(l));
    l[ZEPHYRUM].statua    = _arbor(c);
    l[ZEPHYRUM].matrices  = &m;
    l[ZEPHYRUM].locatio   = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(100.0f, 50.0f,
            200.0f)), stereometria_ex_trs(stereometria_vector(0.0f,
            0.0f, 0.0f), stereometria_quaternio_identitas(),
            stereometria_vector(2.0f, 2.0f, 2.0f)));
    l[I]           = l[ZEPHYRUM];
    l[I].locatio   = stereometria_translatio(stereometria_vector(400.0f,
        50.0f, 200.0f));
    arborum_comae_colligere(comae, l, II, 100.0f, 195.0f);
    CREDO_VERUM(comae->locatarum == I);
    CREDO_VERUM(comae->formarum == I);

    CREDO_GRADUS("intra comam (magnitudo dupla): foras et sursum");
    CREDO_VERUM(arborum_comae_tangere(comae, 103.0f, 60.0f, 200.0f,
        0.5f, &n, &altum));
    CREDO_VERUM(altum > 0.5f);
    CREDO_VERUM(n.x > 0.7f && n.y > 0.1f);
    CREDO_F32_PROXIMUS(n.z, 0.0f, 0.001f);
    CREDO_F32_PROXIMUS(stereometria_longitudo(n), 1.0f, 0.001f);

    CREDO_GRADUS("iuxta, supra, sub coma iuxta truncum: nihil");
    CREDO_VERUM(!arborum_comae_tangere(comae, 109.0f, 60.0f, 200.0f,
        0.5f, &n, &altum));
    CREDO_VERUM(!arborum_comae_tangere(comae, 100.0f, 77.0f, 200.0f,
        0.5f, &n, &altum));
    CREDO_VERUM(!arborum_comae_tangere(comae, 101.0f, 52.0f, 200.0f,
        0.5f, &n, &altum));

    CREDO_GRADUS("numerus nullus: obliviscitur");
    arborum_comae_colligere(comae, l, ZEPHYRUM, 100.0f, 195.0f);
    CREDO_VERUM(!arborum_comae_tangere(comae, 103.0f, 60.0f, 200.0f,
        0.5f, &n, &altum));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tactus", _sectio_tactus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arborum_comae", SECTIONES);
}
