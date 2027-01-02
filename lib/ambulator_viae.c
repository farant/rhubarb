/* ambulator_viae.c - vide ambulator_viae.h */
#include "ambulator_viae.h"
#include "castella_situs.h"
#include "filum.h"
#include "opifices.h"
#include "orbis.h"
#include "orbis_viae_condita.h"
#include <math.h>
#include <string.h>

#define PASSUS          VIII
#define RES_SPATIUM     9.0f      /* medium viae a rebus formatis */
#define OPPIDORUM       IV
#define ORDINES_OPERIS  XXXII     /* ordines in opere uno */

nomen structura {
    s32 x;
    s32 z;
    s32 d_x;           /* quo descendit, partes ex 1024 */
    s32 d_z;
    s32 pondus;
    b32 nota;          /* portae ex oppido ipso; aliter aestimantur */
    s32 porta_x;       /* finis viae carrariae */
    s32 porta_z;
    s32 semita_x;      /* finis semitae ad sacellum */
    s32 semita_z;
} Oppidulum;

/* I: locus a Frano electus, porta in tabula supra
 * rupem ubi via oppidi (OppidumPraecepta.via_ultima, via_ima) eam
 * attingere potest; ceteri
 * ex oppidum_situs (loca VI, XIII, IV tabulae), nondum aedificati */
hic_manens constans Oppidulum OPPIDA[OPPIDORUM] = {
    {  292,  1436, -1024,     0, 100, VERUM, 296, 1272, 332, 1560 },
    { 2364,  2636,   392,   946,  60, FALSUM, 0, 0, 0, 0 },
    {  948, -1796,   724,  -724,  45, FALSUM, 0, 0, 0, 0 },
    { 1072, -2488,   724,  -724,  45, FALSUM, 0, 0, 0, 0 }
};


/* ==================================================
 * Craticula
 * ================================================== */

s32
ambulator_viae_punctum (
    constans AmbulatorViae* t,
                       f32  x,
                       f32  z)
{
    s32 a = (s32)floor((f64)(x - (f32)t->terra.x0) / PASSUS + 0.5);
    s32 b = (s32)floor((f64)(z - (f32)t->terra.z0) / PASSUS + 0.5);

    redde a < ZEPHYRUM || b < ZEPHYRUM || a >= t->terra.latus || b
        >= t->terra.latus ? -I : b * t->terra.latus + a;
}

/* flumina ut catenae sine hiatu: gradus obliquus angulum quoque tenet */
interior vacuum
_flumina_ponere (
    AmbulatorViae* t)
{
    constans OrbisFlumina* f = t->orbis->flumina;
                      s32  k;
                      s32  j;

    per (k = ZEPHYRUM; f && k < f->cursuum; k++)
    {
        constans OrbisFluminisPunctum* q =
            &f->puncta[f->cursus[k].primum];
        s32 prior = -I;

        per (j = ZEPHYRUM; j < f->cursus[k].numerus * IV - III; j++)
        {
            s32 a                             = j / IV;
            f32 pars                          = (f32)(j % IV) * 0.25f;
            constans OrbisFluminisPunctum* u  = &q[a];
            constans OrbisFluminisPunctum* v  = pars > 0.0f ? u + I : u;
            f32 x       = ((f32)u->x + (f32)(v->x - u->x) * pars)
                / (f32)ORBIS_FLUMINIS_UNITAS;
            f32 z       = ((f32)u->z + (f32)(v->z - u->z) * pars)
                / (f32)ORBIS_FLUMINIS_UNITAS;
            s32 lata    = (s32)((f32)u->latitudo / (f32)FIXUS_UNUM
                * (f32)ORBIS_VIARUM_UNITAS);
            s32 n       = ambulator_viae_punctum(t, x, z);
            s32 m;

            lata = lata < I ? I : lata;
            si (n < ZEPHYRUM)
            {
                perge;
            }
            si (t->aqua[n] >= ZEPHYRUM && t->aqua[n] < lata)
            {
                t->aqua[n] = lata;
            }
            m = prior >= ZEPHYRUM ? prior / t->terra.latus
                * t->terra.latus + n % t->terra.latus : n;
            si (t->aqua[m] >= ZEPHYRUM && t->aqua[m] < lata)
            {
                t->aqua[m] = lata;
            }
            prior = n;
        }
    }
}

