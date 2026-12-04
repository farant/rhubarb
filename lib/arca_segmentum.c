/* arca_segmentum.c - textus planus segmenti (vide
 * include/arca_segmentum.h). Scriptor et mensor EUNDEM cursum
 * sequuntur (receptaculum sine aedificatore solum numerat), ergo
 * mensura a scriptura discrepare nequit. */
#include "arca_segmentum.h"
#include "chorda_aedificator.h"

#include <string.h>

#define HEX              "0123456789abcdef"
#define SIGILLUM_SIGNA   LXIV
#define NUMERUS_SIGNA    XIX        /* s64 maximum: XIX signa */


/* ==================================================
 * scriptura
 * ================================================== */

/* receptaculum: aedificator NIHIL = solum numerare */
nomen structura {
    ChordaAedificator* aedificator;
                  i32  octeti;
} Receptaculum;

interior vacuum
_signum (
    Receptaculum* r,
       character  c)
{
    si (r->aedificator)
    {
        chorda_aedificator_appendere_character(r->aedificator, c);
    }
    r->octeti++;
}

interior vacuum
_litterae (
          Receptaculum* r,
    constans character* litterae)
{
    dum (*litterae)
    {
        _signum(r, *litterae++);
    }
}

/* chorda cum virgulis et evasione legis unius */
interior vacuum
_chordam (
    Receptaculum* r,
          chorda  c)
{
    i32 k;

    _signum(r, '"');
    per (k = ZEPHYRUM; k < (i32)c.mensura; k++)
    {
        i8 o = c.datum[k];

        si (o == '"' || o == '\\')
        {
            _signum(r, '\\');
            _signum(r, (character)o);
        }
        alioquin si (o < 0x20 || o == 0x7f)
        {
            _litterae(r, "\\u00");
            _signum(r, HEX[(o >> IV) & 0x0f]);
            _signum(r, HEX[o & 0x0f]);
        }
        alioquin
        {
            _signum(r, (character)o);
        }
    }
    _signum(r, '"');
}

/* numerus non negativus ut chorda decimalis cum virgulis */
interior vacuum
_numerum (
    Receptaculum* r,
             i64  valor)
{
    character signa[XXIV];
          i32 n = ZEPHYRUM;

    fac
    {
        signa[n++]  = (character)('0' + (integer)(valor % X));
        valor       /= X;
    }
    dum (valor > ZEPHYRUM);
    _signum(r, '"');
    dum (n > ZEPHYRUM)
    {
        _signum(r, signa[--n]);
    }
    _signum(r, '"');
}

interior vacuum
_actum_scribere (
             Receptaculum* r,
    constans VolumenActum* a)
{
    _litterae(r, "{\"seq\":");
    _numerum(r, (i64)a->seq);
    _litterae(r, ",\"momentum\":");
    _chordam(r, a->momentum);
    _litterae(r, ",\"genus\":");
    _chordam(r, a->genus);
    _litterae(r, ",\"datum\":");
    _chordam(r, a->datum);
    _litterae(r, ",\"hora\":");
    _numerum(r, (i64)a->identitas.hora);
    _litterae(r, ",\"machina\":");
    _chordam(r, a->identitas.machina);
    _litterae(r, ",\"replica\":");
    _chordam(r, a->identitas.replica);
    _litterae(r, ",\"basis_hora\":");
    _numerum(r, (i64)(a->basis.hora > ZEPHYRUM ? a->basis.hora
                                               : ZEPHYRUM));
    _litterae(r, ",\"basis_machina\":");
    _chordam(r, a->basis.machina);
    _litterae(r, ",\"basis_replica\":");
    _chordam(r, a->basis.replica);
    _litterae(r, ",\"seq_originis\":");
    _numerum(r, (i64)(a->seq_originis > ZEPHYRUM ? a->seq_originis
                                                 : ZEPHYRUM));
    _litterae(r, "}\n");
}

