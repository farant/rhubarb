/* statua_copia.c - statua compacta; caput include/statua_copia.h
 *
 * Eadem via (_describere) bis percurritur: primum octeti numerantur
 * (basis NIHIL), deinde in blocum unum scribuntur. Ergo mensura et
 * copia discrepare non possunt.
 */

#include "statua_copia.h"

#include <string.h>

#define ORDINATIO  XVI

nomen structura {
                       i8* basis;       /* NIHIL: numeratur solum */
           memoriae_index  usus;
    constans i8* constans* communia;
                      i32 communium;
} Scriptor;

/* blocum fontis in locum proximum; NIHIL si nihil est aut numeratur */
interior vacuum*
_blocum (
           Scriptor* s,
    constans vacuum* fons,
     memoriae_index  octeti)
{
    i8* locus;

    si (!fons || octeti == ZEPHYRUM)
    {
        redde NIHIL;
    }
    locus    = s->basis ? s->basis + s->usus : NIHIL;
    s->usus  += (octeti + ORDINATIO - I) / ORDINATIO * ORDINATIO;
    si (locus)
    {
        memcpy(locus, fons, octeti);
    }
    redde locus;
}

#define SERIES(genus, fons, numerus)                                   \
    ((genus*)_blocum(s, (fons),                                        \
        (memoriae_index)(numerus) * magnitudo(genus)))

interior b32
_communis (
    constans Scriptor* s,
          constans i8* pixela)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->communium; k++)
    {
        si (s->communia[k] == pixela)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_texturas (
           Scriptor* s,
    constans Statua* fons,
              Imago* texturae)
{
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < fons->texturarum; k++)
    {
        constans Imago* f = &fons->texturae[k];
                    i8* pixela;

        /* pixela eadem bis in statua: semel copiantur */
        per (j = ZEPHYRUM; j < k; j++)
        {
            si (fons->texturae[j].pixela == f->pixela)
            {
                frange;
            }
        }
        si (_communis(s, f->pixela))
        {
            perge;
        }
        si (j < k)
        {
            si (texturae)
            {
                texturae[k].pixela = texturae[j].pixela;
            }
            perge;
        }
        pixela = SERIES(i8, f->pixela, (memoriae_index)f->latitudo
            * (memoriae_index)f->altitudo * IV);
        si (texturae)
        {
            texturae[k].pixela = pixela;
        }
    }
}

interior vacuum
_cyclos (
           Scriptor* s,
    constans Statua* fons,
       StatuaCyclus* cycli)
{
    i32 j;
    i32 k;

    per (k = ZEPHYRUM; k < fons->cyclorum; k++)
    {
        constans StatuaCyclus* f = &fons->cycli[k];
                StatuaCanalis* canales = SERIES(StatuaCanalis,
                    f->canales, f->canalium);
                           i8* titulus = SERIES(i8, f->titulus.datum,
                               f->titulus.mensura);

        si (cycli)
        {
            cycli[k].canales        = canales;
            cycli[k].titulus.datum  = titulus;
        }
        per (j = ZEPHYRUM; j < f->canalium; j++)
        {
            constans StatuaCanalis* c = &f->canales[j];
                               f32* tempora = SERIES(f32, c->tempora,
                                   c->clavium);
                               f32* valores = SERIES(f32, c->valores,
                                   c->clavium * (c->proprietas
                                   == STATUA_ROTATIO
                                   ? IV : III));

            si (canales)
            {
                canales[j].tempora = tempora;
                canales[j].valores = valores;
            }
        }
    }
}

interior Statua*
_describere (
           Scriptor* s,
    constans Statua* fons)
{
    Statua* e = SERIES(Statua, fons, I);
    Statua  r = *fons;

    r.nodi    = SERIES(StatuaNodus, fons->nodi, fons->nodorum);
    r.ordo    = SERIES(i32, fons->ordo, fons->nodorum);
    r.retia   = SERIES(StatuaRete, fons->retia, fons->retium);
    r.partes  = SERIES(StatuaPars, fons->partes, fons->partium);
    r.positiones   = SERIES(f32, fons->positiones,
        fons->verticum * III);
    r.normales     = SERIES(f32, fons->normales, fons->verticum * III);
    r.coordinatae  = SERIES(f32, fons->coordinatae,
        fons->verticum * II);
    r.indices      = SERIES(i32, fons->indices, fons->indicum);
    r.materiae     = SERIES(StatuaMateria, fons->materiae,
        fons->materiarum);
    r.texturae  = SERIES(Imago, fons->texturae, fons->texturarum);
    r.cycli     = SERIES(StatuaCyclus, fons->cycli, fons->cyclorum);
    r.textus    = NIHIL;             /* in piscina fontis iacet */
    _texturas(s, fons, r.texturae);
    _cyclos(s, fons, r.cycli);
    si (e)
    {
        *e = r;
    }
    redde e;
}

memoriae_index
statua_copiae_mensura (
        constans Statua* statua,
    constans i8* constans* communia,
                       i32 communium)
{
    Scriptor s;

    si (!statua)
    {
        redde ZEPHYRUM;
    }
    s.basis      = NIHIL;
    s.usus       = ZEPHYRUM;
    s.communia   = communia;
    s.communium  = communia ? communium : ZEPHYRUM;
    (vacuum)_describere(&s, statua);
    redde s.usus;
}

Statua*
statua_copiare (
        constans Statua* statua,
    constans i8* constans* communia,
                       i32 communium,
                  Piscina* piscina)
{
    Scriptor s;

    si (!statua || !piscina)
    {
        redde NIHIL;
    }
    s.basis = (i8*)piscina_conari_allocare_ordinatum(piscina,
        statua_copiae_mensura(statua, communia, communium), ORDINATIO);
    si (!s.basis)
    {
        redde NIHIL;
    }
    s.usus       = ZEPHYRUM;
    s.communia   = communia;
    s.communium  = communia ? communium : ZEPHYRUM;
    redde _describere(&s, statua);
}