/* ordines [@primus, @finis) terrae in tabulas proprias; pura */
nomen structura {
     constans OrbisTerrenum* orbis;
     constans TerrenumRegio* regio;
                        s32  x0;
                        s32  z0;
                        s32  latus;
                        s32  primus;
                        s32  finis;
} Ordines;

nomen structura {
    s32* altitudo;
    s32* aqua;
     i8* genus;
} OrdinesLecti;

interior vacuum*
_ordines_legere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Ordines* o      = (constans Ordines*)ingressus;
                 s32  latus  = o->latus;
                 s32  n      = (o->finis - o->primus) * latus;
                 s32  k;
        OrdinesLecti* r = (OrdinesLecti*)piscina_allocare(piscina,
            magnitudo(OrdinesLecti));

    (vacuum)contextus;
    si (!r)
    {
        redde NIHIL;
    }
    r->altitudo  = (s32*)piscina_allocare(piscina,
        (memoriae_index)n * magnitudo(s32));
    r->aqua      = (s32*)piscina_allocare(piscina,
        (memoriae_index)n * magnitudo(s32));
    r->genus     = (i8*)piscina_allocare(piscina, (memoriae_index)n);
    si (!r->altitudo || !r->aqua || !r->genus)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 x    = (f32)(o->x0 + k % latus * PASSUS);
        f32 z    = (f32)(o->z0 + (o->primus + k / latus) * PASSUS);
        s32 c_x  = k % latus * PASSUS / ORBIS_CELLA;
        s32 c_z  = (o->primus + k / latus) * PASSUS
            / ORBIS_CELLA;
        s32 c    = c_z * o->orbis->aqua->latus + c_x;
        f32 h;
        f32 w;

        r->genus[k]  = ORBIS_TERRA_COMMUNIS;
        r->aqua[k]   = ZEPHYRUM;
        si (o->orbis->aqua->lacus[c] == ORBIS_MARE)
        {
            /* mare apertum: solum non legitur */
            r->altitudo[k]  = ZEPHYRUM;
            r->aqua[k]      = ORBIS_VIARUM_MARE;
            perge;
        }
        h = terrenum_altitudo_nuda(o->regio, x, z);
        w = orbis_aquae_planae_in(o->orbis->libra, x, z);
        r->altitudo[k] = (s32)floor((f64)h * ORBIS_VIARUM_UNITAS + 0.5);
        si (w > h + 0.1f || h < 0.2f)
        {
            r->aqua[k] = ORBIS_VIARUM_MARE;
        }
        alioquin si (   o->regio->nudum
                     && o->regio->nudum(o->regio->nudi_datum, x, z)
                     < RES_SPATIUM)
        {
            /* pinna, iugum, cataracta: res ipsa ibi stat */
            r->genus[k] = ORBIS_TERRA_VETITA;
        }
        alioquin si (   o->orbis->solum && (o->orbis->solum->plaga[c]
                     == ORBIS_PLAGA_PALUS || o->orbis->solum->plaga[c]
                     == ORBIS_PLAGA_LITUS))
        {
            r->genus[k] = ORBIS_TERRA_UDA;
        }
        alioquin si (orbis_insulae_tofus_in(o->orbis->insula, x, z)
                     > 0.0f)
        {
            r->genus[k] = ORBIS_TERRA_MOLLIS;
        }
    }
    redde r;
}

