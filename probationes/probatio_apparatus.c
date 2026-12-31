/* probatio_apparatus.c - regulae rerum cotidianarum in loco parvo quod
 * oppidum non est: duae domus in plano, via inter eas. Tum oppidum
 * verum, et stilus alius eisdem positionibus */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "apparatus.h"
#include "apparatus_italicus.h"
#include "oppidum.h"
#include "oppidum_apparatus.h"
#include "oppidum_clivus.h"
#include "oppidum_facies.h"
#include <string.h>

#define U        APPARATUS_UNITAS
#define DIRECTIO APPARATUS_DIRECTIO
#define SEMINA   CC

nomen structura {
         ApparatusLocus locus;
        ApparatusParies parietes[VIII];
      ApparatusApertura aperturae[VI];
         ApparatusDomus domus[II];
           ApparatusVia viae[I];
     ApparatusOccupatum occupata[I];
} Vicus;

/* domus: x -6 .. 6; z -10 .. 0 et 4 .. 14 */
interior s32
_solum (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde ZEPHYRUM;
}

interior s32
_spatium (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    s32 d_x = (x < ZEPHYRUM ? -x : x) - VI * U;
    s32 d_z = z <= II * U ? z : IV * U - z;

    (vacuum)datum;
    d_z = z < -V * U ? -X * U - z : z > IX * U ? z - XIV * U : d_z;
    redde d_x > d_z ? d_x < ZEPHYRUM ? ZEPHYRUM : d_x : d_z < ZEPHYRUM
        ? ZEPHYRUM : d_z;
}

interior vacuum
_vicum_parare (
    Vicus* v,
      i32  semen)
{
    hic_manens constans s32 SOLES[APPARATUS_SOLES][III] = {
        { 724, 593, 415 }, { 0, 839, 587 }, { -724, 593, 415 }
    };
    s32 k;

    memset(v, ZEPHYRUM, magnitudo(*v));
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        ApparatusParies* w      = &v->parietes[k];
                    s32  z0     = k < IV ? -X * U : IV * U;
                    s32  z1     = z0 + X * U;
                    s32  latus  = k & III;

        w->x[ZEPHYRUM]  = latus == I ? VI * U : -VI * U;
        w->x[I]         = latus == III ? -VI * U : VI * U;
        w->z[ZEPHYRUM]  = latus == II ? z1 : z0;
        w->z[I]         = latus == ZEPHYRUM ? z0 : z1;
        w->d_x = latus == I ? DIRECTIO : latus
            == III ? -DIRECTIO : ZEPHYRUM;
        w->d_z          = latus == II ? DIRECTIO : latus
            == ZEPHYRUM ? -DIRECTIO
            : ZEPHYRUM;
        w->summum     = VIII * U;
        w->subgrunda  = latus & I ? ZEPHYRUM : XXXVIII;
        w->domus      = k / IV;
    }
    per (k = ZEPHYRUM; k < VI; k++)
    {
        hic_manens constans s32  PARIETES[VI]  = { 2, 4, 6, 2, 2, 6 };
              ApparatusApertura* a             = &v->aperturae[k];

        a->paries    = PARIETES[k];
        a->x         = k == III ? -III * U : k == IV ? III * U
            : ZEPHYRUM;
        a->z         = v->parietes[a->paries].z[ZEPHYRUM];
        a->y         = k < III ? ZEPHYRUM : V * U + U / II;
        a->latitudo  = k < III ? XCVI : LIV;
        a->altitudo  = k < III ? III * U : LX;
        a->genus     = k < III ? APPARATUS_IANUA : APPARATUS_FENESTRA;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        v->domus[k].semen     = semen * II + (i32)k;
        v->domus[k].caminus   = VERUM;
        v->domus[k].habitata  = VERUM;
    }
    v->viae[ZEPHYRUM].a_x     = -XX * U;
    v->viae[ZEPHYRUM].b_x     = XX * U;
    v->viae[ZEPHYRUM].a_z     = II * U;
    v->viae[ZEPHYRUM].b_z     = II * U;
    v->viae[ZEPHYRUM].libera  = LXXVII;
    v->viae[ZEPHYRUM].semi    = LXXVII;
    v->locus.semen            = semen;
    memcpy(v->locus.soles, SOLES, magnitudo(SOLES));
    v->locus.parietum     = VIII;
    v->locus.parietes     = v->parietes;
    v->locus.aperturarum  = VI;
    v->locus.aperturae    = v->aperturae;
    v->locus.domuum       = II;
    v->locus.domus        = v->domus;
    v->locus.viarum       = I;
    v->locus.viae         = v->viae;
    v->locus.occupata     = v->occupata;
    v->locus.solum        = _solum;
    v->locus.spatium      = _spatium;
}

