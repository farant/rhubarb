/* aliger_lusor.c - vide aliger_lusor.h */

#include "aliger_lusor.h"
#include "mundus_oculi_situs.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

#define PROPE_RADIUS       3.2f
#define PROPE_ALTITUDO     2.5f
#define PONENDI_SPATIUM    2.6f
#define FRENUM_INTENTUM    0.5f
#define PEDALE_INTENTUM    0.3f
#define LIBRAE_LENITAS     18.0f
#define LIBRAE_MORA        0.5f
#define RECESSUS_LENITAS   2.5f
#define FESTINATIO         0.35f     /* additur celeritate magna */
#define OCULI_MORA         0.8f
#define OCULI_CLIVUS       0.55f
#define OCULI_BASIS        14.0f
#define EVOCATAE_CELERITAS 11.0f
#define TRANSITUS_TEMPUS   0.45f
#define TRANSITUS_ALTUM    0.7f      /* saltus in sellam */
#define DESCENDENTIS       2.5f      /* celerior non dimittit */
#define LATUS_SPATIUM      1.7f
#define LATUS_ALTITUDO     1.2f
#define LATUS_AQUAE        2.6f      /* natans extra alas emergit */
#define MANUS_MOTA         0.2f

nomen structura {
    constans AligerLusor* u;
    constans MundusSolum* solum;
} Terra;

AligerLusorMores
aliger_lusor_mores_ordinarii (
    vacuum)
{
    AligerLusorMores m;

    m.motus           = aliger_mores_ordinarii();
    m.inversus        = VERUM;
    m.oculi_recessus  = 1.55f;
    m.oculi_sequela   = 2.6f;
    redde m;
}

vacuum
aliger_lusor_initiare (
                  AligerLusor* u,
    constans AligerLusorMores* mores)
{
    memset(u, ZEPHYRUM, magnitudo(*u));
    u->mores = mores ? *mores : aliger_lusor_mores_ordinarii();
    aliger_initiare(&u->machina, &u->mores.motus);
}

b32
aliger_lusor_vehitur (
    constans AligerLusor* u)
{
    redde u && u->vehitur;
}

f32
aliger_lusor_recessus (
    constans AligerLusor* u)
{
    f32 cita = u->mores.motus.celeritas > 1.0f
        ? u->machina.celeritas / u->mores.motus.celeritas - 1.0f : 0.0f;

    cita = cita < 0.0f ? 0.0f : cita > 1.0f ? 1.0f : cita;
    redde 1.0f + (u->mores.oculi_recessus - 1.0f + FESTINATIO * cita)
        * u->recessus;
}


/* ==================================================
 * Solum
 * ================================================== */

interior b32
_terra (
    vacuum* datum,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua)
{
    constans Terra* t = (constans Terra*)datum;

    *aqua = FALSUM;
    si (t->solum)
    {
        si (mundus_solum_altitudo(t->solum, x, z, y))
        {
            redde VERUM;
        }
        si (mundus_solum_summum(t->solum, x, z, y))
        {
            *aqua = mundus_solum_genus(t->solum, x, z)
                == MUNDUS_SOLUM_AQUA;
            redde VERUM;
        }
    }
    redde t->u->procul && t->u->procul(t->u->procul_datum, x, z, y,
        aqua);
}

/* persona hic dimitti potest: tabula adest, non in trunco */
interior b32
_relinqui_licet (
    constans AligerLusor* u,
    constans MundusSolum* s)
{
    MundusSoliGenus genus = s ? mundus_solum_genus(s, u->machina.x,
        u->machina.z) : MUNDUS_SOLUM_NIHIL;

    redde genus != MUNDUS_SOLUM_NIHIL && genus != MUNDUS_SOLUM_SOLIDUM;
}


/* ==================================================
 * Ascendere et descendere
 * ================================================== */

