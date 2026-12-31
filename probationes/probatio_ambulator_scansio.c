/* probatio_ambulator_scansio.c - lusor in solo vero ambulat, salit,
 * scandit
 *
 * Locus: tabula plana in pineto; paries VIII unitates latus cum duabus
 * trabibus (summum V), iuxta scamnum unius unitatis altum. Fila nulla:
 * regio in vocatu ipso struitur, cursus iterum idem est. */

#include "ambulator_scansio.h"
#include "fenestra_tempus.h"
#include "ambulator_silva.h"
#include "credo.h"
#include "heros.h"
#include "heros_plagula.h"
#include "mundus.h"
#include "mundus_forma.h"
#include "mundus_lusor.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include "terrenum_tesserae.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define DT       (1.0f / 60.0f)
#define LOCUS_X  40.0f
#define LOCUS_Z  (-60.0f)
#define FRONS    LOCUS_Z      /* frons parietis; lusor in +z */
#define SCAMNUM  12.0f        /* x scamni a pariete */
#define VECTOR(x, y, z)  stereometria_vector((x), (y), (z))

nomen structura {
     TerrenumTesserae* tesserae;
          MundusLusor  lusor;
     AmbulatorScansio  scansio;
              Piscina* quadri;
                  f32  basis;
                  s64  ms;
} Ludus;

interior f32
_planum (
    constans vacuum* ctx,
                f32  x,
                f32  z)
{
    (vacuum)ctx;
    (vacuum)x;
    (vacuum)z;
    redde 0.0f;
}

interior Statua*
_murum_struere (
    Piscina* piscina)
{
    StatuaStructor* s = statua_structor_creare(piscina);
               s32  m = statua_structor_materia(s, 200.0f, 200.0f,
                   200.0f, FALSUM);

    statua_structor_capsa(s, m, VECTOR(0.0f, -1.0f, -2.0f), VECTOR(8.0f,
        6.0f, 4.0f));
    statua_structor_capsa(s, m, VECTOR(0.0f, 1.8f, 0.0f), VECTOR(6.0f,
        0.2f, 0.4f));
    statua_structor_capsa(s, m, VECTOR(0.0f, 3.5f, 0.0f), VECTOR(6.0f,
        0.2f, 0.4f));
    statua_structor_capsa(s, m, VECTOR(SCAMNUM, -1.0f, -2.0f),
        VECTOR(8.0f, 2.0f, 4.0f));
    redde statua_structor_finire(s);
}

/* lusor cum figura @via ante parietem, @procul ab eo */
interior Ludus*
_ludum_struere (
        CredoContextus* c,
    constans character* via,
                   f32  x,
                   f32  procul)
{
                Ludus* l = (Ludus*)piscina_allocare(c->piscina,
                    magnitudo(Ludus));
        TerrenumRegio* r = (TerrenumRegio*)piscina_allocare(c->piscina,
            magnitudo(TerrenumRegio));
    TerrenumTesseraeOpus  opus;
                  Statua* murus = _murum_struere(c->piscina);
           StatuaFructus  f     = statua_glb_legere(heros_plagula(via,
               c->piscina), c->piscina);
               chorda* tituli = (chorda*)piscina_allocare(c->piscina,
                   (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));
                   i32 k;

    memset(l, ZEPHYRUM, magnitudo(*l));
    CREDO_NECESSE(f.successus);
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
            c->piscina);
    }
    *r = ambulator_regio(VII, TERRENUM_PLAGA_PINETUM);
    r->formae[ZEPHYRUM].altitudo = _planum;
    r->formae[ZEPHYRUM].x = LOCUS_X;
    r->formae[ZEPHYRUM].z = LOCUS_Z;
    r->formae[ZEPHYRUM].radius = 30.0f;
    r->formae[ZEPHYRUM].margo = 10.0f;
    r->formae[ZEPHYRUM].basis = 40.0f;
    r->formae[ZEPHYRUM].area_rerum = 30.0f;
    l->basis = 40.0f;
    opus.pictura = murus;
    opus.gressus = murus;
    opus.locatio      = stereometria_translatio(VECTOR(LOCUS_X,
        l->basis,
        FRONS));
    l->quadri    = piscina_generare_dynamicum("quadrum", I << XX);
    l->tesserae  = terrenum_tesserae_creare(r, I, I, c->piscina);
    CREDO_NECESSE(l->tesserae != NIHIL);
    CREDO_AEQUALIS_I32(terrenum_tesserae_opera_ponere(l->tesserae,
        &opus, I), I);
    (vacuum)terrenum_tesserae_curare(l->tesserae, LOCUS_X, LOCUS_Z, IX);
    mundus_lusor_initiare(&l->lusor, NIHIL);
    mundus_lusor_solum_ponere(&l->lusor, terrenum_tesserae_solum(
        l->tesserae));
    l->lusor.forma    = mundus_forma(f.statua, l->quadri);
    l->lusor.positum  = mundus_lusor_ponere(&l->lusor, LOCUS_X + x,
        FRONS + procul);
    CREDO_NECESSE(l->lusor.positum);
    CREDO_F32_PROXIMUS(l->lusor.corpus.y, l->basis, 0.05f);
    CREDO_NECESSE(ambulator_scansionem_initiare(&l->scansio, c->piscina,
        l->tesserae, ZEPHYRUM));
    ambulator_scansionem_personae(&l->scansio, f.statua, tituli, I);
    CREDO_VERUM(l->scansio.figura_valet);
    redde l;
}

