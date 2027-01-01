/* probatio_lucerna_lusoris.c - draco magus ex binario: lucerna baculi
 * nocte lucet, ubi vitrum est */

#include "credo.h"
#include "heros.h"
#include "heros_plagula.h"
#include "lucerna_lusoris.h"
#include "personae_ludi.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_mensura.h"
#include <string.h>

hic_manens Piscina* piscina_suitae;
hic_manens Statua* draco;
hic_manens StereometriaMatrix matrices[HEROIS_ARTICULI];

interior StatuaLocata
_locata (
    constans character* cyclus)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    statua_positura(draco, statua_cyclum_invenire(draco, cyclus, NIHIL),
        0.2f, matrices);
    l.statua    = draco;
    l.matrices  = matrices;
    l.locatio   = stereometria_translatio(stereometria_vector(10.0f,
        0.0f, -5.0f));
    redde l;
}

interior vacuum
_sectio_locus (
    CredoContextus* ctx)
{
    LucernaLusoris q;
      StatuaLocata l = _locata("idle");

    (vacuum)ctx;
    CREDO_NON_NIHIL(draco);
    CREDO_GRADUS("ad dextram manum, ante corpus, in mundo");
    CREDO_VERUM(lucernam_lusoris_locare(&q, "dragon-wizard", &l));
    CREDO_VERUM(q.locus[ZEPHYRUM] < 9.8f && q.locus[ZEPHYRUM] > 9.0f);
    CREDO_VERUM(q.locus[I] > 1.0f && q.locus[I] < 1.8f);
    CREDO_VERUM(q.locus[II] > -5.0f && q.locus[II] < -4.3f);
    CREDO_GRADUS("baculum in tergo: lucerna altera valet");
    l = _locata("climb");
    CREDO_VERUM(lucernam_lusoris_locare(&q, "dragon-wizard", &l));
    CREDO_GRADUS("alii nihil gerunt");
    CREDO_FALSUM(lucernam_lusoris_locare(&q, "fox", &l));
    CREDO_FALSUM(lucernam_lusoris_locare(&q, NIHIL, &l));
}

interior vacuum
_sectio_lux (
    CredoContextus* ctx)
{
    hic_manens StatuaPictrixLux lux;
                 LucernaLusoris q;
                   StatuaLocata l = _locata("idle");

    (vacuum)ctx;
    memset(&lux, ZEPHYRUM, magnitudo(lux));
    CREDO_VERUM(lucernam_lusoris_locare(&q, "dragon-wizard", &l));
    CREDO_GRADUS("interdiu lux scaenae intacta");
    CREDO_FALSUM(lucernam_lusoris_accendere(&q, 0.0f, 1.0, &lux));
    CREDO_AEQUALIS_I32(lux.foci_numerus, ZEPHYRUM);
    CREDO_GRADUS("nocte focus unus, sine umbris");
    CREDO_VERUM(lucernam_lusoris_accendere(&q, 1.0f, 1.0, &lux));
    CREDO_AEQUALIS_I32(lux.foci_numerus, I);
    CREDO_VERUM(lux.foci[ZEPHYRUM].lux[ZEPHYRUM] > 1.0f);
    CREDO_VERUM(lux.foci[ZEPHYRUM].semidiametrum == 0.0f);
    CREDO_GRADUS("foci pleni: nihil additur");
    lux.foci_numerus = STATUA_PICTRIX_FOCI_MAXIMI;
    CREDO_FALSUM(lucernam_lusoris_accendere(&q, 1.0f, 1.0, &lux));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lux", _sectio_lux, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    s32 exitus;

    piscina_suitae = piscina_generare_dynamicum(
        "probatio_lucerna_lusoris", I << XXII);
    draco = statua_glb_legere(heros_plagula(persona_ludi(
        personam_ludi_invenire("dragon-wizard"))->via, piscina_suitae),
        piscina_suitae).statua;
    exitus = credo_suitam_currere("lucerna_lusoris", SECTIONES);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
