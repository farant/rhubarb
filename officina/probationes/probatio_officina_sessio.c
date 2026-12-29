/* probatio_officina_sessio.c - Vectis A chunki M4b: sessio nucleus
 *
 * Scenaria: classificatio (quinque genera), reparatio-echo `;`,
 * circuitus positionum (iudicata -> ostensa), verdictum documenti
 * totius (redefinitio-reicit-ad-lineam-veterem C2), religatio in
 * loco, regula elementi unius, macro trans turnos, #include per
 * praebenda. Sine machinula (chunk A).
 */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "sessio.h"
#include "silva.h"   /* forma hospitis figenda */
#include "officina_machinula.h"   /* MACHINULA_* genera halitus */
#include "lectiones.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

interior chorda
_ch (
    constans character* literis,
               Piscina* piscina)
{
    redde chorda_ex_literis(literis, piscina);
}

interior b32
_chorda_continet (
                chorda  textus,
    constans character* acus)
{
    i32 m = (i32)strlen(acus);
    i32 k;

    si (m == ZEPHYRUM || textus.mensura < m)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k + m <= textus.mensura; k++)
    {
        si (memcmp(textus.datum + k, acus, (memoriae_index)m)
            == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* diagnosticum cum codice examinis in relato? */
interior b32
_codicem_habet (
    constans SessioRelatum* r,
                       s32  codex)
{
    s32 k;

    per (k = ZEPHYRUM; k < r->diagnostica_numerus; k++)
    {
        si (r->diagnostica[k].codex == codex)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* radix ex ambitu (olim in praeludio principalis) */
interior constans character*
_radix (vacuum)
{
    constans character* radix = getenv("RHUBARB_RADIX");

    redde radix != NIHIL ? radix : ".";
}

/* configuratio communis sessionum (olim in praeludio principalis):
 * sectio quaeque suam reficit - nulla fixura, nihil commune */
interior vacuum
_configurationem_parare (
    SessioConfiguratio* cfg)
{
    memset(cfg, ZEPHYRUM, magnitudo(SessioConfiguratio));
    cfg->radix           = _radix();
    cfg->cum_posix       = FALSUM;
    cfg->sine_capitibus  = VERUM;
}


/* ==================================================
 * PROBARE: creatio + initus_completus (librae)
 * ================================================== */

interior vacuum
_initum_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
        Sessio* s;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), ZEPHYRUM);

        CREDO_VERUM(sessio_initus_completus(s,
            _ch("integer x = 5;", piscina)));
        CREDO_FALSUM(sessio_initus_completus(s,
            _ch("si (x) {", piscina)));
        CREDO_VERUM(sessio_initus_completus(s,
            _ch("si (x) { x = 1; }", piscina)));
        CREDO_FALSUM(sessio_initus_completus(s,
            _ch("/* apertum", piscina)));
        CREDO_FALSUM(sessio_initus_completus(s,
            _ch("f(1, 2", piscina)));
        CREDO_VERUM(sessio_initus_completus(s,
            _ch("x = \"{ non libra\";", piscina)));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE: classificatio + acceptatio + reparatio
 * ================================================== */

interior vacuum
_genus_turni_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

#ifdef _WIN32
    /* semel in suita: sectiones in Windows omissae NOMINANTUR */
    imprimere("OMISSA: sectiones 'scriptum #! (D2)' et 'clausurae "
        "communes' (lib/filum.c et lib/lectiones.c interpretatas "
        "poscunt: 'caput <windows.h> in hospite windows abest' - "
        "bibliothecae domus in Windows planum proprium, decretum A)\n");
#endif
    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        /* declaratio */
        r = sessio_turnum_offerre(s, _ch("integer x = 5;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_DECLARATIO);
        CREDO_FALSUM(r.reparatum);
        CREDO_AEQUALIS_I32((i32)r.turnus_index, ZEPHYRUM);
        CREDO_VERUM(chorda_aequalis_literis(r.nomen_declaratum, "x"));

        /* sententia-expressionis (assignatio) */
        r = sessio_turnum_offerre(s, _ch("x = x + 1;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_EXPRESSIO);

        /* expressio nuda -> reparatio `;` */
        r = sessio_turnum_offerre(s, _ch("x + 2", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_EXPRESSIO);
        CREDO_VERUM(r.reparatum);
        CREDO_VERUM(r.textus.mensura >= II);
        CREDO_AEQUALIS_I32((i32)r.textus.datum[r.textus.mensura - II],
            (i32)';');

        /* definitio functionis */
        r = sessio_turnum_offerre(s, _ch(
            "integer duplum(integer a) { redde a + a; }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_DEFINITIO);
        CREDO_VERUM(chorda_aequalis_literis(r.nomen_declaratum,
            "duplum"));

        /* sententia (si) */
        r = sessio_turnum_offerre(s, _ch("si (x) { x = duplum(x); }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_SENTENTIA);

        /* directiva + macro trans turnos */
        r = sessio_turnum_offerre(s, _ch("#define BIS(x) ((x)+(x))",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_DIRECTIVA);
        r = sessio_turnum_offerre(s, _ch("BIS(x)", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.reparatum);

        /* documentum: omnes textus in ordine */
        {
            chorda doc = sessio_documentum(s, piscina);

            CREDO_VERUM(_chorda_continet(doc, "integer x = 5;"));
            CREDO_VERUM(_chorda_continet(doc, "duplum"));
            CREDO_VERUM(_chorda_continet(doc, "#define BIS"));
            CREDO_FALSUM(_chorda_continet(doc, "turnus_"));
        }
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), VII);

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE: reiectio (identificator ignotus + syntaxis +
 * multi-elementa) - documentum immotum
 * ================================================== */

interior vacuum
_reiectionem_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch("integer a = 1;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);

        /* identificator ignotus: linea ostensa = 2 (post turnum
         * primum unius lineae) */
        r = sessio_turnum_offerre(s, _ch("ignotum + 1;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_VERUM(r.diagnostica_numerus >= (s32)I);
        CREDO_AEQUALIS_I32(r.diagnostica[ZEPHYRUM].linea, II);
        CREDO_FALSUM(r.diagnostica[ZEPHYRUM].extra_turnum);
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), I);

        /* syntaxis insanabilis */
        r = sessio_turnum_offerre(s, _ch("integer @@@", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), I);

        /* multi-elementa */
        r = sessio_turnum_offerre(s, _ch("integer b; integer c;",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_VERUM(r.diagnostica_numerus >= (s32)I);
        CREDO_VERUM(_chorda_continet(r.diagnostica[ZEPHYRUM].nuntius,
            "multi-elementorum"));
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), I);

        /* corpus compositum = fuga licita */
        r = sessio_turnum_offerre(s, _ch("{ integer b; a = b; }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_SENTENTIA);

        /* initus vacuus */
        r = sessio_turnum_offerre(s, _ch("   ", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE: positiones multi-lineares (circuitus C3)
 * ================================================== */

interior vacuum
_positiones_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch("integer a = 1;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);

        /* turnus trium linearum; malum in linea secunda ->
         * ostensa = 1 (turnus prior) + 1 (linea prima turni) + 1 */
        r = sessio_turnum_offerre(s, _ch("{\nmalum = 1;\n}",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_VERUM(r.diagnostica_numerus >= (s32)I);
        CREDO_AEQUALIS_I32(r.diagnostica[ZEPHYRUM].linea, III);
        CREDO_VERUM(r.diagnostica[ZEPHYRUM].columna >= I);

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE: religatio in loco (substitutio)
 * ================================================== */

interior vacuum
_religationem_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch("integer y = 5;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("y = y + 1;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);

        /* religatio: y = 6 substituit turnum 0 */
        r = sessio_turnum_offerre(s, _ch("integer y = 6;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.substitutus);
        CREDO_AEQUALIS_I32((i32)r.turnus_substitutus, ZEPHYRUM);
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), II);
        {
            chorda doc = sessio_documentum(s, piscina);

            CREDO_VERUM(_chorda_continet(doc, "y = 6"));
            CREDO_FALSUM(_chorda_continet(doc, "y = 5"));
        }

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE: redefinitio reicit ad lineam veterem (C2)
 * ================================================== */

interior vacuum
_lineam_veterem_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch(
            "integer f(integer a) { redde a; }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("f(1);", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);

        /* redefinitio incompatibilis: vocatio turni 1 aegrotat */
        r = sessio_turnum_offerre(s, _ch(
            "integer f(integer a, integer b) { redde a + b; }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_VERUM(r.diagnostica_numerus >= (s32)I);
        {
            b32 extra_inventum = FALSUM;
            s32 k;

            per (k = ZEPHYRUM; k < r.diagnostica_numerus; k++)
            {
                si (   r.diagnostica[k].extra_turnum
                    && r.diagnostica[k].turnus_vetus == (s32)I)
                {
                    extra_inventum = VERUM;
                }
            }
            CREDO_VERUM(extra_inventum);
        }
        /* documentum immotum: f manet una-parametri */
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), II);
        CREDO_VERUM(_chorda_continet(sessio_turnus_textus(s,
            ZEPHYRUM), "redde a;"));

        /* mundus consistens: vocatio iterum accipitur */
        r = sessio_turnum_offerre(s, _ch("f(2);", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);

        /* religatio COMPATIBILIS accipitur (corpus mutatum) */
        r = sessio_turnum_offerre(s, _ch(
            "integer f(integer a) { redde a * 2; }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.substitutus);
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), III);
        CREDO_VERUM(_chorda_continet(sessio_turnus_textus(s,
            ZEPHYRUM), "a * 2"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE B1: persistentia globalium (scriptio-N/lectio-N+1)
 * - LACUNA exploratoris mundi: designata M2, probata HIC
 * ================================================== */

interior vacuum
_globalia_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch("integer g = 7;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("g = g + 35;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.exsecutum);
        r = sessio_turnum_offerre(s, _ch("printf(\"%d\\n\", g);",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, "42\n"));

        /* B2: exit non fatale (vexillum halitus, mundus reusabilis) */
        r = sessio_turnum_offerre(s, _ch("{ exit(3); }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.halitus_genus,
            (i32)MACHINULA_BENE);
        CREDO_VERUM(r.halitus_codex == (s64)III);
        r = sessio_turnum_offerre(s, _ch("printf(\"%d\\n\", g);",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, "42\n"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE B3: recusationes (scripturae + tempus)
 * ================================================== */

interior vacuum
_recusationes_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        /* B3a: iudicium - scriptura cruda vocata = codex XCVII
         * (EXAMEN_CODEX_SCRIPTURA_PRAETERITA, VIOLATIO), ut examen;
         * turnus numquam currit */
        r = sessio_turnum_offerre(s, _ch("{ remove(\"nulla\"); }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_VERUM(_codicem_habet(&r, (s32)XCVII));
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), ZEPHYRUM);

        /* B3b: machinula - per monstratorem functionis (non vocatio
         * nominis: iudicium tacet) recusatio in tempore manet */
        r = sessio_turnum_offerre(s, _ch(
            "{ integer (*f)(constans character*) = remove;"
            " f(\"nulla\"); }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_FALSUM(_codicem_habet(&r, (s32)XCVII));
        CREDO_AEQUALIS_I32((i32)r.halitus_genus,
            (i32)MACHINULA_RECUSATIO);
        CREDO_VERUM(_chorda_continet(r.halitus_nuntius, "recusatum"));
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), ZEPHYRUM);

        r = sessio_turnum_offerre(s, _ch("{ clock(); }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_AEQUALIS_I32((i32)r.halitus_genus,
            (i32)MACHINULA_RECUSATIO);

        sessio_destruere(s);
    }
    /* M5b II.5: descriptores crudi in sessione recusantur (vexillum
     * descriptorum inter vexilla sessionis). Sessio cum POSIX: sine
     * eo 'close' ne declaratum quidem est. */
    {
                    Sessio* s;
             SessioRelatum  r;
        SessioConfiguratio  cfg_posix;

        cfg_posix            = cfg;
        cfg_posix.cum_posix  = VERUM;
        s                    = sessio_creare(piscina, &cfg_posix);
        CREDO_NON_NIHIL(s);
        r = sessio_turnum_offerre(s, _ch(
            "{ integer (*f)(integer) = close; f(-1); }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_AEQUALIS_I32((i32)r.halitus_genus,
            (i32)MACHINULA_RECUSATIO);
        CREDO_VERUM(_chorda_continet(r.halitus_nuntius,
            "close in sessione recusatum"));
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), ZEPHYRUM);
#ifndef _WIN32
        /* M5b II.6: horologium POSIX et fsync item (in Windows
         * aedificata absunt - nihil recusandum) */
        r = sessio_turnum_offerre(s, _ch(
            "{ structura timespec t; clock_gettime(6, &t); }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_AEQUALIS_I32((i32)r.halitus_genus,
            (i32)MACHINULA_RECUSATIO);
        CREDO_VERUM(_chorda_continet(r.halitus_nuntius,
            "clock_gettime in sessione recusatum"));
        r = sessio_turnum_offerre(s, _ch(
            "{ integer (*g)(integer) = fsync; g(-1); }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_VERUM(_chorda_continet(r.halitus_nuntius,
            "fsync in sessione recusatum"));
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), ZEPHYRUM);
#else
        imprimere("OMISSI: gradus clock_gettime et fsync sectionis "
            "'recusationes (B3)' (aedificata in Windows absunt)\n");
#endif /* !_WIN32 */
        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE B4: historia mutata (redefinitio effusionem mutat)
 * ================================================== */

interior vacuum
_historiam_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch(
            "integer f(vacuum) { printf(\"unus\\n\"); redde 1; }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("f();", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, "unus\n"));
        CREDO_AEQUALIS_I32((i32)r.turni_mutati_numerus, ZEPHYRUM);

        /* redefinitio compatibilis: effusio turni 1 mutatur */
        r = sessio_turnum_offerre(s, _ch(
            "integer f(vacuum) { printf(\"duo\\n\"); redde 2; }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.substitutus);
        CREDO_AEQUALIS_I32((i32)r.turni_mutati_numerus, I);
        CREDO_AEQUALIS_I32((i32)r.turni_mutati[ZEPHYRUM], I);
        CREDO_VERUM(chorda_aequalis_literis(
            sessio_turnus_effusio(s, I), "duo\n"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE B5: C8 - vocatio implicita ACCIPITUR iudicio,
 * DECIPULA in replicatione -> reiectio + restitutio mundi
 * ================================================== */

interior vacuum
_decipulam_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch("integer h = 5;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);

        /* implicita: iudicium ACCIPIT (suspectum), replicatio
         * DECIPULAT */
        r = sessio_turnum_offerre(s, _ch("ignota();", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_AEQUALIS_I32((i32)r.halitus_genus,
            (i32)MACHINULA_DECIPULA);
        CREDO_AEQUALIS_I32(sessio_turni_numerus(s), I);

        /* mundus restitutus: turnus sequens vivit */
        r = sessio_turnum_offerre(s, _ch("printf(\"%d\\n\", h);",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, "5\n"));

        /* B6 (interludium): initiator globalis non constans ->
         * SCISSIO AUTOMATICA (declaratio + assignatio) */
        r = sessio_turnum_offerre(s, _ch("integer mala = h + 1;",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.divisum);
        CREDO_VERUM(chorda_aequalis_literis(r.nomen_declaratum,
            "mala"));
        {
            chorda doc = sessio_documentum(s, piscina);

            CREDO_VERUM(_chorda_continet(doc, "integer mala;"));
            CREDO_VERUM(_chorda_continet(doc, "mala = h + 1;"));
        }
        r = sessio_turnum_offerre(s, _ch("mala;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.valor == (s64)VI);

        /* adressa constans LICET (sine scissione) */
        r = sessio_turnum_offerre(s, _ch("integer* adr = &h;",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_FALSUM(r.divisum);

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE B7: bibliotheca vera (piscina demissa in mundum)
 * ================================================== */

interior vacuum
_bibliothecam_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
                               Sessio* s;
                        SessioRelatum  r;
                   SessioConfiguratio  cfg_bibliothecae;
                   constans character* plagulae[] = {
            "lib/piscina.c"
        };

        cfg_bibliothecae = cfg;
        cfg_bibliothecae.sine_capitibus = FALSUM;
        cfg_bibliothecae.cum_posix = VERUM;   /* piscina.c = mmap */
        cfg_bibliothecae.plagulae = plagulae;
        cfg_bibliothecae.plagulae_numerus = I;
        s = sessio_creare(piscina, &cfg_bibliothecae);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch("#include \"piscina.h\"",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("Piscina* p = NIHIL;",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch(
            "{ p = piscina_generare_dynamicum(\"proba\", 4096); }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch(
            "printf(\"%d\\n\", p != NIHIL);", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(chorda_aequalis_literis(r.effusio, "1\n"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE C: transcripta formata (vectis C - formator machinae)
 * ================================================== */

interior vacuum
_transcripta_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;
               chorda  f;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        /* echo declarationis: nomen : typus */
        r = sessio_turnum_offerre(s, _ch("integer x = 5;", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(chorda_aequalis_literis(f, "x : integer\n"));

        /* valor : typus (+ echo reparationis) */
        r = sessio_turnum_offerre(s, _ch("x + 2", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(chorda_aequalis_literis(f,
            "\xE2\x80\xA6 x + 2;\n7 : integer\n"));

        /* V3 VIVUM: f64 per codex (figura bitorum) */
        r = sessio_turnum_offerre(s, _ch(
            "duplex media(duplex a) { redde a / 2; }", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(chorda_aequalis_literis(f, "media : functio\n"));
        r = sessio_turnum_offerre(s, _ch("media(5);", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(chorda_aequalis_literis(f, "2.5 : duplex\n"));

        /* praevisus char* ex memoria regionis */
        r = sessio_turnum_offerre(s, _ch(
            "constans character* salve = \"salve\";", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("salve;", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(_chorda_continet(f,
            "\"salve\" : constans character*"));
        CREDO_VERUM(_chorda_continet(f, "0x"));

        /* insignatus */
        r = sessio_turnum_offerre(s, _ch(
            "insignatus integer u = 7;", piscina));
        CREDO_VERUM(chorda_aequalis_literis(
            sessio_relatum_formare(s, &r, piscina),
            "u : insignatus integer\n"));

        /* effusio ante valorem (programma loquitur primum) */
        r = sessio_turnum_offerre(s, _ch(
            "printf(\"salve!\\n\");", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(chorda_aequalis_literis(f,
            "salve!\n7 : integer\n"));

        /* recusatio formata */
        r = sessio_turnum_offerre(s, _ch("{ clock(); }", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(_chorda_continet(f, "[halitus RECUSATIO]"));
        CREDO_VERUM(_chorda_continet(f, "recusatum"));

        /* diagnosticum formatum */
        r = sessio_turnum_offerre(s, _ch("ignotus_omnino;", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(_chorda_continet(f, "<sessio>:"));
        CREDO_VERUM(_chorda_continet(f, "[violatio]"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE C2: historia mutata formata + sessio plena
 * ================================================== */

interior vacuum
_historiam_formatam_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;
               chorda  f;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch(
            "integer f(vacuum) { printf(\"unus\\n\"); redde 1; }",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("f();", piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(chorda_aequalis_literis(f,
            "unus\n1 : integer\n"));

        r = sessio_turnum_offerre(s, _ch(
            "integer f(vacuum) { printf(\"duo\\n\"); redde 2; }",
            piscina));
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(chorda_aequalis_literis(f,
            "f : functio\nturnus 1: effusio mutata\n"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE D1: recusatio stdin (familia tertia - vectis M4b)
 * ================================================== */

interior vacuum
_recusationem_ingressus_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;
               chorda  f;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch(
            "{ character b[8]; fgets(b, 8, stdin); }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_AEQUALIS_I32((i32)r.halitus_genus,
            (i32)MACHINULA_RECUSATIO);
        f = sessio_relatum_formare(s, &r, piscina);
        CREDO_VERUM(_chorda_continet(f, "stdin"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE D2: scriptum #! (fixum verum, bibliothecae II,
 * scripturae verae) - VECTIS M4b
 * ================================================== */

interior vacuum
_scriptum_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;
    constans character* radix = _radix();

    _configurationem_parare(&cfg);
    {
                               Sessio* s;
                        SessioRelatum  r;
                   SessioConfiguratio  cfg_scripti;
        /* bibliothecae ex #include scripti ipsius (filum.h ->
         * filum.c + lectiones.c + ...) - nulla index manu */
        chorda scriptum;
           s32 recepti;
           s64 codex = -I;

        cfg_scripti = cfg;
        cfg_scripti.sine_capitibus = FALSUM;
        cfg_scripti.cum_posix = VERUM;
        cfg_scripti.sine_recusationibus = VERUM;
        cfg_scripti.plagulae_numerus = ZEPHYRUM;
        s = sessio_creare(piscina, &cfg_scripti);
        CREDO_NON_NIHIL(s);

        {
            character via_scripti[1024];
            FILE* pl;
            long m_l = 0L;
            i8* datum = NIHIL;

            sprintf(via_scripti,
                "%s/officina/probationes/fixa/sessio_scripta/"
                "salutatio.scriptum", radix);
            pl = lectiones_fopen(via_scripti, "rb");
            CREDO_NON_NIHIL(pl);
            fseek(pl, 0L, SEEK_END);
            m_l = ftell(pl);
            fseek(pl, 0L, SEEK_SET);
            datum = piscina_allocare(piscina, (memoriae_index)m_l);
            CREDO_VERUM(fread(datum, I, (memoriae_index)m_l, pl)
                == (memoriae_index)m_l);
            fclose(pl);
            scriptum.datum    = datum;
            scriptum.mensura  = (i32)m_l;
        }

        recepti = sessio_scriptum_offerre(s, scriptum, &r);
        CREDO_AEQUALIS_I32((i32)recepti, IV);   /* 3 directivae + main */
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(sessio_functionem_currere(s, "main", &codex));
        CREDO_VERUM(codex == (s64)ZEPHYRUM);
        {
            /* scriptura VERA facta (recusationes desunt) */
            character via_effectus[1024];
            FILE* pl;

            sprintf(via_effectus,
                "%s/officina/build/salutatio_scripti.txt", radix);
            pl = lectiones_fopen(via_effectus, "rb");
            CREDO_NON_NIHIL(pl);
            si (pl != NIHIL)
            {
                fclose(pl);
            }
        }
        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE D3: circulus serva/aperi (documentum -> sessio
 * recens -> documentum idem) - VECTIS M4b
 * ================================================== */

interior vacuum
_circulum_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
               Sessio* s_a;
               Sessio* s_b;
        SessioRelatum  r;
               chorda  doc_a;
               chorda  doc_b;
                  s32  recepti;

        s_a = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s_a);
        r = sessio_turnum_offerre(s_a, _ch("integer x = 5;",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s_a, _ch(
            "integer duplum(integer a) { redde a + a; }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s_a, _ch("x = duplum(x);",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        doc_a = sessio_documentum(s_a, piscina);
        CREDO_VERUM(doc_a.mensura > ZEPHYRUM);
        /* UNA regio uno tempore: sessio prior destruenda ante
         * exsecutionem alterius (basis fixa regionis) */
        sessio_destruere(s_a);
        s_a = NIHIL;

        s_b = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s_b);
        recepti = sessio_scriptum_offerre(s_b, doc_a, &r);
        CREDO_AEQUALIS_I32((i32)recepti, III);
        doc_b = sessio_documentum(s_b, piscina);
        CREDO_VERUM(chorda_aequalis(doc_a, doc_b));

        /* sessio aperta PERGIT (continuatio interactiva) */
        r = sessio_turnum_offerre(s_b, _ch("x;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.valor == (s64)X);

        sessio_destruere(s_b);
    }
}


/* ==================================================
 * PROBARE D4: exportatio stricta compilat (clang vexillis
 * domus) - VECTIS M4b
 * ================================================== */

interior vacuum
_documentum_strictum_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;
    constans character* radix = _radix();

    _configurationem_parare(&cfg);
    {
               Sessio* s;
        SessioRelatum  r;
               chorda  strictum;
            character  via_export[1024];
            character  imperium[2048];
        FILE* pl;

        s = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);
        r = sessio_turnum_offerre(s, _ch("integer x = 5;", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch(
            "integer duplum(integer a) { redde a + a; }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("x = duplum(x);", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);

        strictum = sessio_documentum_strictum(s, piscina);
        CREDO_VERUM(_chorda_continet(strictum,
            "#include \"latina.h\""));
        CREDO_VERUM(_chorda_continet(strictum,
            "integer turnus_1(void)"));
        CREDO_VERUM(_chorda_continet(strictum,
            "integer principale(vacuum)"));

        sprintf(via_export, "%s/officina/build/strictum_export.c",
            radix);
        pl = lectiones_fopen(via_export, "wb");
        CREDO_NON_NIHIL(pl);
        fwrite(strictum.datum, I, (memoriae_index)strictum.mensura,
            pl);
        fclose(pl);

#ifndef _WIN32
        sprintf(imperium, "clang -std=c89 -pedantic -Wall -Wextra"
            " -Werror -Wconversion -Wsign-conversion -Wcast-qual"
            " -Wstrict-prototypes -Wwrite-strings -Wno-long-long"
            " -I%s/include -c %s -o %s/officina/build/"
            "strictum_export.o", radix, via_export, radix);
        CREDO_AEQUALIS_I32((i32)system(imperium), ZEPHYRUM);
#else
        (vacuum)imperium;
        imprimere("OMISSUS: gradus 'clang -std=c89' sectionis "
            "'exportatio stricta (D4)' (clang in Windows deest; cl "
            "modum C89 strictum non habet)\n");
#endif /* !_WIN32 */

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE: #include per praebenda (capita ambulata)
 * ================================================== */

interior vacuum
_capita_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;

    _configurationem_parare(&cfg);
    {
                    Sessio* s;
             SessioRelatum  r;
        SessioConfiguratio  cfg_capita;

        cfg_capita = cfg;
        cfg_capita.sine_capitibus = FALSUM;
        s = sessio_creare(piscina, &cfg_capita);
        CREDO_NON_NIHIL(s);

        r = sessio_turnum_offerre(s, _ch("#include \"piscina.h\"",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_DIRECTIVA);

        /* chunk B: initiator globalis non-constans reiceretur
         * (demissio) - constans nulla licita */
        r = sessio_turnum_offerre(s, _ch("Piscina* p = NIHIL;",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_AEQUALIS_I32((i32)r.genus,
            (i32)SESSIO_TURNUS_DECLARATIO);
        CREDO_VERUM(chorda_aequalis_literis(r.nomen_declaratum,
            "p"));

        sessio_destruere(s);
    }
}


/* ==================================================
 * PROBARE T3: #include = declaratio bibliothecarum
 * (officina-bibliothecae) - nullae plagulae manu
 * ================================================== */

interior Sessio*
_sessionem_inclusionum (
    Piscina* piscina)
{
    SessioConfiguratio cfg;

    _configurationem_parare(&cfg);
    cfg.sine_capitibus    = FALSUM;
    cfg.cum_posix         = VERUM;   /* piscina.c = mmap */
    cfg.plagulae_numerus  = ZEPHYRUM;
    redde sessio_creare(piscina, &cfg);
}

/* chorda.h inclusum, deinde piscina + chorda vere vocatae */
interior vacuum
_chordam_vocare (
    CredoContextus* c,
            Sessio* s)
{
          Piscina* piscina = c->piscina;
    SessioRelatum  r;

    r = sessio_turnum_offerre(s, _ch("#include \"chorda.h\"",
        piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    r = sessio_turnum_offerre(s, _ch(
        "Piscina* p = piscina_generare_dynamicum(\"t\", 4096);",
        piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    r = sessio_turnum_offerre(s, _ch(
        "chorda c = chorda_ex_literis(\"ave\", p);", piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    r = sessio_turnum_offerre(s, _ch(
        "printf(\"%.*s\", (int)c.mensura, "
        "(constans character*)c.datum);", piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    CREDO_VERUM(chorda_aequalis_literis(r.effusio, "ave"));
    r = sessio_turnum_offerre(s, _ch("c.mensura;", piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    CREDO_VERUM(r.valor_validus);
    CREDO_VERUM(r.valor == (s64)III);
}

interior vacuum
_inclusum_initio_probare (
    CredoContextus* c)
{
    Sessio* s = _sessionem_inclusionum(c->piscina);

    CREDO_NON_NIHIL(s);
    _chordam_vocare(c, s);
    sessio_destruere(s);
}

/* bibliotheca media in sessione: generatio sequens eam nectit */
interior vacuum
_inclusum_medio_probare (
    CredoContextus* c)
{
          Piscina* piscina  = c->piscina;
           Sessio* s        = _sessionem_inclusionum(piscina);
    SessioRelatum  r;

    CREDO_NON_NIHIL(s);
    r = sessio_turnum_offerre(s, _ch("int x = 2;", piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    r = sessio_turnum_offerre(s, _ch("x + 1;", piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    CREDO_VERUM(r.valor == (s64)III);
    _chordam_vocare(c, s);
    sessio_destruere(s);
}

/* caput solum macOS: recusatio clamosa, fons nominatus */
interior vacuum
_inclusum_fenestrae_probare (
    CredoContextus* c)
{
          Piscina* piscina  = c->piscina;
           Sessio* s        = _sessionem_inclusionum(piscina);
    SessioRelatum  r;
              s32  k;
              b32  nominatum = FALSUM;

    CREDO_NON_NIHIL(s);
    r = sessio_turnum_offerre(s, _ch("#include \"fenestra.h\"",
        piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
    per (k = ZEPHYRUM; k < r.diagnostica_numerus; k++)
    {
#ifdef _WIN32
        /* in Windows sessio variantem "windows" onerat (M6 2b.1):
         * fenestra.h corpus habet, lib/fenestra_windows.c, quod
         * <windows.h> includit (caput ibi absens) - bibliotheca
         * demitti nequit et fons NOMINATUR */
        si (_chorda_continet(r.diagnostica[k].nuntius,
                "lib/fenestra_windows.c"))
#else
        si (_chorda_continet(r.diagnostica[k].nuntius,
                "lib/fenestra_macos.m"))
#endif
        {
            nominatum = VERUM;
        }
    }
    si (!nominatum)
    {
        per (k = ZEPHYRUM; k < r.diagnostica_numerus; k++)
        {
            imprimere("  diagnosticum: %.*s\n",
                (integer)r.diagnostica[k].nuntius.mensura,
                (constans character*)r.diagnostica[k].nuntius.datum);
        }
    }
    CREDO_VERUM(nominatum);
    sessio_destruere(s);
}

/* chorda.h et filum.h clausuram communem habent (chorda.c,
 * piscina.c): semel onerata - aliter nexus duplicata recusaret */
interior vacuum
_clausuras_communes_probare (
    CredoContextus* c)
{
          Piscina* piscina  = c->piscina;
           Sessio* s        = _sessionem_inclusionum(piscina);
    SessioRelatum  r;

    CREDO_NON_NIHIL(s);
    r = sessio_turnum_offerre(s, _ch("#include \"chorda.h\"",
        piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    r = sessio_turnum_offerre(s, _ch("#include \"filum.h\"",
        piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    /* plagula VERA (olim "/": fopen directorii in POSIX succedit,
     * in Windows numquam) */
    r = sessio_turnum_offerre(s, _ch(
        "filum_existit(\"lib/filum.c\");", piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    CREDO_VERUM(r.valor_validus);
    CREDO_VERUM(r.valor == (s64)I);
    sessio_destruere(s);
}

/* caput sine implementatione: nihil onerandum, turnus acceptus */
interior vacuum
_caput_solum_probare (
    CredoContextus* c)
{
          Piscina* piscina  = c->piscina;
           Sessio* s        = _sessionem_inclusionum(piscina);
    SessioRelatum  r;

    CREDO_NON_NIHIL(s);
    r = sessio_turnum_offerre(s, _ch("#include \"latina.h\"",
        piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    r = sessio_turnum_offerre(s, _ch("integer y = 4;", piscina));
    CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
    r = sessio_turnum_offerre(s, _ch("y;", piscina));
    CREDO_VERUM(r.valor == (s64)IV);
    sessio_destruere(s);
}

/* BIBLIOTHECAE DOMUS SUB HOSPITE WINDOWS (M6 2b.2), in omni hospite:
 * sessio cum cfg.hospes "windows" variantem "windows" onerat et
 * corpora Windows bibliothecarum nuclei DEMITTIT - quaeque
 * '#include "x.h"' acceptatur. Ante declarationes windows.h corpus
 * primum quod <windows.h> poscit demitti non poterat. Nihil hic
 * VOCATUR (aedificata Win32 opus III et IV sunt): demissio sola. */
interior vacuum
_bibliothecas_windows_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;
                Sessio* s;
         SessioRelatum  r;
                   s32  k;
                   s32  d;
    constans character* constans capita[] = {
        "#include \"piscina.h\"",
        "#include \"chorda.h\"",
        "#include \"memoria_processus.h\"",
        "#include \"credo.h\"",
        "#include \"lectiones.h\"",
        "#include \"via.h\"",
        "#include \"filum.h\"",
        "#include \"iter_directoria.h\""
    };

    CREDO_VERUM(silva_c89_formam_hospitis_ponere("windows"));
    CREDO_VERUM(machinula_tabulam_hospitis_ponere("windows"));
    per (k = ZEPHYRUM; k < (s32)(magnitudo(capita)
        / magnitudo(capita[0]));
         k++)
    {
        _configurationem_parare(&cfg);
        cfg.sine_capitibus  = FALSUM;
        cfg.cum_posix       = VERUM;
        cfg.hospes          = "windows";
        s                   = sessio_creare(piscina, &cfg);
        CREDO_NON_NIHIL(s);
        si (s == NIHIL)
        {
            perge;
        }
        r = sessio_turnum_offerre(s, _ch(capita[k], piscina));
        si (r.verdictum != SESSIO_ACCEPTUM)
        {
            imprimere("  %s:\n", capita[k]);
            per (d = ZEPHYRUM; d < r.diagnostica_numerus
                && d < VIII; d++)
            {
                imprimere("    %.*s\n",
                    (integer)r.diagnostica[d].nuntius.mensura,
                    (constans character*)
                        r.diagnostica[d].nuntius.datum);
            }
        }
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        sessio_destruere(s);
    }
    /* acceptatio sola nihil probat: plagula quae caput ABSENS
     * includit ut stipula demittitur (functio quaeque in introitu
     * sistit). Ergo (I) formae certificatae sub cl: HANDLE VIII,
     * WIN32_FIND_DATAA CCCXX; (II) functio PURA plagulae quae
     * <windows.h> includit (lib/via.c) revera currit */
    _configurationem_parare(&cfg);
    cfg.sine_capitibus  = FALSUM;
    cfg.cum_posix       = VERUM;
    cfg.hospes          = "windows";
    s                   = sessio_creare(piscina, &cfg);
    CREDO_NON_NIHIL(s);
    si (s != NIHIL)
    {
        r = sessio_turnum_offerre(s, _ch("#include <windows.h>",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("sizeof(HANDLE);", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.valor == (s64)VIII);
        r = sessio_turnum_offerre(s, _ch("sizeof(WIN32_FIND_DATAA);",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.valor == (s64)CCCXX);
        r = sessio_turnum_offerre(s, _ch("#include \"via.h\"",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch(
            "Piscina* pp = piscina_generare_dynamicum(\"w\", 4096);",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch(
            "via_est_absoluta(chorda_ex_literis(\"/abc\", pp));",
            piscina));
        si (r.verdictum != SESSIO_ACCEPTUM)
        {
            imprimere("  via_est_absoluta: %.*s\n",
                (integer)r.halitus_nuntius.mensura,
                (constans character*)r.halitus_nuntius.datum);
        }
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.valor == (s64)I);
        sessio_destruere(s);
    }
    (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
    (vacuum)silva_c89_formam_hospitis_ponere(NIHIL);
}

/* M6 II.7b: caput quod lexicon hospitis 'abest' dicit in sessione
 * NOMINE recusatur. cfg.hospes "windows" (forma et tabula
 * aedificatorum item fixae), ergo in OMNI hospite probatur; sine
 * hospite nominato in macOS idem programma currit. */
interior vacuum
_capita_absentia_probare (
    CredoContextus* c)
{
               Piscina* piscina = c->piscina;
    SessioConfiguratio  cfg;
                Sessio* s;
         SessioRelatum  r;

    _configurationem_parare(&cfg);
    cfg.cum_posix  = VERUM;
    cfg.hospes     = "windows";
    CREDO_VERUM(silva_c89_formam_hospitis_ponere("windows"));
    CREDO_VERUM(machinula_tabulam_hospitis_ponere("windows"));
    s = sessio_creare(piscina, &cfg);
    CREDO_NON_NIHIL(s);
    si (s != NIHIL)
    {
        r = sessio_turnum_offerre(s, _ch("#include <unistd.h>",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch(
            "integer tria(vacuum) { redde 3; }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("tria();", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_REIECTUM);
        CREDO_VERUM(_chorda_continet(r.halitus_nuntius,
            "<unistd.h>"));
        CREDO_VERUM(_chorda_continet(r.halitus_nuntius, "windows"));
        CREDO_VERUM(_chorda_continet(r.halitus_nuntius, "abest"));
        sessio_destruere(s);
    }
    (vacuum)machinula_tabulam_hospitis_ponere(NIHIL);
    (vacuum)silva_c89_formam_hospitis_ponere(NIHIL);

    /* hospes "macos" (supplemento caret): index vacuatur, idem
     * currit */
    cfg.hospes = "macos";
#ifndef _WIN32
    s = sessio_creare(piscina, &cfg);
    CREDO_NON_NIHIL(s);
    si (s != NIHIL)
    {
        r = sessio_turnum_offerre(s, _ch("#include <unistd.h>",
            piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch(
            "integer tria(vacuum) { redde 3; }", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        r = sessio_turnum_offerre(s, _ch("tria();", piscina));
        CREDO_AEQUALIS_I32((i32)r.verdictum, (i32)SESSIO_ACCEPTUM);
        CREDO_VERUM(r.valor == (s64)III);
        sessio_destruere(s);
    }
#endif
}

/* Sectio PRIMA apicem vitae processus tollit: sessio arenas
 * effimeras CCLVI MiB et LXIV MiB per malloc petit. In POSIX paginae
 * non tactae non numerantur; mensura Windows (PeakPagefileUsage)
 * pignus totum numerat - ibi 398.8 MiB mensum contra tectum CCLVI.
 * Causa ex magnitudinibus arenarum COLLECTA, non separatim mensa. */
#ifdef _WIN32
#define SIGNUM_SECTIONIS_PRIMAE "gravis"
#else
#define SIGNUM_SECTIONIS_PRIMAE NIHIL
#endif

hic_manens constans CredoSectio SECTIONES[] = {
    { "creatio + initus_completus", _initum_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "classificatio + reparatio", _genus_turni_probare, NIHIL,
        NIHIL, SIGNUM_SECTIONIS_PRIMAE, NIHIL },
    { "reiectio", _reiectionem_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "positiones multi-lineares", _positiones_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "religatio in loco", _religationem_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "redefinitio ad lineam veterem", _lineam_veterem_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "persistentia globalium (B1)", _globalia_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
    { "recusationes (B3)", _recusationes_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "historia mutata (B4)", _historiam_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "C8 decipula + restitutio (B5)", _decipulam_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "bibliotheca vera (B7)", _bibliothecam_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "transcripta formata (C)", _transcripta_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "historia mutata formata (C2)", _historiam_formatam_probare,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusatio stdin (D1)", _recusationem_ingressus_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
#ifndef _WIN32
    { "scriptum #! (D2)", _scriptum_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
#endif
    { "circulus serva/aperi (D3)", _circulum_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "exportatio stricta (D4)", _documentum_strictum_probare, NIHIL,
        NIHIL,
        NIHIL, NIHIL },
    { "#include per praebenda", _capita_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "#include initio", _inclusum_initio_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "#include medio", _inclusum_medio_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "#include fenestra", _inclusum_fenestrae_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
#ifndef _WIN32
    { "clausurae communes", _clausuras_communes_probare, NIHIL,
        NIHIL, NIHIL, NIHIL },
#endif
    { "caput solum", _caput_solum_probare, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "bibliothecae domus (hospes windows)",
      _bibliothecas_windows_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "capita absentia (hospes windows)", _capita_absentia_probare,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("officina_sessio", SECTIONES);
}