interior vacuum
_ludum_solvere (
    Ludus* l)
{
    ambulator_scansionem_destruere(&l->scansio);
    terrenum_tesserae_destruere(l->tesserae);
    piscina_destruere(l->quadri);
}

/* baculus in directionem MUNDI (x, z); ut ludus gradum facit */
interior vacuum
_gradi (
    Ludus* l,
      f32  x,
      f32  z,
      b32  bulla)
{
    MundusLusor* u = &l->lusor;
            f32  dx;
            f32  dz;
            f32  s_x;
            f32  s_z;

    /* bases baculi ex lusore ipso */
    u->manus_dextrorsum  = 1.0f;
    u->manus_sursum      = 0.0f;
    (vacuum)mundus_lusor_intentum(u, &dx, &dz);
    u->manus_dextrorsum  = 0.0f;
    u->manus_sursum      = 1.0f;
    (vacuum)mundus_lusor_intentum(u, &s_x, &s_z);
    u->manus_dextrorsum  = x * dx + z * dz;
    u->manus_sursum      = x * s_x + z * s_z;
    si (bulla && !u->saltus_manus)
    {
        u->corpus.salire_vult = VERUM;
    }
    u->saltus_manus = bulla;
    (vacuum)ambulator_scansionem_curare(&l->scansio, u, DT);
    mundus_lusor_gradi(u, DT);
    l->ms += XVI;
}

interior vacuum
_agere (
    Ludus* l,
      f32  x,
      f32  z,
      b32  bulla,
      i32  quot)
{
    dum (quot-- > ZEPHYRUM)
    {
        _gradi(l, x, z, bulla);
    }
}

interior i32
_prehensiones (
    constans Ludus* l)
{
    redde l->scansio.numeri.prehensiones;
}

