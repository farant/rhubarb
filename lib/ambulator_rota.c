/* ambulator_rota.c - vide ambulator_rota.h */

#include "ambulator_rota.h"
#include "delineare_mandata.h"
#include "rota_iussuum_pictura.h"
#include <string.h>

#define LATITUDO        CCCXX
#define ALTITUDO        CLXXX
#define MURIS_RADIUS    90.0f     /* pixela: ad marginem rotae */
#define BITUM(b)          ((i32)I << (b))

#define SURSUM          ZEPHYRUM
#define DEXTRA          I
#define DEORSUM         II
#define SINISTRA        III

b32
ambulator_rotam_creare (
    AmbulatorRota* a,
          Piscina* piscina)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    rota_vacare(&a->rota);
    a->actio    = ROTA_NULLA;
    a->piscina  = piscina;
    a->tabula   = tabula_pixelorum_creare_nuda(piscina, LATITUDO,
        ALTITUDO);
    redde a->tabula != NIHIL;
}

b32
ambulator_rotam_aperire (
    AmbulatorRota* a,
              b32  per_moderamen)
{
    si (!a->tabula || !rota_aperire(&a->rota))
    {
        redde FALSUM;
    }
    memset(a->sagittae, ZEPHYRUM, magnitudo(a->sagittae));
    a->per_moderamen  = per_moderamen;
    a->per_digitum    = FALSUM;
    a->mus_visus      = FALSUM;
    a->actio          = ROTA_NULLA;
    /* omnia tenta habentur: solum quod postea premitur valet */
    a->bullae         = ~(i32)ZEPHYRUM;
    redde VERUM;
}

interior vacuum
_accipere (
    AmbulatorRota* a,
              s32  actio)
{
    si (actio != ROTA_NULLA)
    {
        a->actio = actio;
    }
}

vacuum
ambulator_rotam_tangere (
    AmbulatorRota* a,
              s32  x,
              s32  y)
{
    s32 index;

    si (!rota_patet(&a->rota))
    {
        redde;
    }
    index = rota_iussuum_locus(&a->rota, LATITUDO, ALTITUDO, x, y);
    si (index == ROTA_NULLA)
    {
        rota_claudere(&a->rota);
        redde;
    }
    rota_eligere(&a->rota, index);
    _accipere(a, rota_confirmare(&a->rota));
}

/* index sagittae aut litterae WASD; IV: alia */
interior i32
_sagitta (
    constans Eventus* e)
{
    commutatio ((s32)e->datum.clavis.clavis)
    {
    casus CLAVIS_SURSUM:
        redde SURSUM;
    casus CLAVIS_DEXTER:
        redde DEXTRA;
    casus CLAVIS_DEORSUM:
        redde DEORSUM;
    casus CLAVIS_SINISTER:
        redde SINISTRA;
    ordinarius:
        frange;
    }
    commutatio (e->datum.clavis.runa)
    {
    casus 'w':
    casus 'W':
        redde SURSUM;
    casus 'd':
    casus 'D':
        redde DEXTRA;
    casus 's':
    casus 'S':
        redde DEORSUM;
    casus 'a':
    casus 'A':
        redde SINISTRA;
    ordinarius:
        redde IV;
    }
}

interior vacuum
_sagittas_dirigere (
    AmbulatorRota* a)
{
    f32 x = (a->sagittae[DEXTRA] ? 1.0f : 0.0f)
        - (a->sagittae[SINISTRA] ? 1.0f : 0.0f);
    f32 y = (a->sagittae[SURSUM] ? 1.0f : 0.0f)
        - (a->sagittae[DEORSUM] ? 1.0f : 0.0f);

    rota_dirigere(&a->rota, x, y);
}

interior vacuum
_clavem_premere (
       AmbulatorRota* a,
    constans Eventus* e)
{
    s32 clavis  = (s32)e->datum.clavis.clavis;
    s32 runa    = e->datum.clavis.runa;
    i32 k       = _sagitta(e);

    si (e->datum.clavis.actio == EVENTUS_ACTIO_ITERATA)
    {
        redde;
    }
    si (k < IV)
    {
        a->sagittae[k] = VERUM;
        _sagittas_dirigere(a);
    }
    alioquin si (clavis == CLAVIS_EFFUGIUM || clavis == CLAVIS_TABULA)
    {
        rota_claudere(&a->rota);
    }
    alioquin si (   clavis == CLAVIS_REDITUS || clavis == CLAVIS_SPATIUM
                 || runa   == 'e' || runa == 'E')
    {
        _accipere(a, rota_confirmare(&a->rota));
    }
    alioquin si (runa >= '1' && runa < '1' + (s32)a->rota.numerus)
    {
        rota_eligere(&a->rota, runa - '1');
        _accipere(a, rota_confirmare(&a->rota));
    }
}

