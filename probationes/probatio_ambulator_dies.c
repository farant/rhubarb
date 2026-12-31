/* probatio_ambulator_dies.c - dies personae in lineam et reditum */

#include "latina.h"
#include "ambulator_dies.h"
#include "constitutio.h"
#include "credo.h"
#include "possessiones.h"
#include <string.h>

interior PossessionesTempus
_scriptum (
    f32 hora,
    i32 tempus_anni,
    i32 dies_acti)
{
    PossessionesTempus t;
         AmbulatorDies d;

    memset(&t, ZEPHYRUM, magnitudo(t));
    d.hora         = hora;
    d.tempus_anni  = tempus_anni;
    d.dies_acti    = dies_acti;
    ambulator_diem_scribere(&t, &d);
    redde t;
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    PossessionesTempus t;
    PossessionesTempus iterum;
         AmbulatorDies d;
                   i32 k;

    (vacuum)c;
    CREDO_GRADUS("nihil servatum: dies initii vocantis manet");
    memset(&t, ZEPHYRUM, magnitudo(t));
    d.hora         = 11.0f;
    d.tempus_anni  = I;
    d.dies_acti    = ZEPHYRUM;
    CREDO_FALSUM(ambulator_diem_legere(&t, &d));
    CREDO_VERUM(d.hora == 11.0f);
    CREDO_AEQUALIS_I32(d.tempus_anni, I);

    CREDO_GRADUS("tempus anni et dies redeunt");
    t = _scriptum(17.5f, III, II);
    CREDO_VERUM(ambulator_diem_legere(&t, &d));
    CREDO_VERUM(d.hora >= 17.5f && d.hora < 17.52f);
    CREDO_AEQUALIS_I32(d.tempus_anni, III);
    CREDO_AEQUALIS_I32(d.dies_acti, II);

    CREDO_GRADUS("minuta quaeque lecta et scripta eadem manet");
    per (k = ZEPHYRUM; k < POSSESSIONES_DIEI_MINUTAE; k++)
    {
        t.minuta = (s32)k;
        (vacuum)ambulator_diem_legere(&t, &d);
        iterum = _scriptum(d.hora, d.tempus_anni, d.dies_acti);
        CREDO_NECESSE(memcmp(&t, &iterum, magnitudo(t)) == ZEPHYRUM);
        CREDO_NECESSE(d.hora >= 0.0f && d.hora < 24.0f);
    }
}

interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    PossessionesTempus t;
         AmbulatorDies d;

    (vacuum)c;
    CREDO_GRADUS("ante horam quintam relicta ante eam redit");
    t = _scriptum(4.9999f, I, ZEPHYRUM);
    CREDO_AEQUALIS_S32(t.minuta, 299);
    (vacuum)ambulator_diem_legere(&t, &d);
    CREDO_VERUM(d.hora < 5.0f);

    CREDO_GRADUS("post eam relicta post eam redit");
    t = _scriptum(5.0f, I, ZEPHYRUM);
    (vacuum)ambulator_diem_legere(&t, &d);
    CREDO_VERUM(d.hora >= 5.0f);

    CREDO_GRADUS("quod plagula recusaret non scribitur");
    t = _scriptum(24.0f, V, POSSESSIONES_DIES_MAXIMI + I);
    CREDO_AEQUALIS_S32(t.minuta, 1439);
    CREDO_AEQUALIS_S32(t.anni, I);
    CREDO_AEQUALIS_S32(t.dies, (s32)POSSESSIONES_DIES_MAXIMI);
    t = _scriptum(-1.0f, ZEPHYRUM, ZEPHYRUM);
    CREDO_AEQUALIS_S32(t.minuta, ZEPHYRUM);
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
         Constitutio* tabula = constitutio_creare(c->piscina);
    ConstitutioCausa  causa;
  AmbulatorDiesMores  m = ambulator_dies_mores_ordinarii();

    CREDO_NECESSE(tabula != NIHIL);
    CREDO_VERUM(ambulator_dies_constitutio_instituere(tabula, &m,
        &causa));
    CREDO_AEQUALIS_S32((s32)constitutio_numerus(tabula,
        constitutio_ansa(tabula, "dies.secundae", CONSTITUTIO_NUMERUS,
            NIHIL)), m.secundae);
    CREDO_AEQUALIS_S32((s32)constitutio_numerus(tabula,
        constitutio_ansa(tabula, "dies.tempori", CONSTITUTIO_NUMERUS,
            NIHIL)), m.tempori);
    CREDO_VERUM(m.secundae > ZEPHYRUM && m.tempori > ZEPHYRUM);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_dies", SECTIONES);
}