interior vacuum
_sectio_abstinentia (
    CredoContextus* c)
{
    Ludus* l = _ludum_struere(c, "statuae/fox-remade.glb", 0.0f, 4.0f);
      i32  k;
      i32  semen = 12345;

    CREDO_GRADUS("in murum ambulat et currit: nihil");
    _agere(l, 0.0f, -1.0f, FALSUM, 200u);
    l->lusor.cursus_manus = VERUM;
    _agere(l, 0.0f, -1.0f, FALSUM, 200u);
    CREDO_AEQUALIS_I32(_prehensiones(l), ZEPHYRUM);
    CREDO_AEQUALIS_I32(l->scansio.numeri.regiones, ZEPHYRUM);

    CREDO_GRADUS("ad murum breviter salit (bulla dimissa): nihil");
    per (k = ZEPHYRUM; k < XX; k++)
    {
        _agere(l, 0.0f, -1.0f, VERUM, X);
        _agere(l, 0.0f, -1.0f, FALSUM, 50u);
    }
    CREDO_AEQUALIS_I32(_prehensiones(l), ZEPHYRUM);

    CREDO_GRADUS("bulla tenta sed iuxta murum aut a muro: nihil");
    l->lusor.cursus_manus = FALSUM;
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        (vacuum)mundus_lusor_ponere(&l->lusor, LOCUS_X, FRONS + 0.7f);
        _agere(l, k & I ? 1.0f : -1.0f, 0.0f, VERUM, 50u);
        _agere(l, 0.0f, 0.0f, FALSUM, II);
        _agere(l, 0.0f, 0.0f, VERUM, 50u);
        _agere(l, 0.0f, 0.0f, FALSUM, II);
        _agere(l, 0.0f, 1.0f, VERUM, 50u);
        _agere(l, 0.0f, -1.0f, FALSUM, 60u);
    }
    CREDO_AEQUALIS_I32(_prehensiones(l), ZEPHYRUM);

    CREDO_GRADUS("sine ordine: ambulat, currit, breviter salit");
    per (k = ZEPHYRUM; k < 1500u; k++)
    {
        f32 a;
        i32 bulla;

        semen                  = (semen * 1103515245u + 12345u)
            & 0x7fffffffu;
        a                      = (f32)(semen >> VIII & 1023u)
            * 0.006136f;
        bulla                  = semen >> XVIII & XV;
        l->lusor.cursus_manus  = semen >> XXII & I;
        /* bulla ad XII quadra (0.2 s), saepe in aere iterum */
        _agere(l, (f32)sin((f64)a), (f32)cos((f64)a), VERUM,
            bulla > XII ? XII : bulla);
        _agere(l, (f32)sin((f64)a), (f32)cos((f64)a), FALSUM, 25u);
        si (   fabs((f64)(l->lusor.corpus.x - LOCUS_X)) > 14.0
            || fabs((f64)(l->lusor.corpus.z - FRONS)) > 10.0)
        {
            (vacuum)mundus_lusor_ponere(&l->lusor, LOCUS_X, FRONS
                + 3.0f);
        }
    }
    CREDO_AEQUALIS_I32(_prehensiones(l), ZEPHYRUM);
    _ludum_solvere(l);

    CREDO_GRADUS("in scamnum humile bulla tenta salit: stat supra");
    l = _ludum_struere(c, "statuae/fox-remade.glb", SCAMNUM, 1.5f);
    _agere(l, 0.0f, -1.0f, VERUM, 60u);
    CREDO_AEQUALIS_I32(_prehensiones(l), ZEPHYRUM);
    CREDO_F32_PROXIMUS(l->lusor.corpus.y, l->basis + 1.0f, 0.1f);
    _ludum_solvere(l);
}

/* manus pictae a manibus scansoris distant (maximum) */
interior f32
_error_manuum (
    Ludus* l)
{
       StatuaLocata q;
    ScansorPositura p;
                f32 maximum = 0.0f;
                i32 k;

    piscina_vacare(l->quadri);
    CREDO_NECESSE(mundus_corpus_locare(&l->lusor.corpus,
        &l->lusor.forma, &q, l->quadri));
    ambulator_scansionis_personam(&l->scansio, &l->lusor, l->ms, &q);
    scansor_positura(&l->scansio.scansor, &p);
    per (k = ZEPHYRUM; k < II; k++)
    {
        StereometriaVector m = stereometria_punctum_transformare(
            stereometria_multiplicare(q.locatio,
                q.matrices[HEROIS_MANUS_SINISTRA + k]),
            VECTOR(0.0f, 0.0f, 0.0f), NIHIL);
        f32 a = stereometria_longitudo(stereometria_subtrahere(m,
            p.membra[ZEPHYRUM].finis));
        f32 b = stereometria_longitudo(stereometria_subtrahere(m,
            p.membra[I].finis));

        a        = a < b ? a : b;
        maximum  = a > maximum ? a : maximum;
    }
    redde maximum;
}

