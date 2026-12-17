/* probatio_windows_imago.c - DIB manu scripta, bona et prava */
#include "latina.h"
#include "piscina.h"
#include "imago.h"
#include "windows_imago.h"
#include "credo.h"
#include <string.h>

#define MENSURA_MAXIMA  512u

nomen structura {
     i8 datum[MENSURA_MAXIMA];
    i32 mensura;
} Copia;

interior vacuum
_addere (
    Copia* d,
      i32  valor,
      i32  octeti)
{
    i32 k;

    per (k = ZEPHYRUM; k < octeti; k++)
    {
        d->datum[d->mensura++] = (i8)((valor >> (8u * k)) & 0xFFu);
    }
}

/* caput XL octetorum; altitudo ut s32 in bits */
interior vacuum
_caput (
    Copia* d,
      i32  latitudo,
      i32  altitudo,
      i32  biti,
      i32  compressio,
      i32  colores)
{
    memset(d, ZEPHYRUM, magnitudo(*d));
    _addere(d, 40u, 4u);
    _addere(d, latitudo, 4u);
    _addere(d, altitudo, 4u);
    _addere(d, 1u, 2u);
    _addere(d, biti, 2u);
    _addere(d, compressio, 4u);
    _addere(d, 0u, 4u);
    _addere(d, 0u, 4u);
    _addere(d, 0u, 4u);
    _addere(d, colores, 4u);
    _addere(d, 0u, 4u);
}

/* 0xRRGGBB pixeli; alpha semper plenum esse debet */
interior i32
_pixelum (
    constans ImagoFructus* f,
                      i32  x,
                      i32  y)
{
    constans i8* p = f->imago.pixela + (y * f->imago.latitudo + x) * 4u;

    redde p[3] == 255u
        ? ((i32)p[0] << 16) | ((i32)p[1] << 8) | (i32)p[2]
        : 0xFFFFFFFFu;
}

