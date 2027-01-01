/* probatio_circuli_undae.c - circuli ante undam: via licita, aurei
 * solo onere, series et nota */

#include "latina.h"
#include "credo.h"
#include "circuli_dux.h"
#include "circuli_pictura.h"
#include "circuli_undae.h"
#include "circuli_undae_constitutio.h"
#include "constitutio.h"
#include "statua_locatae.h"
#include "mundus_locus_fictus.h"

#include <stdio.h>
#include <string.h>

#define GRADUS       (1.0f / 60.0f)
#define COLUMNAE     IV
#define ORDINES      III
#define LATUS        60.0f
#define PROFUNDITAS  100.0f
#define MENSA        12.0f       /* z < 100: rupes alta */

nomen structura {
     MundusLusor l;
       UndaLusor u;
    CirculiUndae c;
     CirculiNota nota;
             i32 capti;
             i32 aurei;
             i32 aurei_positi;
             i32 finitae;
             i32 superatae;
             i32 in_aqua;        /* circuli super aquam */
             i32 extra;          /* circuli ubi vocans negat */
             i32 plurimi;
      CirculiDux dux;
             f32 murus;          /* x ultra quod vocans negat */
} Theatrum;

interior b32
_licet (
    vacuum* ctx,
       f32  x,
       f32  y,
       f32  z,
       b32  in_aere)
{
    (vacuum)y;
    (vacuum)z;
    (vacuum)in_aere;
    redde x < ((Theatrum*)ctx)->murus;
}

/* x < 60 aqua; z < 100 rupes plana, alibi humus */
interior Theatrum*
_theatrum (
    CredoContextus* c)
{
              Theatrum* t = (Theatrum*)loci_ficti_memoria(c,
                  magnitudo(Theatrum));
    LociFictiQuadratum q[COLUMNAE * ORDINES];
                   i32 k;

    (vacuum)loci_ficti_locus;
    per (k = ZEPHYRUM; k < COLUMNAE * ORDINES; k++)
    {
        f32 x = (f32)(k % COLUMNAE) * LATUS;
        f32 z = (f32)(k / COLUMNAE) * PROFUNDITAS;
        b32 a = k % COLUMNAE == ZEPHYRUM;
        f32 y = k / COLUMNAE == ZEPHYRUM ? MENSA : 0.0f;

        q[k] = loci_ficti_quadratum(x, x + LATUS, z, z + PROFUNDITAS,
            y, y, a ? STATUA_SIGNUM_AQUA : LOCI_FICTI_GRESSIBILE);
    }
    mundus_lusor_initiare(&t->l, NIHIL);
    unda_lusor_initiare(&t->u, NIHIL);
    mundus_lusor_solum_ponere(&t->l,
        mundus_solum_struere(loci_ficti_statua(c, q,
            COLUMNAE * ORDINES), c->piscina));
    t->l.oculus_liber    = FALSUM;
    t->l.forma.altitudo  = 2.0f;
    t->murus             = 1000.0f;
    circuli_undae_initiare(&t->c, NIHIL, _licet, t);
    redde t;
}

interior vacuum
_ponere (
    Theatrum* t,
         f32  x,
         f32  z,
         f32  facies)
{
    unda_lusor_purgare(&t->u, &t->l);
    (vacuum)mundus_lusor_ponere(&t->l, x, z);
    t->l.corpus.facies = facies;
}

interior vacuum
_inspicere (
    Theatrum* t)
{
    i32 stantes = circuli_undae_stantes(&t->c);
    i32 k;

    t->plurimi = stantes > t->plurimi ? stantes : t->plurimi;
    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        constans CirculusUndae* o = &t->c.circuli[k];

        si (o->status != CIRCULUS_EXSTAT)
        {
            perge;
        }
        t->in_aqua       += o->x < LATUS ? I : ZEPHYRUM;
        t->extra         += o->x >= t->murus ? I : ZEPHYRUM;
        t->aurei_positi  += o->genus == CIRCULUS_AUREUS ? I : ZEPHYRUM;
    }
}

interior vacuum
_gradi (
    Theatrum* t,
         i32  n,
         b32  petit)
{
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        si (petit)
        {
            circuli_dux_agere(&t->dux, &t->c, &t->u, &t->l);
        }
        (vacuum)unda_lusor_curare(&t->u, &t->l, GRADUS);
        mundus_lusor_gradi(&t->l, GRADUS);
        (vacuum)circuli_undae_curare(&t->c, &t->nota, &t->u, &t->l,
            GRADUS);
        si (t->c.captus >= ZEPHYRUM)
        {
            t->capti++;
            t->aurei += t->c.circuli[t->c.captus].genus
                == CIRCULUS_AUREUS ? I : ZEPHYRUM;
        }
        t->finitae    += t->c.finita ? I : ZEPHYRUM;
        t->superatae  += t->c.superavit ? I : ZEPHYRUM;
        _inspicere(t);
    }
}

