/* probatio_particulae.c - Particulae: emissio, motus, vita, mensura,
 * solum, copia fixa, recepta, determinatio. */

#include "latina.h"
#include "credo.h"
#include "particulae.h"
#include "piscina.h"
#include <math.h>
#include <string.h>

interior b32
_prope (
    f32 a,
    f32 b,
    f32 tolerantia)
{
    redde fabs((f64)(a - b)) <= (f64)tolerantia;
}

/* receptum simplex: recta sursum, nihil aliud agit */
interior ParticulaeRecepta
_simplex (
    vacuum)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.dispersio         = 0.0f;
    r.celeritas_minima  = 2.0f;
    r.celeritas_maxima  = 2.0f;
    r.resistentia       = 0.0f;
    r.vita_minima       = 1.0f;
    r.vita_maxima       = 1.0f;
    redde r;
}

interior f32
_planum (
    vacuum* datum,
       f32  x,
       f32  z)
{
    (vacuum)x;
    (vacuum)z;
    redde *(f32*)datum;
}

interior vacuum
_sectio_creatio (
    CredoContextus* c)
{
    Particulae* p;
 ParticulaVisa  v;

    CREDO_GRADUS("argumenta prava NIHIL reddunt");
    CREDO_NIHIL(particulae_creare(NIHIL, XVI, I));
    CREDO_NIHIL(particulae_creare(c->piscina, ZEPHYRUM, I));

    CREDO_GRADUS("copia nova vacua est");
    p = particulae_creare(c->piscina, XVI, I);
    CREDO_NECESSE_NON_NIHIL(p);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_capacitas(p), XVI);
    CREDO_AEQUALIS_I32(particulae_omissae(p), ZEPHYRUM);
    CREDO_FALSUM(particulae_legere(p, ZEPHYRUM, &v));

    CREDO_GRADUS("NIHIL ubique tutum");
    CREDO_AEQUALIS_I32(particulae_numerus(NIHIL), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_capacitas(NIHIL), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_omissae(NIHIL), ZEPHYRUM);
    CREDO_FALSUM(particulae_legere(NIHIL, ZEPHYRUM, &v));
    CREDO_FALSUM(particulae_legere(p, ZEPHYRUM, NIHIL));
    particulae_gradi(NIHIL, 0.1f, NIHIL, NIHIL, NIHIL);
    particulae_purgare(NIHIL);
    {
        ParticulaeRecepta r = _simplex();

        CREDO_AEQUALIS_I32(particulae_emittere(NIHIL, &r, 0.0f, 0.0f,
            0.0f, I, NIHIL), ZEPHYRUM);
        CREDO_AEQUALIS_I32(particulae_emittere(p, NIHIL, 0.0f, 0.0f,
            0.0f, I, NIHIL), ZEPHYRUM);
        CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f,
            ZEPHYRUM, NIHIL), ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);
}

