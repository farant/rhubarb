/* probatio_sermo_mercatoris.c - quid mercator quando dicat, et ubi
 * bulla stet (pictura ipsa: probatio_loquela, probatio_lamina) */
#include "latina.h"
#include "sermo_mercatoris.h"
#include "piscina.h"
#include "credo.h"
#include <string.h>

#define SARCINA  "linguae/iaponica"
#define QUADRUM  50              /* ms */

/* tempus transit; linea nova componitur ut pictor faceret */
interior vacuum
_agere (
          SermoMercatoris* s,
     constans SermoStatus* q,
                      i32  ms)
{
    dum (ms >= QUADRUM)
    {
        sermo_mercatoris_gradui(s, q, QUADRUM);
        si (s->bulla.componenda && s->linea != SERMO_NULLA)
        {
            (vacuum)sermo_bullam_componere(&s->bulla, s->dicta.verba,
                s->dicta.verborum, 1280, 720);
        }
        ms -= QUADRUM;
    }
}

interior b32
_dicit (
    constans SermoMercatoris* s,
          constans character* pars)
{
    redde strstr(sermo_bullae_textus(&s->bulla), pars) != NIHIL;
}

interior SermoStatus
_status (
    f32 distantia)
{
    SermoStatus q;

    memset(&q, ZEPHYRUM, magnitudo(q));
    q.locus      = VII;
    q.distantia  = distantia;
    redde q;
}

interior vacuum
_sectio_salutatio (
    CredoContextus* c)
{
    SermoMercatoris s;
        SermoStatus q = _status(9.0f);

    CREDO_NECESSE(sermo_mercatoris_incipere(&s, SARCINA, c->piscina));
    CREDO_GRADUS("longe tacet, accedentem semel salutat, deinde"
        " narrat");
    _agere(&s, &q, M);
    CREDO_VERUM(s.linea == SERMO_NULLA);
    q.distantia = 6.0f;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_AVE);
    _agere(&s, &q, 8500);
    CREDO_VERUM(s.linea == SERMO_NULLA);
    _agere(&s, &q, 6000);
    CREDO_VERUM(s.linea == SERMO_CORVI);

    CREDO_GRADUS("abiens et rediens: prope non iterum, longe iterum");
    q.distantia = 12.0f;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_NULLA);
    q.distantia = 5.0f;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_NULLA);
    q.distantia = 15.0f;
    _agere(&s, &q, C);
    q.distantia = 5.0f;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_AVE);

    CREDO_GRADUS("pluit: ad ignem vocat");
    s.consilia  = ZEPHYRUM;
    q.pluit     = VERUM;
    _agere(&s, &q, 15000);
    CREDO_VERUM(s.linea == SERMO_PLUVIA);
    CREDO_GRADUS("mercator alius");
    q.locus = VIII;
    _agere(&s, &q, L);
    CREDO_VERUM(s.linea == SERMO_PLUVIA || s.linea == SERMO_AVE);
    sermo_mercatoris_claudere(&s);
}

interior vacuum
_sectio_hypogeum (
    CredoContextus* c)
{
    SermoMercatoris s;
        SermoStatus q = _status(5.0f);

    CREDO_NECESSE(sermo_mercatoris_incipere(&s, SARCINA, c->piscina));
    q.in_hypogeo  = VERUM;
    q.pluit       = VERUM;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_AVE);
    CREDO_GRADUS("intus de loco narrat, non de caelo aut corvis");
    _agere(&s, &q, 15000);
    CREDO_VERUM(s.linea == SERMO_TENEBRAE);
    CREDO_GRADUS("linea finita pallescit, deinde abest");
    dum (s.linea != SERMO_NULLA)
    {
        _agere(&s, &q, QUADRUM);
    }
    CREDO_VERUM(s.bulla.patet);
    CREDO_VERUM(s.bulla.evanescit > ZEPHYRUM);
    CREDO_FALSUM(sermo_bulla_finita(&s.bulla));
    _agere(&s, &q, 400);
    CREDO_FALSUM(s.bulla.patet);
    _agere(&s, &q, 7000);
    CREDO_VERUM(s.linea == SERMO_FORAMEN);
    _agere(&s, &q, 14000);
    CREDO_VERUM(s.linea == SERMO_GIGAS);
    CREDO_GRADUS("taberna intus ut foris");
    q.ad_mercem  = VERUM;
    q.merx       = PECULIUM_PINNA;
    q.pretium    = 60;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_PRETIUM);
    sermo_mercatoris_claudere(&s);
}

interior vacuum
_sectio_merces (
    CredoContextus* c)
{
    SermoMercatoris s;
        SermoStatus q = _status(3.0f);

    CREDO_NECESSE(sermo_mercatoris_incipere(&s, SARCINA, c->piscina));
    q.ad_mercem  = VERUM;
    q.merx       = PECULIUM_CRYSTALLUS;
    q.pretium    = 35;
    q.nummi      = 40;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_PRETIUM);
    CREDO_VERUM(_dicit(&s, "]35["));
    _agere(&s, &q, 20000);
    CREDO_VERUM(s.linea == SERMO_PRETIUM);

    CREDO_GRADUS("merx alia: pretium novum; pauperi consilium");
    q.merx     = PECULIUM_PINNA;
    q.pretium  = 60;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_PRETIUM);
    CREDO_VERUM(_dicit(&s, "]60["));
    _agere(&s, &q, 6000);
    CREDO_VERUM(s.linea == SERMO_PAUPER);

    CREDO_GRADUS("calcei laudantur, deinde pretium");
    q.merx     = PECULIUM_CALCEI;
    q.pretium  = 24;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_CALCEI);
    _agere(&s, &q, 5000);
    CREDO_VERUM(s.linea == SERMO_PRETIUM);
    CREDO_VERUM(_dicit(&s, "]24["));

    CREDO_GRADUS("emptum: gratias, deinde tacet");
    q.ad_mercem  = FALSUM;
    q.pretium    = ZEPHYRUM;
    q.venditae   = I;
    _agere(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_GRATIAS);
    _agere(&s, &q, 8000);
    CREDO_VERUM(s.linea != SERMO_GRATIAS);
    sermo_mercatoris_claudere(&s);
    CREDO_FALSUM(s.valet);
}

