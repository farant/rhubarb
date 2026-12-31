/* motus_tabula.c - vide motus_tabula.h */

#include "motus_tabula.h"
#include "statua_pictura.h"
#include <string.h>

#define SOLUM_ALTITUDO   XX      /* pixela infra solum */
#define CORPUS_PARS      0.72f   /* figura stans in cella */

nomen structura {
      i8* pixela;
     i32  latitudo;
     i32  altitudo;
     s32  x;           /* angulus cellae */
     s32  y;
} Cella;

hic_manens constans i8 COLORES[III][III] = {
    { XX, XX, XX },
    { XI, XCIX, CXCVI },
    { CXCVI, XC, ZEPHYRUM }
};
hic_manens constans i8 RUBER[III] = { CCXX, XXX, XX };
hic_manens constans i8 CINEREUS[III] = { CL, CLV, CLV };

interior vacuum
_punctum (
          Cella* c,
            s32  x,
            s32  y,
    constans i8* color)
{
    i8* p;

    si (   x < ZEPHYRUM || y < ZEPHYRUM || x
        >= (s32)MOTUS_TABULAE_LATITUDO || y
            >= (s32)MOTUS_TABULAE_ALTITUDO)
    {
        redde;
    }
    p = c->pixela + ((memoriae_index)(c->y + y) * c->latitudo
        + (memoriae_index)(c->x + x)) * IV;
    p[ZEPHYRUM]  = color[ZEPHYRUM];
    p[I]         = color[I];
    p[II]        = color[II];
}

interior vacuum
_linea (
          Cella* c,
            f32  x0,
            f32  y0,
            f32  x1,
            f32  y1,
    constans i8* color)
{
    f32 dx  = x1 > x0 ? x1 - x0 : x0 - x1;
    f32 dy  = y1 > y0 ? y1 - y0 : y0 - y1;
    i32 n   = (i32)(dx > dy ? dx : dy) + I;
    i32 k;

    n = n > M ? M : n;
    per (k = ZEPHYRUM; k <= n; k++)
    {
        f32 u = (f32)k / (f32)n;
        s32 x = (s32)(x0 + (x1 - x0) * u);
        s32 y = (s32)(y0 + (y1 - y0) * u);

        _punctum(c, x, y, color);
        _punctum(c, x + I, y, color);
        _punctum(c, x, y + I, color);
        _punctum(c, x + I, y + I, color);
    }
}

interior vacuum
_marginem (
          Cella* c,
            i32  crassitudo,
    constans i8* color)
{
    s32 t = (s32)crassitudo;
    s32 x;
    s32 y;

    per (y = ZEPHYRUM; y < (s32)MOTUS_TABULAE_ALTITUDO; y++)
    {
        per (x = ZEPHYRUM; x < (s32)MOTUS_TABULAE_LATITUDO; x++)
        {
            si (   x < t || y < t || x >= (s32)MOTUS_TABULAE_LATITUDO
                - t || y >= (s32)MOTUS_TABULAE_ALTITUDO - t)
            {
                _punctum(c, x, y, color);
            }
        }
    }
}

