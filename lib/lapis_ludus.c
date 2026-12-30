/* lapis_ludus.c - vide lapis_ludus.h */

#include "lapis_ludus.h"
#include <math.h>
#include <string.h>

#define SCINTILLAE_CELERITAS  88.0f   /* unitates per secundam */
#define SCINTILLAE_MORA       26.0f   /* via inter tractus */
#define SCINTILLAE_PRIMA      (-40.0f)    /* post nudationem */
#define OTIUM_LONGUM          4.5f
#define CASUUM_CELERITAS      110.0f  /* ictus per secundam */
#define TOTA_FACIES           160.0f
#define ICTUS_BREVIS          0.28f   /* secundae */
#define ICTUS_PROPE           9.0f    /* unitates */
#define EVANESCENDI_PASSUS    0.03f
#define EVANESCENDI_PARS      196u
#define EVANESCENDI_GRADUS    0.10f
#define CORRECTIO             0.5f    /* tractus perfectus: 0 manus ..
                                       * 1 via vera */
#define BACULI_CELERITAS      105.0f
#define MARGO                 5.0f

interior vacuum
_nuntiare (
           LapisLudus* l,
    LapisEventusGenus  genus,
                  f32  x,
                  f32  y,
                  f32  vis,
                  i32  index)
{
    LapisEventus* e;

    si (l->eventuum >= LAPIS_EVENTUS_MAXIMI)
    {
        redde;
    }
    e         = &l->eventus[l->eventuum++];
    e->genus  = genus;
    e->x      = x;
    e->y      = y;
    e->vis    = vis;
    e->index  = index;
}

interior vacuum
_gradum_ponere (
     LapisLudus* l,
    LapisGradus  gradus)
{
    l->gradus              = gradus;
    l->tempus              = 0.0f;
    l->otium               = 0.0f;
    l->scintilla           = FALSUM;
    l->scintillae_tractus  = ZEPHYRUM;
    l->scintillae_via      = SCINTILLAE_PRIMA;
    l->tersit              = FALSUM;
}

b32
lapis_ludum_incipere (
     LapisLudus* l,
    LapisFacies* facies,
            i32  runa)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->facies    = facies;
    l->littera   = ductus_invenire(runa);
    l->baculi_x  = 54.0f;
    l->baculi_y  = 54.0f;
    l->sors      = runa;
    si (!l->littera)
    {
        redde FALSUM;
    }
    scalprum_litteram(&l->scalprum, l->littera, NIHIL);
    lapis_faciei_litteram(facies, l->littera);
    _gradum_ponere(l, LAPIS_MUSCUS);
    redde VERUM;
}

b32
lapis_ludum_exercere (
     LapisLudus* l,
    LapisFacies* facies,
            i32  runa)
{
    si (!lapis_ludum_incipere(l, facies, runa))
    {
        redde FALSUM;
    }
    lapis_faciei_muscum_tollere(facies);
    _gradum_ponere(l, LAPIS_DUCITUR);
    redde VERUM;
}

interior vacuum
_tergere (
    LapisLudus* l,
           f32  ax,
           f32  ay,
           f32  bx,
           f32  by)
{
    f32 ablatum = lapis_faciem_tergere(l->facies, ax, ay, bx, by,
        LAPIS_LUDI_RADIUS);

    si (ablatum > 0.02f)
    {
        _nuntiare(l, LAPIS_EVENTUS_TERSIT, bx, by, ablatum, ZEPHYRUM);
    }
}

/* incisa nova in faciem */
interior vacuum
_sulcum_sequi (
    LapisLudus* l)
{
    constans Scalprum* s = &l->scalprum;
                  i32  prior = l->picta;

    dum (l->picta < s->incisorum)
    {
        constans ScalprumPunctum* b = &s->incisa[l->picta];
        constans ScalprumPunctum* a = l->picta > ZEPHYRUM ? b - I : b;

        lapis_faciem_incidere(l->facies, a->x, a->y, b->x, b->y);
        l->picta++;
    }
    si (l->picta > prior && prior > ZEPHYRUM)
    {
        constans ScalprumPunctum* b = &s->incisa[l->picta - I];

        _nuntiare(l, LAPIS_EVENTUS_INCIDIT, b->x, b->y, b->via
            - s->incisa[prior - I].via, ZEPHYRUM);
    }
}

