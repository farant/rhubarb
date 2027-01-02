/* probatio_ambulator_tactus.c - bullae in vitro ambulatoris: modi, loci,
 * quae absint, et digiti qui ad chartam eunt */
#include "latina.h"
#include "ambulator_tactus.h"
#include "credo.h"
#include <math.h>
#include <string.h>

#define LATA  932
#define ALTA  430

/* telephona transversa: 15 Pro Max, 13 Pro Max, SE */
hic_manens constans i32 SCHIRMI[][II] = {
    { 932, 430 }, { 926, 428 }, { 667, 375 }
};

interior b32
_bitus (
    i32 k,
    i32 index)
{
    redde (k & ((i32)I << index)) != ZEPHYRUM;
}

interior vacuum
_sectio_loci (
    CredoContextus* c)
{
    i32 s;
    i32 modus;

    (vacuum)c;
    per (s = ZEPHYRUM; s < III; s++)
    {
        per (modus = ZEPHYRUM; modus < AMBULATOR_TACTUS_MODI; modus++)
        {
            i32 numerus;
            i32 k;
            i32 j;
            constans ModeramenTactileBulla* b = ambulator_tactus_bullae(
                (AmbulatorTactusModus)modus, &numerus);

            CREDO_VERUM(numerus <= MODERAMEN_TACTILE_BULLAE);
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                f32 x;
                f32 y;

                moderamen_tactile_locus(&b[k], SCHIRMI[s][ZEPHYRUM],
                    SCHIRMI[s][I], &x, &y);
                CREDO_VERUM(x - b[k].radius - b[k].latus > 0.0f
                    && x + b[k].radius + b[k].latus
                        < (f32)SCHIRMI[s][ZEPHYRUM]
                    && y - b[k].radius > 0.0f
                    && y + b[k].radius < (f32)SCHIRMI[s][I]);
                per (j = k + I; j < numerus; j++)
                {
                    f32 jx;
                    f32 jy;
                    f32 dx;

                    /* eodem loco: numquam ambae adsunt (sectio status) */
                    si (b[j].x == b[k].x && b[j].y == b[k].y)
                    {
                        perge;
                    }
                    moderamen_tactile_locus(&b[j],
                        SCHIRMI[s][ZEPHYRUM], SCHIRMI[s][I], &jx, &jy);
                    dx = (f32)fabs((f64)(x - jx)) - b[k].latus
                        - b[j].latus;
                    dx = dx > 0.0f ? dx : 0.0f;
                    CREDO_VERUM(sqrt((f64)(dx * dx
                        + (y - jy) * (y - jy)))
                        >= (f64)(b[k].radius + b[j].radius));
                }
            }
        }
    }
}

/* index bullae huius tituli; numerus si nulla */
interior i32
_index (
    AmbulatorTactusModus modus,
      constans character* titulus)
{
    i32 numerus;
    i32 k;
    constans ModeramenTactileBulla* b = ambulator_tactus_bullae(modus,
        &numerus);

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (strcmp(b[k].titulus, titulus) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde numerus;
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
    AmbulatorTactusStatus s;
                      i32 l;

    (vacuum)c;
    memset(&s, ZEPHYRUM, magnitudo(s));
    CREDO_GRADUS("pedibus: salit, non ascendit; iuxta machinam contra");
    CREDO_VERUM(ambulator_tactus_modus(&s) == AMBULATOR_TACTUS_PEDIBUS);
    l = ambulator_tactus_latentes(&s);
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Jump")));
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Get on")));
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Map")));
    s.iuxta_aligerum  = VERUM;
    s.sine_charta     = VERUM;
    l = ambulator_tactus_latentes(&s);
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Jump")));
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Get on")));
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Map")));

    CREDO_GRADUS("emit et legit solum ubi res adest; merx lapidi praeit");
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Buy")));
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Read")));
    s.ad_lapidem = VERUM;
    l = ambulator_tactus_latentes(&s);
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Buy")));
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Read")));
    s.ad_mercem = VERUM;
    l = ambulator_tactus_latentes(&s);
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Buy")));
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Read")));

    CREDO_GRADUS("ferit solum ubi pugnatur, et merci lapidique cedit");
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Attack")));
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Weapon")));
    s.pugna = VERUM;
    l = ambulator_tactus_latentes(&s);
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Attack")));
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Weapon")));
    s.ad_mercem   = FALSUM;
    l = ambulator_tactus_latentes(&s);
    CREDO_VERUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Attack")));
    s.ad_lapidem  = FALSUM;
    l = ambulator_tactus_latentes(&s);
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS, "Attack")));
    CREDO_FALSUM(_bitus(l, _index(AMBULATOR_TACTUS_PEDIBUS,
        "Throw\ndrag aims")));

    CREDO_GRADUS("volans in solo tantum descendit");
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.volat = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s) == AMBULATOR_TACTUS_VOLAT);
    CREDO_VERUM(_bitus(ambulator_tactus_latentes(&s),
        _index(AMBULATOR_TACTUS_VOLAT, "Get off")));
    s.in_solo = VERUM;
    CREDO_VERUM(ambulator_tactus_latentes(&s) == ZEPHYRUM);

    CREDO_GRADUS("quod supra patet vincit, et baculus abest");
    s.charta = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s) == AMBULATOR_TACTUS_CHARTA);
    CREDO_VERUM(ambulator_tactus_latentes(&s)
        == MODERAMEN_TACTILE_BACULUS_LATET);
    s.rota = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s) == AMBULATOR_TACTUS_ROTA);

    CREDO_GRADUS("nox ad focum: una bulla, baculus abest");
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.castra = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s) == AMBULATOR_TACTUS_CASTRA);
    CREDO_VERUM(ambulator_tactus_latentes(&s)
        == MODERAMEN_TACTILE_BACULUS_LATET);

    CREDO_GRADUS("index personarum ceteris praeit");
    s.personae = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s)
        == AMBULATOR_TACTUS_PERSONAE);
    s.creatio = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s)
        == AMBULATOR_TACTUS_CREATIO);
    s.prima = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s)
        == AMBULATOR_TACTUS_CREATIO_PRIMA);
    s.creatio    = FALSUM;
    s.seponenda  = VERUM;
    CREDO_VERUM(ambulator_tactus_modus(&s)
        == AMBULATOR_TACTUS_SEPONENDA);
}