interior vacuum
_ascendere (
        CredoContextus* c,
    constans character* via)
{
        Ludus* l = _ludum_struere(c, via, 0.0f, 1.2f);
 MundusCorpus* q = &l->lusor.corpus;
          f32  y;
          f32  error;
          i32  k;

    CREDO_GRADUS("saltu tento murum prehendit; bulla dimissa manet");
    _agere(l, 0.0f, -1.0f, VERUM, 60u);
    CREDO_AEQUALIS_I32(_prehensiones(l), I);
    CREDO_VERUM(ambulator_scansio_tenet(&l->scansio));
    _agere(l, 0.0f, 0.0f, FALSUM, 200u);
    CREDO_VERUM(ambulator_scansio_tenet(&l->scansio) && q->scandit);
    y = q->y;
    CREDO_VERUM(y > l->basis + 0.3f);
    CREDO_VERUM(q->z > FRONS && q->z < FRONS + 1.2f);
    /* facies versus murum (-z) */
    CREDO_VERUM(fabs(fabs((f64)q->facies) - 180.0) < 5.0);

    CREDO_GRADUS("manus pictae ibi sunt ubi scansor eas tenet");
    (vacuum)_error_manuum(l);
    l->ms += 90;
    (vacuum)_error_manuum(l);
    l->ms += 90;
    error = _error_manuum(l);
    imprimere("  %s: error manuum %.4f\n", via, (f64)error);
    /* scansor palmam mediam nominat, nodus figurae carpum */
    CREDO_VERUM(error < 0.08f);

    CREDO_GRADUS("sursum usque in tectum; stat, ambulat, liber est");
    per (k = ZEPHYRUM; k < 1500u && ambulator_scansio_tenet(
        &l->scansio); k++)
    {
        _gradi(l, 0.0f, -1.0f, FALSUM);
    }
    imprimere("  %s: in tecto post %.1f s\n", via, (f64)((f32)k * DT));
    CREDO_FALSUM(ambulator_scansio_tenet(&l->scansio));
    CREDO_AEQUALIS_I32(l->scansio.numeri.emersiones, I);
    _agere(l, 0.0f, 0.0f, FALSUM, 30u);
    CREDO_FALSUM(q->fertur || q->scandit || q->in_aere);
    CREDO_F32_PROXIMUS(q->y, l->basis + 5.0f, 0.1f);
    CREDO_VERUM(q->z < FRONS);
    error = q->x;
    _agere(l, 1.0f, 0.0f, FALSUM, 30u);
    CREDO_VERUM(q->x > error + 1.0f);
    _ludum_solvere(l);
}

interior vacuum
_sectio_vulpes (
    CredoContextus* c)
{
    _ascendere(c, "statuae/fox-remade.glb");
}

interior vacuum
_sectio_procyon (
    CredoContextus* c)
{
    _ascendere(c, "statuae/raccoon-remade.glb");
}

interior vacuum
_sectio_fungus (
    CredoContextus* c)
{
    _ascendere(c, "statuae/mushroom-remade.glb");
}

/* ut in ludo ipso: regio ab opifice paratur, et a loco unde saltatur
 * petita ad summum saltum adhuc valere debet */
interior vacuum
_sectio_opifex (
    CredoContextus* c)
{
     Ludus* l = _ludum_struere(c, "statuae/fox-remade.glb", 0.0f, 1.0f);
    chorda* tituli = (chorda*)piscina_allocare(c->piscina,
        (memoriae_index)HEROIS_ARTICULI * magnitudo(chorda));
    constans Statua* persona = l->scansio.persona;
                i32  k;

    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
            c->piscina);
    }
    ambulator_scansionem_destruere(&l->scansio);
    CREDO_NECESSE(ambulator_scansionem_initiare(&l->scansio, c->piscina,
        l->tesserae, I));
    ambulator_scansionem_personae(&l->scansio, persona, tituli, I);
    CREDO_GRADUS("saltus unus, regio ab opifice: prehendit");
    _agere(l, 0.0f, -1.0f, FALSUM, 60u);
    per (k = ZEPHYRUM; k < 60u && _prehensiones(l) == ZEPHYRUM; k++)
    {
        _gradi(l, 0.0f, -1.0f, VERUM);
        fenestra_dormire(16000);
    }
    CREDO_AEQUALIS_I32(_prehensiones(l), I);
    CREDO_AEQUALIS_I32(l->scansio.numeri.regiones, I);
    _ludum_solvere(l);
}