interior vacuum
_sectio_via (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         i32  k;

    CREDO_GRADUS("sine unda nulli circuli");
    _ponere(t, 150.0f, 280.0f, 180.0f);
    _gradi(t, XXX, FALSUM);
    CREDO_AEQUALIS_I32(circuli_undae_stantes(&t->c), ZEPHYRUM);

    CREDO_GRADUS("in unda pauci ante personam, non prope");
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, C, FALSUM);
    CREDO_VERUM(circuli_undae_stantes(&t->c) >= III);
    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        constans CirculusUndae* o = &t->c.circuli[k];

        si (o->status == CIRCULUS_EXSTAT)
        {
            CREDO_VERUM(o->z < t->u.z);
            CREDO_F32_PROXIMUS(o->directio[ZEPHYRUM]
                * o->directio[ZEPHYRUM] + o->directio[I]
                * o->directio[I] + o->directio[II]
                * o->directio[II], 1.0f, 0.001f);
        }
    }

    CREDO_GRADUS("qui viam sequitur circulos capit");
    _gradi(t, CD, VERUM);
    CREDO_VERUM(t->capti >= V);
    CREDO_VERUM(t->plurimi <= XII);
    CREDO_AEQUALIS_I32(t->in_aqua, ZEPHYRUM);

    CREDO_GRADUS("unda finita: circuli evanescunt, series numeratur");
    unda_lusor_desinere(&t->u);
    _gradi(t, C, FALSUM);
    CREDO_AEQUALIS_I32(circuli_undae_stantes(&t->c), ZEPHYRUM);
    CREDO_VERUM(t->finitae >= I);
    CREDO_VERUM(t->nota.puncta > ZEPHYRUM);
    CREDO_VERUM(t->nota.catena > ZEPHYRUM);
    CREDO_FALSUM(circuli_undae_curare(&t->c, &t->nota, &t->u, &t->l,
        GRADUS));
}

interior vacuum
_sectio_vetita (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("ad aquam versus: via ab ea declinat");
    _ponere(t, 110.0f, 200.0f, 270.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, CC, VERUM);
    CREDO_VERUM(t->plurimi > ZEPHYRUM);
    CREDO_AEQUALIS_I32(t->in_aqua, ZEPHYRUM);

    CREDO_GRADUS("quod vocans negat vitatur");
    circuli_undae_purgare(&t->c);
    CREDO_AEQUALIS_I32(circuli_undae_stantes(&t->c), ZEPHYRUM);
    t->plurimi  = ZEPHYRUM;
    t->murus    = 170.0f;
    _ponere(t, 110.0f, 200.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, CC, VERUM);
    CREDO_VERUM(t->plurimi > ZEPHYRUM);
    CREDO_AEQUALIS_I32(t->extra, ZEPHYRUM);

    CREDO_GRADUS("nihil licet: nulli circuli, unda pergit");
    circuli_undae_purgare(&t->c);
    t->plurimi  = ZEPHYRUM;
    t->murus    = -1.0f;
    _ponere(t, 150.0f, 250.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, C, FALSUM);
    CREDO_AEQUALIS_I32(t->plurimi, ZEPHYRUM);
    CREDO_VERUM(unda_lusor_vehitur(&t->u));

    CREDO_GRADUS("ars exstincta");
    circuli_undae_purgare(&t->c);
    t->murus           = 1000.0f;
    t->c.mores.activi  = FALSUM;
    _gradi(t, C, FALSUM);
    CREDO_AEQUALIS_I32(t->plurimi, ZEPHYRUM);
}

/* quot circuli ex XXX secundis a tam sero verso capiantur, et quot
 * omittantur */
