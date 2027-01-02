/* commilito_sermones.c - vide commilito_sermones.h */

#include "commilito_sermones.h"
#include "personae_ludi.h"
#include "sors.h"
#include <string.h>

#define SALUTATIONES  II
#define SERIES        0x5E12u

nomen structura {
    constans character* titulus;                    /* personae_ludi */
                   i32  color;
    constans character* salutationes[SALUTATIONES];
    constans character* arma[COMMILITO_GENERA];     /* glans, arcus,
                                                     * ictus */
    constans character* finis;
} CommilitoSermo;

hic_manens constans CommilitoSermo SERMONES[] = {
    { "fox", 0x00B8663Au,
      { "I'm here to help you fight! I was just taking one of these"
        " towers apart.",
        "Need a hand? I brought two, and a bag of spare parts." },
      { "I packed acorns. I may have improved them. Stand back a"
        " little.",
        "I rebuilt my bow last night. It hardly creaks now.",
        "I tuned up my swing. It hits harder than it looks." },
      "Ten of their big ones, and that barrier drops. Let's get to"
      " work!" },
    { "arctic-fox", 0x006F8FA8u,
      { "I followed your tracks. I'm here to help you fight!",
        "There you are! Scarf on, goggles down. I'm ready when you are."
        },
      { "Acorns are only brown snowballs. I'm very good at snowballs.",
        "I brought my bow. Mittens on, string dry, hold your breath.",
        "I'll go in close. It's warmer there anyway." },
      "Ten big ones, and the barrier melts. Stay close and keep warm!"
      },
    { "rabbit", 0x008A5A86u,
      { "I'm here to help you fight! Do try not to tear your sleeves.",
        "Oh good, you're still in one piece. Let's keep you that way."
        },
      { "Acorns today. I throw as straight as I stitch.",
        "I brought my bow. One arrow, one neat hole.",
        "I'll work up close. That's where the seams are." },
      "Ten big ones hold that barrier up. We'll unpick them one at a"
      " time." },
    { "golem", 0x005E7F4Eu,
      { "You. Small. Brave. I help you fight.",
        "I heard fighting. I walked here. Slowly." },
      { "I throw acorns. Acorn is a small stone that grows.",
        "I have a bow. The bow is tiny. I am careful.",
        "I hit things. It is simple." },
      "Ten big ones. Then the barrier falls. Some are my cousins. It is"
      " fine." },
    { "raccoon", 0x004A6A9Eu,
      { "Behold! Your wizard has arrived, and only slightly late.",
        "I foresaw this battle. I also foresaw snacks afterwards." },
      { "These acorns are enchanted. Mostly. Please don't eat them.",
        "A wizard with a bow? Nobody ever sees it coming.",
        "My best spell today is hitting them with a stick." },
      "Ten great brutes, then the barrier falls. It is written! I wrote"
      " it." },
    { "giraffe", 0x003F8580u,
      { "I saw you from over there. I see everything from over there.",
        "Room for one more? I'll keep my head down. As far as it goes."
        },
      { "I'll drop acorns on them from up here. Gravity does the rest.",
        "I can shoot over anyone's head. Even mine.",
        "Up close, then. My neck has quite a swing." },
      "Ten big ones, and the barrier comes down. I'll spot them first."
      },
    { "mushroom", 0x007A8A3Cu,
      { "Hello, friend! It's damp here. I like it. Let's fight!",
        "I popped up as soon as I heard you. I'm here to help!" },
      { "Acorns! Cousins from the next tree over. They volunteered.",
        "I've been practicing with the bow. Short arms, big heart.",
        "I'll bonk them. Bonking is what the cap is for." },
      "Ten big ones to beat, then the barrier goes. I'll be right"
      " beside you!" },
    { "aviator", 0x00648CB4u,
      { "Reporting for duty! I'm here to help you fight!",
        "I landed as close as I could. The plane is mostly fine." },
      { "Payload today: acorns. Bombs away!",
        "Bow's loaded, goggles on. I never miss twice.",
        "No plane, no problem. I'll ram them on foot." },
      "The mission: ten big ones, then the barrier drops. Follow me!" },
    { "meerkat", 0x00B8862Eu,
      { "I spotted you from the hill. You looked outnumbered, so I ran!",
        "Lookout reporting! I counted them twice. You need me." },
      { "Acorns today. I call the target, then I hit it.",
        "My eye for distance and a bow. They never see me first.",
        "This telescope is brass. It works up close, too." },
      "Ten big ones, and the barrier comes down. I'll whistle if more"
      " come!" },
    { "salamander", 0x00B04A20u,
      { "Forge is banked, apron is on. I'm here to help you fight!",
        "We saw your smoke. My ember wanted to come and look." },
      { "Acorns. I warmed them up a little. Throw quickly.",
        "Strung this bow myself. The arrowheads too. Mind the points.",
        "Shovel in one hand, poker in the other. That'll do." },
      "Ten big ones, and the barrier cracks. Strike while it's hot!" },
    { "dragon-wizard", 0x00C8702Eu,
      { "I followed my lantern, and it led me to you. Curious.",
        "Two hundred years of study, and it still comes to this." },
      { "Acorns. Older magic than mine, and cheaper.",
        "A bow will do. My fire is being saved for winter.",
        "This staff lights the way. It also makes dents." },
      "Ten great ones hold that barrier. Stay near the light, and we"
      " will see them fall." },
    { "unicorn", 0x00A8588Cu,
      { "There you are! I came as fast as a long cape allows.",
        "I'm here to help. Please mind the train." },
      { "I brought acorns. They go very well with the stars.",
        "A bow today. The horn is for closer friends.",
        "I'll go first. I have a horn, after all." },
      "Ten big ones, and the barrier falls. Chin up, crown straight!" }
};

