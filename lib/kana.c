/* kana.c - vide kana.h */

#include "kana.h"
#include "utf8.h"
#include <string.h>

#define HIRAGANA_PRIMA  0x3041
#define KATAKANA_PRIMA  0x30A1
#define SYLLABARUM      86u       /* ぁ .. ゖ */
#define GEMINATIO       34u       /* っ */

hic_manens constans character SONI[SYLLABARUM][IV] = {
    "a", "a", "i", "i", "u", "u", "e", "e", "o", "o", "ka", "ga", "ki",
    "gi", "ku", "gu", "ke", "ge", "ko", "go", "sa", "za", "shi", "ji",
    "su", "zu", "se", "ze", "so", "zo", "ta", "da", "chi", "ji", "",
    "tsu", "zu", "te", "de", "to", "do", "na", "ni", "nu", "ne", "no",
    "ha", "ba", "pa", "hi", "bi", "pi", "fu", "bu", "pu", "he", "be",
    "pe", "ho", "bo", "po", "ma", "mi", "mu", "me", "mo", "ya", "ya",
    "yu", "yu", "yo", "yo", "ra", "ri", "ru", "re", "ro", "wa", "wa",
    "i", "e", "o", "n", "vu", "ka", "ke"
};

/* littera ad @locus: numerus in syllabario, aut -I */
interior s32
_littera (
    chorda  textus,
       i32  locus,
       i32* scriptura,
       i32* mensura)
{
    constans i8* q      = textus.datum + locus;
    constans i8* finis  = textus.datum + textus.mensura;
            s32  runa;

    si (locus >= textus.mensura)
    {
        redde -I;
    }
    runa      = utf8_decodere(&q, finis);
    *mensura  = (i32)(q - textus.datum) - locus;
    si (runa == 0x30FC)
    {
        *scriptura = I;
        redde (s32)KANA_PRODUCTIO;
    }
    *scriptura  = runa >= KATAKANA_PRIMA ? I : ZEPHYRUM;
    runa        -= *scriptura ? KATAKANA_PRIMA : HIRAGANA_PRIMA;
    redde runa >= ZEPHYRUM && runa < (s32)SYLLABARUM ? runa : -I;
}

/* parva quae cum priore coit: I .. V vocales, VI .. VIII ya yu yo,
 * IX wa; ZEPHYRUM si nulla */
interior i32
_parva (
    s32 littera)
{
    commutatio (littera)
    {
        casus 0:  redde I;
        casus 2:  redde II;
        casus 4:  redde III;
        casus 6:  redde IV;
        casus 8:  redde V;
        casus 66: redde VI;
        casus 68: redde VII;
        casus 70: redde VIII;
        casus 77: redde IX;
        ordinarius: redde ZEPHYRUM;
    }
}