interior vacuum
_sectio_discere (
    CredoContextus* c)
{
    SermoMercatoris s;
        SermoStatus q = _status(3.0f);
           Eruditio e;

    CREDO_FALSUM(sermo_mercatoris_incipere(&s, "linguae/nulla",
        c->piscina));
    sermo_mercatoris_gradui(&s, &q, C);
    CREDO_VERUM(s.linea == SERMO_NULLA);
    CREDO_NECESSE(sermo_mercatoris_incipere(&s, SARCINA, c->piscina));
    CREDO_GRADUS("linea quae iam dicitur statim explicatur");
    _agere(&s, &q, C);
    CREDO_VERUM(s.bulla.patet && !s.bulla.componenda);
    eruditio_incipere(&e);
    CREDO_VERUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA,
        chorda_ex_literis("glans", c->piscina)));
    CREDO_VERUM(eruditio_signum_discere(&e, LINGUA_IAPONICA, V));
    sermo_eruditionem_ponere(&s, &e);
    CREDO_VERUM(s.bulla.componenda);
    s.bulla.componenda = FALSUM;
    sermo_eruditionem_ponere(&s, &e);
    CREDO_FALSUM(s.bulla.componenda);
    CREDO_VERUM(s.dicta.verba[dicta_verbum_invenire(&s.dicta,
        chorda_ex_literis("glans", c->piscina))].inventum);
    CREDO_FALSUM(s.dicta.verba[dicta_verbum_invenire(&s.dicta,
        chorda_ex_literis("melis", c->piscina))].inventum);
    CREDO_VERUM(kana_scita(&s.kana, V));
    CREDO_FALSUM(kana_scita(&s.kana, VI));
    sermo_mercatoris_claudere(&s);
}

interior vacuum
_sectio_locus (
    CredoContextus* c)
{
    StatuaOculus o;
             s32 x;
             s32 y;

    (vacuum)c;
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus   = stereometria_vector(0.0f, 2.0f, 6.0f);
    o.campus  = 40.0f;
    o.prope   = 0.1f;
    CREDO_VERUM(sermo_in_schirmum(&o, stereometria_vector(0.0f, 2.0f,
        0.0f), 1280, 720, &x, &y));
    CREDO_VERUM(x == 640 && y == 360);
    CREDO_VERUM(sermo_in_schirmum(&o, stereometria_vector(1.0f, 3.0f,
        0.0f), 1280, 720, &x, &y));
    CREDO_VERUM(x > 640 && y < 360);
    CREDO_FALSUM(sermo_in_schirmum(&o, stereometria_vector(0.0f, 2.0f,
        9.0f), 1280, 720, &x, &y));

    CREDO_GRADUS("bulla capiti haeret, in marginibus manet");
    sermo_bullam_locare(640, 400, 100, 80, 200, 81, 1280, 720, &x, &y);
    CREDO_VERUM(x == 540 && y == 320);
    sermo_bullam_locare(10, 20, 100, 80, 200, 81, 1280, 720, &x, &y);
    CREDO_VERUM(x == ZEPHYRUM && y == ZEPHYRUM);
    sermo_bullam_locare(1275, 719, 100, 80, 200, 81, 1280, 720, &x,
        &y);
    CREDO_VERUM(x == 1080 && y == 639);
}

interior vacuum
_sectio_sarcina (
    CredoContextus* c)
{
    constans character* via;

    CREDO_GRADUS("hic primum, quodcumque programma est");
    via = sermo_sarcinam_invenire(SARCINA, "alibi/bin/ludus",
        c->piscina);
    CREDO_NECESSE(via != NIHIL);
    CREDO_LITERAE_AEQUALES(via, SARCINA);
    CREDO_VERUM(sermo_sarcinam_invenire(SARCINA, NIHIL, c->piscina)
        != NIHIL);

    CREDO_GRADUS("iuxta programma, et supra id");
    via = sermo_sarcinam_invenire("iaponica", "linguae/ludus",
        c->piscina);
    CREDO_NECESSE(via != NIHIL);
    CREDO_LITERAE_AEQUALES(via, "linguae/iaponica");
    via = sermo_sarcinam_invenire("iaponica",
        "linguae/iaponica/ludus", c->piscina);
    CREDO_NECESSE(via != NIHIL);
    CREDO_LITERAE_AEQUALES(via, "linguae/iaponica/../iaponica");

    CREDO_GRADUS("nusquam");
    CREDO_NIHIL(sermo_sarcinam_invenire("linguae/nulla",
        "bin/ludus", c->piscina));
    CREDO_NIHIL(sermo_sarcinam_invenire("iaponica", "ludus",
        c->piscina));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "salutatio", _sectio_salutatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "hypogeum", _sectio_hypogeum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "merces", _sectio_merces, NIHIL, NIHIL, NIHIL, NIHIL },
    { "discere", _sectio_discere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sarcina", _sectio_sarcina, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locus", _sectio_locus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sermo_mercatoris", SECTIONES);
}
