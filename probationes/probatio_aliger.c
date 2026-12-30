/* probatio_aliger.c - machina volans: lapsus, moneta celeritatis,
 * tarditas, vigor, versura, solum, rupes, tactus
 *
 * Terra ficta: z < 100 planum in ALTO, deinde planum 0; murus altus
 * ubi x > 500.
 */
#include "latina.h"
#include "credo.h"
#include "aliger.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#define ALTUM    40.0f
#define PASSUS   0.0166667f

interior b32
_terra (
    vacuum* datum,
       f32  x,
       f32  z,
       f32* y,
       b32* aqua)
{
    (vacuum)datum;
    *aqua = FALSUM;
    *y    = x > 500.0f ? 300.0f : z < 100.0f ? ALTUM : 0.0f;
    redde VERUM;
}

interior AligerCampus
_campus (
    vacuum)
{
    AligerCampus c;

    c.terra = _terra;
    c.datum = NIHIL;
    c.molle        = NIHIL;
    c.molle_datum  = NIHIL;
    redde c;
}

interior AligerVoluntas
_iussum (
    f32 latus,
    f32 prora,
    b32 pedalat)
{
    AligerVoluntas v;

    v.latus    = latus;
    v.prora    = prora;
    v.pedalat  = pedalat;
    v.frenat   = FALSUM;
    redde v;
}

interior vacuum
_volare (
            Aliger* a,
    AligerVoluntas  v,
               f32  secundae)
{
    AligerCampus c = _campus();
             i32 n = (i32)(secundae / PASSUS + 0.5f);
             i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        aliger_gradi(a, &c, &v, PASSUS);
    }
}

/* in aere, alte, sine solo propinquo */
interior Aliger
_in_aere (
    f32 celeritas)
{
    Aliger a;

    aliger_initiare(&a, NIHIL);
    aliger_ponere(&a, 0.0f, 2000.0f, 200.0f, 0.0f);
    aliger_emittere(&a, celeritas);
    redde a;
}

interior vacuum
_probare_lapsum (
    CredoContextus* c)
{
    Aliger a = _in_aere(10.0f);
    Aliger b = _in_aere(30.0f);

    (vacuum)c;
    _volare(&a, _iussum(0.0f, 0.0f, FALSUM), 25.0f);
    _volare(&b, _iussum(0.0f, 0.0f, FALSUM), 25.0f);
    imprimere("  lapsus: %.2f et %.2f u/s, clivus %.2f\n",
        (f64)a.celeritas, (f64)b.celeritas, (f64)a.clivus);
    CREDO_VERUM(fabs((f64)(a.celeritas - 16.0f)) < 1.0);
    CREDO_VERUM(fabs((f64)(b.celeritas - 16.0f)) < 1.0);
    CREDO_VERUM(fabs((f64)(a.clivus + 7.0f)) < 0.5);
}

/* baculum dimissum: ab omni celeritate, et post ascensum exhaustum, ad
 * lapsum ordinarium reditur */
interior vacuum
_probare_reditum (
    CredoContextus* c)
{
    Aliger a;
       i32 k;

    (vacuum)c;
    per (k = III; k <= 30; k++)
    {
        a = _in_aere((f32)k);
        _volare(&a, _iussum(0.0f, 0.0f, FALSUM), 20.0f);
        si (fabs((f64)(a.celeritas - 16.0f)) >= 1.0)
        {
            imprimere("  ab %u u/s: %.2f u/s, clivus %.2f\n", k,
                (f64)a.celeritas, (f64)a.clivus);
        }
        CREDO_VERUM(fabs((f64)(a.celeritas - 16.0f)) < 1.0);
        CREDO_VERUM(fabs((f64)(a.clivus + 7.0f)) < 0.5);
    }
    per (k = I; k <= XX; k++)
    {
        a = _in_aere(16.0f);
        _volare(&a, _iussum(0.0f, (f32)(k % V) * 0.25f,
            (k & I) ? VERUM : FALSUM), (f32)k);
        _volare(&a, _iussum(0.0f, 0.0f, FALSUM), 20.0f);
        CREDO_VERUM(fabs((f64)(a.celeritas - 16.0f)) < 1.0);
        CREDO_VERUM(fabs((f64)(a.clivus + 7.0f)) < 0.5);
    }
}

/* altitudo per minutum: pedalat donec fessa est (aut semper), deinde
 * quiescit donec recreata est; prora altera pedibus, altera quieti */
