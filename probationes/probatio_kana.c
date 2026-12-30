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
    { "きゃしゅちょじゃひょりゅぢゃ", "kya shu cho ja hyo ryu ja" },
    { "スキー", "su ki i" }, { "コーヒー", "ko o hi i" },
    { "ファンティウェディジェ", "fa n ti we di je" },
    { "ヴァクァツァデュフュイェ", "va kwa tsa dyu fyu ye" },
    { "きって", "ki t te" }, { "まっちゃ", "ma t cha" },
    { "ざっし", "za s shi" }, { "あっ", "a -" }, { "ー", "-" },
    { "キャー", "kya a" }, { "ラッキー", "ra k ki i" },
    { "かぁ", "ka a" }, { "んー", "n -" }, { "ゃ", "ya" },
    { "いぃ", "i i" }, { "カゃ", "ka ya" }, { "アナグマ", "a na gu ma" },
    { "スライムテント", "su ra i mu te n to" }
};

interior vacuum
_probare_sonos (
    CredoContextus* c)
{
    i32 k;
    i32 mali = ZEPHYRUM;

    (vacuum)c;
    per (k = ZEPHYRUM; k < (i32)(magnitudo(EXEMPLA)
        / magnitudo(EXEMPLA[ZEPHYRUM])); k++)
    {
         character exitus[C];
        KanaUnitas u;
            chorda t;
               i32 locus = ZEPHYRUM;

        t.datum             = (i8*)(memoriae_index)EXEMPLA[k].textus;
        t.mensura           = (i32)strlen(EXEMPLA[k].textus);
        exitus[ZEPHYRUM]    = '\0';
        dum (kana_unitas(t, locus, &u))
        {
            strcat(exitus, locus > ZEPHYRUM ? " " : "");
            strcat(exitus, u.sonus);
            locus += u.mensura;
        }
        si (strcmp(exitus, EXEMPLA[k].soni) != ZEPHYRUM
            || locus != t.mensura)
        {
            imprimere("  %s: %s, non %s\n", EXEMPLA[k].textus, exitus,
                EXEMPLA[k].soni);
            mali++;
        }
    }
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
}

/* unitates omnes et paria omnia: soni pleni, indices diversi */
interior vacuum
_probare_indices (
    CredoContextus* c)
{
     KanaScita scita;
    KanaUnitas u;
            i8 octeti[VI];
        chorda t;
           i32 a;
           i32 b;
           i32 mali     = ZEPHYRUM;
           i32 diversae = ZEPHYRUM;

    (vacuum)c;
    memset(&scita, ZEPHYRUM, magnitudo(scita));
    t.datum = octeti;
    per (a = 0x3041u; a <= 0x30FCu; a++)
    {
        per (b = 0x3041u; b <= 0x30FCu; b++)
        {
            octeti[ZEPHYRUM]  = 0xE3u;
            octeti[I]         = (i8)(0x80u | ((a >> VI) & 0x3Fu));
            octeti[II]        = (i8)(0x80u | (a & 0x3Fu));
            octeti[III]       = 0xE3u;
            octeti[IV]        = (i8)(0x80u | ((b >> VI) & 0x3Fu));
            octeti[V]         = (i8)(0x80u | (b & 0x3Fu));
            t.mensura         = VI;
            si (!kana_unitas(t, ZEPHYRUM, &u))
            {
                perge;
            }
            mali += u.index >= KANA_NUMERUS || strlen(u.sonus)
                == ZEPHYRUM || strlen(u.sonus) >= KANA_SONUS_MAXIMUS
                ? I : ZEPHYRUM;
            si (!kana_scita(&scita, u.index))
            {
                kana_discere(&scita, u.index);
                diversae++;
                mali += kana_scita(&scita, u.index) ? ZEPHYRUM : I;
            }
        }
    }
    imprimere("  unitates diversae: %u\n",
        (insignatus integer)diversae);
    CREDO_AEQUALIS_I32(mali, ZEPHYRUM);
    /* ambae scripturae idem habent; ー in katakana sola */
    CREDO_AEQUALIS_I32(diversae % II, I);
    CREDO_FALSUM(kana_scita(&scita, KANA_NUMERUS));
    kana_discere(&scita, KANA_NUMERUS);
    t.mensura = ZEPHYRUM;
    CREDO_FALSUM(kana_unitas(t, ZEPHYRUM, &u));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "soni", _probare_sonos, NIHIL, NIHIL, NIHIL, NIHIL },
    { "indices", _probare_indices, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("kana", SECTIONES);
}
