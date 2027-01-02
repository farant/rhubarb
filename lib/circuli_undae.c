/* circuli_undae.c - vide circuli_undae.h */

#include "circuli_undae.h"
#include "mundus_solum.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

/* umbra */
#define GRADUS             (1.0f / 30.0f)
#define LABOR              XXVIII      /* gradus umbrae per vocationem */
#define TEMPTANDI_GRADUS   LVII        /* 1.9 s ante */
#define SEGMENTI_GRADUS    XXX
#define VOLANDI_GRADUS     CXX         /* ultra, dum volat */
#define PROBANDI_GRADUS    CLXXX
/* pars versurae personae: gyrus umbrae triplo latior, ut qui sero
 * vertitur circulum proximum tamen capiat (vide caput) */
#define VERSURAE_VIS       0.3f
#define PROSPECTUS         V           /* circuli stantes */
#define PROCUL             110.0f      /* umbra non longius praecurrit */
#define MORA               0.25f
#define NULLUM             -1.0e9f

/* via */
#define SPATIUM            22.0f       /* ordinarium; 1.2 s */
#define PRIMUM             26.0f       /* ante personam */
#define RADIUS             2.0f
#define RADIUS_AUREI       2.8f
#define TRUNCI_SPATIUM     2.0f
#define TRUNCI_AERIS       4.5f        /* coma arboris */
#define SUPER_ARBORES      13.0f       /* ubi arbores nesciuntur */
#define RIPA               2.5f
#define PROPE_MARE         35.0f       /* via ibi ascendit */
#define FLEXUS             18.0f       /* gradus: via serpit */
#define FLEXUS_SEGMENTA    III

/* aurei */
#define ONERIS_GRADUS      XXVII       /* 0.9 s: onus plenum */
#define EMISSIONIS_GRADUS  IV          /* ante crepidinem */
#define LABRI_GRADUS       XVIII       /* crepido propior: praeterit */
#define AUREI_ALTITUDO     6.0f        /* super crepidinem, minima */
#define AUREI_SUPRA        5.0f        /* super volatum sine onere */
#define AUREI_PARS         0.6f        /* ascensus: primus et tertius */
#define AUREI_INTERVALLUM  IV          /* caerulei inter arcus */
#define AUREI_LENITAS      II          /* caerulei post arcum: persona
                                        * celerrima est, via recta */

/* capere */
#define CORPORIS_LATUS     0.6f        /* radio additur */
#define SALTUS_LOCI        8.0f        /* maior: persona alio lata */
#define OMITTENDI          4.0f        /* unitates ultra */
#define AVIA               36.0f       /* persona alio it */
#define EVANESCENDI        0.6f        /* secundae */
#define AER                0.5f        /* tempus in aere tardius */

/* directiones quas umbra temptat (gradus) */
hic_manens constans f32 DIRECTIONES[] = {
    0.0f, 15.0f, -15.0f, 30.0f, -30.0f, 55.0f, -55.0f, 100.0f, -100.0f
};

#define DIRECTIONES_LENES  V       /* ceterae si nulla licet */
#define DIRECTIONUM ((i32)(magnitudo(DIRECTIONES)                      \
    / magnitudo(DIRECTIONES[ZEPHYRUM])))

CirculiUndaeMores
circuli_undae_mores_ordinarii (
    vacuum)
{
    CirculiUndaeMores m;

    m.activi                  = VERUM;
    m.catenae                 = VERUM;
    m.spatium                 = SPATIUM;
    m.tempus                  = 5.5f;
    m.tempus_minimum          = 3.4f;     /* unum omittere licet */
    m.tempus_decrementum      = 0.08f;
    m.multiplicator_maximus   = VIII;
    m.multiplicatoris_gradus  = V;
    m.puncta                  = X;
    m.puncta_aurei            = L;
    redde m;
}

vacuum
circuli_undae_initiare (
                    CirculiUndae* c,
      constans CirculiUndaeMores* mores,
                    CirculiLicet  licet,
                          vacuum* ctx)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->mores         = mores ? *mores : circuli_undae_mores_ordinarii();
    c->licet         = licet;
    c->licet_ctx     = ctx;
    c->captus        = -I;
    c->finita_aetas  = 1000.0f;
}

s32
circuli_undae_multiplicator (
    constans CirculiUndae* c)
{
    s32 m;

    si (!c->mores.catenae || c->mores.multiplicatoris_gradus < I)
    {
        redde I;
    }
    m = I + (s32)c->catena / c->mores.multiplicatoris_gradus;
    redde m > c->mores.multiplicator_maximus
        ? c->mores.multiplicator_maximus : m;
}