interior Eventus
_digitus (
    eventus_genus_t genus,
                s32 indicator,
                f32 x,
                f32 y)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                      = genus;
    e.datum.mus.x                = (s32)x;
    e.datum.mus.y                = (s32)y;
    e.datum.mus.indicator        = indicator;
    e.datum.mus.indicator_genus  = EVENTUS_INDICATOR_TACTUS;
    redde e;
}

interior b32
_tangere (
    AmbulatorTactus* t,
    eventus_genus_t  genus,
                s32  indicator,
 constans character* titulus)
{
    i32 numerus;
    f32 x;
    f32 y;
    Eventus e;

    moderamen_tactile_locus(&ambulator_tactus_bullae(t->modus,
        &numerus)[_index(t->modus, titulus)], LATA, ALTA, &x, &y);
    e = _digitus(genus, indicator, x, y);
    redde ambulator_tactus_eventum(t, &e, LATA, ALTA);
}

/* notitiae omnes exhaustae; lectio ultima */
interior ModeramenLectio
_lectio (
    AmbulatorTactus* t)
{
    ModeramenNotitia n;

    dum (ambulator_tactum_haurire(t, M, &n)) { }
    redde t->tactile.lectio;
}

/* notitia ultima ut ludus eam accipit (cursus additus) */
interior vacuum
_haurire (
     AmbulatorTactus* t,
    ModeramenNotitia* n)
{
    ModeramenNotitia proxima;

    dum (ambulator_tactum_haurire(t, M, &proxima))
    {
        *n = proxima;
    }
}

