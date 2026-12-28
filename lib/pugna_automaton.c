/* pugna_automaton.c - vide pugna_automaton.h */

#include "pugna_automaton.h"
#include <math.h>
#include <string.h>

#define PROPE       1.7f
#define PERICULUM   3.2f

PugnaVoluntas
pugna_automaton_voluntas (
    constans Pugna* pugna,
               i32  athleta)
{
    constans PugnaAthleta* a       = &pugna->athletae[athleta];
            PugnaVoluntas  v;
                      f32  minima  = 1000000.0f;
                      i32  k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;
                           f32  l = (f32)sqrt((duplex)(x * x + z * z));

        si (!c->adest || c->motus == PUGNA_MORITUR)
        {
            perge;
        }
        si (   c->motus == PUGNA_ADMONET && c->tempus > 0.3f
            && l < PERICULUM && a->tutum <= 0.0f)
        {
            v.x      = -c->ante_z;
            v.z      = c->ante_x;
            v.ictus  = FALSUM;
            v.fuga   = pugna->passus % II == ZEPHYRUM;
            redde v;
        }
        si (l < minima)
        {
            minima  = l;
            v.x     = l > PROPE ? x / l : 0.0f;
            v.z     = l > PROPE ? z / l : 0.0f;
            v.ictus  = l < 2.6f && c->motus != PUGNA_NASCITUR
                && pugna->passus % VIII < IV;
        }
    }
    redde v;
}
