/* runae_linea.c - vide runae_linea.h. Regulae ordine normae scriptae
 * sunt et numeris suis (LBn) nominantur. */

#include "runae_linea.h"
#include "runae_linea_tabulae.h"
#include "utf8.h"
#include <string.h>

/* numerus currens (LB25 cum exemplo VII normae, ut probatio Unicode) */
#define NUMERUS_NULLUS   ZEPHYRUM
#define NUMERUS_CURRIT   I
#define NUMERUS_CLAUSUS  II        /* post CL aut CP */

nomen structura {
    i32 prior;        /* classis post LB9 et LB10 */
    i32 ante;         /* prior spatiis neglectis */
    i32 penultima;    /* ante priorem */
    b32 iunctor;      /* runa proxime praecedens ZWJ est (LB8a) */
    b32 citatio;      /* citatio initialis aperta (LB15a) */
    i32 numerus;
    i32 regiones;     /* RI contigui */
} Status;

interior i32
_classis (
                   s32 runa,
    RunaeLineaPolitica politica)
{
    i32 c;

    si (runa < ZEPHYRUM || runa > 0x10FFFF)
    {
        redde LINEA_AL;
    }
    c = (i32)RUNAE_LINEA_SECUNDUS[
        RUNAE_LINEA_PRIMUS[(i32)runa >> VIII]][(i32)runa & 0xFFu];
    si (c == LINEA_CJ)
    {
        redde politica == RUNAE_LINEA_LAXA ? LINEA_ID : LINEA_NS;
    }
    redde c;
}

interior b32
_combinat (
    i32 c)
{
    redde c == LINEA_CM || c == LINEA_ZWJ;
}

interior b32
_durum (
    i32 c)
{
    redde c == LINEA_BK || c == LINEA_CR || c == LINEA_LF
        || c == LINEA_NL;
}

interior b32
_littera (
    i32 c)
{
    redde c == LINEA_AL || c == LINEA_HL || c == LINEA_CIRCULUS;
}

interior b32
_citatio (
    i32 c)
{
    redde c == LINEA_QU || c == LINEA_QU_INITIALIS
        || c == LINEA_QU_FINALIS;
}

interior b32
_aperit (
    i32 c)
{
    redde c == LINEA_OP || c == LINEA_OP_LATA;
}

interior b32
_claudit (
    i32 c)
{
    redde c == LINEA_CL || c == LINEA_CP || c == LINEA_CP_LATA;
}

interior b32
_ideographica (
    i32 c)
{
    redde c == LINEA_ID || c == LINEA_ID_FUTURA || c == LINEA_EB
        || c == LINEA_EM;
}

interior b32
_hangul (
    i32 c)
{
    redde c == LINEA_JL || c == LINEA_JV || c == LINEA_JT
        || c == LINEA_H2 || c == LINEA_H3;
}

interior b32
_aksara (
    i32 c)
{
    redde c == LINEA_AK || c == LINEA_CIRCULUS || c == LINEA_AS;
}

/* classis unitatis sequentis (signa componentia transiliuntur) */
interior i32
_sequens (
              constans i8* q,
              constans i8* finis,
       RunaeLineaPolitica  politica,
                      b32  post_basim)
{
    dum (q < finis)
    {
        i32 c = _classis(utf8_decodere(&q, finis), politica);

        si (!_combinat(c))
        {
            redde c;
        }
        si (!post_basim)
        {
            redde LINEA_AL;      /* LB10 */
        }
    }
    redde LINEA_NULLA;
}

/* LB15b: quid citationem finalem sequi possit */
interior b32
_finit_citationem (
    i32 c)
{
    redde c == LINEA_NULLA || c == LINEA_SP || c == LINEA_GL
        || c == LINEA_WJ || _claudit(c) || _citatio(c)
        || c == LINEA_EX || c == LINEA_IS || c == LINEA_SY
        || _durum(c) || c == LINEA_ZW;
}

