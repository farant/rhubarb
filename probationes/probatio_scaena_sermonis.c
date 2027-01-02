/* probatio_scaena_sermonis.c - scaena sermonis: premens lineam complet,
 * deinde proximam vocat; omittens finit; bulla ab initio tenta nihil
 * facit. Capsa et textus intra tabulam manent; omnis persona loquitur */

#include "latina.h"
#include "commilito.h"
#include "commilito_sermones.h"
#include "credo.h"
#include "personae_ludi.h"
#include "piscina.h"
#include "scaena_sermonis.h"
#include "scaena_sermonis_tabula.h"
#include "tabula_pixelorum.h"
#include "delineare_mandata.h"
#include <string.h>

#define LATITUDO   320u
#define ALTITUDO   180u
#define SEMINA     2000u
/* litterae in linea capsae; lineae supra monitum */
#define LINEA      XXXII
#define LINEAE     VI

interior vacuum
_duas_partes (
    ScaenaSermonis* s)
{
    scaena_sermonis_incipere(s);
    CREDO_VERUM(scaena_sermonis_addere(s, III, "Fox", "Hello there.",
        ""));
    CREDO_VERUM(scaena_sermonis_addere(s, III, "Fox", "Come on!",
        "Bow"));
}

interior vacuum
_sectio_premens (
    CredoContextus* c)
{
    ScaenaSermonis s;
               i32 k;

    (vacuum)c;
    _duas_partes(&s);
    CREDO_VERUM(scaena_sermonis_agitur(&s));
    CREDO_VERUM(scaena_sermonis_pars(&s) == NIHIL);
    /* bullae ab initio tentae */
    per (k = ZEPHYRUM; k < X; k++)
    {
        scaena_sermonis_gradi(&s, VERUM, VERUM);
    }
    CREDO_VERUM(s.phasis == SCAENA_SERMONIS_INTRAT);
    scaena_sermonis_incitare(&s);
    CREDO_VERUM(s.phasis == SCAENA_SERMONIS_LOQUITUR);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        scaena_sermonis_gradi(&s, FALSUM, FALSUM);
    }
    CREDO_VERUM(scaena_sermonis_loquitur(&s));
    CREDO_VERUM(s.litterae > ZEPHYRUM && s.litterae < XII);
    /* prima vis totam lineam ostendit, altera pergit */
    scaena_sermonis_gradi(&s, VERUM, FALSUM);
    CREDO_VERUM(scaena_sermonis_finita(&s));
    CREDO_AEQUALIS_I32(s.currens, ZEPHYRUM);
    scaena_sermonis_gradi(&s, VERUM, FALSUM);
    CREDO_AEQUALIS_I32(s.currens, ZEPHYRUM);
    scaena_sermonis_gradi(&s, FALSUM, FALSUM);
    scaena_sermonis_gradi(&s, VERUM, FALSUM);
    CREDO_AEQUALIS_I32(s.currens, I);
    CREDO_AEQUALIS_I32(s.litterae, ZEPHYRUM);
    CREDO_VERUM(strcmp(scaena_sermonis_pars(&s)->additum, "Bow")
        == ZEPHYRUM);
    scaena_sermonis_gradi(&s, FALSUM, FALSUM);
    scaena_sermonis_gradi(&s, VERUM, FALSUM);
    scaena_sermonis_gradi(&s, FALSUM, FALSUM);
    scaena_sermonis_gradi(&s, VERUM, FALSUM);
    CREDO_VERUM(s.phasis == SCAENA_SERMONIS_EXIT);
    per (k = ZEPHYRUM; k < SCAENAE_SERMONIS_APERITUR; k++)
    {
        CREDO_VERUM(scaena_sermonis_agitur(&s));
        scaena_sermonis_gradi(&s, FALSUM, FALSUM);
    }
    CREDO_FALSUM(scaena_sermonis_agitur(&s));
}

