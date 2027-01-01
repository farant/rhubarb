/* probatio_charta_visus.c - manus chartae: mus, claves, moderamen
 * (charta_visus.h) sine machina: nihil pingitur */

#include "latina.h"
#include "charta_visus.h"
#include "credo.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

#define META_LATA  1920
#define META_ALTA  1080
#define LATUS      (1080.0f * 0.95f)

interior b32
_prope (
    f32 a,
    f32 b,
    f32 error)
{
    redde fabs((f64)(a - b)) <= (f64)error;
}

interior vacuum
_exspectare (
    ChartaVisus* v,
            s32  quadra)
{
    dum (quadra-- > ZEPHYRUM)
    {
        (vacuum)charta_visum_agere(v, NIHIL, XVI);
    }
}

interior vacuum
_clavis (
    ChartaVisus* v,
            b32  pressa,
       clavis_t  clavis,
            s32  runa)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus = pressa ? EVENTUS_CLAVIS_DEPRESSUS
        : EVENTUS_CLAVIS_LIBERATUS;
    e.datum.clavis.clavis  = clavis;
    e.datum.clavis.runa    = runa;
    charta_visus_eventum(v, &e);
}

interior vacuum
_mus (
        ChartaVisus* v,
    eventus_genus_t  genus,
                s32  x,
                s32  y)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus             = genus;
    e.datum.mus.x       = x;
    e.datum.mus.y       = y;
    e.datum.mus.botton  = MUS_SINISTER;
    charta_visus_eventum(v, &e);
}

interior vacuum
_rotula (
    ChartaVisus* v,
            s32  x,
            s32  y,
            s32  dy)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus               = EVENTUS_MUS_ROTULA;
    e.datum.rotula.x      = x;
    e.datum.rotula.y      = y;
    e.datum.rotula.dy     = dy;
    e.datum.rotula.genus  = EVENTUS_ROTULA_GRADATA;
    charta_visus_eventum(v, &e);
}

interior vacuum
_bullae (
    ChartaVisus* v,
            i32  bullae,
            s16  x)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus              = MODERAMEN_NOTITIA_MUTATA;
    n.lectio.bullae      = bullae;
    n.lectio.sinister_x  = x;
    charta_visus_notitia(v, &n);
}

/* patet, meta nota, magnitudo @scala */
interior b32
_parare (
    CredoContextus* c,
       ChartaVisus* v,
               f32  scala)
{
    b32 bona = charta_visum_ligare(v, c->piscina, NIHIL, NIHIL);

    charta_visum_pingere(v, NIHIL, META_LATA, META_ALTA);
    bona       = bona && charta_visum_aperire(v);
    v->scala   = scala;
    v->petita  = scala;
    _exspectare(v, XX);
    redde bona;
}

/* punctum chartae quod sub pixelo iacet */
interior f32
_sub_mure (
    constans ChartaVisus* v,
                     f32  x)
{
    redde v->medium_x + (x - (f32)META_LATA * 0.5f)
        / (LATUS * v->scala);
}

