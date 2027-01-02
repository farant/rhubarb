/* heros_officina.c - vide heros_officina.h */

#include "heros_officina.h"
#include "filum.h"
#include "heros_descriptio.h"
#include "heros_plagula.h"
#include <stdio.h>
#include <string.h>

#define INTERVALLUM_MS  250
#define FONTES_MAXIMI   XVI
#define VIA_MAXIMA      CCLVI

/* plagula quam figura novissima legit */
nomen structura {
    character titulus[LXIV + I];
       chorda octeti;
} Fons;

structura HerosOfficina {
      Piscina* octetorum;              /* GLB novissima */
      Piscina* fontium;                /* textus lecti */
    character  via[VIA_MAXIMA];
    character  directorium[VIA_MAXIMA];
         Fons  fontes[FONTES_MAXIMI];
          i32  fontium_numerus;
       chorda  textus;                 /* plagulae ipsius */
       chorda  octeti;
          i64  hora;
          b32  visa;                   /* hora valet */
    character  monitum[DXII];
    character  nuntius[DXII];
          b32  dicendum;
};

/* HerosFons: textum simul notat, ut mutatio agnoscatur. Plagula quae
 * deest item notatur: cum scripta erit, figura denuo struitur */
interior chorda
_notans (
     vacuum* ctx,
     chorda  titulus,
    Piscina* piscina)
{
    HerosOfficina* o       = (HerosOfficina*)ctx;
           chorda  textus  = heros_fons_directorii(o->directorium,
               titulus, piscina);

    si (o->fontium_numerus < FONTES_MAXIMI && titulus.mensura <= LXIV)
    {
        Fons* f = &o->fontes[o->fontium_numerus++];

        memcpy(f->titulus, titulus.datum,
            (memoriae_index)titulus.mensura);
        f->titulus[titulus.mensura]  = '\0';
        f->octeti                    = chorda_transcribere(textus,
            o->fontium);
    }
    redde textus;
}

interior chorda
_textum_legere (
    constans character* via,
               Piscina* piscina)
{
    chorda nullus;

    memset(&nullus, ZEPHYRUM, magnitudo(nullus));
    redde filum_existit(via) ? filum_legere_totum(via,
        piscina) : nullus;
}

interior b32
_aequales (
    chorda a,
    chorda b)
{
    redde a.mensura == b.mensura && (!a.mensura || memcmp(a.datum,
        b.datum, (memoriae_index)a.mensura) == ZEPHYRUM);
}

interior b32
_mutata (
    HerosOfficina* o,
          Piscina* piscina)
{
    i32 k;

    si (!_aequales(_textum_legere(o->via, piscina), o->textus))
    {
        redde VERUM;
    }
    per (k = ZEPHYRUM; k < o->fontium_numerus; k++)
    {
        si (!_aequales(heros_fons_directorii(o->directorium,
            chorda_ex_literis(o->fontes[k].titulus, piscina), piscina),
            o->fontes[k].octeti))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* VERUM: figura nova */
interior b32
_struere (
    HerosOfficina* o,
          Piscina* piscina)
{
    HerosFigura figura;
         chorda octeti;

    piscina_vacare(o->fontium);
    o->fontium_numerus    = ZEPHYRUM;
    o->textus             = _textum_legere(o->via, o->fontium);
    o->monitum[ZEPHYRUM]  = '\0';
    si (!o->textus.mensura)
    {
        sprintf(o->monitum, "%s: cannot read the file", o->via);
        redde FALSUM;
    }
    figura = heros_descriptionem_legere(o->textus, _notans, o, piscina);
    si (!figura.statua)
    {
        sprintf(o->monitum, "%s:%u: %.*s", o->via,
            (insignatus integer)figura.linea,
            (integer)(figura.causa.mensura < CC ? figura.causa.mensura
                : CC), (constans character*)figura.causa.datum);
        redde FALSUM;
    }
    octeti = heros_plagulam_scribere(figura.statua, piscina);
    si (!octeti.mensura)
    {
        sprintf(o->monitum, "%s: the figure is too large", o->via);
        redde FALSUM;
    }
    piscina_vacare(o->octetorum);
    o->octeti = chorda_transcribere(octeti, o->octetorum);
    redde o->octeti.mensura > ZEPHYRUM;
}

interior vacuum
_nuntiare (
    HerosOfficina* o)
{
    si (o->monitum[ZEPHYRUM])
    {
        strcpy(o->nuntius, o->monitum);
    }
    alioquin
    {
        sprintf(o->nuntius, "%s: loaded", o->via);
    }
    o->dicendum = VERUM;
}

HerosOfficina*
heros_officina_creare (
    constans character* via,
               Piscina* piscina)
{
    HerosOfficina* o;
          Piscina* opus;
              i32  n = ZEPHYRUM;
              i32  k;

    si (!via || !piscina || strlen(via) >= VIA_MAXIMA)
    {
        redde NIHIL;
    }
    o = (HerosOfficina*)piscina_allocare(piscina, magnitudo(*o));
    si (!o)
    {
        redde NIHIL;
    }
    memset(o, ZEPHYRUM, magnitudo(*o));
    strcpy(o->via, via);
    per (k = ZEPHYRUM; via[k]; k++)
    {
        n = via[k] == '/' || via[k] == '\\' ? k : n;
    }
    memcpy(o->directorium, via, (memoriae_index)n);
    si (!n)
    {
        strcpy(o->directorium, ".");
    }
    o->octetorum  = piscina_generare_dynamicum("heros_officina_glb",
        M * M);
    o->fontium = piscina_generare_dynamicum("heros_officina_fontes",
        LXIV * M);
    opus = piscina_generare_dynamicum("heros_officina", M * M);
    si (!o->octetorum || !o->fontium || !opus)
    {
        si (opus)
        {
            piscina_destruere(opus);
        }
        heros_officina_destruere(o);
        redde NIHIL;
    }
    (vacuum)_struere(o, opus);
    _nuntiare(o);
    piscina_destruere(opus);
    redde o;
}

vacuum
heros_officina_destruere (
    HerosOfficina* o)
{
    si (o && o->octetorum)
    {
        piscina_destruere(o->octetorum);
        o->octetorum = NIHIL;
    }
    si (o && o->fontium)
    {
        piscina_destruere(o->fontium);
        o->fontium = NIHIL;
    }
}

b32
heros_officina_curare (
    HerosOfficina* o,
              i64  ms)
{
    Piscina* opus;
        b32  nova;

    si (!o || (o->visa && ms - o->hora < INTERVALLUM_MS))
    {
        redde FALSUM;
    }
    o->visa  = VERUM;
    o->hora  = ms;
    opus     = piscina_generare_dynamicum("heros_officina", LXIV * M);
    si (!opus)
    {
        redde FALSUM;
    }
    nova = FALSUM;
    si (_mutata(o, opus))
    {
        nova = _struere(o, opus);
        _nuntiare(o);
    }
    piscina_destruere(opus);
    redde nova;
}

chorda
heros_officina_octeti (
    constans HerosOfficina* o)
{
    redde o->octeti;
}

constans character*
heros_officina_monitum (
    constans HerosOfficina* o)
{
    redde o->monitum[ZEPHYRUM] ? o->monitum : NIHIL;
}

constans character*
heros_officina_nuntium_sumere (
    HerosOfficina* o)
{
    si (!o || !o->dicendum)
    {
        redde NIHIL;
    }
    o->dicendum = FALSUM;
    redde o->nuntius;
}