interior vacuum
_sectio_motus (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, LXIV, VII);
        ParticulaVisa  v;
                  f32  impetus[III];
                  f32  ventus[II];
                  i32  k;

    CREDO_NECESSE_NON_NIHIL(p);

    CREDO_GRADUS("emissa in puncto nascitur, genus recepti fert");
    r.genus = V;
    CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 3.0f, 4.0f, 5.0f, I,
        NIHIL), I);
    CREDO_AEQUALIS_I32(particulae_numerus(p), I);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.x == 3.0f && v.y == 4.0f && v.z == 5.0f);
    CREDO_AEQUALIS_S32(v.genus, V);
    CREDO_VERUM(v.aetas == 0.0f);
    CREDO_FALSUM(v.iacet);

    CREDO_GRADUS("recta sursum celeritate recepti movetur");
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.x, 3.0f, 1e-4f) && _prope(v.z, 5.0f, 1e-4f));
    CREDO_VERUM(_prope(v.y, 5.0f, 1e-3f));
    CREDO_VERUM(_prope(v.aetas, 0.5f, 1e-3f));

    CREDO_GRADUS("tempus non positivum nihil mutat");
    particulae_gradi(p, 0.0f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, -1.0f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.y, 5.0f, 1e-3f));

    CREDO_GRADUS("directio nulla: sursum; directio data normalizatur");
    particulae_purgare(p);
    r.directio[ZEPHYRUM]  = 0.0f;
    r.directio[I]         = 0.0f;
    r.directio[II]        = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    r.directio[ZEPHYRUM]  = 10.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.y, 0.5f, 1e-3f) && _prope(v.x, 0.0f, 1e-4f));
    CREDO_NECESSE(particulae_legere(p, I, &v));
    CREDO_VERUM(_prope(v.x, 0.5f, 1e-3f) && _prope(v.y, 0.0f, 1e-4f));

    CREDO_GRADUS("impetus additur");
    particulae_purgare(p);
    r                  = _simplex();
    impetus[ZEPHYRUM]  = 4.0f;
    impetus[I]         = 0.0f;
    impetus[II]        = -2.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, impetus);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.x, 2.0f, 1e-3f) && _prope(v.z, -1.0f, 1e-3f)
        && _prope(v.y, 1.0f, 1e-3f));

    CREDO_GRADUS("gravitas deorsum trahit, negativa tollit");
    particulae_purgare(p);
    r                   = _simplex();
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    r.gravitas          = 10.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    r.gravitas = -10.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    /* 1/2 g t^2 = 1.25; Euler per partes paulo plus */
    CREDO_VERUM(v.y < -1.2f && v.y > -1.6f);
    CREDO_NECESSE(particulae_legere(p, I, &v));
    CREDO_VERUM(v.y > 1.2f && v.y < 1.6f);

    CREDO_GRADUS("resistentia celeritatem minuit");
    particulae_purgare(p);
    r = _simplex();
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    r.resistentia = 3.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.y, 1.0f, 1e-3f));
    CREDO_NECESSE(particulae_legere(p, I, &v));
    CREDO_VERUM(v.y > 0.1f && v.y < 0.7f);

    CREDO_GRADUS("ventus eas quae pondus habent fert, ceteras non");
    particulae_purgare(p);
    r                   = _simplex();
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    r.venti_pondus = 8.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    ventus[ZEPHYRUM]  = 6.0f;
    ventus[I]         = -3.0f;
    per (k = ZEPHYRUM; k < IX; k++)
    {
        particulae_gradi(p, 0.1f, ventus, NIHIL, NIHIL);
    }
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.x == 0.0f && v.z == 0.0f);
    CREDO_NECESSE(particulae_legere(p, I, &v));
    /* post 0.9 s fere tota celeritas venti: plus quam dimidia via */
    CREDO_VERUM(v.x > 2.7f && v.x < 5.4f);
    CREDO_VERUM(v.z < -1.35f && v.z > -2.7f);
    CREDO_VERUM(v.y == 0.0f);

    CREDO_GRADUS("gradus longus idem ac breves multi dat");
    {
        Particulae* a = particulae_creare(c->piscina, IV, IX);
        Particulae* b = particulae_creare(c->piscina, IV, IX);
     ParticulaVisa  w;

        CREDO_NECESSE_NON_NIHIL(a);
        CREDO_NECESSE_NON_NIHIL(b);
        r              = _simplex();
        r.gravitas     = 5.0f;
        r.resistentia  = 1.0f;
        (vacuum)particulae_emittere(a, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
        (vacuum)particulae_emittere(b, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
        particulae_gradi(a, 0.2f, NIHIL, NIHIL, NIHIL);
        per (k = ZEPHYRUM; k < IV; k++)
        {
            particulae_gradi(b, 0.05f, NIHIL, NIHIL, NIHIL);
        }
        CREDO_NECESSE(particulae_legere(a, ZEPHYRUM, &v));
        CREDO_NECESSE(particulae_legere(b, ZEPHYRUM, &w));
        CREDO_VERUM(_prope(v.y, w.y, 1e-4f));
        CREDO_VERUM(_prope(v.aetas, w.aetas, 1e-4f));

        /* tempus ingens truncatur: non plus quam gradus maximus */
        particulae_gradi(a, 100.0f, NIHIL, NIHIL, NIHIL);
        CREDO_NECESSE(particulae_legere(a, ZEPHYRUM, &v));
        CREDO_VERUM(_prope(v.aetas, 0.2f + PARTICULAE_GRADUS_MAXIMUS,
            1e-3f));
    }
}

interior vacuum
_sectio_vita (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, CXXVIII, XI);
        ParticulaVisa  v;
                  i32  k;
                  i32  vivae;
                  f32  minima = 1e9f;
                  f32  maxima = 0.0f;

    CREDO_NECESSE_NON_NIHIL(p);

    CREDO_GRADUS("post vitam perit, non ante");
    r.vita_minima = 0.5f;
    r.vita_maxima = 0.5f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), I);
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);

    CREDO_GRADUS("vitae inter minimam et maximam sparguntur");
    r.vita_minima = 0.4f;
    r.vita_maxima = 1.2f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, C, NIHIL);
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.15f, NIHIL, NIHIL, NIHIL);
    /* 0.35 s: nulla adhuc periit */
    CREDO_AEQUALIS_I32(particulae_numerus(p), C);
    per (k = ZEPHYRUM; k < C; k++)
    {
        f32 vita;

        CREDO_NECESSE(particulae_legere(p, k, &v));
        vita    = 0.35f / v.aetas;
        minima  = vita < minima ? vita : minima;
        maxima  = vita > maxima ? vita : maxima;
    }
    CREDO_VERUM(minima >= 0.399f && minima < 0.5f);
    CREDO_VERUM(maxima <= 1.201f && maxima > 1.1f);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    /* 0.8 s: fere dimidia periit */
    vivae = particulae_numerus(p);
    CREDO_VERUM(vivae > XXX && vivae < LXX);
    per (k = ZEPHYRUM; k < vivae; k++)
    {
        /* superstites omnes vivae: aetas infra I */
        CREDO_NECESSE(particulae_legere(p, k, &v));
        CREDO_VERUM(v.aetas < 1.0f && v.aetas > 0.6f);
    }
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);

    CREDO_GRADUS("vita prava corrigitur");
    r.vita_minima = -1.0f;
    r.vita_maxima = -5.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), I);
    particulae_gradi(p, 0.02f, NIHIL, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);
}