/* per semina: quot res usus cuiusque; -I si via clauditur */
interior s32
_numerare (
    Vicus* v,
      i32  usus)
{
    Piscina* piscina  = piscina_generare_dynamicum("vicus", I << XX);
        s32  numerus  = ZEPHYRUM;
        s32  vitia    = ZEPHYRUM;
        i32  semen;
        s32  i;

    per (semen = I; semen <= SEMINA; semen++)
    {
        ApparatusPositiones* p;

        v->domus[ZEPHYRUM].semen = semen * II;
        v->domus[I].semen = semen * II + I;
        v->locus.semen = semen;
        p = apparatus_struere(piscina, &v->locus);
        vitia += !p || apparatus_iudicare(&v->locus, p) != ZEPHYRUM;
        per (i = ZEPHYRUM; p && i < p->numerus; i++)
        {
            numerus += p->res[i].usus == usus;
        }
    }
    piscina_destruere(piscina);
    redde vitia ? -I : numerus;
}

interior vacuum
_sectio_sol (
    CredoContextus* c)
{
    Vicus v;
      s32 horae[APPARATUS_SOLES];
      s32 k;

    (vacuum)c;
    _vicum_parare(&v, I);
    /* paries meridianus domus secundae patet: sol totus */
    CREDO_VERUM(apparatus_sol(&v.locus, ZEPHYRUM, U, XIV * U, ZEPHYRUM,
        DIRECTIO, horae) > DIRECTIO / III);
    per (k = ZEPHYRUM; k < APPARATUS_SOLES; k++)
    {
        CREDO_VERUM(horae[k] > ZEPHYRUM);
    }
    /* septentrio numquam */
    CREDO_AEQUALIS_S32(apparatus_sol(&v.locus, ZEPHYRUM, U, -X * U,
        ZEPHYRUM, -DIRECTIO, horae), ZEPHYRUM);
    /* domus adversa meridie viam angustam obumbrat, donec tollitur */
    (vacuum)apparatus_sol(&v.locus, ZEPHYRUM, U, ZEPHYRUM, ZEPHYRUM,
        DIRECTIO,
        horae);
    CREDO_AEQUALIS_S32(horae[I], ZEPHYRUM);
    v.locus.parietum = IV;
    CREDO_VERUM(apparatus_sol(&v.locus, ZEPHYRUM, U, ZEPHYRUM, ZEPHYRUM,
        DIRECTIO, horae) > DIRECTIO / III);
    /* oriens mane, occidens post meridiem */
    CREDO_VERUM(apparatus_sol(&v.locus, VI * U, U, -V * U, DIRECTIO,
        ZEPHYRUM,
        horae) > ZEPHYRUM);
    CREDO_VERUM(horae[ZEPHYRUM] > ZEPHYRUM && horae[II] == ZEPHYRUM);
}

interior vacuum
_sectio_causae (
    CredoContextus* c)
{
    Vicus v;
      s32 k;

    (vacuum)c;
    _vicum_parare(&v, I);
    CREDO_VERUM(_numerare(&v, APPARATUS_LIGNA) > SEMINA / IV);
    CREDO_VERUM(_numerare(&v, APPARATUS_SEDES) > ZEPHYRUM);
    CREDO_VERUM(_numerare(&v, APPARATUS_LINTEA) > ZEPHYRUM);
    CREDO_VERUM(_numerare(&v, APPARATUS_HEDERA) > ZEPHYRUM);
    CREDO_AEQUALIS_S32(_numerare(&v, APPARATUS_PUTEUS), ZEPHYRUM);
    /* sine camino nulla ligna */
    v.domus[ZEPHYRUM].caminus = v.domus[I].caminus = FALSUM;
    CREDO_AEQUALIS_S32(_numerare(&v, APPARATUS_LIGNA), ZEPHYRUM);
    /* officina res domesticas non habet */
    v.domus[ZEPHYRUM].habitata = v.domus[I].habitata = FALSUM;
    CREDO_AEQUALIS_S32(_numerare(&v, APPARATUS_OLLA), ZEPHYRUM);
    CREDO_AEQUALIS_S32(_numerare(&v, APPARATUS_LINTEA), ZEPHYRUM);
    /* sine sole nulli flores, nulla capparis, nulla lintea */
    _vicum_parare(&v, I);
    CREDO_VERUM(_numerare(&v, APPARATUS_LABRUM) > ZEPHYRUM);
    CREDO_VERUM(_numerare(&v, APPARATUS_CAPPARIS) > ZEPHYRUM);
    memset(v.locus.soles, ZEPHYRUM, magnitudo(v.locus.soles));
    per (k = APPARATUS_LABRUM; k <= APPARATUS_LINTEA; k++)
    {
        CREDO_AEQUALIS_S32(_numerare(&v, (i32)k), ZEPHYRUM);
    }
    CREDO_AEQUALIS_S32(_numerare(&v, APPARATUS_CAPPARIS), ZEPHYRUM);
}

