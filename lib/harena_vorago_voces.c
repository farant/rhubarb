/* harena_vorago_voces.c - vide harena_vorago_voces.h */

#include "harena_vorago_voces.h"
#include "harena_vorago_campus.h"
#include <math.h>
#include <string.h>

#define VISUS            5.0f    /* ultra oram: foramen notat */
#define VICINIA          3.6f  /* ultra oram: foramen quietum mirans */
#define LONGE            7.0f
#define QUIES_MIRA       100u    /* foramen tamdiu stat */
#define QUIETUM          0.012f  /* motus per gradum */
#define SILENTIUM        320u    /* cuiusque post vocem suam */
#define MORA             65u     /* omnium inter voces leves */
#define DURATIO          80u
#define DURATIO_LITTERAE III
#define CRESCENTIA       1.35f
#define OTII_SORS        500u    /* una ex tot, per gradum */
#define BULLAE_LATA      5.0f    /* tam propinquae se operiunt */
#define BULLAE_ALTA      2.2f
#define VOX_ALTA         1.5f    /* supra pedes */
#define SENTENTIAE       VI

nomen constans character* Sententiae[SENTENTIAE];

hic_manens constans Sententiae SPORAE[HARENA_VOX_CAUSAE] = {
    { "La la la", "Nice rug", "Is it snack|time?", "Quiet day today",
        NIHIL, NIHIL },
    { "Is that|a hole?", "Hmm?", "That's new", "Oh! Hello,|hole",
        NIHIL, NIHIL },
    { "Are you|hungry?", "Good hole.|Nice hole.", "What's down|there?",
        "Hello-o-o?", "Do you|have a name?", NIHIL },
    { "It got|bigger!", "Did it|just grow?", "It's still|hungry!",
        NIHIL, NIHIL, NIHIL },
    { "Where did|that go?", "It ate it!", "Hey, I liked|that one!",
        NIHIL, NIHIL, NIHIL },
    { "Eek!", "Not me!", "Run!", "Go away,|hole!", "Shoo! Shoo!",
        "I'm not|a snack!" },
    { "Come back!", "My friend!", "It got|Gerald!",
        "Who's next?|Not me!",
        NIHIL, NIHIL },
    { "Wheee!", "Bye-bye!", "I can fly!", "See you|downstairs!",
        "Oh no-o-o!", NIHIL }
};

hic_manens constans Sententiae LIMACES[HARENA_VOX_CAUSAE] = {
    { "blob", "bounce,|bounce", "jelly?", "...", NIHIL, NIHIL },
    { "round|thing?", "...?", "big mouth?", "puddle?", NIHIL, NIHIL },
    { "cousin?", "so round...", "is it|asleep?", "pretty|puddle",
        NIHIL, NIHIL },
    { "bigger...", "so big", "bigger|than me", NIHIL, NIHIL, NIHIL },
    { "it ate|that", "yum?", "was that|tasty?", NIHIL, NIHIL, NIHIL },
    { "no no no", "roll away!", "bad|puddle!", "too close!", NIHIL,
        NIHIL },
    { "one less|blob", "friend?", "bye, blob", NIHIL, NIHIL, NIHIL },
    { "weeeee", "splat soon", "wobble!", "so dark...", NIHIL, NIHIL }
};