interior vacuum
_sectio_mensura (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, CCLVI, XIII);
        ParticulaVisa  v;
                  i32  k;
                  f32  minima  = 1e9f;
                  f32  maxima  = 0.0f;
                  b32  varii   = FALSUM;
                  i32  primum  = ZEPHYRUM;

    CREDO_NECESSE_NON_NIHIL(p);

    CREDO_GRADUS("mensura: initio, summa in summo, fine");
    r.vita_minima     = 1.0f;
    r.vita_maxima     = 1.0f;
    r.mensura_initio  = 0.2f;
    r.mensura_summa   = 1.0f;
    r.mensura_fine    = 0.0f;
    r.summum          = 0.25f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.mensura, 0.2f, 1e-4f));
    particulae_gradi(p, 0.125f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.mensura, 0.6f, 1e-3f));
    particulae_gradi(p, 0.125f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.mensura, 1.0f, 1e-3f));
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.125f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.mensura, 0.5f, 1e-3f));
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.15f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.mensura < 0.05f && v.mensura >= 0.0f);

    CREDO_GRADUS("summum 0 et I: nulla divisio per nihil");
    particulae_purgare(p);
    r.summum = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    r.summum = 1.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.mensura, 1.0f, 1e-4f));
    CREDO_NECESSE(particulae_legere(p, I, &v));
    CREDO_VERUM(_prope(v.mensura, 0.2f, 1e-4f));
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.mensura, 0.5f, 1e-3f));
    CREDO_NECESSE(particulae_legere(p, I, &v));
    CREDO_VERUM(_prope(v.mensura, 0.6f, 1e-3f));

    CREDO_GRADUS("varietas mensurae intra limites; signa diversa");
    particulae_purgare(p);
    r                    = _simplex();
    r.mensura_initio     = 2.0f;
    r.mensura_summa      = 2.0f;
    r.mensura_fine       = 2.0f;
    r.mensurae_varietas  = 0.25f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, CC, NIHIL);
    per (k = ZEPHYRUM; k < CC; k++)
    {
        CREDO_NECESSE(particulae_legere(p, k, &v));
        minima = v.mensura < minima ? v.mensura : minima;
        maxima = v.mensura > maxima ? v.mensura : maxima;
        si (k == ZEPHYRUM)
        {
            primum = v.signum;
        }
        alioquin si (v.signum != primum)
        {
            varii = VERUM;
        }
    }
    CREDO_VERUM(minima >= 1.499f && minima < 1.6f);
    CREDO_VERUM(maxima <= 2.501f && maxima > 2.4f);
    CREDO_VERUM(varii);

    CREDO_GRADUS("mensurae negativae fiunt 0");
    particulae_purgare(p);
    r                 = _simplex();
    r.mensura_initio  = -3.0f;
    r.mensura_summa   = -3.0f;
    r.mensura_fine    = -3.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.mensura == 0.0f);

    CREDO_GRADUS("gyrus: angulus in [0, 360) manet et mutatur");
    particulae_purgare(p);
    r              = _simplex();
    r.gyrus        = 720.0f;
    r.vita_minima  = 5.0f;
    r.vita_maxima  = 5.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, XXXII, NIHIL);
    {
        f32 ante[XXXII];
        i32 mutati = ZEPHYRUM;
        i32 j;

        per (k = ZEPHYRUM; k < XXXII; k++)
        {
            CREDO_NECESSE(particulae_legere(p, k, &v));
            ante[k] = v.angulus;
        }
        per (j = ZEPHYRUM; j < XX; j++)
        {
            particulae_gradi(p, 0.1f, NIHIL, NIHIL, NIHIL);
            per (k = ZEPHYRUM; k < XXXII; k++)
            {
                CREDO_NECESSE(particulae_legere(p, k, &v));
                CREDO_VERUM(v.angulus >= 0.0f && v.angulus < 360.0f);
                si (j == ZEPHYRUM && !_prope(v.angulus, ante[k], 0.5f))
                {
                    mutati++;
                }
            }
        }
        CREDO_MAIOR_I32(mutati, XXV);
    }
}

