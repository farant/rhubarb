/* probatio_corpora_iter.c - vide corpora_iter.h
 *
 * proximum, linea, iter contra computata et contra iudicem crassum qui
 * viam mille passibus percurrit; res mota per rem motam non transit.
 */
#include "latina.h"
#include "corpora.h"
#include "corpora_forma.h"
#include "corpora_iter.h"
#include "credo.h"
#include "piscina.h"
#include "sors.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMEN     0x17E5u
#define CASUS     CD
#define PASSUS    1000u
#define CORPORA_IN_CASU  VI

nomen structura {
          Piscina* piscina;
    CorporaMundus* mundus;
} Theatrum;

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior CorporaSitus
_situs (
    StereometriaVector p)
{
    CorporaSitus s = corpora_situs_identitas();

    s.positio = p;
    redde s;
}

/* tres numeri ordine certo: argumenta C ordine incerto computat */
interior StereometriaVector
_fortuitum (
                  Sors* s,
    StereometriaVector  imum,
    StereometriaVector  latitudo)
{
    f32 x = sors_f32(s);
    f32 y = sors_f32(s);
    f32 z = sors_f32(s);

    redde _v(imum.x + x * latitudo.x, imum.y + y * latitudo.y,
        imum.z + z * latitudo.z);
}

interior vacuum
_aperire (
    Theatrum* t)
{
    CorporaCapacitas c = corpora_capacitas_ordinaria();

    c.corpora  = CXXVIII;
    c.formae   = CXXVIII;
    c.tactus   = 1024u;
    c.convexa  = CXXVIII;
    t->piscina  = piscina_generare_dynamicum("probatio_corpora_iter",
        1048576u);
    t->mundus   = corpora_creare(t->piscina, &c, NIHIL);
    CREDO_NON_NIHIL (t->mundus);
}

interior CorporaManubrium
_addere_formam (
                Theatrum* t,
    CorporaCorporisGenus  genus,
            CorporaSitus  situs,
            CorporaForma  forma)
{
    CorporaManubrium m = corpora_addere(t->mundus, genus, &situs);

    CREDO_VERUM (corpora_formam_addere(t->mundus, m, &forma, NIHIL,
        NIHIL));
    redde m;
}

interior CorporaManubrium
_capsam (
                Theatrum* t,
    CorporaCorporisGenus  genus,
      StereometriaVector  p,
      StereometriaVector  dimidium)
{
    CorporaConvexum c;

    corpora_convexum_capsa(dimidium, &c);
    redde _addere_formam(t, genus, _situs(p),
        corpora_forma_convexum(&c));
}

interior CorporaIter
_iter (
    StereometriaVector a,
    StereometriaVector b,
                   f32 radius)
{
    CorporaIter i;

    memset(&i, ZEPHYRUM, magnitudo(i));
    i.a       = a;
    i.b       = b;
    i.radius  = radius;
    redde i;
}

interior vacuum
_sectio_proximum (
    CredoContextus* contextus)
{
       CorporaConvexum c;
          CorporaForma capsa;
          CorporaForma capsula  = corpora_forma_capsula(_v(0.0f, -1.0f,
              0.0f), _v(0.0f, 1.0f, 0.0f), 0.5f);
          CorporaSitus s        = _situs(_v(10.0f, 0.0f, 0.0f));
    StereometriaVector p;

    (vacuum)contextus;
    corpora_convexum_capsa(_v(1.0f, 1.0f, 1.0f), &c);
    capsa = corpora_forma_convexum(&c);
    /* contra faciem, contra angulum, intus, nimis longe */
    CREDO_F32_PROXIMUS (corpora_proximum(&capsa, &s, _v(13.0f, 0.2f,
        0.3f), 5.0f, &p), 2.0f, 1.0e-4f);
    CREDO_F32_PROXIMUS (p.x, 11.0f, 1.0e-3f);
    CREDO_F32_PROXIMUS (p.y, 0.2f, 1.0e-3f);
    CREDO_F32_PROXIMUS (p.z, 0.3f, 1.0e-3f);
    CREDO_F32_PROXIMUS (corpora_proximum(&capsa, &s, _v(13.0f, 3.0f,
        2.0f), 5.0f, &p), 3.0f, 1.0e-3f);
    CREDO_F32_PROXIMUS (p.y, 1.0f, 2.0e-3f);
    CREDO_F32_PROXIMUS (corpora_proximum(&capsa, &s, _v(10.1f, 0.0f,
        0.0f), 5.0f, &p), 0.0f, 0.0f);
    CREDO_F32_PROXIMUS (p.x, 10.1f, 0.0f);
    CREDO_VERUM (corpora_proximum(&capsa, &s, _v(20.0f, 0.0f, 0.0f),
        5.0f, &p) < 0.0f);
    CREDO_F32_PROXIMUS (corpora_proximum(&capsula, &s, _v(12.0f, 0.5f,
        0.0f), 5.0f, &p), 1.5f, 1.0e-4f);
    CREDO_F32_PROXIMUS (corpora_proximum(&capsula, &s, _v(10.0f, 3.0f,
        0.0f), 5.0f, &p), 1.5f, 1.0e-4f);
}