interior vacuum
_sectio_profunditates (
    CredoContextus* c)
{
      ImagoFructus f;
             Copia d;

    CREDO_GRADUS("XXIV biti: ab imo sursum, versus impletus");
    _caput(&d, 1u, 2u, 24u, 0u, 0u);
    _addere(&d, 0x0000FFu, 4u);          /* imus: caeruleus */
    _addere(&d, 0xFF0000u, 4u);          /* summus: ruber */
    f = windows_imaginem_legere(d.datum, d.mensura, c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(f.imago.latitudo, 1u);
    CREDO_AEQUALIS_I32(f.imago.altitudo, 2u);
    CREDO_AEQUALIS_I32(_pixelum(&f, 0u, 0u), 0xFF0000u);
    CREDO_AEQUALIS_I32(_pixelum(&f, 0u, 1u), 0x0000FFu);

    CREDO_GRADUS("XXXII biti, altitudo negativa: ab summo; opaca");
    _caput(&d, 2u, 0xFFFFFFFFu, 32u, 0u, 0u);
    _addere(&d, 0x00112233u, 4u);
    _addere(&d, 0x00FFFFFFu, 4u);
    f = windows_imaginem_legere(d.datum, d.mensura, c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(f.imago.altitudo, 1u);
    CREDO_AEQUALIS_I32(_pixelum(&f, 0u, 0u), 0x112233u);
    CREDO_AEQUALIS_I32(_pixelum(&f, 1u, 0u), 0xFFFFFFu);

    CREDO_GRADUS("larvae post caput: XXXII et XVI (565)");
    _caput(&d, 1u, 1u, 32u, 3u, 0u);
    _addere(&d, 0x000000FFu, 4u);
    _addere(&d, 0x0000FF00u, 4u);
    _addere(&d, 0x00FF0000u, 4u);
    _addere(&d, 0x00332211u, 4u);
    f = windows_imaginem_legere(d.datum, d.mensura, c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(_pixelum(&f, 0u, 0u), 0x112233u);
    _caput(&d, 2u, 1u, 16u, 3u, 0u);
    _addere(&d, 0xF800u, 4u);
    _addere(&d, 0x07E0u, 4u);
    _addere(&d, 0x001Fu, 4u);
    _addere(&d, 0xF800u, 2u);
    _addere(&d, 0x07FFu, 2u);
    f = windows_imaginem_legere(d.datum, d.mensura, c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(_pixelum(&f, 0u, 0u), 0xFF0000u);
    CREDO_AEQUALIS_I32(_pixelum(&f, 1u, 0u), 0x00FFFFu);

    CREDO_GRADUS("I bitus et IV biti cum tabula colorum");
    _caput(&d, 3u, 1u, 1u, 0u, 0u);
    _addere(&d, 0x000000u, 4u);
    _addere(&d, 0xFFFFFFu, 4u);
    _addere(&d, 0xA0u, 4u);              /* 101 */
    f = windows_imaginem_legere(d.datum, d.mensura, c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(_pixelum(&f, 0u, 0u), 0xFFFFFFu);
    CREDO_AEQUALIS_I32(_pixelum(&f, 1u, 0u), 0x000000u);
    CREDO_AEQUALIS_I32(_pixelum(&f, 2u, 0u), 0xFFFFFFu);
    _caput(&d, 3u, 1u, 4u, 0u, 2u);
    _addere(&d, 0x123456u, 4u);
    _addere(&d, 0xABCDEFu, 4u);
    _addere(&d, 0x9001u, 4u);            /* 0, 1, 9 (ultra tabulam) */
    f = windows_imaginem_legere(d.datum, d.mensura, c->piscina);
    CREDO_NECESSE(f.successus);
    CREDO_AEQUALIS_I32(_pixelum(&f, 0u, 0u), 0x123456u);
    CREDO_AEQUALIS_I32(_pixelum(&f, 1u, 0u), 0xABCDEFu);
    CREDO_AEQUALIS_I32(_pixelum(&f, 2u, 0u), 0x000000u);
}

interior vacuum
_recusatur (
    CredoContextus* c,
      constans Copia* d,
               i32  mensura)
{
    ImagoFructus f = windows_imaginem_legere(d->datum, mensura,
        c->piscina);

    CREDO_FALSUM(f.successus);
    CREDO_VERUM(f.error.mensura > ZEPHYRUM);
}

interior vacuum
_sectio_prava (
    CredoContextus* c)
{
    Copia d;
      i32 k;

    CREDO_GRADUS("truncatum ubique recusatur");
    _caput(&d, 2u, 2u, 24u, 0u, 0u);
    _addere(&d, 0u, 4u);
    _addere(&d, 0u, 4u);
    _addere(&d, 0u, 4u);
    _addere(&d, 0u, 4u);
    per (k = ZEPHYRUM; k < d.mensura; k++)
    {
        _recusatur(c, &d, k);
    }
    CREDO_VERUM(windows_imaginem_legere(d.datum, d.mensura, c->piscina)
        .successus);
    CREDO_FALSUM(windows_imaginem_legere(NIHIL, 40u, c->piscina)
        .successus);

    CREDO_GRADUS("mensurae immanes, profunditas, compressio, tabula");
    _caput(&d, 0x7FFFFFFFu, 0x7FFFFFFFu, 32u, 0u, 0u);
    _recusatur(c, &d, MENSURA_MAXIMA);
    _caput(&d, 32767u, 0x80000001u, 32u, 0u, 0u);
    _recusatur(c, &d, MENSURA_MAXIMA);
    _caput(&d, 1u, 0x80000000u, 32u, 0u, 0u);
    _recusatur(c, &d, MENSURA_MAXIMA);
    _caput(&d, 0u, 1u, 32u, 0u, 0u);
    _recusatur(c, &d, MENSURA_MAXIMA);
    _caput(&d, 1u, 1u, 7u, 0u, 0u);
    _recusatur(c, &d, MENSURA_MAXIMA);
    _caput(&d, 1u, 1u, 8u, 1u, 0u);
    _recusatur(c, &d, MENSURA_MAXIMA);
    _caput(&d, 1u, 1u, 8u, 0u, 0x40000001u);
    _recusatur(c, &d, MENSURA_MAXIMA);
    _caput(&d, 1u, 1u, 32u, 0u, 0u);
    d.datum[0] = 0xFFu;
    d.datum[3] = 0xFFu;
    _recusatur(c, &d, MENSURA_MAXIMA);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "profunditates", _sectio_profunditates, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "prava", _sectio_prava, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("windows_imago", SECTIONES);
}