interior vacuum
_sectio_dispersio (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, DXII, XVII);
        ParticulaVisa  v;
                  i32  k;
                  f32  maximus       = 0.0f;
                  f32  latus_summum  = 0.0f;
                  i32  deorsum       = ZEPHYRUM;
                  f32  celerrima     = 0.0f;
                  f32  tardissima    = 1e9f;

    CREDO_NECESSE_NON_NIHIL(p);

    CREDO_GRADUS("radius: loca in disco iacente");
    r.radius            = 2.0f;
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    (vacuum)particulae_emittere(p, &r, 10.0f, 1.0f, -10.0f, CCC, NIHIL);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        f32 d;

        CREDO_NECESSE(particulae_legere(p, k, &v));
        d = (f32)sqrt((f64)((v.x - 10.0f) * (v.x - 10.0f)
            + (v.z + 10.0f) * (v.z + 10.0f)));
        maximus = d > maximus ? d : maximus;
        CREDO_VERUM(v.y == 1.0f);
    }
    CREDO_VERUM(maximus <= 2.001f && maximus > 1.7f);

    CREDO_GRADUS("dispersio modica: late sed sursum");
    particulae_purgare(p);
    r                   = _simplex();
    r.dispersio         = 0.6f;
    r.celeritas_minima  = 1.0f;
    r.celeritas_maxima  = 3.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, CCC, NIHIL);
    particulae_gradi(p, 0.1f, NIHIL, NIHIL, NIHIL);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        f32 latus;
        f32 via;

        CREDO_NECESSE(particulae_legere(p, k, &v));
        latus = (f32)sqrt((f64)(v.x * v.x + v.z * v.z));
        via = (f32)sqrt((f64)(v.x * v.x + v.y * v.y + v.z * v.z));
        latus_summum = latus > latus_summum ? latus : latus_summum;
        celerrima = via > celerrima ? via : celerrima;
        tardissima = via < tardissima ? via : tardissima;
        si (v.y <= 0.0f)
        {
            deorsum++;
        }
    }
    CREDO_AEQUALIS_I32(deorsum, ZEPHYRUM);
    CREDO_VERUM(latus_summum > 0.08f);
    /* celeritas inter I et III: via inter 0.1 et 0.3 */
    CREDO_VERUM(tardissima >= 0.099f && tardissima < 0.13f);
    CREDO_VERUM(celerrima <= 0.301f && celerrima > 0.27f);

    CREDO_GRADUS("directio longa eandem dispersionem dat ac brevis");
    particulae_purgare(p);
    r.directio[I]  = 500.0f;
    latus_summum   = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, CCC, NIHIL);
    particulae_gradi(p, 0.1f, NIHIL, NIHIL, NIHIL);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        f32 latus;

        CREDO_NECESSE(particulae_legere(p, k, &v));
        latus         = (f32)sqrt((f64)(v.x * v.x + v.z * v.z));
        latus_summum  = latus > latus_summum ? latus : latus_summum;
    }
    CREDO_VERUM(latus_summum > 0.08f);
    r.directio[I] = 1.0f;

    CREDO_GRADUS("dispersio magna: quoquoversus, etiam deorsum");
    particulae_purgare(p);
    r.dispersio  = 20.0f;
    deorsum      = ZEPHYRUM;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, CCC, NIHIL);
    particulae_gradi(p, 0.1f, NIHIL, NIHIL, NIHIL);
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        CREDO_NECESSE(particulae_legere(p, k, &v));
        si (v.y < 0.0f)
        {
            deorsum++;
        }
    }
    CREDO_VERUM(deorsum > C && deorsum < CC);
}