interior constans CommilitoSermo*
_sermo (
    i32 persona)
{
    constans PersonaLudi* p = persona_ludi(persona);
                     i32  k;

    per (k = ZEPHYRUM; p && k < (i32)(magnitudo(SERMONES)
        / magnitudo(SERMONES[ZEPHYRUM])); k++)
    {
        si (strcmp(SERMONES[k].titulus, p->titulus) == ZEPHYRUM)
        {
            redde &SERMONES[k];
        }
    }
    redde NIHIL;
}

i32
commilito_color (
    i32 persona)
{
    constans CommilitoSermo* m = _sermo(persona);

    redde m ? m->color : 0x00606870u;
}

interior vacuum
_iungere (
             character* exitus,
                   i32  capacitas,
    constans character* textus)
{
    si (strlen(exitus) + strlen(textus) + I <= capacitas)
    {
        strcat(exitus, textus);
    }
}

vacuum
commilito_artes_describere (
    constans Commilito* c,
             character* exitus,
                   i32  capacitas)
{
    constans character* tituli[COMMILITO_TITULI];
        CommilitoGenus  genera[COMMILITO_TITULI];
                   i32  numerus = commilito_artes_enumerare(c, tituli,
                       genera);
                   i32 k;

    exitus[ZEPHYRUM] = '\0';
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        b32 novum = k == ZEPHYRUM || genera[k] != genera[k - I];

        si (k > ZEPHYRUM)
        {
            _iungere(exitus, capacitas, novum ? ". " : ", ");
        }
        si (novum)
        {
            _iungere(exitus, capacitas,
                commilito_generis_titulus(genera[k]));
            _iungere(exitus, capacitas, ": ");
        }
        _iungere(exitus, capacitas, tituli[k]);
    }
}

vacuum
commilito_sermones_addere (
        ScaenaSermonis* s,
    constans Commilito* c,
                   i64  semen)
{
    constans CommilitoSermo* m = _sermo(c->persona);
                  character  artes[SCAENAE_SERMONIS_LITTERAE];
         constans character* titulus;
                       Sors  sors;

    si (!m)
    {
        redde;
    }
    titulus = persona_ludi(c->persona)->monstrandus;
    sors_seminare(&sors, semen, SERIES);
    commilito_artes_describere(c, artes, SCAENAE_SERMONIS_LITTERAE);
    (vacuum)scaena_sermonis_addere(s, c->persona, titulus,
        m->salutationes[sors_intra(&sors, SALUTATIONES)], "");
    (vacuum)scaena_sermonis_addere(s, c->persona, titulus,
        m->arma[c->genus % COMMILITO_GENERA], artes);
    (vacuum)scaena_sermonis_addere(s, c->persona, titulus, m->finis,
        "");
}