i32
circuli_undae_stantes (
    constans CirculiUndae* c)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        n += c->circuli[k].status == CIRCULUS_EXSTAT ? I : ZEPHYRUM;
    }
    redde n;
}

s32
circuli_undae_proximus (
    constans CirculiUndae* c)
{
    s32 proximus = -I;
    i32 k;

    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        si (   c->circuli[k].status == CIRCULUS_EXSTAT
            && (proximus < ZEPHYRUM
                || c->circuli[k].ordo < c->circuli[proximus].ordo))
        {
            proximus = (s32)k;
        }
    }
    redde proximus;
}


/* ==================================================
 * Umbra
 * ================================================== */

interior f32
_differentia (
    f32 meta,
    f32 facies)
{
    f32 d = (f32)fmod((f64)(meta - facies), 360.0);

    redde d > 180.0f ? d - 360.0f : d < -180.0f ? d + 360.0f : d;
}

interior vacuum
_umbram_copiare (
               UmbraUndae* g,
       constans UndaLusor* u,
     constans MundusLusor* l)
{
    g->u                 = *u;
    g->l                 = *l;
    g->l.mundus.corpora  = &g->l.corpus;
    /* oculus fixus: radii eius non quaeruntur, intentum ad gyrum notum
     * refertur */
    g->l.oculus_liber      = FALSUM;
    g->l.saltus_manus      = FALSUM;
    g->l.saltus_clavis     = FALSUM;
    g->l.manus_dextrorsum  = 0.0f;
    g->l.manus_sursum      = 0.0f;
    memset(g->l.tentae, ZEPHYRUM, magnitudo(g->l.tentae));
    memset(g->l.versae, ZEPHYRUM, magnitudo(g->l.versae));
    g->l.corpus.salire_vult = FALSUM;
}

/* quod manus lusoris coepit umbra non sequitur */
interior vacuum
_umbram_lenire (
    UmbraUndae* g)
{
    g->u.onerat         = FALSUM;
    g->u.onus           = 0.0f;
    g->u.oneris_tempus  = 0.0f;
    g->u.onus_servatum  = 0.0f;
    g->u.agger          = 0.0f;
    g->u.labrum         = 0.0f;
    g->u.sectio         = 0.0f;
    g->u.gyrus          = 0.0f;
    g->u.gyri_vis       = 0.0f;
    g->u.finienda       = FALSUM;
    g->u.salienda       = FALSUM;
}

interior vacuum
_umbram_gradi (
              UmbraUndae* g,
    constans MundusSolum* solum,
                     f32  directio,
                     b32  onerat)
{
    f32 d = _differentia(directio, g->u.facies);

    g->l.mundus.solum      = solum;
    g->l.manus_dextrorsum  = 0.0f;
    g->l.manus_sursum      = 0.0f;
    /* in aere versura gyrum faceret */
    si (!g->u.volat && (d > 0.5f || d < -0.5f))
    {
        f64 r = (f64)(directio * STEREOMETRIA_PI / 180.0f);
        f64 o = (f64)(MUNDUS_GYRUS * STEREOMETRIA_PI / 180.0f);
        f32 x = (f32)sin(r) * VERSURAE_VIS;
        f32 z = (f32)cos(r) * VERSURAE_VIS;

        /* mundus_lusor_intentum inversum */
        g->l.manus_dextrorsum  = x * (f32)cos(o) + z * (f32)sin(o);
        g->l.manus_sursum      = x * (f32)sin(o) - z * (f32)cos(o);
    }
    si (onerat && !g->l.saltus_manus)
    {
        g->l.corpus.salire_vult = VERUM;
    }
    g->l.saltus_manus = onerat;
    (vacuum)unda_lusor_curare(&g->u, &g->l, GRADUS);
}

/* umbra extra tabulam gressus: domus arboresque ibi nesciuntur */
interior b32
_ignotum (
    constans UmbraUndae* g)
{
    redde mundus_solum_genus(g->l.mundus.solum, g->u.x, g->u.z)
        == MUNDUS_SOLUM_NIHIL;
}