/* terram totam per opifices legere: ordo operum exitum non tangit */
interior b32
_ordines_omnes (
    AmbulatorViae* t)
{
            s32 latus    = t->terra.latus;
            s32 numerus  = (latus + ORDINES_OPERIS - I)
                / ORDINES_OPERIS;
        Piscina* piscina  = piscina_generare_dynamicum("viarum_opera",
            1 << 16);
       Opifices* opifices;
OpificisTessera* tesserae;
            s32  k;
            b32  bene = VERUM;

    si (!piscina)
    {
        redde FALSUM;
    }
    opifices  = opifices_creare(-I, piscina);
    tesserae  = (OpificisTessera*)piscina_allocare(piscina,
        (memoriae_index)numerus * magnitudo(OpificisTessera));
    si (!opifices || !tesserae)
    {
        opifices_destruere(opifices);
        piscina_destruere(piscina);
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Ordines o;

        memset(&o, ZEPHYRUM, magnitudo(o));
        o.orbis   = t->orbis;
        o.regio   = t->regio;
        o.x0      = t->terra.x0;
        o.z0      = t->terra.z0;
        o.latus   = latus;
        o.primus  = k * ORDINES_OPERIS;
        o.finis   = o.primus + ORDINES_OPERIS < latus
            ? o.primus + ORDINES_OPERIS : latus;
        tesserae[k] = opifices_mittere(opifices, _ordines_legere, &o,
            magnitudo(o), (memoriae_index)latus * ORDINES_OPERIS * X);
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        memoriae_index q          = (memoriae_index)k * ORDINES_OPERIS
            * (memoriae_index)latus;
        memoriae_index n          = (memoriae_index)latus
            * ORDINES_OPERIS;
        memoriae_index omnia      = (memoriae_index)latus
            * (memoriae_index)latus;
         vacuum* exitus  = NIHIL;
        Piscina* sua     = NIHIL;

        n = q + n > omnia ? omnia - q : n;
        (vacuum)opifices_exspectare(opifices, tesserae[k], ZEPHYRUM);
        si (   opifices_metere(opifices, tesserae[k], &exitus, &sua)
            && exitus)
        {
            constans OrdinesLecti* r = (constans OrdinesLecti*)exitus;

            memcpy(t->altitudo + q, r->altitudo, n * magnitudo(s32));
            memcpy(t->aqua + q, r->aqua, n * magnitudo(s32));
            memcpy(t->genus + q, r->genus, n);
        }
        alioquin
        {
            bene = FALSUM;
        }
        si (sua)
        {
            piscina_destruere(sua);
        }
    }
    opifices_destruere(opifices);
    piscina_destruere(piscina);
    redde bene;
}

interior b32
_craticulam_struere (
    AmbulatorViae* t)
{
    s32 latus = t->orbis->aqua->latus * ORBIS_CELLA / PASSUS;
    s32 n;

    latus = latus > ORBIS_VIARUM_LATUS_MAXIMUM
        ? ORBIS_VIARUM_LATUS_MAXIMUM : latus;
    n             = latus * latus;
    t->altitudo   = (s32*)piscina_allocare(t->piscina,
        (memoriae_index)n * magnitudo(s32));
    t->aqua       = (s32*)piscina_allocare(t->piscina,
        (memoriae_index)n * magnitudo(s32));
    t->genus      = (i8*)piscina_allocare(t->piscina,
        (memoriae_index)n);
    si (!t->altitudo || !t->aqua || !t->genus)
    {
        redde FALSUM;
    }
    t->terra.x0        = t->orbis->aqua->x0 * ORBIS_CELLA;
    t->terra.z0        = t->orbis->aqua->z0 * ORBIS_CELLA;
    t->terra.latus     = latus;
    t->terra.passus    = PASSUS;
    t->terra.altitudo  = t->altitudo;
    t->terra.aqua      = t->aqua;
    t->terra.genus     = t->genus;
    si (!_ordines_omnes(t))
    {
        redde FALSUM;
    }
    _flumina_ponere(t);
    redde VERUM;
}


/* ==================================================
 * Fines
 * ================================================== */

/* finis intra pinnam, circum, tholum omittitur: oppidula nondum
 * aedificata loca insulae primae habent, et in alia insula res ipsa ibi
 * stare potest */
