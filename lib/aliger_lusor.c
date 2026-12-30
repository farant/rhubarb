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
#define EXITUS_CELERITAS   8.0f
#define EVOCATAE_CELERITAS 11.0f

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
    aliger_ponere(&u->machina, c->x, c->y, c->z, c->facies);
    u->libra = c->y;
    u->adest = VERUM;
    si (!aliger_lusor_ascendere(u, l))
    {
        u->adest = FALSUM;
        redde FALSUM;
    }
    si (aer)
    {
        aliger_emittere(&u->machina, celeritas < EVOCATAE_CELERITAS
            ? EVOCATAE_CELERITAS : celeritas);
    }
    redde VERUM;
}

vacuum
aliger_lusor_descendere (
    AligerLusor* u)
{
    u->finienda = u->vehitur;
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
    u->vehitur   = FALSUM;
    u->adest     = FALSUM;
    u->finienda  = FALSUM;
}

interior vacuum
_finire (
    AligerLusor* u,
    MundusLusor* l)
{
    MundusCorpus* c = &l->corpus;

    mundus_corpus_dimittere(c);
    c->tempus_aeris = 0.0f;
    c->saltus_aeris = ZEPHYRUM;
    c->celeritas     = u->machina.celeritas < EXITUS_CELERITAS
        ? u->machina.celeritas : EXITUS_CELERITAS;
    si (u->machina.volat)
    {
        /* desilit: machina sine persona abit */
        c->celeritas_y  = 6.0f;
        u->adest        = FALSUM;
    }
    alioquin
    {
        c->celeritas          = 0.0f;
        u->machina.celeritas  = 0.0f;
    }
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
        redde u->recessus > 0.01f;
    }
    u->tempus += secundae;
    si (u->finienda && _relinqui_licet(u, l->mundus.solum))
    {
        _finire(u, l);
        redde VERUM;
    }
    v                   = _voluntas(u, l);
    terra.u             = u;
    terra.solum         = l->mundus.solum;
    campus.terra        = _terra;
    campus.datum        = &terra;
    campus.molle        = u->molle;
    campus.molle_datum  = u->molle_datum;
    aliger_gradi(&u->machina, &campus, &v, secundae);
    si (u->machina.descendit)
    {
        u->retro_tentus = VERUM;
    }
    aliger_pingendam_implere(&u->machina, &u->picta);
    _librare(u, secundae);
    mundus_corpus_ferre(&l->corpus, u->picta.x, u->libra,
        u->picta.z, u->picta.facies, MUNDUS_STATUS_QUIES, secundae);
    _oculum_ducere(u, l, secundae);
    redde VERUM;
}
