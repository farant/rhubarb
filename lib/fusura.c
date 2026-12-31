/* fusura.c - vide fusura.h */

#include "fusura.h"
#include <string.h>

#define SIGNUM_TRUETYPE  0x00010000u
#define SIGNUM_TRUE      0x74727565u   /* 'true' (Apple) */
#define SIGNUM_CFF       0x4F54544Fu   /* 'OTTO' */
#define SIGNUM_TTCF      0x74746366u   /* 'ttcf' */

#define DIRECTORII_CAPUT  XII
#define DIRECTORII_LINEA  XVI

#define OPERATOR_LITTERAE  XVII
#define OPERATOR_PRIVATUM  XVIII
#define OPERATOR_PROPRIAE  XIX
#define OPERATOR_ROS       (0x0C00 | XXX)
#define OPERATOR_FDARRAY   (0x0C00 | XXXVI)
#define OPERATOR_FDSELECT  (0x0C00 | XXXVII)

#define OPERANDI_MAXIMI  XLVIII

hic_manens constans character* constans
CAUSAE[FUSURA_STATUS_NUMERUS] = {
    "ok",
    "font file is cut short",
    "not a TrueType or OpenType font",
    "a required table is missing",
    "a table is damaged",
    "no Unicode character map"
};


/* ==================================================
 * Octeti (ordine magno; vocans fines probavit)
 * ================================================== */

interior i32
_b16 (
    constans i8* p)
{
    redde ((i32)p[ZEPHYRUM] << VIII) | (i32)p[I];
}

interior s32
_s16 (
    constans i8* p)
{
    i32 v = _b16(p);

    redde v >= 0x8000u ? (s32)v - 0x10000 : (s32)v;
}

interior i32
_b32 (
    constans i8* p)
{
    redde (_b16(p) << XVI) | _b16(p + II);
}

/* pars [initium, initium + mensura) tabulae; vacua si extra */
interior FusuraTabula
_pars (
    FusuraTabula t,
             i32 initium,
             i32 mensura)
{
    FusuraTabula r;

    r.datum    = NIHIL;
    r.mensura  = ZEPHYRUM;
    si (   t.datum && initium <= t.mensura
        && mensura <= t.mensura - initium)
    {
        r.datum    = t.datum + initium;
        r.mensura  = mensura;
    }
    redde r;
}


/* ==================================================
 * Directorium
 * ================================================== */

i32
fusura_numerus (
    constans i8* octeti,
            i32  mensura)
{
    i32 numerus;

    si (!octeti || mensura < DIRECTORII_CAPUT)
    {
        redde ZEPHYRUM;
    }
    si (_b32(octeti) != SIGNUM_TTCF)
    {
        redde I;
    }
    numerus = _b32(octeti + VIII);
    redde numerus <= (mensura - DIRECTORII_CAPUT) / IV ? numerus
        : ZEPHYRUM;
}

/* initium directorii fontis 'ordo'; FALSUM si extra plagulam */
interior b32
_directorium (
    FusuraTabula  plagula,
             i32  ordo,
             i32* initium)
{
    *initium = ZEPHYRUM;
    si (ordo >= fusura_numerus(plagula.datum, plagula.mensura))
    {
        redde FALSUM;
    }
    si (_b32(plagula.datum) == SIGNUM_TTCF)
    {
        *initium = _b32(plagula.datum + DIRECTORII_CAPUT + ordo * IV);
    }
    si (   *initium > plagula.mensura
        || plagula.mensura - *initium < DIRECTORII_CAPUT)
    {
        redde FALSUM;
    }
    redde (b32)(_b16(plagula.datum + *initium + IV)
        <= (plagula.mensura - *initium - DIRECTORII_CAPUT)
            / DIRECTORII_LINEA);
}

FusuraTabula
fusura_tabula (
       constans Fusura* f,
                   i32  ordo,
    constans character* signum)
{
    FusuraTabula vacua;
             i32 initium;
             i32 numerus;
             i32 k;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (!_directorium(f->plagula, ordo, &initium))
    {
        redde vacua;
    }
    numerus = _b16(f->plagula.datum + initium + IV);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans i8* linea = f->plagula.datum + initium
            + DIRECTORII_CAPUT + k * DIRECTORII_LINEA;

        si (memcmp(linea, signum, IV) == ZEPHYRUM)
        {
            redde _pars(f->plagula, _b32(linea + VIII),
                _b32(linea + XII));
        }
    }
    redde vacua;
}