interior vacuum
_sectio_tenta (
    CredoContextus* c)
{
          AmbulatorTactus t;
    AmbulatorTactusStatus s;
                  Eventus e;
         ModeramenNotitia n;
                      i32 salit = (i32)I << MODERAMEN_BULLA_INFERA;
                      i32 currit
                          = (i32)I << MODERAMEN_BULLA_TRAHENS_DEXTER;

    (vacuum)c;
    memset(&t, ZEPHYRUM, magnitudo(t));
    memset(&s, ZEPHYRUM, magnitudo(s));
    moderamen_tactile_initiare(&t.tactile);

    CREDO_GRADUS("pedes tenti manent cum machina surgit");
    s.volat    = VERUM;
    s.in_solo  = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_DEPRESSUS, I, "Pedal\nhold"));
    CREDO_VERUM((_lectio(&t).bullae & salit) != ZEPHYRUM);
    s.in_solo = FALSUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM((_lectio(&t).bullae & salit) != ZEPHYRUM);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_LIBERATUS, I, "Pedal\nhold"));

    CREDO_GRADUS("currens iuxta machinam currere pergit");
    memset(&s, ZEPHYRUM, magnitudo(s));
    ambulator_tactum_modum_ponere(&t, &s);
    e = _digitus(EVENTUS_MUS_DEPRESSUS, II, 150.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    e = _digitus(EVENTUS_MUS_MOTUS, II, 172.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    _haurire(&t, &n);
    CREDO_VERUM(n.lectio.sinister_x > ZEPHYRUM);
    CREDO_VERUM((n.lectio.bullae & currit) == ZEPHYRUM);
    e = _digitus(EVENTUS_MUS_MOTUS, II, 200.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    _haurire(&t, &n);
    CREDO_VERUM((n.lectio.bullae & currit) != ZEPHYRUM);
    CREDO_VERUM(n.lectio.trahens_dexter == MODERAMEN_TRAHENS_MAXIMUS);
    s.iuxta_aligerum = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM(t.currit);
    e = _digitus(EVENTUS_MUS_MOTUS, II, 166.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    _haurire(&t, &n);
    CREDO_VERUM((n.lectio.bullae & currit) == ZEPHYRUM);

    CREDO_GRADUS("volans baculo toto inclinato non currit");
    s.volat = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    e = _digitus(EVENTUS_MUS_MOTUS, II, 210.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    _haurire(&t, &n);
    CREDO_VERUM(n.lectio.sinister_x > ZEPHYRUM);
    CREDO_VERUM((n.lectio.bullae & currit) == ZEPHYRUM);
    s.volat = FALSUM;
    e = _digitus(EVENTUS_MUS_LIBERATUS, II, 210.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));

    CREDO_GRADUS("telo prompto cursus trahentem dextrum non tenet");
    s.pugna = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    e = _digitus(EVENTUS_MUS_DEPRESSUS, II, 150.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    e = _digitus(EVENTUS_MUS_MOTUS, II, 200.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    _haurire(&t, &n);
    CREDO_VERUM((n.lectio.bullae & currit) != ZEPHYRUM);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_DEPRESSUS, IV,
        "Throw\ndrag aims"));
    _haurire(&t, &n);
    CREDO_VERUM(t.iacit);
    CREDO_VERUM((n.lectio.bullae ^ (n.lectio.bullae & currit))
        == ZEPHYRUM);
    s.promptum = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    _haurire(&t, &n);                  /* digitis quietis tamen nova */
    CREDO_VERUM((n.lectio.bullae & currit) == ZEPHYRUM);
    CREDO_VERUM(n.lectio.sinister_x > ZEPHYRUM);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_LIBERATUS, IV,
        "Throw\ndrag aims"));
    s.promptum = FALSUM;
    ambulator_tactum_modum_ponere(&t, &s);
    _haurire(&t, &n);
    CREDO_FALSUM(t.iacit);
    CREDO_VERUM((n.lectio.bullae & currit) != ZEPHYRUM);
    e = _digitus(EVENTUS_MUS_LIBERATUS, II, 200.0f, 300.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    s.pugna = FALSUM;

    CREDO_GRADUS("murum prehendens bullam saltus solvit");
    s.iuxta_aligerum = FALSUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_DEPRESSUS, III, "Jump"));
    CREDO_VERUM((_lectio(&t).bullae & salit) != ZEPHYRUM);
    s.scandit = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM((_lectio(&t).bullae & salit) == ZEPHYRUM);
}

/* tabella quae ictu aperitur omnia tenta putat: lectio vacua ante
 * digitum primum venire debet */
interior vacuum
_sectio_nova (
    CredoContextus* c)
{
          AmbulatorTactus t;
    AmbulatorTactusStatus s;
         ModeramenNotitia n;

    (vacuum)c;
    memset(&t, ZEPHYRUM, magnitudo(t));
    memset(&s, ZEPHYRUM, magnitudo(s));
    moderamen_tactile_initiare(&t.tactile);
    ambulator_tactum_modum_ponere(&t, &s);
    (vacuum)_lectio(&t);
    CREDO_FALSUM(ambulator_tactum_haurire(&t, M, &n));

    CREDO_GRADUS("moderamine vero aperta: vitrum tacet");
    s.quaestio = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_FALSUM(ambulator_tactum_haurire(&t, M, &n));

    CREDO_GRADUS("digito aperta: lectio vacua semel venit");
    s.quaestio = FALSUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_DEPRESSUS, I, "More"));
    (vacuum)_lectio(&t);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_LIBERATUS, I, "More"));
    (vacuum)_lectio(&t);
    s.quaestio = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM(ambulator_tactum_haurire(&t, M, &n));
    CREDO_VERUM(n.genus == MODERAMEN_NOTITIA_MUTATA);
    CREDO_VERUM(n.lectio.bullae == ZEPHYRUM);
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_FALSUM(ambulator_tactum_haurire(&t, M, &n));

    CREDO_GRADUS("moderamen verum post digitum cedere iubet");
    moderamen_tactile_cedere(&t.tactile);
    s.quaestio = FALSUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_FALSUM(ambulator_tactum_haurire(&t, M, &n));
}

