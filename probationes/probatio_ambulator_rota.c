/* probatio_ambulator_rota.c - rota iussorum et quaestio castrorum per
 * mures et claves, eventibus fictis: idem iter ac ludi vera */
#include "latina.h"
#include "ambulator_pernox.h"
#include "ambulator_rota.h"
#include "credo.h"
#include <string.h>

#define IUSSA  VI

interior Eventus
_clavis (
    eventus_genus_t genus,
                s32 clavis,
                s32 runa)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                = genus;
    e.datum.clavis.clavis  = (clavis_t)clavis;
    e.datum.clavis.runa    = runa;
    redde e;
}

interior Eventus
_mus (
    eventus_genus_t genus,
                s32 x,
                s32 y)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus        = genus;
    e.datum.mus.x  = x;
    e.datum.mus.y  = y;
    redde e;
}

interior vacuum
_rotam_aperire (
    CredoContextus* c,
     AmbulatorRota* a)
{
    hic_manens constans character* constans ICON[XVI] = {
        "................", "................", "................",
        "................", "................", "................",
        "................", "................", "................",
        "................", "................", "................",
        "................", "................", "................",
        "................"
    };
    i32 k;

    (vacuum)c;
    rota_vacare(&a->rota);
    per (k = ZEPHYRUM; k < IUSSA; k++)
    {
        CREDO_NECESSE(rota_addere(&a->rota, "iussum", ICON, NIHIL,
            (s32)(X + k)));
    }
    CREDO_NECESSE(ambulator_rotam_aperire(a, FALSUM));
    /* Tab nondum soluta: diu tenetur */
    (vacuum)ambulator_rotam_agere(a, M);
}

interior vacuum
_sectio_mus (
    CredoContextus* c)
{
    AmbulatorRota* a = (AmbulatorRota*)piscina_allocare(c->piscina,
        magnitudo(AmbulatorRota));
          Eventus e;

    memset(a, ZEPHYRUM, magnitudo(*a));
    CREDO_NECESSE(ambulator_rotam_creare(a, c->piscina));

    CREDO_GRADUS("Tab tenta, mus sursum mota, Tab soluta: primum");
    _rotam_aperire(c, a);
    e = _mus(EVENTUS_MUS_MOTUS, CD, CCC);
    ambulator_rotam_clavis(a, &e);
    e = _mus(EVENTUS_MUS_MOTUS, CD, CC);
    ambulator_rotam_clavis(a, &e);
    e = _clavis(EVENTUS_CLAVIS_LIBERATUS, CLAVIS_TABULA, ZEPHYRUM);
    ambulator_rotam_clavis(a, &e);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == X);
    CREDO_FALSUM(rota_patet(&a->rota));

    CREDO_GRADUS("mus deorsum mota et pressa: quartum, semel");
    _rotam_aperire(c, a);
    e = _mus(EVENTUS_MUS_MOTUS, CD, CC);
    ambulator_rotam_clavis(a, &e);
    e = _mus(EVENTUS_MUS_MOTUS, CD, CCC);
    ambulator_rotam_clavis(a, &e);
    e = _mus(EVENTUS_MUS_DEPRESSUS, CD, CCC);
    ambulator_rotam_clavis(a, &e);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == X + III);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == ROTA_NULLA);
}

