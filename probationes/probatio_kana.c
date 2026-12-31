/* probatio_kana.c - unitates kana et soni earum */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "kana.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

nomen structura {
    constans character* textus;
    constans character* soni;       /* unitates, spatio separatae */
} Exemplum;

hic_manens constans Exemplum EXEMPLA[] = {
    { "かきくけこ", "ka ki ku ke ko" },
    { "しつちふじをん", "shi tsu chi fu ji o n" },
    { "きゃしゅちょじゃひょりゅぢゃ",
        "kya shu cho ja hyo ryu ja" },
    { "スキー", "su ki i" }, { "コーヒー", "ko o hi i" },
    { "ファンティウェディジェ", "fa n ti we di je" },
    { "ヴァクァツァデュフュイェ", "va kwa tsa dyu fyu ye" },
    { "きって", "ki tte" }, { "まっちゃ", "ma tcha" },
    { "ざっし", "za sshi" }, { "あっ", "a _" }, { "ー", "_" },
    { "キャー", "kya a" }, { "ラッキー", "ra kki i" },
    { "かぁ", "ka a" }, { "んー", "n _" }, { "ゃ", "ya" },
    { "いぃ", "i i" }, { "カゃ", "ka ya" }, { "アナグマ",
        "a na gu ma" },
    { "スライムテント", "su ra i mu te n to" }, { "っっか",
        "_ kka" }
};

interior chorda
_ch (
    constans character* textus)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)textus;
    c.mensura  = (i32)strlen(textus);
    redde c;
}

interior b32
_conferre (
    constans  Exemplum* e,
    constans KanaScita* scita)
{
     character exitus[C];
    KanaUnitas u;
        chorda t      = _ch(e->textus);
           i32 locus  = ZEPHYRUM;

    exitus[ZEPHYRUM] = '\0';
    dum (kana_unitas(t, locus, scita, &u))
    {
        strcat(exitus, locus > ZEPHYRUM ? " " : "");
        strcat(exitus, u.sonus[ZEPHYRUM] ? u.sonus : "_");
        locus += u.mensura;
    }
    si (strcmp(exitus, e->soni) != ZEPHYRUM || locus != t.mensura)
    {
        imprimere("  %s: %s, non %s\n", e->textus, exitus, e->soni);
        redde FALSUM;
    }
    redde VERUM;
}

interior vacuum
_probare_sonos (
    CredoContextus* c)
{
    i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < (i32)(magnitudo(EXEMPLA)
        / magnitudo(EXEMPLA[ZEPHYRUM])); k++)
    {
        CREDO_VERUM(_conferre(&EXEMPLA[k], NIHIL));
    }
}

/* signum litterae datae discere: unitas eius omnis */
interior vacuum
_discere (
             KanaScita* s,
    constans character* textus)
{
    KanaUnitas u;

    si (kana_unitas(_ch(textus), ZEPHYRUM, NIHIL, &u))
    {
        kana_discere(s, u.signa[u.signorum - I]);
    }
}

interior vacuum
_probare_scientiam (
    CredoContextus* c)
{
     KanaScita s;
    KanaUnitas u;
      Exemplum e;

    (vacuum)c;
    memset(&s, ZEPHYRUM, magnitudo(s));
    e.textus  = "きゃってが";
    e.soni    = "_ _ _";
    CREDO_VERUM(_conferre(&e, &s));
    _discere(&s, "き");
    _discere(&s, "て");
    _discere(&s, "か");
    e.soni = "ki te _";
    CREDO_VERUM(_conferre(&e, &s));
    CREDO_VERUM(kana_unitas(_ch(e.textus), VI, &s, &u));
    CREDO_AEQUALIS_I32(u.initium, III);
    CREDO_AEQUALIS_I32(u.sub, III);
    CREDO_AEQUALIS_I32(u.mensura, VI);
    /* puncta katakana hiragana non docent, nisi ambo discuntur */
    kana_discere(&s, KANA_PER_SCRIPTURAM + KANA_PUNCTA);
    CREDO_VERUM(_conferre(&e, &s));
    kana_discere(&s, kana_signum_alterum(KANA_PER_SCRIPTURAM
        + KANA_PUNCTA));
    e.soni = "ki te ga";
    CREDO_VERUM(_conferre(&e, &s));
    _discere(&s, "ゃ");
    _discere(&s, "っ");
    e.soni = "kya tte ga";
    CREDO_VERUM(_conferre(&e, &s));
    CREDO_VERUM(kana_unitas(_ch(e.textus), VI, &s, &u));
    CREDO_AEQUALIS_I32(u.initium, ZEPHYRUM);
    CREDO_AEQUALIS_I32(u.sub, VI);
    CREDO_AEQUALIS_S32(u.ignotum, -I);
    /* ー: et ipsa et vocalis prior sciendae */
    e.textus  = "スキー";
    e.soni    = "_ _ _";
    kana_discere(&s, KANA_PER_SCRIPTURAM + KANA_PRODUCTIO);
    CREDO_VERUM(_conferre(&e, &s));
    _discere(&s, "キ");
    e.soni = "_ ki i";
    CREDO_VERUM(_conferre(&e, &s));
}

/* paria omnia: ignotis nihil sonat; signis omnibus unitatis doctis
 * sonus idem ac si omnia sciantur */
interior vacuum
_probare_paria (
    CredoContextus* c)
{
        i8 octeti[VI];
    chorda t;
       i32 a;
       i32 b;
       i32 mali = ZEPHYRUM;

    t.datum = octeti;
    per (a = 0x3041u; a <= 0x30FCu; a++)
    {
        per (b = 0x3041u; b <= 0x30FCu; b++)
        {
             KanaScita s;
            KanaUnitas u;
            KanaUnitas v;
                   i32 k;

            octeti[ZEPHYRUM]  = 0xE3u;
            octeti[I]         = (i8)(0x80u | ((a >> VI) & 0x3Fu));
            octeti[II]        = (i8)(0x80u | (a & 0x3Fu));
            octeti[III]       = 0xE3u;
            octeti[IV]        = (i8)(0x80u | ((b >> VI) & 0x3Fu));
            octeti[V]         = (i8)(0x80u | (b & 0x3Fu));
            t.mensura         = VI;
            si (!kana_unitas(t, ZEPHYRUM, NIHIL, &u))
            {
                perge;
            }
            memset(&s, ZEPHYRUM, magnitudo(s));
            (vacuum)kana_unitas(t, ZEPHYRUM, &s, &v);
            mali += v.sonus[ZEPHYRUM] || v.mensura != u.mensura
                || v.ignotum != (s32)u.signa[ZEPHYRUM] ? I : ZEPHYRUM;
            per (k = ZEPHYRUM; k < u.signorum; k++)
            {
                mali += u.signa[k] >= KANA_SIGNA ? I : ZEPHYRUM;
                kana_discere(&s, u.signa[k]);
            }
            (vacuum)kana_unitas(t, ZEPHYRUM, &s, &v);
            mali += memcmp(&u, &v, magnitudo(u)) != ZEPHYRUM
                || strlen(u.sonus) >= KANA_SONUS_MAXIMUS ? I : ZEPHYRUM;
        }
    }
    (vacuum)c;
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "soni", _probare_sonos, NIHIL, NIHIL, NIHIL, NIHIL },
    { "scientia", _probare_scientiam, NIHIL, NIHIL, NIHIL, NIHIL },
    { "paria", _probare_paria, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("kana", SECTIONES);
}
