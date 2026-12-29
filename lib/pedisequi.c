/* pedisequi.c - vide pedisequi.h */

#include "pedisequi.h"
#include <math.h>
#include <string.h>

#define DUO_PI         6.2831853f
#define AUREA          0.6180340f
#define LORUM          1.0f        /* vestigium a duce */
#define PRIMUS_ORDO    1.3f
#define INTER_ORDINES  0.75f
#define IN_ORDINE      0.8f
#define ORDINIS        3
#define DUCIS_MOTUS    0.6f        /* celerior: it */
#define DUCIS_SALTUS   3.0f        /* gradu uno: translatus est */
#define VICINIA        0.62f       /* comites inter se */
#define DUCIS_VICINIA  0.95f
#define PELLENDI       5.0f
#define PULSUS_SUMMUS  3.0f        /* turba neminem eicit */
#define ERRANDI_LATUS  0.75f       /* locus in agmine currente */
#define ERRANDI_RETRO  0.60f
#define CONGRUENDI     1.6f
#define OTII_PROXIMUM  1.1f        /* anulus spatiandi circa ducem */
#define OTII_ULTIMUM   2.9f
#define OTII_CELERITAS 0.21f
#define VERTENDI       11.0f       /* anguli per secundam */

interior f32
_distantia (
    f32 x,
    f32 z)
{
    redde (f32)sqrt((f64)(x * x + z * z));
}

interior f32
_intra (
    f32 v,
    f32 imum,
    f32 summum)
{
    redde v < imum ? imum : v > summum ? summum : v;
}

interior f32
_inter (
    Pedisequus* c,
      f32  imum,
      f32  summum)
{
    redde imum + (summum - imum) * sors_f32(&c->sors);
}

vacuum
pedisequi_incipere (
                    Pedisequus* c,
                      i64  semen,
                      i32  index,
    constans PedisequiDux* dux,
                      f32  x,
                      f32  z)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    sors_seminare(&c->sors, semen, (i64)index);
    c->x            = x;
    c->z            = z;
    c->ante_x       = dux->ante_x;
    c->ante_z       = dux->ante_z;
    c->humi         = VERUM;
    c->gradus       = _inter(c, 0.88f, 1.12f);
    c->tarditas     = _inter(c, 0.05f, 0.45f);
    c->latus        = _inter(c, -0.55f, 0.55f);
    c->retro        = _inter(c, -0.35f, 0.65f);
    c->phasis       = _inter(c, 0.0f, DUO_PI);
    c->dux_x        = dux->x;
    c->dux_z        = dux->z;
    c->vestigium_x  = dux->x - dux->ante_x * LORUM;
    c->vestigium_z  = dux->z - dux->ante_z * LORUM;
    c->meta_x       = x;
    c->meta_z       = z;
    c->specta_x     = dux->ante_x;
    c->specta_z     = dux->ante_z;
}

vacuum
pedisequi_sentire (
                    Pedisequus* c,
    constans PedisequiDux* dux,
                      f32  laxitas,
                      f32  dt)
{
    f32 m_x = dux->x - c->dux_x;
    f32 m_z = dux->z - c->dux_z;
    f32 l;
    f32 u;
    b32 it;

    si (dt <= 0.0f)
    {
        redde;
    }
    c->aetas += dt;
    si (_distantia(m_x, m_z) > DUCIS_SALTUS)
    {
        m_x              = 0.0f;
        m_z              = 0.0f;
        c->vestigium_x  = dux->x - dux->ante_x * LORUM;
        c->vestigium_z  = dux->z - dux->ante_z * LORUM;
    }
    c->dux_x  = dux->x;
    c->dux_z  = dux->z;
    /* celeritatem ducis tarde sentit, quisque sua tarditate */
    u          = _intra(dt / (0.04f + c->tarditas * laxitas), 0.0f, 1.0f);
    si (_distantia(m_x, m_z) < DUCIS_MOTUS * dt)
    {
        u = _intra(u * 3.0f, 0.0f, 1.0f);   /* sistentem citius */
    }
    c->dux_vx += (m_x / dt - c->dux_vx) * u;
    c->dux_vz += (m_z / dt - c->dux_vz) * u;

    m_x  = c->vestigium_x - dux->x;
    m_z  = c->vestigium_z - dux->z;
    l   = _distantia(m_x, m_z);
    si (l > LORUM)
    {
        c->vestigium_x = dux->x + m_x / l * LORUM;
        c->vestigium_z = dux->z + m_z / l * LORUM;
    }

    it         = _distantia(c->dux_vx, c->dux_vz) > DUCIS_MOTUS;
    c->tempus  = it == !c->otiosus ? 0.0f : c->tempus + dt;
    si (c->otiosus && (laxitas <= 0.0f || c->tempus > c->tarditas
        * laxitas))
    {
        c->otiosus = FALSUM;
    }
    alioquin si (!c->otiosus && laxitas > 0.0f
        && c->tempus > 0.35f + 1.6f * c->tarditas)
    {
        c->otiosus  = VERUM;
        c->mora     = _inter(c, 0.3f, 1.8f);
        c->meta_x   = c->x;
        c->meta_z   = c->z;
        c->specta_x = c->ante_x;
        c->specta_z = c->ante_z;
    }
}

