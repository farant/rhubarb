/* particulae.c - particulae (vide include/particulae.h et
 * lib/particulae.worklog.md) */
#include "particulae.h"
#include "sors.h"
#include <math.h>
#include <string.h>

nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 celeritas_x;
    f32 celeritas_y;
    f32 celeritas_z;
    f32 aetas;          /* secundae */
    f32 vita;           /* secundae */
    f32 scala;          /* factor mensurae proprius */
    f32 angulus;        /* gradus */
    f32 gyrus;          /* gradus per secundam */
    i32 signum;
    s32 receptum;       /* index in receptis */
    b32 iacet;
} Particula;

structura Particulae {
            Particula* copia;
                  i32  capacitas;
                  i32  numerus;
                  i32  omissae;
    ParticulaeRecepta  recepta[PARTICULAE_RECEPTA_MAXIMA];
                  i32  usus[PARTICULAE_RECEPTA_MAXIMA];
                  i32  receptorum;
                  f32  centrum_x;
                  f32  centrum_z;
                 Sors  sors;
};

Particulae*
particulae_creare (
    Piscina* piscina,
        i32  capacitas,
        i64  semen)
{
    Particulae* p;

    si (!piscina || capacitas == ZEPHYRUM)
    {
        redde NIHIL;
    }
    p = (Particulae*)piscina_conari_allocare(piscina,
        magnitudo(Particulae));
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(Particulae));
    p->copia = (Particula*)piscina_conari_allocare(piscina,
        (memoriae_index)capacitas * magnitudo(Particula));
    si (!p->copia)
    {
        redde NIHIL;
    }
    p->capacitas = capacitas;
    sors_seminare(&p->sors, semen, ZEPHYRUM);
    redde p;
}

ParticulaeRecepta
particulae_recepta_ordinaria (
    vacuum)
{
    ParticulaeRecepta r;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.vita_minima       = 1.0f;
    r.vita_maxima       = 1.0f;
    r.directio[I]       = 1.0f;
    r.dispersio         = 0.5f;
    r.celeritas_minima  = 0.5f;
    r.celeritas_maxima  = 1.0f;
    r.resistentia       = 1.0f;
    r.mensura_initio    = 1.0f;
    r.mensura_summa     = 1.0f;
    r.mensura_fine      = 1.0f;
    r.summum            = 0.5f;
    r.humus             = PARTICULAE_HUMUS_NULLA;
    redde r;
}

interior f32
_non_negativa (
    f32 valor)
{
    redde valor > 0.0f ? valor : 0.0f;
}

/* receptum pravum corrigere (vide caput) */
interior ParticulaeRecepta
_corrigere (
    constans ParticulaeRecepta* recepta)
{
    ParticulaeRecepta r = *recepta;

    si (!(r.vita_minima > 0.0f))
    {
        r.vita_minima = 0.01f;
    }
    si (!(r.vita_maxima >= r.vita_minima))
    {
        r.vita_maxima = r.vita_minima;
    }
    si (!(r.celeritas_maxima >= r.celeritas_minima))
    {
        r.celeritas_maxima = r.celeritas_minima;
    }
    r.radius             = _non_negativa(r.radius);
    r.dispersio          = _non_negativa(r.dispersio);
    r.resistentia        = _non_negativa(r.resistentia);
    r.venti_pondus       = _non_negativa(r.venti_pondus);
    r.mensura_initio     = _non_negativa(r.mensura_initio);
    r.mensura_summa      = _non_negativa(r.mensura_summa);
    r.mensura_fine       = _non_negativa(r.mensura_fine);
    r.mensurae_varietas  = _non_negativa(r.mensurae_varietas);
    si (r.mensurae_varietas > 1.0f)
    {
        r.mensurae_varietas = 1.0f;
    }
    r.spatium_altum  = _non_negativa(r.spatium_altum);
    r.fluctus        = _non_negativa(r.fluctus);
    r.arca           = _non_negativa(r.arca);
    r.quadrata       = r.quadrata ? VERUM : FALSUM;
    si (!(r.fluctus_tempus > 0.0f))
    {
        r.fluctus_tempus = 1.0f;
    }
    r.summum = _non_negativa(r.summum);
    si (r.summum > 1.0f)
    {
        r.summum = 1.0f;
    }
    si (r.gyrus < 0.0f)
    {
        r.gyrus = -r.gyrus;
    }
    si (   r.humus != PARTICULAE_HUMUS_SISTIT
        && r.humus != PARTICULAE_HUMUS_PERIT)
    {
        r.humus = PARTICULAE_HUMUS_NULLA;
    }
    redde r;
}

