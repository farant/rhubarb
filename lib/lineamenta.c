/* lineamenta.c - vide lineamenta.h */

#include "lineamenta.h"
#include <string.h>

/* fines: fontes boni longe infra manent, mali hic desinunt */
#define PROFUNDITAS_COMPOSITIONIS  VIII
#define PARTES_MAXIMAE             CCLVI
#define PUNCTA_MAXIMA              65536u
#define PROFUNDITAS_VOCATIONIS     X       /* norma Type 2 */
#define ACERVUS_MAXIMUS            XLVIII  /* norma Type 2 */
#define GRADUS_MAXIMI              400000u
#define COORDINATA_MAXIMA          0x01000000

#define CRUDUM_IN_CURVA  I
#define CRUDUM_FINIS     II

/* vexilla punctorum glyf */
#define PUNCTUM_IN_CURVA    0x01u
#define PUNCTUM_X_BREVE     0x02u
#define PUNCTUM_Y_BREVE     0x04u
#define PUNCTUM_ITERATUM    0x08u
#define PUNCTUM_X_IDEM      0x10u
#define PUNCTUM_Y_IDEM      0x20u

/* vexilla compositionis */
#define PARS_VERBA          0x0001u
#define PARS_XY             0x0002u
#define PARS_SCALA          0x0008u
#define PARS_PLURES         0x0020u
#define PARS_SCALAE_II      0x0040u
#define PARS_MATRIX         0x0080u
#define PARS_SPATIUM_SCALA  0x0800u


/* ==================================================
 * Semita
 * ================================================== */

vacuum
lineamenta_initiare (
    Lineamenta* l,
       Piscina* piscina)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->piscina = piscina;
}

vacuum
lineamenta_vacare (
    Lineamenta* l)
{
    l->iussa_numerus   = ZEPHYRUM;
    l->puncta_numerus  = ZEPHYRUM;
    l->cruda_numerus   = ZEPHYRUM;
}

/* series duplicata: vetus in piscina manet donec ea vacatur */
interior vacuum*
_ampliare (
           Lineamenta* l,
      constans vacuum* vetera,
                  i32  numerus,
                  i32  capacitas,
       memoriae_index  latus)
{
    vacuum* nova = piscina_allocare(l->piscina,
        (memoriae_index)capacitas * latus);

    si (numerus > ZEPHYRUM)
    {
        memcpy(nova, vetera, (memoriae_index)numerus * latus);
    }
    redde nova;
}

interior vacuum
_iussum (
          Lineamenta* l,
    LineamentaIussum  iussum)
{
    si (l->iussa_numerus == l->iussa_capacitas)
    {
        l->iussa_capacitas  = l->iussa_capacitas * II + CXXVIII;
        l->iussa            = (i8*)_ampliare(l, l->iussa,
            l->iussa_numerus, l->iussa_capacitas, I);
    }
    l->iussa[l->iussa_numerus] = (i8)iussum;
    l->iussa_numerus++;
}

interior vacuum
_punctum (
    Lineamenta* l,
           s32  x,
           s32  y)
{
    si (l->puncta_numerus == l->puncta_capacitas)
    {
        l->puncta_capacitas  = l->puncta_capacitas * II + CCLVI;
        l->puncta            = (LineamentaPunctum*)_ampliare(l,
            l->puncta, l->puncta_numerus, l->puncta_capacitas,
            magnitudo(LineamentaPunctum));
    }
    l->puncta[l->puncta_numerus].x = x;
    l->puncta[l->puncta_numerus].y = y;
    l->puncta_numerus++;
}

vacuum
lineamenta_movere (
    Lineamenta* l,
           s32  x,
           s32  y)
{
    _iussum(l, LINEAMENTA_MOTUS);
    _punctum(l, x, y);
}

vacuum
lineamenta_rectam (
    Lineamenta* l,
           s32  x,
           s32  y)
{
    _iussum(l, LINEAMENTA_RECTA);
    _punctum(l, x, y);
}

vacuum
lineamenta_quadraticam (
    Lineamenta* l,
           s32  mx,
           s32  my,
           s32  x,
           s32  y)
{
    _iussum(l, LINEAMENTA_QUADRATICA);
    _punctum(l, mx, my);
    _punctum(l, x, y);
}