/* LB18 et ante: regulae quae spatia vident. Reddit -I si nulla */
interior s32
_ante_spatia (
    constans Status* s,
                i32  c,
                i32  sequens)
{
    i32 p = s->prior;

    si (   p == LINEA_BK || p == LINEA_LF || p == LINEA_NL
        || (p == LINEA_CR && c != LINEA_LF))
    {
        redde RUNAE_LINEA_DEBET;                         /* LB4, LB5 */
    }
    si (_durum(c) || c == LINEA_SP || c == LINEA_ZW)
    {
        redde RUNAE_LINEA_NON;                           /* LB6, LB7 */
    }
    si (s->ante == LINEA_ZW)
    {
        redde RUNAE_LINEA_LICET;                         /* LB8 */
    }
    si (   s->iunctor                                    /* LB8a */
        || c == LINEA_WJ || p == LINEA_WJ                /* LB11 */
        || p == LINEA_GL                                 /* LB12 */
        || (c == LINEA_GL && p != LINEA_SP && p != LINEA_BA
            && p != LINEA_HY)                            /* LB12a */
        || _claudit(c) || c == LINEA_EX || c == LINEA_IS
        || c == LINEA_SY                                 /* LB13 */
        || _aperit(s->ante)                              /* LB14 */
        || s->citatio                                    /* LB15a */
        || (c == LINEA_QU_FINALIS
            && _finit_citationem(sequens))               /* LB15b */
        || (_claudit(s->ante) && c == LINEA_NS)          /* LB16 */
        || (s->ante == LINEA_B2 && c == LINEA_B2))       /* LB17 */
    {
        redde RUNAE_LINEA_NON;
    }
    redde p == LINEA_SP ? (s32)RUNAE_LINEA_LICET : -I;   /* LB18 */
}

/* LB25 */
interior b32
_in_numero (
    constans Status* s,
                i32  c,
                i32  sequens)
{
    i32 p = s->prior;

    si (s->numerus == NUMERUS_CURRIT && (c == LINEA_NU || c == LINEA_SY
        || c == LINEA_IS || _claudit(c)))
    {
        redde VERUM;
    }
    si (   s->numerus != NUMERUS_NULLUS
        && (c == LINEA_POST || c == LINEA_PR))
    {
        redde VERUM;
    }
    si (   (p == LINEA_POST || p == LINEA_PR) && (c == LINEA_NU
        || ((_aperit(c) || c == LINEA_HY) && sequens == LINEA_NU)))
    {
        redde VERUM;
    }
    redde (_aperit(p) || p == LINEA_HY) && c == LINEA_NU;
}

/* LB28a: scripturae Brahmicae */
interior b32
_in_aksara (
    constans Status* s,
                i32  c,
                i32  sequens)
{
    i32 p = s->prior;

    redde (p == LINEA_AP && _aksara(c))
        || (_aksara(p) && (c == LINEA_VF || c == LINEA_VI))
        || (_aksara(s->penultima) && p == LINEA_VI
            && (c == LINEA_AK || c == LINEA_CIRCULUS))
        || (_aksara(p) && _aksara(c) && sequens == LINEA_VF);
}