interior b32
_truncus_prope (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  spatium)
{
    f32 a;
    f32 b;

    si (!s || !s->fundi)
    {
        redde FALSUM;
    }
    per (b = -spatium; b <= spatium; b += 0.5f)
    {
        per (a = -spatium; a <= spatium; a += 0.5f)
        {
            si (   a * a + b * b <= spatium * spatium
                && mundus_solum_genus(s, x + a, z + b)
                       == MUNDUS_SOLUM_SOLIDUM)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

/* umbra ubi nunc est circulos ducere potest? @plene: omnia quaeruntur
 * (non quoque gradu) */
interior b32
_umbra_licet (
    constans CirculiUndae* c,
      constans UmbraUndae* g,
                      b32  plene)
{
      constans UndaLusor* u = &g->u;
    constans MundusSolum* s = g->l.mundus.solum;
                     f64  r        = (f64)(u->facies * STEREOMETRIA_PI
                         / 180.0f);
                 f32 dx   = (f32)sin(r) * RIPA;
                 f32 d_z  = (f32)cos(r) * RIPA;

    si (   !u->vehitur
        || mundus_solum_genus(s, u->x, u->z) == MUNDUS_SOLUM_NIHIL)
    {
        redde FALSUM;
    }
    si (   !u->volat && (u->in_aqua
            || mundus_solum_genus(s, u->x + d_z, u->z - dx)
                   == MUNDUS_SOLUM_AQUA
            || mundus_solum_genus(s, u->x - d_z, u->z + dx)
                   == MUNDUS_SOLUM_AQUA))
    {
        redde FALSUM;
    }
    si (!plene)
    {
        redde VERUM;
    }
    si (_truncus_prope(s, u->x, u->z, TRUNCI_SPATIUM))
    {
        redde FALSUM;
    }
    redde !c->licet || c->licet(c->licet_ctx, u->x, u->y, u->z,
        u->volat);
}


/* ==================================================
 * Circuli ponendi
 * ================================================== */

interior vacuum
_circulum_ponere (
    CirculiUndae* c,
   CirculusGenus  genus,
             f32  x,
             f32  y,
             f32  z,
             f32  dx,
             f32  dy,
             f32  d_z)
{
    CirculusUndae* meta  = NIHIL;
              f32  l     = (f32)sqrt((f64)(dx * dx + dy * dy
                  + d_z * d_z));
              i32 k;

    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI && !meta; k++)
    {
        si (c->circuli[k].status == CIRCULUS_VACAT)
        {
            meta = &c->circuli[k];
        }
    }
    si (!meta || l < 0.0001f)
    {
        redde;
    }
    memset(meta, ZEPHYRUM, magnitudo(*meta));
    meta->status              = CIRCULUS_EXSTAT;
    meta->genus               = genus;
    meta->x                   = x;
    meta->y                   = y;
    meta->z                   = z;
    meta->directio[ZEPHYRUM]  = dx / l;
    meta->directio[I]         = dy / l;
    meta->directio[II]        = d_z / l;
    meta->radius              = genus == CIRCULUS_AUREUS ? RADIUS_AUREI
        : RADIUS;
    meta->ordo                = c->ordo++;
}

interior vacuum
_temptare_incipere (
    CirculiUndae* c)
{
    _umbram_copiare(&c->temptata, &c->umbra.u, &c->umbra.l);
    c->temptatae_gradus  = ZEPHYRUM;
    c->temptatum_labrum  = -I;
    c->temptata_summa    = NULLUM;
}

interior vacuum
_quaerere_incipere (
    CirculiUndae* c)
{
    c->umbrae_status  = CIRCULI_UMBRA_QUAERIT;
    c->candidata      = ZEPHYRUM;
    c->inventa        = FALSUM;
    c->optima         = NULLUM;
    c->segmenta++;
    si (c->segmenta % FLEXUS_SEGMENTA == ZEPHYRUM)
    {
        c->flexus = c->flexus > 0.0f ? -FLEXUS : FLEXUS;
    }
    _temptare_incipere(c);
}

/* pretium viae temptatae: serpit, crepidines et proclivia amat */
interior f32
_pretium (
    constans CirculiUndae* c)
{
    f32 declinatio  = DIRECTIONES[c->candidata];
    f32 a           = declinatio - (c->saltus > ZEPHYRUM
        && c->ab_aureo < AUREI_LENITAS ? 0.0f : c->flexus);
    f32 descensus   = (c->umbra.u.y - c->temptata.u.y) * 0.05f;
    f32 pretium;

    a          = a < 0.0f ? -a : a;
    descensus  = descensus > 0.5f ? 0.5f : descensus < -0.5f ? -0.5f
        : descensus;
    /* clivus semper secutus in mare ferret */
    si (c->temptata.u.y < PROPE_MARE)
    {
        descensus = -descensus;
    }
    pretium    = descensus - a / 45.0f;
    si (c->temptatum_labrum >= (s32)LABRI_GRADUS)
    {
        pretium += 1.6f;
    }
    alioquin si (c->temptatum_labrum >= ZEPHYRUM)
    {
        pretium += 0.5f;
    }
    redde pretium;
}

interior vacuum
_procedere (
    CirculiUndae* c,
             i32  gradus)
{
    c->umbrae_status  = CIRCULI_UMBRA_PROCEDIT;
    c->restant        = gradus;
}

/* arcus non probatur. Ultra tabulam gressus nihil notum erat: dum
 * satis circulorum stat, exspectat et idem iterum temptat */
interior vacuum
_arcum_omittere (
    CirculiUndae* c)
{
    constans UndaLusor* u = &c->temptata.u;

    si (   circuli_undae_stantes(c) >= III && u->vehitur
        && mundus_solum_genus(c->temptata.l.mundus.solum, u->x, u->z)
               == MUNDUS_SOLUM_NIHIL)
    {
        c->umbrae_status  = CIRCULI_UMBRA_EXSPECTAT;
        c->mora           = MORA;
        redde;
    }
    _procedere(c, SEGMENTI_GRADUS);
}

interior vacuum
_candidatam_finire (
    CirculiUndae* c,
             b32  bona)
{
    f32 pretium = bona ? _pretium(c) : NULLUM;

    si (bona && pretium > c->optima)
    {
        c->inventa  = VERUM;
        c->optima   = pretium;
        c->directio      = c->umbra.u.facies
            + DIRECTIONES[c->candidata];
        c->labri_gradus  = c->temptatum_labrum;
        c->summa         = c->temptata_summa;
    }
    c->candidata++;
    si (c->inventa && c->candidata >= DIRECTIONES_LENES)
    {
        c->candidata = DIRECTIONUM;
    }
    /* in aere non vertitur: directio una */
    si (c->candidata < DIRECTIONUM && !c->umbra.u.volat)
    {
        _temptare_incipere(c);
        redde;
    }
    si (!c->inventa)
    {
        /* umbra manet dum circuli stant: tabula gressus cum persona
         * promovetur, et idem ex eodem loco iterum quaeritur */
        c->umbrae_status  = CIRCULI_UMBRA_EXSPECTAT;
        c->mora           = MORA;
        redde;
    }
    si (   c->labri_gradus >= (s32)LABRI_GRADUS
        && c->ab_aureo     >= AUREI_INTERVALLUM)
    {
        c->umbrae_status  = CIRCULI_UMBRA_SALIT;
        c->arcus_numerus  = ZEPHYRUM;
        c->arcus_labrum   = NULLUM;
        _temptare_incipere(c);
        redde;
    }
    _procedere(c, SEGMENTI_GRADUS);
}

interior vacuum
_quaerere_gradi (
             CirculiUndae* c,
     constans MundusSolum* solum)
{
    UmbraUndae* g = &c->temptata;

    _umbram_gradi(g, solum, c->umbra.u.facies
        + DIRECTIONES[c->candidata], FALSUM);
    c->temptatae_gradus++;
    si (   c->temptatae_gradus > SEGMENTI_GRADUS && g->u.vehitur
        && mundus_solum_genus(solum, g->u.x, g->u.z)
               == MUNDUS_SOLUM_NIHIL)
    {
        /* ultra tabulam: segmentum tamen totum notum est */
        _candidatam_finire(c, VERUM);
        redde;
    }
    si (!_umbra_licet(c, g, c->temptatae_gradus % III == ZEPHYRUM))
    {
        _candidatam_finire(c, FALSUM);
        redde;
    }
    si (g->u.emissa && c->temptatum_labrum < ZEPHYRUM)
    {
        c->temptatum_labrum = (s32)c->temptatae_gradus;
    }
    si (g->l.corpus.y > c->temptata_summa)
    {
        c->temptata_summa = g->l.corpus.y;
    }
    /* volans in terram ducitur: segmentum numquam in aere finitur, ubi
     * umbra verti non posset */
    si (   c->temptatae_gradus >= TEMPTANDI_GRADUS
        && (!g->u.volat
            || c->temptatae_gradus >= TEMPTANDI_GRADUS
                   + VOLANDI_GRADUS))
    {
        _candidatam_finire(c, VERUM);
    }
}

/* tres loci in arcu: ascendens, summus, descendens. FALSUM: arcus
 * humilis */
interior b32
_aureos_eligere (
    CirculiUndae* c)
{
    i32 summus = ZEPHYRUM;
    f32 altus;
    f32 limes;
    i32 k;

    per (k = I; k < c->arcus_numerus; k++)
    {
        si (c->arcus[k][I] > c->arcus[summus][I])
        {
            summus = k;
        }
    }
    si (c->arcus_numerus < VI)
    {
        redde FALSUM;
    }
    altus = c->arcus[summus][I] - c->arcus_labrum;
    limes = c->arcus_labrum + AUREI_PARS * altus;
    si (limes < c->summa + AUREI_SUPRA)
    {
        limes = c->summa + AUREI_SUPRA;
    }
    si (altus < AUREI_ALTITUDO || c->arcus[summus][I] < limes)
    {
        redde FALSUM;
    }
    c->aurei[ZEPHYRUM]  = summus;
    c->aurei[I]         = summus;
    c->aurei[II]        = summus;
    per (k = summus; k > I && c->arcus[k - I][I] >= limes; k--)
    {
        c->aurei[ZEPHYRUM] = k - I;
    }
    per (k = summus; k + II < c->arcus_numerus
        && c->arcus[k + I][I] >= limes; k++)
    {
        c->aurei[II] = k + I;
    }
    c->aureorum = III;
    /* nimis propinqui: summus solus */
    si (c->aurei[II] - c->aurei[ZEPHYRUM] < XII)
    {
        c->aurei[ZEPHYRUM]  = summus;
        c->aureorum         = I;
    }
    per (k = ZEPHYRUM; k < c->aureorum; k++)
    {
        constans f32* p = c->arcus[c->aurei[k]];
                 f32  humus;
                 b32  aqua;

        si (_truncus_prope(c->temptata.l.mundus.solum, p[ZEPHYRUM],
            p[II], TRUNCI_AERIS))
        {
            redde FALSUM;
        }
        si (   mundus_solum_genus(c->temptata.l.mundus.solum,
            p[ZEPHYRUM],
                   p[II]) == MUNDUS_SOLUM_NIHIL
            && (!c->temptata.u.procul
                || !c->temptata.u.procul(c->temptata.u.procul_ctx,
                       p[ZEPHYRUM], p[II], &humus, &aqua)
                || p[I] < humus + SUPER_ARBORES))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior f32
_spatium_planum (
    constans UmbraUndae* a,
    constans UmbraUndae* b)
{
    f32 dx   = a->u.x - b->u.x;
    f32 d_z  = a->u.z - b->u.z;

    redde (f32)sqrt((f64)(dx * dx + d_z * d_z));
}

interior vacuum
_salire_gradi (
             CirculiUndae* c,
     constans MundusSolum* solum)
{
    UmbraUndae* g      = &c->temptata;
           s32  k      = (s32)c->temptatae_gradus;
           s32  finis  = c->labri_gradus - (s32)EMISSIONIS_GRADUS;
           b32  ignotum;

    si (k == ZEPHYRUM && finis < (s32)ONERIS_GRADUS)
    {
        /* persona onerare coepit antequam hucusque venit */
        g->u.onerat         = VERUM;
        g->u.onus           = 1.0f;
        g->u.oneris_tempus  = g->u.mores.onerandi_tempus + 0.1f;
        g->l.saltus_manus   = VERUM;
    }
    si (k == finis)
    {
        f32* p = c->temptatus_locus;

        p[ZEPHYRUM]  = g->u.x;
        p[I]         = g->u.y;
        p[II]        = g->u.z;
    }
    _umbram_gradi(g, solum, c->directio,
        k < finis && k >= finis - (s32)ONERIS_GRADUS);
    c->temptatae_gradus++;
    /* ultra tabulam volare licet: generator terram et aquam novit,
     * arbores _aureos_eligere altitudine vitat */
    ignotum = c->arcus_labrum > NULLUM && g->u.vehitur && !g->u.in_aqua
        && _ignotum(g);
    si (   (!ignotum && !_umbra_licet(c, g,
               c->temptatae_gradus % III == ZEPHYRUM))
        || c->temptatae_gradus > PROBANDI_GRADUS)
    {
        _arcum_omittere(c);
        redde;
    }
    si (g->u.emissa && k >= finis && c->arcus_labrum <= NULLUM)
    {
        c->arcus_labrum = g->u.y;
    }
    si (c->arcus_labrum <= NULLUM)
    {
        redde;
    }
    si (!g->u.volat)
    {
        c->arcus_spatium = _spatium_planum(g, &c->umbra);
        si (!_aureos_eligere(c))
        {
            _procedere(c, SEGMENTI_GRADUS);
            redde;
        }
        c->umbrae_status = CIRCULI_UMBRA_PROBAT;
        _temptare_incipere(c);
        redde;
    }
    si (c->arcus_numerus < CIRCULI_ARCUS_GRADUS)
    {
        f32* p = c->arcus[c->arcus_numerus++];

        p[ZEPHYRUM]  = g->l.corpus.x;
        p[I]         = g->l.corpus.y;
        p[II]        = g->l.corpus.z;
    }
}

interior vacuum
_aureos_ponere (
    CirculiUndae* c)
{
    f32 medium = 0.5f * c->umbra.l.forma.altitudo;
    i32 k;

    per (k = ZEPHYRUM; k < c->aureorum; k++)
    {
               i32  n = c->aurei[k];
      constans f32* p = c->arcus[n];
      constans f32* a = c->arcus[n > ZEPHYRUM ? n - I : n];
      constans f32* b   = c->arcus[n + I < c->arcus_numerus ? n + I
          : n];

        _circulum_ponere(c, CIRCULUS_AUREUS, p[ZEPHYRUM],
            p[I] + medium, p[II], b[ZEPHYRUM] - a[ZEPHYRUM],
            b[I] - a[I], b[II] - a[II]);
    }
    c->ab_aureo = ZEPHYRUM;
    c->saltus++;
    memcpy(c->emissionis_locus, c->temptatus_locus,
        magnitudo(c->emissionis_locus));
}

/* via recta sub arcu tota licet: tum arcus stat */
interior vacuum
_probare_gradi (
             CirculiUndae* c,
     constans MundusSolum* solum)
{
    UmbraUndae* g = &c->temptata;

    _umbram_gradi(g, solum, c->directio, FALSUM);
    c->temptatae_gradus++;
    si (   g->u.vehitur && _ignotum(g)
        && c->temptatae_gradus > (i32)c->labri_gradus)
    {
        /* ultra crepidinem ignotum: arcus stat, umbra ad finem noti */
        _aureos_ponere(c);
        _procedere(c, c->temptatae_gradus - I);
        redde;
    }
    si (   !_umbra_licet(c, g, c->temptatae_gradus % III == ZEPHYRUM)
        || c->temptatae_gradus >= PROBANDI_GRADUS)
    {
        _arcum_omittere(c);
        redde;
    }
    si (_spatium_planum(g, &c->umbra) >= c->arcus_spatium
        + c->mores.spatium)
    {
        _aureos_ponere(c);
        _procedere(c, c->temptatae_gradus);
    }
}

interior vacuum
_procedere_gradi (
             CirculiUndae* c,
     constans MundusSolum* solum)
{
    UmbraUndae* g = &c->umbra;
           f32  x = g->l.corpus.x;
           f32  y = g->l.corpus.y;
           f32  z = g->l.corpus.z;
           f32  dx;
           f32  dy;
           f32  d_z;

    si (c->restant == ZEPHYRUM && !g->u.volat)
    {
        _quaerere_incipere(c);
        redde;
    }
    c->restant -= c->restant > ZEPHYRUM ? I : ZEPHYRUM;
    _umbram_gradi(g, solum, c->directio, FALSUM);
    si (!_umbra_licet(c, g, FALSUM))
    {
        /* terra interim mutata */
        c->umbrae_status  = CIRCULI_UMBRA_NULLA;
        c->mora           = MORA;
        redde;
    }
    dx            = g->l.corpus.x - x;
    dy            = g->l.corpus.y - y;
    d_z           = g->l.corpus.z - z;
    c->ab_ultimo  += (f32)sqrt((f64)(dx * dx + dy * dy + d_z * d_z));
    si (c->ab_ultimo >= c->mores.spatium)
    {
        _circulum_ponere(c, CIRCULUS_CAERULEUS, g->l.corpus.x,
            g->l.corpus.y + 0.5f * g->l.forma.altitudo, g->l.corpus.z,
            dx, dy, d_z);
        c->ab_ultimo = 0.0f;
        c->ab_aureo++;
    }
}

interior vacuum
_viam_ducere (
             CirculiUndae* c,
       constans UndaLusor* u,
     constans MundusLusor* l,
                      f32  secundae)
{
    i32 stantes = circuli_undae_stantes(c);
    i32 k;

    si (c->umbrae_status == CIRCULI_UMBRA_EXSPECTAT)
    {
        c->mora -= secundae;
        si (c->mora > 0.0f)
        {
            redde;
        }
        si (stantes == ZEPHYRUM)
        {
            c->umbrae_status = CIRCULI_UMBRA_NULLA;
        }
        alioquin
        {
            _quaerere_incipere(c);
        }
    }
    si (c->umbrae_status == CIRCULI_UMBRA_NULLA)
    {
        c->mora -= secundae;
        si (   c->mora > 0.0f || stantes > ZEPHYRUM || u->volat
            || !u->vehitur || !l->mundus.solum)
        {
            redde;
        }
        _umbram_copiare(&c->umbra, u, l);
        _umbram_lenire(&c->umbra);
        c->ab_ultimo = c->mores.spatium - PRIMUM;
        _quaerere_incipere(c);
    }
    per (k = ZEPHYRUM; k < LABOR; k++)
    {
        commutatio (c->umbrae_status)
        {
            casus CIRCULI_UMBRA_QUAERIT:
                _quaerere_gradi(c, l->mundus.solum);
                frange;
            casus CIRCULI_UMBRA_SALIT:
                _salire_gradi(c, l->mundus.solum);
                frange;
            casus CIRCULI_UMBRA_PROBAT:
                _probare_gradi(c, l->mundus.solum);
                frange;
            casus CIRCULI_UMBRA_PROCEDIT:
            {
                f32 dx   = c->umbra.u.x - u->x;
                f32 d_z  = c->umbra.u.z - u->z;

                si (   circuli_undae_stantes(c) >= PROSPECTUS
                    || dx * dx + d_z * d_z > PROCUL * PROCUL)
                {
                    redde;
                }
                _procedere_gradi(c, l->mundus.solum);
                frange;
            }
            casus CIRCULI_UMBRA_NULLA:
            casus CIRCULI_UMBRA_EXSPECTAT:
            ordinarius:
                redde;
        }
    }
}


/* ==================================================
 * Series
 * ================================================== */

interior vacuum
_seriem_finire (
    CirculiUndae* c,
     CirculiNota* nota)
{
    si (c->puncta > ZEPHYRUM)
    {
        c->finita         = VERUM;
        c->finita_puncta  = c->puncta;
        c->finita_aetas   = 0.0f;
        si (c->puncta > nota->puncta)
        {
            nota->puncta    = c->puncta;
            c->nota_mutata  = VERUM;
        }
        si ((s32)c->catena > nota->catena)
        {
            nota->catena    = (s32)c->catena;
            c->nota_mutata  = VERUM;
        }
    }
    c->puncta    = ZEPHYRUM;
    c->catena    = ZEPHYRUM;
    c->tempus    = 0.0f;
    c->superata  = FALSUM;
}

interior vacuum
_capere (
            CirculiUndae* c,
    constans CirculiNota* nota,
                     i32  index)
{
    CirculusUndae* o = &c->circuli[index];

    si (c->puncta == ZEPHYRUM)
    {
        c->meta = nota->puncta;
    }
    c->puncta += (o->genus == CIRCULUS_AUREUS ? c->mores.puncta_aurei
        : c->mores.puncta) * circuli_undae_multiplicator(c);
    c->catena++;
    c->tempus_summum = c->mores.tempus - c->mores.tempus_decrementum
        * (f32)c->catena;
    si (c->tempus_summum < c->mores.tempus_minimum)
    {
        c->tempus_summum = c->mores.tempus_minimum;
    }
    c->tempus  = c->tempus_summum;
    c->captus  = (s32)index;
    o->status  = CIRCULUS_CAPTUS;
    o->aetas   = 0.0f;
    si (!c->superata && c->meta > ZEPHYRUM && c->puncta > c->meta)
    {
        c->superata   = VERUM;
        c->superavit  = VERUM;
    }
}

/* via corporis a @a ad @b circulum transit? */
interior b32
_transit (
    constans CirculusUndae* o,
              constans f32* a,
              constans f32* b)
{
    constans f32* d = o->directio;
    f32 s_a = (a[ZEPHYRUM] - o->x) * d[ZEPHYRUM] + (a[I] - o->y) * d[I]
        + (a[II] - o->z) * d[II];
    f32 s_b = (b[ZEPHYRUM] - o->x) * d[ZEPHYRUM] + (b[I] - o->y) * d[I]
        + (b[II] - o->z) * d[II];
    f32 pars = 1.0f;
    f32 dx;
    f32 dy;
    f32 d_z;
    f32 spatium;

    si (s_a < 0.0f && s_b >= 0.0f)
    {
        pars = -s_a / (s_b - s_a);
    }
    dx       = a[ZEPHYRUM] + (b[ZEPHYRUM] - a[ZEPHYRUM]) * pars - o->x;
    dy       = a[I] + (b[I] - a[I]) * pars - o->y;
    d_z      = a[II] + (b[II] - a[II]) * pars - o->z;
    spatium  = o->radius + CORPORIS_LATUS;
    si (!(s_a < 0.0f && s_b >= 0.0f))
    {
        /* a latere aut contra viam: tangendus est */
        spatium = 0.8f * o->radius;
    }
    redde dx * dx + dy * dy + d_z * d_z <= spatium * spatium;
}

interior vacuum
_circulos_curare (
            CirculiUndae* c,
    constans CirculiNota* nota,
            constans f32* locus,
                     f32  secundae)
{
    f32 proximum  = 1.0e9f;
    b32 stat      = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        CirculusUndae* o = &c->circuli[k];
                  f32  dx;
                  f32  d_z;
                  f32  d;

        si (o->status == CIRCULUS_VACAT)
        {
            perge;
        }
        o->aetas += secundae;
        si (o->status != CIRCULUS_EXSTAT)
        {
            si (o->aetas >= EVANESCENDI)
            {
                o->status = CIRCULUS_VACAT;
            }
            perge;
        }
        si (c->locus_notus && _transit(o, c->locus, locus))
        {
            _capere(c, nota, k);
            perge;
        }
        dx   = locus[ZEPHYRUM] - o->x;
        d_z  = locus[II] - o->z;
        si (dx * o->directio[ZEPHYRUM] + d_z * o->directio[II]
            > OMITTENDI)
        {
            o->status  = CIRCULUS_OMISSUS;
            o->aetas   = 0.0f;
            perge;
        }
        d         = dx * dx + d_z * d_z;
        proximum  = d < proximum ? d : proximum;
        stat      = VERUM;
    }
    si (!stat || proximum <= AVIA * AVIA)
    {
        redde;
    }
    /* persona alio it: via nova ab ea incipiet */
    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        si (c->circuli[k].status == CIRCULUS_EXSTAT)
        {
            c->circuli[k].status  = CIRCULUS_OMISSUS;
            c->circuli[k].aetas   = 0.0f;
        }
    }
    c->umbrae_status  = CIRCULI_UMBRA_NULLA;
    c->mora           = 0.0f;
}

interior b32
_aliquid_videtur (
    constans CirculiUndae* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
    {
        si (c->circuli[k].status != CIRCULUS_VACAT)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
circuli_undae_curare (
             CirculiUndae* c,
              CirculiNota* nota,
       constans UndaLusor* u,
     constans MundusLusor* l,
                      f32  secundae)
{
    f32 locus[III];
    i32 k;

    c->captus       = -I;
    c->superavit    = FALSUM;
    c->finita       = FALSUM;
    c->nota_mutata  = FALSUM;
    si (!(secundae > 0.0f))
    {
        redde _aliquid_videtur(c);
    }
    c->finita_aetas  += secundae;
    locus[ZEPHYRUM]  = l->corpus.x;
    locus[I]         = l->corpus.y + 0.5f * l->forma.altitudo;
    locus[II]        = l->corpus.z;
    si (c->locus_notus)
    {
        f32 dx   = locus[ZEPHYRUM] - c->locus[ZEPHYRUM];
        f32 d_z  = locus[II] - c->locus[II];

        c->locus_notus = dx * dx + d_z * d_z
            < SALTUS_LOCI * SALTUS_LOCI;
    }
    si (!u->vehitur || !c->mores.activi)
    {
        si (c->vehitur)
        {
            _seriem_finire(c, nota);
            per (k = ZEPHYRUM; k < CIRCULI_MAXIMI; k++)
            {
                si (c->circuli[k].status == CIRCULUS_EXSTAT)
                {
                    c->circuli[k].status  = CIRCULUS_OMISSUS;
                    c->circuli[k].aetas   = 0.0f;
                }
            }
        }
        c->vehitur        = FALSUM;
        c->locus_notus    = FALSUM;
        c->umbrae_status  = CIRCULI_UMBRA_NULLA;
        c->mora           = MORA;
        _circulos_curare(c, nota, locus, secundae);
        redde _aliquid_videtur(c);
    }
    si (!c->vehitur)
    {
        c->ab_aureo = AUREI_INTERVALLUM / II;
    }
    c->vehitur = VERUM;
    _circulos_curare(c, nota, locus, secundae);
    c->locus_notus = VERUM;
    memcpy(c->locus, locus, magnitudo(locus));
    si (c->mores.catenae && c->catena > ZEPHYRUM)
    {
        c->tempus -= secundae * (u->volat ? AER : 1.0f);
        si (c->tempus <= 0.0f)
        {
            _seriem_finire(c, nota);
        }
    }
    _viam_ducere(c, u, l, secundae);
    redde VERUM;
}

b32
circuli_undae_finire (
    CirculiUndae* c,
     CirculiNota* nota)
{
    c->nota_mutata = FALSUM;
    _seriem_finire(c, nota);
    redde c->nota_mutata;
}

vacuum
circuli_undae_purgare (
    CirculiUndae* c)
{
    CirculiUndaeMores  mores  = c->mores;
         CirculiLicet  licet  = c->licet;
               vacuum* ctx    = c->licet_ctx;

    circuli_undae_initiare(c, &mores, licet, ctx);
}