vacuum
lineamenta_cubicam (
    Lineamenta* l,
           s32  ax,
           s32  ay,
           s32  bx,
           s32  by,
           s32  x,
           s32  y)
{
    _iussum(l, LINEAMENTA_CUBICA);
    _punctum(l, ax, ay);
    _punctum(l, bx, by);
    _punctum(l, x, y);
}


/* ==================================================
 * Octeti cum fine probato
 * ================================================== */

nomen structura {
    constans i8* datum;
            i32  mensura;
            i32  locus;
            b32  fractus;      /* lectio extra finem petita est */
} Cursor;

interior i32
_octetus (
    Cursor* c)
{
    si (c->locus >= c->mensura)
    {
        c->fractus = VERUM;
        redde ZEPHYRUM;
    }
    c->locus++;
    redde (i32)c->datum[c->locus - I];
}

interior i32
_par (
    Cursor* c)
{
    i32 altus = _octetus(c);

    redde (altus << VIII) | _octetus(c);
}

interior s32
_par_signatum (
    Cursor* c)
{
    i32 v = _par(c);

    redde v >= 0x8000u ? (s32)v - 0x10000 : (s32)v;
}

/* a / 2^k ad proximum, medium sursum; pavimentum etiam negativis */
interior s32
_rotundare (
    s64 a,
    i32 k)
{
    s64 unum  = (s64)I << k;
    s64 b     = a + unum / II;
    s64 q     = b / unum;

    si (q * unum > b)
    {
        q--;
    }
    redde (s32)q;
}


/* ==================================================
 * glyf
 * ================================================== */

interior vacuum
_crudum (
    Lineamenta* l,
           s32  x,
           s32  y,
           i32  vexilla)
{
    si (l->cruda_numerus == l->cruda_capacitas)
    {
        l->cruda_capacitas  = l->cruda_capacitas * II + CCLVI;
        l->cruda            = (LineamentaPunctum*)_ampliare(l, l->cruda,
            l->cruda_numerus, l->cruda_capacitas,
            magnitudo(LineamentaPunctum));
        l->cruda_vexilla    = (i8*)_ampliare(l, l->cruda_vexilla,
            l->cruda_numerus, l->cruda_capacitas, I);
    }
    l->cruda[l->cruda_numerus].x        = x;
    l->cruda[l->cruda_numerus].y        = y;
    l->cruda_vexilla[l->cruda_numerus]  = (i8)vexilla;
    l->cruda_numerus++;
}

/* octeti glyphae in glyf; VERUM cum mensura ZEPHYRUM: glypha vacua */
interior b32
_glyf_octeti (
    constans Fusura* f,
                i32  glypha,
             Cursor* c)
{
    Cursor locus;
       i32 initium;
       i32 finis;

    si (glypha >= f->glyphae)
    {
        redde FALSUM;
    }
    locus.datum    = f->loca.datum;
    locus.mensura  = f->loca.mensura;
    locus.fractus  = FALSUM;
    si (f->loca_longa)
    {
        locus.locus  = glypha * IV;
        initium      = _par(&locus) << XVI;
        initium      |= _par(&locus);
        finis        = _par(&locus) << XVI;
        finis        |= _par(&locus);
    }
    alioquin
    {
        locus.locus  = glypha * II;
        initium      = _par(&locus) * II;
        finis        = _par(&locus) * II;
    }
    si (locus.fractus || finis < initium || finis > f->glyf.mensura)
    {
        redde FALSUM;
    }
    c->datum    = f->glyf.datum + initium;
    c->mensura  = finis - initium;
    c->locus    = ZEPHYRUM;
    c->fractus  = FALSUM;
    redde VERUM;
}