interior vacuum
_sectio_linea (
    CredoContextus* contextus)
{
            Theatrum t;
    CorporaSoliMores solum = corpora_solum_ordinarium();

    (vacuum)contextus;
    _aperire(&t);
    (vacuum)_capsam(&t, CORPORA_FIXUM, _v(0.0f, 1.0f, 0.0f), _v(0.1f,
        1.0f, 2.0f));
    (vacuum)_capsam(&t, CORPORA_MOBILE, _v(5.0f, 1.0f, 0.0f), _v(0.5f,
        0.5f, 0.5f));
    /* per murum; super eum; iuxta; ante; per mobile */
    CREDO_FALSUM (corpora_linea_patet(t.mundus, _v(-2.0f, 1.0f, 0.0f),
        _v(2.0f, 1.0f, 0.0f)));
    CREDO_VERUM (corpora_linea_patet(t.mundus, _v(-2.0f, 2.1f, 0.0f),
        _v(2.0f, 2.1f, 0.0f)));
    CREDO_VERUM (corpora_linea_patet(t.mundus, _v(-2.0f, 1.0f, 2.1f),
        _v(2.0f, 1.0f, 2.1f)));
    CREDO_VERUM (corpora_linea_patet(t.mundus, _v(-2.0f, 1.0f, 0.0f),
        _v(-0.2f, 1.0f, 0.0f)));
    CREDO_VERUM (corpora_linea_patet(t.mundus, _v(3.0f, 1.0f, 0.0f),
        _v(7.0f, 1.0f, 0.0f)));
    /* solum sistit nisi per foramen */
    solum.solum.foramen.x       = 5.0f;
    solum.solum.foramen.radius  = 1.0f;
    CREDO_VERUM (corpora_linea_patet(t.mundus, _v(3.0f, 1.0f, 5.0f),
        _v(3.0f, -1.0f, 5.0f)));
    CREDO_VERUM (corpora_solum_ponere(t.mundus, &solum));
    CREDO_FALSUM (corpora_linea_patet(t.mundus, _v(3.0f, 1.0f, 5.0f),
        _v(3.0f, -1.0f, 5.0f)));
    CREDO_VERUM (corpora_linea_patet(t.mundus, _v(5.0f, 3.0f, 0.0f),
        _v(5.0f, -1.0f, 0.0f)));
    piscina_destruere(t.piscina);
}