hic_manens constans Sententiae GIGANTIS[HARENA_VOX_CAUSAE] = {
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
    { "WHO DUG|THAT?", "HOLE? IN|MY HALL?", NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
    { "TOO BIG", "STOP|GROWING", NIHIL, NIHIL, NIHIL, NIHIL },
    { "MY ROCK!", "GIVE ROCK|BACK!", "THAT WAS|GOOD ROCK", NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
    { "UH OH", "OOPS", NIHIL, NIHIL, NIHIL, NIHIL }
};

hic_manens constans Sententiae TRUCIS[HARENA_VOX_CAUSAE] = {
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ME SMASH|HOLE!", "WHO ATE|FLOOR?", "HOLE BAD!", "HUH?", NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
    { "HOLE GET|FAT", "BAD HOLE!", "NO MORE|SNACKS!", NIHIL, NIHIL,
        NIHIL },
    { "THAT MINE!", "ME WANTED|THAT", "HOLE NO|SHARE", NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL },
    { "BROTHER?!", "COME BACK|BROTHER!", "WHERE BOB|GO?", NIHIL, NIHIL,
        NIHIL },
    { "ME FALL!", "BYE|BROTHER!", "WHEEEE!", "TOLD YOU|HOLE BAD",
        NIHIL, NIHIL }
};

/* quid spora de re quadam dicat; NIHIL: sententia communis */
interior constans character*
_de_re (
    HarenaResGenus genus)
{
    commutatio (genus)
    {
        casus HARENA_RES_NUMMUS:      redde "The money!";
        casus HARENA_RES_POMUM:       redde "My apple!";
        casus HARENA_RES_CANDELA:     redde "The candle!";
        casus HARENA_RES_POCULUM:     redde "I wasn't|finished!";
        casus HARENA_RES_POTIO:       redde "I needed|that potion";
        casus HARENA_RES_PATINA:      redde "Not the good|plates!";
        casus HARENA_RES_LIBER:       redde "I was|reading that";
        casus HARENA_RES_PANIS:       redde "My lunch!";
        casus HARENA_RES_CASEUS:      redde "Not the|cheese!";
        casus HARENA_RES_OLLA:        redde "The soup!";
        casus HARENA_RES_RETORTA:     redde "That took|all week!";
        casus HARENA_RES_MORTARIUM:   redde "I just|ground that";
        casus HARENA_RES_HOROLOGIUM:  redde "Out of|time!";
        casus HARENA_RES_FOCULUS:     redde "It was|bubbling!";
        casus HARENA_RES_HERBAE:      redde "My salad!";
        casus HARENA_RES_LEBES:       redde "Not the|cauldron!";
        casus HARENA_RES_FORNAX:      redde "Brrr. So|cold now";
        casus HARENA_RES_ALEMBICUM:   redde "The good|machine!";
        casus HARENA_RES_VASARIUM:    redde "All the|potions!";
        casus HARENA_RES_SCABELLUM:
        casus HARENA_RES_SELLA:       redde "I was going|to sit there";
        casus HARENA_RES_URNA:        redde "Grandma's|vase!";
        casus HARENA_RES_CANDELABRUM: redde "Who turned|off the light?";
        casus HARENA_RES_DOLIUM:      redde "The barrel!";
        casus HARENA_RES_ARCA:        redde "The treasure!";
        casus HARENA_RES_PLUTEUS:     redde "All my|books!";
        casus HARENA_RES_MENSA:       redde "It ate the|whole table!";
        casus HARENA_RES_CRYSTALLUS:  redde "So shiny...|so gone";
        casus HARENA_RES_SAXUM:       redde "It eats|rocks!";
        ordinarius:                   redde NIHIL;
    }
}

vacuum
harena_voces_incipere (
    HarenaVoragoVoces* v,
                  i64  semen)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    sors_seminare(&v->sors, semen, XVII);
}

/* loquens HARENA_VOX_GIGANTIS + k: gigas k */
interior constans Gigas*
_gigas (
    constans HarenaVocesVisa* visa,
                         i32  loquens)
{
    i32 k = loquens - HARENA_VOX_GIGANTIS;

    redde visa->gigantes && k < visa->gigantes->numerus
        && visa->gigantes->singuli[k].adest
        ? &visa->gigantes->singuli[k] : NIHIL;
}

interior constans PugnaCreatura*
_creatura (
    constans HarenaVocesVisa* visa,
                         i32  k)
{
    i32 index;

    si (k >= HARENA_VOX_GIGANTIS)
    {
        constans Gigas* g = _gigas(visa, k);

        redde g ? &visa->pugna->creaturae[g->index] : NIHIL;
    }
    index = visa->scaena->creaturae[k];
    redde index != PUGNA_NEMO && visa->pugna->creaturae[index].adest
        ? &visa->pugna->creaturae[index] : NIHIL;
}

/* os loquentis; cadens supra foramen auditur */
interior vacuum
_locare (
                   HarenaVox* vox,
    constans HarenaVocesVisa* visa)
{
    constans PugnaCreatura* c = _creatura(visa, vox->loquens);
                       f32  altitudo;

    si (!c)
    {
        redde;                         /* ubi ultimum erat */
    }
    altitudo  = vox->loquens >= HARENA_VOX_GIGANTIS
        ? visa->gigas_altus : VOX_ALTA;
    vox->x = c->x;
    vox->y = (c->y > 0.0f ? c->y : 0.0f) + altitudo;
    vox->z = c->z;
}

/* locus vocis novae in (@x, @z); HARENA_VOCES: nullus. Bulla vicina
 * levior cedit, gravior obstat */
interior i32
_sedem_quaerere (
    constans HarenaVoragoVoces* v,
                HarenaVoxCausa  causa,
                           i32  loquens,
                           f32  x,
                           f32  z)
{
    i32 sedes   = HARENA_VOCES;
    b32 vicina  = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_VOCES; k++)
    {
        constans HarenaVox* vox = &v->singulae[k];

        si (vox->adest && vox->loquens == loquens)
        {
            redde causa > vox->causa ? k : HARENA_VOCES;
        }
        si (   vox->adest
            && (f32)fabs((f64)(vox->x - x)) < BULLAE_LATA
            && (f32)fabs((f64)(vox->z - z)) < BULLAE_ALTA)
        {
            si (causa <= vox->causa || vicina)
            {
                redde HARENA_VOCES;
            }
            vicina  = VERUM;
            sedes   = k;
        }
        alioquin si (!vox->adest && !vicina)
        {
            sedes = k;
        }
    }
    per (k = ZEPHYRUM; sedes == HARENA_VOCES && k < HARENA_VOCES; k++)
    {
        si (v->singulae[k].causa < causa)
        {
            sedes = k;
        }
    }
    redde sedes;
}