/* tractus perfectus: inter manum et viam veram firmus fit */
interior vacuum
_tractum_firmare (
    LapisLudus* l,
           i32  tractus)
{
    constans Scalprum* s = &l->scalprum;
                  f32  ax = 0.0f;
                  f32  ay = 0.0f;
                  f32  x;
                  f32  y;
                  i32  k;

    lapis_faciei_sulcum_minuere(l->facies, ZEPHYRUM);
    per (k = ZEPHYRUM; k < s->incisorum; k++)
    {
        scalprum_viae_punctum(l->littera, tractus, s->incisa[k].via, &x,
            &y);
        x = s->incisa[k].x + (x - s->incisa[k].x) * CORRECTIO;
        y = s->incisa[k].y + (y - s->incisa[k].y) * CORRECTIO;
        si (k == ZEPHYRUM)
        {
            ax = x;
            ay = y;
        }
        lapis_faciem_incidere(l->facies, ax, ay, x, y);
        ax = x;
        ay = y;
    }
    scalprum_viae_punctum(l->littera, tractus,
        scalprum_tractus_longitudo(l->littera, tractus), &x, &y);
    si (s->incisorum > ZEPHYRUM)
    {
        lapis_faciem_incidere(l->facies, ax, ay, x, y);
    }
    lapis_faciei_sulcum_firmare(l->facies);
    l->picta      = ZEPHYRUM;
    l->evanescit  = 0.0f;
    _nuntiare(l, LAPIS_EVENTUS_TRACTUS, x, y, 1.0f, tractus);
}

/* quod scalprum dixit, in facie et in nuntiis; @prior: tractus ante
 * iudicium */
interior vacuum
_iudicium_accipere (
         LapisLudus* l,
    ScalprumEventus  e,
                i32  prior,
                f32  x,
                f32  y)
{
    si (e == SCALPRUM_COEPIT)
    {
        /* sulcus evanescens statim cedit */
        lapis_faciei_sulcum_minuere(l->facies, ZEPHYRUM);
        l->evanescit  = 0.0f;
        l->picta      = ZEPHYRUM;
        l->scintilla  = FALSUM;
        l->pressa     = 0.0f;
        l->suspensa   = FALSUM;
        _nuntiare(l, LAPIS_EVENTUS_COEPIT, x, y, 1.0f, prior);
    }
    si (e == SCALPRUM_LONGE)
    {
        l->admonitio = 1.0f;
        _nuntiare(l, LAPIS_EVENTUS_LONGE, x, y, 1.0f, prior);
    }
    si (e != SCALPRUM_LONGE && e != SCALPRUM_ERRAVIT)
    {
        si (e != SCALPRUM_NIHIL || l->scalprum.incidit)
        {
            _sulcum_sequi(l);
            l->otium = 0.0f;
        }
    }
    si (e == SCALPRUM_ERRAVIT)
    {
        l->evanescit  = 1.0f;
        l->mora       = 0.0f;
        l->suspensa   = FALSUM;
        l->otium      = 0.0f;
        l->admonitio  = 1.0f;
        _nuntiare(l, LAPIS_EVENTUS_ERRAVIT, x, y, 1.0f, prior);
    }
    si (e == SCALPRUM_TRACTUS || e == SCALPRUM_LITTERA)
    {
        l->suspensa = FALSUM;
        _tractum_firmare(l, prior);
    }
    si (e == SCALPRUM_LITTERA)
    {
        i32 notae = scalprum_notae(&l->scalprum);

        lapis_faciei_notas(l->facies, notae);
        _gradum_ponere(l, LAPIS_DISCITUR);
        _nuntiare(l, LAPIS_EVENTUS_LITTERA, 54.0f, 54.0f, 1.0f, notae);
    }
}

vacuum
lapis_ludi_indicator_abest (
    LapisLudus* l)
{
    l->tersit = FALSUM;
}

vacuum
lapis_ludi_indicator (
    LapisLudus* l,
           f32  x,
           f32  y,
           b32  pressus,
           b32  solutus)
{
    f32 dx    = x - l->manus_x;
    f32 dy    = y - l->manus_y;
    i32 prior;

    si (l->gradus == LAPIS_MUSCUS)
    {
        si (!l->tersit || dx * dx + dy * dy > 0.01f)
        {
            _tergere(l, l->tersit ? l->manus_x : x, l->tersit
                ? l->manus_y : y, x, y);
            l->baculo = FALSUM;
        }
        l->tersit   = VERUM;
        l->manus_x  = x;
        l->manus_y  = y;
        redde;
    }
    si (l->gradus == LAPIS_MONSTRATUR && pressus)
    {
        _gradum_ponere(l, LAPIS_DUCITUR);
    }
    si (l->gradus != LAPIS_DUCITUR)
    {
        redde;
    }
    prior = l->scalprum.tractus;
    si (pressus && l->scalprum.incidit && l->scalprum.directus)
    {
        scalprum_deserere(&l->scalprum);
        lapis_faciei_sulcum_minuere(l->facies, ZEPHYRUM);
        l->picta = ZEPHYRUM;
    }
    si (pressus && !l->scalprum.incidit)
    {
        l->baculo   = FALSUM;
        l->manus_x  = x;
        l->manus_y  = y;
        _iudicium_accipere(l, scalprum_premere(&l->scalprum, x, y),
            prior, x, y);
        redde;                   /* solutio eodem quadro: ictus brevis,
                                  * sine pressione pergit */
    }
    si (l->scalprum.incidit && !l->scalprum.directus)
    {
        _iudicium_accipere(l, scalprum_movere(&l->scalprum, x, y),
            prior, x, y);
    }
    si (   solutus && l->scalprum.incidit && !l->scalprum.directus
        && !l->suspensa)
    {
        si (   l->pressa < ICTUS_BREVIS
            && l->scalprum.via < ICTUS_PROPE)
        {
            l->suspensa = VERUM;
        }
        alioquin
        {
            _iudicium_accipere(l, scalprum_solvere(&l->scalprum), prior,
                x, y);
        }
    }
}