b32
aliger_lusor_ponere (
    AligerLusor* u,
    MundusLusor* l)
{
    Terra t;
      f32 r = l->corpus.facies * STEREOMETRIA_PI / 180.0f;
      f32 x = l->corpus.x + (f32)sin((f64)r) * PONENDI_SPATIUM;
      f32 z = l->corpus.z + (f32)cos((f64)r) * PONENDI_SPATIUM;
      f32 y;
      b32 aqua;

    t.u      = u;
    t.solum  = l->mundus.solum;
    si (u->vehitur || !l->positum)
    {
        redde FALSUM;
    }
    si (   !_terra(&t, x, z, &y, &aqua) || aqua
        || y > l->corpus.y + 1.5f || y < l->corpus.y - 1.5f)
    {
        /* ante murus aut praeceps: ubi persona stat */
        x = l->corpus.x;
        z = l->corpus.z;
        si (!_terra(&t, x, z, &y, &aqua))
        {
            redde FALSUM;
        }
    }
    aliger_ponere(&u->machina, x, y, z, l->corpus.facies);
    u->libra = y;
    u->picta = u->machina;
    u->adest = VERUM;
    redde VERUM;
}

interior vacuum
_campum_implere (
     constans AligerLusor* u,
    constans  MundusLusor* l,
                    Terra* t,
             AligerCampus* campus)
{
    t->u                 = u;
    t->solum             = l->mundus.solum;
    campus->terra        = _terra;
    campus->datum        = t;
    campus->molle        = u->molle;
    campus->molle_datum  = u->molle_datum;
}

/* solum unde machina ad personam veniat: in aere aut in muro solum sub
 * ea, non ipsa */
interior f32
_libra_personae (
     constans AligerCampus* campus,
     constans MundusCorpus* c)
{
    f32 y;
    b32 aqua;

    redde (c->in_aere || c->scandit)
        && campus->terra(campus->datum, c->x, c->z, &y, &aqua)
        ? y : c->y;
}

b32
aliger_lusor_vocare (
    AligerLusor* u,
    MundusLusor* l)
{
             AligerCampus  campus;
                    Terra  terra;
    constans MundusCorpus* c = &l->corpus;
                      f32  visus;

    si (   u->vehitur || !l->positum || c->fertur
        || u->vocatio.modus != ALIGER_VOCATIO_QUIETA
        || aliger_lusor_prope(u, l))
    {
        redde FALSUM;
    }
    _campum_implere(u, l, &terra, &campus);
    /* gyrus g ad (sin g, -cos g) spectat. Machina quo oculus spectat
     * stat, non quo persona: ascendenti oculus non circumit */
    visus = l->oculus_liber ? 180.0f - l->oculi_gyrus : c->facies;
    si (!aliger_vocationem_incipere(&u->vocatio, &u->machina, u->adest,
        &campus, c->x, _libra_personae(&campus, c), c->z, visus,
        visus + 180.0f))
    {
        redde FALSUM;
    }
    u->adest = VERUM;
    u->libra = u->machina.y;
    u->picta = u->machina;
    redde VERUM;
}

f32
aliger_lusor_sedet (
    constans AligerLusor* u)
{
    f32 p = u->transitus / TRANSITUS_TEMPUS;

    si (!u->vehitur)
    {
        redde 0.0f;
    }
    p = u->descendit ? p : 1.0f - p;
    p = p < 0.0f ? 0.0f : p > 1.0f ? 1.0f : p;
    redde p * p * (3.0f - 2.0f * p);
}

b32
aliger_lusor_prope (
    constans AligerLusor* u,
    constans MundusLusor* l)
{
    f32 dx   = l->corpus.x - u->machina.x;
    f32 dy   = l->corpus.y - u->machina.y;
    f32 d_z  = l->corpus.z - u->machina.z;

    redde u->adest && !u->vehitur && l->positum && !l->corpus.fertur
        && dx * dx + d_z * d_z < PROPE_RADIUS * PROPE_RADIUS
        && dy < PROPE_ALTITUDO && dy > -PROPE_ALTITUDO;
}

b32
aliger_lusor_ascendere (
    AligerLusor* u,
    MundusLusor* l)
{
    si (   u->vehitur || !u->adest || !l->positum || l->corpus.fertur
        || !aliger_vocationem_finire(&u->vocatio, &u->machina)
        || l->corpus.emersio_restat > 0.0f || l->statur)
    {
        redde FALSUM;
    }
    u->vehitur       = VERUM;
    u->incepit       = VERUM;
    u->finienda      = FALSUM;
    u->retro_tentus  = FALSUM;
    u->oculi_quies   = OCULI_MORA;
    u->tempus        = 0.0f;
    u->transitus     = TRANSITUS_TEMPUS;
    u->descendit     = FALSUM;
    u->saltus_tacet  = VERUM;
    u->mota          = FALSUM;
    u->stans_x       = l->corpus.x;
    u->stans_y       = l->corpus.y;
    u->stans_z       = l->corpus.z;
    u->stans_facies  = l->corpus.facies;
    redde VERUM;
}

