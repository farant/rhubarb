/* probatio_scalprum.c - ductus litterarum et iudicium eius qui eos
 * sequitur: manus bona, tremens, versa; baculus rectus et falsus */
#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "ductus.h"
#include "scalprum.h"
#include <stdio.h>
#include <string.h>

#define CREDO_EVENTUM(a, b)  CREDO_AEQUALIS_S32((s32)(a), (s32)(b))

hic_manens Scalprum s;

interior constans DuctusTractus*
_tractus (
    constans Scalprum* x)
{
    redde &ductus_tractus[x->littera->primus + x->tractus];
}

/* tractum currentem ducere, manu (ex, ey) aberrante, alternis signis
 * si tremit; retro: a fine */
interior ScalprumEventus
_ducere (
    f32 ex,
    f32 ey,
    b32 tremit,
    b32 retro)
{
    constans DuctusTractus* t = _tractus(&s);
           ScalprumEventus  e = SCALPRUM_NIHIL;
                       f32  x;
                       f32  y;
                       i32  k;

    per (k = ZEPHYRUM; k < t->numerus; k++)
    {
        f32 signum = tremit && (k / III) % II == I ? -1.0f : 1.0f;

        ductus_punctum(t, retro ? t->numerus - I - k : k, &x, &y);
        x += ex * signum;
        y += ey * signum;
        e = k == ZEPHYRUM ? scalprum_premere(&s, x, y)
            : scalprum_movere(&s, x, y);
        si (e != SCALPRUM_NIHIL && e != SCALPRUM_COEPIT)
        {
            redde e;
        }
    }
    redde scalprum_solvere(&s);
}

/* litteram totam; quot tractus perfecti */
interior i32
_litteram_ducere (
    constans DuctusLittera* l,
                       f32  ex,
                       f32  ey,
                       b32  tremit)
{
    i32 perfecti = ZEPHYRUM;

    scalprum_litteram(&s, l, NIHIL);
    dum (!scalprum_finitum(&s))
    {
        ScalprumEventus e = _ducere(ex, ey, tremit, FALSUM);

        si (e != SCALPRUM_TRACTUS && e != SCALPRUM_LITTERA)
        {
            frange;
        }
        perfecti++;
    }
    redde perfecti;
}

interior vacuum
_data (
    CredoContextus* ctx)
{
    constans DuctusLittera* l;
                    chorda  c;
                       i32  k;
                       i32  j;
                       b32  intus = VERUM;
                       b32  aequa = VERUM;

    (vacuum)ctx;
    CREDO_AEQUALIS_I32(ductus_litterarum, XCII);
    c.datum    = (i8*)(memoriae_index)"\343\201\213";      /* ka */
    c.mensura  = III;
    l          = ductus_textus(c);
    CREDO_NON_NIHIL(l);
    CREDO_AEQUALIS_I32(l->runa, 0x304Bu);
    CREDO_AEQUALIS_I32(l->numerus, III);
    CREDO_NIHIL(ductus_invenire(0x3041u));
    CREDO_NIHIL(ductus_invenire('A'));
    c.mensura = II;
    CREDO_NIHIL(ductus_textus(c));
    per (k = ZEPHYRUM; k < ductus_litterarum; k++)
    {
        l = &ductus_litterae[k];
        intus = intus && ductus_invenire(l->runa) == l
            && l->numerus >= I && l->numerus <= IV;
        per (j = ZEPHYRUM; j < l->numerus; j++)
        {
            constans DuctusTractus* t = &ductus_tractus[l->primus + j];
                               f32  passus =
                                   scalprum_tractus_longitudo(l, j)
                                       / (f32)(t->numerus
                                   - I);
                               f32 ax;
                               f32 ay;
                               f32 bx;
                               f32 by;
                               i32 i;

            ductus_punctum(t, ZEPHYRUM, &ax, &ay);
            per (i = I; i < t->numerus; i++)
            {
                f32 qq;

                ductus_punctum(t, i, &bx, &by);
                qq = (bx - ax) * (bx - ax) + (by - ay) * (by - ay);
                intus = intus && bx > 0.0f && by > 0.0f
                    && bx < (f32)DUCTUS_LATUS && by < (f32)DUCTUS_LATUS;
                aequa = aequa && qq < passus * passus * 1.3f
                    && qq > 0.0f;
                ax = bx;
                ay = by;
            }
        }
    }
    CREDO_VERUM(intus);
    CREDO_VERUM(aequa);
}

/* omnis littera: manus perfecta III notas, manus unitatibus septem
 * aberrans II, tremens numquam cadit */
