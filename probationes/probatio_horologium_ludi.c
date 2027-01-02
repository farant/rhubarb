/* probatio_horologium_ludi.c - horologium ludi: genera tria, mora
 * quadrorum, finis cursus, census */

#include "latina.h"
#include "credo.h"
#include "horologium_ludi.h"
#include <stdio.h>
#include <string.h>

/* horologium quod probatio ipsa movet */
hic_manens s64 _hora = ZEPHYRUM;

interior s64
_fons (
    vacuum)
{
    redde _hora;
}

/* ante quamque sectionem: horologium probationis ad 0 redit */
interior vacuum
_horam_reponere (
    CredoContextus* c)
{
    (vacuum)c;
    _hora = ZEPHYRUM;
}

interior vacuum
_sectio_tentum (
    CredoContextus* c)
{
    HorologiumLudi h;
               s64 ms      = ZEPHYRUM;
               s64 summa   = ZEPHYRUM;
               s64 initium;
               i32 k;

    (vacuum)c;
    _hora = 1000;
    horologium_ludi_initiare(&h, NIHIL, XVI, _fons);
    horologium_ludi_incipere(&h, II);
    horologium_ludi_tenere(&h);
    initium = horologium_ludi_nunc(&h);
    CREDO_GRADUS("nunc = initium + summa transacta, etiam gradu medio");
    per (k = ZEPHYRUM; k < X; k++)
    {
        _hora += horologium_ludi_mora(&h) + (s64)(k % III);
        CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
        summa += ms;
        CREDO_VERUM(horologium_ludi_nunc(&h) == initium + summa);
        _hora += VII;
        CREDO_VERUM(horologium_ludi_nunc(&h) == initium + summa);
    }
    CREDO_GRADUS("finis tempus verum sequitur");
    CREDO_FALSUM(horologium_ludi_finitum(&h));
    _hora = 3000;
    CREDO_VERUM(horologium_ludi_finitum(&h));
}

interior vacuum
_sectio_verum (
    CredoContextus* c)
{
    HorologiumLudi h;
               s64 ms = 77;

    (vacuum)c;
    CREDO_GRADUS("quadrum primum statim");
    _hora = 50000;
    horologium_ludi_initiare(&h, NIHIL, XVI, _fons);
    CREDO_VERUM(h.genus == HOROLOGIUM_LUDI_VERUM);
    CREDO_VERUM(h.initium == 50000 && h.ludi_initium == 50000);
    _hora = 50100;
    CREDO_VERUM(horologium_ludi_transacta(&h) == C);
    horologium_ludi_incipere(&h, ZEPHYRUM);
    CREDO_VERUM(horologium_ludi_mora(&h) == ZEPHYRUM);
    CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
    CREDO_VERUM(ms == XVI);

    CREDO_GRADUS("deinde mora: ante eam FALSUM et nihil mutatum");
    CREDO_VERUM(horologium_ludi_mora(&h) == XVI);
    _hora  += XV;
    ms     = 77;
    CREDO_VERUM(horologium_ludi_mora(&h) == I);
    CREDO_FALSUM(horologium_ludi_quadrum(&h, &ms));
    CREDO_VERUM(ms == 77);
    _hora++;
    CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
    CREDO_VERUM(ms == XVI);

    CREDO_GRADUS("quadrum tardum tempus totum fert");
    _hora += 250;
    CREDO_VERUM(horologium_ludi_mora(&h) == ZEPHYRUM);
    CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
    CREDO_VERUM(ms == 250);
    CREDO_VERUM(horologium_ludi_nunc(&h) == _hora);

    CREDO_GRADUS("sero expergefactum: serum non accumulatur");
    {
        s64 initium;
        i32 k;

        horologium_ludi_incipere(&h, ZEPHYRUM);
        CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
        initium = _hora;
        per (k = ZEPHYRUM; k < C; k++)
        {
            /* platforma III ms sero redit */
            _hora += horologium_ludi_mora(&h) + III;
            CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
        }
        CREDO_VERUM(_hora - initium == C * XVI + III);

        CREDO_GRADUS("mora una serum: ordo de novo, nihil recuperatur");
        _hora += horologium_ludi_mora(&h) + XVI;
        CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
        CREDO_VERUM(horologium_ludi_mora(&h) == XVI);
    }

    CREDO_GRADUS("sine secundis numquam finitur");
    _hora += 100000000;
    CREDO_FALSUM(horologium_ludi_finitum(&h));

    CREDO_GRADUS("secundae ab 'incipere' minus mora numerantur");
    horologium_ludi_incipere(&h, II);
    _hora += 2000 - XVI - I;
    CREDO_FALSUM(horologium_ludi_finitum(&h));
    _hora++;
    CREDO_VERUM(horologium_ludi_finitum(&h));

    CREDO_GRADUS("fons NIHIL: horologium platformae");
    horologium_ludi_initiare(&h, NIHIL, XVI, NIHIL);
    CREDO_VERUM(horologium_ludi_nunc(&h) >= h.initium);
}

