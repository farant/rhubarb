/* probatio_missilia.c - modi iactus componuntur; missilia volant,
 * feriunt, resiliunt, turres gignunt */

#include "latina.h"
#include "credo.h"
#include "iactus.h"
#include "missilia.h"
#include "pugna_mores.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

nomen structura {
         Pugna p;
    PugnaMores m;
      Missilia s;
           i32 rupta;
           i32 repulsa;
           i32 germina;
           i32 iacta;
} Ludus;

interior IactusForma
_forma (
    i32 modi)
{
    IactusForma f = iactus_glandis();

    iactus_componere(&f, modi, &f);
    redde f;
}

interior vacuum
_incipere (
    Ludus* l)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->m = pugna_mores_ordinarii();
    pugna_incipere(&l->p, &l->m, 30.0f, 30.0f, I, VII);
    l->p.undae_mora = 1.0e9f;
    missilia_incipere(&l->s);
}

/* limax ingens vitae, immota: numerus vulnerum legitur */
interior i32
_limacem (
    Ludus* l,
      f32  x,
      f32  z)
{
    i32 k = pugna_creaturam_addere(&l->p, &l->m, PUGNA_LIMAX, 1.0f, x,
        z);

    l->p.creaturae[k].vita   = M;
    l->p.creaturae[k].motus  = PUGNA_DOLET;
    redde k;
}

interior vacuum
_gradus (
    Ludus* l,
      i32  numerus)
{
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        missilia_gradi(&l->s, &l->p, &l->m, PUGNA_DT);
        per (j = ZEPHYRUM; j < l->s.eventuum; j++)
        {
            MissiliaEventusGenus g = l->s.eventus[j].genus;

            l->rupta += g
                == MISSILIA_EVENTUS_RUMPITUR ? I : ZEPHYRUM;
            l->repulsa += g == MISSILIA_EVENTUS_RESILIT ? I : ZEPHYRUM;
            l->germina += g
                == MISSILIA_EVENTUS_GERMINAT ? I : ZEPHYRUM;
            l->iacta += g == MISSILIA_EVENTUS_IACTUM ? I : ZEPHYRUM;
        }
        missilia_eventus_vacare(&l->s);
    }
}

interior i32
_volantia (
    constans Ludus* l)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_MAXIMA; k++)
    {
        summa += l->s.volantia[k].adest ? I : ZEPHYRUM;
    }
    redde summa;
}

interior i32
_turres (
    constans Ludus* l)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < MISSILIA_TURRES; k++)
    {
        summa += l->s.turres[k].adest ? I : ZEPHYRUM;
    }
    redde summa;
}

interior s32
_vulnera (
    constans Ludus* l,
               i32  k)
{
    redde (s32)M - l->p.creaturae[k].vita;
}

interior vacuum
_sectio_modi (
    CredoContextus* c)
{
    IactusForma nuda = _forma(ZEPHYRUM);
    IactusForma f;
            i32 k;
            f32 x;
            f32 z;

    (vacuum)c;
    CREDO_GRADUS("modus quisque campum suum mutat");
    f = _forma(IACTUS_VEXILLUM(IACTUS_FINDE));
    CREDO_AEQUALIS_I32(iactus_numerus(&nuda, IACTUS_QUOT), I);
    CREDO_AEQUALIS_I32(iactus_numerus(&f, IACTUS_QUOT), III);
    f = _forma(IACTUS_VEXILLUM(IACTUS_RESILI));
    CREDO_AEQUALIS_I32(iactus_numerus(&f, IACTUS_SALTUS), IV);
    f = _forma(IACTUS_VEXILLUM(IACTUS_AUGE));
    CREDO_VERUM(f.campi[IACTUS_AREA] > nuda.campi[IACTUS_AREA] * 1.9f);
    f = _forma(IACTUS_VEXILLUM(IACTUS_GERMINA));
    CREDO_VERUM(f.campi[IACTUS_GERMEN] > 0.0f);

    CREDO_GRADUS("omnes simul valent; tituli adsunt");
    f = _forma(0xFFFFFFFFu);
    CREDO_AEQUALIS_I32(iactus_numerus(&f, IACTUS_QUOT), VIII);
    CREDO_AEQUALIS_I32(iactus_numerus(&f, IACTUS_SALTUS), V);
    per (k = ZEPHYRUM; k < IACTUS_MODI; k++)
    {
        CREDO_VERUM(iactus_modi_titulus((IactusModus)k)[ZEPHYRUM] != 0);
        CREDO_VERUM(iactus_modi_descriptio((IactusModus)k)[ZEPHYRUM]
            != 0);
    }

    CREDO_GRADUS("orbis: octo circum omnia, prima recta");
    x = 0.0f;
    z = 5.0f;
    iactus_directio(&f, ZEPHYRUM, &x, &z);
    CREDO_VERUM(fabs((f64)x) < 0.001 && fabs((f64)(z - 5.0f)) < 0.001);
    x = 0.0f;
    z = 5.0f;
    iactus_directio(&f, IV, &x, &z);
    CREDO_VERUM(fabs((f64)x) < 0.001 && fabs((f64)(z + 5.0f)) < 0.001);

    CREDO_GRADUS("directiones: media recta, ceterae utrimque pares");
    f = _forma(IACTUS_VEXILLUM(IACTUS_FINDE));
    x = 0.0f;
    z = 5.0f;
    iactus_directio(&f, I, &x, &z);
    CREDO_VERUM(fabs((f64)x) < 0.001 && fabs((f64)(z - 5.0f)) < 0.001);
    x = 0.0f;
    z = 5.0f;
    iactus_directio(&f, ZEPHYRUM, &x, &z);
    CREDO_VERUM(fabs((f64)x) > 1.0);
    CREDO_VERUM(fabs(sqrt((f64)(x * x + z * z)) - 5.0) < 0.01);
}