/* locus in agmine: strictum et laxum pro laxitate miscentur */
interior vacuum
_agmen (
              constans Pedisequus* c,
       constans PedisequiDux* dux,
                         i32  locus,
                         f32  laxitas,
                         f32* x,
                         f32* z)
{
    f32 u      = _intra(laxitas * 2.0f, 0.0f, 1.0f);
    f32 retro  = PRIMUS_ORDO + (f32)(locus / ORDINIS) * INTER_ORDINES;
    f32 latus  = ((f32)(locus % ORDINIS) - 1.0f) * IN_ORDINE;
    f32 aurea  = ((f32)locus + 0.5f) * AUREA;
    f32 anguli = (aurea - (f32)floor((f64)aurea) - 0.5f) * 2.3f;
    f32 longe  = 1.1f + 0.68f * (f32)sqrt((f64)((f32)locus + 0.5f));
    f32 h_x     = dux->ante_x;
    f32 h_z     = dux->ante_z;
    f32 vx     = dux->x - c->vestigium_x;
    f32 vz     = dux->z - c->vestigium_z;
    f32 l      = _distantia(vx, vz);

    si (l > 0.05f)
    {
        vx  = h_x + (vx / l - h_x) * u;
        vz  = h_z + (vz / l - h_z) * u;
        l   = _distantia(vx, vz);
        si (l > 0.05f)
        {
            h_x = vx / l;
            h_z = vz / l;
        }
    }
    /* flabellum post ducem, non quadrata; et indoles sua */
    retro += ((f32)cos((f64)anguli) * longe + c->retro - retro) * laxitas;
    latus += ((f32)sin((f64)anguli) * longe + c->latus - latus) * laxitas;
    /* ordo currentium lente mutatur */
    retro += ERRANDI_RETRO * laxitas * (f32)sin((f64)(c->aetas
        * (0.9f + c->gradus * 0.6f) + c->phasis * 2.0f));
    latus += ERRANDI_LATUS * laxitas * (f32)sin((f64)(c->aetas
        * (0.5f + c->gradus * 0.7f) + c->phasis));
    *x = dux->x - h_x * retro - h_z * latus;
    *z = dux->z - h_z * retro + h_x * latus;
}

/* quid otiosus nunc agat: spatietur an circumspiciat */
interior vacuum
_deliberare (
                    Pedisequus* c,
    constans PedisequiDux* dux,
                      f32  laxitas)
{
    f32 a = _inter(c, 0.0f, DUO_PI);
    f32 x;
    f32 z;
    f32 l;

    c->mora    = _inter(c, 1.0f, 4.2f);
    c->haeret  = 0.0f;
    si (sors_f32(&c->sors) < 0.38f)
    {
        /* ducem aut quidlibet spectat */
        b32 ducem = sors_f32(&c->sors) < 0.55f;

        c->specta_x = ducem ? dux->x - c->x : (f32)sin((f64)a);
        c->specta_z = ducem ? dux->z - c->z : (f32)cos((f64)a);
        redde;
    }
    l  = _inter(c, 0.4f, 1.6f) * (0.4f + 0.6f * laxitas);
    x  = c->x + (f32)sin((f64)a) * l - dux->x;
    z  = c->z + (f32)cos((f64)a) * l - dux->z;
    l  = _distantia(x, z);
    si (l < 0.05f)
    {
        x  = (f32)sin((f64)a);
        z  = (f32)cos((f64)a);
        l  = 1.0f;
    }
    a          = _intra(l, OTII_PROXIMUM, OTII_ULTIMUM);
    c->meta_x  = dux->x + x / l * a;
    c->meta_z  = dux->z + z / l * a;
}