/* @textus NIHIL: ex tabula loquentis eligitur */
interior b32
_loqui (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa,
                         i32  loquens,
              HarenaVoxCausa  causa,
          constans character* textus)
{
    constans PugnaCreatura* c       = _creatura(visa, loquens);
                       b32  magnus  = loquens >= HARENA_VOX_GIGANTIS;
                       b32  limax;
                       b32  gravis  = causa >= HARENA_VOX_TIMET;
                       i32  sedes;
                       i32  numerus = ZEPHYRUM;
                 HarenaVox* vox;

    si (   !c || (!gravis && v->mora > ZEPHYRUM)
        || (causa < HARENA_VOX_CADIT && !magnus
        && v->silet[loquens] > ZEPHYRUM))
    {
        redde FALSUM;
    }
    sedes = _sedem_quaerere(v, causa, loquens, c->x, c->z);
    si (sedes == HARENA_VOCES)
    {
        redde FALSUM;
    }
    limax = !magnus && c->genus == PUGNA_LIMAX;
    si (!textus || limax || magnus)
    {
        constans Sententiae* tabula = magnus
            ? (_gigas(visa, loquens)->genus == GIGAS_TRUX
            ? &TRUCIS[causa] : &GIGANTIS[causa]) : limax
            ? &LIMACES[causa] : &SPORAE[causa];
                        i32 k;

        dum (numerus < SENTENTIAE && (*tabula)[numerus])
        {
            numerus++;
        }
        si (!numerus)
        {
            redde FALSUM;
        }
        k         = sors_intra(&v->sors, numerus);
        /* non bis deinceps eadem */
        k = numerus > I
            && k == v->prior ? (k + I) % numerus : k;
        v->prior  = k;
        textus    = (*tabula)[k];
    }
    vox           = &v->singulae[sedes];
    memset(vox, ZEPHYRUM, magnitudo(*vox));
    vox->adest    = VERUM;
    vox->cogitat  = limax;
    vox->causa    = causa;
    vox->loquens  = loquens;
    vox->textus   = textus;
    vox->duratio  = DURATIO + (i32)strlen(textus) * DURATIO_LITTERAE;
    _locare(vox, visa);
    v->mora       = MORA;
    si (!magnus)
    {
        v->silet[loquens] = SILENTIUM;
    }
    redde VERUM;
}