/* quadra @numerus aguntur: opus 'laboris' ms, deinde schirmum (cyclus
 * 'cycli' decimae ms; 0: non exspectat). Redde: ms summa; *brevia =
 * quadra quae propius quam X ms priorem secuta sunt */
interior s64
_simulare (
    HorologiumLudi* h,
               i32  numerus,
               s64  laboris,
               s64  cycli,
               i32* brevia)
{
    s64 initium = _hora;
    s64 ms;
    i32 k;

    *brevia = ZEPHYRUM;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        _hora += horologium_ludi_mora(h);
        si (!horologium_ludi_quadrum(h, &ms))
        {
            redde -I;
        }
        *brevia  += k > ZEPHYRUM && ms < X ? I : ZEPHYRUM;
        _hora    += laboris;
        si (cycli > ZEPHYRUM)
        {
            s64 decimae = _hora * X;

            decimae  += (cycli - decimae % cycli) % cycli;
            _hora    = (decimae + IX) / X;
        }
    }
    redde _hora - initium;
}

/* platformae et schirma: ordo morarum nihil mali facit */
interior vacuum
_sectio_schirma (
    CredoContextus* c)
{
    HorologiumLudi h;
               i32 brevia = ZEPHYRUM;
               s64 summa;
               s64 ms;

    (vacuum)c;
    _hora = 1000;
    horologium_ludi_initiare(&h, NIHIL, XVI, _fons);

    CREDO_GRADUS("schirmum LX: schirmum ipsum gradum dat");
    horologium_ludi_incipere(&h, ZEPHYRUM);
    summa = _simulare(&h, 600, V, 167, &brevia);
    imprimere("    LX: 600 quadra %ld ms, brevia %u\n", (longus)summa,
        brevia);
    CREDO_VERUM(summa >= 9900 && summa <= 10150);
    CREDO_AEQUALIS_I32(brevia, ZEPHYRUM);

    CREDO_GRADUS("schirmum CXX: non celerius quam mora");
    horologium_ludi_incipere(&h, ZEPHYRUM);
    summa = _simulare(&h, 600, V, 83, &brevia);
    imprimere("    CXX: 600 quadra %ld ms, brevia %u\n", (longus)summa,
        brevia);
    CREDO_VERUM(summa >= 9550 && summa <= 10150);

    CREDO_GRADUS("quadra longa: nihil praeter ea, nulla turba");
    horologium_ludi_incipere(&h, ZEPHYRUM);
    summa = _simulare(&h, C, XXV, ZEPHYRUM, &brevia);
    CREDO_VERUM(summa == 2500);
    CREDO_AEQUALIS_I32(brevia, ZEPHYRUM);

    CREDO_GRADUS("post ea quadrum unum ad summum propius venit");
    summa = _simulare(&h, C, II, ZEPHYRUM, &brevia);
    CREDO_VERUM(brevia <= I);
    CREDO_VERUM(summa >= 1550 && summa <= 1600);

    CREDO_GRADUS("machina dormivit: quadrum unum, deinde mora plena");
    _hora += (s64)M * 3600;
    CREDO_VERUM(horologium_ludi_mora(&h) == ZEPHYRUM);
    CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
    CREDO_VERUM(ms >= (s64)M * 3600);
    CREDO_VERUM(horologium_ludi_mora(&h) == XVI);
    CREDO_FALSUM(horologium_ludi_quadrum(&h, &ms));
}