interior f32
_ascensus (
    f32 prora_pedum,
    f32 prora_quietis,
    b32 semper)
{
    AligerCampus campus = _campus();
          Aliger a      = _in_aere(16.0f);
             f32 y      = a.y;
             b32 quies  = FALSUM;
             i32 k;

    per (k = ZEPHYRUM; k < 180 * 60; k++)
    {
        AligerVoluntas v;

        si (k == 60 * 60)
        {
            y = a.y;
        }
        quies = quies ? a.vigor < 0.99f : a.fessus;
        v = _iussum(0.0f, quies ? prora_quietis : prora_pedum,
            semper || !quies);
        aliger_gradi(&a, &campus, &v, PASSUS);
    }
    redde (a.y - y) * 0.5f;
}

interior vacuum
_probare_ascensum (
    CredoContextus* c)
{
    f32 optimus  = -1000.0f;
    f32 rhythmus = -1000.0f;
    f32 prora_o  = 0.0f;
    f32 prora_p  = 0.0f;
    f32 prora_q  = 0.0f;
    i32 i;
    i32 j;

    (vacuum)c;
    per (i = ZEPHYRUM; i <= X; i++)
    {
        f32 p = (f32)i * 0.1f;
        f32 h = _ascensus(p, p, VERUM);

        si (h > optimus)
        {
            optimus  = h;
            prora_o  = p;
        }
        per (j = ZEPHYRUM; j <= X; j++)
        {
            f32 q = (f32)j * 0.15f - 0.75f;

            h = _ascensus(p, q, FALSUM);
            si (h > rhythmus)
            {
                rhythmus  = h;
                prora_p   = p;
                prora_q   = q;
            }
        }
    }
    imprimere("  optimus per minutum: semper %+.1f (prora %.1f),"
        " per vices %+.1f (prora %.1f, quies %.2f)\n", (f64)optimus,
        (f64)prora_o, (f64)rhythmus, (f64)prora_p, (f64)prora_q);
    CREDO_VERUM(optimus < 0.0f);
    CREDO_VERUM(rhythmus < 0.0f);
}

interior vacuum
_probare_monetam (
    CredoContextus* c)
{
    Aliger a = _in_aere(16.0f);
       f32 y;
       f32 summa;
       i32 k;

    (vacuum)c;
    _volare(&a, _iussum(0.0f, -1.0f, FALSUM), 2.5f);
    imprimere("  post descensum: %.1f u/s, %.1f amissae\n",
        (f64)a.celeritas, (f64)(2000.0f - a.y));
    CREDO_VERUM(a.celeritas > 28.0f);
    y      = a.y;
    summa  = a.y;
    per (k = ZEPHYRUM; k < 60; k++)
    {
        _volare(&a, _iussum(0.0f, 1.0f, FALSUM), 0.1f);
        /* ab imo itineris, non ab initio iussi: via flectenda est */
        si (a.y < y)
        {
            y      = a.y;
            summa  = a.y;
        }
        summa = a.y > summa ? a.y : summa;
    }
    imprimere("  recuperatae: %.1f\n", (f64)(summa - y));
    CREDO_VERUM(summa - y > 15.0f);
    /* numquam altius quam unde venit */
    CREDO_VERUM(summa < 2000.0f);
}

interior vacuum
_probare_tarditatem (
    CredoContextus* c)
{
    Aliger a       = _in_aere(16.0f);
       f32 minima  = 100.0f;
       f32 imus    = 90.0f;
       i32 k;

    (vacuum)c;
    /* prora semper sursum: numquam pendet, altitudinem perdit */
    per (k = ZEPHYRUM; k < 300; k++)
    {
        _volare(&a, _iussum(0.0f, 1.0f, FALSUM), 0.1f);
        minima  = a.celeritas < minima ? a.celeritas : minima;
        imus    = a.clivus < imus ? a.clivus : imus;
    }
    imprimere("  prora semper sursum XXX s: %.1f, minima %.1f u/s,"
        " clivus imus %.1f\n", (f64)(a.y - 2000.0f), (f64)minima,
        (f64)imus);
    CREDO_VERUM(a.y < 1975.0f);
    CREDO_VERUM(imus < 0.0f);
}