interior vacuum
_sectio_solum (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, XVI, XIX);
        ParticulaVisa  v;
                  f32  solum = 1.0f;
                  i32  k;

    CREDO_NECESSE_NON_NIHIL(p);
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    r.gravitas          = 20.0f;
    r.vita_minima       = 3.0f;
    r.vita_maxima       = 3.0f;
    r.gyrus             = 90.0f;

    CREDO_GRADUS("HUMUS_NULLA per solum cadit");
    r.humus = PARTICULAE_HUMUS_NULLA;
    (vacuum)particulae_emittere(p, &r, 0.0f, 2.0f, 0.0f, I, NIHIL);
    per (k = ZEPHYRUM; k < X; k++)
    {
        particulae_gradi(p, 0.1f, NIHIL, _planum, &solum);
    }
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.y < 0.0f);
    CREDO_FALSUM(v.iacet);

    CREDO_GRADUS("HUMUS_SISTIT in solo iacet, non movetur, vita finit");
    particulae_purgare(p);
    r.humus         = PARTICULAE_HUMUS_SISTIT;
    r.venti_pondus  = 5.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 2.0f, 0.0f, I, NIHIL);
    per (k = ZEPHYRUM; k < X; k++)
    {
        particulae_gradi(p, 0.1f, NIHIL, _planum, &solum);
    }
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.y == 1.0f);
    CREDO_VERUM(v.iacet);
    {
        f32 ventus[II];
        f32 x        = v.x;
        f32 angulus  = v.angulus;

        ventus[ZEPHYRUM]  = 9.0f;
        ventus[I]         = 9.0f;
        per (k = ZEPHYRUM; k < X; k++)
        {
            particulae_gradi(p, 0.1f, ventus, _planum, &solum);
        }
        CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
        CREDO_VERUM(v.x == x && v.y == 1.0f);
        CREDO_VERUM(v.angulus == angulus);
        CREDO_VERUM(v.iacet);
    }
    per (k = ZEPHYRUM; k < XII; k++)
    {
        particulae_gradi(p, 0.1f, NIHIL, _planum, &solum);
    }
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);

    CREDO_GRADUS("HUMUS_PERIT solum tangens perit");
    r.humus = PARTICULAE_HUMUS_PERIT;
    (vacuum)particulae_emittere(p, &r, 0.0f, 2.0f, 0.0f, III, NIHIL);
    particulae_gradi(p, 0.1f, NIHIL, _planum, &solum);
    CREDO_AEQUALIS_I32(particulae_numerus(p), III);
    per (k = ZEPHYRUM; k < V; k++)
    {
        particulae_gradi(p, 0.1f, NIHIL, _planum, &solum);
    }
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);

    CREDO_GRADUS("sine functione altitudinis solum neglegitur");
    (vacuum)particulae_emittere(p, &r, 0.0f, 2.0f, 0.0f, I, NIHIL);
    per (k = ZEPHYRUM; k < X; k++)
    {
        particulae_gradi(p, 0.1f, NIHIL, NIHIL, NIHIL);
    }
    CREDO_AEQUALIS_I32(particulae_numerus(p), I);

    CREDO_GRADUS("humus ignota ut NULLA");
    particulae_purgare(p);
    r.humus = XCIX;
    (vacuum)particulae_emittere(p, &r, 0.0f, 2.0f, 0.0f, I, NIHIL);
    per (k = ZEPHYRUM; k < X; k++)
    {
        particulae_gradi(p, 0.1f, NIHIL, _planum, &solum);
    }
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.y < 0.0f);
}

