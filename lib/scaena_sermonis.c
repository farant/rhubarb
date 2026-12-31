/* scaena_sermonis.c - vide scaena_sermonis.h */

#include "scaena_sermonis.h"
#include <string.h>

#define LITTERAE_PER_III  II     /* tot litterae tribus gradibus */
#define LECTIO            LXXV   /* gradus quos automaton exspectat */

interior vacuum
_copiare (
             character* exitus,
                   i32  capacitas,
    constans character* textus)
{
    i32 k;

    per (k = ZEPHYRUM; k + I < capacitas && textus[k]; k++)
    {
        exitus[k] = textus[k];
    }
    exitus[k] = '\0';
}

interior vacuum
_phasim_ponere (
          ScaenaSermonis* s,
    ScaenaSermonisPhasis  phasis)
{
    s->phasis = phasis;
    s->gradus = ZEPHYRUM;
}

interior i32
_totae (
    constans ScaenaSermonis* s)
{
    redde (i32)strlen(s->partes[s->currens].textus);
}

vacuum
scaena_sermonis_incipere (
    ScaenaSermonis* s)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->prior_pergit   = VERUM;
    s->prior_omittit  = VERUM;
    s->phasis         = SCAENA_SERMONIS_INTRAT;
}

b32
scaena_sermonis_addere (
        ScaenaSermonis* s,
                   i32  quis,
    constans character* titulus,
    constans character* textus,
    constans character* additum)
{
    ScaenaSermonisPars* p;

    si (s->partium >= SCAENAE_SERMONIS_PARTES)
    {
        redde FALSUM;
    }
    p        = &s->partes[s->partium++];
    p->quis  = quis;
    _copiare(p->titulus, SCAENAE_SERMONIS_TITULUS, titulus);
    _copiare(p->textus, SCAENAE_SERMONIS_LITTERAE, textus);
    _copiare(p->additum, SCAENAE_SERMONIS_LITTERAE, additum);
    redde VERUM;
}

vacuum
scaena_sermonis_incitare (
    ScaenaSermonis* s)
{
    si (s->phasis != SCAENA_SERMONIS_INTRAT)
    {
        redde;
    }
    _phasim_ponere(s, s->partium ? SCAENA_SERMONIS_LOQUITUR
        : SCAENA_SERMONIS_NULLA);
}

vacuum
scaena_sermonis_omittere (
    ScaenaSermonis* s)
{
    si (s->phasis == SCAENA_SERMONIS_INTRAT)
    {
        _phasim_ponere(s, SCAENA_SERMONIS_NULLA);
    }
    alioquin si (s->phasis == SCAENA_SERMONIS_LOQUITUR)
    {
        _phasim_ponere(s, SCAENA_SERMONIS_EXIT);
    }
}

interior vacuum
_pergere (
    ScaenaSermonis* s)
{
    si (!scaena_sermonis_finita(s))
    {
        s->litterae = _totae(s);
        redde;
    }
    si (s->currens + I >= s->partium)
    {
        _phasim_ponere(s, SCAENA_SERMONIS_EXIT);
        redde;
    }
    s->currens++;
    s->dicti     = ZEPHYRUM;
    s->litterae  = ZEPHYRUM;
}

vacuum
scaena_sermonis_gradi (
    ScaenaSermonis* s,
               b32  pergit,
               b32  omittit)
{
    b32 premit   = pergit && !s->prior_pergit;
    b32 fugit    = omittit && !s->prior_omittit;

    s->prior_pergit   = pergit;
    s->prior_omittit  = omittit;
    si (s->phasis == SCAENA_SERMONIS_NULLA)
    {
        redde;
    }
    s->gradus++;
    si (s->phasis == SCAENA_SERMONIS_EXIT)
    {
        si (s->gradus >= SCAENAE_SERMONIS_APERITUR)
        {
            _phasim_ponere(s, SCAENA_SERMONIS_NULLA);
        }
        redde;
    }
    si (fugit)
    {
        scaena_sermonis_omittere(s);
        redde;
    }
    si (s->phasis == SCAENA_SERMONIS_INTRAT)
    {
        si (premit)
        {
            scaena_sermonis_incitare(s);
        }
        redde;
    }
    si (premit)
    {
        _pergere(s);
        redde;
    }
    si (s->gradus > SCAENAE_SERMONIS_APERITUR)
    {
        s->dicti++;
        si (   !scaena_sermonis_finita(s)
            && s->dicti % III < LITTERAE_PER_III)
        {
            s->litterae++;
        }
    }
}

b32
scaena_sermonis_agitur (
    constans ScaenaSermonis* s)
{
    redde s->phasis != SCAENA_SERMONIS_NULLA;
}

constans ScaenaSermonisPars*
scaena_sermonis_pars (
    constans ScaenaSermonis* s)
{
    redde s->phasis == SCAENA_SERMONIS_LOQUITUR
        || s->phasis == SCAENA_SERMONIS_EXIT ? &s->partes[s->currens]
        : NIHIL;
}

b32
scaena_sermonis_finita (
    constans ScaenaSermonis* s)
{
    redde s->litterae >= _totae(s);
}

b32
scaena_sermonis_loquitur (
    constans ScaenaSermonis* s)
{
    redde s->phasis == SCAENA_SERMONIS_LOQUITUR
        && !scaena_sermonis_finita(s);
}

f32
scaena_sermonis_apertio (
    constans ScaenaSermonis* s)
{
    f32 pars = (f32)s->gradus / (f32)SCAENAE_SERMONIS_APERITUR;

    pars = pars > 1.0f ? 1.0f : pars;
    redde s->phasis == SCAENA_SERMONIS_LOQUITUR ? pars
        : s->phasis == SCAENA_SERMONIS_EXIT ? 1.0f - pars : 0.0f;
}

b32
scaena_sermonis_automaton (
    constans ScaenaSermonis* s)
{
    /* litterae duo gradus ex tribus capiunt */
    redde s->phasis == SCAENA_SERMONIS_LOQUITUR
        && scaena_sermonis_finita(s) && s->dicti
        > _totae(s) * III / LITTERAE_PER_III + LECTIO
        && s->dicti % II == ZEPHYRUM;
}

i32
scaena_sermonis_signatura (
    constans ScaenaSermonis* s)
{
    i32 summa = 2166136261u;

    summa  = (summa ^ (i32)s->phasis) * 16777619u;
    summa  = (summa ^ s->gradus) * 16777619u;
    summa  = (summa ^ s->currens) * 16777619u;
    redde (summa ^ s->litterae) * 16777619u;
}