interior vacuum
_probare_vigorem (
    CredoContextus* c)
{
    Aliger a = _in_aere(16.0f);
    Aliger b;
       f32 y;

    (vacuum)c;
    _volare(&a, _iussum(0.0f, 0.0f, VERUM), 6.0f);
    imprimere("  VI s pedibus: %+.1f, %.1f u/s, vigor %.2f\n",
        (f64)(a.y - 2000.0f), (f64)a.celeritas, (f64)a.vigor);
    CREDO_VERUM(a.y > 2002.0f);
    CREDO_VERUM(a.vigor < 0.3f);
    _volare(&a, _iussum(0.0f, 0.0f, VERUM), 2.0f);
    CREDO_VERUM(a.fessus);
    CREDO_VERUM(!a.quatit);
    _volare(&a, _iussum(0.0f, 0.0f, FALSUM), 14.0f);
    CREDO_VERUM(!a.fessus);
    CREDO_VERUM(a.vigor > 0.99f);

    /* bulla semper tenta: machina longe producitur, non in infinitum
     * ascendit */
    b = _in_aere(16.0f);
    _volare(&b, _iussum(0.0f, 0.0f, VERUM), 60.0f);
    y = b.y;
    _volare(&b, _iussum(0.0f, 0.0f, VERUM), 60.0f);
    imprimere("  bulla semper tenta: %+.1f per minutum\n",
        (f64)(b.y - y));
    CREDO_VERUM(b.y - y < 5.0f);
    b = _in_aere(16.0f);
    _volare(&b, _iussum(0.0f, 1.0f, VERUM), 60.0f);
    y = b.y;
    _volare(&b, _iussum(0.0f, 1.0f, VERUM), 60.0f);
    imprimere("  idem, prora sursum: %+.1f per minutum\n",
        (f64)(b.y - y));
    CREDO_VERUM(b.y - y < 5.0f);
}

interior vacuum
_probare_versuram (
    CredoContextus* c)
{
    Aliger a = _in_aere(16.0f);
    Aliger b = _in_aere(16.0f);

    (vacuum)c;
    a.facies = 180.0f;
    b.facies = 180.0f;
    _volare(&a, _iussum(1.0f, 0.0f, FALSUM), 1.5f);
    _volare(&b, _iussum(-1.0f, 0.0f, FALSUM), 1.5f);
    imprimere("  versura in 1.5 s: %.1f\n", (f64)(180.0f - a.facies));
    CREDO_VERUM(a.facies < 120.0f);
    CREDO_VERUM(a.volutatio > 40.0f);
    CREDO_VERUM(fabs((f64)(a.facies + b.facies - 360.0f)) < 0.1);
}

interior vacuum
_probare_solum (
    CredoContextus* c)
{
    AligerCampus campus = _campus();
          Aliger a;
             i32 k;
             f32 vis = -1.0f;

    (vacuum)c;
    /* ex plano pedibus surgit */
    aliger_initiare(&a, NIHIL);
    aliger_ponere(&a, 0.0f, 0.0f, 200.0f, 0.0f);
    per (k = ZEPHYRUM; k < 600 && !a.volat; k++)
    {
        AligerVoluntas v = _iussum(0.0f, 0.0f, VERUM);

        aliger_gradi(&a, &campus, &v, PASSUS);
    }
    imprimere("  surgit post %.1f s, %.1f unitates\n",
        (f64)((f32)k * PASSUS), (f64)(a.z - 200.0f));
    CREDO_VERUM(a.volat);
    CREDO_VERUM(a.z - 200.0f < 30.0f);

    /* de crepidine volvitur: volat, deinde leniter tangit */
    aliger_ponere(&a, 0.0f, ALTUM, 95.0f, 0.0f);
    a.celeritas = 9.0f;
    _volare(&a, _iussum(0.0f, 0.0f, FALSUM), 1.0f);
    CREDO_VERUM(a.volat);
    per (k = ZEPHYRUM; k < 6000 && a.volat; k++)
    {
        AligerVoluntas v = _iussum(0.0f, 0.0f, FALSUM);

        aliger_gradi(&a, &campus, &v, PASSUS);
        vis = a.descendit ? a.descensus_vis : vis;
    }
    imprimere("  ab altitudine XL: %.0f unitates longe, tactus %.2f\n",
        (f64)(a.z - 95.0f), (f64)vis);
    CREDO_VERUM(!a.volat);
    CREDO_VERUM(vis >= 0.0f && vis < 2.5f);
    CREDO_VERUM(a.z - 95.0f > 150.0f);
    CREDO_VERUM(a.y == 0.0f);
    _volare(&a, _iussum(0.0f, 0.0f, FALSUM), 30.0f);
    CREDO_VERUM(a.celeritas == 0.0f);
    CREDO_VERUM(a.vigor == 1.0f);
}