interior vacuum
_sectio_volatus (
    CredoContextus* c)
{
        Ludus l;
  IactusForma f = _forma(ZEPHYRUM);
          i32 gradus;
          i32 k;

    (vacuum)c;
    CREDO_GRADUS("glans ubi petita est cadit et hostem ibi ferit");
    _incipere(&l);
    k = _limacem(&l, 5.0f, 0.0f);
    CREDO_VERUM(missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f,
        MISSILIA_MANUS, 0.0f, 0.0f, 5.0f, 0.0f));
    missilia_eventus_vacare(&l.s);
    _gradus(&l, LX);
    CREDO_AEQUALIS_S32(_vulnera(&l, k), I);
    CREDO_AEQUALIS_I32(l.rupta, I);
    CREDO_AEQUALIS_I32(_volantia(&l), ZEPHYRUM);

    CREDO_GRADUS("ultra portatam non it");
    _incipere(&l);
    k = _limacem(&l, 11.0f, 0.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 11.0f, 0.0f);
    _gradus(&l, CXX);
    CREDO_AEQUALIS_S32(_vulnera(&l, k), ZEPHYRUM);

    CREDO_GRADUS("elementa quae glans portat cum tactis nuntiantur");
    _incipere(&l);
    f = _forma(IACTUS_VEXILLUM(IACTUS_IGNEA)
        | IACTUS_VEXILLUM(IACTUS_FRIGIDA));
    k = _limacem(&l, 1.2f, 0.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 1.2f, 0.0f);
    per (gradus = ZEPHYRUM; gradus < CXX && !l.s.tactorum; gradus++)
    {
        missilia_gradi(&l.s, &l.p, &l.m, PUGNA_DT);
    }
    CREDO_AEQUALIS_I32(l.s.tactorum, I);
    CREDO_AEQUALIS_I32(l.s.tacti[ZEPHYRUM].index, k);
    CREDO_VERUM(l.s.tacti[ZEPHYRUM].forma.campi[IACTUS_ONUS_IGNIS]
        > 0.9f);
    CREDO_VERUM(l.s.tacti[ZEPHYRUM].forma.campi[IACTUS_ONUS_FRIGORIS]
        > 0.0f);
    CREDO_VERUM(!(l.s.tacti[ZEPHYRUM].forma.campi[IACTUS_ONUS_FULMINIS]
        > 0.0f));

    CREDO_GRADUS("magna latius ferit");
    f = _forma(ZEPHYRUM);
    _incipere(&l);
    k = _limacem(&l, 5.0f, 2.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 5.0f, 0.0f);
    _gradus(&l, LX);
    CREDO_AEQUALIS_S32(_vulnera(&l, k), ZEPHYRUM);
    f = _forma(IACTUS_VEXILLUM(IACTUS_AUGE));
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 5.0f, 0.0f);
    _gradus(&l, LX);
    CREDO_AEQUALIS_S32(_vulnera(&l, k), I);

    CREDO_GRADUS("fissa: tres volant");
    _incipere(&l);
    f = _forma(IACTUS_VEXILLUM(IACTUS_FINDE));
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 5.0f, 0.0f);
    CREDO_AEQUALIS_I32(_volantia(&l), III);
}

