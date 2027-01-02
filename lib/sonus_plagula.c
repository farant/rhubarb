/* sonus_plagula.c - vide sonus_plagula.h */
#include "sonus_plagula.h"
#include "filum.h"
#include "sonus_qoa.h"
#include <stdio.h>
#include <string.h>

/* WAV prior; eadem exspectata nominatur ubi nulla est */
hic_manens constans character* constans FORMAE[II] = { "wav", "qoa" };

b32
sonus_plagulam_in_directorio_invenire (
    constans character* directorium,
    constans character* fons,
             character* via,
                   i32  mensura)
{
    i32 k;

    via[ZEPHYRUM] = '\0';
    si (   strlen(fons) > SONUS_PLAGULA_FONS_MAXIMUS
        || strlen(directorium) + strlen(fons) + VI > mensura)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        sprintf(via, "%s/%s.%s", directorium, fons, FORMAE[k]);
        si (filum_existit(via))
        {
            redde VERUM;
        }
    }
    sprintf(via, "%s/%s.%s", directorium, fons, FORMAE[ZEPHYRUM]);
    redde FALSUM;
}

b32
sonus_plagulam_invenire (
    constans BibliothecaRerum* bibliotheca,
           constans character* fons,
           constans character* vetus,
                    character* via,
                          i32  mensura)
{
    character propria[SONUS_PLAGULA_FONS_MAXIMUS + XXXII];
          i32 k;

    via[ZEPHYRUM] = '\0';
    si (!bibliotheca || strlen(fons) > SONUS_PLAGULA_FONS_MAXIMUS)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        sprintf(propria, "soni/%s.%s", fons, FORMAE[k]);
        si (bibliotheca_rerum_invenire(bibliotheca,
                BIBLIOTHECA_RERUM_COMMUNIA, propria, NIHIL, via,
                mensura))
        {
            redde VERUM;
        }
    }
    si (vetus && sonus_plagulam_in_directorio_invenire(vetus, fons, via,
            mensura))
    {
        redde VERUM;
    }
    sprintf(propria, "soni/%s.%s", fons, FORMAE[ZEPHYRUM]);
    redde bibliotheca_rerum_invenire(bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, propria, NIHIL, via, mensura);
}

b32
sonus_plagulam_legere (
    constans character* via,
                   i32  secundae,
               Piscina* piscina,
              SonusWav* exitus,
     ChordaAedificator* causa)
{
    SonusQoaCaput caput;
         SonusQoa q;
         SonusWav w;
           chorda octeti = filum_legere_totum(via, piscina);

    si (octeti.mensura == ZEPHYRUM)
    {
        si (causa)
        {
            chorda_aedificator_appendere_literis(causa,
                "sonus: legi non potest: ");
            chorda_aedificator_appendere_literis(causa, via);
        }
        redde FALSUM;
    }
    si (   octeti.mensura                   >= IV
        && memcmp(octeti.datum, "qoaf", IV) == ZEPHYRUM)
    {
        i64 maxima;

        si (!sonus_qoa_caput_legere(octeti, &caput, causa))
        {
            redde FALSUM;
        }
        si (caput.canales > II)
        {
            si (causa)
            {
                chorda_aedificator_appendere_literis(causa,
                    "sonus: canales plures quam II");
            }
            redde FALSUM;
        }
        maxima = (i64)secundae * (i64)caput.frequentia;
        si (!sonus_qoa_decodificare(octeti,
                maxima < (i64)caput.exempla ? (i32)maxima
                    : (i32)ZEPHYRUM, piscina, &q, causa))
        {
            redde FALSUM;
        }
        exitus->exempla     = q.exempla;
        exitus->quadra      = q.quadra;
        exitus->canales     = q.canales;
        exitus->frequentia  = q.frequentia;
        redde VERUM;
    }
    si (!sonus_wav_decodificare(octeti, piscina, &w, causa))
    {
        redde FALSUM;
    }
    si (secundae && w.quadra / w.frequentia >= secundae)
    {
        w.quadra = secundae * w.frequentia;
    }
    *exitus = w;
    redde VERUM;
}