interior f32
_cogere (
    f32 v,
    f32 minimum,
    f32 maximum)
{
    redde v < minimum ? minimum : v > maximum ? maximum : v;
}

vacuum
lapis_ludi_baculus (
    LapisLudus* l,
           f32  dx,
           f32  dy,
           b32  tenet,
           f32  secundae)
{
    b32 movet = dx * dx + dy * dy > 0.0625f;
    i32 prior;

    si (l->gradus == LAPIS_MUSCUS && movet)
    {
        f32 x = _cogere(l->baculi_x + dx * BACULI_CELERITAS * secundae,
            -MARGO, (f32)DUCTUS_LATUS + MARGO);
        f32 y = _cogere(l->baculi_y + dy * BACULI_CELERITAS * secundae,
            -MARGO, (f32)DUCTUS_LATUS + MARGO);

        _tergere(l, l->baculi_x, l->baculi_y, x, y);
        l->baculi_x  = x;
        l->baculi_y  = y;
        l->baculo    = VERUM;
        redde;
    }
    si (!tenet || !movet || (l->gradus != LAPIS_MONSTRATUR
        && l->gradus != LAPIS_DUCITUR))
    {
        redde;
    }
    si (l->gradus == LAPIS_MONSTRATUR)
    {
        _gradum_ponere(l, LAPIS_DUCITUR);
    }
    l->baculo  = VERUM;
    prior      = l->scalprum.tractus;
    _iudicium_accipere(l, scalprum_dirigere(&l->scalprum, dx, dy,
        secundae), prior, l->baculi_x, l->baculi_y);
}

interior vacuum
_muscum_gradi (
    LapisLudus* l,
           f32  secundae)
{
    f32 x;
    f32 y;

    si (l->cadendum <= 0.0f && lapis_faciei_nudum(l->facies)
        < LAPIS_LUDI_NUDUM)
    {
        redde;
    }
    l->cadendum += secundae * CASUUM_CELERITAS + 0.001f;
    dum (l->cadendum > 1.0f)
    {
        l->cadendum  -= 1.0f;
        l->sors    = l->sors * 1664525u + 1013904223u;
        si (!lapis_faciei_tectum(l->facies, l->sors >> VIII, &x, &y))
        {
            /* reliquiae tenues sub littera non maneant */
            (vacuum)lapis_faciem_tergere(l->facies, 54.0f, 54.0f, 54.0f,
                54.0f, TOTA_FACIES);
            _gradum_ponere(l, LAPIS_MONSTRATUR);
            _nuntiare(l, LAPIS_EVENTUS_NUDUS, 54.0f, 54.0f, 1.0f,
                ZEPHYRUM);
            redde;
        }
        (vacuum)lapis_faciem_tergere(l->facies, x, y, x, y,
            LAPIS_LUDI_RADIUS);
        _nuntiare(l, LAPIS_EVENTUS_CADIT, x, y, 1.0f, ZEPHYRUM);
    }
}

/* scintillam promovere; FALSUM: tractum finivit et moram post eum */
interior b32
_scintillam_gradi (
    LapisLudus* l,
           f32  secundae)
{
    f32 longitudo = scalprum_tractus_longitudo(l->littera,
        l->scintillae_tractus);
    b32 latebat   = l->scintillae_via < 0.0f;

    l->scintillae_via += secundae * SCINTILLAE_CELERITAS;
    si (latebat && l->scintillae_via >= 0.0f)
    {
        _nuntiare(l, LAPIS_EVENTUS_MONSTRAT, 54.0f, 54.0f, 1.0f,
            l->scintillae_tractus);
    }
    l->scintilla = l->scintillae_via >= 0.0f;
    redde l->scintillae_via < longitudo + SCINTILLAE_MORA;
}

