/* bulla.c - vide bulla.h */

#include "bulla.h"
#include "atramentum.h"
#include "lineamenta.h"

#define U  ((s32)LINEAMENTA_UNITAS)

/* Capsa minor quam b per m pixela utrimque. Coordinatae ad angulum
 * capsae relatae; y sursum (ut in fontibus), ergo negatur. */
interior vacuum
_semitam_facere (
           Lineamenta* l,
       constans Bulla* b,
                  s32  m)
{
    s32 a  = m * U;
    s32 e  = ((s32)b->latitudo - m) * U;
    s32 s  = -m * U;
    s32 i  = -((s32)b->altitudo - m) * U;
    s32 r  = ((s32)b->radius > m ? (s32)b->radius - m : ZEPHYRUM) * U;
    s32 cx = (b->cauda_x - b->x) * U;
    s32 cy = -(b->cauda_y - b->y) * U;
    s32 cl = (s32)b->radius * U * III / IV;     /* dimidium radicis */
    s32 px = cx;                                /* radix caudae */
    s32 minimum = a + r + cl;
    s32 maximum = e - r - cl;
    b32 infra   = b->cauda_y > b->y + (s32)b->altitudo;
    b32 supra   = b->cauda_y < b->y;

    px = px > maximum ? maximum : px;
    px = px < minimum ? minimum : px;
    cl -= m * U / II;
    /* mucro interior orae locum relinquit */
    cy += infra ? m * U * II : supra ? -m * U * II : ZEPHYRUM;
    lineamenta_vacare(l);
    lineamenta_movere(l, a + r, s);
    si (supra && maximum >= minimum)
    {
        lineamenta_rectam(l, px - cl, s);
        lineamenta_rectam(l, cx, cy);
        lineamenta_rectam(l, px + cl, s);
    }
    lineamenta_rectam(l, e - r, s);
    lineamenta_quadraticam(l, e, s, e, s - r);
    lineamenta_rectam(l, e, i + r);
    lineamenta_quadraticam(l, e, i, e - r, i);
    si (infra && maximum >= minimum)
    {
        lineamenta_rectam(l, px + cl, i);
        lineamenta_rectam(l, cx, cy);
        lineamenta_rectam(l, px - cl, i);
    }
    lineamenta_rectam(l, a + r, i);
    lineamenta_quadraticam(l, a, i, a, i + r);
    lineamenta_rectam(l, a, s - r);
    lineamenta_quadraticam(l, a, s, a + r, s);
}

/* unitas = pixelum: mensura per quadratum = unitates */
interior b32
_semitam_pingere (
    constans Lineamenta* l,
             Atramentum* a,
                Piscina* piscina)
{
    redde atramentum_pingere(a, l, LXIV, LXIV * ATRAMENTUM_PIXELUM,
        ZEPHYRUM, piscina) && a->latitudo > ZEPHYRUM;
}

b32
bulla_pingere (
    constans Bulla* b,
                i8* pixela,
               i32  latitudo,
               i32  altitudo,
           Piscina* piscina)
{
    Lineamenta l;
    Atramentum tota;
    Atramentum media;
           i32 y;
           i32 x;

    lineamenta_initiare(&l, piscina);
    _semitam_facere(&l, b, (s32)b->crassitudo);
    si (!_semitam_pingere(&l, &media, piscina))
    {
        redde FALSUM;
    }
    si (b->crassitudo > ZEPHYRUM)
    {
        _semitam_facere(&l, b, ZEPHYRUM);
        si (!_semitam_pingere(&l, &tota, piscina))
        {
            redde FALSUM;
        }
        /* ora sola: tota sine media, ne sub capsa perspicua luceat */
        per (y = ZEPHYRUM; y < media.altitudo; y++)
        {
            s32 ty = tota.y - media.y + (s32)y;

            per (x = ZEPHYRUM; x < media.latitudo; x++)
            {
                s32 tx = media.x - tota.x + (s32)x;
                i8* p;
                i8  m  = media.tectura[y * media.latitudo + x];

                si (   ty < ZEPHYRUM || ty >= (s32)tota.altitudo
                    || tx < ZEPHYRUM || tx >= (s32)tota.latitudo)
                {
                    perge;
                }
                p  = tota.tectura + (i32)ty * tota.latitudo + (i32)tx;
                *p = (i8)(*p > m ? *p - m : ZEPHYRUM);
            }
        }
        atramentum_miscere(&tota, pixela, latitudo, altitudo, b->x,
            b->y, b->color_orae, CCLV);
    }
    atramentum_miscere(&media, pixela, latitudo, altitudo, b->x, b->y,
        b->color, b->opacitas);
    redde VERUM;
}
