/* probatio_sermo_vicanorum.c - quis vicanorum quid quando dicat, et
 * plagulae linguarum integrae */
#include "latina.h"
#include "sermo_vicanorum.h"
#include "dictum.h"
#include "filum.h"
#include "piscina.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define QUADRUM  50              /* ms */

interior b32
_parare (
    SermoVicanorum* s,
           Piscina* piscina)
{
    sermo_vicanorum_incipere(s, VII);
    redde sermo_vicanorum_linguam_addere(s, LINGUA_IAPONICA,
            "linguae/iaponica", "iaponica.otf", piscina)
        && sermo_vicanorum_linguam_addere(s, LINGUA_LATINA,
            "linguae/latina", "latina.ttf", piscina)
        && sermo_vicanorum_linguam_addere(s, LINGUA_CAMBRICA,
            "linguae/cambrica", "../latina/latina.ttf", piscina);
}

interior SermoVicanus
_vicanus (
    constans character* ars,
                Lingua  lingua,
                   f32  distantia)
{
    SermoVicanus v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.ars        = ars;
    v.lingua     = lingua;
    v.distantia  = distantia;
    v.socius     = -I;
    redde v;
}

/* lineae novae componuntur ut pictor faceret */
interior vacuum
_agere (
           SermoVicanorum* s,
    constans SermoVicanus* v,
                      i32  numerus,
                      i32  tempora,
                      i32  ms)
{
    i32 k;
    i32 j;

    per (; ms >= QUADRUM; ms -= QUADRUM)
    {
        sermo_vicanorum_gradui(s, v, numerus, tempora, FALSUM, QUADRUM);
        per (k = ZEPHYRUM; k < s->linguarum; k++)
        {
            per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
            {
                SermoBulla* b = &s->linguae[k].voces[j].bulla;

                si (b->componenda)
                {
                    (vacuum)sermo_bullam_componere(b,
                        s->linguae[k].dicta.verba,
                        s->linguae[k].dicta.verborum, 1280, 720);
                }
            }
        }
    }
}

interior b32
_dicit (
    constans SermoVicanorum* s,
                        s32  quis,
         constans character* pars)
{
    redde strstr(sermo_vicani_textus(s, quis), pars) != NIHIL;
}

interior b32
_tacet (
    constans SermoVicanorum* s,
                        s32  quis)
{
    redde sermo_vicani_textus(s, quis)[ZEPHYRUM] == '\0';
}

/* quot bullae loquantur, pallescentes non */
interior i32
_loquuntur (
    constans SermoVicanorum* s)
{
    i32 n = ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < s->linguarum; k++)
    {
        per (j = ZEPHYRUM; j < SERMO_VOCES; j++)
        {
            constans SermoBulla* b = &s->linguae[k].voces[j].bulla;

            n += b->patet && b->evanescit == ZEPHYRUM ? I : ZEPHYRUM;
        }
    }
    redde n;
}