interior vacuum
_probare_murum (
    CredoContextus* c)
{
    AligerCampus campus = _campus();
          Aliger a      = _in_aere(20.0f);
             i32 k;
             b32 tacta = FALSUM;

    (vacuum)c;
    a.x       = 480.0f;
    a.y       = 100.0f;
    a.facies  = 90.0f;
    per (k = ZEPHYRUM; k < 240; k++)
    {
        AligerVoluntas v = _iussum(0.0f, 0.0f, FALSUM);

        aliger_gradi(&a, &campus, &v, PASSUS);
        tacta = tacta || a.repulsa;
        CREDO_VERUM(a.x < 501.0f);
    }
    CREDO_VERUM(tacta);
    CREDO_VERUM(a.volat);
    CREDO_VERUM(a.x < 495.0f);
}

/* eadem iussa, passus alii: idem volatus */
/* sphaera mollis, media (0, 2000, 40), radius VIII */
interior b32
_sphaera (
    vacuum* datum,
       f32  x,
       f32  y,
       f32  z,
       f32  normalis[III],
       f32* altum)
{
    f32 d;

    (vacuum)datum;
    normalis[ZEPHYRUM]  = x;
    normalis[I]         = y - 2000.0f;
    normalis[II]        = z - 40.0f;
    d = (f32)sqrt((f64)(normalis[ZEPHYRUM] * normalis[ZEPHYRUM]
        + normalis[I] * normalis[I] + normalis[II] * normalis[II]));
    si (d >= 8.0f || d < 0.001f)
    {
        redde FALSUM;
    }
    normalis[ZEPHYRUM]  /= d;
    normalis[I]         /= d;
    normalis[II]        /= d;
    *altum = 8.0f - d;
    redde VERUM;
}

/* coma: numquam penetratur; oblique tacta parum nocet, recta tardat;
 * folia semel sonant, non in quoque gradu */
interior vacuum
_probare_mollia (
    CredoContextus* c)
{
    AligerCampus campus = _campus();
             i32 k;
             i32 j;

    (vacuum)c;
    campus.molle = _sphaera;
    per (j = ZEPHYRUM; j < IV; j++)
    {
        Aliger a        = _in_aere(16.0f);
           f32 propior  = 100.0f;
           f32 minima   = 100.0f;
           i32 tactus   = ZEPHYRUM;

        a.z = 15.0f;
        a.x = (f32)j * 2.3f;
        a.y = 2002.0f;
        per (k = ZEPHYRUM; k < 300; k++)
        {
            AligerVoluntas v = _iussum(0.0f, 0.0f, FALSUM);
                       f32 dy;
                       f32 d;

            aliger_gradi(&a, &campus, &v, PASSUS);
            dy       = a.y + 1.0f - 2000.0f;
            d        = (f32)sqrt((f64)(a.x * a.x + dy * dy
                + (a.z - 40.0f) * (a.z - 40.0f)));
            propior  = d < propior ? d : propior;
            minima   = a.celeritas < minima ? a.celeritas : minima;
            tactus   += a.frondes > 0.0f ? I : ZEPHYRUM;
        }
        imprimere("  coma, latus %.1f: propior %.2f, minima %.1f u/s,"
            " %u tactus, tum %.1f u/s\n", (f64)((f32)j * 2.3f),
            (f64)propior, (f64)minima, tactus, (f64)a.celeritas);
        CREDO_VERUM(propior > 7.5f);
        CREDO_VERUM(tactus >= I && tactus <= III);
        CREDO_VERUM(a.volat);
        CREDO_VERUM(a.celeritas > 12.0f);
    }
}

interior vacuum
_probare_constantiam (
    CredoContextus* c)
{
    AligerCampus campus = _campus();
          Aliger a      = _in_aere(16.0f);
          Aliger b      = _in_aere(16.0f);
             i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < 1200; k++)
    {
        AligerVoluntas v = _iussum(k < 600 ? 0.4f : -0.7f, 0.2f,
            k % 200 < 90);

        aliger_gradi(&a, &campus, &v, ALIGER_GRADUS);
        aliger_gradi(&b, &campus, &v, ALIGER_GRADUS);
        CREDO_VERUM(a.celeritas < 60.0f);
    }
    CREDO_VERUM(memcmp(&a, &b, magnitudo(a)) == 0);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lapsus", _probare_lapsum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "reditus", _probare_reditum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ascensus", _probare_ascensum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "moneta", _probare_monetam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tarditas", _probare_tarditatem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vigor", _probare_vigorem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "versura", _probare_versuram, NIHIL, NIHIL, NIHIL, NIHIL },
    { "solum", _probare_solum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "murus", _probare_murum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mollia", _probare_mollia, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constantia", _probare_constantiam, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("aliger", SECTIONES);
}