interior vacuum
_cellam_pingere (
                          Cella* c,
             constans MotusActa* acta,
                            i32  quadrum,
     constans StatuaScaenaVisus* visus,
                        Piscina* piscina)
{
               constans Sceletus* s = acta->sceletus;
     constans StereometriaMatrix* m = motus_acta_quadrum(acta, quadrum);
                    StatuaLocata  l;
             StatuaScaenaPictura  p;
                             i32  y;
                             i32  k;

    l.statua    = s->statua;
    l.matrices  = m;
    l.locatio   = stereometria_identitas();
    l.sphaerae  = NIHIL;
    si (!statua_scaenam_pingere(&l, I, visus, MOTUS_TABULAE_LATITUDO,
        MOTUS_TABULAE_ALTITUDO, &p, piscina))
    {
        redde;
    }
    per (y = ZEPHYRUM; y < MOTUS_TABULAE_ALTITUDO; y++)
    {
        memcpy(c->pixela + ((memoriae_index)(c->y + (s32)y)
            * c->latitudo + (memoriae_index)c->x) * IV, p.rgba
                + (memoriae_index)y * MOTUS_TABULAE_LATITUDO * IV,
                MOTUS_TABULAE_LATITUDO * IV);
    }
    per (k = ZEPHYRUM; k < MOTUS_TABULAE_LATITUDO; k++)
    {
        y = MOTUS_TABULAE_ALTITUDO - SOLUM_ALTITUDO;
        si (!p.tectum[(memoriae_index)y * MOTUS_TABULAE_LATITUDO + k])
        {
            _punctum(c, (s32)k, (s32)y, CINEREUS);
        }
    }
    per (k = ZEPHYRUM; k < SCELETUS_IUNCTURAE; k++)
    {
        s32 a;
        s32 b;
        i32 latus;
        f32 q[VI];

        si (!sceletus_iuncturam_dare(s, k, &a, &b, &latus))
        {
            perge;
        }
        statua_scaena_proicere(visus, stereometria_vector(m[a].e[XII],
            m[a].e[XIII], m[a].e[XIV]), &q[ZEPHYRUM], &q[I], &q[II]);
        statua_scaena_proicere(visus, stereometria_vector(m[b].e[XII],
            m[b].e[XIII], m[b].e[XIV]), &q[III], &q[IV], &q[V]);
        _linea(c, q[ZEPHYRUM] - (f32)visus->origo_x, q[I]
            - (f32)visus->origo_y, q[III] - (f32)visus->origo_x, q[IV]
                - (f32)visus->origo_y, COLORES[latus]);
    }
}

interior i32
_quadrum (
    constans MotusActa* acta,
                   i32  columna)
{
    redde (columna * (acta->quadra - I) + (MOTUS_TABULAE_COLUMNAE - I)
        / II) / (MOTUS_TABULAE_COLUMNAE - I);
}

f32
motus_tabulae_tempus (
    constans MotusActa* acta,
                   i32  columna)
{
    redde acta->intervallum * (f32)_quadrum(acta, columna);
}

b32
motus_tabulam_pingere (
                   Imago* exitus,
      constans MotusActa* acta,
    constans MotusVitium* vitia,
                     i32  vitiorum,
                 Piscina* piscina)
{
                Cella c;
    StatuaScaenaVisus visus;
                  i32 ordo;
                  i32 k;
                  i32 v;

    c.latitudo = MOTUS_TABULAE_COLUMNAE * MOTUS_TABULAE_LATITUDO;
    c.altitudo = MOTUS_TABULAE_ORDINES * MOTUS_TABULAE_ALTITUDO;
    c.pixela    = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)c.latitudo * c.altitudo * IV);
    si (!c.pixela)
    {
        redde FALSUM;
    }
    memset(&visus, ZEPHYRUM, magnitudo(visus));
    visus.pixela_per_unitatem = CORPUS_PARS
        * (f32)MOTUS_TABULAE_ALTITUDO / acta->sceletus->altitudo;
    visus.origo_x      = -(s32)(MOTUS_TABULAE_LATITUDO / II);
    visus.origo_y      = -(s32)(MOTUS_TABULAE_ALTITUDO
        - SOLUM_ALTITUDO);
    visus.illuminatum  = VERUM;
    per (ordo = ZEPHYRUM; ordo < MOTUS_TABULAE_ORDINES; ordo++)
    {
        /* gyrus negativus: latus sinistrum (+x) ad spectatorem */
        visus.gyrus = ordo ? 0.0f : -90.0f;
        per (k = ZEPHYRUM; k < MOTUS_TABULAE_COLUMNAE; k++)
        {
                i32  q = _quadrum(acta, k);
            Piscina* opus = piscina_generare_dynamicum("tabula", M * M);
                b32  rubet = FALSUM;

            si (!opus)
            {
                redde FALSUM;
            }
            c.x = (s32)(k * MOTUS_TABULAE_LATITUDO);
            c.y = (s32)(ordo * MOTUS_TABULAE_ALTITUDO);
            _cellam_pingere(&c, acta, q, &visus, opus);
            per (v = ZEPHYRUM; v < vitiorum; v++)
            {
                rubet = rubet || (q >= vitia[v].ab && q <= vitia[v].ad);
            }
            _marginem(&c, rubet ? III : I, rubet ? RUBER : CINEREUS);
            piscina_destruere(opus);
        }
    }
    exitus->pixela    = c.pixela;
    exitus->latitudo  = c.latitudo;
    exitus->altitudo  = c.altitudo;
    redde VERUM;
}
