/* opifices.c - vide opifices.h
 *
 * SERA UNA: quidquid in structura Opifices post creationem mutatur
 * sub 'sera' legitur et scribitur, signum abruptionis inclusum.
 * Opus ipsum EXTRA seram currit, cum copia ingressus et piscina sua.
 * Duo signa: 'labor' operarios excitat (opus novum aut finis),
 * 'finis' dominum in opifices_exspectare (opus finitum).
 */
#include "opifices.h"
#include "stamen.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enumeratio {
    OPUS_VACUUM = 0,
    OPUS_EXSPECTAT,
    OPUS_LABORAT,
    OPUS_PARATUM,
    OPUS_DEFECIT
};

#define GENERATIO_MAXIMA  0xFFFFFFu

nomen structura {
                 i32  status;
                 i32  generatio;
                 b32  abiectum;   /* dum LABORAT: exitus destruendus */
        OpificisOpus  opus;
              vacuum* ingressus;  /* copia (malloc) aut NIHIL */
      memoriae_index  piscinae_magnitudo;
             Piscina* piscina;
              vacuum* exitus;
  constans character* titulus;    /* commentarii */
                 i32  ordinalis;  /* inter opera functionis suae */
} Opus;

nomen structura {
           OpificisOpus  opus;
     constans character* titulus;
} OperisTitulus;

structura OpificisContextus {
             Opifices* o;
                  i32  index;
     CommentariiLinea* linea;     /* aut NIHIL */
};

structura Opifices {
        StamenSera* sera;
      StamenSignum* labor;
      StamenSignum* finis;
            Stamen* fila[OPIFICES_OPERARII_MAXIMI];
               i32  operarii;
    memoriae_index  dominus;
    /* domini solius */
      CommentariiLinea* linea_domini;
         OperisTitulus  tituli[OPIFICES_TITULI_MAXIMI];
                   i32  titulorum;
                   i32  missa_tituli[OPIFICES_TITULI_MAXIMI + I];
                                       /* ultimus: sine titulo */
        OpificisMessis messes[OPIFICES_OPERA_MAXIMA];
                   i32 messium;
                   i32 messium_haustae;
                   b32 summissi;     /* quod usor petivit */
                   b32 nunc_summissi;
    /* omnia infra sub sera */
               b32  claudendum;
               i32  numerati;     /* fila quae numerum acceperunt */
  CommentariiLinea* lineae[OPIFICES_OPERARII_MAXIMI + I];
                                 /* ultima: opera in filo domini */
              Opus opera[OPIFICES_OPERA_MAXIMA];
    /* ordo exspectantium: anulus indicum */
               i32 ordo[OPIFICES_OPERA_MAXIMA];
               i32 ordinis_caput;
               i32 ordinis_numerus;
               i32 generatio;
    OpificesNumeri numeri;
};

/* index operis tesserae, aut -I. Sub sera. */
interior s32
_invenire (
    constans Opifices* o,
      OpificisTessera  tessera)
{
              i32  index      = tessera % OPIFICES_OPERA_MAXIMA;
              i32  generatio  = tessera / OPIFICES_OPERA_MAXIMA;
    constans Opus* p          = &o->opera[index];

    si (   tessera == ZEPHYRUM || p->status == OPUS_VACUUM
        || p->abiectum || p->generatio != generatio)
    {
        redde -I;
    }
    redde (s32)index;
}

/* opus currere (extra seram) et exitum inscribere (sub sera) */
interior vacuum
_currere (
    Opifices* o,
         i32  index,
         i32  operarius)
{
     OpificisContextus  contextus;
          OpificisOpus  opus;
                vacuum* ingressus;
        memoriae_index  capacitas;
               Piscina* piscina;
                vacuum* exitus  = NIHIL;
                  Opus* p       = &o->opera[index];
    constans character* titulus;

    stamen_sera_claudere(o->sera);
    opus             = p->opus;
    ingressus        = p->ingressus;
    capacitas        = p->piscinae_magnitudo;
    titulus          = p->titulus;
    contextus.linea  = o->lineae[operarius];
    stamen_sera_aperire(o->sera);

    contextus.o      = o;
    contextus.index  = index;
    commentarius_incipere(contextus.linea, titulus);
    piscina = piscina_generare_dynamicum("opificis opus", capacitas);
    si (piscina)
    {
        exitus = opus(ingressus, piscina, &contextus);
    }
    commentarius_finire(contextus.linea);
    free(ingressus);

    stamen_sera_claudere(o->sera);
    p->ingressus = NIHIL;
    o->numeri.laborantia--;
    si (p->abiectum)
    {
        p->status    = OPUS_VACUUM;
        p->abiectum  = FALSUM;
        o->numeri.relicta--;
        stamen_sera_aperire(o->sera);
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        stamen_sera_claudere(o->sera);
    }
    alioquin
    {
        p->piscina  = piscina;
        p->exitus   = exitus;
        p->status   = exitus ? OPUS_PARATUM : OPUS_DEFECIT;
        o->numeri.parata++;
    }
    stamen_signum_omnes(o->finis);
    stamen_sera_aperire(o->sera);
}