/* sonus coniunctus; FALSUM si litterae non coeunt (ergo separatae) */
interior b32
_coniungere (
          s32  littera,
          i32  parva,
    character* sonus)
{
    hic_manens constans character  VOCALES[] = "aiueoauoa";
               constans character* s = SONI[littera];
                              i32  n = (i32)strlen(s);
                        character  v = n > ZEPHYRUM ? s[n - I] : '\0';
                        character  ultima;
                              i32  k = ZEPHYRUM;

    /* parva ipsa non coit; ん nec っ quoque */
    si (   n     == ZEPHYRUM || _parva(littera) != ZEPHYRUM || v == 'n'
        || parva == ZEPHYRUM)
    {
        redde FALSUM;
    }
    ultima = VOCALES[parva - I];
    si (n == I)
    {
        /* solum ウィ ウェ ウォ, イェ */
        si (v == 'u' && parva <= V && ultima != 'u')
        {
            sonus[k++] = 'w';
        }
        alioquin si (v == 'i' && ultima == 'e')
        {
            sonus[k++] = 'y';
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    alioquin
    {
        si (ultima == v && parva <= V)
        {
            redde FALSUM;          /* かぁ: vocalis producta */
        }
        memcpy(sonus, s, n - I);
        k = n - I;
        si (parva >= VI && parva <= VIII)
        {
            /* series i, et テュ デュ フュ ヴュ */
            si (v != 'i' && !(parva == VII && (v == 'u' || v == 'e')))
            {
                redde FALSUM;
            }
            /* sha, cha, ja: sine y */
            si (sonus[k - I] != 'h' && sonus[k - I] != 'j')
            {
                sonus[k++] = 'y';
            }
            alioquin si (n == II && sonus[ZEPHYRUM] == 'h')
            {
                sonus[k++] = 'y';        /* ひゃ: hya */
            }
        }
        alioquin si (   n == II && v == 'u' && (sonus[ZEPHYRUM] == 'k'
                     || sonus[ZEPHYRUM] == 'g'))
        {
            sonus[k++] = 'w';            /* クァ, グァ */
        }
        alioquin si (   parva == IX || (v != 'u' && v != 'e' && v != 'o'
                     && !(v == 'i' && ultima == 'e')))
        {
            redde FALSUM;
        }
    }
    sonus[k++]  = ultima;
    sonus[k]    = '\0';
    redde VERUM;
}

/* littera sine punctis; *notae signum puncti aut ZEPHYRUM */
interior i32
_nudare (
    i32  littera,
    i32* notae)
{
    *notae = ZEPHYRUM;
    si (littera >= X && littera <= 33u && (littera & I))
    {
        *notae = KANA_PUNCTA;
        redde littera - I;
    }
    si (littera == 36u || littera == 38u || littera == 40u)
    {
        *notae = KANA_PUNCTA;
        redde littera - I;
    }
    si (littera >= 46u && littera <= 60u && (littera - 46u) % III)
    {
        *notae = (littera - 46u) % III == I ? KANA_PUNCTA
            : KANA_CIRCULUS;
        redde littera - (littera - 46u) % III;
    }
    si (littera == 83u)
    {
        *notae = KANA_PUNCTA;            /* ゔ */
        redde V;
    }
    redde littera;
}

interior b32
_scitum (
    constans KanaScita* scita,
                   i32  signum)
{
    redde !scita || kana_scita(scita, signum);
}

interior vacuum
_signum_addere (
            KanaUnitas* u,
    constans KanaScita* scita,
                   i32  signum)
{
    u->signa[u->signorum++] = signum;
    si (u->ignotum < ZEPHYRUM && !_scitum(scita, signum))
    {
        u->ignotum = (s32)signum;
    }
}

/* littera ultima ante @locus eiusque vocalis; '\0' si nulla aut
 * ignota */
interior character
_vocalis_prior (
                chorda  textus,
                   i32  locus,
    constans KanaScita* scita)
{
    dum (locus > ZEPHYRUM)
    {
        constans character* sonus;
                       i32  scriptura;
                       i32  mensura;
                       i32  notae;
                       i32  nuda;
                       s32  littera;

        locus--;
        si (utf8_est_continuatio(textus.datum[locus]))
        {
            perge;
        }
        littera = _littera(textus, locus, &scriptura, &mensura);
        si (littera < ZEPHYRUM)
        {
            redde '\0';
        }
        si (littera == (s32)KANA_PRODUCTIO)
        {
            perge;
        }
        nuda   = _nudare((i32)littera, &notae);
        sonus  = SONI[littera];
        si (   *sonus == '\0' || strcmp(sonus, "n") == ZEPHYRUM
            || !_scitum(scita, scriptura * KANA_PER_SCRIPTURAM + nuda)
            || (notae && !_scitum(scita, scriptura
                * KANA_PER_SCRIPTURAM + notae)))
        {
            redde '\0';
        }
        redde sonus[strlen(sonus) - I];
    }
    redde '\0';
}

b32
kana_unitas (
                chorda  textus,
                   i32  locus,
    constans KanaScita* scita,
            KanaUnitas* u)
{
    character coniunctus[KANA_SONUS_MAXIMUS];
          i32 scriptura;
          i32 altera;
          i32 mensura;
          i32 sequentis;
          i32 geminatio = ZEPHYRUM;      /* octeti っ */
          i32 notae;
          i32 nuda;
          i32 series;
          i32 parva;
          b32 prima_scita;
          s32 littera = _littera(textus, locus, &scriptura, &mensura);
          s32 sequens;

    memset(u, ZEPHYRUM, magnitudo(*u));
    u->ignotum = -I;
    si (littera < ZEPHYRUM)
    {
        redde FALSUM;
    }
    series      = scriptura * KANA_PER_SCRIPTURAM;
    u->mensura  = mensura;
    u->sub      = mensura;
    si (littera == (s32)KANA_PRODUCTIO)
    {
        _signum_addere(u, scita, series + KANA_PRODUCTIO);
        si (u->ignotum < ZEPHYRUM)
        {
            u->sonus[ZEPHYRUM] = _vocalis_prior(textus, locus, scita);
        }
        redde VERUM;
    }
    si (littera == (s32)GEMINATIO)
    {
        sequens = _littera(textus, locus + mensura, &altera,
            &sequentis);
        _signum_addere(u, scita, series + GEMINATIO);
        si (   sequens < ZEPHYRUM || altera != scriptura
            || sequens                 == (s32)KANA_PRODUCTIO
            || SONI[sequens][ZEPHYRUM] == '\0'
            || strchr("aiueon", SONI[sequens][ZEPHYRUM]))
        {
            redde VERUM;               /* sola: nihil sonat */
        }
        geminatio   = mensura;
        littera     = sequens;
        mensura     = sequentis;
        u->mensura  += mensura;
    }
    nuda = _nudare((i32)littera, &notae);
    _signum_addere(u, scita, series + nuda);
    si (notae)
    {
        _signum_addere(u, scita, series + notae);
    }
    prima_scita = _scitum(scita, series + nuda)
        && (!notae || _scitum(scita, series + notae));
    sequens = _littera(textus, locus + u->mensura, &altera, &sequentis);
    parva   = sequens < ZEPHYRUM || altera != scriptura ? ZEPHYRUM
        : _parva(sequens);
    si (!_coniungere(littera, parva, coniunctus))
    {
        parva = ZEPHYRUM;
    }
    alioquin
    {
        u->mensura += sequentis;
        _signum_addere(u, scita, series + (i32)sequens);
    }
    si (!prima_scita)
    {
        redde VERUM;
    }
    strcpy(u->sonus, SONI[littera]);
    u->initium  = geminatio;
    u->sub      = mensura;
    si (parva && _scitum(scita, series + (i32)sequens))
    {
        strcpy(u->sonus, coniunctus);
        u->sub += sequentis;
    }
    si (geminatio && _scitum(scita, series + GEMINATIO))
    {
        character c = u->sonus[ZEPHYRUM];

        /* consonans duplex; Hepburn: matcha, non maccha */
        memmove(u->sonus + I, u->sonus, strlen(u->sonus) + I);
        u->sonus[ZEPHYRUM]  = c == 'c' ? 't' : c;
        u->initium          = ZEPHYRUM;
        u->sub              += geminatio;
    }
    redde VERUM;
}

b32
kana_scita (
    constans KanaScita* s,
                   i32  signum)
{
    redde signum < KANA_SIGNA
        && ((s->partes[signum / 32u] >> (signum % 32u)) & I)
            != ZEPHYRUM;
}

vacuum
kana_discere (
    KanaScita* s,
          i32  signum)
{
    si (signum < KANA_SIGNA)
    {
        s->partes[signum / 32u] |= (i32)I << (signum % 32u);
    }
}

i32
kana_signum_alterum (
    i32 signum)
{
    redde (signum + KANA_PER_SCRIPTURAM) % KANA_SIGNA;
}

vacuum
kana_textum_discere (
    KanaScita* s,
       chorda  textus)
{
    KanaUnitas u;
           i32 locus = ZEPHYRUM;
           i32 k;

    si (   textus.mensura == III && memcmp(textus.datum, "all", III)
        == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < KANA_SIGNA; k++)
        {
            kana_discere(s, k);
        }
        redde;
    }
    dum (kana_unitas(textus, locus, NIHIL, &u))
    {
        per (k = ZEPHYRUM; k < u.signorum; k++)
        {
            i32 intra = u.signa[k] % KANA_PER_SCRIPTURAM;

            kana_discere(s, u.signa[k]);
            si (intra == KANA_PUNCTA || intra == KANA_CIRCULUS)
            {
                kana_discere(s, kana_signum_alterum(u.signa[k]));
            }
        }
        locus += u.mensura;
    }
}