/* index recepti aequalis, aut loci liberi ubi transcribitur; -I si
 * omnia loca vivis tenentur */
interior s32
_receptum_quaerere (
                    Particulae* p,
    constans ParticulaeRecepta* r)
{
    s32 liber = -I;
    i32 k;

    per (k = ZEPHYRUM; k < p->receptorum; k++)
    {
        si (p->usus[k] == ZEPHYRUM)
        {
            si (liber < ZEPHYRUM)
            {
                liber = (s32)k;
            }
            perge;
        }
        si (memcmp(&p->recepta[k], r, magnitudo(*r)) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    si (liber < ZEPHYRUM)
    {
        si (p->receptorum >= PARTICULAE_RECEPTA_MAXIMA)
        {
            redde -I;
        }
        liber = (s32)p->receptorum++;
    }
    p->recepta[liber] = *r;
    redde liber;
}

/* [imum, summum) */
interior f32
_inter (
    Sors* s,
     f32  imum,
     f32  summum)
{
    redde imum + (summum - imum) * sors_f32(s);
}

i32
particulae_emittere (
                    Particulae* p,
    constans ParticulaeRecepta* recepta,
                           f32  x,
                           f32  y,
                           f32  z,
                           i32  numerus,
                  constans f32* impetus)
{
    ParticulaeRecepta r;
                  s32 index;
                  f32 d_x;
                  f32 d_y;
                  f32 d_z;
                  f32 longitudo;
                  i32 emissae = ZEPHYRUM;
                  i32 k;

    si (!p || !recepta || numerus == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    r      = _corrigere(recepta);
    index  = _receptum_quaerere(p, &r);
    si (index < ZEPHYRUM)
    {
        p->omissae += numerus;
        redde ZEPHYRUM;
    }
    d_x        = r.directio[ZEPHYRUM];
    d_y        = r.directio[I];
    d_z        = r.directio[II];
    longitudo  = (f32)sqrt((f64)(d_x * d_x + d_y * d_y + d_z * d_z));
    si (longitudo > 1e-6f)
    {
        d_x /= longitudo;
        d_y /= longitudo;
        d_z /= longitudo;
    }
    alioquin
    {
        d_x = 0.0f;
        d_y = 1.0f;
        d_z = 0.0f;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        Particula* q;
              f32  f_x;
              f32  f_y;
              f32  f_z;
              f32  quadratum;
              f32  celeritas;
              f32  spatium;
              f32  angulus;

        si (p->numerus >= p->capacitas)
        {
            p->omissae += numerus - k;
            frange;
        }
        q = &p->copia[p->numerus++];
        memset(q, ZEPHYRUM, magnitudo(*q));
        /* vector fortuitus in sphaera unitatis (reiectio) */
        fac
        {
            f_x        = _inter(&p->sors, -1.0f, 1.0f);
            f_y        = _inter(&p->sors, -1.0f, 1.0f);
            f_z        = _inter(&p->sors, -1.0f, 1.0f);
            quadratum  = f_x * f_x + f_y * f_y + f_z * f_z;
        }
        dum (quadratum > 1.0f);
        f_x = d_x + f_x * r.dispersio;
        f_y = d_y + f_y * r.dispersio;
        f_z = d_z + f_z * r.dispersio;
        longitudo = (f32)sqrt((f64)(f_x * f_x + f_y * f_y
            + f_z * f_z));
        si (longitudo > 1e-6f)
        {
            f_x /= longitudo;
            f_y /= longitudo;
            f_z /= longitudo;
        }
        alioquin
        {
            f_x = d_x;
            f_y = d_y;
            f_z = d_z;
        }
        celeritas = _inter(&p->sors, r.celeritas_minima,
            r.celeritas_maxima);
        si (r.quadrata)
        {
            q->x = x + _inter(&p->sors, -r.radius, r.radius);
            q->z = z + _inter(&p->sors, -r.radius, r.radius);
        }
        alioquin
        {
            /* discus: radix ut loca aequaliter spargantur */
            spatium  = r.radius
                * (f32)sqrt((f64)sors_f32(&p->sors));
            angulus  = _inter(&p->sors, 0.0f, 6.2831853f);
            q->x     = x + spatium * (f32)cos((f64)angulus);
            q->z     = z + spatium * (f32)sin((f64)angulus);
        }
        q->y = y;
        si (r.spatium_altum > 0.0f)
        {
            q->y += _inter(&p->sors, 0.0f, r.spatium_altum);
        }
        q->celeritas_x = f_x * celeritas;
        q->celeritas_y = f_y * celeritas;
        q->celeritas_z = f_z * celeritas;
        si (impetus)
        {
            q->celeritas_x += impetus[ZEPHYRUM];
            q->celeritas_y += impetus[I];
            q->celeritas_z += impetus[II];
        }
        q->vita      = _inter(&p->sors, r.vita_minima, r.vita_maxima);
        q->scala     = 1.0f + _inter(&p->sors, -r.mensurae_varietas,
            r.mensurae_varietas);
        q->angulus   = _inter(&p->sors, 0.0f, 360.0f);
        q->gyrus     = _inter(&p->sors, -r.gyrus, r.gyrus);
        q->signum    = sors_proximum(&p->sors);
        q->receptum  = index;
        p->usus[index]++;
        emissae++;
    }
    redde emissae;
}

/* particulam k delere: ultima in locum eius it */
interior vacuum
_delere (
    Particulae* p,
           i32  k)
{
    p->usus[p->copia[k].receptum]--;
    p->copia[k] = p->copia[p->numerus - I];
    p->numerus--;
}

/* coordinata in arcam circa centrum involuta */
interior f32
_involvere (
    f32 valor,
    f32 centrum,
    f32 arca)
{
    f32 d = (f32)fmod((f64)(valor - centrum + arca),
        (f64)(2.0f * arca));

    si (d < 0.0f)
    {
        d += 2.0f * arca;
    }
    redde centrum - arca + d;
}

interior b32
_extra_arcam (
                    Particulae* p,
            constans Particula* q,
    constans ParticulaeRecepta* r)
{
    redde    q->x - p->centrum_x > r->arca
          || q->x - p->centrum_x < -r->arca
          || q->z - p->centrum_z > r->arca
          || q->z - p->centrum_z < -r->arca;
}

/* pars una gradus, non longior quam PARTICULAE_GRADUS_PARS */
interior vacuum
_pars (
            Particulae* p,
                   f32  dt,
          constans f32* ventus,
    ParticulaeAltitudo  altitudo,
                vacuum* datum)
{
    i32 k = ZEPHYRUM;

    dum (k < p->numerus)
    {
                         Particula* q = &p->copia[k];
        constans ParticulaeRecepta* r = &p->recepta[q->receptum];
                               f32  factor;

        q->aetas += dt;
        si (q->aetas >= q->vita)
        {
            _delere(p, k);
            perge;
        }
        q->angulus += q->gyrus * dt;
        si (q->iacet)
        {
            si (r->arca > 0.0f && _extra_arcam(p, q, r))
            {
                _delere(p, k);
                perge;
            }
            k++;
            perge;
        }
        q->celeritas_y -= r->gravitas * dt;
        si (ventus && r->venti_pondus > 0.0f)
        {
            factor = r->venti_pondus * dt;
            si (factor > 1.0f)
            {
                factor = 1.0f;
            }
            q->celeritas_x += (ventus[ZEPHYRUM] - q->celeritas_x)
                * factor;
            q->celeritas_z += (ventus[I] - q->celeritas_z) * factor;
        }
        factor = 1.0f - r->resistentia * dt;
        si (factor < 0.0f)
        {
            factor = 0.0f;
        }
        q->celeritas_x  *= factor;
        q->celeritas_y  *= factor;
        q->celeritas_z  *= factor;
        q->x            += q->celeritas_x * dt;
        q->y            += q->celeritas_y * dt;
        q->z            += q->celeritas_z * dt;
        si (r->fluctus > 0.0f)
        {
            /* phasis propria ex signo; axes duo temporibus paulum
             * diversis, ne in circulo eant */
            f32 phasis = (f32)(q->signum & MXXIII) * (6.2831853f
                / 1024.0f) + q->aetas * 6.2831853f
                / r->fluctus_tempus;

            q->x  += r->fluctus * (f32)sin((f64)phasis) * dt;
            q->z  += r->fluctus * (f32)cos((f64)(phasis * 0.83f
                + 1.7f)) * dt;
        }
        si (r->arca > 0.0f && _extra_arcam(p, q, r))
        {
            q->x = _involvere(q->x, p->centrum_x, r->arca);
            q->z = _involvere(q->z, p->centrum_z, r->arca);
        }
        si (altitudo && r->humus != PARTICULAE_HUMUS_NULLA)
        {
            f32 solum = altitudo(datum, q->x, q->z);

            si (q->y <= solum)
            {
                si (r->humus == PARTICULAE_HUMUS_PERIT)
                {
                    _delere(p, k);
                    perge;
                }
                q->y            = solum;
                q->celeritas_x  = 0.0f;
                q->celeritas_y  = 0.0f;
                q->celeritas_z  = 0.0f;
                q->gyrus        = 0.0f;
                q->iacet        = VERUM;
            }
        }
        k++;
    }
}

vacuum
particulae_gradi (
            Particulae* p,
                   f32  secundae,
          constans f32* ventus,
    ParticulaeAltitudo  altitudo,
                vacuum* datum)
{
    si (!p || !(secundae > 0.0f))
    {
        redde;
    }
    si (secundae > PARTICULAE_GRADUS_MAXIMUS)
    {
        secundae = PARTICULAE_GRADUS_MAXIMUS;
    }
    dum (secundae > 0.0f)
    {
        f32 dt = secundae > PARTICULAE_GRADUS_PARS
            ? PARTICULAE_GRADUS_PARS : secundae;

        _pars(p, dt, ventus, altitudo, datum);
        secundae -= PARTICULAE_GRADUS_PARS;
    }
}

i32
particulae_numerus (
    constans Particulae* p)
{
    redde p ? p->numerus : ZEPHYRUM;
}

vacuum
particulae_centrum_ponere (
    Particulae* p,
           f32  x,
           f32  z)
{
    si (!p)
    {
        redde;
    }
    p->centrum_x = x;
    p->centrum_z = z;
}

i32
particulae_numerus_generis (
    constans Particulae* p,
                    s32  genus)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    si (!p)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < p->receptorum; k++)
    {
        si (p->usus[k] > ZEPHYRUM && p->recepta[k].genus == genus)
        {
            summa += p->usus[k];
        }
    }
    redde summa;
}

i32
particulae_capacitas (
    constans Particulae* p)
{
    redde p ? p->capacitas : ZEPHYRUM;
}

b32
particulae_legere (
    constans Particulae* p,
                    i32  index,
          ParticulaVisa* visa)
{
             constans Particula* q;
     constans ParticulaeRecepta* r;
                            f32  t;
                            f32  mensura;
                            f32  angulus;

    si (!p || !visa || index >= p->numerus)
    {
        redde FALSUM;
    }
    q = &p->copia[index];
    r = &p->recepta[q->receptum];
    t = q->aetas / q->vita;
    si (t < r->summum)
    {
        mensura = r->mensura_initio + (r->mensura_summa
            - r->mensura_initio) * (t / r->summum);
    }
    alioquin si (r->summum < 1.0f)
    {
        mensura = r->mensura_summa + (r->mensura_fine
            - r->mensura_summa) * ((t - r->summum)
            / (1.0f - r->summum));
    }
    alioquin
    {
        mensura = r->mensura_summa;
    }
    mensura *= q->scala;
    angulus = (f32)fmod((f64)q->angulus, 360.0);
    si (angulus < 0.0f)
    {
        angulus += 360.0f;
    }
    si (angulus >= 360.0f)
    {
        angulus = 0.0f;
    }
    visa->x        = q->x;
    visa->y        = q->y;
    visa->z        = q->z;
    visa->mensura  = mensura > 0.0f ? mensura : 0.0f;
    visa->angulus  = angulus;
    visa->aetas    = t;
    visa->genus    = r->genus;
    visa->signum   = q->signum;
    visa->iacet    = q->iacet;
    redde VERUM;
}

i32
particulae_omissae (
    constans Particulae* p)
{
    redde p ? p->omissae : ZEPHYRUM;
}

vacuum
particulae_purgare (
    Particulae* p)
{
    si (!p)
    {
        redde;
    }
    p->numerus     = ZEPHYRUM;
    p->receptorum  = ZEPHYRUM;
    memset(p->usus, ZEPHYRUM, magnitudo(p->usus));
}