interior vacuum
_sectio_saltus (
    CredoContextus* c)
{
        Ludus l;
  IactusForma f = _forma(IACTUS_VEXILLUM(IACTUS_RESILI));
          i32 a;
          i32 b;

    (vacuum)c;
    CREDO_GRADUS("ab hoste ad hostem");
    _incipere(&l);
    a = _limacem(&l, 4.0f, 0.0f);
    b = _limacem(&l, 4.0f, 4.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 4.0f, 0.0f);
    _gradus(&l, 240u);
    CREDO_VERUM(_vulnera(&l, a) >= II);
    CREDO_VERUM(_vulnera(&l, b) >= II);
    CREDO_AEQUALIS_I32(l.rupta, V);
    CREDO_AEQUALIS_I32(_volantia(&l), ZEPHYRUM);

    CREDO_GRADUS("murus repercutit; sine modo rumpit");
    _incipere(&l);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 13.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 7.0f, 0.0f);
    _gradus(&l, 300u);
    CREDO_VERUM(l.repulsa >= I);
    CREDO_AEQUALIS_I32(_volantia(&l), ZEPHYRUM);
    f = _forma(ZEPHYRUM);
    _incipere(&l);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 13.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 7.0f, 0.0f);
    _gradus(&l, XXX);
    CREDO_AEQUALIS_I32(l.repulsa, ZEPHYRUM);
    CREDO_AEQUALIS_I32(l.rupta, I);
}

interior vacuum
_sectio_turres (
    CredoContextus* c)
{
        Ludus l;
  IactusForma f = _forma(IACTUS_VEXILLUM(IACTUS_GERMINA));
          i32 k;
          i32 j;

    (vacuum)c;
    CREDO_GRADUS("ubi cadit crescit, iacit, marcescit, non gignit");
    _incipere(&l);
    k = _limacem(&l, 9.0f, 0.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 5.0f, 0.0f);
    missilia_eventus_vacare(&l.s);
    _gradus(&l, LX);
    CREDO_AEQUALIS_I32(_turres(&l), I);
    _gradus(&l, 300u);
    CREDO_VERUM(l.iacta >= III);
    CREDO_VERUM(_vulnera(&l, k) >= III);
    CREDO_AEQUALIS_I32(l.germina, I);
    _gradus(&l, 300u);
    CREDO_AEQUALIS_I32(_turres(&l), ZEPHYRUM);

    CREDO_GRADUS("numerus coercetur, per lusorem");
    _incipere(&l);
    per (j = ZEPHYRUM; j < X; j++)
    {
        (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, -10.0f
            + 2.0f * (f32)j, MISSILIA_MANUS, 0.0f, 0.0f, 0.0f, 2.0f);
        _gradus(&l, XX);
    }
    _gradus(&l, XXX);
    CREDO_AEQUALIS_I32(_turres(&l), MISSILIA_TURRES_LUSORIS);
}

interior vacuum
_sectio_quaerit (
    CredoContextus* c)
{
    Ludus l;
      i32 a;
      i32 b;

    (vacuum)c;
    CREDO_GRADUS("proxima vigilans eligitur");
    _incipere(&l);
    a = _limacem(&l, 6.0f, 0.0f);
    b = _limacem(&l, 0.0f, 3.0f);
    CREDO_AEQUALIS_I32(missilia_hostem_quaerere(&l.p, 0.0f, 0.0f, 0.0f,
        8.0f, ZEPHYRUM), b);
    l.p.creaturae[b].dormit = VERUM;
    CREDO_AEQUALIS_I32(missilia_hostem_quaerere(&l.p, 0.0f, 0.0f, 0.0f,
        8.0f, ZEPHYRUM), a);
    CREDO_AEQUALIS_I32(missilia_hostem_quaerere(&l.p, 0.0f, 0.0f, 0.0f,
        4.0f, ZEPHYRUM), PUGNA_NEMO);
}

interior vacuum
_sectio_praevisio (
    CredoContextus* c)
{
              Ludus l;
        IactusForma f = _forma(ZEPHYRUM);
    MissiliaPunctum puncta[CC];
                i32 n;
                b32 cadit;
                i32 a;
                i32 b;

    (vacuum)c;
    CREDO_GRADUS("praevisio locum casus nominat");
    _incipere(&l);
    n = missilia_praevidere(&l.p, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 3.0f, 4.0f, puncta, CC, &cadit);
    CREDO_VERUM(cadit);
    CREDO_VERUM(n > X && n < CC);
    CREDO_VERUM(fabs((f64)(puncta[n - I].x - 3.0f)) < 0.3);
    CREDO_VERUM(fabs((f64)(puncta[n - I].z - 4.0f)) < 0.3);

    CREDO_GRADUS("idem cursus idem dat");
    f = _forma(0xFu);
    _incipere(&l);
    (vacuum)_limacem(&l, 5.0f, 1.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 6.0f, 0.0f);
    _gradus(&l, XC);
    a = missilia_signatura(&l.s);
    _incipere(&l);
    (vacuum)_limacem(&l, 5.0f, 1.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 6.0f, 0.0f);
    _gradus(&l, XC);
    b = missilia_signatura(&l.s);
    CREDO_AEQUALIS_I32(a, b);
}