b32
aliger_lusor_evocare (
    AligerLusor* u,
    MundusLusor* l)
{
    constans MundusCorpus* c          = &l->corpus;
                      f32  celeritas  = c->celeritas;
                      b32  aer        = c->in_aere;

    si (u->vehitur || !l->positum || c->fertur)
    {
        redde FALSUM;
    }
    memset(&u->vocatio, ZEPHYRUM, magnitudo(u->vocatio));
    aliger_ponere(&u->machina, c->x, c->y, c->z, c->facies);
    u->libra = c->y;
    u->adest = VERUM;
    si (!aliger_lusor_ascendere(u, l))
    {
        u->adest = FALSUM;
        redde FALSUM;
    }
    u->transitus     = 0.0f;
    u->saltus_tacet  = FALSUM;
    si (aer)
    {
        aliger_emittere(&u->machina, celeritas < EVOCATAE_CELERITAS
            ? EVOCATAE_CELERITAS : celeritas);
    }
    redde VERUM;
}

b32
aliger_lusor_descendere (
    AligerLusor* u)
{
    si (!u->vehitur || u->machina.volat)
    {
        redde FALSUM;
    }
    u->finienda = VERUM;
    redde VERUM;
}

vacuum
aliger_lusor_purgare (
    AligerLusor* u,
    MundusLusor* l)
{
    si (u->vehitur)
    {
        mundus_corpus_dimittere(&l->corpus);
    }
    u->vehitur    = FALSUM;
    u->adest      = FALSUM;
    u->finienda   = FALSUM;
    u->transitus  = 0.0f;
    memset(&u->vocatio, ZEPHYRUM, magnitudo(u->vocatio));
}

/* iuxta machinam ubi persona stet: latus sinistrum, dextrum, tergum;
 * si nullum patet, eadem in aqua; aliter ubi machina est */
interior vacuum
_exitum_eligere (
    AligerLusor* u,
    MundusLusor* l)
{
    hic_manens constans f32  ANGULI[III]  = { 90.0f, -90.0f, 180.0f };
       constans MundusSolum* s            = l->mundus.solum;
                        i32  k;

    u->stans_x       = u->machina.x;
    u->stans_y       = u->machina.y;
    u->stans_z       = u->machina.z;
    u->stans_facies  = u->machina.facies;
    per (k = ZEPHYRUM; s && k < VI; k++)
    {
        b32 aqua     = k >= III;
        f32 spatium  = aqua ? LATUS_AQUAE : LATUS_SPATIUM;
        f64 r = (f64)((u->machina.facies + ANGULI[k % III])
            * STEREOMETRIA_PI / 180.0f);
        f32 x = u->machina.x + spatium * (f32)sin(r);
        f32 z = u->machina.z + spatium * (f32)cos(r);
        f32 y;
        f32 d;

        si (aqua ? mundus_solum_genus(s, x, z) != MUNDUS_SOLUM_AQUA
                || !mundus_solum_summum(s, x, z, &y)
            : !mundus_solum_altitudo(s, x, z, &y))
        {
            perge;
        }
        d = y - u->machina.y;
        si (d < LATUS_ALTITUDO && d > -LATUS_ALTITUDO)
        {
            u->stans_x = x;
            u->stans_y = y;
            u->stans_z = z;
            redde;
        }
    }
}

interior vacuum
_finire (
    AligerLusor* u,
    MundusLusor* l)
{
    MundusCorpus* c = &l->corpus;

    mundus_corpus_dimittere(c);
    c->tempus_aeris        = 0.0f;
    c->saltus_aeris        = ZEPHYRUM;
    c->x                   = u->stans_x;
    c->y                   = u->stans_y;
    c->z                   = u->stans_z;
    c->celeritas           = 0.0f;
    u->machina.celeritas   = 0.0f;
    u->transitus           = 0.0f;
    u->machina.quatit      = FALSUM;
    u->machina.alarum_vis  = 0.0f;
    u->machina.ictus       = 0.0f;
    u->machina.latus       = 0.0f;
    u->machina.volutatio   = 0.0f;
    u->picta               = u->machina;
    u->vehitur             = FALSUM;
    u->finienda            = FALSUM;
    u->finita              = VERUM;
}