interior vacuum
_operarius (
    vacuum* ctx)
{
    Opifices* o = (Opifices*)ctx;
         i32  operarius;

    stamen_sera_claudere(o->sera);
    operarius = o->numerati;
    o->numerati++;
    stamen_sera_aperire(o->sera);

    per (;;)
    {
        i32 index;

        stamen_sera_claudere(o->sera);
        dum (!o->claudendum && o->ordinis_numerus == ZEPHYRUM)
        {
            (vacuum)stamen_signum_exspectare(o->labor, o->sera,
                ZEPHYRUM);
        }
        si (o->claudendum)
        {
            stamen_sera_aperire(o->sera);
            redde;
        }
        index             = o->ordo[o->ordinis_caput];
        o->ordinis_caput  = (o->ordinis_caput + I)
            % OPIFICES_OPERA_MAXIMA;
        o->ordinis_numerus--;
        o->opera[index].status = OPUS_LABORAT;
        o->numeri.exspectantia--;
        o->numeri.laborantia++;
        stamen_sera_aperire(o->sera);
        _currere(o, index, operarius);
    }
}

interior b32
_dominus (
    constans Opifices* o)
{
    redde o && o->dominus == stamen_currens();
}

/* a domino solo, extra seram aut sub ea */
interior vacuum
_gradum_dare (
    Opifices* o,
         b32  summissi)
{
    i32 k;

    si (o->nunc_summissi == summissi)
    {
        redde;
    }
    o->nunc_summissi = summissi;
    per (k = ZEPHYRUM; k < o->operarii; k++)
    {
        (vacuum)stamen_summittere(o->fila[k], summissi);
    }
}

b32
opificis_abruptum (
    constans OpificisContextus* contextus)
{
    Opifices* o;
         b32  abruptum;

    si (!contextus || !contextus->o)
    {
        redde FALSUM;
    }
    o = contextus->o;
    stamen_sera_claudere(o->sera);
    abruptum = o->claudendum || o->opera[contextus->index].abiectum;
    stamen_sera_aperire(o->sera);
    redde abruptum;
}

Opifices*
opifices_creare (
        s32  operarii,
    Piscina* piscina)
{
    Opifices* o;
         s32  k;

    si (!piscina)
    {
        redde NIHIL;
    }
    o = (Opifices*)piscina_allocare(piscina, magnitudo(Opifices));
    si (!o)
    {
        redde NIHIL;
    }
    memset(o, ZEPHYRUM, magnitudo(*o));
    o->sera     = stamen_sera_creare();
    o->labor    = stamen_signum_creare();
    o->finis    = stamen_signum_creare();
    o->dominus  = stamen_currens();
    si (!o->sera || !o->labor || !o->finis)
    {
        stamen_signum_destruere(o->finis);
        stamen_signum_destruere(o->labor);
        stamen_sera_destruere(o->sera);
        redde NIHIL;
    }
    si (operarii < ZEPHYRUM)
    {
        operarii = (s32)stamen_nuclei() - I;
        operarii = operarii < I ? I : operarii;
    }
    si (operarii > (s32)OPIFICES_OPERARII_MAXIMI)
    {
        operarii = (s32)OPIFICES_OPERARII_MAXIMI;
    }
    per (k = ZEPHYRUM; k < operarii; k++)
    {
        Stamen* s = stamen_incipere(_operarius, o);

        si (!s)
        {
            frange;
        }
        /* 'operarii' post hoc solum a domino legitur */
        o->fila[o->operarii++] = s;
    }
    stamen_sera_claudere(o->sera);
    o->numeri.operarii = o->operarii;
    stamen_sera_aperire(o->sera);
    opifices_summittere(o, VERUM);
    redde o;
}

