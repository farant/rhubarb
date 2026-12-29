/* probatio_aura_lux.c - aura in lucem: serena parum mutat, tectum
 * obscurat, nubes vento feruntur, argumenta NIHIL tuta. */

#include "latina.h"
#include "credo.h"
#include "aura_lux.h"
#include <math.h>
#include <string.h>

interior StatuaPictrixLux
_lux_generis (
    s32 genus)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();
           AuraNubes nubes;
                Aura aura;

    memset(&nubes, ZEPHYRUM, magnitudo(nubes));
    aura_initiare(&aura, genus);
    aura_in_lucem(&aura, &nubes, &lux);
    redde lux;
}

interior vacuum
_sectio_lucis (
    CredoContextus* c)
{
    StatuaPictrixLux nuda    = statua_pictrix_lux_ordinaria();
    StatuaPictrixLux serena  = _lux_generis(AURA_SERENA);
    StatuaPictrixLux imber   = _lux_generis(AURA_IMBER);
    StatuaPictrixLux nix     = _lux_generis(AURA_NIX);
                 i32 k;

    (vacuum)c;
    CREDO_GRADUS("imber solem obscurat, nebulam densat");
    per (k = ZEPHYRUM; k < III; k++)
    {
        CREDO_VERUM(imber.sol[k] < 0.5f * serena.sol[k]);
        CREDO_VERUM(serena.sol[k] <= nuda.sol[k]);
    }
    CREDO_VERUM(imber.nebulae_densitas > serena.nebulae_densitas);
    CREDO_VERUM(imber.nubes > 0.9f);
    CREDO_VERUM(imber.stellae <= serena.stellae);

    CREDO_GRADUS("umor et obscuritas nubium ex pluvia");
    CREDO_VERUM(imber.umor > 0.9f);
    CREDO_VERUM(imber.nubium_obscuritas > 0.5f);
    CREDO_VERUM(!(nix.umor > 0.0f));
    CREDO_VERUM(!(serena.umor > 0.0f));

    CREDO_GRADUS("caelum tectum griseum est");
    CREDO_VERUM(fabs((f64)(imber.zenith[ZEPHYRUM]
        - imber.zenith[II])) < 0.5 * fabs((f64)(nuda.zenith[ZEPHYRUM]
        - nuda.zenith[II])));
}

interior vacuum
_sectio_nubium (
    CredoContextus* c)
{
    AuraNubes unus;
    AuraNubes duo;

    (vacuum)c;
    memset(&unus, ZEPHYRUM, magnitudo(unus));
    duo = unus;

    CREDO_GRADUS("contra ventum (0.8, 0.6) locus strati it");
    aura_nubes_gradi(&unus, 0.5f, 1000);
    CREDO_VERUM(fabs((f64)unus.locus[ZEPHYRUM] + 2.4) < 0.0001);
    CREDO_VERUM(fabs((f64)unus.locus[I] + 1.8) < 0.0001);
    CREDO_VERUM(unus.phasis > 0.0f);

    CREDO_GRADUS("sine vento forma sola mutatur");
    aura_nubes_gradi(&duo, 0.0f, 1000);
    CREDO_VERUM(fabs((f64)duo.locus[ZEPHYRUM]) < 0.0001);
    CREDO_VERUM(duo.phasis > 0.0f);

    CREDO_GRADUS("tempus nullum nihil mutat");
    duo = unus;
    aura_nubes_gradi(&duo, 0.5f, ZEPHYRUM);
    CREDO_VERUM(memcmp(&duo, &unus, magnitudo(duo)) == ZEPHYRUM);
}

interior vacuum
_sectio_nihil (
    CredoContextus* c)
{
    StatuaPictrixLux lux    = statua_pictrix_lux_ordinaria();
    StatuaPictrixLux prior  = lux;
           AuraNubes nubes;
                Aura aura;

    (vacuum)c;
    memset(&nubes, ZEPHYRUM, magnitudo(nubes));
    aura_initiare(&aura, AURA_IMBER);

    CREDO_GRADUS("argumentum NIHIL: lux manet");
    aura_in_lucem(NIHIL, &nubes, &lux);
    aura_in_lucem(&aura, NIHIL, &lux);
    aura_in_lucem(&aura, &nubes, NIHIL);
    aura_nubes_gradi(NIHIL, 1.0f, X);
    CREDO_VERUM(memcmp(lux.sol, prior.sol, magnitudo(lux.sol))
        == ZEPHYRUM);
    CREDO_VERUM(memcmp(lux.zenith, prior.zenith,
        magnitudo(lux.zenith)) == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lucis", _sectio_lucis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nubium", _sectio_nubium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nihil", _sectio_nihil, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aura_lux", SECTIONES);
}
