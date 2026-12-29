/* mundus_lusor_constitutio.c - mores oculi personae ductae in tabula
 * communi; caput include/mundus_lusor_constitutio.h
 */

#include "mundus_lusor_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

/* distantia minima est MUNDUS_OCULI_DISTANTIA_MINIMA; inclinatio
 * maxima MUNDUS_OCULI_INCLINATIO_MAXIMA, minima eadem negata */
hic_manens constans ConstitutioMos MORES[] = {
    { "lusor.oculus.distantia", CONSTITUTIO_FRACTUS,
      offsetof(MundusLusorMores, oculi_distantia),
      "2", "40", "0.5",
      "Camera: distance behind the character when nothing is in the "
      "way" },
    { "lusor.oculus.campus", CONSTITUTIO_FRACTUS,
      offsetof(MundusLusorMores, oculi_campus),
      "20", "100", "1",
      "Camera: vertical field of view, degrees" },
    { "lusor.oculus.celeritas", CONSTITUTIO_FRACTUS,
      offsetof(MundusLusorMores, oculi_celeritas),
      "10", "360", "5",
      "Camera: turning speed around the character, degrees per "
      "second" },
    { "lusor.oculus.celeritas_inclinationis", CONSTITUTIO_FRACTUS,
      offsetof(MundusLusorMores, oculi_celeritas_inclinationis),
      "10", "180", "5",
      "Camera: tilting speed, degrees per second" },
    { "lusor.oculus.inclinatio_minima", CONSTITUTIO_FRACTUS,
      offsetof(MundusLusorMores, oculi_inclinatio_minima),
      "-80", "15", "1",
      "Camera: lowest tilt, degrees; negative looks up" },
    { "lusor.oculus.inclinatio_maxima", CONSTITUTIO_FRACTUS,
      offsetof(MundusLusorMores, oculi_inclinatio_maxima),
      "20", "80", "1",
      "Camera: highest tilt, degrees looking down" }
};

b32
mundus_lusor_constitutio_instituere (
         Constitutio* tabula,
    MundusLusorMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "lusor", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
