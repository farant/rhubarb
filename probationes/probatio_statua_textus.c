/* probatio_statua_textus.c - geometria pictrici parata: iunctio nihil
 * mutat, friatio contentum sequitur, textus vetus numquam manet */
#include "latina.h"
#include "credo.h"
#include "statua_copia.h"
#include "statua_structor.h"
#include "statua_textus.h"
#include <string.h>

/* capsae duae: anguli communes per facies eiusdem uv iunguntur */
interior Statua*
_capsas_struere (
    CredoContextus* c,
               f32  latus)
{
        StatuaStructor* structor = statua_structor_creare(c->piscina);
                   s32  materia;
    StereometriaVector  imum     = stereometria_vector(0.0f, 0.0f,
        0.0f);
    StereometriaVector mensura  = stereometria_vector(latus, 1.0f,
        2.0f);

    CREDO_NECESSE(structor != NIHIL);
    materia = statua_structor_materia(structor, 0.5f, 0.5f, 0.5f,
        FALSUM);
    statua_structor_capsa(structor, materia, imum, mensura);
    imum = stereometria_vector(4.0f, 0.0f, 0.0f);
    statua_structor_capsa(structor, materia, imum, mensura);
    redde statua_structor_finire(structor);
}

interior vacuum
_sectio_idem (
    CredoContextus* c)
{
          Statua* s = _capsas_struere(c, 1.0f);
    StatuaTextus* t;
             i32  ab_ovo = ZEPHYRUM;
             i32  aliena = ZEPHYRUM;
             i32  k;

    CREDO_NECESSE(s != NIHIL);
    CREDO_NIHIL(s->textus);
    CREDO_VERUM(statua_texere(s, c->piscina));
    t = s->textus;
    CREDO_NECESSE(t != NIHIL);

    CREDO_GRADUS("index quisque ad locum et uv eosdem ducit");
    CREDO_MINOR_I32(t->verticum, s->verticum);
    per (k = ZEPHYRUM; k < s->indicum; k++)
    {
        i32 v = s->indices[k];

        CREDO_NECESSE(t->indices[k] < t->verticum);
        CREDO_NECESSE(t->indices[s->indicum + k] < t->verticum);
        si (   memcmp(t->vertices + t->indices[k] * V,
                s->positiones + v * III, III * magnitudo(f32))
            || memcmp(t->vertices + t->indices[k] * V + III,
                s->coordinatae + v * II, II * magnitudo(f32)))
        {
            ab_ovo++;
        }
        /* pars altera: locus idem, uv quaelibet */
        si (memcmp(t->vertices + t->indices[s->indicum + k] * V,
            s->positiones + v * III, III * magnitudo(f32)))
        {
            aliena++;
        }
    }
    CREDO_AEQUALIS_I32(ab_ovo, ZEPHYRUM);
    CREDO_AEQUALIS_I32(aliena, ZEPHYRUM);

    CREDO_GRADUS("iterum: nihil fit");
    CREDO_VERUM(statua_texere(s, c->piscina));
    CREDO_VERUM(s->textus == t);
}

interior vacuum
_sectio_friatio (
    CredoContextus* c)
{
    Statua* a = _capsas_struere(c, 1.0f);
    Statua* b = _capsas_struere(c, 1.0f);
    Statua* d = _capsas_struere(c, 1.5f);
       i32  p;
       i32  q;

    CREDO_NECESSE(a && b && d);
    CREDO_VERUM(statua_texere(a, c->piscina));
    CREDO_VERUM(statua_texere(d, c->piscina));

    CREDO_GRADUS("texta et non texta eandem friationem habent");
    statua_geometriam_friare(b, &p, &q);
    CREDO_VERUM(a->textus->friatio_a == p
        && a->textus->friatio_b == q);

    CREDO_GRADUS("geometria alia, friatio alia");
    CREDO_VERUM(d->textus->friatio_a != p
        || d->textus->friatio_b != q);
}

interior vacuum
_sectio_vetus (
    CredoContextus* c)
{
     Statua* a = _capsas_struere(c, 1.0f);
     Statua* copia;
     Statua  vacua;
    Piscina* parva = piscina_generare_dynamicum("parva",
        (memoriae_index)MXXIV);

    CREDO_NECESSE(a && parva);
    CREDO_VERUM(statua_texere(a, parva));

    CREDO_GRADUS("copia textum fontis non monstrat");
    copia = statua_copiare(a, NIHIL, ZEPHYRUM, c->piscina);
    CREDO_NECESSE(copia != NIHIL);
    CREDO_NIHIL(copia->textus);

    CREDO_GRADUS("iterum finita: textus vetus tollitur");
    CREDO_VERUM(statua_finire(a, c->piscina));
    CREDO_NIHIL(a->textus);
    piscina_destruere(parva);

    CREDO_GRADUS("sine triangulis aut argumentis: FALSUM");
    memset(&vacua, ZEPHYRUM, magnitudo(vacua));
    CREDO_FALSUM(statua_texere(&vacua, c->piscina));
    CREDO_NIHIL(vacua.textus);
    CREDO_FALSUM(statua_texere(NIHIL, c->piscina));
    CREDO_FALSUM(statua_texere(a, NIHIL));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "idem", _sectio_idem, NIHIL, NIHIL, NIHIL, NIHIL },
    { "friatio", _sectio_friatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vetus", _sectio_vetus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("statua_textus", SECTIONES);
}
