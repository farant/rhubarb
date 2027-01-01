/* probatio_opifices.c - Probationes ordinis operum (opifices.h): cum
 * 0, I et IV operariis exitus idem; ingressus copiatur; dominium
 * piscinae transit; tessera vetus ignota; abiectio; capacitas;
 * destructio in omni statu. Assertiones SOLUM in filo principali.
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "opifices.h"
#include "stamen.h"
#include <stdio.h>
#include <string.h>

#define PISCINA_OPERIS  ((memoriae_index)IV * MXXIV)

/* porta: opus in ea dormit donec aperitur; numerat qui intraverunt.
 * Per indicem in ingressu datur (R1: per vitam operis vivit; status
 * eius sub sera sua). */
nomen structura {
      StamenSera* sera;
    StamenSignum* signum;
             b32  aperta;      /* sub sera */
             i32  intraverunt; /* sub sera */
             i32  abrupta;     /* sub sera: opera quae abruptum
                                * viderunt */
} Porta;

nomen structura {
      i32  semen;
      i32  numerus;
    Porta* porta;      /* aut NIHIL */
      b32  deficere;
      b32  abruptum_exspectare;
} Ingressus;

nomen structura {
    i32  numerus;
    i32* valores;
    i32  ordo;       /* quotum portam intravit (I primum); 0 sine ea */
} Exitus;

/* functio pura ingressus: series numerorum ex semine */
interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* p = (constans Ingressus*)ingressus;
                Exitus* e;
                   i32  ordo = ZEPHYRUM;
                   i32  h;
                   i32  k;

    si (p->porta)
    {
        stamen_sera_claudere(p->porta->sera);
        p->porta->intraverunt++;
        ordo = p->porta->intraverunt;
        stamen_signum_omnes(p->porta->signum);
        dum (!p->porta->aperta)
        {
            (vacuum)stamen_signum_exspectare(p->porta->signum,
                p->porta->sera, ZEPHYRUM);
        }
        stamen_sera_aperire(p->porta->sera);
        si (p->abruptum_exspectare && opificis_abruptum(contextus))
        {
            stamen_sera_claudere(p->porta->sera);
            p->porta->abrupta++;
            stamen_sera_aperire(p->porta->sera);
            redde NIHIL;
        }
    }
    si (p->deficere)
    {
        redde NIHIL;
    }
    e = (Exitus*)piscina_allocare(piscina, magnitudo(Exitus));
    si (!e)
    {
        redde NIHIL;
    }
    e->numerus  = p->numerus;
    e->ordo     = ordo;
    e->valores  = (i32*)piscina_allocare(piscina,
        (memoriae_index)(p->numerus + I) * magnitudo(i32));
    si (!e->valores)
    {
        redde NIHIL;
    }
    h = p->semen;
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        h              = h * 1664525u + 1013904223u;
        e->valores[k]  = h;
    }
    redde e;
}

interior i32
_expectatus (
    i32 semen,
    i32 numerus)
{
    i32 h = semen;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        h = h * 1664525u + 1013904223u;
    }
    redde h;
}

interior b32
_portam (
    Porta* p)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->sera    = stamen_sera_creare();
    p->signum  = stamen_signum_creare();
    redde p->sera != NIHIL && p->signum != NIHIL;
}

interior vacuum
_portam_aperire (
    Porta* p)
{
    stamen_sera_claudere(p->sera);
    p->aperta = VERUM;
    stamen_signum_omnes(p->signum);
    stamen_sera_aperire(p->sera);
}

/* dormi donec @numerus opera portam intraverunt */
interior b32
_intraverunt (
    Porta* p,
      i32  numerus)
{
    b32 bene = FALSUM;
    i32 k;

    stamen_sera_claudere(p->sera);
    per (k = ZEPHYRUM; k < 5000 && !bene; k++)
    {
        bene = p->intraverunt >= numerus;
        si (!bene)
        {
            (vacuum)stamen_signum_exspectare(p->signum, p->sera, X);
        }
    }
    stamen_sera_aperire(p->sera);
    redde bene;
}

interior vacuum
_portam_solvere (
    Porta* p)
{
    stamen_signum_destruere(p->signum);
    stamen_sera_destruere(p->sera);
}

/* mille opera parva: omnia redeunt, exitus idem quot operarii sint.
 * Redde summam exituum (pro comparatione inter numeros operariorum);
 * *mala: opera quae non recte redierunt */