/* a vicinis recedit et cum eis congruit */
interior vacuum
_vicinos_curare (
              constans Pedisequus* comites,
                         i32  numerus,
                         i32  index,
       constans PedisequiDux* dux,
                         f32  laxitas,
                         f32* vx,
                         f32* vz)
{
    constans Pedisequus* c      = &comites[index];
               f32  spatium = VICINIA + 0.28f * laxitas;
               f32  summa_x = 0.0f;
               f32  summa_z = 0.0f;
               f32  pondus  = 0.0f;
               f32  pulsus_x = 0.0f;
               f32  pulsus_z = 0.0f;
               f32  x;
               f32  z;
               f32  l;
               i32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Pedisequus* v = &comites[k];

        si (k == index || !v->humi)
        {
            perge;
        }
        x  = c->x - v->x;
        z  = c->z - v->z;
        l  = _distantia(x, z);
        si (l < 1.8f)
        {
            summa_x  += v->vx;
            summa_z  += v->vz;
            pondus   += 1.0f;
        }
        si (l >= spatium)
        {
            perge;
        }
        si (l < 0.02f)
        {
            /* in eodem loco: quisque sua phasi discedit */
            x  = (f32)sin((f64)(c->phasis + (f32)index));
            z  = (f32)cos((f64)(c->phasis + (f32)index));
            l  = 1.0f;
            pulsus_x += x * PELLENDI;
            pulsus_z += z * PELLENDI;
            perge;
        }
        pulsus_x += x / l * (1.0f - l / spatium) * PELLENDI;
        pulsus_z += z / l * (1.0f - l / spatium) * PELLENDI;
    }
    l = _distantia(pulsus_x, pulsus_z);
    si (l > PULSUS_SUMMUS)
    {
        pulsus_x *= PULSUS_SUMMUS / l;
        pulsus_z *= PULSUS_SUMMUS / l;
    }
    *vx += pulsus_x;
    *vz += pulsus_z;
    si (pondus > 0.0f && !c->otiosus)
    {
        f32 u = 0.18f * laxitas;

        *vx += (summa_x / pondus - c->vx) * u * CONGRUENDI;
        *vz += (summa_z / pondus - c->vz) * u * CONGRUENDI;
    }
    /* duci de via cedit */
    x  = c->x - dux->x;
    z  = c->z - dux->z;
    l  = _distantia(x, z);
    si (l < DUCIS_VICINIA && l > 0.02f && laxitas > 0.0f)
    {
        *vx += x / l * (1.0f - l / DUCIS_VICINIA) * PELLENDI;
        *vz += z / l * (1.0f - l / DUCIS_VICINIA) * PELLENDI;
    }
}

