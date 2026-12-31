/* probatio_tiro_scaena.c - area tironis calcatur, gyri vincuntur:
 * persona ad lumen proximum it, sine fenestra */
#include "latina.h"
#include "credo.h"
#include "mundus_lusor.h"
#include "piscina.h"
#include "tiro_ludus.h"
#include "tiro_scaena.h"
#include <math.h>
#include <string.h>

#define GRADUS  0.01f

/* manus ad lumen proximum non captum; oculus ad -z spectat, ergo
 * dextrorsum +x, sursum -z */
interior vacuum
_ducere (
    constans TiroLudus* ludus,
           MundusLusor* l)
{
    f32 minima = 1.0e9f;
    i32 k;

    per (k = ZEPHYRUM; k < ludus->luminum; k++)
    {
        f32 dx   = ludus->lumina[k].x - l->corpus.x;
        f32 d_z  = ludus->lumina[k].z - l->corpus.z;
        f32 d    = (f32)sqrt((f64)(dx * dx + d_z * d_z));

        si (!ludus->lumina[k].captum && d < minima && d > 0.0f)
        {
            minima               = d;
            l->manus_dextrorsum  = dx / d;
            l->manus_sursum      = -d_z / d;
        }
    }
}

interior vacuum
_sectio_vincere (
    CredoContextus* c)
{
     TiroScaena scaena;
    MundusLusor lusor;
      TiroLudus ludus;
            i32 gyrus;
            i32 k;
            i32 vitanda;
            f32 x;
            f32 z;

    CREDO_VERUM(tiro_scaenam_struere(&scaena, "none", "", c->piscina));
    CREDO_NON_NIHIL(scaena.persona);
    CREDO_VERUM(tiro_scaenae_lusorem_parare(&scaena, &lusor,
        c->piscina));
    CREDO_GRADUS("sursum est ad -z");
    lusor.manus_sursum = 1.0f;
    CREDO_VERUM(mundus_lusor_intentum(&lusor, &x, &z));
    CREDO_VERUM(z < -0.9f);
    per (gyrus = I; gyrus <= III; gyrus++)
    {
        CREDO_GRADUS("gyrus vinci potest");
        mundus_lusor_quiescere(&lusor);
        CREDO_VERUM(mundus_lusor_ponere(&lusor, 0.0f, 0.0f));
        tiro_ludus_incipere(&ludus, I, gyrus);
        lusor.cursus_manus  = VERUM;
        vitanda             = ZEPHYRUM;
        per (k = ZEPHYRUM; ludus.status == TIRO_LUDIT; k++)
        {
            _ducere(&ludus, &lusor);
            si (vitanda > ZEPHYRUM)
            {
                /* arca obstat: ad latus */
                f32 dextrorsum = lusor.manus_dextrorsum;

                lusor.manus_dextrorsum  = lusor.manus_sursum;
                lusor.manus_sursum      = -dextrorsum;
                vitanda--;
            }
            x = lusor.corpus.x;
            z = lusor.corpus.z;
            mundus_lusor_oculum_curare(&lusor, GRADUS);
            mundus_lusor_gradi(&lusor, GRADUS);
            x -= lusor.corpus.x;
            z -= lusor.corpus.z;
            si (k > X && vitanda == ZEPHYRUM && x * x + z * z < 0.0001f)
            {
                vitanda = LX;
            }
            (vacuum)tiro_ludus_gradi(&ludus, lusor.corpus.x,
                lusor.corpus.z);
        }
        CREDO_AEQUALIS_I32(ludus.status, TIRO_PERFECIT);
    }
    CREDO_GRADUS("ab area cadere non licet");
    mundus_lusor_quiescere(&lusor);
    lusor.manus_dextrorsum  = 1.0f;
    lusor.cursus_manus      = VERUM;
    per (k = ZEPHYRUM; k < 3000u; k++)
    {
        mundus_lusor_gradi(&lusor, GRADUS);
    }
    CREDO_VERUM(lusor.corpus.x > 20.0f && lusor.corpus.x < TIRO_AREA);
    CREDO_VERUM(lusor.corpus.y > -0.1f);
}

/* lumen captum non iam pingitur */
interior vacuum
_sectio_implere (
    CredoContextus* c)
{
         TiroScaena  scaena;
        MundusLusor  lusor;
          TiroLudus  ludus;
      StatuaLocatae* index;
   StatuaPictrixLux  lux;
                i32  numerus;

    CREDO_VERUM(tiro_scaenam_struere(&scaena, "none", "", c->piscina));
    CREDO_VERUM(tiro_scaenae_lusorem_parare(&scaena, &lusor,
        c->piscina));
    index = statua_locatae_creare(c->piscina, C);
    CREDO_NON_NIHIL(index);
    memset(&lux, ZEPHYRUM, magnitudo(lux));
    tiro_ludus_incipere(&ludus, I, I);
    tiro_scaenam_implere(&scaena, &lusor, &lusor.corpus, &ludus, 0.0f,
        index, &lux, c->piscina);
    (vacuum)statua_locatae_omnes(index, &numerus);
    CREDO_AEQUALIS_I32(numerus, II + ludus.luminum);
    CREDO_AEQUALIS_I32(lux.scintillarum, ludus.luminum);
    ludus.lumina[I].captum = VERUM;
    tiro_scaenam_implere(&scaena, &lusor, &lusor.corpus, &ludus, 1.0f,
        index, &lux, c->piscina);
    (vacuum)statua_locatae_omnes(index, &numerus);
    CREDO_AEQUALIS_I32(numerus, I + ludus.luminum);
    CREDO_AEQUALIS_I32(lux.scintillarum, ludus.luminum - I);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "vincere", _sectio_vincere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "implere", _sectio_implere, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("tiro_scaena", SECTIONES);
}