/* ==================================================
 * cmap
 * ================================================== */

interior b32
_cmap_probare (
    FusuraTabula  t,
    FusuraTabula* sub,
             i32* forma)
{
    i32 mensura;
    i32 numerus;

    si (t.mensura < XVI)
    {
        redde FALSUM;
    }
    *forma = _b16(t.datum);
    commutatio (*forma)
    {
        casus IV:
            /* mensura scripta in fontibus magnis falsa esse solet:
             * series intra tabulam totam probantur */
            numerus = _b16(t.datum + VI) / II;
            si (numerus == ZEPHYRUM || t.mensura < XVI + numerus * VIII)
            {
                redde FALSUM;
            }
            *sub = t;
            redde VERUM;

        casus VI:
            numerus = _b16(t.datum + VIII);
            si (t.mensura < X + numerus * II)
            {
                redde FALSUM;
            }
            *sub = _pars(t, ZEPHYRUM, X + numerus * II);
            redde VERUM;

        casus XII:
            mensura = _b32(t.datum + IV);
            numerus = _b32(t.datum + XII);
            si (   mensura < XVI || mensura > t.mensura
                || numerus > (mensura - XVI) / XII)
            {
                redde FALSUM;
            }
            *sub = _pars(t, ZEPHYRUM, mensura);
            redde VERUM;

        ordinarius:
            redde FALSUM;
    }
}

/* dignitas formae: repertorium totum (XII), planum primum (IV), series
 * una angusta (VI) */
interior i32
_dignitas (
    i32 forma)
{
    redde forma == XII ? III : forma == IV ? II : forma == VI ? I
        : ZEPHYRUM;
}

interior b32
_cmap_eligere (
    Fusura* f,
       i32  ordo)
{
    FusuraTabula t       = fusura_tabula(f, ordo, "cmap");
             i32 numerus;
             i32 k;

    si (t.mensura < IV)
    {
        redde FALSUM;
    }
    numerus = _b16(t.datum + II);
    si (numerus > (t.mensura - IV) / VIII)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
         constans i8* linea        = t.datum + IV + k * VIII;
                 i32  systema      = _b16(linea);
                 i32  codificatio  = _b16(linea + II);
                 i32  initium      = _b32(linea + IV);
                 i32  forma;
        FusuraTabula  sub;

        /* Unicode: systema 0; aut Windows (III) cum codificatione I
         * (planum primum) aut X (totum) */
        si (   systema != ZEPHYRUM
            && !(   systema == III
                 && (codificatio == I || codificatio == X)))
        {
            perge;
        }
        si (   initium <= t.mensura
            && _cmap_probare(_pars(t, initium, t.mensura - initium),
                   &sub, &forma)
            && _dignitas(forma) > _dignitas(f->cmap_forma))
        {
            f->cmap        = sub;
            f->cmap_forma  = forma;
        }
    }
    redde (b32)(f->cmap_forma != ZEPHYRUM);
}

interior i32
_glypha_ex_quarta (
    FusuraTabula t,
             i32 runa)
{
             i32  numerus  = _b16(t.datum + VI) / II;
             i32  infima   = ZEPHYRUM;
             i32  summa    = numerus;
     constans i8* fines    = t.datum + XIV;
     constans i8* initia   = fines + numerus * II + II;
     constans i8* deltae   = initia + numerus * II;
     constans i8* saltus   = deltae + numerus * II;
             i32  initium;
             i32  locus;
             i32  glypha;

    si (runa > 0xFFFFu)
    {
        redde ZEPHYRUM;
    }
    dum (infima < summa)
    {
        i32 media = (infima + summa) / II;

        si (_b16(fines + media * II) < runa)
        {
            infima = media + I;
        }
        alioquin
        {
            summa = media;
        }
    }
    si (infima >= numerus)
    {
        redde ZEPHYRUM;
    }
    initium = _b16(initia + infima * II);
    si (runa < initium)
    {
        redde ZEPHYRUM;
    }
    si (_b16(saltus + infima * II) == ZEPHYRUM)
    {
        redde (runa + _b16(deltae + infima * II)) & 0xFFFFu;
    }
    locus = (i32)(saltus - t.datum) + infima * II
        + _b16(saltus + infima * II) + (runa - initium) * II;
    si (locus + II > t.mensura)
    {
        redde ZEPHYRUM;
    }
    glypha = _b16(t.datum + locus);
    redde glypha == ZEPHYRUM ? ZEPHYRUM
        : (glypha + _b16(deltae + infima * II)) & 0xFFFFu;
}