vacuum
pedisequi_velle (
                      Pedisequus* comites,
                        i32  numerus,
                        i32  index,
      constans PedisequiDux* dux,
                        i32  locus,
    constans PedisequiMores* mores,
                        f32  dt,
                        f32* vx,
                        f32* vz)
{
    Pedisequus* c       = &comites[index];
      f32  laxitas = _intra(mores->laxitas, 0.0f, 1.0f);
      f32  summa   = mores->celeritas * (1.0f + (c->gradus - 1.0f)
          * laxitas);
      f32  satis   = 0.12f + 0.22f * laxitas;
      f32  volita;
      f32  x;
      f32  z;
      f32  l;
      f32  u;

    *vx = 0.0f;
    *vz = 0.0f;
    si (c->otiosus)
    {
        summa    *= OTII_CELERITAS;
        c->mora  -= dt;
        l         = _distantia(c->x - dux->x, c->z - dux->z);
        si (   c->mora <= 0.0f || c->haeret > 0.25f
            || (l > OTII_ULTIMUM + 1.2f && _distantia(c->meta_x
                - dux->x, c->meta_z - dux->z) > OTII_ULTIMUM + 0.1f))
        {
            _deliberare(c, dux, laxitas);
        }
        x = c->meta_x;
        z = c->meta_z;
        si (l > OTII_ULTIMUM + 1.2f)
        {
            summa *= 2.2f;       /* longe a duce non lente redit */
        }
    }
    alioquin
    {
        _agmen(c, dux, locus, laxitas, &x, &z);
        /* sinuosus currit */
        u    = (f32)sin((f64)(c->iter * 1.1f + c->phasis)) * 0.28f
            * laxitas;
        x   += -c->ante_z * u;
        z   += c->ante_x * u;
        *vx  = c->dux_vx;
        *vz  = c->dux_vz;
    }
    x  -= c->x;
    z  -= c->z;
    l   = _distantia(x, z);
    si (!c->otiosus)
    {
        /* relictus ad duplum festinat */
        summa *= 1.0f + _intra((l - 1.2f) / 2.5f, 0.0f, 1.0f);
    }
    si (l > satis)
    {
        u     = (l - satis * 0.5f) * 4.5f;
        *vx  += x / l * u;
        *vz  += z / l * u;
    }
    si (   !c->otiosus && laxitas > 0.0f
        && _distantia(c->dux_vx, c->dux_vz) < DUCIS_MOTUS)
    {
        /* dux constitit: nemo ab eo recedit ut locum suum impleat */
        x  = c->x - dux->x;
        z  = c->z - dux->z;
        l  = _distantia(x, z);
        u  = l > 0.01f ? (*vx * x + *vz * z) / l : 0.0f;
        si (u > 0.0f)
        {
            *vx -= x / l * u;
            *vz -= z / l * u;
        }
    }
    _vicinos_curare(comites, numerus, index, dux, laxitas, vx, vz);

    l = _distantia(*vx, *vz);
    si (l > summa)
    {
        *vx *= summa / l;
        *vz *= summa / l;
    }
    alioquin si (l < 0.25f)
    {
        *vx = 0.0f;
        *vz = 0.0f;
    }
    volita = _distantia(*vx, *vz);
    /* nemo subito currit aut sistit */
    x  = *vx - c->vx;
    z  = *vz - c->vz;
    l  = _distantia(x, z);
    u  = (c->otiosus ? 14.0f : 70.0f - 34.0f * laxitas) * dt;
    si (l > u && l > 0.0f)
    {
        *vx = c->vx + x / l * u;
        *vz = c->vz + z / l * u;
    }

    /* vultus */
    l = _distantia(*vx, *vz);
    si (l > 0.35f)
    {
        c->specta_x = *vx;
        c->specta_z = *vz;
    }
    si (volita > 0.5f)
    {
        x          = c->haeret;
        c->haeret  = _distantia(c->vx, c->vz) < 0.3f * volita ? x + dt
            : 0.0f;
    }
    alioquin
    {
        c->haeret = 0.0f;
    }
    l = _distantia(c->specta_x, c->specta_z);
    si (l > 0.01f)
    {
        f32 a = (f32)atan2((f64)c->ante_x, (f64)c->ante_z);
        f32 b = (f32)atan2((f64)c->specta_x, (f64)c->specta_z) - a;

        b  = b > DUO_PI * 0.5f ? b - DUO_PI
            : b < DUO_PI * -0.5f ? b + DUO_PI : b;
        u  = VERTENDI * dt * (c->otiosus ? 0.45f : 1.0f);
        a += _intra(b, -u, u);
        c->ante_x = (f32)sin((f64)a);
        c->ante_z = (f32)cos((f64)a);
    }
}

vacuum
pedisequi_renuntiare (
    Pedisequus* c,
      f32  x,
      f32  z,
      f32  dt)
{
    si (dt > 0.0f)
    {
        c->vx = (x - c->x) / dt;
        c->vz = (z - c->z) / dt;
    }
    c->iter  += _distantia(x - c->x, z - c->z);
    c->x      = x;
    c->z      = z;
}

f32
pedisequi_haeret (
    constans Pedisequus* c)
{
    redde c->haeret;
}