/* scipio idem tentus eandem viam in muro iubet, etsi corpus circum
 * angulum vertitur: aliter sursum fit deorsum et manus dimittuntur */
interior vacuum
_sectio_iussum (
    CredoContextus* c)
{
    Ludus* l = _ludum_struere(c, "statuae/fox-remade.glb", 0.0f, 1.2f);
    AmbulatorScansio* s = &l->scansio;

    _agere(l, 0.0f, -1.0f, VERUM, 60u);
    CREDO_NECESSE(ambulator_scansio_tenet(s));
    CREDO_GRADUS("facies versa: sursum manet sursum");
    s->scansor.foras = stereometria_vector(0.3f, 0.0f, -0.95f);
    _agere(l, 0.0f, -1.0f, FALSUM, I);
    CREDO_VERUM(s->iussum_valet && s->iussum_sursum > 0.99f);
    CREDO_GRADUS("scipio mutatus denuo legitur, dimissus nihil iubet");
    s->scansor.foras = stereometria_vector(0.0f, 0.0f, 1.0f);
    _agere(l, 1.0f, 0.0f, FALSUM, I);
    CREDO_VERUM(s->iussum_sursum < 0.1f);
    CREDO_VERUM(s->iussum_dextrorsum > 0.9f);
    _agere(l, 0.0f, 0.0f, FALSUM, I);
    CREDO_FALSUM(s->iussum_valet);
    CREDO_VERUM(ambulator_scansio_tenet(s));
    _ludum_solvere(l);
}

interior vacuum
_sectio_dimissio (
    CredoContextus* c)
{
        Ludus* l = _ludum_struere(c, "statuae/fox-remade.glb", 0.0f,
            1.2f);
 MundusCorpus* q = &l->lusor.corpus;
          i32  k;

    CREDO_GRADUS("B dimittit; bulla adhuc tenta non iterum prehendit");
    per (k = ZEPHYRUM; k < 60u && !ambulator_scansio_tenet(
        &l->scansio); k++)
    {
        _gradi(l, 0.0f, -1.0f, VERUM);
    }
    _agere(l, 0.0f, 0.0f, VERUM, 30u);
    CREDO_VERUM(ambulator_scansio_tenet(&l->scansio));
    q->icere_vult = VERUM;
    _agere(l, 0.0f, -1.0f, VERUM, 90u);
    CREDO_FALSUM(ambulator_scansio_tenet(&l->scansio));
    CREDO_AEQUALIS_I32(_prehensiones(l), I);
    CREDO_FALSUM(q->fertur || q->scandit || q->in_aere);
    CREDO_F32_PROXIMUS(q->y, l->basis, 0.1f);

    CREDO_GRADUS("bulla denuo pressa iterum prehendit");
    _agere(l, 0.0f, -1.0f, FALSUM, X);
    _agere(l, 0.0f, -1.0f, VERUM, 60u);
    CREDO_AEQUALIS_I32(_prehensiones(l), II);

    CREDO_GRADUS("purgatio liberat");
    ambulator_scansionem_purgare(&l->scansio, &l->lusor);
    CREDO_FALSUM(ambulator_scansio_tenet(&l->scansio) || q->fertur
        || q->scandit);
    _ludum_solvere(l);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "abstinentia", _sectio_abstinentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vulpes", _sectio_vulpes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "procyon", _sectio_procyon, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fungus", _sectio_fungus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iussum", _sectio_iussum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dimissio", _sectio_dimissio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "opifex", _sectio_opifex, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_scansio", SECTIONES);
}