vacuum
opifices_summittere (
    Opifices* o,
         b32  summissi)
{
    si (_dominus(o))
    {
        o->summissi = summissi;
        _gradum_dare(o, summissi);
    }
}

vacuum
opifices_destruere (
    Opifices* o)
{
    i32 k;

    si (!_dominus(o))
    {
        redde;
    }
    _gradum_dare(o, FALSUM);
    stamen_sera_claudere(o->sera);
    o->claudendum = VERUM;
    dum (o->ordinis_numerus > ZEPHYRUM)
    {
        Opus* p = &o->opera[o->ordo[o->ordinis_caput]];

        free(p->ingressus);
        p->ingressus  = NIHIL;
        p->status     = OPUS_VACUUM;
        o->ordinis_caput  = (o->ordinis_caput + I)
            % OPIFICES_OPERA_MAXIMA;
        o->ordinis_numerus--;
    }
    stamen_signum_omnes(o->labor);
    stamen_sera_aperire(o->sera);
    per (k = ZEPHYRUM; k < o->operarii; k++)
    {
        stamen_iungere(o->fila[k]);
    }
    /* fila nulla supersunt: sera non iam necessaria */
    per (k = ZEPHYRUM; k < OPIFICES_OPERA_MAXIMA; k++)
    {
        Opus* p = &o->opera[k];

        si (   (p->status == OPUS_PARATUM || p->status == OPUS_DEFECIT)
            && p->piscina)
        {
            piscina_destruere(p->piscina);
        }
        p->status = OPUS_VACUUM;
    }
    stamen_signum_destruere(o->finis);
    stamen_signum_destruere(o->labor);
    stamen_sera_destruere(o->sera);
    o->sera     = NIHIL;
    o->dominus  = ZEPHYRUM;
}

/* index tituli functionis; OPIFICES_TITULI_MAXIMI: nullus */
interior i32
_index_tituli (
    constans Opifices* o,
         OpificisOpus  opus)
{
    i32 k;

    per (k = ZEPHYRUM; k < o->titulorum; k++)
    {
        si (o->tituli[k].opus == opus)
        {
            redde k;
        }
    }
    redde OPIFICES_TITULI_MAXIMI;
}

vacuum
opifices_opus_nominare (
              Opifices* o,
          OpificisOpus  opus,
    constans character* titulus)
{
    i32 k;

    si (!_dominus(o) || !opus || !titulus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < o->titulorum; k++)
    {
        si (o->tituli[k].opus == opus)
        {
            o->tituli[k].titulus = titulus;
            redde;
        }
    }
    si (o->titulorum < OPIFICES_TITULI_MAXIMI)
    {
        o->tituli[o->titulorum].opus     = opus;
        o->tituli[o->titulorum].titulus  = titulus;
        o->titulorum++;
    }
}

vacuum
opifices_commentarium_ponere (
              Opifices* o,
          Commentarius* c,
    constans character* titulus)
{
    i32 k;

    si (!_dominus(o) || !c || o->linea_domini)
    {
        redde;
    }
    o->linea_domini = commentarius_linea_domini(c);
    stamen_sera_claudere(o->sera);
    per (k = ZEPHYRUM; k < o->operarii; k++)
    {
        character linea[LXIV];

        sprintf(linea, "%.40s %u", titulus ? titulus : "operarius",
            (insignatus integer)(k + I));
        o->lineae[k] = commentarius_lineam_addere(c, linea);
    }
    o->lineae[OPIFICES_OPERARII_MAXIMI] = o->linea_domini;
    stamen_sera_aperire(o->sera);
}

CommentariiLinea*
opifices_linea_domini (
    constans Opifices* o)
{
    redde o ? o->linea_domini : NIHIL;
}

CommentariiLinea*
opificis_linea (
    constans OpificisContextus* contextus)
{
    redde contextus ? contextus->linea : NIHIL;
}