interior b32
_simplex (
    Lineamenta* l,
        Cursor* c,
           i32  contorni)
{
    i32 basis    = l->cruda_numerus;
    i32 fines    = c->locus;
    i32 numerus  = ZEPHYRUM;
    i32 prior    = ZEPHYRUM;
    i32 k;
    s32 v;

    per (k = ZEPHYRUM; k < contorni; k++)
    {
        i32 ultimum = _par(c);

        si (k > ZEPHYRUM && ultimum <= prior)
        {
            redde FALSUM;
        }
        prior    = ultimum;
        numerus  = ultimum + I;
    }
    k = _par(c);   /* instructiones transiliuntur */
    si (   c->fractus || k > c->mensura - c->locus
        || numerus > PUNCTA_MAXIMA - basis)
    {
        redde FALSUM;
    }
    c->locus  += k;
    k         = ZEPHYRUM;
    dum (k < numerus)
    {
        i32 vexillum  = _octetus(c);
        i32 vices     = I;

        si (vexillum & PUNCTUM_ITERATUM)
        {
            vices += _octetus(c);
        }
        si (c->fractus || vices > numerus - k)
        {
            redde FALSUM;
        }
        k += vices;
        dum (vices > ZEPHYRUM)
        {
            _crudum(l, ZEPHYRUM, ZEPHYRUM, vexillum);
            vices--;
        }
    }
    v = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 vexillum = (i32)l->cruda_vexilla[basis + k];

        si (vexillum & PUNCTUM_X_BREVE)
        {
            s32 d = (s32)_octetus(c);

            v += (vexillum & PUNCTUM_X_IDEM) ? d : -d;
        }
        alioquin si (!(vexillum & PUNCTUM_X_IDEM))
        {
            v += _par_signatum(c);
        }
        l->cruda[basis + k].x = v * LINEAMENTA_UNITAS;
        si (v > 0xFFFF || v < -0xFFFF)
        {
            redde FALSUM;
        }
    }
    v = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 vexillum = (i32)l->cruda_vexilla[basis + k];

        si (vexillum & PUNCTUM_Y_BREVE)
        {
            s32 d = (s32)_octetus(c);

            v += (vexillum & PUNCTUM_Y_IDEM) ? d : -d;
        }
        alioquin si (!(vexillum & PUNCTUM_Y_IDEM))
        {
            v += _par_signatum(c);
        }
        l->cruda[basis + k].y = v * LINEAMENTA_UNITAS;
        si (v > 0xFFFF || v < -0xFFFF)
        {
            redde FALSUM;
        }
        l->cruda_vexilla[basis + k] = (i8)(vexillum & PUNCTUM_IN_CURVA
            ? CRUDUM_IN_CURVA : ZEPHYRUM);
    }
    si (c->fractus)
    {
        redde FALSUM;
    }
    c->locus = fines;
    per (k = ZEPHYRUM; k < contorni; k++)
    {
        i32 ultimum = basis + _par(c);

        l->cruda_vexilla[ultimum] = (i8)(l->cruda_vexilla[ultimum]
            | CRUDUM_FINIS);
    }
    redde VERUM;
}

interior b32
_glyf_cruda (
         Lineamenta* l,
    constans Fusura* f,
                i32  glypha,
                i32  profunditas,
                i32* partes);

