/* kana.c - vide kana.h */

#include "kana.h"
#include "utf8.h"
#include <string.h>

#define HIRAGANA_PRIMA  0x3041
#define KATAKANA_PRIMA  0x30A1
#define SYLLABARUM      86u       /* ぁ .. ゖ */
#define PRODUCTIO       87u       /* ー */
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
    constans i8* q     = textus.datum + locus;
    constans i8* finis = textus.datum + textus.mensura;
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
        redde (s32)PRODUCTIO;
    }
    *scriptura  = runa >= KATAKANA_PRIMA ? I : ZEPHYRUM;
    runa       -= *scriptura ? KATAKANA_PRIMA : HIRAGANA_PRIMA;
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
    hic_manens constans character VOCALES[] = "aiueoauoa";
      constans character* s = SONI[littera];
                     i32  n = (i32)strlen(s);
               character  v = n > ZEPHYRUM ? s[n - I] : '\0';
               character  ultima;
                     i32  k = ZEPHYRUM;

    /* parva ipsa non coit; ん nec っ quoque */
    si (   n == ZEPHYRUM || _parva(littera) != ZEPHYRUM || v == 'n'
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
        alioquin si (n == II && v == 'u' && (sonus[ZEPHYRUM] == 'k'
            || sonus[ZEPHYRUM] == 'g'))
        {
            sonus[k++] = 'w';            /* クァ, グァ */
        }
        alioquin si (parva == IX || (v != 'u' && v != 'e' && v != 'o'
            && !(v == 'i' && ultima == 'e')))
        {
            redde FALSUM;
        }
    }
    sonus[k++]  = ultima;
    sonus[k]    = '\0';
    redde VERUM;
}

/* unitas sine contextu (っ, ー sine sono) */
interior b32
_unitas_nuda (
        chorda  textus,
           i32  locus,
    KanaUnitas* u)
{
    i32 scriptura;
    i32 altera;
    i32 mensura;
    i32 parva;
    s32 littera = _littera(textus, locus, &scriptura, &u->mensura);
    s32 sequens;

    si (littera < ZEPHYRUM)
    {
        redde FALSUM;
    }
    u->index            = (scriptura * KANA_LITTERAE + (i32)littera)
        * KANA_PARVAE;
    u->sonus[ZEPHYRUM]  = '\0';
    si (littera == (s32)PRODUCTIO)
    {
        redde VERUM;
    }
    strcpy(u->sonus, SONI[littera]);
    sequens = _littera(textus, locus + u->mensura, &altera, &mensura);
    parva   = sequens < ZEPHYRUM || altera != scriptura ? ZEPHYRUM
        : _parva(sequens);
    si (_coniungere(littera, parva, u->sonus))
    {
        u->index    += parva;
        u->mensura  += mensura;
    }
    alioquin
    {
        strcpy(u->sonus, SONI[littera]);
    }
    redde VERUM;
}

b32
kana_unitas (
        chorda  textus,
           i32  locus,
    KanaUnitas* u)
{
    KanaUnitas alia;
           i32 littera;

    si (!_unitas_nuda(textus, locus, u))
    {
        redde FALSUM;
    }
    littera = u->index / KANA_PARVAE % KANA_LITTERAE;
    si (littera == GEMINATIO)
    {
        /* consonans sequens; っ in fine vocem abrumpit */
        si (   _unitas_nuda(textus, locus + u->mensura, &alia)
            && alia.sonus[ZEPHYRUM] != '\0'
            && !strchr("aiueon", alia.sonus[ZEPHYRUM]))
        {
            /* Hepburn: matcha, non maccha */
            u->sonus[ZEPHYRUM] = alia.sonus[ZEPHYRUM] == 'c' ? 't'
                : alia.sonus[ZEPHYRUM];
        }
        alioquin
        {
            u->sonus[ZEPHYRUM] = '-';
        }
        u->sonus[I] = '\0';
    }
    si (littera == PRODUCTIO)
    {
        i32 k = locus;

        strcpy(u->sonus, "-");
        /* retro ad litteram priorem, quae vocalem habet */
        dum (k > ZEPHYRUM)
        {
            k--;
            si (utf8_est_continuatio(textus.datum[k]))
            {
                perge;
            }
            si (!_unitas_nuda(textus, k, &alia))
            {
                frange;
            }
            si (alia.sonus[ZEPHYRUM] != '\0')
            {
                character v = alia.sonus[strlen(alia.sonus) - I];

                u->sonus[ZEPHYRUM] = v == 'n' ? '-' : v;
                frange;
            }
        }
    }
    redde VERUM;
}

b32
kana_scita (
    constans KanaScita* s,
                   i32  index)
{
    redde index < KANA_NUMERUS
        && ((s->partes[index / 32u] >> (index % 32u)) & I) != ZEPHYRUM;
}

vacuum
kana_discere (
    KanaScita* s,
          i32  index)
{
    si (index < KANA_NUMERUS)
    {
        s->partes[index / 32u] |= (i32)I << (index % 32u);
    }
}