interior vacuum
_finem_addere (
    AmbulatorViae* t,
              s32  genus,
              f32  x,
              f32  z,
              s32  pondus)
{
    si (t->regio->nudum && t->regio->nudum(t->regio->nudi_datum, x, z)
        < RES_SPATIUM)
    {
        redde;
    }
    si (t->finium < ORBIS_VIARUM_FINES)
    {
        t->fines[t->finium].x       = (s32)floor((f64)x + 0.5);
        t->fines[t->finium].z       = (s32)floor((f64)z + 0.5);
        t->fines[t->finium].pondus  = pondus;
        t->genera[t->finium++]      = genus;
    }
}

/* punctum oppidi: @dextra trans clivum, @infra secundum eum */
interior vacuum
_in_oppido (
    constans Oppidulum* o,
                   s32  dextra,
                   s32  infra,
                   f32* x,
                   f32* z)
{
    *x = (f32)(o->x + (dextra * o->d_z + infra * o->d_x) / 1024);
    *z = (f32)(o->z + (-dextra * o->d_x + infra * o->d_z) / 1024);
}

/* portae ut in oppidum.c: via carraria in latere humiliore, semita in
 * altero; terra ipsa oppidi vetita */
interior vacuum
_oppida_ponere (
    AmbulatorViae* t)
{
    s32 k;

    per (k = ZEPHYRUM; k < OPPIDORUM; k++)
    {
        constans Oppidulum* o = &OPPIDA[k];
                       f32  x;
                       f32  z;
                       f32  a;
                       f32  b;
                       s32  latus;
                       s32  i;
                       s32  j;

        _in_oppido(o, 90, 50, &x, &z);
        _in_oppido(o, -90, 50, &a, &b);
        latus = terrenum_altitudo_nuda(t->regio, x, z)
            < terrenum_altitudo_nuda(t->regio, a, b) ? I : -I;
        per (j = -12; j <= 100; j += IV)
        {
            per (i = -80; i <= 80; i += IV)
            {
                s32 n;

                _in_oppido(o, i, j, &x, &z);
                n = ambulator_viae_punctum(t, x, z);
                si (n >= ZEPHYRUM)
                {
                    t->genus[n] = ORBIS_TERRA_VETITA;
                }
            }
        }
        _in_oppido(o, latus * 104, 92, &x, &z);
        si (o->nota)
        {
            x = (f32)o->porta_x;
            z = (f32)o->porta_z;
        }
        _finem_addere(t, AMBULATOR_FINIS_OPPIDUM, x, z, o->pondus);
        _in_oppido(o, -latus * 96, 40, &x, &z);
        si (o->nota)
        {
            x = (f32)o->semita_x;
            z = (f32)o->semita_z;
        }
        _finem_addere(t, AMBULATOR_FINIS_SACELLUM, x, z, ZEPHYRUM);
    }
}

/* ostium fluminis maioris insulae, quod sub oppido primo currit */
interior vacuum
_portum_ponere (
    AmbulatorViae* t)
{
    constans OrbisInsulaPunctum* q = &t->orbis->insula->forma.flumen[V];

    _finem_addere(t, AMBULATOR_FINIS_PORTUS, (f32)q->x
        / ORBIS_INSULAE_MINUTA
        * ORBIS_CELLA, (f32)q->z / ORBIS_INSULAE_MINUTA * ORBIS_CELLA,
        XL);
}

interior f64
_spatium (
    f32 x,
    f32 z,
    s32 a,
    s32 b)
{
    f64 u = (f64)x - (f64)a;
    f64 v = (f64)z - (f64)b;

    redde sqrt(u * u + v * v);
}

/* locus oppido @o proximus qui @genus convenit, ab aliis finibus eiusdem
 * generis procul */