/* LB19 - LB30b; nullum spatium inter prior et c */
interior b32
_cohaerent (
    constans Status* s,
                i32  c,
                i32  sequens)
{
    i32 p = s->prior;

    si (_citatio(c) || _citatio(p))
    {
        redde VERUM;                                     /* LB19 */
    }
    si (c == LINEA_CB || p == LINEA_CB)
    {
        redde FALSUM;                                    /* LB20 */
    }
    redde c == LINEA_BA || c == LINEA_HY || c == LINEA_NS
        || p == LINEA_BB                                 /* LB21 */
        || (s->penultima == LINEA_HL && (p == LINEA_HY
            || p == LINEA_BA))                           /* LB21a */
        || (p == LINEA_SY && c == LINEA_HL)              /* LB21b */
        || c == LINEA_IN                                 /* LB22 */
        || (_littera(p) && c == LINEA_NU)
        || (p == LINEA_NU && _littera(c))                /* LB23 */
        || (p == LINEA_PR && _ideographica(c))
        || (_ideographica(p) && c == LINEA_POST)           /* LB23a */
        || ((p == LINEA_PR || p == LINEA_POST) && _littera(c))
        || (_littera(p) && (c == LINEA_PR || c == LINEA_POST))
                                                         /* LB24 */
        || _in_numero(s, c, sequens)                     /* LB25 */
        || (p == LINEA_JL && _hangul(c) && c != LINEA_JT)
        || ((p == LINEA_JV || p == LINEA_H2)
            && (c == LINEA_JV || c == LINEA_JT))
        || ((p == LINEA_JT || p == LINEA_H3) && c == LINEA_JT)
                                                         /* LB26 */
        || (_hangul(p) && c == LINEA_POST)
        || (p == LINEA_PR && _hangul(c))                 /* LB27 */
        || (_littera(p) && _littera(c))                  /* LB28 */
        || _in_aksara(s, c, sequens)                     /* LB28a */
        || (p == LINEA_IS && _littera(c))                /* LB29 */
        || ((_littera(p) || p == LINEA_NU) && c == LINEA_OP)
        || (p == LINEA_CP && (_littera(c) || c == LINEA_NU))
                                                         /* LB30 */
        || (p == LINEA_RI && c == LINEA_RI && (s->regiones & I))
                                                         /* LB30a */
        || ((p == LINEA_EB || p == LINEA_ID_FUTURA)
            && c == LINEA_EM);                           /* LB30b */
}

interior vacuum
_promovere (
    Status* s,
       i32  c)
{
    b32 initialis = c == LINEA_QU_INITIALIS && (s->prior == LINEA_NULLA
        || _durum(s->prior) || _aperit(s->prior) || _citatio(s->prior)
        || s->prior == LINEA_GL || s->prior == LINEA_SP
        || s->prior == LINEA_ZW);

    si (c == LINEA_NU)
    {
        s->numerus = NUMERUS_CURRIT;
    }
    alioquin si (s->numerus == NUMERUS_CURRIT && _claudit(c))
    {
        s->numerus = NUMERUS_CLAUSUS;
    }
    alioquin si (   s->numerus != NUMERUS_CURRIT || (c != LINEA_SY
                 && c != LINEA_IS))
    {
        s->numerus = NUMERUS_NULLUS;
    }
    s->regiones = c == LINEA_RI ? s->regiones + I : ZEPHYRUM;
    si (c != LINEA_SP)
    {
        s->ante     = c;
        s->citatio  = initialis;
    }
    s->penultima  = s->prior;
    s->prior      = c;
}

vacuum
runae_linea_rupturae (
           constans i8* textus,
                   i32  mensura,
    RunaeLineaPolitica  politica,
                    i8* rupturae)
{
    constans i8* q      = textus;
    constans i8* finis  = textus + mensura;
         Status  s;

    memset(rupturae, RUNAE_LINEA_NON, (memoriae_index)mensura);
    memset(&s, ZEPHYRUM, magnitudo(s));
    s.prior      = LINEA_NULLA;
    s.ante       = LINEA_NULLA;
    s.penultima  = LINEA_NULLA;
    dum (q < finis)
    {
        memoriae_index locus = (memoriae_index)(q - textus);
                   i32 c     = _classis(utf8_decodere(&q, finis),
                       politica);
                   b32 iunctor = c == LINEA_ZWJ;
                   i32 sequens;
                   s32 r;

        si (_combinat(c))
        {
            si (   s.prior != LINEA_NULLA && s.prior != LINEA_SP
                && s.prior != LINEA_ZW && !_durum(s.prior))
            {
                s.iunctor = iunctor;                     /* LB9 */
                perge;
            }
            c = LINEA_AL;                                /* LB10 */
        }
        sequens = _sequens(q, finis, politica, !_durum(c)
            && c != LINEA_SP && c != LINEA_ZW);
        si (s.prior != LINEA_NULLA)
        {
            r = _ante_spatia(&s, c, sequens);
            si (r < ZEPHYRUM)
            {
                r = _cohaerent(&s, c, sequens)
                    ? RUNAE_LINEA_NON : RUNAE_LINEA_LICET;
            }
            rupturae[locus] = (i8)r;
        }
        _promovere(&s, c);
        s.iunctor = iunctor;
    }
}