/* Pars compositionis: puncta filii addita, mutata, mota */
interior b32
_partem_addere (
         Lineamenta* l,
    constans Fusura* f,
             Cursor* c,
                i32  basis,
                i32  profunditas,
                i32* partes,
                i32* vexilla)
{
    i32 glypha;
    i32 initium = l->cruda_numerus;
    i32 k;
    i32 ax;
    i32 ay;
    s32 m[IV];      /* xx, xy, yx, yy in 2.14: x' = xx x + yx y */
    s64 dx;
    s64 dy;

    *vexilla  = _par(c);
    glypha    = _par(c);
    si (*vexilla & PARS_VERBA)
    {
        ax = _par(c);
        ay = _par(c);
        si ((*vexilla & PARS_XY) && ax >= 0x8000u)
        {
            ax |= 0xFFFF0000u;
        }
        si ((*vexilla & PARS_XY) && ay >= 0x8000u)
        {
            ay |= 0xFFFF0000u;
        }
    }
    alioquin
    {
        ax = _octetus(c);
        ay = _octetus(c);
        si ((*vexilla & PARS_XY) && ax >= 0x80u)
        {
            ax |= 0xFFFFFF00u;
        }
        si ((*vexilla & PARS_XY) && ay >= 0x80u)
        {
            ay |= 0xFFFFFF00u;
        }
    }
    m[ZEPHYRUM]  = 0x4000;
    m[I]         = ZEPHYRUM;
    m[II]        = ZEPHYRUM;
    m[III]       = 0x4000;
    si (*vexilla & PARS_SCALA)
    {
        m[ZEPHYRUM]  = _par_signatum(c);
        m[III]       = m[ZEPHYRUM];
    }
    alioquin si (*vexilla & PARS_SCALAE_II)
    {
        m[ZEPHYRUM]  = _par_signatum(c);
        m[III]       = _par_signatum(c);
    }
    alioquin si (*vexilla & PARS_MATRIX)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            m[k] = _par_signatum(c);
        }
    }
    si (   c->fractus
        || !_glyf_cruda(l, f, glypha, profunditas + I, partes))
    {
        redde FALSUM;
    }
    per (k = initium; k < l->cruda_numerus; k++)
    {
        s64 x = l->cruda[k].x;
        s64 y = l->cruda[k].y;

        l->cruda[k].x = _rotundare(x * m[ZEPHYRUM] + y * m[II], XIV);
        l->cruda[k].y = _rotundare(x * m[I] + y * m[III], XIV);
    }
    si (*vexilla & PARS_XY)
    {
        dx = (s64)(s32)ax * LINEAMENTA_UNITAS;
        dy = (s64)(s32)ay * LINEAMENTA_UNITAS;
        si (*vexilla & PARS_SPATIUM_SCALA)
        {
            s64 x = dx;

            dx = _rotundare(x * m[ZEPHYRUM] + dy * m[II], XIV);
            dy = _rotundare(x * m[I] + dy * m[III], XIV);
        }
    }
    alioquin
    {
        /* puncta aptanda: ax in iam positis, ay in filio */
        si (   ax >= initium - basis
            || ay >= l->cruda_numerus - initium)
        {
            redde FALSUM;
        }
        dx = (s64)l->cruda[basis + ax].x - l->cruda[initium + ay].x;
        dy = (s64)l->cruda[basis + ax].y - l->cruda[initium + ay].y;
    }
    per (k = initium; k < l->cruda_numerus; k++)
    {
        s64 x = l->cruda[k].x + dx;
        s64 y = l->cruda[k].y + dy;

        si (   x > COORDINATA_MAXIMA || x < -COORDINATA_MAXIMA
            || y > COORDINATA_MAXIMA || y < -COORDINATA_MAXIMA)
        {
            redde FALSUM;
        }
        l->cruda[k].x = (s32)x;
        l->cruda[k].y = (s32)y;
    }
    redde VERUM;
}