interior i32
_mille (
    Piscina* piscina,
        s32  operarii,
        i32* mala)
{
           Opifices* o = opifices_creare(operarii, piscina);
    OpificisTessera  tesserae[C];
                i32  summa = ZEPHYRUM;
                i32  circulus;
                i32  k;

    *mala = ZEPHYRUM;
    si (!o)
    {
        *mala = M;
        redde ZEPHYRUM;
    }
    per (circulus = ZEPHYRUM; circulus < X; circulus++)
    {
        per (k = ZEPHYRUM; k < C; k++)
        {
            Ingressus ingressus;

            memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
            ingressus.semen    = circulus * C + k;
            ingressus.numerus  = (k % XVII) + I;
            tesserae[k] = opifices_mittere(o, _opus, &ingressus,
                magnitudo(ingressus), PISCINA_OPERIS);
            /* copia: mutatio post missionem nihil facit */
            ingressus.semen = 999999;
        }
        per (k = ZEPHYRUM; k < C; k++)
        {
             vacuum* exitus  = NIHIL;
            Piscina* p       = NIHIL;
             Exitus* e;

            si (   !tesserae[k]
                || !opifices_exspectare(o, tesserae[k], ZEPHYRUM)
                || opifices_status(o, tesserae[k]) != OPIFICIS_PARATUM
                || !opifices_metere(o, tesserae[k], &exitus, &p)
                || !exitus || !p)
            {
                (*mala)++;
                perge;
            }
            e = (Exitus*)exitus;
            si (   e->numerus != (i32)(k % XVII) + I
                || e->valores[e->numerus - I]
                    != _expectatus(circulus * C + k, e->numerus)
                || opifices_status(o, tesserae[k]) != OPIFICIS_IGNOTUM)
            {
                (*mala)++;
            }
            summa += e->valores[e->numerus - I];
            /* R3: piscina nunc vocantis */
            piscina_destruere(p);
        }
    }
    opifices_destruere(o);
    redde summa;
}

interior vacuum
_sectio_exitus (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("opifices exitus",
        (memoriae_index)MXXIV * MXXIV);
    i32 mala;
    i32 sine_filis;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);

    CREDO_GRADUS("mille opera sine filis");
    sine_filis = _mille(piscina, ZEPHYRUM, &mala);
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);

    CREDO_GRADUS("operarius unus: exitus idem");
    CREDO_AEQUALIS_I32 (_mille(piscina, I, &mala), sine_filis);
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);

    CREDO_GRADUS("quattuor operarii: exitus idem");
    CREDO_AEQUALIS_I32 (_mille(piscina, IV, &mala), sine_filis);
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);

    CREDO_GRADUS("quot nuclei minus unus: exitus idem");
    CREDO_AEQUALIS_I32 (_mille(piscina, -I, &mala), sine_filis);
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);

    piscina_destruere(piscina);
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("opifices status",
        (memoriae_index)MXXIV * MXXIV);
           Opifices* o;
     OpificesNumeri  numeri;
          Ingressus  ingressus;
    OpificisTessera  t;
    OpificisTessera  vetus;
             vacuum* exitus  = NIHIL;
            Piscina* p       = NIHIL;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.numerus = III;

    CREDO_GRADUS("argumenta prava");
    CREDO_NIHIL (opifices_creare(I, NIHIL));
    opifices_destruere(NIHIL);
    CREDO_FALSUM (opificis_abruptum(NIHIL));
    o = opifices_creare(ZEPHYRUM, piscina);
    CREDO_NECESSE (o != NIHIL);
    CREDO_AEQUALIS_I32 (opifices_mittere(NIHIL, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (opifices_mittere(o, NIHIL, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (opifices_mittere(o, _opus, NIHIL,
        magnitudo(ingressus), PISCINA_OPERIS), ZEPHYRUM);
    CREDO_AEQUALIS_I32 (opifices_mittere(o, _opus, &ingressus,
        magnitudo(ingressus), ZEPHYRUM), ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, ZEPHYRUM),
        (i32)OPIFICIS_IGNOTUM);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, 12345),
        (i32)OPIFICIS_IGNOTUM);
    CREDO_FALSUM (opifices_metere(o, ZEPHYRUM, &exitus, &p));
    CREDO_FALSUM (opifices_exspectare(o, ZEPHYRUM, I));
    opifices_abicere(o, ZEPHYRUM);
    opifices_numeri(o, NIHIL);
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.operarii, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (numeri.missa, ZEPHYRUM);

    CREDO_GRADUS("sine filis: paratum statim; messis semel");
    t = opifices_mittere(o, _opus, &ingressus, magnitudo(ingressus),
        PISCINA_OPERIS);
    CREDO_VERUM (t != ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t),
        (i32)OPIFICIS_PARATUM);
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.parata, I);
    CREDO_AEQUALIS_I32 (numeri.missa, I);
    CREDO_FALSUM (opifices_metere(o, t, NIHIL, &p));
    CREDO_FALSUM (opifices_metere(o, t, &exitus, NIHIL));
    CREDO_VERUM (opifices_metere(o, t, &exitus, &p));
    CREDO_VERUM (exitus != NIHIL && p != NIHIL);
    CREDO_FALSUM (opifices_metere(o, t, &exitus, &p));
    piscina_destruere(p);
    vetus = t;

    CREDO_GRADUS("tessera vetus ignota manet, etiam sede iterum usa");
    t = opifices_mittere(o, _opus, &ingressus, magnitudo(ingressus),
        PISCINA_OPERIS);
    CREDO_VERUM (t != ZEPHYRUM && t != vetus);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, vetus),
        (i32)OPIFICIS_IGNOTUM);
    CREDO_FALSUM (opifices_metere(o, vetus, &exitus, &p));
    opifices_abicere(o, vetus);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t),
        (i32)OPIFICIS_PARATUM);

    CREDO_GRADUS("abicere finitum: ignotum, numeri");
    opifices_abicere(o, t);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t),
        (i32)OPIFICIS_IGNOTUM);
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.parata, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (numeri.abiecta, I);

    CREDO_GRADUS("opus quod NIHIL reddit: DEFECIT, piscina traditur");
    ingressus.deficere = VERUM;
    t = opifices_mittere(o, _opus, &ingressus, magnitudo(ingressus),
        PISCINA_OPERIS);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t),
        (i32)OPIFICIS_DEFECIT);
    CREDO_VERUM (opifices_exspectare(o, t, I));
    exitus  = &ingressus;
    p       = NIHIL;
    CREDO_VERUM (opifices_metere(o, t, &exitus, &p));
    CREDO_VERUM (exitus == NIHIL && p != NIHIL);
    piscina_destruere(p);
    ingressus.deficere = FALSUM;

    CREDO_GRADUS("magnitudo 0: ingressus NIHIL operi datur");
    /* _opus ingressum legit: opus sine ingressu hic non mittitur;
     * recusatio sola magnitudinis sine indice supra probata */

    CREDO_GRADUS("post destructionem omnia recusantur");
    opifices_destruere(o);
    CREDO_AEQUALIS_I32 (opifices_mittere(o, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS), ZEPHYRUM);
    opifices_destruere(o);

    piscina_destruere(piscina);
}