interior vacuum
_locum_quaerere (
    AmbulatorViae* t,
     s32  oppidum,
     s32  genus,
     s32  pondus)
{
    f64 optimum  = 1.0e9;
    s32 locus    = -I;
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < t->terra.latus * t->terra.latus; k++)
    {
        f32 x = (f32)(t->terra.x0 + k % t->terra.latus * PASSUS);
        f32 z = (f32)(t->terra.z0 + k / t->terra.latus * PASSUS);
        s32 h = t->altitudo[k] / ORBIS_VIARUM_UNITAS;
        s32 c = k / t->terra.latus * PASSUS / ORBIS_CELLA
            * t->orbis->aqua->latus + k % t->terra.latus * PASSUS
            / ORBIS_CELLA;
        f64 d;

        si (t->aqua[k] != ZEPHYRUM || t->genus[k] == ORBIS_TERRA_VETITA)
        {
            perge;
        }
        d = _spatium(x, z, OPPIDA[oppidum].x, OPPIDA[oppidum].z);
        si (d >= optimum || orbis_viarum_clivus(&t->terra, k) > 350)
        {
            perge;
        }
        si (genus == AMBULATOR_FINIS_FODINA)
        {
            f32 s = orbis_insulae_schistus_in(t->orbis->insula, x, z);

            /* vena in contactu graniti novi et schisti */
            si (   s < 0.0f || s > 24.0f || h < XL
                || t->orbis->insula->granum[c] < ORBIS_GRANI_GRANITUM
                - FIXUS_UNUM / V)
            {
                perge;
            }
        }
        alioquin si (   !t->orbis->solum || (t->orbis->solum->plaga[c]
                     != ORBIS_PLAGA_ALPINA
                     && !(t->orbis->solum->plaga[c]
                     == ORBIS_PLAGA_PRATUM && h > 150)))
        {
            perge;
        }
        per (j = ZEPHYRUM; j < t->finium; j++)
        {
            si (_spatium(x, z, t->fines[j].x, t->fines[j].z)
                < (t->genera[j] == genus ? 900.0 : 400.0))
            {
                frange;
            }
        }
        si (j == t->finium)
        {
            optimum  = d;
            locus    = k;
        }
    }
    si (locus >= ZEPHYRUM)
    {
        _finem_addere(t, genus, (f32)(t->terra.x0 + locus
            % t->terra.latus * PASSUS), (f32)(t->terra.z0 + locus
            / t->terra.latus * PASSUS), pondus);
    }
}

/* ora lacus crateris versus oppidum primum */
interior vacuum
_craterem_ponere (
    AmbulatorViae* t)
{
    constans OrbisInsulaForma* f = &t->orbis->insula->forma;
    f32 x = (f32)f->ignifer.x / ORBIS_INSULAE_MINUTA * ORBIS_CELLA;
    f32 z = (f32)f->ignifer.z / ORBIS_INSULAE_MINUTA * ORBIS_CELLA;
    f32 r = (f32)f->crater / ORBIS_INSULAE_MINUTA * ORBIS_CELLA;
    f64 d = _spatium(x, z, OPPIDA[ZEPHYRUM].x, OPPIDA[ZEPHYRUM].z);

    si (d > 1.0)
    {
        x += (f32)(((f64)OPPIDA[ZEPHYRUM].x - (f64)x) / d) * r;
        z += (f32)(((f64)OPPIDA[ZEPHYRUM].z - (f64)z) / d) * r;
        _finem_addere(t, AMBULATOR_FINIS_CRATER, x, z, ZEPHYRUM);
    }
}

interior vacuum
_castella_ponere (
    AmbulatorViae* t)
{
    s32 n = (s32)ceil((f64)(t->insulae_latus * ORBIS_CELLA) * 0.5
        / (f64)CASTELLA_SITUS_CELLA);
    s32 j;
    s32 k;

    per (j = -n; j < n; j++)
    {
        per (k = -n; k < n; k++)
        {
            CastellaSitus situs;

            si (   terrenum_sedes_licet(t->regio,
                (i32)TERRENUM_SEDES_CASTELLUM, k, j)
                && castella_situs_quaerere(t->regio, NIHIL, k, j,
                &situs))
            {
                _finem_addere(t, AMBULATOR_FINIS_CASTELLUM, situs.x,
                    situs.z,
                    ZEPHYRUM);
            }
        }
    }
}