/* linea contra iudicem: puncta mille, distantia a quaque forma */
interior vacuum
_sectio_linea_iudex (
    CredoContextus* contextus)
{
    Sors s;
     i32 discordant  = ZEPHYRUM;
     i32 obstant     = ZEPHYRUM;
     i32 k;

    (vacuum)contextus;
    sors_seminare(&s, SEMEN, ZEPHYRUM);
    per (k = ZEPHYRUM; k < CASUS; k++)
    {
              Theatrum t;
          CorporaForma forma;
       CorporaConvexum c;
          CorporaSitus situs = _situs(_v(0.0f, 0.0f, 0.0f));
    StereometriaVector a = _fortuitum(&s, _v(-3.0f, -3.0f, -3.0f),
        _v(6.0f, 6.0f, 0.0f));
    StereometriaVector b = _fortuitum(&s, _v(-3.0f, -3.0f, 3.0f),
        _v(6.0f, 6.0f, 0.0f));
                   f32 minima = 100.0f;
                   b32 patet;
                   i32 i;

        _aperire(&t);
        corpora_convexum_capsa(_v(0.8f, 1.1f, 0.6f), &c);
        forma = k % III == ZEPHYRUM ? corpora_forma_convexum(&c)
            : k % III == I ? corpora_forma_sphaera(_v(0.2f, 0.1f, 0.0f),
            1.2f) : corpora_forma_capsula(_v(-0.7f, 0.0f, 0.0f),
            _v(0.7f, 0.9f, 0.0f), 0.5f);
        situs.versio.x = sors_f32(&s);
        situs.versio.y = sors_f32(&s);
        situs.versio    = stereometria_quaternio_normalizare(
            situs.versio);
        (vacuum)_addere_formam(&t, CORPORA_FIXUM, situs, forma);
        per (i = ZEPHYRUM; i <= PASSUS; i++)
        {
                           f32 q = (f32)i / (f32)PASSUS;
            StereometriaVector p;
            StereometriaVector locus = _v(a.x + (b.x - a.x) * q,
                a.y + (b.y - a.y) * q, a.z + (b.z - a.z) * q);
            f32 d = corpora_proximum(&forma, &situs, locus, 100.0f,
                &p);

            minima = d < minima ? d : minima;
        }
        patet    = corpora_linea_patet(t.mundus, a, b);
        obstant  += patet ? ZEPHYRUM : I;
        /* iudex crassus est: strictura intra 5 mm non iudicatur */
        si (patet ? minima == 0.0f : minima > 0.005f)
        {
            discordant++;
        }
        piscina_destruere(t.piscina);
    }
    imprimere("\n    linea: obstant %u ex %u\n", obstant, CASUS);
    CREDO_VERUM (obstant > L && obstant < CASUS - L);
    CREDO_AEQUALIS_I32 (discordant, ZEPHYRUM);
}

interior vacuum
_sectio_iter (
    CredoContextus* contextus)
{
         Theatrum t;
      CorporaIter i;
      CorporaMeta m[II];
  CorporaOffensio o;
 CorporaManubrium murus;
 CorporaManubrium cista;
 CorporaSoliMores solum = corpora_solum_ordinarium();

    (vacuum)contextus;
    memset(m, ZEPHYRUM, magnitudo(m));
    _aperire(&t);
    murus = _capsam(&t, CORPORA_FIXUM, _v(10.0f, 1.0f, 0.0f), _v(0.1f,
        1.0f, 2.0f));
    cista = _capsam(&t, CORPORA_MOBILE, _v(5.0f, 1.0f, 0.0f), _v(0.5f,
        0.5f, 0.5f));
    i = _iter(_v(0.0f, 1.0f, 0.0f), _v(20.0f, 1.0f, 0.0f), 0.1f);
    CREDO_VERUM (corpora_iter_quaerere(t.mundus, &i, NIHIL, ZEPHYRUM,
        &o));
    CREDO_AEQUALIS_I32 ((i32)o.genus, (i32)CORPORA_OFFENDIT_CORPUS);
    CREDO_AEQUALIS_I32 (o.corpus.index, cista.index);
    CREDO_F32_PROXIMUS (o.pars, 0.22f, 2.0e-4f);
    CREDO_F32_PROXIMUS (o.centrum.x, 4.4f, 3.0e-3f);
    CREDO_F32_PROXIMUS (o.normalis.x, -1.0f, 1.0e-3f);
    /* auctor neglectus: murus; fixa neglecta: nihil */
    i.auctor = cista;
    CREDO_VERUM (corpora_iter_quaerere(t.mundus, &i, NIHIL, ZEPHYRUM,
        &o));
    CREDO_AEQUALIS_I32 (o.corpus.index, murus.index);
    i.sine_fixis = VERUM;
    CREDO_FALSUM (corpora_iter_quaerere(t.mundus, &i, NIHIL, ZEPHYRUM,
        &o));
    /* metae: punctum et capsula stans; propior vincit */
    m[ZEPHYRUM].a  = _v(9.0f, 1.05f, 0.0f);
    m[ZEPHYRUM].b  = m[ZEPHYRUM].a;
    m[I].a         = _v(8.0f, 0.3f, 0.2f);
    m[I].b         = _v(8.0f, 1.5f, 0.2f);
    m[I].radius    = 0.3f;
    CREDO_VERUM (corpora_iter_quaerere(t.mundus, &i, m, I, &o));
    CREDO_AEQUALIS_I32 ((i32)o.genus, (i32)CORPORA_OFFENDIT_METAM);
    CREDO_AEQUALIS_I32 (o.meta, ZEPHYRUM);
    CREDO_VERUM (corpora_iter_quaerere(t.mundus, &i, m, II, &o));
    CREDO_AEQUALIS_I32 (o.meta, I);
    CREDO_F32_PROXIMUS (o.centrum.x, 7.6536f, 4.0e-3f);
    /* metae pares: index minor */
    m[I] = m[ZEPHYRUM];
    CREDO_VERUM (corpora_iter_quaerere(t.mundus, &i, m, II, &o));
    CREDO_AEQUALIS_I32 (o.meta, ZEPHYRUM);
    /* solum, et foramen in eo */
    CREDO_VERUM (corpora_solum_ponere(t.mundus, &solum));
    i = _iter(_v(0.0f, 2.1f, 5.0f), _v(4.0f, -1.9f, 5.0f), 0.1f);
    CREDO_VERUM (corpora_iter_quaerere(t.mundus, &i, NIHIL, ZEPHYRUM,
        &o));
    CREDO_AEQUALIS_I32 ((i32)o.genus, (i32)CORPORA_OFFENDIT_SOLUM);
    CREDO_F32_PROXIMUS (o.pars, 0.5f, 1.0e-4f);
    solum.solum.foramen.x       = 2.0f;
    solum.solum.foramen.z       = 5.0f;
    solum.solum.foramen.radius  = 1.0f;
    CREDO_VERUM (corpora_solum_ponere(t.mundus, &solum));
    CREDO_FALSUM (corpora_iter_quaerere(t.mundus, &i, NIHIL, ZEPHYRUM,
        &o));
    /* prava */
    i.radius = 0.0f;
    CREDO_FALSUM (corpora_iter_quaerere(t.mundus, &i, NIHIL, ZEPHYRUM,
        &o));
    i.radius = 0.1f;
    CREDO_FALSUM (corpora_iter_quaerere(t.mundus, &i, NIHIL, I, &o));
    CREDO_FALSUM (corpora_iter_quaerere(NIHIL, &i, NIHIL, ZEPHYRUM,
        &o));
    piscina_destruere(t.piscina);
}