interior vacuum
_sectio_charta (
    CredoContextus* c)
{
          AmbulatorTactus t;
    AmbulatorTactusStatus s;
                  Eventus e;
          ModeramenLectio l;

    (vacuum)c;
    memset(&t, ZEPHYRUM, magnitudo(t));
    memset(&s, ZEPHYRUM, magnitudo(s));
    moderamen_tactile_initiare(&t.tactile);
    s.charta = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);

    CREDO_GRADUS("digitus in charta ad chartam it, baculus tacet");
    e = _digitus(EVENTUS_MUS_DEPRESSUS, V, 200.0f, 200.0f);
    CREDO_FALSUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    e = _digitus(EVENTUS_MUS_MOTUS, V, 300.0f, 200.0f);
    CREDO_FALSUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    l = _lectio(&t);
    CREDO_VERUM(l.sinister_x == ZEPHYRUM && l.bullae == ZEPHYRUM);

    CREDO_GRADUS("bulla chartae moderaminis est");
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_DEPRESSUS, VI, "Close"));
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_LIBERATUS, VI, "Close"));
    l = _lectio(&t);
    e = _digitus(EVENTUS_MUS_LIBERATUS, V, 300.0f, 200.0f);
    CREDO_FALSUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));

    CREDO_GRADUS("sine charta digitus baculus est");
    s.charta = FALSUM;
    ambulator_tactum_modum_ponere(&t, &s);
    e = _digitus(EVENTUS_MUS_DEPRESSUS, VII, 200.0f, 200.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    e = _digitus(EVENTUS_MUS_MOTUS, VII, 280.0f, 200.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    CREDO_VERUM(_lectio(&t).sinister_x > ZEPHYRUM);
}

interior vacuum
_sectio_lapis (
    CredoContextus* c)
{
          AmbulatorTactus t;
    AmbulatorTactusStatus s;
                  Eventus e;
          ModeramenLectio l;

    (vacuum)c;
    memset(&t, ZEPHYRUM, magnitudo(t));
    memset(&s, ZEPHYRUM, magnitudo(s));
    moderamen_tactile_initiare(&t.tactile);
    s.ad_lapidem = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_DEPRESSUS, I, "Read"));
    l = _lectio(&t);
    CREDO_VERUM((l.bullae & ((i32)I << MODERAMEN_BULLA_SINISTRA))
        != ZEPHYRUM);

    CREDO_GRADUS("digitus qui aperuit lapidem non ducit");
    s.lapis = VERUM;
    ambulator_tactum_modum_ponere(&t, &s);
    CREDO_VERUM(t.modus == AMBULATOR_TACTUS_LAPIS);
    e = _digitus(EVENTUS_MUS_MOTUS, I, 400.0f, 200.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    e.genus = EVENTUS_MUS_LIBERATUS;
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));

    CREDO_GRADUS("digitus primus ducit, alter nihil facit");
    e = _digitus(EVENTUS_MUS_DEPRESSUS, II, 400.0f, 200.0f);
    CREDO_FALSUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    e = _digitus(EVENTUS_MUS_DEPRESSUS, III, 500.0f, 200.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    e = _digitus(EVENTUS_MUS_LIBERATUS, III, 500.0f, 200.0f);
    CREDO_VERUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));

    CREDO_GRADUS("super bullam tractus ducere pergit, bullam non premit");
    e = _digitus(EVENTUS_MUS_MOTUS, II, (f32)LATA - 72.0f,
        (f32)ALTA - 84.0f);
    CREDO_FALSUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    l = _lectio(&t);
    CREDO_VERUM(l.bullae == ZEPHYRUM && l.sinister_x == ZEPHYRUM);
    e.genus = EVENTUS_MUS_LIBERATUS;
    CREDO_FALSUM(ambulator_tactus_eventum(&t, &e, LATA, ALTA));
    CREDO_FALSUM(t.ducitur);

    CREDO_GRADUS("bulla moderaminis est, lapidem non ducit");
    CREDO_VERUM(_tangere(&t, EVENTUS_MUS_DEPRESSUS, IV, "Back"));
    CREDO_FALSUM(t.ducitur);
    l = _lectio(&t);
    CREDO_VERUM((l.bullae & ((i32)I << MODERAMEN_BULLA_DEXTRA))
        != ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "loci", _sectio_loci, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tenta", _sectio_tenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nova", _sectio_nova, NIHIL, NIHIL, NIHIL, NIHIL },
    { "charta", _sectio_charta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lapis", _sectio_lapis, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_tactus", SECTIONES);
}