interior vacuum
_sectio_singuli (
    CredoContextus* c)
{
    SermoVicanorum s;
      SermoVicanus v[II];
               i32 dies = SERMO_TEMPUS_DIES;

    CREDO_NECESSE(_parare(&s, c->piscina));
    v[ZEPHYRUM]  = _vicanus("pistor", LINGUA_IAPONICA, 12.0f);
    v[I]         = _vicanus("scriba", LINGUA_LATINA, 12.0f);
    _agere(&s, v, II, dies, M);
    CREDO_VERUM(_loquuntur(&s) == ZEPHYRUM);

    CREDO_GRADUS("proximus salutat, lingua sua; alter exspectat");
    v[ZEPHYRUM].distantia  = 4.0f;
    v[I].distantia         = 4.5f;
    _agere(&s, v, II, dies, C);
    CREDO_VERUM(_dicit(&s, ZEPHYRUM, "[ave|"));
    CREDO_VERUM(_tacet(&s, I));
    _agere(&s, v, II, dies, 9000);
    CREDO_VERUM(_tacet(&s, ZEPHYRUM));
    CREDO_VERUM(_dicit(&s, I, "[ave|Salv\304\223]")
        || _dicit(&s, I, "[pax|P\304\201x]"));

    CREDO_GRADUS("post salutationem de arte sua narrat");
    v[ZEPHYRUM].distantia = 12.0f;
    _agere(&s, v, II, dies, 20000);
    CREDO_VERUM(_loquuntur(&s) <= I);
    dum (_tacet(&s, I))
    {
        _agere(&s, v, II, dies, QUADRUM);
    }
    CREDO_FALSUM(_dicit(&s, I, "[ave|Salv\304\223]"));

    CREDO_GRADUS("abeunte lusore tacet; bucinam canens tacet");
    v[I].distantia = 9.5f;
    _agere(&s, v, II, dies, C);
    CREDO_VERUM(_loquuntur(&s) == ZEPHYRUM);
    v[I].distantia  = 3.0f;
    v[I].tacet      = VERUM;
    _agere(&s, v, II, dies, 30000);
    CREDO_VERUM(_loquuntur(&s) == ZEPHYRUM);

    CREDO_GRADUS("nemo adest");
    v[I].tacet = FALSUM;
    _agere(&s, v, II, dies, C);
    CREDO_VERUM(_loquuntur(&s) == I);
    _agere(&s, v, ZEPHYRUM, dies, C);
    CREDO_VERUM(_loquuntur(&s) == ZEPHYRUM);
    sermo_vicanorum_claudere(&s);
    CREDO_FALSUM(s.valet);
}

interior vacuum
_sectio_tempora (
    CredoContextus* c)
{
    SermoVicanorum s;
      SermoVicanus v = _vicanus("faber", LINGUA_IAPONICA, 3.0f);

    CREDO_NECESSE(_parare(&s, c->piscina));
    CREDO_GRADUS("nocte non 'konnichiwa'");
    _agere(&s, &v, I, SERMO_TEMPUS_NOX, C);
    CREDO_LITERAE_AEQUALES(sermo_vicani_textus(&s, ZEPHYRUM),
        "\343\201\223\343\202\223\343\201\260\343\202\223\343\201\257"
        "{wa}\357\274\201");
    CREDO_GRADUS("longe digressus iterum salutatur, mane aliter");
    v.distantia = 25.0f;
    _agere(&s, &v, I, SERMO_TEMPUS_MANE, 12000);
    v.distantia = 3.0f;
    _agere(&s, &v, I, SERMO_TEMPUS_MANE, C);
    CREDO_VERUM(_dicit(&s, ZEPHYRUM, "\343\201\212\343\201\257"));
    sermo_vicanorum_claudere(&s);
}