/* iter per turbam contra iudicem qui sphaeram passibus ducit */
interior vacuum
_sectio_iter_iudex (
    CredoContextus* contextus)
{
    Sors s;
     i32 offendunt   = ZEPHYRUM;
     i32 discordant  = ZEPHYRUM;
     i32 k;

    (vacuum)contextus;
    sors_seminare(&s, SEMEN + I, ZEPHYRUM);
    per (k = ZEPHYRUM; k < CASUS; k++)
    {
              Theatrum t;
          CorporaForma formae[CORPORA_IN_CASU];
          CorporaSitus situs[CORPORA_IN_CASU];
       CorporaConvexum c;
           CorporaIter iter;
       CorporaOffensio o;
                   b32 inventa;
                   s32 prima  = -I;
                   f32 pars   = 2.0f;
                   i32 i;
                   i32 j;

        iter.a = _fortuitum(&s, _v(-6.0f, 0.0f, 0.0f), _v(0.0f, 3.0f,
            3.0f));
        iter.b = _fortuitum(&s, _v(6.0f, 0.0f, 0.0f), _v(0.0f, 3.0f,
            3.0f));
        iter = _iter(iter.a, iter.b, 0.05f + sors_f32(&s) * 0.3f);
        _aperire(&t);
        corpora_convexum_capsa(_v(0.4f, 0.7f, 0.3f), &c);
        per (j = ZEPHYRUM; j < CORPORA_IN_CASU; j++)
        {
            situs[j] = _situs(_fortuitum(&s, _v(-4.0f, -0.5f, -0.5f),
                _v(9.0f, 4.0f, 4.0f)));
            situs[j].versio.x = sors_f32(&s);
            situs[j].versio.z = sors_f32(&s);
            situs[j].versio    = stereometria_quaternio_normalizare(
                situs[j].versio);
            formae[j] = j % II ? corpora_forma_convexum(&c)
                : corpora_forma_capsula(_v(-0.4f, 0.0f, 0.0f), _v(0.4f,
                0.0f, 0.0f), 0.3f);
            (vacuum)_addere_formam(&t, j % III ? CORPORA_MOBILE
                : CORPORA_FIXUM, situs[j], formae[j]);
        }
        per (i = ZEPHYRUM; i <= PASSUS && prima < ZEPHYRUM; i++)
        {
            f32 q = (f32)i / (f32)PASSUS;

            per (j = ZEPHYRUM; j < CORPORA_IN_CASU; j++)
            {
                StereometriaVector p;
                               f32 d = corpora_proximum(&formae[j],
                                   &situs[j], _v(iter.a.x + (iter.b.x
                                       - iter.a.x) * q,
                                   iter.a.y + (iter.b.y - iter.a.y) * q,
                                   iter.a.z
                                   + (iter.b.z - iter.a.z) * q), 1.0f,
                                   &p);

                si (d >= 0.0f && d < iter.radius && prima < ZEPHYRUM)
                {
                    prima  = (s32)j;
                    pars   = q;
                }
            }
        }
        inventa = corpora_iter_quaerere(t.mundus, &iter, NIHIL,
            ZEPHYRUM, &o);
        offendunt += inventa ? I : ZEPHYRUM;
        si (prima >= ZEPHYRUM)
        {
            /* iudex non ante, nec plus quam passum post */
            si (!inventa || o.pars > pars + 1.0e-4f)
            {
                discordant++;
            }
        }
        si (inventa)
        {
            StereometriaVector p;
                           i32 ictum = o.corpus.index;
                           f32 d;

            d = corpora_proximum(&formae[ictum], &situs[ictum],
                o.centrum, 1.0f, &p);

            /* ibi vere tangit */
            si (d < iter.radius - 0.003f || d > iter.radius + 0.003f)
            {
                discordant += o.pars > 0.0f ? I : ZEPHYRUM;
            }
        }
        piscina_destruere(t.piscina);
    }
    imprimere("\n    iter: offendunt %u ex %u, discordant %u\n",
        offendunt, CASUS, discordant);
    CREDO_VERUM (offendunt > L);
    CREDO_AEQUALIS_I32 (discordant, ZEPHYRUM);
}