/* ==================================================
 * Iussa, corpus, oculus
 * ================================================== */

interior AligerVoluntas
_voluntas (
             AligerLusor* u,
             MundusLusor* l)
{
    AligerVoluntas v;
               f32 sursum;

    v.latus  = (l->tentae[MUNDUS_LUSOR_DEXTRUM] ? 1.0f : 0.0f)
        - (l->tentae[MUNDUS_LUSOR_SINISTRUM] ? 1.0f : 0.0f);
    sursum   = (l->tentae[MUNDUS_LUSOR_SURSUM] ? 1.0f : 0.0f)
        - (l->tentae[MUNDUS_LUSOR_DEORSUM] ? 1.0f : 0.0f);
    si (v.latus == 0.0f && sursum == 0.0f)
    {
        v.latus  = l->manus_dextrorsum;
        sursum   = l->manus_sursum;
    }
    v.pedalat  = l->saltus_manus || l->saltus_clavis;
    si (!v.pedalat)
    {
        u->saltus_tacet = FALSUM;
    }
    v.pedalat  = v.pedalat && !u->saltus_tacet;
    v.frenat   = FALSUM;
    v.prora    = u->mores.inversus ? -sursum : sursum;
    /* bulla saltus machinae est: mundus non salit */
    l->corpus.salire_vult = FALSUM;
    si (sursum > -FRENUM_INTENTUM)
    {
        u->retro_tentus = FALSUM;
    }
    si (u->machina.volat)
    {
        u->finienda  = FALSUM;
        u->mota      = VERUM;
        redde v;
    }
    si (u->finienda || u->transitus > 0.0f)
    {
        v.latus    = 0.0f;
        v.prora    = 0.0f;
        v.pedalat  = FALSUM;
        v.frenat   = VERUM;
        redde v;
    }
    u->mota = u->mota || v.pedalat
        || v.latus > MANUS_MOTA || v.latus < -MANUS_MOTA
        || sursum > MANUS_MOTA || sursum < -MANUS_MOTA;
    si (!u->mota)
    {
        v.latus   = 0.0f;
        v.prora   = 0.0f;
        v.frenat  = VERUM;
        redde v;
    }
    /* in solo ut birota: ante it, retro frenat */
    v.prora = 0.0f;
    si (sursum > PEDALE_INTENTUM && !v.pedalat)
    {
        v.pedalat  = VERUM;
        v.prora    = -1.0f;          /* rotis solis: non surgit */
    }
    si (sursum < -FRENUM_INTENTUM)
    {
        si (   u->retro_tentus || !u->mores.inversus
            || u->machina.celeritas < u->mores.motus.levatio)
        {
            v.frenat = !v.pedalat;
        }
        alioquin
        {
            v.prora = 1.0f;
        }
    }
    redde v;
}

interior f32
_differentia (
    f32 meta,
    f32 angulus)
{
    f32 d = meta - angulus;

    d -= 360.0f * (f32)floor((f64)(d / 360.0f));
    redde d > 180.0f ? d - 360.0f : d;
}

interior vacuum
_oculum_ducere (
    AligerLusor* u,
    MundusLusor* l,
            f32  dt)
{
    f32 pars;
    f32 meta;

    u->oculi_quies = mundus_lusor_vertit(l) ? 0.0f
        : u->oculi_quies + dt;
    si (!l->oculus_liber || u->oculi_quies < OCULI_MORA)
    {
        redde;
    }
    pars = 1.0f - (f32)exp(-(f64)(dt * u->mores.oculi_sequela));
    l->oculi_gyrus += _differentia(mundus_oculi_gyrus_post(
        u->picta.facies), l->oculi_gyrus) * pars;
    l->oculi_gyrus -= 360.0f
        * (f32)floor((f64)(l->oculi_gyrus / 360.0f));
    meta  = OCULI_BASIS - OCULI_CLIVUS * u->picta.clivus;
    meta  = meta < l->mores.oculi_inclinatio_minima
        ? l->mores.oculi_inclinatio_minima
        : meta > l->mores.oculi_inclinatio_maxima
            ? l->mores.oculi_inclinatio_maxima : meta;
    l->oculi_inclinatio += (meta - l->oculi_inclinatio) * pars;
}