/* filum alienum ordinem tangere temptat */
nomen structura {
           Opifices* o;
    OpificisTessera  tessera;
    OpificisTessera  missa;
                i32  status;
                b32  messum;
} Alienus;

interior vacuum
_alienus (
    vacuum* ctx)
{
      Alienus* a = (Alienus*)ctx;
    Ingressus  ingressus;
       vacuum* exitus  = NIHIL;
      Piscina* p       = NIHIL;

    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.numerus = I;
    a->missa   = opifices_mittere(a->o, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS);
    a->status = (i32)opifices_status(a->o, a->tessera);
    a->messum = opifices_metere(a->o, a->tessera, &exitus, &p);
    opifices_abicere(a->o, a->tessera);
}

interior vacuum
_sectio_fila (
    CredoContextus* c)
{
    Piscina* piscina = piscina_generare_dynamicum("opifices fila",
        (memoriae_index)MXXIV * MXXIV);
           Opifices* o;
     OpificesNumeri  numeri;
              Porta  porta;
          Ingressus  ingressus;
            Alienus  alienus;
             Stamen* filum;
    OpificisTessera  t[IV];
    OpificisTessera  plenum[OPIFICES_OPERA_MAXIMA];
             vacuum* exitus  = NIHIL;
            Piscina* p       = NIHIL;
                i32  k;
                i32  accepta = ZEPHYRUM;
                i32  abrupta;

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    CREDO_NECESSE (_portam(&porta));
    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.numerus  = V;
    ingressus.semen    = VII;

    CREDO_GRADUS("operarius unus: primum laborat, cetera exspectant");
    o = opifices_creare(I, piscina);
    CREDO_NECESSE (o != NIHIL);
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.operarii, I);
    ingressus.porta                = &porta;
    ingressus.abruptum_exspectare  = VERUM;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        t[k] = opifices_mittere(o, _opus, &ingressus,
            magnitudo(ingressus), PISCINA_OPERIS);
        CREDO_VERUM (t[k] != ZEPHYRUM);
    }
    CREDO_VERUM (_intraverunt(&porta, I));
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t[ZEPHYRUM]),
        (i32)OPIFICIS_LABORAT);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t[III]),
        (i32)OPIFICIS_EXSPECTAT);
    CREDO_FALSUM (opifices_metere(o, t[ZEPHYRUM], &exitus, &p));
    CREDO_FALSUM (opifices_exspectare(o, t[ZEPHYRUM], XX));
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.laborantia, I);
    CREDO_AEQUALIS_I32 (numeri.exspectantia, III);

    CREDO_GRADUS("filum alienum recusatur (R5)");
    memset(&alienus, ZEPHYRUM, magnitudo(alienus));
    alienus.o        = o;
    alienus.tessera  = t[ZEPHYRUM];
    alienus.status   = XCIX;
    alienus.messum   = VERUM;
    alienus.missa    = I;
    filum            = stamen_incipere(_alienus, &alienus);
    CREDO_NECESSE (filum != NIHIL);
    stamen_iungere(filum);
    CREDO_AEQUALIS_I32 (alienus.missa, ZEPHYRUM);
    CREDO_AEQUALIS_I32 (alienus.status, (i32)OPIFICIS_IGNOTUM);
    CREDO_FALSUM (alienus.messum);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t[ZEPHYRUM]),
        (i32)OPIFICIS_LABORAT);

    CREDO_GRADUS("abiectum exspectans numquam currit");
    opifices_abicere(o, t[II]);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t[II]),
        (i32)OPIFICIS_IGNOTUM);
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.exspectantia, II);

    CREDO_GRADUS("abiectum currens abruptum videt; exitus non datur");
    opifices_abicere(o, t[ZEPHYRUM]);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t[ZEPHYRUM]),
        (i32)OPIFICIS_IGNOTUM);
    CREDO_FALSUM (opifices_metere(o, t[ZEPHYRUM], &exitus, &p));
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.abiecta, II);
    CREDO_AEQUALIS_I32 (numeri.relicta, I);
    _portam_aperire(&porta);
    CREDO_VERUM (opifices_exspectare(o, t[I], ZEPHYRUM));
    CREDO_VERUM (opifices_exspectare(o, t[III], ZEPHYRUM));
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.relicta, ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)opifices_status(o, t[I]),
        (i32)OPIFICIS_PARATUM);
    stamen_sera_claudere(porta.sera);
    abrupta  = porta.abrupta;
    k        = porta.intraverunt;
    stamen_sera_aperire(porta.sera);
    CREDO_AEQUALIS_I32 (abrupta, I);
    /* tria intraverunt: abiectum exspectans non */
    CREDO_AEQUALIS_I32 (k, III);
    CREDO_VERUM (opifices_metere(o, t[I], &exitus, &p));
    CREDO_VERUM (exitus != NIHIL && p != NIHIL);
    CREDO_AEQUALIS_I32 (((Exitus*)exitus)->valores[IV],
        _expectatus(VII, V));
    /* primum missum primum currit: t[0] primum, t[1] alterum */
    CREDO_AEQUALIS_I32 (((Exitus*)exitus)->ordo, II);
    piscina_destruere(p);
    CREDO_VERUM (opifices_metere(o, t[III], &exitus, &p));
    CREDO_AEQUALIS_I32 (((Exitus*)exitus)->ordo, III);
    piscina_destruere(p);
    t[III] = opifices_mittere(o, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS);
    CREDO_VERUM (opifices_exspectare(o, t[III], ZEPHYRUM));
    opifices_numeri(o, &numeri);
    CREDO_AEQUALIS_I32 (numeri.abiecta, II);
    CREDO_AEQUALIS_I32 (numeri.parata, I);
    CREDO_AEQUALIS_I32 (numeri.laborantia, ZEPHYRUM);

    CREDO_GRADUS("destructio cum opere parato non messo");
    opifices_destruere(o);

    CREDO_GRADUS("capacitas: ordo plenus recusat, post messem accipit");
    stamen_sera_claudere(porta.sera);
    porta.aperta       = FALSUM;
    porta.intraverunt  = ZEPHYRUM;
    stamen_sera_aperire(porta.sera);
    o = opifices_creare(II, piscina);
    CREDO_NECESSE (o != NIHIL);
    ingressus.abruptum_exspectare = FALSUM;
    per (k = ZEPHYRUM; k < OPIFICES_OPERA_MAXIMA; k++)
    {
        plenum[k] = opifices_mittere(o, _opus, &ingressus,
            magnitudo(ingressus), PISCINA_OPERIS);
        accepta += plenum[k] ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32 (accepta, OPIFICES_OPERA_MAXIMA);
    CREDO_AEQUALIS_I32 (opifices_mittere(o, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS), ZEPHYRUM);
    _portam_aperire(&porta);
    CREDO_VERUM (opifices_exspectare(o, plenum[ZEPHYRUM], ZEPHYRUM));
    CREDO_VERUM (opifices_metere(o, plenum[ZEPHYRUM], &exitus, &p));
    piscina_destruere(p);
    CREDO_VERUM (opifices_mittere(o, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS) != ZEPHYRUM);

    CREDO_GRADUS("destructio cum operibus in omni statu");
    stamen_sera_claudere(porta.sera);
    porta.aperta = FALSUM;
    stamen_sera_aperire(porta.sera);
    ingressus.abruptum_exspectare = VERUM;
    (vacuum)opifices_mittere(o, _opus, &ingressus,
        magnitudo(ingressus), PISCINA_OPERIS);
    /* porta aperienda est ut currentia finiant: destructio ea
     * exspectat. Aperimus statim ante. */
    _portam_aperire(&porta);
    opifices_destruere(o);

    _portam_solvere(&porta);
    piscina_destruere(piscina);
}