/* granata 60 m/s capsae tenui 20 m/s occurrit: motor eam non sistit,
 * iter omni gradu servatum eam invenit */
interior vacuum
_sectio_celeria (
    CredoContextus* contextus)
{
    i32 inventae   = ZEPHYRUM;
    i32 transeunt  = ZEPHYRUM;
    i32 k;

    (vacuum)contextus;
    per (k = ZEPHYRUM; k < L; k++)
    {
              Theatrum t;
          CorporaMores mores = corpora_mores_ordinarii();
           CorporaIter iter;
       CorporaOffensio o;
      CorporaManubrium granata;
      CorporaManubrium tabula;
    StereometriaVector a;
                   b32 inventa = FALSUM;
                   i32 i;

        _aperire(&t);
        tabula = _capsam(&t, CORPORA_MOBILE, _v(5.0f, 5.0f, 0.0f),
            _v(0.02f, 0.5f, 0.5f));
        granata = _addere_formam(&t, CORPORA_MOBILE, _situs(_v(-0.03f
            * (f32)k, 5.0f, 0.0f)), corpora_forma_sphaera(_v(0.0f, 0.0f,
            0.0f), 0.05f));
        CREDO_VERUM (corpora_velocitatem_ponere(t.mundus, granata,
            _v(60.0f, 0.0f, 0.0f), _v(0.0f, 0.0f, 0.0f)));
        CREDO_VERUM (corpora_velocitatem_ponere(t.mundus, tabula,
            _v(-20.0f, 0.0f, 0.0f), _v(0.0f, 0.0f, 0.0f)));
        per (i = ZEPHYRUM; i < X && !inventa; i++)
        {
            a = corpora_situs(t.mundus, granata).positio;
            corpora_gradi(t.mundus, NIHIL);
            iter = _iter(a, corpora_situs(t.mundus, granata).positio,
                0.05f);
            iter.tempus = mores.tempus;
            iter.auctor = granata;
            inventa = corpora_iter_quaerere(t.mundus, &iter, NIHIL,
                ZEPHYRUM, &o)
                && o.corpus.index == tabula.index;
        }
        inventae += inventa ? I : ZEPHYRUM;
        transeunt += corpora_situs(t.mundus, granata).positio.x
            > corpora_situs(t.mundus, tabula).positio.x
            ? I : ZEPHYRUM;
        piscina_destruere(t.piscina);
    }
    imprimere("\n    celeria: inventae %u ex 50, transierunt %u\n",
        inventae, transeunt);
    CREDO_AEQUALIS_I32 (inventae, L);
    /* alioquin nihil probatum esset */
    CREDO_VERUM (transeunt > ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "proximum", _sectio_proximum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "linea", _sectio_linea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "linea_iudex", _sectio_linea_iudex, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter", _sectio_iter, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iter_iudex", _sectio_iter_iudex, NIHIL, NIHIL, NIHIL, NIHIL },
    { "celeria", _sectio_celeria, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("corpora_iter", SECTIONES);
}