interior vacuum
_sero_vehi (
     CredoContextus* c,
                f32  mora,
                f32  spatium,
                i32* capti,
                i32* omissi)
{
    Theatrum* t = _theatrum(c);
         i32  k;
         i32  i;

    t->c.mores.spatium  = spatium;
    t->dux.sine_onere   = VERUM;
    t->dux.mora         = mora;
    *omissi             = ZEPHYRUM;
    _ponere(t, 150.0f, 280.0f, 90.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    per (k = ZEPHYRUM; k < MDCCC; k++)
    {
        _gradi(t, I, VERUM);
        per (i = ZEPHYRUM; i < CIRCULI_MAXIMI; i++)
        {
            /* gradu primo tantum: aetas nulla est; aurei sine onere
             * semper omittuntur */
            *omissi += t->c.circuli[i].status == CIRCULUS_OMISSUS
                && t->c.circuli[i].genus == CIRCULUS_CAERULEUS
                && t->c.circuli[i].aetas <= 0.0f ? I : ZEPHYRUM;
        }
    }
    *capti = t->capti;
    imprimere("mora %.2f spatium %.0f: capti %d, omissi %d\n",
        (f64)mora, (f64)spatium, (integer)*capti, (integer)*omissi);
}

interior vacuum
_sectio_sero (
    CredoContextus* c)
{
    f32 spatium = circuli_undae_mores_ordinarii().spatium;
    i32 capti;
    i32 omissi;

    CREDO_GRADUS("qui statim vertitur omnes capit");
    _sero_vehi(c, 0.0f, spatium, &capti, &omissi);
    CREDO_VERUM(capti >= XII);
    CREDO_AEQUALIS_I32(omissi, ZEPHYRUM);

    CREDO_GRADUS("qui 0.6 s sero vertitur quoque");
    _sero_vehi(c, 0.6f, spatium, &capti, &omissi);
    CREDO_VERUM(capti >= XII);
    CREDO_AEQUALIS_I32(omissi, ZEPHYRUM);
}

interior vacuum
_sectio_aurei (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);

    CREDO_GRADUS("ante rupem aurei stant; sine onere non capiuntur");
    t->dux.sine_onere = VERUM;
    _ponere(t, 150.0f, 215.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, D, VERUM);
    CREDO_VERUM(t->aurei_positi > ZEPHYRUM);
    CREDO_AEQUALIS_I32(t->aurei, ZEPHYRUM);

    CREDO_GRADUS("onere pleno capiuntur");
    circuli_undae_purgare(&t->c);
    t->dux.sine_onere  = FALSUM;
    t->dux.saltus      = ZEPHYRUM;
    _ponere(t, 150.0f, 215.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, DCC, VERUM);
    CREDO_AEQUALIS_I32(t->dux.saltus, t->c.saltus);
    CREDO_VERUM(t->aurei >= II);
}

/* circulus manu factus ante personam */
interior vacuum
_circulum_ante (
    Theatrum* t,
         f32  spatium)
{
    CirculusUndae* o = &t->c.circuli[ZEPHYRUM];

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->status        = CIRCULUS_EXSTAT;
    o->x             = t->u.x;
    o->y             = t->u.y + 1.0f;
    o->z             = t->u.z - spatium;
    o->directio[II]  = -1.0f;
    o->radius        = 2.0f;
}

interior vacuum
_sectio_series (
    CredoContextus* c)
{
    Theatrum* t = _theatrum(c);
         i32  k;

    CREDO_GRADUS("puncta, multiplicator, tempus brevius");
    t->murus        = -1.0f;    /* solum circuli manu facti */
    t->nota.puncta  = LXV;
    _ponere(t, 150.0f, 290.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, XXX, FALSUM);
    per (k = ZEPHYRUM; k < V; k++)
    {
        _circulum_ante(t, 1.0f);
        _gradi(t, VI, FALSUM);
        CREDO_AEQUALIS_I32(t->capti, k + I);
    }
    CREDO_AEQUALIS_S32(t->c.puncta, L);
    CREDO_AEQUALIS_S32(circuli_undae_multiplicator(&t->c), II);
    CREDO_F32_PROXIMUS(t->c.tempus_summum, 5.1f, 0.001f);
    CREDO_AEQUALIS_I32(t->superatae, ZEPHYRUM);
    CREDO_AEQUALIS_S32(t->c.meta, LXV);

    CREDO_GRADUS("meta semel superatur");
    per (k = ZEPHYRUM; k < II; k++)
    {
        _circulum_ante(t, 1.0f);
        _gradi(t, VI, FALSUM);
    }
    CREDO_AEQUALIS_S32(t->c.puncta, XC);
    CREDO_AEQUALIS_I32(t->superatae, I);
    CREDO_VERUM(t->c.superata);
    CREDO_AEQUALIS_S32(t->nota.puncta, LXV);

    CREDO_GRADUS("circulus omissus nihil finit, tempus exactum finit");
    _circulum_ante(t, -5.0f);
    _gradi(t, I, FALSUM);
    CREDO_AEQUALIS_S32((s32)t->c.circuli[ZEPHYRUM].status,
        (s32)CIRCULUS_OMISSUS);
    CREDO_AEQUALIS_I32(t->finitae, ZEPHYRUM);
    _gradi(t, CCC, FALSUM);
    CREDO_AEQUALIS_I32(t->finitae, I);
    CREDO_AEQUALIS_S32(t->nota.puncta, XC);
    CREDO_AEQUALIS_S32(t->nota.catena, VII);
    CREDO_AEQUALIS_S32(t->c.puncta, ZEPHYRUM);

    CREDO_GRADUS("sine catenis: nec tempus nec multiplicator");
    t->c.mores.catenae  = FALSUM;
    t->capti            = ZEPHYRUM;
    _ponere(t, 150.0f, 290.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, X, FALSUM);
    per (k = ZEPHYRUM; k < VI; k++)
    {
        _circulum_ante(t, 1.0f);
        _gradi(t, VI, FALSUM);
    }
    _gradi(t, CCC, FALSUM);
    CREDO_AEQUALIS_S32(t->c.puncta, LX);
    CREDO_AEQUALIS_I32(t->finitae, I);
}