interior b32
_sigillum_bonum (
    chorda s)
{
    i32 k;

    si (!s.datum || s.mensura != SIGILLUM_SIGNA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < SIGILLUM_SIGNA; k++)
    {
        i8 o = s.datum[k];

        si (!((o >= '0' && o <= '9') || (o >= 'a' && o <= 'f')))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

i32
arca_segmentum_actum_metiri (
    constans VolumenActum* actum)
{
    Receptaculum r;

    si (!actum)
    {
        redde ZEPHYRUM;
    }
    r.aedificator  = NIHIL;
    r.octeti       = ZEPHYRUM;
    _actum_scribere(&r, actum);
    redde r.octeti;
}

chorda
arca_segmentum_scribere (
    constans ArcaSegmentiCaput* caput,
                  constans Xar* acta,
                  constans Xar* massae,
                       Piscina* piscina)
{
    Receptaculum r;
          chorda vacua;
             i32 actorum   = acta ? xar_numerus(acta) : ZEPHYRUM;
             i32 massarum  = massae ? xar_numerus(massae) : ZEPHYRUM;
             i32 k;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    si (   !caput || !piscina || caput->k < I || caput->ab < I
        || caput->ad < caput->ab - I
        || caput->ad - caput->ab + I != (s64)actorum
        || actorum > ARCA_SEGMENTI_ACTA_MAXIMA
        || caput->massae_ab < ZEPHYRUM
        || caput->massae_ad < caput->massae_ab
        || !caput->replica.datum || caput->replica.mensura < I
        || !caput->incarnatio.datum || caput->incarnatio.mensura < I)
    {
        redde vacua;
    }
    per (k = ZEPHYRUM; k < actorum; k++)
    {
        constans VolumenActum* a =
            (constans VolumenActum*)xar_obtinere(acta, k);

        si (   a->seq            != caput->ab + (s64)k
            || a->identitas.hora <= ZEPHYRUM || a->genus.mensura < I)
        {
            redde vacua;
        }
    }
    per (k = ZEPHYRUM; k < massarum; k++)
    {
        si (!_sigillum_bonum(((constans ArcaMassaNota*)xar_obtinere(
                massae, k))->sigillum))
        {
            redde vacua;
        }
    }
    r.aedificator  = chorda_aedificator_creare(piscina, MXXIV);
    r.octeti       = ZEPHYRUM;
    si (!r.aedificator)
    {
        redde vacua;
    }
    _litterae(&r,
        "{\"arca\":\"segmentum\",\"forma\":\"1\",\"replica\":");
    _chordam(&r, caput->replica);
    _litterae(&r, ",\"incarnatio\":");
    _chordam(&r, caput->incarnatio);
    _litterae(&r, ",\"k\":");
    _numerum(&r, (i64)caput->k);
    _litterae(&r, ",\"ab\":");
    _numerum(&r, (i64)caput->ab);
    _litterae(&r, ",\"ad\":");
    _numerum(&r, (i64)caput->ad);
    _litterae(&r, ",\"massae_ab\":");
    _numerum(&r, (i64)caput->massae_ab);
    _litterae(&r, ",\"massae_ad\":");
    _numerum(&r, (i64)caput->massae_ad);
    _litterae(&r, "}\n");
    per (k = ZEPHYRUM; k < actorum; k++)
    {
        _actum_scribere(&r, (constans VolumenActum*)xar_obtinere(acta,
            k));
    }
    _litterae(&r, "{\"massae\":[");
    per (k = ZEPHYRUM; k < massarum; k++)
    {
        constans ArcaMassaNota* m =
            (constans ArcaMassaNota*)xar_obtinere(massae, k);

        si (k > ZEPHYRUM)
        {
            _signum(&r, ',');
        }
        _litterae(&r, "{\"sigillum\":");
        _chordam(&r, m->sigillum);
        _litterae(&r, ",\"mensura\":");
        _numerum(&r, m->mensura);
        _signum(&r, '}');
    }
    _litterae(&r, "]}\n");
    redde chorda_aedificator_finire(r.aedificator);
}


/* ==================================================
 * lectio stricta
 * ================================================== */

nomen structura {
    constans i8* datum;
            i32  mensura;
            i32  locus;
        Piscina* piscina;
} Cursor;

interior b32
_expectare (
                Cursor* c,
    constans character* litterae)
{
    i32 n = (i32)strlen(litterae);

    si (   c->mensura - c->locus < n
        || memcmp(c->datum + c->locus, litterae, (size_t)n) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    c->locus += n;
    redde VERUM;
}

interior b32
_incipit (
          constans Cursor* c,
       constans character* litterae)
{
    i32 n = (i32)strlen(litterae);

    redde c->mensura - c->locus >= n
        && memcmp(c->datum + c->locus, litterae, (size_t)n) == ZEPHYRUM;
}

interior s32
_hex_valor (
    i8 o)
{
    si (o >= '0' && o <= '9')
    {
        redde (s32)(o - '0');
    }
    si (o >= 'a' && o <= 'f')
    {
        redde (s32)(o - 'a') + X;
    }
    redde -I;
}

/* chorda cum virgulis; evasiones solae legis scriptoris */
interior b32
_chordam_legere (
    Cursor* c,
    chorda* exitus)
{
    i32  initium;
    i32  finis;
    i32  k;
    i32  n = ZEPHYRUM;
     i8* capsa;

    si (c->locus >= c->mensura || c->datum[c->locus] != '"')
    {
        redde FALSUM;
    }
    c->locus++;
    initium = c->locus;
    /* transitus I: finem invenire et formam probare */
    finis = initium;
    dum (finis < c->mensura && c->datum[finis] != '"')
    {
        i8 o = c->datum[finis];

        si (o < 0x20 || o == 0x7f)
        {
            redde FALSUM;
        }
        si (o == '\\')
        {
            si (finis + I >= c->mensura)
            {
                redde FALSUM;
            }
            si (   c->datum[finis + I] == '"'
                || c->datum[finis + I] == '\\')
            {
                finis += II;
            }
            alioquin
            {
                s32 a;
                s32 b;
                s32 v;

                si (   finis + VI > c->mensura
                    || c->datum[finis + I]   != 'u'
                    || c->datum[finis + II]  != '0'
                    || c->datum[finis + III] != '0')
                {
                    redde FALSUM;
                }
                a = _hex_valor(c->datum[finis + IV]);
                b = _hex_valor(c->datum[finis + V]);
                v = a * XVI + b;
                /* solum octeti quos scriptor evadit */
                si (   a < ZEPHYRUM || b < ZEPHYRUM
                    || !(v < 0x20 || v == 0x7f))
                {
                    redde FALSUM;
                }
                finis += VI;
            }
        }
        alioquin
        {
            finis++;
        }
    }
    si (finis >= c->mensura)
    {
        redde FALSUM;
    }
    capsa = (i8*)piscina_allocare(c->piscina,
        (memoriae_index)(finis - initium + I));
    si (!capsa)
    {
        redde FALSUM;
    }
    /* transitus II: octetos reddere */
    k = initium;
    dum (k < finis)
    {
        i8 o = c->datum[k];

        si (o != '\\')
        {
            capsa[n++] = o;
            k++;
        }
        alioquin si (c->datum[k + I] == 'u')
        {
            capsa[n++] = (i8)(_hex_valor(c->datum[k + IV]) * XVI
                + _hex_valor(c->datum[k + V]));
            k += VI;
        }
        alioquin
        {
            capsa[n++]  = c->datum[k + I];
            k           += II;
        }
    }
    exitus->datum    = capsa;
    exitus->mensura  = n;
    c->locus         = finis + I;
    redde VERUM;
}

/* "numerus" decimalis sine signo et sine zephyro praevio, <= s64
 * maximum */
interior b32
_numerum_legere (
    Cursor* c,
       i64* exitus)
{
    i64 v = ZEPHYRUM;
    i32 n = ZEPHYRUM;

    si (c->locus >= c->mensura || c->datum[c->locus] != '"')
    {
        redde FALSUM;
    }
    c->locus++;
    dum (   c->locus < c->mensura && c->datum[c->locus] >= '0'
         && c->datum[c->locus] <= '9')
    {
        i32 d = (i32)(c->datum[c->locus] - '0');

        si (   n >= NUMERUS_SIGNA
            || (n == I && v == ZEPHYRUM))
        {
            redde FALSUM;
        }
        v = v * X + (i64)d;
        n++;
        c->locus++;
    }
    si (   n                  == ZEPHYRUM || c->locus >= c->mensura
        || c->datum[c->locus] != '"'
        || v > (i64)0x7fffffffffffffffUL)
    {
        redde FALSUM;
    }
    c->locus++;
    *exitus = v;
    redde VERUM;
}

interior b32
_campum_numeri (
                Cursor* c,
    constans character* clavis,
                   i64* exitus)
{
    redde _expectare(c, clavis) && _numerum_legere(c, exitus);
}

interior b32
_campum_chordae (
                Cursor* c,
    constans character* clavis,
                chorda* exitus)
{
    redde _expectare(c, clavis) && _chordam_legere(c, exitus);
}

interior b32
_actum_legere (
          Cursor* c,
    VolumenActum* a)
{
    i64 seq;
    i64 hora;
    i64 basis_hora;
    i64 seq_originis;

    memset(a, ZEPHYRUM, magnitudo(*a));
    si (   !_campum_numeri(c, "{\"seq\":", &seq)
        || !_campum_chordae(c, ",\"momentum\":", &a->momentum)
        || !_campum_chordae(c, ",\"genus\":", &a->genus)
        || !_campum_chordae(c, ",\"datum\":", &a->datum)
        || !_campum_numeri(c, ",\"hora\":", &hora)
        || !_campum_chordae(c, ",\"machina\":", &a->identitas.machina)
        || !_campum_chordae(c, ",\"replica\":", &a->identitas.replica)
        || !_campum_numeri(c, ",\"basis_hora\":", &basis_hora)
        || !_campum_chordae(c, ",\"basis_machina\":", &a->basis.machina)
        || !_campum_chordae(c, ",\"basis_replica\":", &a->basis.replica)
        || !_campum_numeri(c, ",\"seq_originis\":", &seq_originis)
        || !_expectare(c, "}\n")
        || hora == ZEPHYRUM || a->genus.mensura < I)
    {
        redde FALSUM;
    }
    a->seq             = (s64)seq;
    a->identitas.hora  = (s64)hora;
    a->basis.hora      = (s64)basis_hora;
    a->seq_originis    = (s64)seq_originis;
    redde VERUM;
}

b32
arca_segmentum_legere (
               chorda   textus,
    ArcaSegmentiCaput*  caput,
                  Xar** acta,
                  Xar** massae,
              Piscina*  piscina)
{
    Cursor c;
       i64 k;
       i64 ab;
       i64 ad;
       i64 massae_ab;
       i64 massae_ad;
       i64 proximum;

    si (!caput || !acta || !massae || !piscina || !textus.datum)
    {
        redde FALSUM;
    }
    c.datum    = textus.datum;
    c.mensura  = (i32)textus.mensura;
    c.locus    = ZEPHYRUM;
    c.piscina  = piscina;
    si (   !_campum_chordae(&c,
               "{\"arca\":\"segmentum\",\"forma\":\"1\",\"replica\":",
               &caput->replica)
        || !_campum_chordae(&c, ",\"incarnatio\":", &caput->incarnatio)
        || !_campum_numeri(&c, ",\"k\":", &k)
        || !_campum_numeri(&c, ",\"ab\":", &ab)
        || !_campum_numeri(&c, ",\"ad\":", &ad)
        || !_campum_numeri(&c, ",\"massae_ab\":", &massae_ab)
        || !_campum_numeri(&c, ",\"massae_ad\":", &massae_ad)
        || !_expectare(&c, "}\n")
        || k < I || k > (i64)0xffffffffUL || ab < I || ad + I < ab
        || ad - ab + I > (i64)ARCA_SEGMENTI_ACTA_MAXIMA
        || massae_ad < massae_ab
        || caput->replica.mensura < I || caput->incarnatio.mensura < I)
    {
        redde FALSUM;
    }
    caput->k = (i32)k;
    caput->ab = (s64)ab;
    caput->ad = (s64)ad;
    caput->massae_ab = (s64)massae_ab;
    caput->massae_ad = (s64)massae_ad;
    *acta = xar_creare(piscina, (i32)magnitudo(VolumenActum));
    *massae = xar_creare(piscina, (i32)magnitudo(ArcaMassaNota));
    si (!*acta || !*massae)
    {
        redde FALSUM;
    }
    proximum = ab;
    dum (_incipit(&c, "{\"seq\":"))
    {
        VolumenActum* a;

        si (proximum > ad)
        {
            redde FALSUM;
        }
        a = (VolumenActum*)xar_addere(*acta);
        si (!a || !_actum_legere(&c, a) || a->seq != (s64)proximum)
        {
            redde FALSUM;
        }
        proximum++;
    }
    si (proximum != ad + I || !_expectare(&c, "{\"massae\":["))
    {
        redde FALSUM;
    }
    dum (_incipit(&c, "{\"sigillum\":"))
    {
        ArcaMassaNota* m = (ArcaMassaNota*)xar_addere(*massae);

        si (   !m
            || !_campum_chordae(&c, "{\"sigillum\":", &m->sigillum)
            || !_sigillum_bonum(m->sigillum)
            || !_campum_numeri(&c, ",\"mensura\":", &m->mensura)
            || !_expectare(&c, "}"))
        {
            redde FALSUM;
        }
        si (_incipit(&c, ","))
        {
            c.locus++;
            si (!_incipit(&c, "{\"sigillum\":"))
            {
                redde FALSUM;
            }
        }
    }
    redde _expectare(&c, "]}\n") && c.locus == c.mensura;
}