interior vacuum
_sectio_fixum (
    CredoContextus* c)
{
    HorologiumLudi h;
       PassusFixus p;
               s64 ms;
               i32 k;

    (vacuum)c;
    _hora = 9000000;
    CREDO_NECESSE(passus_fixus_initiare(&p, XXV));
    CREDO_NECESSE(passus_fixus_finem_ponere(&p, III));
    horologium_ludi_initiare(&h, &p, XVI, _fons);
    CREDO_VERUM(h.genus == HOROLOGIUM_LUDI_FIXUM);
    CREDO_VERUM(h.ludi_initium == PASSUS_FIXUS_INITIUM);
    CREDO_VERUM(h.initium == 9000000);
    horologium_ludi_incipere(&h, ZEPHYRUM);

    CREDO_GRADUS("tempus verum nihil movet, nihil exspectatur");
    per (k = I; k <= III; k++)
    {
        CREDO_FALSUM(horologium_ludi_finitum(&h));
        CREDO_VERUM(horologium_ludi_mora(&h) == ZEPHYRUM);
        _hora += k * 777;
        CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
        CREDO_VERUM(ms == XXV);
        CREDO_VERUM(horologium_ludi_nunc(&h)
            == PASSUS_FIXUS_INITIUM + (s64)k * XXV);
    }
    CREDO_VERUM(horologium_ludi_finitum(&h));

    CREDO_GRADUS("secundae tempore ludi currunt");
    CREDO_NECESSE(passus_fixus_initiare(&p, D / X));
    horologium_ludi_initiare(&h, &p, XVI, _fons);
    horologium_ludi_incipere(&h, I);
    per (k = ZEPHYRUM; !horologium_ludi_finitum(&h) && k < C; k++)
    {
        CREDO_VERUM(horologium_ludi_quadrum(&h, &ms));
    }
    CREDO_AEQUALIS_I32(k, XX);

    CREDO_GRADUS("passus non activus: verum");
    memset(&p, ZEPHYRUM, magnitudo(p));
    horologium_ludi_initiare(&h, &p, XVI, _fons);
    CREDO_VERUM(h.genus == HOROLOGIUM_LUDI_VERUM);
}

interior vacuum
_sectio_fictum (
    CredoContextus* c)
{
    HorologiumLudi h;

    (vacuum)c;
    _hora = 400;
    horologium_ludi_initiare(&h, NIHIL, XVI, _fons);
    horologium_ludi_fingere(&h);
    CREDO_VERUM(h.genus == HOROLOGIUM_LUDI_FICTUM);
    CREDO_VERUM(horologium_ludi_nunc(&h)
        == HOROLOGIUM_LUDI_FICTI_INITIUM);
    _hora = 700;
    horologium_ludi_fictum_promovere(&h);
    horologium_ludi_fictum_promovere(&h);
    CREDO_VERUM(horologium_ludi_nunc(&h)
        == HOROLOGIUM_LUDI_FICTI_INITIUM + XXXII);
    CREDO_VERUM(horologium_ludi_transacta(&h) == 300);
    CREDO_VERUM(h.ludi_initium == 400);
}

interior vacuum
_sectio_census (
    CredoContextus* c)
{
    QuadrorumCensus q;

    (vacuum)c;
    memset(&q, ZEPHYRUM, magnitudo(q));
    CREDO_VERUM(quadrorum_census_medium(&q) == 0.0);
    CREDO_VERUM(quadrorum_census_medium_praesentationis(&q) == 0.0);
    quadrorum_census_addere(&q, X, IV);
    quadrorum_census_addere(&q, XXX, VI);
    quadrorum_census_addere(&q, V, II);
    quadrorum_census_addere(&q, XV, ZEPHYRUM);
    CREDO_AEQUALIS_I32(q.quadra, IV);
    CREDO_VERUM(q.ms == LX && q.ms_maximum == XXX);
    CREDO_VERUM(quadrorum_census_medium(&q) == 15.0);
    CREDO_VERUM(quadrorum_census_medium_praesentationis(&q) == 3.0);
}

interior vacuum
_sectio_gradus_aequi (
    CredoContextus* c)
{
    GradusAequi g;
            i32 summa = ZEPHYRUM;
            i32 k;

    (vacuum)c;
    gradus_aequi_initiare(&g, LX, V);
    CREDO_GRADUS("decem ms: sex decimae gradus");
    CREDO_AEQUALIS_I32(gradus_aequi_quot(&g, X), ZEPHYRUM);
    CREDO_F32_PROXIMUS(gradus_aequi_pars(&g), 0.6f, 0.0f);
    CREDO_AEQUALIS_I32(gradus_aequi_quot(&g, X), I);
    CREDO_F32_PROXIMUS(gradus_aequi_pars(&g), 0.2f, 0.0f);

    CREDO_GRADUS("in secunda una sexaginta, quocumque quadro");
    gradus_aequi_initiare(&g, LX, V);
    per (k = ZEPHYRUM; k < C + XXV; k++)
    {
        summa += gradus_aequi_quot(&g, VIII);
    }
    CREDO_AEQUALIS_I32(summa, LX);
    CREDO_F32_PROXIMUS(gradus_aequi_pars(&g), 0.0f, 0.0f);

    CREDO_GRADUS("mora longa: maximi, reliquum perit");
    CREDO_AEQUALIS_I32(gradus_aequi_quot(&g, (s64)M * X), V);
    CREDO_F32_PROXIMUS(gradus_aequi_pars(&g), 0.0f, 0.0f);
}