/* gradum fili notat: statim, et donec ordinarius fiat (aut CC
 * inspectiones per portam clausam) */
nomen structura {
    b32 initio;
    b32 postea;
} GradusExitus;

interior vacuum*
_opus_gradus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ingressus* p = (constans Ingressus*)ingressus;
          GradusExitus* e = (GradusExitus*)piscina_allocare(piscina,
              magnitudo(GradusExitus));
                   i32 k;

    (vacuum)contextus;
    si (!e)
    {
        redde NIHIL;
    }
    e->initio = stamen_summissum();
    e->postea = e->initio;
    stamen_sera_claudere(p->porta->sera);
    p->porta->intraverunt++;
    stamen_signum_omnes(p->porta->signum);
    per (k = ZEPHYRUM; k < p->numerus && e->postea; k++)
    {
        (vacuum)stamen_signum_exspectare(p->porta->signum,
            p->porta->sera, X);
        e->postea = stamen_summissum();
    }
    stamen_sera_aperire(p->porta->sera);
    redde e;
}

/* paretne systema? */
interior vacuum
_filum_vacuum (
    vacuum* ctx)
{
    (vacuum)ctx;
}

interior b32
_systema_paret (
    vacuum)
{
    Stamen* s = stamen_incipere(_filum_vacuum, NIHIL);
       b32  paret;

    paret = stamen_summittere(s, VERUM);
    stamen_iungere(s);
    redde paret;
}