/* stans et foramini proxima, sed non ipsa cadens */
interior i32
_testis (
    constans HarenaVoragoVoces* v,
      constans HarenaVocesVisa* visa,
                           f32  limes)
{
    i32 testis = HARENA_VOX_GIGANTIS;
    i32 k;

    per (k = ZEPHYRUM; k < visa->scaena->numerus; k++)
    {
        constans PugnaCreatura* c;
                           f32  x;
                           f32  z;

        si (   visa->scaena->res[k].genus < HARENA_RES_FORMAE
            || v->silet[k] || v->cecidit[k]
            || !(c = _creatura(visa, k)))
        {
            perge;
        }
        x = c->x - visa->x;
        z = c->z - visa->z;
        x = (f32)sqrt((f64)(x * x + z * z)) - visa->radius;
        si (x < limes)
        {
            limes   = x;
            testis  = k;
        }
    }
    redde testis;
}

/* primus qui vigilat et stat; HARENA_VORAGO_RES + GIGANTES_MAXIMI:
 * nemo */
interior i32
_gigas_stans (
    constans HarenaVocesVisa* visa)
{
    i32 k;

    per (k = ZEPHYRUM; k < GIGANTES_MAXIMI; k++)
    {
        constans Gigas* g = _gigas(visa, HARENA_VOX_GIGANTIS + k);

        si (g && !visa->cadunt[k] && g->actus != GIGAS_DORMIT)
        {
            frange;
        }
    }
    redde HARENA_VOX_GIGANTIS + k;
}

interior vacuum
_devorata_dicere (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa)
{
               i32 maxima  = ZEPHYRUM;
               f32 lata    = -1.0f;
    HarenaResGenus genus;
               i32 testis;
               i32 k;

    si (!visa->devoratio || !visa->devoratio->numerus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < visa->devoratio->numerus; k++)
    {
        i32 index  = visa->devoratio->indices[k];
        f32 l      = harena_res_latitudo(visa->devoratae[index].genus);

        si (l > lata)
        {
            lata    = l;
            maxima  = index;
        }
    }
    genus   = visa->devoratae[maxima].genus;
    testis  = _gigas_stans(visa);
    /* gigas de saxo suo semper, trux de ceteris interdum */
    si (   _gigas(visa, testis) && (genus == HARENA_RES_SAXUM
        || (_gigas(visa, testis)->genus == GIGAS_TRUX
        && !sors_intra(&v->sors, III)))
        && _loqui(v, visa, testis, HARENA_VOX_RES, NIHIL))
    {
        redde;
    }
    testis = _testis(v, visa, LONGE * 2.0f);
    si (testis != HARENA_VOX_GIGANTIS)
    {
        (vacuum)_loqui(v, visa, testis, genus >= HARENA_RES_FORMAE
            ? HARENA_VOX_AMICUS : HARENA_VOX_RES, _de_re(genus));
    }
}