/* rete ex plagula si terra eadem est, aliter computatum et conditum */
interior b32
_rete_parare (
                AmbulatorViae* t,
    constans OrbisViarumMores* mores,
           constans character* condita)
{
        i8 signum[SHA1_DIGEST_MENSURA];
       b32 notum  = condita && orbis_viarum_signum(&t->terra, mores,
           t->fines, t->finium, signum);
    chorda octeti;

    si (notum && filum_existit(condita))
    {
        octeti    = filum_legere_totum(condita, t->piscina);
        t->viae   = orbis_vias_ex_octetis(t->piscina, octeti, signum);
        t->lecta  = t->viae != NIHIL;
    }
    si (!t->viae)
    {
        t->viae = orbis_vias_computare(t->piscina, &t->terra, mores,
            t->fines, t->finium);
        si (t->viae && notum)
        {
            /* scriptio frustrata nihil nocet: summa corporis plagulam
             * dimidiam detegit, proximus cursus iterum computat */
            octeti = orbis_vias_in_octetos(t->piscina, t->viae, signum);
            si (octeti.mensura > ZEPHYRUM)
            {
                (vacuum)filum_scribere(condita, octeti);
            }
        }
    }
    redde t->viae != NIHIL;
}


/* ==================================================
 * Vocationes
 * ================================================== */

b32
ambulator_vias_parare (
                    AmbulatorViae* t,
                          Piscina* piscina,
           constans OrbisTerrenum* orbis,
           constans TerrenumRegio* regio,
                              s32  insulae_latus,
                              b32  castella,
               constans character* condita)
{
    OrbisViarumMores mores = orbis_viarum_mores_ordinarii();

    si (!t)
    {
        redde FALSUM;
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    si (!piscina || !orbis || !orbis->insula || !regio)
    {
        redde FALSUM;
    }
    t->piscina        = piscina;
    t->orbis          = orbis;
    t->regio          = regio;
    t->insulae_latus  = insulae_latus;
    si (!_craticulam_struere(t))
    {
        redde FALSUM;
    }
    _oppida_ponere(t);
    _portum_ponere(t);
    _craterem_ponere(t);
    _locum_quaerere(t, ZEPHYRUM, AMBULATOR_FINIS_FODINA, XII);
    _locum_quaerere(t, II, AMBULATOR_FINIS_FODINA, XII);
    _locum_quaerere(t, ZEPHYRUM, AMBULATOR_FINIS_PASCUA, V);
    si (castella)
    {
        _castella_ponere(t);
    }
    redde _rete_parare(t, &mores, condita);
}

/* oppidum primum et portus signa in charta habent; oppida nondum
 * aedificata non monstrantur */
interior vacuum
_loca_notare (
    AmbulatorViae* t)
{
    s32 k;

    per (k = ZEPHYRUM; k < OPPIDORUM; k++)
    {
        si (OPPIDA[k].nota)
        {
            (vacuum)terrenum_vias_locum_addere(t->solum,
                (f32)OPPIDA[k].x, (f32)OPPIDA[k].z,
                TERRENUM_VIARUM_OPPIDUM);
        }
    }
    per (k = ZEPHYRUM; k < t->finium; k++)
    {
        si (t->genera[k] == AMBULATOR_FINIS_PORTUS)
        {
            (vacuum)terrenum_vias_locum_addere(t->solum,
                (f32)t->fines[k].x, (f32)t->fines[k].z,
                TERRENUM_VIARUM_PORTUS);
        }
    }
}

b32
ambulator_vias_regioni_dare (
    AmbulatorViae* t,
    TerrenumRegio* regio)
{
    si (!t || !t->viae || !regio)
    {
        redde FALSUM;
    }
    t->solum = terrenum_vias_parare(t->piscina, regio, t->viae,
        t->terra.x0, t->terra.z0, t->terra.latus * t->terra.passus);
    si (!t->solum)
    {
        redde FALSUM;
    }
    regio->via.quaerere  = terrenum_vias_quaerere;
    regio->via.datum     = t->solum;
    _loca_notare(t);
    redde VERUM;
}