interior vacuum
_sectio_colloquium (
    CredoContextus* c)
{
    SermoVicanorum s;
      SermoVicanus v[III];
               i32 vices;
               i32 responsa = ZEPHYRUM;

    CREDO_NECESSE(_parare(&s, c->piscina));
    v[ZEPHYRUM]         = _vicanus("senex", LINGUA_IAPONICA, 6.0f);
    v[I]                = _vicanus("vidua", LINGUA_LATINA, 6.5f);
    v[II]               = _vicanus("puer", LINGUA_IAPONICA, 12.0f);
    v[ZEPHYRUM].socius  = I;
    v[I].socius         = ZEPHYRUM;
    v[I].dicit          = VERUM;

    CREDO_GRADUS("qui gestum facit incipit; alter lingua sua respondet");
    _agere(&s, v, III, SERMO_TEMPUS_DIES, C);
    CREDO_FALSUM(_tacet(&s, I));
    CREDO_VERUM(s.pars == I);
    per (vices = ZEPHYRUM; vices < CC && s.socii[ZEPHYRUM] >= ZEPHYRUM;
         vices++)
    {
        i32 prior = s.pars;

        v[I].dicit         = vices / XL % II == ZEPHYRUM;
        v[ZEPHYRUM].dicit  = !v[I].dicit;
        _agere(&s, v, III, SERMO_TEMPUS_DIES, C);
        si (!(_loquuntur(&s) <= I))
        {
            CREDO_VERUM(FALSUM);
        }
        si (s.pars != prior)
        {
            responsa++;
            CREDO_VERUM(!_tacet(&s, s.pars == II ? ZEPHYRUM : I));
        }
    }
    CREDO_AEQUALIS_I32(responsa, II);
    CREDO_VERUM(s.socii[ZEPHYRUM] == -I);

    CREDO_GRADUS("simul alius lusorem alloquitur: duo, non plures");
    _agere(&s, v, III, SERMO_TEMPUS_DIES, 12000);
    v[II].distantia = 2.0f;
    _agere(&s, v, III, SERMO_TEMPUS_DIES, 300);
    CREDO_FALSUM(_tacet(&s, II));
    CREDO_VERUM(_loquuntur(&s) == II);

    CREDO_GRADUS("discedunt: colloquium abrumpitur");
    v[ZEPHYRUM].socius  = -I;
    v[I].socius         = -I;
    _agere(&s, v, III, SERMO_TEMPUS_DIES, QUADRUM);
    CREDO_VERUM(_tacet(&s, ZEPHYRUM) && _tacet(&s, I));
    sermo_vicanorum_claudere(&s);
}

/* omnis linea omnium sarcinarum: notae rectae, verba in tabula,
 * colloquia in tribus partibus et eadem in omni */
interior vacuum
_sectio_plagulae (
    CredoContextus* c)
{
    SermoVicanorum s;
               i32 k;
               i32 j;
               i32 i;

    CREDO_NECESSE(_parare(&s, c->piscina));
    per (k = ZEPHYRUM; k < s.linguarum; k++)
    {
        SermoLinguae* l = &s.linguae[k];
          SermoBulla* b = &l->voces[ZEPHYRUM].bulla;

        CREDO_MAIOR_I32(l->regularum, XL);
        per (j = ZEPHYRUM; j < l->regularum; j++)
        {
            SermoRegula* r = &l->regulae[j];

            sermo_bullam_dicere(b, r->textus, ZEPHYRUM);
            si (!sermo_bullam_componere(b, l->dicta.verba,
                l->dicta.verborum, 1280, 720))
            {
                imprimere("linea mala: %.*s\n",
                    (integer)r->textus.mensura,
                    (constans character*)r->textus.datum);
                CREDO_VERUM(FALSUM);
            }
            sermo_bullam_vacare(b);
            si (r->genus == SERMO_GENUS_COLLOQUIUM)
            {
                constans SermoLinguae* alia =
                    &s.linguae[(k + I) % s.linguarum];
                                  i32  partes = ZEPHYRUM;

                per (i = ZEPHYRUM; i < alia->regularum; i++)
                {
                    partes += chorda_aequalis(r->titulus,
                        alia->regulae[i].titulus) ? I
                        : ZEPHYRUM;
                }
                si (!(partes == SERMO_PARTES))
                {
            CREDO_VERUM(FALSUM);
                }
            }
        }
    }
    sermo_vicanorum_claudere(&s);

    CREDO_GRADUS("sarcina manca: FALSUM, ceteri loquuntur");
    sermo_vicanorum_incipere(&s, I);
    CREDO_FALSUM(sermo_vicanorum_linguam_addere(&s, LINGUA_LATINA,
        "linguae/nulla", "x.ttf", c->piscina));
    CREDO_AEQUALIS_I32(s.linguarum, ZEPHYRUM);
    sermo_vicanorum_claudere(&s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "singuli", _sectio_singuli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tempora", _sectio_tempora, NIHIL, NIHIL, NIHIL, NIHIL },
    { "colloquium", _sectio_colloquium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagulae", _sectio_plagulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sermo_vicanorum", SECTIONES);
}