interior vacuum
_sectio_mus (
    CredoContextus* c)
{
    ChartaVisus v;
            f32 ante;
            s32 k;

    CREDO_NECESSE(_parare(c, &v, 4.0f));
    CREDO_VERUM(_prope(v.medium_x, 0.5f, 0.001f));

    /* trahitur: charta cum mure it */
    _mus(&v, EVENTUS_MUS_DEPRESSUS, 900, 500);
    _mus(&v, EVENTUS_MUS_MOTUS, 700, 600);
    _exspectare(&v, I);
    CREDO_VERUM(_prope(v.medium_x, 0.5f + 200.0f / (LATUS * 4.0f),
        0.0005f));
    CREDO_VERUM(_prope(v.medium_y, 0.5f - 100.0f / (LATUS * 4.0f),
        0.0005f));
    _mus(&v, EVENTUS_MUS_LIBERATUS, 700, 600);
    ante = v.medium_x;
    _mus(&v, EVENTUS_MUS_MOTUS, 100, 100);
    _exspectare(&v, I);
    CREDO_VERUM(_prope(v.medium_x, ante, 0.0001f));

    /* rotula: id quod sub mure est ibi manet */
    ante = _sub_mure(&v, 1300.0f);
    _rotula(&v, 1300, 500, XVI);
    _exspectare(&v, LX);
    CREDO_VERUM(_prope(v.scala, 4.0f * 1.246f, 0.02f));
    CREDO_VERUM(_prope(_sub_mure(&v, 1300.0f), ante, 0.001f));

    /* longius usque ad totam, non ultra; media iterum stat */
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        _rotula(&v, 1300, 500, -XVI);
        _exspectare(&v, V);
    }
    _exspectare(&v, LX);
    CREDO_VERUM(_prope(v.scala, 1.0f, 0.001f));
    CREDO_VERUM(_prope(v.medium_x, 0.5f, 0.001f));
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        _rotula(&v, 960, 540, XVI);
        _exspectare(&v, V);
    }
    _exspectare(&v, LX);
    CREDO_VERUM(_prope(v.scala, 9.0f, 0.001f));
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    ChartaVisus v;
            s32 k;

    CREDO_NECESSE(_parare(c, &v, 4.0f));
    _clavis(&v, VERUM, CLAVIS_IGNOTA, 'd');
    _exspectare(&v, X);
    _clavis(&v, FALSUM, CLAVIS_IGNOTA, 'd');
    CREDO_VERUM(v.medium_x > 0.52f);
    CREDO_VERUM(_prope(v.medium_y, 0.5f, 0.001f));
    _clavis(&v, VERUM, CLAVIS_SURSUM, ZEPHYRUM);
    _exspectare(&v, X);
    _clavis(&v, FALSUM, CLAVIS_SURSUM, ZEPHYRUM);
    CREDO_VERUM(v.medium_y < 0.48f);

    /* charta schirmum numquam relinquit */
    _clavis(&v, VERUM, CLAVIS_SINISTER, ZEPHYRUM);
    _exspectare(&v, M);
    _clavis(&v, FALSUM, CLAVIS_SINISTER, ZEPHYRUM);
    CREDO_VERUM(v.medium_x > 0.15f && v.medium_x < 0.26f);

    _clavis(&v, VERUM, CLAVIS_IGNOTA, '+');
    _exspectare(&v, XXX);
    _clavis(&v, FALSUM, CLAVIS_IGNOTA, '+');
    CREDO_VERUM(v.petita > 6.0f);
    _clavis(&v, VERUM, CLAVIS_IGNOTA, '-');
    _exspectare(&v, CC);
    _clavis(&v, FALSUM, CLAVIS_IGNOTA, '-');
    CREDO_VERUM(_prope(v.petita, 1.0f, 0.001f));

    /* M et Esc claudunt, spatium non */
    _clavis(&v, VERUM, CLAVIS_SPATIUM, ' ');
    _clavis(&v, FALSUM, CLAVIS_SPATIUM, ' ');
    _exspectare(&v, II);
    CREDO_VERUM(v.patet);
    per (k = ZEPHYRUM; k < II; k++)
    {
        clavis_t clavis  = k ? CLAVIS_EFFUGIUM : CLAVIS_IGNOTA;
             s32 runa    = k ? ZEPHYRUM : 'm';

        _clavis(&v, VERUM, clavis, runa);
        _exspectare(&v, I);
        CREDO_FALSUM(v.patet);
        _clavis(&v, FALSUM, clavis, runa);
        _exspectare(&v, XXX);
        CREDO_FALSUM(charta_visum_agere(&v, NIHIL, XVI));
        CREDO_VERUM(charta_visum_aperire(&v));
        _exspectare(&v, II);
        CREDO_VERUM(v.patet);
    }
}