interior i32
_glypha_ex_duodecima (
    FusuraTabula t,
             i32 runa)
{
    i32 infima  = ZEPHYRUM;
    i32 summa   = _b32(t.datum + XII);

    dum (infima < summa)
    {
                 i32  media  = infima + (summa - infima) / II;
         constans i8* grex   = t.datum + XVI + media * XII;

        si (runa < _b32(grex))
        {
            summa = media;
        }
        alioquin si (runa > _b32(grex + IV))
        {
            infima = media + I;
        }
        alioquin
        {
            redde _b32(grex + VIII) + (runa - _b32(grex));
        }
    }
    redde ZEPHYRUM;
}

i32
fusura_glypha (
    constans Fusura* f,
                s32  runa)
{
    i32 glypha = ZEPHYRUM;
    i32 prima;

    si (runa < ZEPHYRUM || runa > 0x10FFFF || !f->cmap.datum)
    {
        redde ZEPHYRUM;
    }
    si (f->cmap_forma == IV)
    {
        glypha = _glypha_ex_quarta(f->cmap, (i32)runa);
    }
    alioquin si (f->cmap_forma == XII)
    {
        glypha = _glypha_ex_duodecima(f->cmap, (i32)runa);
    }
    alioquin si (f->cmap_forma == VI)
    {
        prima = _b16(f->cmap.datum + VI);
        si (   (i32)runa >= prima
            && (i32)runa - prima < _b16(f->cmap.datum + VIII))
        {
            glypha = _b16(f->cmap.datum + X + ((i32)runa - prima) * II);
        }
    }
    redde glypha < f->glyphae ? glypha : ZEPHYRUM;
}


/* ==================================================
 * CFF
 * ================================================== */

/* Index in 'initium'; *finis = post indicem */
interior b32
_index_legere (
      FusuraTabula  t,
               i32  initium,
    FusuraIndexCff* ix,
               i32* finis)
{
    i32 caput;
    i32 ultima;
    i32 k;

    memset(ix, ZEPHYRUM, magnitudo(*ix));
    si (initium > t.mensura || t.mensura - initium < II)
    {
        redde FALSUM;
    }
    ix->numerus = _b16(t.datum + initium);
    si (ix->numerus == ZEPHYRUM)
    {
        *finis = initium + II;
        redde VERUM;
    }
    si (t.mensura - initium < III)
    {
        redde FALSUM;
    }
    ix->latus  = (i32)t.datum[initium + II];
    caput      = III + (ix->numerus + I) * ix->latus;
    si (   ix->latus < I || ix->latus > IV
        || caput > t.mensura - initium)
    {
        redde FALSUM;
    }
    ultima = ZEPHYRUM;
    per (k = ZEPHYRUM; k < ix->latus; k++)
    {
        ultima = (ultima << VIII)
            | (i32)t.datum[initium + III + ix->numerus * ix->latus + k];
    }
    si (   ultima < I
        || ultima - I > t.mensura - initium - caput)
    {
        redde FALSUM;
    }
    ix->datum_initium  = caput;
    ix->octeti         = _pars(t, initium, caput + ultima - I);
    *finis             = initium + caput + ultima - I;
    redde VERUM;
}

interior i32
_positio (
    constans FusuraIndexCff* ix,
                        i32  ordo)
{
     constans i8* p = ix->octeti.datum + III + ordo * ix->latus;
             i32  v = ZEPHYRUM;
             i32  k;

    per (k = ZEPHYRUM; k < ix->latus; k++)
    {
        v = (v << VIII) | (i32)p[k];
    }
    redde v;
}