interior vacuum
_singulam_curare (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa,
                         i32  k)
{
    constans PugnaCreatura* c = _creatura(visa, k);
                       f32  x;
                       f32  z;

    v->silet[k] -= v->silet[k] > ZEPHYRUM;
    si (!c || v->cecidit[k])
    {
        redde;
    }
    si (visa->scaena->corpora[k].generatio != ZEPHYRUM)
    {
        v->cecidit[k] = VERUM;
        (vacuum)_loqui(v, visa, k, HARENA_VOX_CADIT, NIHIL);
        redde;
    }
    x = c->x - visa->x;
    z = c->z - visa->z;
    x = (f32)sqrt((f64)(x * x + z * z)) - visa->radius;
    si (!(visa->radius > 0.0f) || (visa->in_solo && x > LONGE))
    {
        si (!sors_intra(&v->sors, OTII_SORS))
        {
            (vacuum)_loqui(v, visa, k, HARENA_VOX_OTIUM, NIHIL);
        }
    }
    alioquin si (c->ducitur)
    {
        (vacuum)_loqui(v, visa, k, HARENA_VOX_TIMET, NIHIL);
        v->notavit[k] = VERUM;
    }
    alioquin si (!v->notavit[k] && x < VISUS)
    {
        v->notavit[k] = _loqui(v, visa, k, HARENA_VOX_NOTAT, NIHIL);
    }
    alioquin si (v->quies > QUIES_MIRA && x < VICINIA)
    {
        (vacuum)_loqui(v, visa, k, HARENA_VOX_MANET, NIHIL);
    }
}

interior vacuum
_gigantem_curare (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa,
                         i32  k)
{
    constans Gigas* g = _gigas(visa, HARENA_VOX_GIGANTIS + k);

    si (!g)
    {
        redde;
    }
    si (visa->cadunt[k] && !v->gigas_cecidit[k])
    {
        i32 frater = _gigas_stans(visa);

        v->gigas_cecidit[k] = VERUM;
        (vacuum)_loqui(v, visa, HARENA_VOX_GIGANTIS + k,
            HARENA_VOX_CADIT, NIHIL);
        (vacuum)_loqui(v, visa, frater, HARENA_VOX_AMICUS, NIHIL);
    }
    alioquin si (!v->gigas_notavit[k] && g->actus != GIGAS_DORMIT)
    {
        v->gigas_notavit[k] = _loqui(v, visa, HARENA_VOX_GIGANTIS + k,
            HARENA_VOX_NOTAT, NIHIL);
    }
}

vacuum
harena_voces_gradi (
           HarenaVoragoVoces* v,
    constans HarenaVocesVisa* visa)
{
    f32 x = visa->x - v->foramen_x;
    f32 z = visa->z - v->foramen_z;
    i32 k;

    v->mora -= v->mora > ZEPHYRUM;
    v->quies = visa->radius > 0.0f && x * x + z * z < QUIETUM * QUIETUM
        ? v->quies + I : ZEPHYRUM;
    v->foramen_x = visa->x;
    v->foramen_z = visa->z;
    per (k = ZEPHYRUM; k < HARENA_VOCES; k++)
    {
        HarenaVox* vox = &v->singulae[k];

        si (vox->adest)
        {
            vox->adest = ++vox->gradus < vox->duratio;
            _locare(vox, visa);
        }
    }
    per (k = ZEPHYRUM; k < GIGANTES_MAXIMI; k++)
    {
        _gigantem_curare(v, visa, k);
    }
    _devorata_dicere(v, visa);
    /* foramen novum aut minutum: mensura nova */
    si (   !(v->radius_dictus > 0.0f)
        || visa->radius < v->radius_dictus * 0.5f)
    {
        v->radius_dictus = visa->radius;
    }
    alioquin si (visa->radius > v->radius_dictus * CRESCENTIA)
    {
        b32 dictum = _loqui(v, visa, _gigas_stans(visa),
            HARENA_VOX_CRESCIT, NIHIL);

        k = _testis(v, visa, LONGE);
        si (   dictum || (k != HARENA_VOX_GIGANTIS
            && _loqui(v, visa, k, HARENA_VOX_CRESCIT, NIHIL)))
        {
            v->radius_dictus = visa->radius;
        }
    }
    per (k = ZEPHYRUM; k < visa->scaena->numerus; k++)
    {
        si (visa->scaena->res[k].genus >= HARENA_RES_FORMAE)
        {
            _singulam_curare(v, visa, k);
        }
    }
}