interior vacuum
_sectio_digitus (
    CredoContextus* c)
{
    AmbulatorRota* a = (AmbulatorRota*)piscina_allocare(c->piscina,
        magnitudo(AmbulatorRota));

    memset(a, ZEPHYRUM, magnitudo(*a));
    CREDO_NECESSE(ambulator_rotam_creare(a, c->piscina));

    CREDO_GRADUS("sectio summa tacta: primum, semel");
    _rotam_aperire(c, a);
    ambulator_rotam_tangere(a, 160, 34);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == X);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == ROTA_NULLA);
    CREDO_FALSUM(rota_patet(&a->rota));

    CREDO_GRADUS("imum paulo extra orbem: oppositum");
    _rotam_aperire(c, a);
    ambulator_rotam_tangere(a, 160, 84 + 80);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == X + IUSSA / II);

    CREDO_GRADUS("medium et angulus: clauditur, nihil fit");
    _rotam_aperire(c, a);
    ambulator_rotam_tangere(a, 160, 84);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == ROTA_NULLA);
    CREDO_FALSUM(rota_patet(&a->rota));
    _rotam_aperire(c, a);
    ambulator_rotam_tangere(a, V, V);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == ROTA_NULLA);
    CREDO_FALSUM(rota_patet(&a->rota));
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    AmbulatorRota* a = (AmbulatorRota*)piscina_allocare(c->piscina,
        magnitudo(AmbulatorRota));
          Eventus e;

    memset(a, ZEPHYRUM, magnitudo(*a));
    CREDO_NECESSE(ambulator_rotam_creare(a, c->piscina));

    CREDO_GRADUS("sagitta deorsum, deinde Reditus: quartum");
    _rotam_aperire(c, a);
    e = _clavis(EVENTUS_CLAVIS_DEPRESSUS, CLAVIS_DEORSUM, ZEPHYRUM);
    ambulator_rotam_clavis(a, &e);
    e = _clavis(EVENTUS_CLAVIS_DEPRESSUS, CLAVIS_REDITUS, ZEPHYRUM);
    ambulator_rotam_clavis(a, &e);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == X + III);

    CREDO_GRADUS("numerus II: secundum statim");
    _rotam_aperire(c, a);
    e = _clavis(EVENTUS_CLAVIS_DEPRESSUS, '2', '2');
    ambulator_rotam_clavis(a, &e);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == X + I);

    CREDO_GRADUS("Esc claudit, nihil agit");
    _rotam_aperire(c, a);
    e = _clavis(EVENTUS_CLAVIS_DEPRESSUS, CLAVIS_SURSUM, ZEPHYRUM);
    ambulator_rotam_clavis(a, &e);
    e = _clavis(EVENTUS_CLAVIS_DEPRESSUS, CLAVIS_EFFUGIUM, ZEPHYRUM);
    ambulator_rotam_clavis(a, &e);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == ROTA_NULLA);
    CREDO_FALSUM(rota_patet(&a->rota));

    CREDO_GRADUS("numerus extra iussa nihil agit, rota manet");
    _rotam_aperire(c, a);
    e = _clavis(EVENTUS_CLAVIS_DEPRESSUS, '8', '8');
    ambulator_rotam_clavis(a, &e);
    CREDO_VERUM(ambulator_rotam_agere(a, XVI) == ROTA_NULLA);
    CREDO_VERUM(rota_patet(&a->rota));
}

interior vacuum
_sectio_quaestio (
    CredoContextus* c)
{
    AmbulatorPernox* a = (AmbulatorPernox*)piscina_allocare(c->piscina,
        magnitudo(AmbulatorPernox));
            Eventus e;

    memset(a, ZEPHYRUM, magnitudo(*a));
    CREDO_NECESSE(ambulator_pernoctem_creare(a, c->piscina));

    CREDO_GRADUS("mus dextrorsum: Non; pressa: quaestio abit");
    ambulator_pernoctem_rogare(a, FALSUM);
    e = _mus(EVENTUS_MUS_MOTUS, CCC, C);
    ambulator_pernoctem_clavis(a, &e);
    e = _mus(EVENTUS_MUS_MOTUS, CCCL, C);
    ambulator_pernoctem_clavis(a, &e);
    e = _mus(EVENTUS_MUS_DEPRESSUS, CCCL, C);
    ambulator_pernoctem_clavis(a, &e);
    (vacuum)ambulator_pernoctem_agere(a, 20.0f, XVI);
    CREDO_FALSUM(ambulator_pernox_tenet(a));

    CREDO_GRADUS("mus dextrorsum et retro: Ita; nox incipit");
    ambulator_pernoctem_rogare(a, FALSUM);
    e = _mus(EVENTUS_MUS_MOTUS, CCC, C);
    ambulator_pernoctem_clavis(a, &e);
    e = _mus(EVENTUS_MUS_MOTUS, CCCL, C);
    ambulator_pernoctem_clavis(a, &e);
    e = _mus(EVENTUS_MUS_MOTUS, CCC, C);
    ambulator_pernoctem_clavis(a, &e);
    e = _mus(EVENTUS_MUS_DEPRESSUS, CCC, C);
    ambulator_pernoctem_clavis(a, &e);
    (vacuum)ambulator_pernoctem_agere(a, 20.0f, XVI);
    CREDO_VERUM(ambulator_pernox_tenet(a));
    CREDO_VERUM(a->pernox.status != PERNOX_ROGAT);

    CREDO_GRADUS("littera n: quaestio abit");
    a->pernox.status = PERNOX_ABEST;
    ambulator_pernoctem_rogare(a, FALSUM);
    e = _clavis(EVENTUS_CLAVIS_DEPRESSUS, 'n', 'n');
    ambulator_pernoctem_clavis(a, &e);
    (vacuum)ambulator_pernoctem_agere(a, 20.0f, XVI);
    CREDO_FALSUM(ambulator_pernox_tenet(a));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mus", _sectio_mus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "digitus", _sectio_digitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quaestio", _sectio_quaestio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_rota", SECTIONES);
}