interior vacuum
_sectio_occupata (
    CredoContextus* c)
{
     Piscina* piscina = piscina_generare_dynamicum("occupata", I << XX);
       Vicus  v;
         i32  semen;
         s32  i;
         s32  intus = ZEPHYRUM;
         s32  prius = ZEPHYRUM;

    (vacuum)c;
    _vicum_parare(&v, I);
    v.occupata[ZEPHYRUM].paries    = II;
    v.occupata[ZEPHYRUM].t1        = XII * U;
    v.occupata[ZEPHYRUM].altitudo  = III * U;
    per (semen = I; semen <= SEMINA * II; semen++)
    {
        ApparatusPositiones* p;

        v.locus.occupatorum      = semen > SEMINA ? I : ZEPHYRUM;
        v.domus[ZEPHYRUM].semen  = (semen - I) % SEMINA;
        p                        = apparatus_struere(piscina, &v.locus);
        CREDO_NON_NIHIL(p);
        per (i = ZEPHYRUM; p && i < p->numerus; i++)
        {
            /* res in solo ad parietem II (z = 0) */
            b32 ibi = p->res[i].y < U && p->res[i].z > ZEPHYRUM
                && p->res[i].z < U;

            intus += ibi && semen > SEMINA;
            prius += ibi && semen <= SEMINA;
        }
    }
    CREDO_VERUM(prius > ZEPHYRUM);
    CREDO_AEQUALIS_S32(intus, ZEPHYRUM);
    piscina_destruere(piscina);
}

nomen structura {
    s32* vocata;
} Numerator;

/* stilus alius: ligna solum novit */
interior b32
_ligna_sola (
              constans vacuum* datum,
    constans ApparatusPositio* e,
               StatuaStructor* pictura,
               StatuaStructor* gressus)
{
    (vacuum)pictura;
    (vacuum)gressus;
    (*((constans Numerator*)datum)->vocata)++;
    redde e->usus == APPARATUS_LIGNA;
}

interior vacuum
_sectio_oppida (
    CredoContextus* c)
{
    i32 semen;

    (vacuum)c;
    per (semen = I; semen <= X; semen++)
    {
        Piscina* piscina = piscina_generare_dynamicum("oppida", I
            << XX);
           OppidumPraecepta  praecepta = oppidum_praecepta_ordinaria();
              OppidumClivus  clivus;
                    Oppidum* o;
                OppidumRete* rete;
             ApparatusLocus  locus;
        ApparatusPositiones* p;
        ApparatusPositiones* q;
                  character  linea[APPARATUS_LINEA];
                        s32  k;

        praecepta.semen  = semen;
        clivus.semen     = semen;
        o     = oppidum_struere(piscina, &praecepta,
            oppidum_clivi_altitudo, &clivus);
        rete  = oppidum_rete_nudum_struere(piscina, o);
        p     = oppidum_apparatum_struere(piscina, o, rete, &locus);
        q     = oppidum_apparatum_struere(piscina, o, rete, NIHIL);
        CREDO_NON_NIHIL(p);
        CREDO_NON_NIHIL(q);
        si (!p || !q)
        {
            piscina_destruere(piscina);
            redde;
        }
        CREDO_VERUM(p->numerus > L && p->numerus < p->capacitas);
        CREDO_AEQUALIS_S32(apparatus_iudicare(&locus, p), ZEPHYRUM);
        CREDO_AEQUALIS_S32(p->numerus, q->numerus);
        CREDO_AEQUALIS_S32(memcmp(p->res, q->res,
            (memoriae_index)p->numerus * magnitudo(ApparatusPositio)),
                ZEPHYRUM);
        per (k = ZEPHYRUM; k < p->numerus; k++)
        {
            apparatus_causam_scribere(&p->res[k], linea);
            CREDO_VERUM(strlen(linea) < APPARATUS_LINEA);
        }
        si (semen == I)
        {
             StatuaStructor* s = statua_structor_creare(piscina);
            ApparatusStilus  stilus;
                        s32  vocata  = ZEPHYRUM;
                        s32  ligna   = ZEPHYRUM;
                  Numerator  numerator;

            per (k = ZEPHYRUM; k < p->numerus; k++)
            {
                ligna += p->res[k].usus == APPARATUS_LIGNA;
            }
            memset(&stilus, ZEPHYRUM, magnitudo(stilus));
            CREDO_AEQUALIS_S32(apparatus_pingere(&stilus, p->res,
                p->numerus, s, NIHIL), ZEPHYRUM);
            numerator.vocata                  = &vocata;
            stilus.datum                      = &numerator;
            stilus.responsa[APPARATUS_LIGNA]  = _ligna_sola;
            CREDO_AEQUALIS_S32(apparatus_pingere(&stilus, p->res,
                p->numerus, s, NIHIL), ligna);
            CREDO_AEQUALIS_S32(vocata, ligna);
        }
        piscina_destruere(piscina);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sol", _sectio_sol, NIHIL, NIHIL, NIHIL, NIHIL },
    { "causae", _sectio_causae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "occupata", _sectio_occupata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "oppida", _sectio_oppida, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("apparatus", SECTIONES);
}