interior vacuum
_sectio_copia (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, VIII, XXIII);
        ParticulaVisa  v;
                  i32  k;

    CREDO_NECESSE_NON_NIHIL(p);

    CREDO_GRADUS("copia plena: ultra eam omittuntur et numerantur");
    CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, V,
        NIHIL), V);
    CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, V,
        NIHIL), III);
    CREDO_AEQUALIS_I32(particulae_numerus(p), VIII);
    CREDO_AEQUALIS_I32(particulae_omissae(p), II);
    CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, IV,
        NIHIL), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_omissae(p), VI);
    CREDO_FALSUM(particulae_legere(p, VIII, &v));

    CREDO_GRADUS("mortuae locum reddunt");
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.05f, NIHIL, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f,
        VIII, NIHIL), VIII);

    CREDO_GRADUS("purgare omnes delet, omissas servat");
    particulae_purgare(p);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_omissae(p), VI);

    CREDO_GRADUS("partim pereunt: superstites integrae manent");
    r.vita_minima  = 0.3f;
    r.vita_maxima  = 0.3f;
    r.genus        = I;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, IV, NIHIL);
    r.vita_minima  = 2.0f;
    r.vita_maxima  = 2.0f;
    r.genus        = II;
    (vacuum)particulae_emittere(p, &r, 7.0f, 0.0f, 0.0f, IV, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), IV);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        CREDO_NECESSE(particulae_legere(p, k, &v));
        CREDO_AEQUALIS_S32(v.genus, II);
        CREDO_VERUM(v.x == 7.0f);
        CREDO_VERUM(_prope(v.aetas, 0.25f, 1e-3f));
    }
}

interior vacuum
_sectio_recepta (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, CXXVIII, XXIX);
        ParticulaVisa  v;
                  i32  k;

    CREDO_NECESSE_NON_NIHIL(p);

    CREDO_GRADUS("receptum transcribitur: vocans suum mutare potest");
    r.gravitas          = 10.0f;
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    r.gravitas = -10.0f;
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.y < 0.0f);

    CREDO_GRADUS("recepta diversa nimia negantur et numerantur");
    particulae_purgare(p);
    r = _simplex();
    per (k = ZEPHYRUM; k < PARTICULAE_RECEPTA_MAXIMA; k++)
    {
        r.genus = (s32)k;
        CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f,
            I, NIHIL), I);
    }
    r.genus = M;
    CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, III,
        NIHIL), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_omissae(p), III);
    /* idem receptum iterum: locum novum non petit */
    r.genus = V;
    CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, II,
        NIHIL), II);

    CREDO_GRADUS("receptum cuius particulae perierunt locum reddit");
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.25f, NIHIL, NIHIL, NIHIL);
    particulae_gradi(p, 0.05f, NIHIL, NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);
    per (k = ZEPHYRUM; k < PARTICULAE_RECEPTA_MAXIMA; k++)
    {
        r.genus = (s32)(C + k);
        CREDO_AEQUALIS_I32(particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f,
            I, NIHIL), I);
    }
    per (k = ZEPHYRUM; k < PARTICULAE_RECEPTA_MAXIMA; k++)
    {
        CREDO_NECESSE(particulae_legere(p, k, &v));
        CREDO_AEQUALIS_S32(v.genus, (s32)(C + k));
    }
}

interior vacuum
_sectio_determinatio (
    CredoContextus* c)
{
    ParticulaeRecepta  r = particulae_recepta_ordinaria();
           Particulae* a = particulae_creare(c->piscina, CXXVIII, XLII);
           Particulae* b = particulae_creare(c->piscina, CXXVIII, XLII);
           Particulae* d = particulae_creare(c->piscina, CXXVIII,
               XLIII);
        ParticulaVisa v;
        ParticulaVisa w;
                  i32 k;
                  i32 j;
                  b32 differt = FALSUM;

    CREDO_NECESSE_NON_NIHIL(a);
    CREDO_NECESSE_NON_NIHIL(b);
    CREDO_NECESSE_NON_NIHIL(d);
    r.dispersio          = 1.0f;
    r.radius             = 1.0f;
    r.gravitas           = 3.0f;
    r.vita_minima        = 0.5f;
    r.vita_maxima        = 2.0f;
    r.mensurae_varietas  = 0.3f;
    r.gyrus              = 200.0f;

    CREDO_GRADUS("idem semen, eaedem vocationes: eaedem particulae");
    per (j = ZEPHYRUM; j < XX; j++)
    {
        (vacuum)particulae_emittere(a, &r, (f32)j, 0.0f, 0.0f, V,
            NIHIL);
        (vacuum)particulae_emittere(b, &r, (f32)j, 0.0f, 0.0f, V,
            NIHIL);
        (vacuum)particulae_emittere(d, &r, (f32)j, 0.0f, 0.0f, V,
            NIHIL);
        particulae_gradi(a, 0.07f, NIHIL, NIHIL, NIHIL);
        particulae_gradi(b, 0.07f, NIHIL, NIHIL, NIHIL);
        particulae_gradi(d, 0.07f, NIHIL, NIHIL, NIHIL);
    }
    CREDO_AEQUALIS_I32(particulae_numerus(a), particulae_numerus(b));
    CREDO_MAIOR_I32(particulae_numerus(a), XX);
    per (k = ZEPHYRUM; k < particulae_numerus(a); k++)
    {
        CREDO_NECESSE(particulae_legere(a, k, &v));
        CREDO_NECESSE(particulae_legere(b, k, &w));
        CREDO_VERUM(memcmp(&v, &w, magnitudo(v)) == ZEPHYRUM);
        si (   particulae_legere(d, k, &w)
            && (w.x != v.x || w.y != v.y || w.signum != v.signum))
        {
            differt = VERUM;
        }
    }

    CREDO_GRADUS("semen aliud: aliae");
    CREDO_VERUM(differt);
}