OpificisTessera
opifices_mittere (
           Opifices* o,
       OpificisOpus  opus,
    constans vacuum* ingressus,
     memoriae_index  octeti,
     memoriae_index  piscinae_magnitudo)
{
    OpificisTessera  tessera;
             vacuum* copia  = NIHIL;
               Opus* p      = NIHIL;
                i32  index;
                i32  tituli;

    si (   !_dominus(o) || !opus || piscinae_magnitudo == ZEPHYRUM
        || (octeti > ZEPHYRUM && !ingressus))
    {
        redde ZEPHYRUM;
    }
    si (octeti > ZEPHYRUM)
    {
        copia = malloc(octeti);
        si (!copia)
        {
            redde ZEPHYRUM;
        }
        memcpy(copia, ingressus, octeti);
    }
    stamen_sera_claudere(o->sera);
    per (index = ZEPHYRUM; index < OPIFICES_OPERA_MAXIMA; index++)
    {
        si (o->opera[index].status == OPUS_VACUUM)
        {
            p = &o->opera[index];
            frange;
        }
    }
    si (!p)
    {
        stamen_sera_aperire(o->sera);
        free(copia);
        redde ZEPHYRUM;
    }
    o->generatio           = o->generatio % GENERATIO_MAXIMA + I;
    p->generatio           = o->generatio;
    p->abiectum            = FALSUM;
    p->opus                = opus;
    p->ingressus           = copia;
    p->piscinae_magnitudo  = piscinae_magnitudo;
    tituli                 = _index_tituli(o, opus);
    p->titulus = tituli < OPIFICES_TITULI_MAXIMI
        ? o->tituli[tituli].titulus : "opus";
    p->ordinalis  = ++o->missa_tituli[tituli];
    p->piscina    = NIHIL;
    p->exitus     = NIHIL;
    tessera       = p->generatio * OPIFICES_OPERA_MAXIMA + index;
    o->numeri.missa++;
    si (o->operarii == ZEPHYRUM)
    {
        /* R7: in filo vocantis, nunc */
        p->status = OPUS_LABORAT;
        o->numeri.laborantia++;
        stamen_sera_aperire(o->sera);
        _currere(o, index, OPIFICES_OPERARII_MAXIMI);
        redde tessera;
    }
    p->status = OPUS_EXSPECTAT;
    o->ordo[(o->ordinis_caput + o->ordinis_numerus)
        % OPIFICES_OPERA_MAXIMA] = index;
    o->ordinis_numerus++;
    o->numeri.exspectantia++;
    stamen_signum_excitare(o->labor);
    stamen_sera_aperire(o->sera);
    redde tessera;
}

OpificisStatus
opifices_status (
           Opifices* o,
    OpificisTessera  tessera)
{
    OpificisStatus status = OPIFICIS_IGNOTUM;
               s32 index;

    si (!_dominus(o))
    {
        redde OPIFICIS_IGNOTUM;
    }
    stamen_sera_claudere(o->sera);
    index = _invenire(o, tessera);
    si (index >= ZEPHYRUM)
    {
        commutatio (o->opera[index].status)
        {
            casus OPUS_EXSPECTAT: status = OPIFICIS_EXSPECTAT; frange;
            casus OPUS_LABORAT:   status = OPIFICIS_LABORAT;   frange;
            casus OPUS_PARATUM:   status = OPIFICIS_PARATUM;   frange;
            casus OPUS_DEFECIT:   status = OPIFICIS_DEFECIT;   frange;
            ordinarius:           frange;
        }
    }
    stamen_sera_aperire(o->sera);
    redde status;
}

b32
opifices_metere (
           Opifices*  o,
    OpificisTessera   tessera,
             vacuum** exitus,
            Piscina** piscina)
{
    b32 messum = FALSUM;
    s32 index;

    si (!_dominus(o) || !exitus || !piscina)
    {
        redde FALSUM;
    }
    stamen_sera_claudere(o->sera);
    index = _invenire(o, tessera);
    si (index >= ZEPHYRUM)
    {
        Opus* p = &o->opera[index];

        si (p->status == OPUS_PARATUM || p->status == OPUS_DEFECIT)
        {
            *exitus     = p->exitus;
            *piscina    = p->piscina;
            p->exitus   = NIHIL;
            p->piscina  = NIHIL;
            p->status   = OPUS_VACUUM;
            o->numeri.parata--;
            messum = VERUM;
            si (o->messium < OPIFICES_OPERA_MAXIMA)
            {
                o->messes[o->messium].titulus    = p->titulus;
                o->messes[o->messium].ordinalis  = p->ordinalis;
                o->messium++;
            }
        }
    }
    stamen_sera_aperire(o->sera);
    redde messum;
}