interior vacuum
_evanescentem_gradi (
    LapisLudus* l,
           f32  secundae)
{
    si (l->evanescit <= 0.0f)
    {
        redde;
    }
    l->mora += secundae;
    dum (l->evanescit > 0.0f && l->mora >= EVANESCENDI_PASSUS)
    {
        l->mora       -= EVANESCENDI_PASSUS;
        l->evanescit  -= EVANESCENDI_GRADUS;
        lapis_faciei_sulcum_minuere(l->facies, l->evanescit > 0.0f
            ? EVANESCENDI_PARS : ZEPHYRUM);
    }
}

vacuum
lapis_ludum_gradi (
    LapisLudus* l,
           f32  secundae)
{
    l->tempus     += secundae;
    l->pressa     += secundae;
    l->admonitio   = _cogere(l->admonitio - secundae * 1.4f, 0.0f,
        1.0f);
    commutatio (l->gradus)
    {
        casus LAPIS_MUSCUS:
        {
            _muscum_gradi(l, secundae);
            frange;
        }
        casus LAPIS_MONSTRATUR:
        {
            si (!_scintillam_gradi(l, secundae))
            {
                l->scintillae_tractus++;
                l->scintillae_via  = -0.001f;
                l->scintilla       = FALSUM;
                si (l->scintillae_tractus >= l->littera->numerus)
                {
                    _gradum_ponere(l, LAPIS_DUCITUR);
                }
            }
            frange;
        }
        casus LAPIS_DUCITUR:
        {
            _evanescentem_gradi(l, secundae);
            si (l->scalprum.incidit)
            {
                l->scintilla  = FALSUM;
                l->otium      = 0.0f;
                frange;
            }
            l->otium += secundae;
            si (l->otium < OTIUM_LONGUM)
            {
                l->scintilla           = FALSUM;
                l->scintillae_via      = -0.001f;
                l->scintillae_tractus  = l->scalprum.tractus;
            }
            alioquin si (!_scintillam_gradi(l, secundae))
            {
                l->otium      = OTIUM_LONGUM * 0.4f;
                l->scintilla  = FALSUM;
            }
            frange;
        }
        ordinarius:
        {
            frange;
        }
    }
}

b32
lapis_ludi_mucro (
    constans LapisLudus* l,
                    f32* x,
                    f32* y)
{
    constans Scalprum* s = &l->scalprum;

    si (!s->incidit || s->incisorum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *x = s->incisa[s->incisorum - I].x;
    *y = s->incisa[s->incisorum - I].y;
    redde VERUM;
}


/* ==================================================
 * Manus ficta
 * ================================================== */

#define MANUS_TERGENS    230.0f    /* unitates per secundam */
#define MANUS_INCIDENS   75.0f
#define MANUS_ORDO       15.0f     /* inter lineas tergendi */

vacuum
lapis_manum_gradi (
    LapisManus* m,
    LapisLudus* l,
           f32  secundae)
{
    f32 x;
    f32 y;

    si (l->gradus == LAPIS_MUSCUS)
    {
        /* huc illuc, ordine deorsum */
        f32 lata = (f32)DUCTUS_LATUS;
        f32 ordo;
        f32 pars;

        m->via  += secundae * MANUS_TERGENS;
        ordo     = (f32)floor((f64)(m->via / lata));
        pars     = m->via - ordo * lata;
        x        = (i32)ordo % II == ZEPHYRUM ? pars : lata - pars;
        y        = 4.0f + ordo * MANUS_ORDO + pars / lata * MANUS_ORDO;
        y        = (f32)fmod((f64)y, (f64)lata);
        lapis_ludi_indicator(l, x, y, FALSUM, FALSUM);
        m->tempus  = 0.0f;
        redde;
    }
    si (l->gradus != LAPIS_DUCITUR)
    {
        m->tempus  = 0.0f;
        m->via     = 0.0f;
        m->premit  = FALSUM;
        redde;
    }
    m->tempus += secundae;
    si (!m->premit)
    {
        si (m->tempus < 0.45f)
        {
            redde;
        }
        m->tractus  = l->scalprum.tractus;
        m->via      = 0.0f;
        m->premit   = VERUM;
        scalprum_viae_punctum(l->littera, m->tractus, 0.0f, &x, &y);
        lapis_ludi_indicator(l, x + 2.0f, y - 1.5f, VERUM, FALSUM);
        redde;
    }
    si (!l->scalprum.incidit)
    {
        /* tractus finitus aut evanuit */
        lapis_ludi_indicator(l, 0.0f, 0.0f, FALSUM, VERUM);
        m->premit  = FALSUM;
        m->tempus  = 0.0f;
        redde;
    }
    m->via += secundae * MANUS_INCIDENS;
    scalprum_viae_punctum(l->littera, m->tractus, m->via, &x, &y);
    x += 2.4f * (f32)sin((f64)(m->via * 0.11f));
    y += 2.0f * (f32)cos((f64)(m->via * 0.08f));
    lapis_ludi_indicator(l, x, y, FALSUM, FALSUM);
}