interior vacuum
_sectio_cauda (
    CredoContextus* c)
{
    QuadrorumCauda cauda;
               s64 nunc = M;
               i32 k;

    (vacuum)c;
    memset(&cauda, ZEPHYRUM, magnitudo(cauda));
    CREDO_GRADUS("vacua aut finis unus: nullum medium");
    CREDO_VERUM(quadrorum_cauda_medium(&cauda) == 0.0);
    quadrorum_caudam_addere(&cauda, nunc);
    CREDO_VERUM(quadrorum_cauda_medium(&cauda) == 0.0);

    CREDO_GRADUS("pauca: medium omnium");
    quadrorum_caudam_addere(&cauda, nunc + X);
    quadrorum_caudam_addere(&cauda, nunc + XL);
    CREDO_VERUM(quadrorum_cauda_medium(&cauda) == 20.0);

    CREDO_GRADUS("multa: tarda prima obliviscuntur");
    nunc += XL;
    per (k = ZEPHYRUM; k < CCL; k++)
    {
        nunc += III;
        quadrorum_caudam_addere(&cauda, nunc);
    }
    CREDO_VERUM(quadrorum_cauda_medium(&cauda) == 3.0);
}

interior vacuum
_sectio_tarda (
    CredoContextus* c)
{
    QuadrorumTardi tardi;
               s64 nunc = 5000;

    (vacuum)c;
    memset(&tardi, ZEPHYRUM, magnitudo(tardi));
    CREDO_GRADUS("ante moram nihil numeratur");
    quadrorum_tardos_addere(&tardi, nunc);
    quadrorum_tardos_addere(&tardi, nunc + 400);
    nunc += QUADRORUM_TARDORUM_MORA;
    quadrorum_tardos_addere(&tardi, nunc);
    CREDO_AEQUALIS_I32(tardi.fines, III);
    CREDO_AEQUALIS_I32(tardi.quadra, ZEPHYRUM);
    CREDO_GRADUS("limites ipsi nondum tardi sunt");
    nunc += QUADRUM_TARDUM;
    quadrorum_tardos_addere(&tardi, nunc);
    CREDO_AEQUALIS_I32(tardi.tarda, ZEPHYRUM);
    nunc += QUADRUM_TARDUM + I;
    quadrorum_tardos_addere(&tardi, nunc);
    nunc += QUADRUM_HAERENS;
    quadrorum_tardos_addere(&tardi, nunc);
    nunc += QUADRUM_HAERENS + I;
    quadrorum_tardos_addere(&tardi, nunc);
    CREDO_AEQUALIS_I32(tardi.quadra, IV);
    CREDO_AEQUALIS_I32(tardi.tarda, III);
    CREDO_AEQUALIS_I32(tardi.haerentia, I);
    CREDO_VERUM(tardi.ms_maximum == QUADRUM_HAERENS + I);
    quadrorum_tardos_addere(NIHIL, nunc);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tentum", _sectio_tentum, _horam_reponere, NIHIL, NIHIL, NIHIL },
    { "verum", _sectio_verum, _horam_reponere, NIHIL, NIHIL, NIHIL },
    { "schirma", _sectio_schirma, _horam_reponere, NIHIL, NIHIL,
        NIHIL },
    { "fixum", _sectio_fixum, _horam_reponere, NIHIL, NIHIL, NIHIL },
    { "fictum", _sectio_fictum, _horam_reponere, NIHIL, NIHIL, NIHIL },
    { "census", _sectio_census, _horam_reponere, NIHIL, NIHIL, NIHIL },
    { "cauda", _sectio_cauda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tarda", _sectio_tarda, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gradus aequi", _sectio_gradus_aequi, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("horologium_ludi", SECTIONES);
}