b32
opifices_messem_haurire (
          Opifices* o,
    OpificisMessis* messis)
{
    si (!_dominus(o) || !messis)
    {
        redde FALSUM;
    }
    si (o->messium_haustae >= o->messium)
    {
        o->messium          = ZEPHYRUM;
        o->messium_haustae  = ZEPHYRUM;
        redde FALSUM;
    }
    *messis = o->messes[o->messium_haustae++];
    redde VERUM;
}

vacuum
opifices_abicere (
           Opifices* o,
    OpificisTessera  tessera)
{
    Piscina* destruenda  = NIHIL;
     vacuum* solvendum   = NIHIL;
        s32  index;

    si (!_dominus(o))
    {
        redde;
    }
    stamen_sera_claudere(o->sera);
    index = _invenire(o, tessera);
    si (index >= ZEPHYRUM)
    {
        Opus* p = &o->opera[index];

        o->numeri.abiecta++;
        si (p->status == OPUS_EXSPECTAT)
        {
            /* ex anulo tollere, ordine ceterorum servato */
            i32 scripta = ZEPHYRUM;
            i32 k;

            per (k = ZEPHYRUM; k < o->ordinis_numerus; k++)
            {
                i32 hic = o->ordo[(o->ordinis_caput + k)
                    % OPIFICES_OPERA_MAXIMA];

                si (hic != (i32)index)
                {
                    o->ordo[(o->ordinis_caput + scripta)
                        % OPIFICES_OPERA_MAXIMA] = hic;
                    scripta++;
                }
            }
            o->ordinis_numerus = scripta;
            o->numeri.exspectantia--;
            solvendum     = p->ingressus;
            p->ingressus  = NIHIL;
            p->status     = OPUS_VACUUM;
        }
        alioquin si (p->status == OPUS_LABORAT)
        {
            p->abiectum = VERUM;
            o->numeri.relicta++;
        }
        alioquin
        {
            destruenda  = p->piscina;
            p->piscina  = NIHIL;
            p->exitus   = NIHIL;
            p->status   = OPUS_VACUUM;
            o->numeri.parata--;
        }
    }
    stamen_sera_aperire(o->sera);
    free(solvendum);
    si (destruenda)
    {
        piscina_destruere(destruenda);
    }
}

b32
opifices_exspectare (
           Opifices* o,
    OpificisTessera  tessera,
                s64  ms)
{
    b32 finitum = FALSUM;

    si (!_dominus(o))
    {
        redde FALSUM;
    }
    stamen_sera_claudere(o->sera);
    per (;;)
    {
        s32 index = _invenire(o, tessera);

        si (index < ZEPHYRUM)
        {
            frange;
        }
        si (   o->opera[index].status == OPUS_PARATUM
            || o->opera[index].status == OPUS_DEFECIT)
        {
            finitum = VERUM;
            frange;
        }
        /* dominus dormit: operarii nihil morantur */
        _gradum_dare(o, FALSUM);
        si (!stamen_signum_exspectare(o->finis, o->sera, ms))
        {
            /* tempus exiit: semel adhuc inspice */
            index = _invenire(o, tessera);
            finitum = index >= ZEPHYRUM
                && (   o->opera[index].status == OPUS_PARATUM
                    || o->opera[index].status == OPUS_DEFECIT);
            frange;
        }
    }
    stamen_sera_aperire(o->sera);
    _gradum_dare(o, o->summissi);
    redde finitum;
}

vacuum
opifices_numeri (
          Opifices* o,
    OpificesNumeri* numeri)
{
    si (!numeri)
    {
        redde;
    }
    memset(numeri, ZEPHYRUM, magnitudo(*numeri));
    si (!_dominus(o))
    {
        redde;
    }
    stamen_sera_claudere(o->sera);
    *numeri = o->numeri;
    stamen_sera_aperire(o->sera);
}
