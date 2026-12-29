/* cadentia_constitutio.c - mores rerum cadentium in tabula communi;
 * caput include/cadentia_constitutio.h
 */

#include "cadentia_constitutio.h"
#include "constitutio_mores.h"

#include <stddef.h>

/* numeri infra CADENTIA_MAXIMA ambulatoris; casus numquam 0 (vitae
 * per eum dividuntur) */
hic_manens constans ConstitutioMos MORES[] = {
    { "cadentia.nix.numerus", CONSTITUTIO_NUMERUS,
      offsetof(CadentiaMores, nivis_numerus),
      "0", "2500", "50",
      "Snow: flakes in the air around you in full snowfall" },
    { "cadentia.nix.casus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, nivis_casus),
      "0.2", "10", "0.1",
      "Snow: falling speed, units per second" },
    { "cadentia.nix.mensura", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, nivis_mensura),
      "0.01", "0.5", "0.005",
      "Snow: size of a flake" },
    { "cadentia.nix.ventus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, nivis_ventus),
      "0", "10", "0.1",
      "Snow: how quickly the wind carries flakes along" },
    { "cadentia.nix.fluctus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, nivis_fluctus),
      "0", "5", "0.1",
      "Snow: how fast flakes sway from side to side" },
    { "cadentia.nix.arca", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, nivis_arca),
      "5", "60", "1",
      "Snow: how far around you it falls" },
    { "cadentia.pluvia.numerus", CONSTITUTIO_NUMERUS,
      offsetof(CadentiaMores, pluviae_numerus),
      "0", "2500", "50",
      "Rain: drops in the air around you in a downpour" },
    { "cadentia.pluvia.casus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, pluviae_casus),
      "4", "60", "0.5",
      "Rain: falling speed, units per second" },
    { "cadentia.pluvia.latitudo", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, pluviae_latitudo),
      "0.005", "0.2", "0.005",
      "Rain: width of a drop" },
    { "cadentia.pluvia.longitudo", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, pluviae_longitudo),
      "0.05", "5", "0.05",
      "Rain: length of a drop" },
    { "cadentia.pluvia.ventus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, pluviae_ventus),
      "0", "60", "1",
      "Rain: how far the wind slants it" },
    { "cadentia.pluvia.arca", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, pluviae_arca),
      "5", "60", "1",
      "Rain: how far around you it falls" },
    { "cadentia.folia.copia", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_copia),
      "0", "1200", "20",
      "Leaves: how many fall in still air" },
    { "cadentia.folia.excussio", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_excussio),
      "0", "50", "0.5",
      "Leaves: how many more the wind shakes loose" },
    { "cadentia.folia.casus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_casus),
      "0.1", "10", "0.1",
      "Leaves: falling speed, units per second" },
    { "cadentia.folia.mensura", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_mensura),
      "0.05", "3", "0.05",
      "Leaves: size of a leaf" },
    { "cadentia.folia.vita", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_vita),
      "1", "60", "1",
      "Leaves: longest life in seconds, on the ground too" },
    { "cadentia.folia.ventus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_ventus),
      "0", "10", "0.1",
      "Leaves: how quickly the wind carries them along" },
    { "cadentia.folia.gyrus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_gyrus),
      "0", "2000", "20",
      "Leaves: fastest tumbling, degrees per second" },
    { "cadentia.folia.fluctus", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_fluctus),
      "0", "10", "0.1",
      "Leaves: how fast they sway from side to side" },
    { "cadentia.folia.arca", CONSTITUTIO_FRACTUS,
      offsetof(CadentiaMores, foliorum_arca),
      "5", "60", "1",
      "Leaves: how far from you they stay in the air" }
};

b32
cadentia_constitutio_instituere (
         Constitutio* tabula,
       CadentiaMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "cadentia", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}