FusuraTabula
fusura_index_res (
    constans FusuraIndexCff* ix,
                        i32  ordo)
{
    FusuraTabula vacua;
             i32 initium;
             i32 finis;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (ordo >= ix->numerus || !ix->octeti.datum)
    {
        redde vacua;
    }
    initium  = _positio(ix, ordo);
    finis    = _positio(ix, ordo + I);
    si (   initium < I || finis < initium
        || finis - I > ix->octeti.mensura - ix->datum_initium)
    {
        redde vacua;
    }
    redde _pars(ix->octeti, ix->datum_initium + initium - I,
        finis - initium);
}

/* DICT: operandi integri operatoris quaesiti (reales transiliuntur ut
 * ZEPHYRUM). Reddit numerum operandorum; ZEPHYRUM si abest */
interior i32
_dictum_quaerere (
    FusuraTabula  t,
             i32  quaesitus,
             s32* operandi)
{
    s32 acervus[OPERANDI_MAXIMI];
    i32 numerus  = ZEPHYRUM;
    i32 k        = ZEPHYRUM;

    dum (k < t.mensura)
    {
        i32 b = (i32)t.datum[k];
        s32 v = ZEPHYRUM;

        k++;
        si (b <= XXI)
        {
            si (b == XII)
            {
                si (k >= t.mensura)
                {
                    redde ZEPHYRUM;
                }
                b = 0x0C00u | (i32)t.datum[k];
                k++;
            }
            si (b == quaesitus)
            {
                memcpy(operandi, acervus,
                    (memoriae_index)numerus * magnitudo(s32));
                redde numerus;
            }
            numerus = ZEPHYRUM;
            perge;
        }
        si (b == XXVIII && t.mensura - k >= II)
        {
            v = _s16(t.datum + k);
            k += II;
        }
        alioquin si (b == XXIX && t.mensura - k >= IV)
        {
            v = (s32)_b32(t.datum + k);
            k += IV;
        }
        alioquin si (b == XXX)
        {
            /* realis: semioctetus F finit */
            dum (k < t.mensura)
            {
                i32 par = (i32)t.datum[k];

                k++;
                si ((par & 0x0Fu) == 0x0Fu || (par >> IV) == 0x0Fu)
                {
                    frange;
                }
            }
        }
        alioquin si (b >= XXXII && b <= 246u)
        {
            v = (s32)b - 139;
        }
        alioquin si (b >= 247u && b <= 254u && k < t.mensura)
        {
            v = b <= 250u
                ? ((s32)b - 247) * 256 + (s32)t.datum[k] + 108
                : -((s32)b - 251) * 256 - (s32)t.datum[k] - 108;
            k++;
        }
        alioquin
        {
            redde ZEPHYRUM;
        }
        si (numerus >= OPERANDI_MAXIMI)
        {
            redde ZEPHYRUM;
        }
        acervus[numerus] = v;
        numerus++;
    }
    redde ZEPHYRUM;
}

/* Subroutinae ex dicto quod Private nominat; index vacuus si nullae */
interior FusuraIndexCff
_propriae_ex_dicto (
    FusuraTabula cff,
    FusuraTabula dictum)
{
    FusuraIndexCff ix;
      FusuraTabula privatum;
               s32 operandi[OPERANDI_MAXIMI];
               i32 initium;
               i32 finis;

    memset(&ix, ZEPHYRUM, magnitudo(ix));
    si (   _dictum_quaerere(dictum, OPERATOR_PRIVATUM, operandi) != II
        || operandi[ZEPHYRUM] < ZEPHYRUM || operandi[I] < ZEPHYRUM)
    {
        redde ix;
    }
    initium   = (i32)operandi[I];
    privatum  = _pars(cff, initium, (i32)operandi[ZEPHYRUM]);
    si (   _dictum_quaerere(privatum, OPERATOR_PROPRIAE, operandi) != I
        || operandi[ZEPHYRUM] < ZEPHYRUM
        || (i32)operandi[ZEPHYRUM] > cff.mensura - initium
        || !_index_legere(cff, initium + (i32)operandi[ZEPHYRUM], &ix,
                &finis))
    {
        memset(&ix, ZEPHYRUM, magnitudo(ix));
    }
    redde ix;
}

