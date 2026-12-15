/* imago_orientatio.c - octo orientationes EXIF ut copiae pixelorum
 * exactae (imago_photographica T3, spec III)
 *
 * Pro quoque pixelo destinationis (dx, dy) fons est
 *   origo + dx * gressus_x + dy * gressus_y
 * ubi origo et gressus (in pixelis fontis, cum signo) ab orientatione
 * pendent. L, A = latitudo et altitudo FONTIS:
 *
 *   o     origo          gressus_x   gressus_y   fons (sx, sy)
 *   I     (0, 0)         +1          +L          (dx, dy)
 *   II    (L-1, 0)       -1          +L          (L-1-dx, dy)
 *   III   (L-1, A-1)     -1          -L          (L-1-dx, A-1-dy)
 *   IV    (0, A-1)       +1          -L          (dx, A-1-dy)
 *   V     (0, 0)         +L          +1          (dy, dx)
 *   VI    (0, A-1)       -L          +1          (dy, A-1-dx)
 *   VII   (L-1, A-1)     -L          -1          (L-1-dy, A-1-dx)
 *   VIII  (L-1, 0)       +L          -1          (L-1-dy, dx)
 *
 * Una ansa, copiae IV octetorum. Compositio = tabula constans IX x IX
 * (index 0 = extra I..VIII, ut I), ex matricibus 2x2 computata et a
 * probatione contra pixela verificata.
 */
#include "imago_orientatio.h"
#include <string.h>

/* COMPOSITIO[prima][secunda] */
hic_manens constans i8 COMPOSITIO[IX][IX] = {
    { I, I, II, III, IV, V, VI, VII, VIII },
    { I, I, II, III, IV, V, VI, VII, VIII },
    { II, II, I, IV, III, VIII, VII, VI, V },
    { III, III, IV, I, II, VII, VIII, V, VI },
    { IV, IV, III, II, I, VI, V, VIII, VII },
    { V, V, VI, VII, VIII, I, II, III, IV },
    { VI, VI, V, VIII, VII, IV, III, II, I },
    { VII, VII, VIII, V, VI, III, IV, I, II },
    { VIII, VIII, VII, VI, V, II, I, IV, III }
};

i32
imago_orientationes_componere (
    i32 prima,
    i32 secunda)
{
    si (prima > VIII)
    {
        prima = 0;
    }
    si (secunda > VIII)
    {
        secunda = 0;
    }
    redde (i32)COMPOSITIO[prima][secunda];
}

Imago
imago_orientare (
    constans Imago* fons,
               i32  orientatio,
           Piscina* piscina)
{
          Imago  ex;
            s64  latitudo;
            s64  altitudo;
            s64  origo;
            s64  gressus_x;
            s64  gressus_y;
            s64  versus;
            i64  octeti;
            i32  dx;
            i32  dy;
             i8* scriptor;
    constans i8* lector;

    si (orientatio < I || orientatio > VIII)
    {
        orientatio = I;
    }
    latitudo = (s64)fons->latitudo;
    altitudo = (s64)fons->altitudo;
    si (orientatio >= V)
    {
        ex.latitudo = fons->altitudo;
        ex.altitudo = fons->latitudo;
    }
    alioquin
    {
        ex.latitudo = fons->latitudo;
        ex.altitudo = fons->altitudo;
    }
    ex.pixela = NIHIL;
    si (ex.latitudo == 0 || ex.altitudo == 0)
    {
        redde ex;
    }

    octeti = (i64)ex.latitudo * (i64)ex.altitudo * (i64)IV;
    si (   fons->pixela == NIHIL
        || octeti > (i64)((memoriae_index)-1 / II))
    {
        ex.latitudo = 0;
        ex.altitudo = 0;
        redde ex;
    }
    ex.pixela = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)octeti);
    si (ex.pixela == NIHIL)
    {
        ex.latitudo = 0;
        ex.altitudo = 0;
        redde ex;
    }

    commutatio (orientatio)
    {
    casus II:
        origo = latitudo - I;
        gressus_x = -I;
        gressus_y = latitudo;
        frange;
    casus III:
        origo = altitudo * latitudo - I;
        gressus_x = -I;
        gressus_y = -latitudo;
        frange;
    casus IV:
        origo = (altitudo - I) * latitudo;
        gressus_x = I;
        gressus_y = -latitudo;
        frange;
    casus V:
        origo = 0;
        gressus_x = latitudo;
        gressus_y = I;
        frange;
    casus VI:
        origo = (altitudo - I) * latitudo;
        gressus_x = -latitudo;
        gressus_y = I;
        frange;
    casus VII:
        origo = altitudo * latitudo - I;
        gressus_x = -latitudo;
        gressus_y = -I;
        frange;
    casus VIII:
        origo = latitudo - I;
        gressus_x = latitudo;
        gressus_y = -I;
        frange;
    ordinarius:
        origo = 0;
        gressus_x = I;
        gressus_y = latitudo;
        frange;
    }

    scriptor = ex.pixela;
    per (dy = 0; dy < ex.altitudo; dy++)
    {
        versus = origo + (s64)dy * gressus_y;
        per (dx = 0; dx < ex.latitudo; dx++)
        {
            lector = fons->pixela
                + (versus + (s64)dx * gressus_x) * IV;
            memcpy(scriptor, lector, (size_t)IV);
            scriptor += IV;
        }
    }
    redde ex;
}
