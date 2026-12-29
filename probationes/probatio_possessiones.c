/* probatio_possessiones.c - quod lusor habet plagulam et reditum
 * integrum transit; plagula laesa aut tenta non tangitur */

#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "filum.h"
#include "piscina.h"
#include "possessiones.h"
#include <stdio.h>
#include <string.h>

interior character*
_via (
         CredoContextus* c,
     constans character* titulus)
{
    character via[DXII];

    sprintf(via, "%.300s/%.100s", credo_area(c), titulus);
    redde chorda_ut_cstr(chorda_ex_literis(via, c->piscina),
        c->piscina);
}

interior vacuum
_implere (
    Possessiones* p)
{
    possessiones_incipere(p);
    peculium_nummos_addere(&p->peculium, CXXIII);
    p->peculium.res[PECULIUM_CRYSTALLUS]  = II;
    p->peculium.res[PECULIUM_CALIGAE]     = I;
    p->peculium.res[PECULIUM_PINNA]       = III;
    p->peculium.res[PECULIUM_CALCEI]      = II;
    p->peculium.res[PECULIUM_ASSECLA]     = IV;
    p->peculium.formae[I]                 = ASSECLA_SPINA;
    p->peculium.formae[III]               = ASSECLA_FLOS;
    (vacuum)artes_mutare(&p->artes, ZEPHYRUM, IACTUS_FRIGIDA);
    (vacuum)artes_punctum_addere(&p->artes);
    (vacuum)artes_invenire(&p->artes, ARTES_CONCURSUS_VAPOR);
    artes_servare(&p->artes, ZEPHYRUM, V);
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
             character* via = _via(c, "lusor/possessiones.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    CREDO_GRADUS("plagula nulla: creatur, nihil habetur");
    possessiones_incipere(&data);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32((i32)status, (i32)LUDUS_SERVATUS_VACUUS);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);

    CREDO_GRADUS("omnia redeunt");
    _implere(&data);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MM));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_I32((i32)status, (i32)LUDUS_SERVATUS_BONUS);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);

    CREDO_VERUM(artes_habet(&lecta.artes, ZEPHYRUM, IACTUS_FRIGIDA));

    CREDO_GRADUS("et quod minuitur minutum manet");
    artes_reddere_omnes(&data.artes, ZEPHYRUM);
    data.peculium.nummi                   = VII;
    data.peculium.res[PECULIUM_ASSECLA]   = ZEPHYRUM;
    data.peculium.formae[I]               = ASSECLA_SIMPLEX;
    data.peculium.formae[III]             = ASSECLA_SIMPLEX;
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MMM));
    possessiones_claudere(s);
    s = possessiones_aperire(via, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);
    possessiones_claudere(s);
}

interior vacuum
_sectio_recusatur (
    CredoContextus* c)
{
             character* via  = _via(c, "possessiones.volumen");
             character* mala = _via(c, "mala.volumen");
          Possessiones  data;
          Possessiones  altera;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    CREDO_GRADUS("ludus alter eandem tenet: sine servando curritur");
    s = possessiones_aperire(via, c->piscina, &data, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_aperire(via, c->piscina, &altera, &status)
        == NIHIL);
    CREDO_AEQUALIS_I32((i32)status, (i32)LUDUS_SERVATUS_OCCUPATUS);
    CREDO_AEQUALIS_S32(altera.peculium.nummi, ZEPHYRUM);
    possessiones_claudere(s);

    CREDO_GRADUS("plagula aliena manet ut est");
    CREDO_VERUM(filum_scribere_literis(mala, "non volumen"));
    CREDO_VERUM(possessiones_aperire(mala, c->piscina, &altera, &status)
        == NIHIL);
    CREDO_VERUM(status != LUDUS_SERVATUS_BONUS
        && status != LUDUS_SERVATUS_VACUUS);
    CREDO_VERUM(filum_existit(mala));

    CREDO_GRADUS("sine plagula servare nihil agit");
    CREDO_VERUM(possessiones_servare(NIHIL, &altera, ZEPHYRUM));
    possessiones_claudere(NIHIL);
}

interior vacuum
_sectio_transfertur (
    CredoContextus* c)
{
             character* vetus = _via(c, "aedificium/p.volumen");
             character* nova  = _via(c, "domus/ludus/p.volumen");
          Possessiones  data;
          Possessiones  lecta;
   LudusServatusStatus  status;
  PossessionesServatae* s;

    CREDO_GRADUS("sine vetere nihil fit, nec nova creatur");
    CREDO_FALSUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)M));
    CREDO_FALSUM(filum_existit(vetus));
    CREDO_FALSUM(filum_existit(nova));

    CREDO_GRADUS("vetus in novam, et ipsa manet");
    _implere(&data);
    s = possessiones_aperire(vetus, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(possessiones_servare(s, &data, (s64)M));
    CREDO_FALSUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)M));                     /* adhuc tenetur */
    possessiones_claudere(s);
    CREDO_VERUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)MM));
    CREDO_VERUM(filum_existit(vetus));
    s = possessiones_aperire(nova, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_VERUM(memcmp(&data, &lecta, magnitudo(data)) == ZEPHYRUM);

    CREDO_GRADUS("nova quae iam est numquam obruitur");
    data.peculium.nummi = IX;
    CREDO_VERUM(possessiones_servare(s, &data, (s64)MMM));
    possessiones_claudere(s);
    CREDO_FALSUM(possessiones_transferre(vetus, nova, c->piscina,
        (s64)MMM));
    s = possessiones_aperire(nova, c->piscina, &lecta, &status);
    CREDO_NECESSE(s != NIHIL);
    CREDO_AEQUALIS_S32(lecta.peculium.nummi, IX);
    possessiones_claudere(s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusatur", _sectio_recusatur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "transfertur", _sectio_transfertur, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("possessiones", SECTIONES);
}