interior vacuum
_sectio_gradus (
    CredoContextus* c)
{
           Porta  porta;
       Ingressus  ingressus;
         Piscina* piscina = piscina_generare_dynamicum("gradus",
             PISCINA_OPERIS);
        Opifices* o      = opifices_creare(I, piscina);
             b32  paret  = _systema_paret();
             i32  k;

    (vacuum)c;
    CREDO_NECESSE (o != NIHIL && _portam(&porta));
    memset(&ingressus, ZEPHYRUM, magnitudo(ingressus));
    ingressus.porta = &porta;
    opifices_summittere(NIHIL, VERUM);

    /* 0: ab initio summissi; I: ordinarii iussi; II: iterum summissi.
     * Dum dominus exspectat semper ordinarii */
    per (k = ZEPHYRUM; k < III; k++)
    {
        OpificisTessera  t;
                 vacuum* exitus    = NIHIL;
                Piscina* p         = NIHIL;
                    b32  summissi  = paret && k != I;

        si (k > ZEPHYRUM)
        {
            opifices_summittere(o, k != I);
        }
        ingressus.numerus = CC;
        t = opifices_mittere(o, _opus_gradus, &ingressus,
            magnitudo(ingressus), PISCINA_OPERIS);
        CREDO_VERUM (_intraverunt(&porta, k + I));
        CREDO_VERUM (opifices_exspectare(o, t, ZEPHYRUM));
        CREDO_VERUM (opifices_metere(o, t, &exitus, &p));
        CREDO_NECESSE (exitus != NIHIL);
        CREDO_VERUM (((GradusExitus*)exitus)->initio == summissi);
        CREDO_VERUM (!((GradusExitus*)exitus)->postea);
        piscina_destruere(p);
    }
    CREDO_VERUM (!stamen_summissum());
    opifices_destruere(o);
    _portam_solvere(&porta);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exitus", _sectio_exitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fila", _sectio_fila, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradus", _sectio_gradus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("opifices", SECTIONES);
}