interior vacuum
_sectio_artes (
    CredoContextus* c)
{
        Ludus l;
  IactusForma f = _forma(IACTUS_VEXILLUM(IACTUS_TOLLE));
          i32 k;
          i32 gradus;
          f32 summa  = 0.0f;
          b32 capta  = FALSUM;
          i32 signaturae[II];

    (vacuum)c;
    CREDO_GRADUS("tactus sursum volat");
    _incipere(&l);
    k = _limacem(&l, 4.0f, 0.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 4.0f, 0.0f);
    per (gradus = ZEPHYRUM; gradus < CXX; gradus++)
    {
        PugnaVoluntas v[PUGNA_ATHLETAE];

        memset(v, ZEPHYRUM, magnitudo(v));
        pugna_gradi(&l.p, &l.m, v, PUGNA_DT);
        _gradus(&l, I);
        summa = l.p.creaturae[k].y > summa ? l.p.creaturae[k].y : summa;
    }
    CREDO_VERUM(summa > 1.0f);

    CREDO_GRADUS("pila nivea saltibus crescit, sed finem habet");
    f = _forma(IACTUS_VEXILLUM(IACTUS_RESILI)
        | IACTUS_VEXILLUM(IACTUS_CRESCE));
    _incipere(&l);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 3.0f, 0.0f);
    summa = 0.0f;
    per (gradus = ZEPHYRUM; gradus < CCC && _volantia(&l); gradus++)
    {
        _gradus(&l, I);
        summa = l.s.volantia[ZEPHYRUM].forma.campi[IACTUS_CORPUS];
    }
    CREDO_AEQUALIS_I32(l.s.volantia[ZEPHYRUM].crevit, V);
    CREDO_VERUM(summa > f.campi[IACTUS_CORPUS] * 2.0f && summa < 1.2f);

    CREDO_GRADUS("reditus: ad manum venit et capitur");
    f = _forma(IACTUS_VEXILLUM(IACTUS_REDI));
    _incipere(&l);
    l.p.athletae[ZEPHYRUM].x  = 0.0f;
    l.p.athletae[ZEPHYRUM].z  = 0.0f;
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 6.0f, 0.0f);
    per (gradus = ZEPHYRUM; gradus < CCC && _volantia(&l); gradus++)
    {
        i32 j;

        missilia_eventus_vacare(&l.s);
        missilia_gradi(&l.s, &l.p, &l.m, PUGNA_DT);
        per (j = ZEPHYRUM; j < l.s.eventuum; j++)
        {
            capta = capta || l.s.eventus[j].genus
                == MISSILIA_EVENTUS_RECIPITUR;
        }
    }
    CREDO_VERUM(capta);
    CREDO_AEQUALIS_I32(_volantia(&l), ZEPHYRUM);

    CREDO_GRADUS("hortus: turris turrem gignit, neptis non iam");
    f = _forma(IACTUS_VEXILLUM(IACTUS_GERMINA)
        | IACTUS_VEXILLUM(IACTUS_PROPAGA));
    _incipere(&l);
    (vacuum)_limacem(&l, 7.0f, 0.0f);
    (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f, MISSILIA_MANUS,
        0.0f, 0.0f, 2.0f, 0.0f);
    _gradus(&l, CCC);
    CREDO_AEQUALIS_I32(_turres(&l), II);

    CREDO_GRADUS("omnia simul: cursus idem idem dat, nihil redundat");
    f = _forma(0xFFFFFFFFu);
    per (k = ZEPHYRUM; k < II; k++)
    {
        _incipere(&l);
        (vacuum)_limacem(&l, 5.0f, 1.0f);
        per (gradus = ZEPHYRUM; gradus < M; gradus++)
        {
            si (gradus % XX == ZEPHYRUM)
            {
                (vacuum)missilia_iacere(&l.s, &f, ZEPHYRUM, 0.0f,
                    MISSILIA_MANUS, 0.0f, 0.0f, 6.0f, 0.0f);
            }
            _gradus(&l, I);
        }
        signaturae[k] = missilia_signatura(&l.s);
    }
    CREDO_AEQUALIS_I32(signaturae[ZEPHYRUM], signaturae[I]);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "modi", _sectio_modi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volatus", _sectio_volatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saltus", _sectio_saltus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "turres", _sectio_turres, NIHIL, NIHIL, NIHIL, NIHIL },
    { "quaerit", _sectio_quaerit, NIHIL, NIHIL, NIHIL, NIHIL },
    { "praevisio", _sectio_praevisio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "artes", _sectio_artes, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("missilia", SECTIONES);
}