interior vacuum
_sectio_pictura (
    CredoContextus* c)
{
          Theatrum* t      = _theatrum(c);
    CirculiPictura* p      = circuli_picturam_creare(c->piscina);
     StatuaLocatae* index  = statua_locatae_creare(c->piscina, CCLVI);

    CREDO_NECESSE(p != NIHIL);
    CREDO_GRADUS("nulli circuli: nihil pingitur");
    CREDO_AEQUALIS_I32(circuli_picturam_locare(p, &t->c, index),
        ZEPHYRUM);

    CREDO_GRADUS("stans pingitur, captus scintillat, deinde nihil");
    t->murus = -1.0f;
    _ponere(t, 150.0f, 290.0f, 180.0f);
    CREDO_VERUM(unda_lusor_incipere(&t->u, &t->l));
    _gradi(t, X, FALSUM);
    _circulum_ante(t, 1.0f);
    t->c.circuli[ZEPHYRUM].aetas = 1.0f;
    CREDO_AEQUALIS_I32(circuli_picturam_locare(p, &t->c, index), I);
    fac
    {
        _gradi(t, I, FALSUM);
        (vacuum)circuli_picturam_gradui(p, &t->c, GRADUS);
    } dum (t->capti == ZEPHYRUM);
    CREDO_VERUM(circuli_picturam_locare(p, &t->c, index) > X);
    circuli_picturam_purgare(p);
    circuli_undae_purgare(&t->c);
    CREDO_AEQUALIS_I32(circuli_picturam_locare(p, &t->c, index),
        ZEPHYRUM);
    CREDO_VERUM(circuli_picturam_creare(NIHIL) == NIHIL);
}

interior vacuum
_sectio_constitutio (
    CredoContextus* c)
{
          Constitutio* tabula  = constitutio_creare(c->piscina);
    CirculiUndaeMores  mores   = circuli_undae_mores_ordinarii();
     ConstitutioCausa  causa;

    CREDO_GRADUS("valores ordinarii in tabula iidem sunt");
    CREDO_VERUM(circuli_undae_constitutio_instituere(tabula, &mores,
        &causa));
    constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM(mores.activi);
    CREDO_VERUM(mores.catenae);
    CREDO_F32_PROXIMUS(mores.spatium, 22.0f, 0.001f);
    CREDO_F32_PROXIMUS(mores.tempus, 5.5f, 0.001f);
    constitutio_destruere(tabula);
}

interior vacuum
_sectio_nota (
    CredoContextus* c)
{
    CirculiNota nota;
      character linea[CIRCULI_NOTAE_LITTERAE];

    CREDO_GRADUS("linea et retro");
    nota.puncta = 12345;
    nota.catena = XLII;
    circuli_notam_scribere(&nota, linea);
    memset(&nota, ZEPHYRUM, magnitudo(nota));
    CREDO_VERUM(circuli_notam_legere(&nota, chorda_ex_literis(linea,
        c->piscina)));
    CREDO_AEQUALIS_S32(nota.puncta, 12345);
    CREDO_AEQUALIS_S32(nota.catena, XLII);

    CREDO_GRADUS("linea laesa: nihil");
    CREDO_FALSUM(circuli_notam_legere(&nota, chorda_ex_literis(
        "2 5 5", c->piscina)));
    CREDO_AEQUALIS_S32(nota.puncta, ZEPHYRUM);
    CREDO_FALSUM(circuli_notam_legere(&nota, chorda_ex_literis(
        "1 -5 5", c->piscina)));
    CREDO_FALSUM(circuli_notam_legere(&nota, chorda_ex_literis("",
        c->piscina)));
    circuli_notam_scribere(&nota, linea);
    CREDO_AEQUALIS_I32((i32)strlen(linea), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "via", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vetita", _sectio_vetita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sero", _sectio_sero, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aurei", _sectio_aurei, NIHIL, NIHIL, NIHIL, NIHIL },
    { "series", _sectio_series, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pictura", _sectio_pictura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constitutio", _sectio_constitutio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "nota", _sectio_nota, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("circuli_undae", SECTIONES);
}
