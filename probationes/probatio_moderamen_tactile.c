/* probatio_moderamen_tactile.c - digiti in vitro ut moderamen verum */
#include "latina.h"
#include "credo.h"
#include "ligamina.h"
#include "moderamen_tactile.h"
#include <math.h>
#include <string.h>

#define LATITUDO  956
#define ALTITUDO  440

enum { ACTIO_ICTUS = ZEPHYRUM, ACTIO_IACTUS, ACTIONUM };

hic_manens constans ModeramenTactileBulla BULLAE[] = {
    { "Attack", MODERAMEN_BULLA_SINISTRA, FALSUM,
      TACTILE_ANCORA_DEXTRA, -118.0f, -102.0f, 46.0f, 0.0f, ZEPHYRUM },
    { "Throw", MODERAMEN_BULLA_TRAHENS_DEXTER, VERUM,
      TACTILE_ANCORA_DEXTRA, -114.0f, -202.0f, 33.0f, 0.0f, ZEPHYRUM },
    { "Skills", MODERAMEN_BULLA_BACULUS_DEXTER, FALSUM,
      TACTILE_ANCORA_MEDIA, 0.0f, 26.0f, 14.0f, 20.0f, ZEPHYRUM }
};

hic_manens constans Ligamen TABULA[] = {
    { ACTIO_ICTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_IACTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_TRAHENS_DEXTER }
};

interior b32
_tangere (
     ModeramenTactile* m,
             Ligamina* l,
      eventus_genus_t  genus,
                  s32  indicator,
              integer  x,
              integer  y,
                  s64  tempus)
{
             Eventus e;
    ModeramenNotitia n;
                 b32 digiti;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                      = genus;
    e.tempus                     = tempus;
    e.datum.mus.x                = x;
    e.datum.mus.y                = y;
    e.datum.mus.indicator        = indicator;
    e.datum.mus.indicator_genus  = EVENTUS_INDICATOR_TACTUS;
    digiti = moderamen_tactile_eventum_accipere(m, &e, LATITUDO,
        ALTITUDO);
    dum (moderamen_tactile_haurire(m, tempus, &n))
    {
        ligamina_notitiam_accipere(l, &n);
    }
    redde digiti;
}

interior vacuum
_tempus_ire (
    ModeramenTactile* m,
            Ligamina* l,
                 s64  tempus)
{
    ModeramenNotitia n;

    dum (moderamen_tactile_haurire(m, tempus, &n))
    {
        ligamina_notitiam_accipere(l, &n);
    }
}

interior vacuum
_parare (
    ModeramenTactile* m,
            Ligamina* l)
{
    moderamen_tactile_initiare(m);
    moderamen_tactile_bullas_ponere(m, BULLAE, III, ZEPHYRUM);
    (vacuum)ligamina_initiare(l, TABULA, II, ACTIONUM);
}

interior vacuum
_sectio_bullae (
    CredoContextus* c)
{
    hic_manens ModeramenTactile m;
    hic_manens         Ligamina l;
                        Eventus e;

    (vacuum)c;
    _parare(&m, &l);
    CREDO_GRADUS("bulla prima statim valet, duo digiti simul");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 838, 338, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, II, 200, 300, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, II, 252, 300, M);
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_ICTUS));
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_ICTUS));
    CREDO_VERUM(ligamina_baculus(&l).dextrorsum > 0.99f);
    CREDO_GRADUS("digitus bullam relinquens eam tenet donec tollitur");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, I, 700, 100, M);
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_ICTUS));
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 700, 100, M);
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_ICTUS));
    CREDO_VERUM(ligamina_baculus(&l).dextrorsum > 0.99f);
    CREDO_GRADUS("bulla latens nihil agit");
    moderamen_tactile_bullas_ponere(&m, BULLAE, III, I);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 838, 338, M);
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_ICTUS));
    CREDO_GRADUS("mus verus digitus non est");
    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus = EVENTUS_MUS_DEPRESSUS;
    CREDO_FALSUM(moderamen_tactile_eventum_accipere(&m, &e, LATITUDO,
        ALTITUDO));
}

interior vacuum
_sectio_baculus (
    CredoContextus* c)
{
    hic_manens ModeramenTactile m;
    hic_manens         Ligamina l;

    (vacuum)c;
    _parare(&m, &l);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 200, 300, M);
    /* dimidia via inter zonam digiti (5) et radium (52) */
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, I, 200, 271, M);
    CREDO_GRADUS("zona mortua semel: dimidium dimidium dat");
    CREDO_VERUM(fabs((f64)(ligamina_baculus(&l).sursum
        - (29.0f - 5.0f) / 47.0f)) < 0.005);
    CREDO_GRADUS("in parte dextra baculus non nascitur");
    moderamen_tactile_liberare(&m);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 600, 300, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, I, 660, 300, M);
    CREDO_VERUM(ligamina_baculus(&l).dextrorsum < 0.001f);
}

