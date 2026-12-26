/* lexicon.c - lexicon systematis POSIX quod officina in hospite
 * adhibet, in stdout (officina M6 I.4)
 *
 * Textus communis (silva/fontes/systema_posix.h) cum supplemento
 * hospitis compositus (silva_lexicon_hospitis_componere) - idem
 * textus quem cursor, fusor et interpretare onerant. Auspex_posix
 * hunc textum in Linux contra capita vera certificat; homini
 * monstrat quid interpres de hospite credat.
 *
 * -hospes <titulus>: lexicon hospitis alterius (macos, linux) -
 *   textus solus; certificatio capita illius hospitis poscit.
 *
 * Textus in stdout; linea una summae in stderr:
 *   lexicon: hospes <h>, <N> sectiones nondum
 *
 * Usus: ./officina/lexicon.sh [-hospes <titulus>]
 *           (ex radice repositorii)
 * Exitus: 0 = bene | 2 = usus, plagula absens aut compositio recusata
 */

#include "postulata_posix.h"
#include "piscina.h"
#include "lectiones.h"
#include "silva.h"

#include <stdio.h>
#include <string.h>

/* plagulam totam in piscinam legere; NIHIL si legi nequit */
hic_manens character*
_lexici_plagulam_legere (
               Piscina* piscina,
    constans character* via,
                  long* mensura_fructus)
{
         FILE* pl = lectiones_fopen(via, "rb");
         long  mensura;
    character* fons;

    si (pl == NIHIL)
    {
        redde NIHIL;
    }
    fseek(pl, 0L, SEEK_END);
    mensura = ftell(pl);
    fseek(pl, 0L, SEEK_SET);
    fons = (character*)piscina_allocare(piscina,
        (memoriae_index)(mensura + 1L));
    si (   fons == NIHIL
        || fread(fons, I, (memoriae_index)mensura, pl)
            != (memoriae_index)mensura)
    {
        fclose(pl);
        redde NIHIL;
    }
    fclose(pl);
    *mensura_fructus = mensura;
    redde fons;
}

integer
principale (
      integer   argc,
    character** argv)
{
    constans character* hospes        = silva_lexicon_hospes_nativus();
    constans character* via_hospitis;
    constans character* via_communis  = "silva/fontes/systema_posix.h";
    constans character* textus;
                   b32  caput_c89     = FALSUM;
             character  causa[CCLVI];
                  long  m_communis  = 0L;
                  long  m_hospitis  = 0L;
                   i32  m_textus    = ZEPHYRUM;
                   i32  nondum      = ZEPHYRUM;
             character* fons_communis;
             character* fons_hospitis = NIHIL;
               Piscina* piscina;
          SilvaPiscina* piscina_silvae;
               integer  a;

    per (a = I; a < argc; a++)
    {
        si (strcmp(argv[a], "-c89") == ZEPHYRUM)
        {
            /* caput C89 (systema_c89.h) loco POSIX componitur */
            caput_c89     = VERUM;
            via_communis  = "silva/fontes/systema_c89.h";
        }
        alioquin si (   strcmp(argv[a], "-hospes") == ZEPHYRUM
                     && a + I < argc)
        {
            hospes = argv[a + I];
            a++;
        }
        alioquin
        {
            fprintf(stderr, "usus: lexicon [-c89] [-hospes"
                " <titulus>]\n");
            redde II;
        }
    }
    si (   strcmp(hospes, "macos")   != ZEPHYRUM
        && strcmp(hospes, "linux")   != ZEPHYRUM
        && strcmp(hospes, "windows") != ZEPHYRUM)
    {
        fprintf(stderr, "lexicon: hospes ignotus: %s (macos,"
            " linux, windows)\n", hospes);
        redde II;
    }

    piscina        = piscina_generare_dynamicum("lexicon", 1048576);
    piscina_silvae = silva_piscina_generare_dynamicum("lexicon_silva",
        1048576);
    si (piscina == NIHIL || piscina_silvae == NIHIL)
    {
        fprintf(stderr, "lexicon: piscina deest\n");
        redde II;
    }

    fons_communis = _lexici_plagulam_legere(piscina, via_communis,
        &m_communis);
    si (fons_communis == NIHIL)
    {
        fprintf(stderr, "lexicon: %s deest (curre ex radice"
            " repositorii)\n", via_communis);
        redde II;
    }
    via_hospitis = caput_c89 ? silva_lexicon_hospitis_via_c89(hospes)
                             : silva_lexicon_hospitis_via(hospes);
    si (via_hospitis != NIHIL)
    {
        fons_hospitis = _lexici_plagulam_legere(piscina, via_hospitis,
            &m_hospitis);
        si (fons_hospitis == NIHIL)
        {
            fprintf(stderr, "lexicon: %s deest\n", via_hospitis);
            redde II;
        }
    }

    textus = silva_lexicon_hospitis_componere(piscina_silvae,
        fons_communis, (i32)m_communis, fons_hospitis,
        (i32)m_hospitis, &m_textus, &nondum, causa, CCLVI);
    si (textus == NIHIL)
    {
        fprintf(stderr, "lexicon: lexicon hospitis: %s\n", causa);
        redde II;
    }

    si (fwrite(textus, I, (memoriae_index)m_textus, stdout)
        != (memoriae_index)m_textus)
    {
        fprintf(stderr, "lexicon: scriptura in stdout defecit\n");
        redde II;
    }
    fprintf(stderr, "lexicon: hospes %s, %u sectiones nondum\n", hospes,
        (insignatus integer)nondum);
    redde ZEPHYRUM;
}
