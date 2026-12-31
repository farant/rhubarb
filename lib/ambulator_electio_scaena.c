/* ambulator_electio_scaena.c - vide ambulator_electio_scaena.h */

#include "ambulator_electio_scaena.h"
#include "filum.h"
#include "forma_locanda.h"
#include "mercator_pictura.h"
#include "heros_plagula.h"
#include "personae_ludi.h"
#include "statua_glb.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define COLLECTIO           "assets__harena"
#define PERSONAE_ALTITUDO   2.0f

#define SOLI_ANULI          XIV
#define SOLI_PARTES         XL
#define SOLI_MEDII          V          /* anuli coloris unius */
#define SOLI_RADIUS         60.0f
#define SOLI_PLANUM         4.0f       /* intra hunc sine clivis */

#define ARBORUM             XXVI
#define SAXORUM             V

/* oculus: persona in medio partis sinistrae, index ad dextram */
#define OCULI_X             1.6f
#define OCULI_Y             1.9f
#define OCULI_Z             7.4f
#define OCULI_INCLINATIO    9.0f       /* deorsum */
#define OCULI_CAMPUS        36.0f

#define FOCUS_X             1.75f
#define FOCUS_Z             0.35f

nomen structura {
             b32 temptata;
    FormaLocanda forma;
             s32 cyclus;               /* "idle"; negativus: stat */
             f32 ab;                   /* mundi: spectari coepit */
} FiguraSpectata;

nomen structura {
    FormaLocanda forma;
             b32 adest;
             f32 x;
             f32 z;
             f32 angulus;
} ResSilvae;

structura AmbulatorElectioScaena {
               Piscina* piscina;
      BibliothecaRerum  bibliotheca;
        FiguraSpectata  figurae[PERSONAE_LUDI];
                   i32  prior;         /* persona quadri prioris */
          FormaLocanda  solum;
       MercatorPictura  focus;
             ResSilvae  silva[ARBORUM + SAXORUM];
    constans Arboretum* silvae_arboretum;
                   i32  silvae_tempus;
   StatuaPictrixNumeri  numeri;
};

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

/* fortuitum constans, 0 .. 1 */
interior f32
_sors (
    i32 k,
    i32 semen)
{
    i32 h = (k + I) * 2654435761u ^ (semen + I) * 1597334677u;

    h ^= h >> XV;
    h *= 2246822519u;
    h ^= h >> XIII;
    redde (f32)(h % 10007u) / 10007.0f;
}


/* ==================================================
 * Solum
 * ================================================== */

interior StereometriaVector
_soli_punctum (
    i32 anulus,
    i32 pars)
{
    f32 u       = (f32)anulus / (f32)SOLI_ANULI;
    f32 radius  = SOLI_RADIUS * u * u;
    f64 gyrus   = (f64)(pars % SOLI_PARTES) * 6.28318530718
        / (f64)SOLI_PARTES;
    f32 y = radius > SOLI_PLANUM
        ? (_sors(anulus * SOLI_PARTES + pars % SOLI_PARTES, V) - 0.45f)
        * (radius - SOLI_PLANUM) * 0.05f : 0.0f;

    redde _v(radius * (f32)cos(gyrus), y, radius * (f32)sin(gyrus));
}

interior b32
_solum_struere (
    AmbulatorElectioScaena* s)
{
        StatuaStructor* q      = statua_structor_creare(s->piscina);
    StereometriaVector  infra  = _v(0.0f, -1000.0f, 0.0f);
                   s32  herbae[III];
                   i32  a;
                   i32  k;

    herbae[ZEPHYRUM]  = statua_structor_materia(q, 92.0f, 132.0f, 62.0f,
        FALSUM);
    herbae[I]         = statua_structor_materia(q, 84.0f, 122.0f, 58.0f,
        FALSUM);
    herbae[II]        = statua_structor_materia(q, 101.0f, 138.0f,
        66.0f, FALSUM);
    per (a = ZEPHYRUM; a < SOLI_ANULI; a++)
    {
        per (k = ZEPHYRUM; k < SOLI_PARTES; k++)
        {
            StereometriaVector p = _soli_punctum(a, k);
            StereometriaVector r = _soli_punctum(a, k + I);
            StereometriaVector t = _soli_punctum(a + I, k);
            StereometriaVector w = _soli_punctum(a + I, k + I);
            /* circa personam solum aequum: cunei radios darent */
                           i32 c = a < SOLI_MEDII ? ZEPHYRUM
                               : (i32)(_sors(a * SOLI_PARTES + k, IX)
                               * 2.99f);
                           i32 d = a < SOLI_MEDII ? ZEPHYRUM
                               : (c + (k & I)) % III;

            statua_structor_triangulum(q, herbae[c], p, t, w, infra,
                NIHIL);
            statua_structor_triangulum(q, herbae[d], p, w, r, infra,
                NIHIL);
        }
    }
    redde forma_locanda_finire(s->piscina, q, &s->solum);
}