interior b32
_glyf_cruda (
         Lineamenta* l,
    constans Fusura* f,
                i32  glypha,
                i32  profunditas,
                i32* partes)
{
    Cursor c;
       i32 basis = l->cruda_numerus;
       i32 vexilla;
       s32 contorni;

    si (   profunditas > PROFUNDITAS_COMPOSITIONIS
        || *partes >= PARTES_MAXIMAE || !_glyf_octeti(f, glypha, &c))
    {
        redde FALSUM;
    }
    (*partes)++;
    si (c.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    contorni  = _par_signatum(&c);
    c.locus   = X;      /* capsa glyphae */
    si (c.mensura < X)
    {
        redde FALSUM;
    }
    si (contorni >= ZEPHYRUM)
    {
        redde contorni == ZEPHYRUM ? VERUM
            : _simplex(l, &c, (i32)contorni);
    }
    fac
    {
        si (!_partem_addere(l, f, &c, basis, profunditas, partes,
                &vexilla))
        {
            redde FALSUM;
        }
    } dum (vexilla & PARS_PLURES);
    redde VERUM;
}

interior LineamentaPunctum
_medium (
    LineamentaPunctum a,
    LineamentaPunctum b)
{
    LineamentaPunctum r;

    r.x = _rotundare((s64)a.x + b.x, I);
    r.y = _rotundare((s64)a.y + b.y, I);
    redde r;
}

/* contornus crudus [primum, ultimum]: puncta extra curvam continua
 * medium tacitum inter se habent */
interior vacuum
_contornum_emittere (
    Lineamenta* l,
           i32  primum,
           i32  ultimum)
{
    LineamentaPunctum initium;
    LineamentaPunctum moderator;
                  i32 numerus  = ultimum - primum + I;
                  i32 saltus   = ZEPHYRUM;
                  i32 k;
                  b32 pendet  = FALSUM;

    si (numerus < II)
    {
        redde;
    }
    si (l->cruda_vexilla[primum] & CRUDUM_IN_CURVA)
    {
        initium  = l->cruda[primum];
        saltus   = I;
    }
    alioquin si (l->cruda_vexilla[ultimum] & CRUDUM_IN_CURVA)
    {
        initium = l->cruda[ultimum];
        numerus--;
    }
    alioquin
    {
        initium = _medium(l->cruda[primum], l->cruda[ultimum]);
    }
    moderator = initium;
    lineamenta_movere(l, initium.x, initium.y);
    per (k = saltus; k < numerus; k++)
    {
        LineamentaPunctum p = l->cruda[primum + k];

        si (l->cruda_vexilla[primum + k] & CRUDUM_IN_CURVA)
        {
            si (pendet)
            {
                lineamenta_quadraticam(l, moderator.x, moderator.y, p.x,
                    p.y);
            }
            alioquin
            {
                lineamenta_rectam(l, p.x, p.y);
            }
            pendet = FALSUM;
            perge;
        }
        si (pendet)
        {
            LineamentaPunctum medium = _medium(moderator, p);

            lineamenta_quadraticam(l, moderator.x, moderator.y,
                medium.x, medium.y);
        }
        moderator  = p;
        pendet     = VERUM;
    }
    si (pendet)
    {
        lineamenta_quadraticam(l, moderator.x, moderator.y, initium.x,
            initium.y);
    }
    alioquin
    {
        lineamenta_rectam(l, initium.x, initium.y);
    }
}

interior b32
_glyf (
         Lineamenta* l,
    constans Fusura* f,
                i32  glypha)
{
    Cursor c;
       i32 partes = ZEPHYRUM;
       i32 primum = ZEPHYRUM;
       i32 k;
       s32 motus;

    si (   !_glyf_cruda(l, f, glypha, ZEPHYRUM, &partes)
        || !_glyf_octeti(f, glypha, &c))
    {
        redde FALSUM;
    }
    si (c.mensura == ZEPHYRUM)
    {
        redde VERUM;
    }
    /* xMin capsae ad marginem hmtx ponitur */
    c.locus = II;
    motus   = (fusura_margo(f, glypha) - _par_signatum(&c))
        * LINEAMENTA_UNITAS;
    per (k = ZEPHYRUM; k < l->cruda_numerus; k++)
    {
        l->cruda[k].x += motus;
    }
    per (k = ZEPHYRUM; k < l->cruda_numerus; k++)
    {
        si (l->cruda_vexilla[k] & CRUDUM_FINIS)
        {
            _contornum_emittere(l, primum, k);
            primum = k + I;
        }
    }
    redde VERUM;
}


/* ==================================================
 * CFF: programma Type 2
 * ================================================== */

nomen structura {
         Lineamenta* l;
    constans Fusura* f;
     FusuraIndexCff  propriae;
                s32  acervus[ACERVUS_MAXIMUS];   /* 16.16 */
                i32  numerus;
                s64  x;                          /* 16.16 */
                s64  y;
                i32  signa;                      /* hastae nuntiatae */
                i32  gradus;
                b32  apertus;                    /* contornus */
                b32  finitus;
                b32  fractus;
} Interpres;

interior vacuum
_claudere (
    Interpres* t)
{
    /* atramentum contornos ipsum claudit; semita tamen integra sit */
    t->apertus = FALSUM;
}

interior s32
_ad_unitates (
    s64 v)
{
    redde _rotundare(v, X);     /* 16.16 -> LXIV partes */
}

interior vacuum
_procedere (
    Interpres* t,
          s32  dx,
          s32  dy)
{
    s64 finis = (s64)COORDINATA_MAXIMA << X;

    t->x += dx;
    t->y += dy;
    si (   t->x > finis || t->x < -finis || t->y > finis
        || t->y < -finis)
    {
        t->fractus  = VERUM;
        t->x        = ZEPHYRUM;
        t->y        = ZEPHYRUM;
    }
}

interior vacuum
_movere (
    Interpres* t,
          s32  dx,
          s32  dy)
{
    _claudere(t);
    _procedere(t, dx, dy);
    lineamenta_movere(t->l, _ad_unitates(t->x), _ad_unitates(t->y));
    t->apertus = VERUM;
}

interior vacuum
_recta (
    Interpres* t,
          s32  dx,
          s32  dy)
{
    si (!t->apertus)
    {
        t->fractus = VERUM;
        redde;
    }
    _procedere(t, dx, dy);
    lineamenta_rectam(t->l, _ad_unitates(t->x), _ad_unitates(t->y));
}

interior vacuum
_curva (
    Interpres* t,
          s32  dxa,
          s32  dya,
          s32  dxb,
          s32  dyb,
          s32  dxc,
          s32  dyc)
{
    s64 ax;
    s64 ay;
    s64 bx;
    s64 by;

    si (!t->apertus)
    {
        t->fractus = VERUM;
        redde;
    }
    _procedere(t, dxa, dya);
    ax = t->x;
    ay = t->y;
    _procedere(t, dxb, dyb);
    bx = t->x;
    by = t->y;
    _procedere(t, dxc, dyc);
    lineamenta_cubicam(t->l, _ad_unitates(ax), _ad_unitates(ay),
        _ad_unitates(bx), _ad_unitates(by), _ad_unitates(t->x),
        _ad_unitates(t->y));
}

/* hlineto, vlineto: alternae */
interior vacuum
_rectae_alternae (
    Interpres* t,
          b32  horizontalis)
{
    i32 k;

    per (k = ZEPHYRUM; k < t->numerus; k++)
    {
        si (horizontalis)
        {
            _recta(t, t->acervus[k], ZEPHYRUM);
        }
        alioquin
        {
            _recta(t, ZEPHYRUM, t->acervus[k]);
        }
        horizontalis = (b32)!horizontalis;
    }
}

/* hvcurveto, vhcurveto: tangentes alternae; ultima operandum V habere
 * potest */
interior vacuum
_curvae_alternae (
    Interpres* t,
          b32  horizontalis)
{
    constans s32* a = t->acervus;
             i32  k = ZEPHYRUM;

    dum (t->numerus - k >= IV)
    {
        s32 ultimus = t->numerus - k == V ? a[k + IV] : ZEPHYRUM;

        si (horizontalis)
        {
            _curva(t, a[k], ZEPHYRUM, a[k + I], a[k + II], ultimus,
                a[k + III]);
        }
        alioquin
        {
            _curva(t, ZEPHYRUM, a[k], a[k + I], a[k + II], a[k + III],
                ultimus);
        }
        horizontalis  = (b32)!horizontalis;
        k             += IV;
    }
}

/* operatores semitae; FALSUM si non est semitae */
interior b32
_semitam_agere (
    Interpres* t,
          i32  iussum)
{
    constans s32* a = t->acervus;
             i32  n = t->numerus;
             i32  k = ZEPHYRUM;

    commutatio (iussum)
    {
        casus XXI:                                   /* rmoveto */
            si (n < II)
            {
                t->fractus = VERUM;
                redde VERUM;
            }
            _movere(t, a[n - II], a[n - I]);
            redde VERUM;

        casus XXII:                                  /* hmoveto */
        casus IV:                                    /* vmoveto */
            si (n < I)
            {
                t->fractus = VERUM;
                redde VERUM;
            }
            _movere(t, iussum == XXII ? a[n - I] : ZEPHYRUM,
                iussum == XXII ? ZEPHYRUM : a[n - I]);
            redde VERUM;

        casus V:                                     /* rlineto */
            per (k = ZEPHYRUM; k + II <= n; k += II)
            {
                _recta(t, a[k], a[k + I]);
            }
            redde VERUM;

        casus VI:                                    /* hlineto */
        casus VII:                                   /* vlineto */
            _rectae_alternae(t, (b32)(iussum == VI));
            redde VERUM;

        casus VIII:                                  /* rrcurveto */
        casus XXIV:                                  /* rcurveline */
            per (k = ZEPHYRUM; k + VI <= n; k += VI)
            {
                _curva(t, a[k], a[k + I], a[k + II], a[k + III],
                    a[k + IV], a[k + V]);
            }
            si (iussum == XXIV && k + II <= n)
            {
                _recta(t, a[k], a[k + I]);
            }
            redde VERUM;

        casus XXV:                                   /* rlinecurve */
            per (k = ZEPHYRUM; k + VIII <= n; k += II)
            {
                _recta(t, a[k], a[k + I]);
            }
            si (k + VI <= n)
            {
                _curva(t, a[k], a[k + I], a[k + II], a[k + III],
                    a[k + IV], a[k + V]);
            }
            redde VERUM;

        casus XXVI:                                  /* vvcurveto */
        casus XXVII:                                 /* hhcurveto */
            {
                s32 primus = ZEPHYRUM;

                si (n & I)
                {
                    primus  = a[ZEPHYRUM];
                    k       = I;
                }
                per (; k + IV <= n; k += IV)
                {
                    si (iussum == XXVI)
                    {
                        _curva(t, primus, a[k], a[k + I], a[k + II],
                            ZEPHYRUM, a[k + III]);
                    }
                    alioquin
                    {
                        _curva(t, a[k], primus, a[k + I], a[k + II],
                            a[k + III], ZEPHYRUM);
                    }
                    primus = ZEPHYRUM;
                }
            }
            redde VERUM;

        casus XXX:                                   /* vhcurveto */
        casus XXXI:                                  /* hvcurveto */
            _curvae_alternae(t, (b32)(iussum == XXXI));
            redde VERUM;

        ordinarius:
            redde FALSUM;
    }
}

/* flexus (XII 34-37): curvae duae */
interior vacuum
_flexum_agere (
    Interpres* t,
          i32  iussum)
{
    constans s32* a = t->acervus;
             i32  n = t->numerus;

    si (iussum == XXXV && n >= XII)                  /* flex */
    {
        _curva(t, a[ZEPHYRUM], a[I], a[II], a[III], a[IV], a[V]);
        _curva(t, a[VI], a[VII], a[VIII], a[IX], a[X], a[XI]);
    }
    alioquin si (iussum == XXXIV && n >= VII)        /* hflex */
    {
        _curva(t, a[ZEPHYRUM], ZEPHYRUM, a[I], a[II], a[III], ZEPHYRUM);
        _curva(t, a[IV], ZEPHYRUM, a[V], -a[II], a[VI], ZEPHYRUM);
    }
    alioquin si (iussum == XXXVI && n >= IX)         /* hflex1 */
    {
        _curva(t, a[ZEPHYRUM], a[I], a[II], a[III], a[IV], ZEPHYRUM);
        _curva(t, a[V], ZEPHYRUM, a[VI], a[VII], a[VIII],
            -(a[I] + a[III] + a[VII]));
    }
    alioquin si (iussum == XXXVII && n >= XI)        /* flex1 */
    {
        s32 dx = a[ZEPHYRUM] + a[II] + a[IV] + a[VI] + a[VIII];
        s32 dy = a[I] + a[III] + a[V] + a[VII] + a[IX];
        b32 latus = (b32)((dx < ZEPHYRUM ? -dx : dx)
            > (dy < ZEPHYRUM ? -dy : dy));

        _curva(t, a[ZEPHYRUM], a[I], a[II], a[III], a[IV], a[V]);
        _curva(t, a[VI], a[VII], a[VIII], a[IX],
            latus ? a[X] : -dx, latus ? -dy : a[X]);
    }
    alioquin
    {
        t->fractus = VERUM;
    }
}

interior vacuum
_programma_agere (
       Interpres* t,
    FusuraTabula  programma,
             i32  profunditas);

interior vacuum
_vocare (
                   Interpres* t,
     constans FusuraIndexCff* ix,
                         i32  profunditas)
{
    s32 ordo;
    s32 propensio = ix->numerus < 1240u ? 107
        : ix->numerus < 33900u ? 1131 : 32768;

    si (t->numerus < I || profunditas >= PROFUNDITAS_VOCATIONIS)
    {
        t->fractus = VERUM;
        redde;
    }
    t->numerus--;
    ordo = t->acervus[t->numerus] / 0x10000 + propensio;
    si (ordo < ZEPHYRUM || (i32)ordo >= ix->numerus)
    {
        t->fractus = VERUM;
        redde;
    }
    _programma_agere(t, fusura_index_res(ix, (i32)ordo),
        profunditas + I);
}

/* numerus programmatis, octeto primo iam lecto */
interior s32
_numerum_legere (
    Cursor* c,
       i32  b)
{
    si (b == XXVIII)
    {
        redde _par_signatum(c) * 0x10000;
    }
    si (b == CCLV)
    {
        i32 altus = _par(c);

        redde (s32)((altus << XVI) | _par(c));
    }
    si (b <= 246u)
    {
        redde ((s32)b - 139) * 0x10000;
    }
    si (b <= 250u)
    {
        redde (((s32)b - 247) * 256 + (s32)_octetus(c) + 108) * 0x10000;
    }
    redde (-((s32)b - 251) * 256 - (s32)_octetus(c) - 108) * 0x10000;
}

interior vacuum
_programma_agere (
       Interpres* t,
    FusuraTabula  programma,
             i32  profunditas)
{
    Cursor c;

    c.datum    = programma.datum;
    c.mensura  = programma.mensura;
    c.locus    = ZEPHYRUM;
    c.fractus  = FALSUM;
    dum (c.locus < c.mensura && !t->finitus && !t->fractus)
    {
        i32 b = _octetus(&c);

        t->gradus++;
        si (t->gradus > GRADUS_MAXIMI)
        {
            t->fractus = VERUM;
            redde;
        }
        si (b >= XXXII || b == XXVIII)
        {
            s32 v = _numerum_legere(&c, b);

            si (c.fractus || t->numerus >= ACERVUS_MAXIMUS)
            {
                t->fractus = VERUM;
                redde;
            }
            t->acervus[t->numerus] = v;
            t->numerus++;
            perge;
        }
        si (b == X)
        {
            _vocare(t, &t->propriae, profunditas);
            perge;
        }
        si (b == XXIX)
        {
            _vocare(t, &t->f->cff.communes, profunditas);
            perge;
        }
        si (b == XI)
        {
            redde;
        }
        si (b == XIV)
        {
            /* operandi IV (aut V cum latitudine): accentus veteres */
            t->fractus = (b32)(t->numerus >= IV);
            t->finitus = VERUM;
            redde;
        }
        si (   b == I || b == III || b == XVIII || b == XXIII
            || b == XIX || b == XX)
        {
            t->signa += t->numerus / II;
            si (b == XIX || b == XX)
            {
                /* larva hastarum */
                c.locus += (t->signa + VII) / VIII;
            }
        }
        alioquin si (b == XII)
        {
            _flexum_agere(t, _octetus(&c));
        }
        alioquin si (!_semitam_agere(t, b))
        {
            t->fractus = VERUM;
        }
        t->numerus = ZEPHYRUM;
    }
    si (c.fractus)
    {
        t->fractus = VERUM;
    }
}

interior b32
_cff (
         Lineamenta* l,
    constans Fusura* f,
                i32  glypha)
{
       Interpres t;
    FusuraTabula programma = fusura_index_res(&f->cff.litterae, glypha);

    memset(&t, ZEPHYRUM, magnitudo(t));
    si (programma.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    t.l         = l;
    t.f         = f;
    t.propriae  = fusura_cff_propriae(f, glypha);
    _programma_agere(&t, programma, ZEPHYRUM);
    redde (b32)(t.finitus && !t.fractus);
}

b32
lineamenta_glyphae (
         Lineamenta* l,
    constans Fusura* f,
                i32  glypha)
{
    b32 bona;

    lineamenta_vacare(l);
    si (glypha >= f->glyphae)
    {
        redde FALSUM;
    }
    bona = f->genus == FUSURA_LINEAMENTA_CFF ? _cff(l, f, glypha)
        : _glyf(l, f, glypha);
    si (!bona)
    {
        lineamenta_vacare(l);
    }
    redde bona;
}