interior vacuum
_liber (
    CredoContextus* ctx)
{
    i32 optimae    = ZEPHYRUM;
    i32 mediae     = ZEPHYRUM;
    i32 trementes  = ZEPHYRUM;
    i32 k;

    (vacuum)ctx;
    per (k = ZEPHYRUM; k < ductus_litterarum; k++)
    {
        constans DuctusLittera* l = &ductus_litterae[k];

        si (   _litteram_ducere(l, 0.0f, 0.0f, FALSUM) == l->numerus
            && scalprum_notae(&s)                      == III)
        {
            optimae++;
        }
        si (   _litteram_ducere(l, 5.6f, 5.6f, FALSUM) == l->numerus
            && scalprum_notae(&s)                      >= I)
        {
            mediae++;
        }
        alioquin
        {
            imprimere("  aberrans cadit: U+%04X tractus %u via %.1f ex"
                " %.1f\n", l->runa, s.tractus, (f64)s.via,
                (f64)s.longitudo);
        }
        si (_litteram_ducere(l, 6.0f, -4.0f, VERUM) == l->numerus)
        {
            trementes++;
        }
        alioquin
        {
            imprimere("  tremens cadit: U+%04X tractus %u\n", l->runa,
                s.tractus);
        }
    }
    CREDO_AEQUALIS_I32(optimae, ductus_litterarum);
    CREDO_AEQUALIS_I32(mediae, ductus_litterarum);
    CREDO_AEQUALIS_I32(trementes, ductus_litterarum);
}

interior vacuum
_errores (
    CredoContextus* ctx)
{
    i32 retro = ZEPHYRUM;
    i32 k;

    (vacuum)ctx;
    scalprum_litteram(&s, ductus_invenire(0x304Bu), NIHIL);
    CREDO_EVENTUM(scalprum_premere(&s, 100.0f, 100.0f),
        SCALPRUM_LONGE);
    CREDO_FALSUM(s.incidit);
    /* tertius tractus primo loco: longe ab initio primi */
    CREDO_EVENTUM(scalprum_premere(&s, 77.0f, 31.0f),
        SCALPRUM_LONGE);
    /* tactus brevis non perficit */
    CREDO_EVENTUM(scalprum_premere(&s, 25.0f, 38.0f),
        SCALPRUM_COEPIT);
    CREDO_EVENTUM(scalprum_solvere(&s), SCALPRUM_ERRAVIT);
    CREDO_AEQUALIS_I32(s.experimenta, I);
    CREDO_AEQUALIS_I32(s.tractus, ZEPHYRUM);
    /* deserere culpam non addit */
    (vacuum)scalprum_premere(&s, 25.0f, 38.0f);
    scalprum_deserere(&s);
    CREDO_AEQUALIS_I32(s.experimenta, I);
    CREDO_AEQUALIS_I32(s.incisorum, ZEPHYRUM);
    /* procul evagatus evanescit */
    (vacuum)scalprum_premere(&s, 25.0f, 38.0f);
    CREDO_EVENTUM(scalprum_movere(&s, 25.0f, 100.0f),
        SCALPRUM_ERRAVIT);
    CREDO_AEQUALIS_I32(s.experimenta, II);
    /* post errores recte ductus tamen valet */
    CREDO_EVENTUM(_ducere(0.0f, 0.0f, FALSUM, FALSUM),
        SCALPRUM_TRACTUS);
    CREDO_AEQUALIS_I32(s.experimenta, ZEPHYRUM);
    /* a fine ad initium: tractus longi numquam accipiuntur */
    per (k = ZEPHYRUM; k < ductus_litterarum; k++)
    {
        scalprum_litteram(&s, &ductus_litterae[k], NIHIL);
        si (s.longitudo > 45.0f)
        {
            ScalprumEventus e = _ducere(0.0f, 0.0f, FALSUM, VERUM);

            si (e == SCALPRUM_TRACTUS || e == SCALPRUM_LITTERA)
            {
                imprimere("  versus acceptus: U+%04X\n",
                    ductus_litterae[k].runa);
                retro++;
            }
        }
    }
    CREDO_AEQUALIS_I32(retro, ZEPHYRUM);
}

/* linea incisa: in capite et fine in via vera, inter manum et viam in
 * medio; auxilium eam propius trahit */