/* ==================================================
 * Figurae et silva
 * ================================================== */

interior constans FiguraSpectata*
_figuram_parare (
    AmbulatorElectioScaena* s,
                       i32  persona,
                       f32  mundi)
{
    FiguraSpectata* g = &s->figurae[persona];
     StatuaFructus  fructus;
         character  via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
            chorda  octeti;
               b32  domi;

    si (!g->temptata)
    {
        g->temptata = VERUM;
        octeti  = heros_plagula(persona_ludi(persona)->via,
            s->piscina);
        domi    = octeti.mensura > ZEPHYRUM;
        si (   domi
            || bibliotheca_rerum_invenire(&s->bibliotheca, COLLECTIO,
            persona_ludi(persona)->via, NIHIL, via,
            (i32)magnitudo(via)))
        {
            fructus = statua_glb_legere(domi ? octeti
                : filum_legere_totum(via, s->piscina), s->piscina);
            si (   !fructus.successus
                || !forma_locanda_vestire(s->piscina, fructus.statua,
                PERSONAE_ALTITUDO, &g->forma))
            {
                g->forma.statua = NIHIL;
            }
        }
        si (g->forma.statua)
        {
            g->cyclus = statua_cyclum_invenire(g->forma.statua, "idle",
                NIHIL);
        }
    }
    si (!g->forma.statua)
    {
        redde NIHIL;
    }
    si (persona != s->prior)
    {
        g->ab = mundi;
    }
    si (g->cyclus >= ZEPHYRUM)
    {
        f32 duratio = g->forma.statua->cycli[g->cyclus].duratio;

        statua_positura(g->forma.statua, g->cyclus, duratio > 0.0f
            ? (f32)fmod((f64)(mundi - g->ab), (f64)duratio) : 0.0f,
            g->forma.matrices);
    }
    redde g;
}

/* arbores ex arboreto ludi, tempore anni eodem ac mundus */
interior vacuum
_silvam_parare (
    AmbulatorElectioScaena* s,
        constans Arboretum* a,
                       i32  tempus)
{
    i32 k;

    si (s->silvae_arboretum == a && s->silvae_tempus == tempus)
    {
        redde;
    }
    s->silvae_arboretum  = a;
    s->silvae_tempus     = tempus;
    per (k = ZEPHYRUM; k < ARBORUM + SAXORUM; k++)
    {
                  ResSilvae* r       = &s->silva[k];
            constans Statua* statua  = NIHIL;
                        f64  gyrus;
                        f32  longe;

        r->adest = FALSUM;
        si (!a || tempus >= ARBORETUM_TEMPORA)
        {
            perge;
        }
        si (k < ARBORUM)
        {
            /* pinus plurimae, betulae, aceres: species primae tabulae */
            i32 genus  = k % V == II ? I
                : k % V == IV ? II : ZEPHYRUM;
            i32 n      = a->numeri[tempus][genus];

            statua = n ? a->formae[tempus][genus][(i32)(_sors(k, I)
                * (f32)n) % n].statua : NIHIL;
            /* post focum, a sinistra ad dextram */
            gyrus = -3.05 + 2.95 * ((f64)k + (f64)_sors(k, II))
                / (f64)ARBORUM;
            longe   = 10.0f + 16.0f * _sors(k, III);
        }
        alioquin
        {
            statua = a->saxorum ? a->saxa[(k * III) % a->saxorum]
                : NIHIL;
            gyrus = -2.9 + 0.62 * (f64)(k - ARBORUM);
            longe = 9.0f + 5.0f * _sors(k, IV);
        }
        si (   !statua || !forma_locanda_facere(s->piscina,
            (Statua*)(memoriae_index)statua, &r->forma))
        {
            perge;
        }
        r->x        = longe * (f32)cos(gyrus) + OCULI_X * 0.5f;
        r->z        = longe * (f32)sin(gyrus);
        r->angulus  = 6.2831853f * _sors(k, VII);
        r->adest    = VERUM;
    }
}

AmbulatorElectioScaena*
ambulator_electio_scaena_creare (
                      Piscina* piscina,
    constans BibliothecaRerum* bibliotheca)
{
    AmbulatorElectioScaena* s = (AmbulatorElectioScaena*)
        piscina_allocare_ordinatum(piscina, magnitudo(*s), VIII);

    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->piscina        = piscina;
    s->bibliotheca    = *bibliotheca;
    s->prior          = PERSONAE_LUDI;
    s->silvae_tempus  = ARBORETUM_TEMPORA;
    redde _solum_struere(s)
        && mercator_picturam_struere(&s->focus, piscina) ? s : NIHIL;
}


/* ==================================================
 * Pictura
 * ================================================== */

/* duodecim loci: proximi primum, alternis lateribus; nec ante personam
 * nec in foco */
