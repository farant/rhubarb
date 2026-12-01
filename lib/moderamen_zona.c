/* moderamen_zona.c - zona mortua baculorum (moderamen_zona.h)
 *
 * Longitudo r SURSUM rotundatur et eadem in numeratore et in
 * denominatore stat: zona 0 intra circulum identitas exacta est, et
 * exitus numquam longior quam AXIS_MAXIMUS (r vera <= r rotundata).
 * Partes per magnitudinem computantur et signum postea redit:
 * divisio numerorum negativorum in C89 non definita est.
 */
#include "latina.h"
#include "moderamen_zona.h"
#include <string.h>

/* radix quadrata, sursum rotundata */
interior i32
_radix_supera (
    i32 n)
{
    i32 radix  = ZEPHYRUM;
    i32 bit    = (i32)I << XV;

    dum (bit != ZEPHYRUM)
    {
        i32 temptata = radix | bit;

        si (temptata * temptata <= n)
        {
            radix = temptata;
        }
        bit >>= I;
    }
    si (radix * radix < n)
    {
        radix++;
    }
    redde radix;
}

interior i32
_magnitudo (
    s16 v)
{
    s32 latus = (s32)v;

    redde latus < ZEPHYRUM ? (i32)(-latus) : (i32)latus;
}

interior s16
_pars (
    s16 v,
    i64 numerator,
    i64 denominator)
{
    i64 pars = (i64)_magnitudo(v) * numerator / denominator;

    redde v < ZEPHYRUM ? (s16)(-(s32)pars) : (s16)pars;
}

vacuum
moderamen_zona_baculus (
    s16  x,
    s16  y,
    i32  zona,
    s16* ex_x,
    s16* ex_y)
{
    i32 maximus  = (i32)MODERAMEN_AXIS_MAXIMUS;
    i32 mx       = _magnitudo(x);
    i32 my       = _magnitudo(y);
    i32 r        = _radix_supera(mx * mx + my * my);
    i32 coacta;
    i64 numerator    = ZEPHYRUM;
    i64 denominator  = I;

    si (zona > maximus - I)
    {
        zona = maximus - I;
    }
    si (r > zona)
    {
        coacta       = r > maximus ? maximus : r;
        numerator    = (i64)(coacta - zona) * (i64)maximus;
        denominator  = (i64)r * (i64)(maximus - zona);
    }
    si (ex_x != NIHIL)
    {
        *ex_x = _pars(x, numerator, denominator);
    }
    si (ex_y != NIHIL)
    {
        *ex_y = _pars(y, numerator, denominator);
    }
}

ModeramenLectio
moderamen_zona_applicare (
    constans ModeramenLectio* lectio,
                         i32  zona)
{
    ModeramenLectio exitus;

    si (lectio == NIHIL)
    {
        memset(&exitus, ZEPHYRUM, magnitudo(exitus));
        redde exitus;
    }
    exitus = *lectio;
    moderamen_zona_baculus(lectio->sinister_x, lectio->sinister_y,
        zona, &exitus.sinister_x, &exitus.sinister_y);
    moderamen_zona_baculus(lectio->dexter_x, lectio->dexter_y, zona,
        &exitus.dexter_x, &exitus.dexter_y);
    redde exitus;
}