interior vacuum
_librare (
    AligerLusor* u,
            f32  dt)
{
    f32 d = u->libra - u->picta.y;

    d *= (f32)exp(-(f64)(dt * LIBRAE_LENITAS));
    d = d > LIBRAE_MORA ? LIBRAE_MORA : d < -LIBRAE_MORA ? -LIBRAE_MORA
        : d;
    u->libra = u->machina.volat ? u->picta.y : u->picta.y + d;
}

/* machina sine sessore ad personam venit */
interior b32
_venire (
    AligerLusor* u,
    MundusLusor* l,
            f32  dt)
{
    AligerCampus campus;
           Terra terra;

    si (u->vocatio.modus == ALIGER_VOCATIO_QUIETA)
    {
        redde FALSUM;
    }
    _campum_implere(u, l, &terra, &campus);
    (vacuum)aliger_vocationem_gradi(&u->vocatio, &u->machina, &campus,
        l->corpus.x, _libra_personae(&campus, &l->corpus), l->corpus.z,
        dt);
    u->picta = u->machina;
    _librare(u, dt);
    redde VERUM;
}

/* corpus inter locum stantis et sellam: arcu brevi */
interior vacuum
_transire (
    AligerLusor* u,
    MundusLusor* l,
            f32  dt)
{
    f32 s = aliger_lusor_sedet(u);
    f32 y = u->stans_y + (u->libra - u->stans_y) * s
        + TRANSITUS_ALTUM * 4.0f * s * (1.0f - s);
    mundus_corpus_ferre(&l->corpus,
        u->stans_x + (u->picta.x - u->stans_x) * s, y,
        u->stans_z + (u->picta.z - u->stans_z) * s,
        u->stans_facies + _differentia(u->picta.facies, u->stans_facies)
            * s, MUNDUS_STATUS_SALIT, dt);
}

b32
aliger_lusor_curare (
    AligerLusor* u,
    MundusLusor* l,
            f32  secundae)
{
    AligerVoluntas v;
      AligerCampus campus;
             Terra terra;

    si (!(secundae > 0.0f))
    {
        redde u->vehitur;
    }
    si (secundae > MUNDUS_LUSOR_GRADUS_OCULI)
    {
        secundae = MUNDUS_LUSOR_GRADUS_OCULI;
    }
    /* initium inter gradus petitur: signum eius hoc gradu legitur */
    u->incepit        = u->vehitur && u->tempus == 0.0f;
    u->finita         = FALSUM;
    u->machina.mores  = u->mores.motus;
    u->recessus += ((u->vehitur ? 1.0f : 0.0f) - u->recessus)
        * (1.0f - (f32)exp(-(f64)(secundae * RECESSUS_LENITAS)));
    si (!u->vehitur)
    {
        redde _venire(u, l, secundae) || u->recessus > 0.01f;
    }
    u->tempus += secundae;
    si (   u->finienda && !u->descendit && !u->machina.volat
        && u->transitus <= 0.0f && u->machina.celeritas < DESCENDENTIS
        && _relinqui_licet(u, l->mundus.solum))
    {
        _exitum_eligere(u, l);
        u->descendit = VERUM;
        u->transitus = TRANSITUS_TEMPUS;
    }
    si (u->transitus > 0.0f)
    {
        u->transitus -= secundae;
        si (u->transitus <= 0.0f)
        {
            u->transitus = 0.0f;
            si (u->descendit)
            {
                _finire(u, l);
                redde VERUM;
            }
        }
    }
    v                   = _voluntas(u, l);
    _campum_implere(u, l, &terra, &campus);
    aliger_gradi(&u->machina, &campus, &v, secundae);
    si (u->machina.descendit)
    {
        u->retro_tentus = VERUM;
    }
    aliger_pingendam_implere(&u->machina, &u->picta);
    _librare(u, secundae);
    si (u->transitus > 0.0f)
    {
        _transire(u, l, secundae);
    }
    alioquin
    {
        mundus_corpus_ferre(&l->corpus, u->picta.x, u->libra,
            u->picta.z, u->picta.facies, MUNDUS_STATUS_QUIES, secundae);
    }
    _oculum_ducere(u, l, secundae);
    redde VERUM;
}