interior vacuum
_asseclas_locare (
                       StatuaLocatae* index,
    constans AmbulatorElectioQuadrum* q)
{
    hic_manens constans f32 LOCI[ASSECLAE_MAXIMUS][II] = {
        { -1.15f, 0.55f }, { 0.85f, 1.05f }, { -1.95f, -0.15f },
        { -0.55f, 1.35f }, { 2.25f, 1.15f }, { -1.85f, 1.05f },
        { 1.25f, -0.95f }, { -1.15f, -1.05f }, { 0.15f, 1.45f },
        { 2.35f, -0.95f }, { -2.45f, 0.65f }, { 1.55f, 1.4f }
    };
    s32 n = q->peculium->res[PECULIUM_ASSECLA];
    i32 k;

    per (k = ZEPHYRUM; (s32)k < n && k < ASSECLAE_MAXIMUS; k++)
    {
        Assecla c;
            f32 longe;

        memset(&c, ZEPHYRUM, magnitudo(c));
        c.adest  = VERUM;
        c.forma  = q->peculium->formae[k];
        c.actus  = ASSECLA_SEQUITUR;
        c.x      = LOCI[k][ZEPHYRUM];
        c.z      = LOCI[k][I];
        /* spectatorem spectant, paulum ad personam versae */
        c.ante_x  = -c.x * 0.35f;
        c.ante_z  = 1.0f;
        longe     = (f32)sqrt((f64)(c.ante_x * c.ante_x + 1.0f));
        c.ante_x  /= longe;
        c.ante_z  /= longe;
        asseclam_locare(q->asseclae, index, k, &c, q->mundi);
    }
}

/* vesper: sol humilis a sinistra, caelum roseum */
interior StatuaPictrixLux
_lux (vacuum)
{
    StatuaPictrixLux l = statua_pictrix_lux_ordinaria();

    l.sol[ZEPHYRUM]       = 2.75f;
    l.sol[I]              = 2.05f;
    l.sol[II]             = 1.35f;
    l.caelum[ZEPHYRUM]    = 0.44f;
    l.caelum[I]           = 0.46f;
    l.caelum[II]          = 0.70f;
    l.zenith[ZEPHYRUM]    = 0.16f;
    l.zenith[I]           = 0.24f;
    l.zenith[II]          = 0.52f;
    l.horizon[ZEPHYRUM]   = 0.95f;
    l.horizon[I]          = 0.62f;
    l.horizon[II]         = 0.46f;
    l.nebula[ZEPHYRUM]    = 0.72f;
    l.nebula[I]           = 0.55f;
    l.nebula[II]          = 0.50f;
    l.nebulae_densitas    = 0.016f;
    l.umbrarum_distantia  = 30.0f;
    l.marginum_umbra      = 0.35f;
    redde l;
}

b32
ambulator_electio_scaenam_pingere (
              AmbulatorElectioScaena* s,
                       StatuaPictrix* sp,
                       StatuaLocatae* index,
    constans AmbulatorElectioQuadrum* q)
{
    constans FiguraSpectata* g    = NIHIL;
           StatuaPictrixLux  lux  = _lux();
               StatuaOculus  oculus;
                        i32  k;

    _silvam_parare(s, q->arboretum, q->tempus_anni);
    si (q->persona < PERSONAE_LUDI)
    {
        g = _figuram_parare(s, q->persona, q->mundi);
    }
    s->prior = q->persona;
    statua_locatae_vacare(index);
    forma_locanda_addere(index, &s->solum, 0.0f, 0.0f, 0.0f, 0.0f);
    mercator_focum_locare(&s->focus, index, FOCUS_X, 0.0f, FOCUS_Z,
        0.4f, q->mundi);
    per (k = ZEPHYRUM; k < ARBORUM + SAXORUM; k++)
    {
        constans ResSilvae* r = &s->silva[k];

        si (r->adest)
        {
            forma_locanda_addere(index, &r->forma, r->x, -0.1f, r->z,
                r->angulus);
        }
    }
    si (g)
    {
        forma_locanda_addere(index, &g->forma, 0.0f, 0.0f, 0.0f, 0.12f);
    }
    si (q->peculium && q->asseclae)
    {
        _asseclas_locare(index, q);
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus        = _v(OCULI_X, OCULI_Y, OCULI_Z);
    oculus.inclinatio   = OCULI_INCLINATIO;
    oculus.campus       = OCULI_CAMPUS;
    oculus.prope        = 0.1f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = _v(-0.55f, 0.62f, 0.75f);
    lux.tempus          = q->mundi;
    si (statua_locatae_parare(index, sp) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    statua_locatae_sphaeras_supplere(index, sp);
    redde statua_locatae_scaenam_pingere(index, sp, &oculus, ZEPHYRUM,
        ZEPHYRUM, q->latitudo, q->altitudo, &lux, &s->numeri);
}