interior b32
_cff_aperire (
    Fusura* f)
{
         FusuraCff* c = &f->cff;
    FusuraIndexCff  ix;
      FusuraTabula  dictum;
               s32  operandi[OPERANDI_MAXIMI];
               i32  locus;

    si (c->tabula.mensura < IV || c->tabula.datum[ZEPHYRUM] != I)
    {
        redde FALSUM;
    }
    /* nomina, dicta summa, chordae, subroutinae globales */
    si (   !_index_legere(c->tabula, (i32)c->tabula.datum[II], &ix,
                &locus)
        || !_index_legere(c->tabula, locus, &ix, &locus))
    {
        redde FALSUM;
    }
    dictum = fusura_index_res(&ix, ZEPHYRUM);
    si (   dictum.mensura == ZEPHYRUM
        || !_index_legere(c->tabula, locus, &ix, &locus)
        || !_index_legere(c->tabula, locus, &c->communes, &locus)
        || _dictum_quaerere(dictum, OPERATOR_LITTERAE, operandi) != I
        || operandi[ZEPHYRUM] <= ZEPHYRUM
        || !_index_legere(c->tabula, (i32)operandi[ZEPHYRUM],
                &c->litterae, &locus)
        || c->litterae.numerus < f->glyphae)
    {
        redde FALSUM;
    }
    c->cid = (b32)(_dictum_quaerere(dictum, OPERATOR_ROS, operandi)
        == III);
    si (!c->cid)
    {
        c->propriae = _propriae_ex_dicto(c->tabula, dictum);
        redde VERUM;
    }
    si (   _dictum_quaerere(dictum, OPERATOR_FDARRAY, operandi) != I
        || operandi[ZEPHYRUM] <= ZEPHYRUM
        || !_index_legere(c->tabula, (i32)operandi[ZEPHYRUM],
                &c->partes, &locus)
        || _dictum_quaerere(dictum, OPERATOR_FDSELECT, operandi) != I
        || operandi[ZEPHYRUM] <= ZEPHYRUM
        || (i32)operandi[ZEPHYRUM] >= c->tabula.mensura)
    {
        redde FALSUM;
    }
    c->electio = _pars(c->tabula, (i32)operandi[ZEPHYRUM],
        c->tabula.mensura - (i32)operandi[ZEPHYRUM]);
    redde VERUM;
}

/* pars fontis CID cui glypha pertinet; numerus partium si mala */
interior i32
_pars_glyphae (
    constans FusuraCff* c,
                   i32  glypha)
{
    FusuraTabula t = c->electio;
             i32 infima;
             i32 summa;

    si (t.mensura >= I && t.datum[ZEPHYRUM] == ZEPHYRUM)
    {
        redde glypha + I < t.mensura ? (i32)t.datum[glypha + I]
            : c->partes.numerus;
    }
    si (t.mensura < V || t.datum[ZEPHYRUM] != III)
    {
        redde c->partes.numerus;
    }
    infima  = ZEPHYRUM;
    summa   = _b16(t.datum + I);
    si (summa == ZEPHYRUM || summa > (t.mensura - V) / III)
    {
        redde c->partes.numerus;
    }
    /* grex ultimus cuius initium <= glypha */
    dum (summa - infima > I)
    {
        i32 media = (infima + summa) / II;

        si (_b16(t.datum + III + media * III) <= glypha)
        {
            infima = media;
        }
        alioquin
        {
            summa = media;
        }
    }
    redde (i32)t.datum[III + infima * III + II];
}

FusuraIndexCff
fusura_cff_propriae (
    constans Fusura* f,
                i32  glypha)
{
    si (!f->cff.cid)
    {
        redde f->cff.propriae;
    }
    redde _propriae_ex_dicto(f->cff.tabula,
        fusura_index_res(&f->cff.partes,
            _pars_glyphae(&f->cff, glypha)));
}


/* ==================================================
 * Aperire
 * ================================================== */