interior vacuum
_sectio_ictus (
    CredoContextus* c)
{
    hic_manens ModeramenTactile m;
    hic_manens         Ligamina l;
                            f32 x;
                            f32 y;

    (vacuum)c;
    _parare(&m, &l);
    CREDO_GRADUS("ictus extra bullas semel legitur, utraque parte");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 600, 200, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 601, 200,
        M + C);
    CREDO_VERUM(moderamen_tactile_ictum(&m, &x, &y));
    CREDO_VERUM(x == 601.0f && y == 200.0f);
    CREDO_FALSUM(moderamen_tactile_ictum(&m, &x, &y));
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 100, 200, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 100, 200,
        M + C);
    CREDO_VERUM(moderamen_tactile_ictum(&m, &x, &y));
    CREDO_GRADUS("qui ad dextram trahit volvit et ictum non facit");
    {
        f32 ab_x;
        f32 ab_y;

        (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 600, 200, M);
        (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, I, 600, 205, M);
        CREDO_FALSUM(moderamen_tactile_tractum(&m, &ab_x, &ab_y, &x,
            &y));
        (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, I, 600, 140, M);
        CREDO_VERUM(moderamen_tactile_tractum(&m, &ab_x, &ab_y, &x,
            &y));
        CREDO_VERUM(ab_y == 200.0f && y == 140.0f && ab_x == 600.0f);
        (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 600, 140,
            M + C);
        CREDO_FALSUM(moderamen_tactile_tractum(&m, &ab_x, &ab_y, &x,
            &y));
        CREDO_FALSUM(moderamen_tactile_ictum(&m, &x, &y));
    }
    CREDO_GRADUS("tractus et bulla ictus non sunt");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 100, 200, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, I, 160, 200, M + X);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 160, 200,
        M + C);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 838, 338, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 838, 338,
        M + C);
    CREDO_FALSUM(moderamen_tactile_ictum(&m, &x, &y));
    CREDO_GRADUS("digitus ante tabulam novam positus nihil tangit");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 100, 200, M);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, II, 600, 200, M);
    moderamen_tactile_bullas_ponere(&m, NIHIL, ZEPHYRUM, ZEPHYRUM);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, II, 600, 200,
        M + L);
    CREDO_FALSUM(moderamen_tactile_ictum(&m, &x, &y));
    CREDO_GRADUS("pollex in baculo manet, alius digitus iuxta tangit");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, II, 120, 180,
        M + LX);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, II, 120, 180,
        M + C);
    CREDO_VERUM(moderamen_tactile_ictum(&m, &x, &y));
    CREDO_VERUM(x == 120.0f && y == 180.0f);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 100, 200,
        M + CX);
    CREDO_FALSUM(moderamen_tactile_ictum(&m, &x, &y));
}

interior vacuum
_sectio_intendens (
    CredoContextus* c)
{
    hic_manens ModeramenTactile m;
    hic_manens         Ligamina l;
              ModeramenIntentum i;

    (vacuum)c;
    _parare(&m, &l);
    CREDO_GRADUS("ictus brevis: pressa et soluta, sine directione");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 842, 238, M);
    CREDO_FALSUM(ligamina_ictum(&l, ACTIO_IACTUS));
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 843, 238,
        M + C);
    CREDO_VERUM(ligamina_ictum(&l, ACTIO_IACTUS));
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_IACTUS));
    i = moderamen_lusor_intentum_dexter(&l.lusor);
    CREDO_VERUM(i.dextrorsum == 0.0f && i.sursum == 0.0f);
    CREDO_GRADUS("tracta: tenetur et petit");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 842, 238, MM);
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_MOTUS, I, 790, 238, MM + X);
    i = moderamen_lusor_intentum_dexter(&l.lusor);
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_IACTUS));
    CREDO_VERUM(i.dextrorsum < -0.99f);
    CREDO_GRADUS("soluta: bulla libera, directio paulum manet");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_LIBERATUS, I, 790, 238,
        MM + D);
    i = moderamen_lusor_intentum_dexter(&l.lusor);
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_IACTUS));
    CREDO_VERUM(i.dextrorsum < -0.99f);
    _tempus_ire(&m, &l, MM + D + CC);
    i = moderamen_lusor_intentum_dexter(&l.lusor);
    CREDO_VERUM(i.dextrorsum == 0.0f);
    CREDO_GRADUS("diu tenta sine tractu quoque tenetur");
    (vacuum)_tangere(&m, &l, EVENTUS_MUS_DEPRESSUS, I, 842, 238, MMM);
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_IACTUS));
    _tempus_ire(&m, &l, MMM + CCC);
    CREDO_VERUM(ligamina_tenta(&l, ACTIO_IACTUS));
    CREDO_GRADUS("tabula mutata eam liberat");
    moderamen_tactile_bullas_ponere(&m, BULLAE, I, ZEPHYRUM);
    _tempus_ire(&m, &l, MMM + CCCX);
    CREDO_FALSUM(ligamina_tenta(&l, ACTIO_IACTUS));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "bullae", _sectio_bullae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "baculus", _sectio_baculus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ictus", _sectio_ictus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "intendens", _sectio_intendens, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_tactile", SECTIONES);
}