interior vacuum
_digitus (
        ChartaVisus* v,
    eventus_genus_t  genus,
                s32  indicator,
                s32  x,
                s32  y)
{
    Eventus e;

    memset(&e, ZEPHYRUM, magnitudo(e));
    e.genus                      = genus;
    e.datum.mus.x                = x;
    e.datum.mus.y                = y;
    e.datum.mus.indicator        = indicator;
    e.datum.mus.indicator_genus  = EVENTUS_INDICATOR_TACTUS;
    charta_visus_eventum(v, &e);
}

interior vacuum
_sectio_digiti (
    CredoContextus* c)
{
    ChartaVisus v;
            f32 sub;

    CREDO_NECESSE(_parare(c, &v, 2.0f));
    CREDO_GRADUS("digitus unus trahit");
    sub = _sub_mure(&v, 900.0f);
    _digitus(&v, EVENTUS_MUS_DEPRESSUS, V, 900, 500);
    _digitus(&v, EVENTUS_MUS_MOTUS, V, 800, 500);
    CREDO_VERUM(_prope(_sub_mure(&v, 800.0f), sub, 0.0005f));
    CREDO_VERUM(v.per_digitum);

    CREDO_GRADUS("duo dupla distantia: magnitudo dupla, idem sub eis");
    _digitus(&v, EVENTUS_MUS_DEPRESSUS, VI, 1000, 500);
    sub = _sub_mure(&v, 900.0f);
    _digitus(&v, EVENTUS_MUS_MOTUS, V, 700, 500);
    _digitus(&v, EVENTUS_MUS_MOTUS, VI, 1100, 500);
    CREDO_VERUM(_prope(v.scala, 4.0f, 0.001f));
    CREDO_VERUM(_prope(_sub_mure(&v, 900.0f), sub, 0.0005f));
    _exspectare(&v, XXX);
    CREDO_VERUM(_prope(v.scala, 4.0f, 0.001f));

    CREDO_GRADUS("unus solutus: charta non salit");
    sub = _sub_mure(&v, 1100.0f);
    _digitus(&v, EVENTUS_MUS_LIBERATUS, V, 700, 500);
    _digitus(&v, EVENTUS_MUS_MOTUS, VI, 1050, 500);
    CREDO_VERUM(_prope(_sub_mure(&v, 1050.0f), sub, 0.0005f));
    _digitus(&v, EVENTUS_MUS_LIBERATUS, VI, 1050, 500);

    CREDO_GRADUS("digitus ignotus (bullae) nihil movet");
    sub = v.medium_x;
    _digitus(&v, EVENTUS_MUS_MOTUS, IX, 100, 100);
    CREDO_VERUM(v.medium_x == sub);
    charta_visum_solvere(&v);
}

interior vacuum
_sectio_moderamen (
    CredoContextus* c)
{
    ChartaVisus v;

    CREDO_NECESSE(_parare(c, &v, 4.0f));
    _bullae(&v, ZEPHYRUM, 32767);
    _exspectare(&v, X);
    _bullae(&v, ZEPHYRUM, ZEPHYRUM);
    CREDO_VERUM(v.medium_x > 0.52f);
    CREDO_VERUM(v.per_moderamen);
    _bullae(&v, (i32)I << MODERAMEN_BULLA_TRAHENS_DEXTER, ZEPHYRUM);
    _exspectare(&v, XXX);
    _bullae(&v, ZEPHYRUM, ZEPHYRUM);
    CREDO_VERUM(v.petita > 6.0f);
    _bullae(&v, (i32)I << MODERAMEN_BULLA_DEXTRA, ZEPHYRUM);
    _exspectare(&v, I);
    CREDO_FALSUM(v.patet);

    /* clausa nihil audit */
    _rotula(&v, 960, 540, XVI);
    CREDO_VERUM(v.petita > 6.0f && v.petita <= 9.0f);
    charta_visum_solvere(&v);
    charta_visum_solvere(&v);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "mus", _sectio_mus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "digiti", _sectio_digiti, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moderamen", _sectio_moderamen, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("charta_visus", SECTIONES);
}