interior FusuraStatus
_tabulas_probare (
    Fusura* f,
       i32  ordo)
{
    FusuraTabula head = fusura_tabula(f, ordo, "head");
    FusuraTabula maxp = fusura_tabula(f, ordo, "maxp");
    FusuraTabula hhea = fusura_tabula(f, ordo, "hhea");
             i32 latus;

    f->hmtx        = fusura_tabula(f, ordo, "hmtx");
    f->loca        = fusura_tabula(f, ordo, "loca");
    f->glyf        = fusura_tabula(f, ordo, "glyf");
    f->cff.tabula  = fusura_tabula(f, ordo, "CFF ");
    si (!head.datum || !maxp.datum || !hhea.datum || !f->hmtx.datum)
    {
        redde FUSURA_TABULA_DEEST;
    }
    si (head.mensura < 54u || maxp.mensura < VI || hhea.mensura < XXXVI)
    {
        redde FUSURA_TABULA_MALA;
    }
    f->unitates     = _b16(head.datum + XVIII);
    f->loca_longa   = (b32)(_b16(head.datum + L) != ZEPHYRUM);
    f->glyphae      = _b16(maxp.datum + IV);
    f->ascensus     = _s16(hhea.datum + IV);
    f->descensus    = _s16(hhea.datum + VI);
    f->intervallum  = _s16(hhea.datum + VIII);
    f->metricae     = _b16(hhea.datum + XXXIV);
    si (   f->unitates < XVI || f->unitates > 16384u
        || f->glyphae == ZEPHYRUM || f->metricae == ZEPHYRUM
        || f->metricae > f->glyphae
        || f->hmtx.mensura < f->metricae * IV)
    {
        redde FUSURA_TABULA_MALA;
    }
    si (f->loca.datum && f->glyf.datum)
    {
        latus     = f->loca_longa ? IV : II;
        f->genus  = FUSURA_LINEAMENTA_GLYF;
        redde f->loca.mensura >= (f->glyphae + I) * latus ? FUSURA_BONA
            : FUSURA_TABULA_MALA;
    }
    si (f->cff.tabula.datum)
    {
        f->genus = FUSURA_LINEAMENTA_CFF;
        redde _cff_aperire(f) ? FUSURA_BONA : FUSURA_TABULA_MALA;
    }
    redde FUSURA_TABULA_DEEST;
}

FusuraStatus
fusura_aperire (
         Fusura* f,
    constans i8* octeti,
            i32  mensura,
            i32  ordo)
{
    FusuraStatus status;
             i32 initium;
             i32 signum;

    memset(f, ZEPHYRUM, magnitudo(*f));
    si (!octeti || mensura < DIRECTORII_CAPUT)
    {
        redde FUSURA_TRUNCATA;
    }
    f->plagula.datum    = octeti;
    f->plagula.mensura  = mensura;
    status              = FUSURA_TRUNCATA;
    si (_directorium(f->plagula, ordo, &initium))
    {
        signum = _b32(octeti + initium);
        si (   signum != SIGNUM_TRUETYPE && signum != SIGNUM_CFF
            && signum != SIGNUM_TRUE)
        {
            status = FUSURA_FORMA_IGNOTA;
        }
        alioquin
        {
            status = _tabulas_probare(f, ordo);
        }
        si (status == FUSURA_BONA && !_cmap_eligere(f, ordo))
        {
            status = FUSURA_CMAP_DEEST;
        }
    }
    si (status != FUSURA_BONA)
    {
        memset(f, ZEPHYRUM, magnitudo(*f));
    }
    redde status;
}

constans character*
fusura_status_nomen (
    FusuraStatus status)
{
    redde (i32)status < (i32)FUSURA_STATUS_NUMERUS ? CAUSAE[status]
        : "unknown font error";
}

s32
fusura_progressus (
    constans Fusura* f,
                i32  glypha)
{
    si (glypha >= f->glyphae)
    {
        redde ZEPHYRUM;
    }
    si (glypha >= f->metricae)
    {
        glypha = f->metricae - I;
    }
    redde (s32)_b16(f->hmtx.datum + glypha * IV);
}

s32
fusura_margo (
    constans Fusura* f,
                i32  glypha)
{
    i32 locus;

    si (glypha >= f->glyphae)
    {
        redde ZEPHYRUM;
    }
    locus = glypha < f->metricae ? glypha * IV + II
        : f->metricae * IV + (glypha - f->metricae) * II;
    redde locus + II <= f->hmtx.mensura ? _s16(f->hmtx.datum + locus)
        : ZEPHYRUM;
}
