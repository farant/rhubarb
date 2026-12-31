/* pernox.c - vide pernox.h */

#include "pernox.h"
#include <string.h>

#define CLAUDENDI_MS   1100
#define APERIENDI_MS   1400      /* scaenae noctis */
#define SEDENDI_MS     9000
#define FINIENDI_MS    1400      /* in fine scaenae velum cadit */
#define ORTUS_MS       2600      /* lente: mane homo videat */
#define GRADUS_MAXIMUS 100       /* mora longa velum non transilit */

#define NOX_PRIMA      20.0f     /* ante hanc nox nondum est */
#define NOX_ULTIMA     PERNOCTIS_DIES
#define PERNOCTIS_AB    21.5f     /* interdiu castra posita */
#define HORAE_PICTAE   3.0f      /* tot in scaena transeunt */

vacuum
pernoctem_rogare (
    Pernox* v)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->status  = PERNOX_ROGAT;
    v->ita     = VERUM;
}

vacuum
pernoctem_eligere (
     Pernox* v,
        b32  ita)
{
    si (v->status == PERNOX_ROGAT)
    {
        v->ita = ita;
    }
}

b32
pernoctem_confirmare (
     Pernox* v,
        f32  hora)
{
    si (v->status != PERNOX_ROGAT)
    {
        redde FALSUM;
    }
    si (!v->ita)
    {
        pernoctem_negare(v);
        redde FALSUM;
    }
    v->status      = PERNOX_CLAUDITUR;
    v->ms          = ZEPHYRUM;
    v->hora_prima  = hora;
    v->hora        = hora;
    redde VERUM;
}

vacuum
pernoctem_negare (
    Pernox* v)
{
    si (v->status == PERNOX_ROGAT)
    {
        v->status = PERNOX_ABEST;
    }
}

vacuum
pernoctem_transilire (
    Pernox* v)
{
    si (   v->status == PERNOX_SEDET
        && v->finis_ms > v->ms + FINIENDI_MS)
    {
        v->finis_ms = v->ms + FINIENDI_MS;
    }
}

interior f32
_pars (
    s64 ms,
    s64 tota)
{
    f32 p = (f32)ms / (f32)tota;

    redde p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p;
}

interior vacuum
_sedere_incipere (
    Pernox* v)
{
    f32 h = v->hora_prima;

    v->status    = PERNOX_SEDET;
    v->ms        = ZEPHYRUM;
    v->finis_ms  = SEDENDI_MS;
    v->velum     = 1.0f;
    /* nocte hora vera manet, dum ante auroram scaena finiri possit */
    si (h >= NOX_ULTIMA && h < NOX_PRIMA)
    {
        h = PERNOCTIS_AB;
    }
    alioquin si (h < NOX_ULTIMA && h > NOX_ULTIMA - HORAE_PICTAE)
    {
        h = NOX_ULTIMA - HORAE_PICTAE;
    }
    v->hora = h;
}

/* velum et hora dum persona sedet */
interior vacuum
_sessionem_curare (
     Pernox* v,
        s64  ms)
{
    f32 aperitur   = 1.0f - _pars(v->ms, APERIENDI_MS);
    f32 clauditur  = 1.0f - _pars(v->finis_ms - v->ms, FINIENDI_MS);

    v->velum  = aperitur > clauditur ? aperitur : clauditur;
    v->hora   += HORAE_PICTAE * (f32)ms / (f32)SEDENDI_MS;
    si (v->hora >= 24.0f)
    {
        v->hora -= 24.0f;
    }
}

PernoxEventum
pernox_promovere (
     Pernox* v,
        s64  ms)
{
    si (v->status == PERNOX_ABEST || v->status == PERNOX_ROGAT)
    {
        redde PERNOX_NIHIL;
    }
    ms     = ms < 0 ? 0 : ms > GRADUS_MAXIMUS ? GRADUS_MAXIMUS : ms;
    v->ms  += ms;
    si (v->status == PERNOX_CLAUDITUR)
    {
        v->velum = _pars(v->ms, CLAUDENDI_MS);
        si (v->ms < CLAUDENDI_MS)
        {
            redde PERNOX_NIHIL;
        }
        _sedere_incipere(v);
        redde PERNOX_SEDERE_INCIPIT;
    }
    si (v->status == PERNOX_SEDET)
    {
        _sessionem_curare(v, ms);
        si (v->ms < v->finis_ms)
        {
            redde PERNOX_NIHIL;
        }
        v->status  = PERNOX_MANE;
        v->ms      = ZEPHYRUM;
        v->velum   = 1.0f;
        v->hora    = PERNOCTIS_MANE;
        redde PERNOX_MANE_FIT;
    }
    v->velum = 1.0f - _pars(v->ms, ORTUS_MS);
    si (v->ms < ORTUS_MS)
    {
        redde PERNOX_NIHIL;
    }
    v->status = PERNOX_ABEST;
    redde PERNOX_FINITA;
}

f32
pernoctis_horae (
    constans Pernox* v)
{
    f32 horae = PERNOCTIS_MANE - v->hora_prima;

    redde horae > 0.0f ? horae : horae + 24.0f;
}

i32
pernoctis_dies (
    constans Pernox* v)
{
    /* diluculo dies hic iam numeratus est */
    redde v->hora_prima >= PERNOCTIS_DIES
        && v->hora_prima < PERNOCTIS_MANE ? ZEPHYRUM : I;
}