interior vacuum
_attractio (
    CredoContextus* ctx)
{
    constans DuctusLittera* l = ductus_invenire(0x3057u);     /* shi */
                       f32  x;
                       f32  y;
                       f32  ante;
                       i32  k;
                       i32  modus;

    (vacuum)ctx;
    per (modus = ZEPHYRUM; modus < II; modus++)
    {
        ScalprumPunctum* p;

        scalprum_litteram(&s, l, NIHIL);
        per (k = ZEPHYRUM; modus == I && k < SCALPRUM_EXPERIMENTA; k++)
        {
            scalprum_viae_punctum(l, ZEPHYRUM, 0.0f, &x, &y);
            (vacuum)scalprum_premere(&s, x, y);
            (vacuum)scalprum_solvere(&s);
        }
        CREDO_EVENTUM(_ducere(8.0f, 0.0f, FALSUM, FALSUM),
            SCALPRUM_LITTERA);
        scalprum_viae_punctum(l, ZEPHYRUM, 0.0f, &x, &y);
        CREDO_F64_PROXIMUS((f64)s.incisa[ZEPHYRUM].x, (f64)x, 0.01);
        p = &s.incisa[s.incisorum - I];
        scalprum_viae_punctum(l, ZEPHYRUM, 1000.0f, &x, &y);
        CREDO_F64_PROXIMUS((f64)p->x, (f64)x, 0.8);
        CREDO_F64_PROXIMUS((f64)p->y, (f64)y, 0.8);
        /* pars prima fere recta deorsum it: manus VIII a dextra */
        k = ZEPHYRUM;
        dum (s.incisa[k].via < 25.0f)
        {
            k++;
        }
        scalprum_viae_punctum(l, ZEPHYRUM, s.incisa[k].via, &x, &y);
        ante = s.incisa[k].x - x;
        CREDO_F64_PROXIMUS((f64)ante, modus == I ? 1.2 : 4.0, 0.6);
    }
}

interior vacuum
_directus (
    CredoContextus* ctx)
{
    i32 perfectae  = ZEPHYRUM;
    i32 aequales   = ZEPHYRUM;
    i32 k;

    /* baculus octo directionum solarum (crux): directio vera ad XLV
     * gradus proximos rotundata */
    (vacuum)ctx;
    per (k = ZEPHYRUM; k < ductus_litterarum; k++)
    {
        constans DuctusLittera* l       = &ductus_litterae[k];
                           i32  gradus  = ZEPHYRUM;
                           i32  notae   = ZEPHYRUM;
                           i32  crux;

        per (crux = ZEPHYRUM; crux < II; crux++)
        {
            scalprum_litteram(&s, l, NIHIL);
            gradus = ZEPHYRUM;
            dum (!scalprum_finitum(&s) && gradus < 3000u)
            {
                f32 ax;
                f32 ay;
                f32 bx;
                f32 by;
                f32 d;
                f32 dx;
                f32 dy;

                scalprum_viae_punctum(l, s.tractus, s.via, &ax, &ay);
                scalprum_viae_punctum(l, s.tractus, s.via + 3.0f, &bx,
                    &by);
                dx = bx - ax;
                dy = by - ay;
                d  = (dx < 0.0f ? -dx : dx) > (dy < 0.0f ? -dy : dy)
                    ? (dx < 0.0f ? -dx : dx) : (dy < 0.0f ? -dy : dy);
                d   = d > 0.0f ? d : 1.0f;
                dx  /= d;
                dy  /= d;
                si (crux == I)
                {
                    dx = dx > 0.41f ? 1.0f : dx < -0.41f ? -1.0f : 0.0f;
                    dy = dy > 0.41f ? 1.0f : dy < -0.41f ? -1.0f : 0.0f;
                }
                (vacuum)scalprum_dirigere(&s, dx, dy, 1.0f / 60.0f);
                gradus++;
            }
            si (crux == ZEPHYRUM)
            {
                notae = scalprum_notae(&s);
            }
        }
        perfectae  += scalprum_finitum(&s) ? I : ZEPHYRUM;
        aequales   += notae == III ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(perfectae, ductus_litterarum);
    CREDO_AEQUALIS_I32(aequales, ductus_litterarum);

    /* directio contraria: mucro exspectat, nihil evanescit */
    scalprum_litteram(&s, ductus_invenire(0x3057u), NIHIL);
    CREDO_EVENTUM(scalprum_dirigere(&s, 0.0f, -1.0f, 1.0f),
        SCALPRUM_COEPIT);
    CREDO_EVENTUM(scalprum_dirigere(&s, 0.0f, -1.0f, 1.0f),
        SCALPRUM_NIHIL);
    CREDO_VERUM(s.incidit && s.via < 0.001f);
    CREDO_EVENTUM(scalprum_dirigere(&s, 0.0f, 1.0f, 0.1f),
        SCALPRUM_NIHIL);
    CREDO_VERUM(s.via > 6.0f && s.via < 8.0f);
    /* mus interea nihil agit */
    CREDO_EVENTUM(scalprum_movere(&s, 0.0f, 0.0f), SCALPRUM_NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "data", _data, NIHIL, NIHIL, NIHIL, NIHIL },
    { "liber", _liber, NIHIL, NIHIL, NIHIL, NIHIL },
    { "errores", _errores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "attractio", _attractio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "directus", _directus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("scalprum", SECTIONES);
}