vacuum
ambulator_rotam_clavis (
       AmbulatorRota* a,
    constans Eventus* e)
{
    i32 k;

    si (!rota_patet(&a->rota))
    {
        redde;
    }
    commutatio (e->genus)
    {
    casus EVENTUS_CLAVIS_DEPRESSUS:
        _clavem_premere(a, e);
        frange;
    casus EVENTUS_CLAVIS_LIBERATUS:
        k = _sagitta(e);
        si (k < IV)
        {
            a->sagittae[k] = FALSUM;
            _sagittas_dirigere(a);
        }
        alioquin si (   (s32)e->datum.clavis.clavis == CLAVIS_TABULA
                     && !a->per_moderamen)
        {
            _accipere(a, rota_solvere(&a->rota));
        }
        frange;
    casus EVENTUS_MUS_MOTUS:
        si (a->mus_visus)
        {
            rota_murem_movere(&a->rota,
                (f32)(e->datum.mus.x - a->mus_x) / MURIS_RADIUS,
                (f32)(a->mus_y - e->datum.mus.y) / MURIS_RADIUS);
        }
        a->mus_visus  = VERUM;
        a->mus_x      = e->datum.mus.x;
        a->mus_y      = e->datum.mus.y;
        frange;
    casus EVENTUS_MUS_DEPRESSUS:
        _accipere(a, rota_confirmare(&a->rota));
        frange;
    casus EVENTUS_DEFOCUS:
        rota_claudere(&a->rota);
        frange;
    ordinarius:
        frange;
    }
}

vacuum
ambulator_rotam_notitia (
                AmbulatorRota* a,
    constans ModeramenNotitia* notitia)
{
    constans ModeramenLectio* l     = &notitia->lectio;
                         i32  pressae;
                         f32  sx;
                         f32  sy;
                         f32  dx;
                         f32  dy;

    si (!rota_patet(&a->rota))
    {
        redde;
    }
    si (notitia->genus == MODERAMEN_NOTITIA_SEIUNCTA)
    {
        rota_claudere(&a->rota);
        redde;
    }
    sx = (f32)l->sinister_x / (f32)MODERAMEN_AXIS_MAXIMUS;
    sy = (f32)l->sinister_y / (f32)MODERAMEN_AXIS_MAXIMUS;
    dx = (f32)l->dexter_x / (f32)MODERAMEN_AXIS_MAXIMUS;
    dy = (f32)l->dexter_y / (f32)MODERAMEN_AXIS_MAXIMUS;
    si (sx * sx + sy * sy > dx * dx + dy * dy)
    {
        dx = sx;
        dy = sy;
    }
    si (   a->per_moderamen
        || dx * dx + dy * dy > 0.25f)
    {
        rota_dirigere(&a->rota, dx, dy);
    }
    pressae    = l->bullae & ~a->bullae;
    a->bullae  = l->bullae;
    si (pressae & BITUM(MODERAMEN_BULLA_INFERA))
    {
        _accipere(a, rota_confirmare(&a->rota));
    }
    alioquin si (pressae & (BITUM(MODERAMEN_BULLA_DEXTRA)
                 | BITUM(MODERAMEN_BULLA_CRUX_SINISTRA)))
    {
        rota_claudere(&a->rota);
    }
    alioquin si (   a->per_moderamen && !(l->bullae
                 & BITUM(MODERAMEN_BULLA_CRUX_SINISTRA)))
    {
        _accipere(a, rota_solvere(&a->rota));
    }
}

s32
ambulator_rotam_agere (
    AmbulatorRota* a,
              s64  ms)
{
    s32 actio = a->actio;

    a->actio = ROTA_NULLA;
    rota_promovere(&a->rota, ms);
    redde actio;
}

b32
ambulator_rota_videtur (
    constans AmbulatorRota* a)
{
    redde rota_patet(&a->rota) || a->rota.monitum != NIHIL;
}

vacuum
ambulator_rotam_pingere (
    AmbulatorRota* a,
          Pictrix* pictrix)
{
    PiscinaNotatio nota;

    si (!a->tabula || !ambulator_rota_videtur(a))
    {
        redde;
    }
    nota = piscina_notare(a->piscina);
    tabula_pixelorum_vacare(a->tabula, ZEPHYRUM);
    si (rota_iussuum_pingere(&a->rota, a->tabula, a->piscina,
        a->per_digitum ? "Tap a command"
            : a->per_moderamen ? "[A] choose   [B] back"
            : "[Enter] choose   [Esc] back"))
    {
        (vacuum)pictrix_tabulam_pingere(pictrix, a->tabula, VERUM);
    }
    piscina_reficere(a->piscina, nota);
}