interior vacuum
_sectio_cadentia (
    CredoContextus* c)
{
    ParticulaeRecepta  r = _simplex();
           Particulae* p = particulae_creare(c->piscina, DC, XXIII);
        ParticulaVisa  v;
                  f32  solum      = 0.0f;
                  f32  x_minimum  = 1e9f;
                  f32  x_maximum  = -1e9f;
                  f32  y_minimum  = 1e9f;
                  f32  y_maximum  = -1e9f;
                  f32  angulare   = 0.0f;
                  f32  x_initio;
                  i32  k;

    CREDO_NECESSE_NON_NIHIL(p);
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    r.vita_minima       = 100.0f;
    r.vita_maxima       = 100.0f;

    CREDO_GRADUS("quadrata: loca in quadrato, anguli quoque tenentur");
    r.radius         = 4.0f;
    r.quadrata       = VERUM;
    r.spatium_altum  = 6.0f;
    (vacuum)particulae_emittere(p, &r, 10.0f, 2.0f, -3.0f, D, NIHIL);
    per (k = ZEPHYRUM; k < D; k++)
    {
        f32 d_x;
        f32 d_z;

        CREDO_NECESSE(particulae_legere(p, k, &v));
        d_x = (f32)fabs((f64)(v.x - 10.0f));
        d_z = (f32)fabs((f64)(v.z + 3.0f));
        CREDO_VERUM(d_x <= 4.0f && d_z <= 4.0f);
        si (d_x * d_x + d_z * d_z > angulare)
        {
            angulare = d_x * d_x + d_z * d_z;
        }
        x_minimum = v.x < x_minimum ? v.x : x_minimum;
        x_maximum = v.x > x_maximum ? v.x : x_maximum;
        y_minimum = v.y < y_minimum ? v.y : y_minimum;
        y_maximum = v.y > y_maximum ? v.y : y_maximum;
    }
    /* discus radii IV numquam ultra XVI; quadratum ad XXXII it */
    CREDO_VERUM(angulare > 20.0f);
    CREDO_VERUM(x_minimum < 7.0f && x_maximum > 13.0f);

    CREDO_GRADUS("spatium altum: a puncto sursum, numquam infra");
    CREDO_VERUM(y_minimum >= 2.0f && y_minimum < 3.0f);
    CREDO_VERUM(y_maximum > 7.0f && y_maximum <= 8.0f);

    CREDO_GRADUS("numerus generis: per genus recepti");
    r.genus = VII;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, XI, NIHIL);
    CREDO_AEQUALIS_I32(particulae_numerus_generis(p, ZEPHYRUM), D);
    CREDO_AEQUALIS_I32(particulae_numerus_generis(p, VII), XI);
    CREDO_AEQUALIS_I32(particulae_numerus_generis(p, III), ZEPHYRUM);
    CREDO_AEQUALIS_I32(particulae_numerus_generis(NIHIL, VII),
        ZEPHYRUM);

    CREDO_GRADUS("fluctus: huc illuc fertur et redit, non abit");
    particulae_purgare(p);
    r                   = _simplex();
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    r.vita_minima       = 100.0f;
    r.vita_maxima       = 100.0f;
    r.fluctus           = 1.0f;
    r.fluctus_tempus    = 2.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    x_minimum = 1e9f;
    x_maximum = -1e9f;
    per (k = ZEPHYRUM; k < CC; k++)
    {
        particulae_gradi(p, 0.05f, NIHIL, NIHIL, NIHIL);
        CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
        x_minimum = v.x < x_minimum ? v.x : x_minimum;
        x_maximum = v.x > x_maximum ? v.x : x_maximum;
    }
    /* amplitudo = fluctus * tempus / (2 pi) = 0.318: latitudo
     * motus circa 0.64, et post V fluctus integros prope initium */
    CREDO_VERUM(x_maximum - x_minimum > 0.5f);
    CREDO_VERUM(x_maximum - x_minimum < 0.8f);
    CREDO_VERUM(_prope(v.x, 0.0f, 0.05f));
    CREDO_VERUM(_prope(v.y, 0.0f, 1e-5f));

    CREDO_GRADUS("fluctus sine tempore: tempus I fit, non NaN");
    particulae_purgare(p);
    r.fluctus_tempus = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 0.0f, 0.0f, I, NIHIL);
    particulae_gradi(p, 0.2f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.x == v.x && v.z == v.z);
    CREDO_VERUM(fabs((f64)v.x) < 1.0);

    CREDO_GRADUS("arca: quae exit per latus oppositum redit");
    particulae_purgare(p);
    r                     = _simplex();
    r.directio[ZEPHYRUM]  = 1.0f;
    r.directio[I]         = 0.0f;
    r.celeritas_minima    = 10.0f;
    r.celeritas_maxima    = 10.0f;
    r.vita_minima         = 100.0f;
    r.vita_maxima         = 100.0f;
    r.arca                = 5.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 1.0f, 2.0f, I, NIHIL);
    per (k = ZEPHYRUM; k < XL; k++)
    {
        particulae_gradi(p, 0.05f, NIHIL, NIHIL, NIHIL);
        CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
        CREDO_VERUM(v.x >= -5.001f && v.x <= 5.001f);
    }
    /* XX unitates in arca lati X: bis circumiit, iterum in 0 */
    CREDO_VERUM(_prope(v.x, 0.0f, 0.01f));
    CREDO_VERUM(_prope(v.z, 2.0f, 1e-5f));
    CREDO_VERUM(_prope(v.y, 1.0f, 1e-5f));

    CREDO_GRADUS("centrum motum: particula eodem intervallo sequitur");
    x_initio = v.x;
    particulae_centrum_ponere(p, 1000.0f, -400.0f);
    particulae_gradi(p, 0.001f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.x >= 995.0f && v.x <= 1005.0f);
    CREDO_VERUM(v.z >= -405.0f && v.z <= -395.0f);
    /* involutio per multipla lateris: 1000 = C latera */
    CREDO_VERUM(_prope(v.x - 1000.0f, x_initio + 0.01f, 0.02f));
    particulae_centrum_ponere(NIHIL, 0.0f, 0.0f);

    CREDO_GRADUS("sine arca centrum nihil valet");
    particulae_purgare(p);
    r.arca = 0.0f;
    (vacuum)particulae_emittere(p, &r, 0.0f, 1.0f, 2.0f, I, NIHIL);
    particulae_gradi(p, 0.1f, NIHIL, NIHIL, NIHIL);
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(_prope(v.x, 1.0f, 0.01f));

    CREDO_GRADUS("iacens extra arcam perit, intra manet");
    particulae_purgare(p);
    particulae_centrum_ponere(p, 0.0f, 0.0f);
    r                   = _simplex();
    r.celeritas_minima  = 0.0f;
    r.celeritas_maxima  = 0.0f;
    r.gravitas          = 30.0f;
    r.vita_minima       = 100.0f;
    r.vita_maxima       = 100.0f;
    r.humus             = PARTICULAE_HUMUS_SISTIT;
    r.arca              = 5.0f;
    (vacuum)particulae_emittere(p, &r, 3.0f, 1.0f, 0.0f, I, NIHIL);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        particulae_gradi(p, 0.05f, NIHIL, _planum, &solum);
    }
    CREDO_NECESSE(particulae_legere(p, ZEPHYRUM, &v));
    CREDO_VERUM(v.iacet);
    particulae_centrum_ponere(p, 6.0f, 0.0f);
    particulae_gradi(p, 0.05f, NIHIL, _planum, &solum);
    CREDO_AEQUALIS_I32(particulae_numerus(p), I);
    particulae_centrum_ponere(p, 9.0f, 0.0f);
    particulae_gradi(p, 0.05f, NIHIL, _planum, &solum);
    CREDO_AEQUALIS_I32(particulae_numerus(p), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "creatio", _sectio_creatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vita", _sectio_vita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mensura", _sectio_mensura, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dispersio", _sectio_dispersio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solum", _sectio_solum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "copia", _sectio_copia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recepta", _sectio_recepta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "determinatio", _sectio_determinatio, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "cadentia", _sectio_cadentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("particulae", SECTIONES);
}