interior vacuum
_sectio_omittens (
    CredoContextus* c)
{
    ScaenaSermonis s;
               i32 k;

    (vacuum)c;
    _duas_partes(&s);
    scaena_sermonis_gradi(&s, FALSUM, FALSUM);
    scaena_sermonis_gradi(&s, FALSUM, VERUM);
    CREDO_FALSUM(scaena_sermonis_agitur(&s));
    _duas_partes(&s);
    scaena_sermonis_incitare(&s);
    scaena_sermonis_gradi(&s, FALSUM, FALSUM);
    scaena_sermonis_gradi(&s, FALSUM, VERUM);
    CREDO_VERUM(s.phasis == SCAENA_SERMONIS_EXIT);
    /* automaton ipsum ad finem pervenit */
    _duas_partes(&s);
    scaena_sermonis_incitare(&s);
    per (k = ZEPHYRUM; k < M && scaena_sermonis_agitur(&s); k++)
    {
        scaena_sermonis_gradi(&s, scaena_sermonis_automaton(&s),
            FALSUM);
    }
    CREDO_FALSUM(scaena_sermonis_agitur(&s));
    /* scaena vacua non haeret */
    scaena_sermonis_incipere(&s);
    scaena_sermonis_incitare(&s);
    CREDO_FALSUM(scaena_sermonis_agitur(&s));
}

/* quot lineae capsae */
interior i32
_lineas_numerare (
    constans character* textus)
{
    i32 numerus = ZEPHYRUM;
    i32 k       = ZEPHYRUM;

    dum (textus[k])
    {
        i32 proxima;
        i32 finis = scaena_sermonis_lineam_rumpere(textus + k, LINEA,
            &proxima);

        CREDO_VERUM(finis <= LINEA && proxima > ZEPHYRUM);
        k += proxima;
        numerus++;
    }
    redde numerus;
}

/* omnis persona, omne genus: tres partes quae capsam non excedunt */
interior vacuum
_sectio_personae (
    CredoContextus* c)
{
    i32 visae = ZEPHYRUM;
    i32 summa = ZEPHYRUM;
    i32 n;
    i32 k;

    (vacuum)c;
    per (n = ZEPHYRUM; n < SEMINA; n++)
    {
             Commilito a;
        ScaenaSermonis s;

        commilito_incipere(&a, (i64)n, PERSONAE_LUDI, n
            % PERSONAE_LUDI, COMMILITO_PUNCTA);
        scaena_sermonis_incipere(&s);
        commilito_sermones_addere(&s, &a, (i64)n);
        CREDO_AEQUALIS_I32(s.partium, III);
        CREDO_VERUM(strlen(s.partes[I].additum) > ZEPHYRUM);
        per (k = ZEPHYRUM; k < s.partium; k++)
        {
            i32 lineae = _lineas_numerare(s.partes[k].textus)
                + _lineas_numerare(s.partes[k].additum);

            CREDO_AEQUALIS_I32(s.partes[k].quis, a.persona);
            summa = lineae > summa ? lineae : summa;
        }
        visae |= (i32)I << a.persona;
    }
    CREDO_AEQUALIS_I32(visae, ((i32)I << PERSONAE_LUDI) - I);
    CREDO_VERUM(summa <= LINEAE);
}

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
             TabulaPixelorum* t = tabula_pixelorum_creare_nuda(
                 c->piscina, LATITUDO, ALTITUDO);
              ScaenaSermonis  s;
    ScaenaSermonisFenestella  f;
                         i32  k;

    CREDO_NON_NIHIL(t);
    si (!t)
    {
        redde;
    }
    _duas_partes(&s);
    scaena_sermonis_pingere(&s, t, c->piscina, 0x00B8663Au, "J", &f);
    CREDO_AEQUALIS_I32(f.latitudo, ZEPHYRUM);
    scaena_sermonis_incitare(&s);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        scaena_sermonis_gradi(&s, FALSUM, FALSUM);
        scaena_sermonis_pingere(&s, t, c->piscina, 0x00B8663Au, "J",
            &f);
    }
    CREDO_VERUM(f.latitudo > LXXX && f.altitudo > LXXX);
    CREDO_VERUM(f.x + f.latitudo <= LATITUDO);
    CREDO_VERUM(f.y + f.altitudo <= ALTITUDO);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "premens", _sectio_premens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "omittens", _sectio_omittens, NIHIL, NIHIL, NIHIL, NIHIL },
    { "personae", _sectio_personae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("scaena_sermonis", SECTIONES);
}
