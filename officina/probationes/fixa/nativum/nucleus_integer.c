/* nucleus_integer.c - onus mensurae nativae (officina/
 * mensura_nativa.sh, M5 T10): nucleus integer purus. CRC32 (polynomium
 * reflexum 0xEDB88320) bit post bitum super octetos generatos (LCG);
 * nec tabula nec memoria - arithmetica XXXII bitorum sola.
 *
 * Usus: interpretare -fons <haec plagula> [-nativum]
 *           fixum_nucleus_integer 1000000 */

#include "latina.h"

i32
fixum_nucleus_integer (
    s32 numerus);

i32
fixum_nucleus_integer (
    s32 numerus)
{
    i32 crc    = 0xFFFFFFFFU;
    i32 semen  = 12345U;
    s32 k;
    s32 b;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        semen  = semen * 1664525U + 1013904223U;
        crc    ^= (semen >> XXIV) & 0xFFU;
        per (b = ZEPHYRUM; b < VIII; b++)
        {
            si ((crc & 1U) != 0U)
            {
                crc = (crc >> I) ^ 0xEDB88320U;
            }
            alioquin
            {
                crc = crc >> I;
            }
        }
    }
    redde ~crc;
}
