/* probatio_baculus_digiti.c - baculus natans sub digito uno */
#include "latina.h"
#include "baculus_digiti.h"
#include "credo.h"
#include <math.h>

interior b32
_prope (
    f32 a,
    f32 b)
{
    redde fabs((f64)(a - b)) < 0.01;
}

interior vacuum
_sectio_directio (
    CredoContextus* c)
{
    BaculusDigiti b;
              f32 x;
              f32 y;

    (vacuum)c;
    baculus_digiti_initiare(&b);
    baculus_digiti_legere(&b, &x, &y);
    CREDO_GRADUS("sine digito nihil");
    CREDO_VERUM(_prope(x, 0.0f) && _prope(y, 0.0f));
    CREDO_VERUM(baculus_digiti_deprimere(&b, I, 400.0f, 300.0f, M));
    baculus_digiti_legere(&b, &x, &y);
    CREDO_GRADUS("ubi tangit, ibi medium");
    CREDO_VERUM(_prope(x, 0.0f) && _prope(y, 0.0f));
    baculus_digiti_movere(&b, I, 403.0f, 300.0f);
    baculus_digiti_legere(&b, &x, &y);
    CREDO_GRADUS("tremor nihil movet");
    CREDO_VERUM(_prope(x, 0.0f) && _prope(y, 0.0f));
    baculus_digiti_movere(&b, I, 428.5f, 300.0f);
    baculus_digiti_legere(&b, &x, &y);
    CREDO_GRADUS("dimidium dimidium dat");
    CREDO_VERUM(_prope(x, 0.5f) && _prope(y, 0.0f));
    baculus_digiti_movere(&b, I, 400.0f, 300.0f
        + BACULUS_DIGITI_RADIUS);
    baculus_digiti_legere(&b, &x, &y);
    CREDO_GRADUS("deorsum plene");
    CREDO_VERUM(_prope(x, 0.0f) && _prope(y, 1.0f));
}

interior vacuum
_sectio_sequitur (
    CredoContextus* c)
{
    BaculusDigiti b;
              f32 x;
              f32 y;

    (vacuum)c;
    baculus_digiti_initiare(&b);
    (vacuum)baculus_digiti_deprimere(&b, II, 100.0f, 100.0f, M);
    baculus_digiti_movere(&b, II, 500.0f, 100.0f);
    baculus_digiti_legere(&b, &x, &y);
    CREDO_GRADUS("ultra radium vis non crescit");
    CREDO_VERUM(_prope(x, 1.0f) && _prope(y, 0.0f));
    baculus_digiti_movere(&b, II,
        500.0f - 2.0f * BACULUS_DIGITI_RADIUS, 100.0f);
    baculus_digiti_legere(&b, &x, &y);
    CREDO_GRADUS("medium secutum est: reditus brevis vertit");
    CREDO_VERUM(_prope(x, -1.0f) && _prope(y, 0.0f));
    CREDO_GRADUS("digitus alienus nec movet nec solvit nec capit");
    CREDO_FALSUM(baculus_digiti_deprimere(&b, I, 0.0f, 0.0f, M));
    baculus_digiti_movere(&b, I, 900.0f, 900.0f);
    CREDO_FALSUM(baculus_digiti_solvere(&b, I, 900.0f, 900.0f, M));
    baculus_digiti_legere(&b, &x, &y);
    CREDO_VERUM(_prope(x, -1.0f) && _prope(y, 0.0f));
}

interior vacuum
_sectio_pulsus (
    CredoContextus* c)
{
    BaculusDigiti b;
              f32 x;
              f32 y;

    (vacuum)c;
    baculus_digiti_initiare(&b);
    (vacuum)baculus_digiti_deprimere(&b, I, 50.0f, 50.0f, M);
    CREDO_GRADUS("brevis et quietus: pulsus");
    CREDO_VERUM(baculus_digiti_solvere(&b, I, 54.0f, 50.0f,
        (s64)(M + C)));
    baculus_digiti_legere(&b, &x, &y);
    CREDO_VERUM(_prope(x, 0.0f) && _prope(y, 0.0f));
    (vacuum)baculus_digiti_deprimere(&b, I, 50.0f, 50.0f, M);
    CREDO_GRADUS("longus non est pulsus");
    CREDO_FALSUM(baculus_digiti_solvere(&b, I, 50.0f, 50.0f,
        (s64)(M + D)));
    (vacuum)baculus_digiti_deprimere(&b, I, 50.0f, 50.0f, M);
    baculus_digiti_movere(&b, I, 90.0f, 50.0f);
    CREDO_GRADUS("tractus et reditus non est pulsus");
    CREDO_FALSUM(baculus_digiti_solvere(&b, I, 50.0f, 50.0f,
        (s64)(M + C)));
    (vacuum)baculus_digiti_deprimere(&b, I, 50.0f, 50.0f, M);
    CREDO_GRADUS("abruptus (-1, -1) non est pulsus");
    CREDO_FALSUM(baculus_digiti_solvere(&b, I, -1.0f, -1.0f,
        (s64)(M + C)));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "directio", _sectio_directio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sequitur", _sectio_sequitur, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pulsus", _sectio_pulsus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("baculus_digiti", SECTIONES);
}
