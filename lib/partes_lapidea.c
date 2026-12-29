/* partes_lapidea.c - vide partes_lapidea.h */

#include "partes_lapidea.h"

vacuum
partes_ordines (
    PartesFaber* f,
    PartesColor  color,
    PartesColor  corona,
            f32  longitudo,
            f32  imum,
            f32  summum,
            f32  z,
            f32  longa)
{
    i32 linea = ZEPHYRUM;
    f32 y;

    per (y = imum; y < summum - 0.01f; y += 0.5f)
    {
        f32 alta  = summum - y < 0.5f ? summum - y : 0.5f;
        f32 u     = -longitudo * 0.5f;

        dum (u < longitudo * 0.5f - 0.01f)
        {
            f32 l = linea % II && u < -longitudo * 0.5f + 0.01f ? 0.55f
                : 0.9f + sors_f32(&f->sors) * 0.5f;

            si (u + l > longitudo * 0.5f - 0.4f)
            {
                l = longitudo * 0.5f - u;
            }
            partes_lapis(f, y + alta > summum - 0.01f ? corona : color,
                u + l * 0.5f, y, z, l - 0.05f, alta - 0.04f, longa
                - sors_f32(&f->sors) * 0.06f);
            u += l;
        }
        linea++;
    }
}

vacuum
partes_corpus (
    PartesFaber* f,
    PartesColor  color,
    PartesColor  nucleus,
            f32  l,
            f32  b,
            f32  imum,
            f32  summum)
{
    f32 y;
    i32 k;

    partes_lapis(f, nucleus, 0.0f, imum, 0.0f, l - 0.1f, summum
        - imum, b - 0.1f);
    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 signum = k ? 1.0f : -1.0f;

        partes_ordines(f, color, color, l, imum, summum, signum * (b
            * 0.5f - 0.2f), 0.4f);
        per (y = imum; y < summum - 0.01f; y += 0.5f)
        {
            f32 alta  = summum - y < 0.5f ? summum - y : 0.5f;
            i32 n     = (i32)((b - 0.8f) / 1.1f + 0.5f);
            f32 q;
            i32 j;

            n  = n < I ? I : n;
            q  = (b - 0.8f) / (f32)n;
            per (j = ZEPHYRUM; j < n; j++)
            {
                partes_lapis(f, color, signum * (l * 0.5f - 0.2f), y,
                    ((f32)j + 0.5f) * q - (b - 0.8f) * 0.5f, 0.4f
                    - sors_f32(&f->sors) * 0.05f, alta - 0.04f, q
                    - 0.04f);
            }
        }
    }
}

vacuum
partes_pavimentum (
    PartesFaber* f,
    PartesColor  color,
            f32  l,
            f32  b,
            f32  y,
            f32  cavum)
{
    i32 nx  = (i32)(l + 0.5f);
    i32 n_z  = (i32)(b + 0.5f);
    i32 x;
    i32 z;

    nx  = nx < I ? I : nx;
    n_z  = n_z < I ? I : n_z;
    per (x = ZEPHYRUM; x < nx; x++)
    {
        per (z = ZEPHYRUM; z < n_z; z++)
        {
            partes_lapis(f, color, ((f32)x + 0.5f) * l / (f32)nx - l
                * 0.5f, y - 0.16f, ((f32)z + 0.5f) * b / (f32)n_z - b
                * 0.5f, l / (f32)nx - 0.05f, 0.16f - sors_f32(&f->sors)
                * cavum, b / (f32)n_z - 0.05f);
        }
    }
}

vacuum
partes_aram_lapideam (
    PartesFaber* f,
    PartesColor  lapis,
    PartesColor  corona)
{
    PartesColor crux  = partes_color(f, 226.0f, 186.0f, 96.0f, 0.05f);
    PartesColor cera  = partes_color(f, 232.0f, 222.0f, 196.0f, 0.04f);
    PartesColor linteum = partes_color(f, 214.0f, 210.0f, 200.0f,
        0.03f);
            s32 lux = partes_lucem(f, 255.0f, 206.0f, 120.0f);
            i32 k;

    partes_lapis(f, lapis, 0.0f, -0.05f, 0.0f, 2.7f, 0.25f, 2.3f);
    partes_lapis(f, lapis, 0.0f, 0.2f, 0.0f, 1.5f, 0.66f, 0.76f);
    partes_lapis(f, corona, 0.0f, 0.86f, 0.0f, 1.76f, 0.14f, 0.96f);
    partes_lapis(f, linteum, 0.0f, 0.52f, 0.0f, 0.6f, 0.5f, 1.0f);
    partes_lapis(f, crux, 0.0f, 1.0f, -0.2f, 0.4f, 0.1f, 0.3f);
    partes_lapis(f, crux, 0.0f, 1.1f, -0.2f, 0.12f, 1.0f, 0.12f);
    partes_lapis(f, crux, 0.0f, 1.66f, -0.2f, 0.62f, 0.12f, 0.12f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 x = (k % II ? 0.62f : 0.4f) * (k / II ? 1.0f : -1.0f);

        partes_candela(f, cera, lux, x, 1.0f, -0.12f, k % II ? 0.26f
            : 0.38f);
    }
    partes_candela(f, cera, lux, -1.1f, 0.2f, 0.85f, 0.4f);
    partes_candela(f, cera, lux, 1.1f, 0.2f, 0.85f, 0.4f);
}
