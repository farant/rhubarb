/* kalendarium.c - calendarium, pagina mensis (include/kalendarium.h;
 * agenda-plan A2a). Scriptura status per portam rami, scriptore
 * calendarium.agere (vocantibus extra dispensatorem scriptor ponitur et
 * restituitur - aliter domini scripturam tacite recusant). */

#include "kalendarium.h"
#include "calendarium_liturgicum.h"
#include "color.h"
#include "mandatum.h"
#include "thema.h"
#include "scriba_documentum.h"   /* scriba_effugere / scriba_solvere */
#include "tabula_characterum.h"
#include "fons.h"
#include "dispositio.h"
#include "elenchus.h"
#include "membrum__album.h"
#include "membrum__praecepta.h"
#include "membrum__prompta.h"
#include "membrum__elenchi.h"
#include "membrum__charta.h"
#include "scriba_liber.h"
#include "rubrica.h"
#include "vim.h"
#include "semita.h"
#include "conspectus_dies.h"
#include "pensa.h"

#include <stdio.h>
#include <string.h>

hic_manens constans character actio_calendarii[] = "calendarium.agere";

#define KALENDARIUM_TITULI_LINEAE    III      /* cellulae (8x16) */
#define KALENDARIUM_LATITUDO         CCLXXX   /* superficies absens */
#define KALENDARIUM_ALTITUDO         CCLVI
#define KALENDARIUM_LITTERA          VI       /* latitudo glyphi */
#define KALENDARIUM_LINEA            VIII     /* altitudo glyphi */
#define KALENDARIUM_SIGNA_MAXIMA     IV
#define KALENDARIUM_TITULI_DIEI      V        /* cellulae */
#define KALENDARIUM_CAPSA            XXIV     /* ictus capsae: x < */
#define KALENDARIUM_MARGO_X          VI       /* mensa: cellula una, */
#define KALENDARIUM_MARGO_Y          VIII     /* ut scriba et pictor */
#define KALENDARIUM_PLACENTA_LATITUDO  XIII   /* placenta (P6) */
#define KALENDARIUM_PLACENTA_ALTITUDO  XII

/* contextus figurarum (privatus; figurae_ctx): liturgia semel creata;
 * A6d: notae diei (charta, liber "dies/<ISO>" diei currentis) */
nomen structura {
     KalendariumMontatio* m;
   CalendariumLiturgicum* liturgia;
                 Piscina* scheda;     /* A3: actio una (vacatur) */
                  Charta  notae;      /* A6d; U5: membrum__charta */
    constans FastiFontes* fontes;    /* P6: dies signati (NIHIL) */
                 Volumen* volumen;   /* hebdomas: libri dierum */
                     s32  latitudo_montationis;   /* A6e: 0 = ignota */
                     s32  altitudo_montationis;
        constans Organum* organum;   /* semitae R4: semita_legere */
        constans Organum* organum_scribae;  /* D5 S3c: liber notae */
              DiesFontes  diei;      /* D4b: fontes conspectus 'dies' */
     ConspectusRegistrum* conspectus;  /* D4b: NIHIL sine volumine et
                                        * agenda - computatio directa */
         PensaDocumentum* pensa;   /* K3: signa (NIHIL sine volumine) */
                  Charta  pensorum;  /* K5: editor libri "pensa" */
} KalendariumFigurae;

/* A6e: superficies sine superficies_* rami: montationis (si nota),
 * aliter ordinaria (KALENDARIUM_LATITUDO / ALTITUDO) */
interior s32
superficies_ordinaria (
    constans KalendariumMontatio* m,
                             b32  latitudo)
{
    constans KalendariumFigurae* ctx;
                            s32  v;

    ctx = (constans KalendariumFigurae*)m->figurae_ctx;
    v   = !ctx ? ZEPHYRUM : latitudo ? ctx->latitudo_montationis
                                     : ctx->altitudo_montationis;
    redde v > ZEPHYRUM ? v : latitudo ? KALENDARIUM_LATITUDO
                                      : KALENDARIUM_ALTITUDO;
}


/* ==================================================
 * Auxilia
 * ================================================== */

interior Dies
hodie (
    constans KalendariumMontatio* m)
{
    Dies d;

    si (m->hodie && m->hodie(m->hodie_ctx, &d) && fasti_dies_valida(d))
    {
        redde d;
    }
    redde fasti_dies(MMXXVI, I, I);
}

interior s32
attributum_s32 (
    constans InsulaRamus* ramus,
      constans character* titulus,
                     s32  praestitutum)
{
    chorda* a;
       s32  v;

    a = insula_ramus_attributum(ramus, titulus);
    si (a && chorda_ut_s32(*a, &v) && v > ZEPHYRUM)
    {
        redde v;
    }
    redde praestitutum;
}

/* "YYYY-MM" -> annus, mensis; FALSUM si malum */
interior b32
mensem_legere (
    constans character* argumentum,
                   s32* annus,
                   s32* mensis)
{
    i32 i;

    si (   !argumentum || strlen(argumentum) != VII
        || argumentum[IV] != '-')
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < VII; i++)
    {
        si (i != IV && (argumentum[i] < '0' || argumentum[i] > '9'))
        {
            redde FALSUM;
        }
    }
    *annus   = (s32)((argumentum[ZEPHYRUM] - '0') * M
             + (argumentum[I] - '0') * C + (argumentum[II] - '0') * X
             + (argumentum[III] - '0'));
    *mensis  = (s32)((argumentum[V] - '0') * X + (argumentum[VI]
        - '0'));
    redde *mensis >= I && *mensis <= XII;
}

/* P6c: argumentum "YYYY-MM-DD" -> dies (valida) */
interior b32
diem_legere (
    constans character* argumentum,
                  Dies* dies)
{
    i32 i;

    si (   !argumentum || strlen(argumentum) != X
        || argumentum[IV] != '-' || argumentum[VII] != '-')
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < X; i++)
    {
        si (   i != IV && i != VII
            && (argumentum[i] < '0' || argumentum[i] > '9'))
        {
            redde FALSUM;
        }
    }
    *dies = fasti_dies((s32)((argumentum[ZEPHYRUM] - '0') * M
        + (argumentum[I] - '0') * C + (argumentum[II] - '0') * X
        + (argumentum[III] - '0')), (s32)((argumentum[V] - '0') * X
        + (argumentum[VI] - '0')), (s32)((argumentum[VIII] - '0') * X
        + (argumentum[IX] - '0')));
    redde fasti_dies_valida(*dies);
}

/* dies argumenti: hodie si in eo mense, aliter dies I */
interior Dies
dies_argumenti (
    constans KalendariumMontatio* m,
                             s32  annus,
                             s32  mensis)
{
    Dies h;

    h = hodie(m);
    si (h.annus == annus && h.mensis == mensis)
    {
        redde h;
    }
    redde fasti_dies(annus, mensis, I);
}

/* par campi pro mutatore */
nomen structura {
    constans character* titulus;
    constans character* valor;
} ParCampi;

interior vacuum
campum_ponere (
              StmlNodus* radix,
                Piscina* p,
    InternamentumChorda* in,
                 vacuum* ctx)
{
    ParCampi* par;

    par = (ParCampi*)ctx;
    si (!par->valor || !par->valor[ZEPHYRUM])
    {
        /* "" internari non potest: vacuum = tollere */
        (vacuum)insula_attributum_tollere(radix, par->titulus);
        redde;
    }
    insula_attributum_ponere(radix, p, in, par->titulus, par->valor);
}

/* campi plures scriptura UNA */
nomen structura {
              ParCampi* pares;
                   i32  numerus;
} GrexCamporum;

interior vacuum
campos_ponere (
              StmlNodus* radix,
                Piscina* p,
    InternamentumChorda* in,
                 vacuum* ctx)
{
    GrexCamporum* grex;
             i32  i;

    grex = (GrexCamporum*)ctx;
    per (i = ZEPHYRUM; i < grex->numerus; i++)
    {
        campum_ponere(radix, p, in, (vacuum*)(grex->pares + i));
    }
}

/* campum status scribere, scriptore calendarii (prior restituitur -
 * vocantes extra dispensatorem aliter a dominis tacite recusantur) */
interior b32
campum_scribere (
    KalendariumMontatio* m,
     constans character* titulus,
     constans character* valor)
{
    ParCampi par;
      chorda prior;
         b32 ok;

    par.titulus  = titulus;
    par.valor    = valor;
    prior        = m->ramus.repo->scriptor;
    insula_scriptorem_ponere(m->ramus.repo, chorda_ex_literis(
        actio_calendarii, m->piscina));
    ok = mutare_ramum(&m->ramus, campum_ponere, &par);
    insula_scriptorem_ponere(m->ramus.repo, prior);
    redde ok;
}

/* duo campi actu uno (A6b: pagina cum die, visu, filtro, electione) */
interior b32
campos_duos_scribere (
    KalendariumMontatio* m,
     constans character* titulus_primus,
     constans character* valor_primus,
     constans character* titulus_secundus,
     constans character* valor_secundus)
{
        ParCampi pares[II];
    GrexCamporum grex;
          chorda prior;
             b32 ok;

    pares[ZEPHYRUM].titulus  = titulus_primus;
    pares[ZEPHYRUM].valor    = valor_primus;
    pares[I].titulus         = titulus_secundus;
    pares[I].valor           = valor_secundus;
    grex.pares               = pares;
    grex.numerus             = II;
    prior                    = m->ramus.repo->scriptor;
    insula_scriptorem_ponere(m->ramus.repo, chorda_ex_literis(
        actio_calendarii, m->piscina));
    ok = mutare_ramum(&m->ramus, campos_ponere, &grex);
    insula_scriptorem_ponere(m->ramus.repo, prior);
    redde ok;
}

/* visus novus: pagina ad primam (A6b) */
interior b32
visum_ponere (
    KalendariumMontatio* m,
     constans character* visus)
{
    redde campos_duos_scribere(m, "visus", visus, "pagina", "");
}

/* dies_electus scribere */
interior b32
diem_scribere (
    KalendariumMontatio* m,
                   Dies  dies)
{
    character iso[XVI];
       chorda textus;

    textus = fasti_formare_diem(dies, FASTI_FORMA_ISO, m->piscina);
    si (textus.mensura <= ZEPHYRUM || textus.mensura >= XVI)
    {
        redde FALSUM;
    }
    memcpy(iso, textus.datum, (size_t)textus.mensura);
    iso[textus.mensura] = '\0';
    /* A6b: dies novus - pagina indicis ad primam */
    redde campos_duos_scribere(m, "dies_electus", iso, "pagina", "");
}

interior b32
visus_diei (
    constans KalendariumMontatio* m)
{
    chorda* a;

    a = insula_ramus_attributum(&m->ramus, "visus");
    redde a && chorda_aequalis_literis(*a, "dies");
}

interior b32
dies_aequales (
    Dies a,
    Dies b)
{
    redde a.annus == b.annus && a.mensis == b.mensis
        && a.dies == b.dies;
}

/* infra definitae */
interior b32
frustum_identitatis (
         chorda  id,
      character  praefixum,
         chorda* frustum);

interior b32
numerus_identitatis (
         chorda  id,
      character  praefixum,
            s32* numerus);

/* P6: dies signati in [prima, ultima] ex fontibus (nulli: vacuum) */
interior Xar*
signati (
     constans KalendariumMontatio* m,
                             Dies  prima,
                             Dies  ultima,
                          Piscina* piscina)
{
    constans KalendariumFigurae* ctx;

    ctx = (constans KalendariumFigurae*)m->figurae_ctx;
    redde fasti_fontes_legere(ctx ? ctx->fontes : NIHIL, prima, ultima,
        piscina);
}

/* K3: res indicis cotidiani diei (Xar de chorda, ordine formae; liber
 * "pensa" voluminis); vacuum sine volumine */
interior Xar*
pensa_diei (
     constans KalendariumMontatio* m,
                             Dies  dies,
                          Piscina* p)
{
    constans KalendariumFigurae* ctx;

    ctx = (constans KalendariumFigurae*)m->figurae_ctx;
    si (!ctx || !ctx->pensa)
    {
        redde xar_creare(p, (i32)magnitudo(chorda));
    }
    redde pensa_res_diei(pensa_formam_legere(pensa_textum_legere(
        ctx->volumen, m->intern, p), p), dies, p);
}

/* ordines visus diei (A6b): apertae diei assignatae (ordine id),
 * deinde perfectae eo die (ubicumque assignatae), deinde diei
 * assignatae sed alio die perfectae ("done Oct 16") */
interior Xar*
ordines_diei (
     constans KalendariumMontatio* m,
                             Dies  dies,
                          Piscina* piscina)
{
                   Xar* l;
                   Xar* diei;
                   Xar* perfectae;
    constans AgendaRes* r;
                   i32  i;

    l = xar_creare(piscina, (i32)magnitudo(constans AgendaRes*));
    si (!m->documentum || !l)
    {
        redde l;
    }
    diei       = agenda_res_diei(m->documentum, dies, piscina);
    perfectae  = agenda_perfectae_die(m->documentum, dies, piscina);
    per (i = ZEPHYRUM; diei && i < xar_numerus(diei); i++)
    {
        r = *(constans AgendaRes**)xar_obtinere(diei, i);
        si (!r->perfecta)
        {
            *(constans AgendaRes**)xar_addere(l) = r;
        }
    }
    per (i = ZEPHYRUM; perfectae && i < xar_numerus(perfectae); i++)
    {
        *(constans AgendaRes**)xar_addere(l) =
            *(constans AgendaRes**)xar_obtinere(perfectae, i);
    }
    per (i = ZEPHYRUM; diei && i < xar_numerus(diei); i++)
    {
        r = *(constans AgendaRes**)xar_obtinere(diei, i);
        si (r->perfecta && !dies_aequales(r->dies_perfectionis, dies))
        {
            *(constans AgendaRes**)xar_addere(l) = r;
        }
    }
    redde l;
}

/* K3: claves "k0".."k<n-1>" in l */
interior vacuum
claves_pensorum_addere (
         Xar* l,
         i32  numerus,
     Piscina* p)
{
    character id[XVI];
          i32 i;

    per (i = ZEPHYRUM; l && i < numerus; i++)
    {
        sprintf(id, "k%d", (integer)i);
        *(chorda*)xar_addere(l) = chorda_ex_literis(id, p);
    }
}

/* K3: electiones visus diei ordine indicis: res apertae (id), pensa
 * ("k<n>"), res perfectae (id) - Xar de chorda */
interior Xar*
electiones_diei (
     constans KalendariumMontatio* m,
                          Piscina* p)
{
                   Xar* l;
                   Xar* res;
                   Xar* pensa;
    constans AgendaRes* r;
                   b32  posita;
                   i32  i;

    l       = xar_creare(p, (i32)magnitudo(chorda));
    res     = ordines_diei(m, kalendarium_dies_electus(m), p);
    pensa   = pensa_diei(m, kalendarium_dies_electus(m), p);
    posita  = FALSUM;
    per (i = ZEPHYRUM; l && res && i < xar_numerus(res); i++)
    {
        r = *(constans AgendaRes**)xar_obtinere(res, i);
        si (r->perfecta && !posita)
        {
            claves_pensorum_addere(l, pensa ? xar_numerus(pensa)
                : ZEPHYRUM, p);
            posita = VERUM;
        }
        *(chorda*)xar_addere(l) = r->id;
    }
    si (!posita)
    {
        claves_pensorum_addere(l, pensa ? xar_numerus(pensa) : ZEPHYRUM,
            p);
    }
    redde l;
}

/* index rei in ordinibus; -1 si abest */
interior s32
index_rei (
       Xar* l,
    chorda  id)
{
    i32 i;

    per (i = ZEPHYRUM; l && id.mensura > ZEPHYRUM && i < xar_numerus(l);
        i++)
    {
        si (chorda_aequalis((*(constans AgendaRes**)xar_obtinere(l, i))
            ->id, id))
        {
            redde (s32)i;
        }
    }
    redde -I;
}

interior chorda
id_vacuum (
    vacuum)
{
    chorda c;

    c.datum    = NIHIL;
    c.mensura  = ZEPHYRUM;
    redde c;
}

/* res electa: campus res_electa si in ordinibus, aliter prima; chorda
 * vacua si nulla (id in intern documenti). K3: visus diei - res et
 * pensa ("k<n>") ordine indicis (electiones_diei) */
interior chorda
res_electa (
    constans KalendariumMontatio* m,
                             Xar* l,
                         Piscina* p)
{
    chorda* a;
       Xar* e;
       s32  k;
       i32  i;

    a = insula_ramus_attributum(&m->ramus, "res_electa");
    si (visus_diei(m))
    {
        e = electiones_diei(m, p);
        k = ZEPHYRUM;
        per (i = ZEPHYRUM; a && e && i < xar_numerus(e); i++)
        {
            si (chorda_aequalis(*(chorda*)xar_obtinere(e, i), *a))
            {
                k = (s32)i;
                frange;
            }
        }
        redde (e && xar_numerus(e) > ZEPHYRUM)
            ? *(chorda*)xar_obtinere(e, (i32)k) : id_vacuum();
    }
    k = a ? index_rei(l, *a) : -I;
    si (k < ZEPHYRUM && l && xar_numerus(l) > ZEPHYRUM)
    {
        k = ZEPHYRUM;
    }
    redde k >= ZEPHYRUM ? (*(constans AgendaRes**)xar_obtinere(l,
        (i32)k))->id : id_vacuum();
}

/* A6b: pagina in qua res id iacet (-1 si nulla) - infra definita */
interior s32
pagina_rei (
    KalendariumMontatio* m,
                 chorda  id);

/* electio: res et pagina eius (A6b: electio paginam sequitur) */
interior b32
electionem_scribere (
    KalendariumMontatio* m,
                 chorda  id)
{
    character numerus[XXXII];
    character pagina[XVI];
          s32 k;

    si (id.mensura < I || id.mensura >= (i32)magnitudo(numerus))
    {
        redde FALSUM;
    }
    memcpy(numerus, id.datum, (size_t)id.mensura);
    numerus[id.mensura]  = '\0';
    k                    = pagina_rei(m, id);
    si (k < ZEPHYRUM)
    {
        redde campum_scribere(m, "res_electa", numerus);
    }
    sprintf(pagina, "%d", (integer)k);
    redde campos_duos_scribere(m, "res_electa", numerus, "pagina",
        k == ZEPHYRUM ? "" : pagina);
}

interior b32
visus_agendae (
    constans KalendariumMontatio* m)
{
    chorda* a;

    a = insula_ramus_attributum(&m->ramus, "visus");
    redde a && chorda_aequalis_literis(*a, "agenda");
}

interior b32
visus_hebdomadis (
    constans KalendariumMontatio* m)
{
    chorda* a;

    a = insula_ramus_attributum(&m->ramus, "visus");
    redde a && chorda_aequalis_literis(*a, "hebdomas");
}

/* K4: visus monitorum (Reminders) */
interior b32
visus_monitorum (
    constans KalendariumMontatio* m)
{
    chorda* a;

    a = insula_ramus_attributum(&m->ramus, "visus");
    redde a && chorda_aequalis_literis(*a, "monita");
}

/* K5: editio formae (visus monitorum, monita_modus editio) */
interior b32
editio_monitorum (
    constans KalendariumMontatio* m)
{
    chorda* a;

    a = insula_ramus_attributum(&m->ramus, "monita_modus");
    redde visus_monitorum(m) && a && chorda_aequalis_literis(*a,
        "editio");
}

/* grex visus agendae: rubrica (vacua = sine rubrica) et res apertae
 * eius, ordine diei (sine die ultimae) */
nomen structura {
    chorda  rubrica;
       Xar* res;   /* constans AgendaRes* */
} GrexAgendae;

/* a ante b in grege: datae ordine diei, deinde sine die; creatio */
interior b32
ante_in_agenda (
    constans AgendaRes* a,
    constans AgendaRes* b)
{
    s32 c;

    si (a->dies_posita != b->dies_posita)
    {
        redde a->dies_posita;
    }
    si (a->dies_posita)
    {
        c = fasti_comparare(a->dies, b->dies);
        si (c != ZEPHYRUM)
        {
            redde c < ZEPHYRUM;
        }
    }
    redde a->ordo < b->ordo;
}

/* res in gregem ordine inserere */
interior vacuum
in_gregem_inserere (
                   Xar* l,
    constans AgendaRes* r)
{
    i32 k;
    i32 j;

    k = ZEPHYRUM;
    dum (   k < xar_numerus(l)
         && ante_in_agenda(*(constans AgendaRes**)xar_obtinere(l, k),
         r))
    {
        k++;
    }
    (vacuum)xar_addere(l);
    per (j = xar_numerus(l) - I; j > k; j--)
    {
        *(constans AgendaRes**)xar_obtinere(l, j) =
            *(constans AgendaRes**)xar_obtinere(l, j - I);
    }
    *(constans AgendaRes**)xar_obtinere(l, k) = r;
}

/* greges visus agendae: rubricae ordine canonico (filtro: sola eius),
 * deinde res sine rubrica (non sub filtro); greges vacui absunt */
interior Xar*
greges_agendae (
     constans KalendariumMontatio* m,
                          Piscina* p)
{
                    Xar* greges;
                    Xar* apertae;
                    Xar* rubricae;
                 chorda* filtrum;
            GrexAgendae  g;
     constans AgendaRes* r;
                    i32  i;
                    i32  j;

    greges = xar_creare(p, (i32)magnitudo(GrexAgendae));
    si (!m->documentum || !greges)
    {
        redde greges;
    }
    apertae   = agenda_apertae(m->documentum, p);
    rubricae  = agenda_rubricae(m->documentum, p);
    filtrum   = insula_ramus_attributum(&m->ramus, "rubrica_filtrum");
    per (i = ZEPHYRUM; rubricae && i <= xar_numerus(rubricae); i++)
    {
        si (i < xar_numerus(rubricae))
        {
            g.rubrica = *(chorda*)xar_obtinere(rubricae, i);
            si (filtrum && !chorda_aequalis(*filtrum, g.rubrica))
            {
                perge;
            }
        }
        alioquin
        {
            si (filtrum)
            {
                frange;
            }
            g.rubrica.datum    = NIHIL;
            g.rubrica.mensura  = ZEPHYRUM;
        }
        g.res = xar_creare(p, (i32)magnitudo(constans AgendaRes*));
        per (j = ZEPHYRUM; apertae && j < xar_numerus(apertae); j++)
        {
            r = *(constans AgendaRes**)xar_obtinere(apertae, j);
            si (  g.rubrica.mensura > ZEPHYRUM
                ? rubricam_habet(r->rubricae, g.rubrica)
                : xar_numerus(r->rubricae) == ZEPHYRUM)
            {
                in_gregem_inserere(g.res, r);
            }
        }
        si (xar_numerus(g.res) > ZEPHYRUM)
        {
            *(GrexAgendae*)xar_addere(greges) = g;
        }
    }
    redde greges;
}

/* A6a: res perfectae visus agendae (perfectione novissima primum;
 * filtro: solae rubricae eius) */
interior Xar*
perfectae_agendae (
     constans KalendariumMontatio* m,
                          Piscina* p)
{
                    Xar* omnes;
                    Xar* l;
                 chorda* filtrum;
     constans AgendaRes* r;
                    i32  i;

    omnes = m->documentum ? agenda_perfectae(m->documentum,
        p) : NIHIL;
    filtrum = insula_ramus_attributum(&m->ramus, "rubrica_filtrum");
    si (!omnes || !filtrum)
    {
        redde omnes;
    }
    l = xar_creare(p, (i32)magnitudo(constans AgendaRes*));
    per (i = ZEPHYRUM; l && i < xar_numerus(omnes); i++)
    {
        r = *(constans AgendaRes**)xar_obtinere(omnes, i);
        si (rubricam_habet(r->rubricae, *filtrum))
        {
            *(constans AgendaRes**)xar_addere(l) = r;
        }
    }
    redde l;
}

/* res apertae visus agendae: greges iuncti (res in gregibus pluribus
 * pluries) */
interior Xar*
apertae_agendae (
     constans KalendariumMontatio* m,
                          Piscina* p)
{
            Xar* l;
            Xar* greges;
    GrexAgendae* g;
            i32  i;
            i32  j;

    l       = xar_creare(p, (i32)magnitudo(constans AgendaRes*));
    greges  = greges_agendae(m, p);
    per (i = ZEPHYRUM; l && greges && i < xar_numerus(greges); i++)
    {
        g = (GrexAgendae*)xar_obtinere(greges, i);
        per (j = ZEPHYRUM; j < xar_numerus(g->res); j++)
        {
            *(constans AgendaRes**)xar_addere(l) =
                *(constans AgendaRes**)xar_obtinere(g->res, j);
        }
    }
    redde l;
}

/* ordines currentes (Xar de constans AgendaRes*): visus diei, aut
 * agendae = apertae (greges) deinde perfectae (A6a) */
interior Xar*
ordines_currentes (
     constans KalendariumMontatio* m,
                          Piscina* p)
{
    Xar* l;
    Xar* perfectae;
    i32  i;

    si (!visus_agendae(m))
    {
        redde ordines_diei(m, kalendarium_dies_electus(m), p);
    }
    l          = apertae_agendae(m, p);
    perfectae  = perfectae_agendae(m, p);
    per (i = ZEPHYRUM; l && perfectae
        && i < xar_numerus(perfectae); i++)
    {
        *(constans AgendaRes**)xar_addere(l) =
            *(constans AgendaRes**)xar_obtinere(perfectae, i);
    }
    redde l;
}

/* post rem e ordinibus remotam: electio ad indicem eundem (aut
 * ultimum) ordinum novorum */
interior vacuum
electionem_reficere (
    KalendariumMontatio* m,
                    s32  index,
                Piscina* p)
{
    Xar* l;
    i32  n;

    l = ordines_currentes(m, p);
    n = l ? xar_numerus(l) : ZEPHYRUM;
    si (n > ZEPHYRUM)
    {
        /* index ignotus (-1) aut ultra finem: ordo ultimus */
        (vacuum)electionem_scribere(m, (*(constans AgendaRes**)
            xar_obtinere(l, (index < ZEPHYRUM || (i32)index >= n)
            ? n - I : (i32)index))->id);
    }
}


/* ==================================================
 * Actio
 * ================================================== */

/* visus mensis: ictus in cellula (id = dies ISO) diem eligit; claves
 * per tabulam mandatorum */
interior b32
ictus_mensis (
    KalendariumMontatio* m,
              Componens* nodus)
{
    Dies d;

    si (   nodus && fasti_parsare_iso(nodus->id, &d)
        && fasti_dies_valida(d))
    {
        redde diem_scribere(m, d);
    }
    redde FALSUM;
}


/* ==================================================
 * Prompta (A3b): linea una per vim.h (modus inserendi)
 * ================================================== */

/* Enter: textus in actum agendae per genus; VERUM si actum (prompta
 * tunc clauditur), FALSUM = recusatum (prompta manet) */
/* A7: verbum in lista spatiis divisa? */
interior b32
verbum_in_lista (
     chorda  lista,
     chorda  verbum,
    Piscina* p)
{
    chorda spatium;

    spatium = chorda_ex_literis(" ", p);
    redde chorda_continet(chorda_concatenare(spatium,
        chorda_concatenare(
        lista, spatium, p), p), chorda_concatenare(spatium,
        chorda_concatenare(verbum, spatium, p), p));
}

/* A7: rubricae in linea - "#verbum" e textu: titulus = verba cetera
 * (spatio singulo iuncta), rubricae = verba post '#' minusculis, si
 * validae, sine iteratione, spatio iunctae; invalida ("#a/b", "#")
 * in titulo manent */
interior vacuum
rubricas_extrahere (
     chorda  textus,
    Piscina* p,
     chorda* titulus,
     chorda* rubricae)
{
     character* t;
     character* r;
           i32  nt;
           i32  nr;
           i32  i;
           i32  j;
           i32  k;
        chorda  verbum;
        chorda  iam;

    t   = (character*)piscina_allocare(p, (memoriae_index)textus.mensura
        + I);
    r   = (character*)piscina_allocare(p, (memoriae_index)textus.mensura
        + I);
    nt  = ZEPHYRUM;
    nr  = ZEPHYRUM;
    i   = ZEPHYRUM;
    dum (t && r && i < textus.mensura)
    {
        dum (i < textus.mensura && textus.datum[i] == ' ')
        {
            i++;
        }
        j = i;
        dum (j < textus.mensura && textus.datum[j] != ' ')
        {
            j++;
        }
        si (j == i)
        {
            frange;
        }
        verbum.datum = (i8*)(r + nr + (nr
            > ZEPHYRUM ? I : ZEPHYRUM));
        verbum.mensura = ZEPHYRUM;
        si (textus.datum[i] == '#' && j - i > I)
        {
            /* candidatum minusculis in r (post spatium) */
            per (k = i + I; k < j; k++)
            {
                character ch;

                ch = (character)textus.datum[k];
                si (ch >= 'A' && ch <= 'Z')
                {
                    ch = (character)(ch - 'A' + 'a');
                }
                verbum.datum[verbum.mensura++] = (i8)ch;
            }
        }
        si (verbum.mensura > ZEPHYRUM && rubrica_valida(verbum))
        {
            /* iterata non additur */
            iam.datum    = (i8*)r;
            iam.mensura  = nr;
            si (!verbum_in_lista(iam, verbum, p))
            {
                si (nr > ZEPHYRUM)
                {
                    r[nr] = ' ';
                }
                nr += (nr > ZEPHYRUM ? I : ZEPHYRUM) + verbum.mensura;
            }
        }
        alioquin
        {
            si (nt > ZEPHYRUM)
            {
                t[nt++] = ' ';
            }
            memcpy(t + nt, textus.datum + i, (size_t)(j - i));
            nt += j - i;
        }
        i = j;
    }
    titulus->datum     = (i8*)t;
    titulus->mensura   = t ? nt : ZEPHYRUM;
    rubricae->datum    = (i8*)r;
    rubricae->mensura  = r ? nr : ZEPHYRUM;
}

/* rubricae a et b iunctae (spatio), b sine iteratione earum quae
 * in a (aut prius in b) sunt */
interior chorda
rubricas_miscere (
     chorda  a,
     chorda  b,
    Piscina* p)
{
    chorda res;
    chorda verbum;
       i32 i;
       i32 j;

    res  = a;
    i    = ZEPHYRUM;
    dum (i < b.mensura)
    {
        dum (i < b.mensura && b.datum[i] == ' ')
        {
            i++;
        }
        j = i;
        dum (j < b.mensura && b.datum[j] != ' ')
        {
            j++;
        }
        si (j == i)
        {
            frange;
        }
        verbum.datum    = b.datum + i;
        verbum.mensura  = j - i;
        si (!verbum_in_lista(res, verbum, p))
        {
            res = res.mensura == ZEPHYRUM
                ? chorda_transcribere(verbum, p)
                : chorda_concatenare(res, chorda_concatenare(
                    chorda_ex_literis(" ", p), verbum, p), p);
        }
        i = j;
    }
    redde res;
}

interior b32
promptam_committere (
    KalendariumMontatio* m,
                 chorda  genus,
                 chorda  textus,
                Piscina* p)
{
    Xar* l;
 chorda  id;
   Dies  d;
    s32  index;

    si (!m->documentum)
    {
        redde FALSUM;
    }
    d   = kalendarium_dies_electus(m);
    l   = ordines_currentes(m, p);
    id  = res_electa(m, l, p);
    si (chorda_aequalis_literis(genus, "nova"))
    {
        chorda titulus;
        chorda rubricae;

        /* A7: "#verbum" in rubricas */
        rubricas_extrahere(textus, p, &titulus, &rubricae);
        si (titulus.mensura == ZEPHYRUM)
        {
            redde FALSUM;
        }
        id = agenda_rem_creare(m->documentum, titulus);
        si (id.mensura == ZEPHYRUM)
        {
            redde FALSUM;
        }
        si (visus_agendae(m))
        {
            /* agenda: sine die; rubrica filtri si posita */
            chorda* filtrum;

            filtrum = insula_ramus_attributum(&m->ramus,
                "rubrica_filtrum");
            si (filtrum)
            {
                rubricae = rubricas_miscere(*filtrum, rubricae, p);
            }
        }
        alioquin si (agenda_diem_ponere(m->documentum, id, &d)
                     <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        si (rubricae.mensura > ZEPHYRUM)
        {
            (vacuum)agenda_rubricas_ponere(m->documentum, id, rubricae);
        }
        redde electionem_scribere(m, id);
    }
    si (chorda_aequalis_literis(genus, "filtrum"))
    {
        /* vacuum = filtrum tollere; aliter rubrica valida */
        si (textus.mensura == ZEPHYRUM)
        {
            redde campos_duos_scribere(m, "rubrica_filtrum", "",
                "pagina", "");
        }
        redde rubrica_valida(textus) && campos_duos_scribere(m,
            "rubrica_filtrum", chorda_ut_cstr(textus, p), "pagina", "");
    }
    si (id.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (chorda_aequalis_literis(genus, "rubricae"))
    {
        redde agenda_rubricas_ponere(m->documentum, id, textus)
            > ZEPHYRUM;
    }
    si (chorda_aequalis_literis(genus, "nota"))
    {
        redde agenda_notam_addere(m->documentum, id, hodie(m), textus)
            > ZEPHYRUM;
    }
    si (chorda_aequalis_literis(genus, "titulus"))
    {
        constans AgendaRes* r;
                    chorda  titulus;
                    chorda  rubricae;

        /* A7: "#verbum" rubricis ADDITUR (nulla tollitur) */
        rubricas_extrahere(textus, p, &titulus, &rubricae);
        r = agenda_res(m->documentum, id);
        si (   !r || (titulus.mensura == ZEPHYRUM
                   && rubricae.mensura == ZEPHYRUM))
        {
            redde FALSUM;
        }
        si (   titulus.mensura > ZEPHYRUM
            && agenda_titulum_ponere(m->documentum, id, titulus)
               <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        si (rubricae.mensura == ZEPHYRUM)
        {
            redde VERUM;
        }
        redde agenda_rubricas_ponere(m->documentum, id,
            rubricas_miscere(
            rubricas_iungere(r->rubricae, p), rubricae, p)) > ZEPHYRUM;
    }
    si (chorda_aequalis_literis(genus, "dies"))
    {
        Dies nova;

        index = index_rei(l, id);
        si (textus.mensura == ZEPHYRUM)
        {
            si (agenda_diem_ponere(m->documentum, id, NIHIL)
                <= ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
        alioquin si (   !fasti_parsare_iso(textus, &nova)
                     || !fasti_dies_valida(nova)
                     || agenda_diem_ponere(m->documentum, id, &nova)
                        <= ZEPHYRUM)
        {
            redde FALSUM;
        }
        electionem_reficere(m, index, p);
        redde VERUM;
    }
    redde FALSUM;
}

/* clavis dum prompta aperta est: Esc claudit, Enter committit, ceterae
 * per vim (modus inserendi, linea una) */
interior b32
agere_promptam (
    KalendariumMontatio* m,
       constans Eventus* ev,
                 chorda  genus,
                Piscina* p)
{
           chorda textus;
    PromptaExitus exitus;

    exitus = prompta_clavem_agere(&m->ramus, actio_calendarii, ev,
        &textus,
        p);
    si (exitus == PROMPTA_REDITUS)
    {
        si (promptam_committere(m, genus, textus, p))
        {
            (vacuum)prompta_claudere(&m->ramus, actio_calendarii, p);
        }
        redde VERUM;
    }
    redde exitus != PROMPTA_NIHIL;
}

/* P6b: ordo signatus "n<k>" visus diei - introitus k diei electi fonti
 * suo redditur (fasti_fontes_aperire); FALSUM si ordo alius aut fons
 * sine aperire */
interior b32
signatum_aperire (
    KalendariumMontatio* m,
     constans Componens* nodus,
                Piscina* p)
{
     constans KalendariumFigurae* ctx;
                             Xar* signa;
                          chorda  n;
                             s32  k;

    ctx = (constans KalendariumFigurae*)m->figurae_ctx;
    si (   !ctx || !nodus || nodus->partes != PARTES_ITEM
        || nodus->id.mensura < II || nodus->id.datum[ZEPHYRUM] != 'n')
    {
        redde FALSUM;
    }
    n.datum    = nodus->id.datum + I;
    n.mensura  = nodus->id.mensura - I;
    si (!chorda_ut_s32(n, &k) || k < ZEPHYRUM)
    {
        redde FALSUM;
    }
    signa = signati(m, kalendarium_dies_electus(m),
        kalendarium_dies_electus(m), p);
    redde signa && k < (s32)xar_numerus(signa) && fasti_fontes_aperire(
        ctx->fontes, (constans FastiIntroitus*)xar_obtinere(signa,
        (i32)k));
}

/* visus indicis (dies, agenda): ictus in ordine ("r<id>", "r<id>-<k>")
 * rem eligit; claves per tabulam mandatorum */
interior b32
ictus_ordinis (
    KalendariumMontatio* m,
              Componens* nodus)
{
    chorda id;
       s32 n;

    /* K3: ordo pensi "k<n>" (visus diei) */
    si (   nodus && visus_diei(m)
        && numerus_identitatis(nodus->id, 'k', &n) && n >= ZEPHYRUM)
    {
        redde electionem_scribere(m, nodus->id);
    }
    /* "r<id>" (dies), "r<id>-<grex>" (agenda), "q<id>" (perfectae) */
    si (   nodus && (   frustum_identitatis(nodus->id, 'r', &id)
                     || frustum_identitatis(nodus->id, 'q', &id)))
    {
        redde electionem_scribere(m, id);
    }
    redde FALSUM;
}


/* ==================================================
 * Index paginatus (A6b): ordines visus diei et agendae, paginae
 * ================================================== */

#define KALENDARIUM_BARRA_LINEAE    III   /* barra globulorum */
#define KALENDARIUM_CAPUT_LINEAE    II    /* caput indicis */

interior s32
capacitas_indicis (
    constans KalendariumMontatio* m);

/* K4: textus in lineas columnarum n (ad spatia; verbum longius
 * frangitur); Xar de chorda (frusta textus ipsius, spatiis extremis
 * omissis) */
interior Xar*
lineas_involvere (
      chorda  textus,
         s32  columnae,
     Piscina* p)
{
       Xar* l;
       i32  i;
       i32  j;
       i32  n;
    chorda  linea;

    l = xar_creare(p, (i32)magnitudo(chorda));
    n = columnae > ZEPHYRUM ? (i32)columnae : I;
    i = ZEPHYRUM;
    dum (l && i < textus.mensura)
    {
        dum (i < textus.mensura && textus.datum[i] == ' ')
        {
            i++;
        }
        si (i >= textus.mensura)
        {
            frange;
        }
        si (textus.mensura - i <= n)
        {
            j = textus.mensura;
        }
        alioquin
        {
            /* spatium ultimum intra n+1 (linea plena ante spatium) */
            j = i + n;
            dum (j > i && textus.datum[j] != ' ')
            {
                j--;
            }
            si (j == i)
            {
                j = i + n;
            }
        }
        linea.datum    = textus.datum + i;
        linea.mensura  = j - i;
        dum (   linea.mensura > ZEPHYRUM
             && linea.datum[linea.mensura - I] == ' ')
        {
            linea.mensura--;
        }
        *(chorda*)xar_addere(l)  = linea;
        i                        = j;
    }
    redde l;
}

/* K4: columnae textus ordinis monitorum (x + XXII, margo IV): ex
 * superficie (album) et ex finibus ordinis (pictura) eaedem */
interior s32
columnae_textus (
    constans KalendariumMontatio* m)
{
    s32 columnae;

    columnae = attributum_s32(&m->ramus, "superficies_latitudo",
        superficies_ordinaria(m, VERUM)) / KALENDARIUM_LITTERA - II;
    redde (columnae * KALENDARIUM_LITTERA - XXVI) / KALENDARIUM_LITTERA;
}

/* K4: forma monitorum ex libro "pensa" (NIHIL sine volumine) */
interior PensaForma*
forma_monitorum (
     constans KalendariumMontatio* m,
                          Piscina* p)
{
    constans KalendariumFigurae* ctx;

    ctx = (constans KalendariumFigurae*)m->figurae_ctx;
    si (!ctx || !ctx->volumen)
    {
        redde NIHIL;
    }
    redde pensa_formam_legere(pensa_textum_legere(ctx->volumen,
        m->intern, p), p);
}

/* K4: ordines monitorum: fascia "m", per gregem k titulus "h<k>",
 * vitium "v<k>" (altitudo = lineae involutae + I), res "u<k>-<j>";
 * sine gregibus "nullum". Res albi 0 (nihil eligitur) */
interior vacuum
monita_in_album (
    constans KalendariumMontatio* m,
                           Album* l,
                         Piscina* p)
{
                PensaForma* forma;
        constans PensaGrex* g;
                 character  id[XXXII];
                       i32  k;
                       i32  j;

    (vacuum)album_addere(l, "m", ALBUM_FASCIA, II, ZEPHYRUM);
    forma = forma_monitorum(m, p);
    si (!forma || xar_numerus(forma->greges) == ZEPHYRUM)
    {
        (vacuum)album_addere(l, "nullum", ALBUM_RES, II, ZEPHYRUM);
        redde;
    }
    per (k = ZEPHYRUM; k < xar_numerus(forma->greges); k++)
    {
        g = (constans PensaGrex*)xar_obtinere(forma->greges, k);
        sprintf(id, "h%d", (integer)k);
        (vacuum)album_addere(l, id, ALBUM_TITULUS, II, ZEPHYRUM);
        si (g->vitium.mensura > ZEPHYRUM)
        {
            sprintf(id, "v%d", (integer)k);
            (vacuum)album_addere(l, id, ALBUM_RES, (s32)xar_numerus(
                lineas_involvere(g->vitium, columnae_textus(m), p)) + I,
                ZEPHYRUM);
        }
        per (j = ZEPHYRUM; j < xar_numerus(g->res); j++)
        {
            sprintf(id, "u%d-%d", (integer)k, (integer)j);
            (vacuum)album_addere(l, id, ALBUM_RES, II, ZEPHYRUM);
        }
    }
}

/* K3: titulus "k" et ordines "k<n>" (res albi -(n+1)) */
interior vacuum
pensa_in_album (
     Album* l,
       Xar* pensa)
{
    character id[XVI];
          i32 n;

    si (!pensa || xar_numerus(pensa) == ZEPHYRUM)
    {
        redde;
    }
    (vacuum)album_addere(l, "k", ALBUM_TITULUS, II, ZEPHYRUM);
    per (n = ZEPHYRUM; n < xar_numerus(pensa); n++)
    {
        sprintf(id, "k%d", (integer)n);
        (vacuum)album_addere(l, id, ALBUM_RES, II, -(s32)(n + I));
    }
}

/* album indicis visus currentis (dies aut agenda), ordine picturae:
 * dies - apertae "r<id>", "k" (titulus) et pensa "k<n>" (K3), "c"
 * (titulus), perfectae "r<id>"; agenda -
 * "g<k>" (titulus) et "r<id>-<k>", "p" (fascia), "p<k>" (titulus),
 * "q<id>". Altitudo: II + notae (dies: omnes; agenda: electae solius).
 * Paginae per album (nomenclator-plan U1). */
interior Album*
ordines_indicis (
     constans KalendariumMontatio* m,
                          Piscina* p)
{
                  Album* l;
                    Xar* res;
                    Xar* signa;
                    Xar* greges;
                    Xar* perfectae;
                    Xar* pensa;
            GrexAgendae* g;
     constans AgendaRes* r;
              character  id[XLVIII];
                 chorda  electa;
                    s32  k;
                    b32  divisor;
                    i32  i;
                    i32  j;

    l = album_creare(p, capacitas_indicis(m));
    si (!l)
    {
        redde l;
    }
    si (visus_monitorum(m))
    {
        monita_in_album(m, l, p);
        redde l;
    }
    si (visus_diei(m))
    {
        /* P6: dies signati supra res ("n<k>", ordine fontium) */
        signa = signati(m, kalendarium_dies_electus(m),
            kalendarium_dies_electus(m), p);
        per (i = ZEPHYRUM; signa && i < xar_numerus(signa); i++)
        {
            sprintf(id, "n%d", (integer)i);
            (vacuum)album_addere(l, id, ALBUM_RES, II, ZEPHYRUM);
        }
        res      = ordines_diei(m, kalendarium_dies_electus(m), p);
        pensa    = pensa_diei(m, kalendarium_dies_electus(m), p);
        divisor  = FALSUM;
        per (i = ZEPHYRUM; res && i < xar_numerus(res); i++)
        {
            r = *(constans AgendaRes**)xar_obtinere(res, i);
            si (r->perfecta && !divisor)
            {
                /* K3: pensa inter apertas et perfectas */
                pensa_in_album(l, pensa);
                (vacuum)album_addere(l, "c", ALBUM_TITULUS, II,
                    ZEPHYRUM);
                divisor = VERUM;
            }
            sprintf(id, "r%.*s", (integer)r->id.mensura,
                (constans character*)r->id.datum);
            (vacuum)album_addere(l, id, ALBUM_RES, (s32)(II
                + xar_numerus(r->notae)), (s32)r->ordo);
        }
        si (!divisor)
        {
            pensa_in_album(l, pensa);
        }
        redde l;
    }
    greges = greges_agendae(m, p);
    electa = res_electa(m, ordines_currentes(m, p), p);
    per (i = ZEPHYRUM; greges && i < xar_numerus(greges); i++)
    {
        g = (GrexAgendae*)xar_obtinere(greges, i);
        sprintf(id, "g%d", (integer)i);
        (vacuum)album_addere(l, id, ALBUM_TITULUS, II, ZEPHYRUM);
        per (j = ZEPHYRUM; j < xar_numerus(g->res); j++)
        {
            r = *(constans AgendaRes**)xar_obtinere(g->res, j);
            sprintf(id, "r%.*s-%d", (integer)r->id.mensura,
                (constans character*)r->id.datum, (integer)i);
            (vacuum)album_addere(l, id, ALBUM_RES, (s32)(II
                + (chorda_aequalis(r->id,
                electa) ? xar_numerus(r->notae)
                : ZEPHYRUM)), (s32)r->ordo);
        }
    }
    perfectae = perfectae_agendae(m, p);
    si (!perfectae || xar_numerus(perfectae) == ZEPHYRUM)
    {
        redde l;
    }
    (vacuum)album_addere(l, "p", ALBUM_FASCIA, II, ZEPHYRUM);
    k = -I;
    per (j = ZEPHYRUM; j < xar_numerus(perfectae); j++)
    {
        r = *(constans AgendaRes**)xar_obtinere(perfectae, j);
        si (   j == ZEPHYRUM || !dies_aequales(r->dies_perfectionis,
                (*(constans AgendaRes**)xar_obtinere(perfectae, j - I))
                ->dies_perfectionis))
        {
            k++;
            sprintf(id, "p%d", (integer)k);
            (vacuum)album_addere(l, id, ALBUM_TITULUS, II, ZEPHYRUM);
        }
        sprintf(id, "q%.*s", (integer)r->id.mensura,
            (constans character*)r->id.datum);
        (vacuum)album_addere(l, id, ALBUM_RES, (s32)(II
            + (chorda_aequalis(r->id, electa) ? xar_numerus(r->notae)
            : ZEPHYRUM)), (s32)r->ordo);
    }
    redde l;
}

/* capacitas indicis in cellulis: altitudo superficiei (cellulae) minus
 * margines (II), barra, titulus, prompta (si aperta); dies: dimidium
 * corporis (dispositio PARS L: pavimentum); minus caput indicis. Eadem
 * arithmetica ac compositor (kalendarium_componere) - pura. */
interior s32
capacitas_indicis (
    constans KalendariumMontatio* m)
{
    s32 corpus;

    corpus = attributum_s32(&m->ramus, "superficies_altitudo",
        superficies_ordinaria(m, FALSUM)) / KALENDARIUM_LINEA - II
        - KALENDARIUM_BARRA_LINEAE - (visus_diei(m)
        ? KALENDARIUM_TITULI_DIEI : KALENDARIUM_TITULI_LINEAE);
    si (visus_diei(m) || editio_monitorum(m))
    {
        corpus = corpus * L / C;
    }
    /* A6e: prompta in regione indicis */
    redde corpus - KALENDARIUM_CAPUT_LINEAE - (prompta_aperta(&m->ramus,
        NIHIL)
        ? II : ZEPHYRUM);
}

/* pagina currens (campus "pagina"), ad paginas albi coacta */
interior s32
pagina_currens (
    constans KalendariumMontatio* m,
                           Album* l)
{
    redde album_pagina_coacta(l, attributum_s32(&m->ramus, "pagina",
        ZEPHYRUM));
}

interior s32
pagina_rei (
    KalendariumMontatio* m,
                 chorda  id)
{
                 Album* l;
               Piscina* p;
    constans AgendaRes* r;
                   s32  res;
                   s32  n;

    p = m->figurae_ctx ? ((KalendariumFigurae*)m->figurae_ctx)->scheda
                       : NIHIL;
    si (!(visus_diei(m) || visus_agendae(m)) || !p)
    {
        redde -I;
    }
    /* K3: pensum "k<n>" (visus diei) = res albi -(n+1); aliter res albi
     * = ordinalis creationis */
    si (   visus_diei(m) && numerus_identitatis(id, 'k', &n)
        && n >= ZEPHYRUM)
    {
        res = -(n + I);
    }
    alioquin
    {
        r = m->documentum ? agenda_res(m->documentum, id) : NIHIL;
        si (!r)
        {
            redde -I;
        }
        res = (s32)r->ordo;
    }
    l = ordines_indicis(m, p);
    /* res iterata (agenda): pagina currens praefertur */
    redde l ? album_pagina_rei(l, res, pagina_currens(m, l)) : -I;
}

/* res viva cuius ordinalis creationis = ordo (res albi); NIHIL si
 * nulla */
interior constans AgendaRes*
res_ordinis (
    constans KalendariumMontatio* m,
                             s32  ordo)
{
    constans AgendaRes* r;
                   i32  i;

    per (i = ZEPHYRUM; m->documentum
        && i < agenda_numerus_rerum(m->documentum); i++)
    {
        r = agenda_res_index(m->documentum, i);
        si (r && (s32)r->ordo == ordo)
        {
            redde r;
        }
    }
    redde NIHIL;
}

/* pagina currens et numerus paginarum (figurae; vacuum: 0 et 1) */
interior vacuum
paginae_status (
    constans KalendariumMontatio* m,
                         Piscina* p,
                             s32* k,
                             s32* n)
{
    Album* l;

    l   = ordines_indicis(m, p);
    *n  = album_paginae(l);
    *k  = pagina_currens(m, l);
}

/* paginam vertere (gradus -1 / +1): res prima paginae novae electa */
interior b32
paginam_vertere (
    KalendariumMontatio* m,
                Piscina* p,
                    s32  gradus)
{
                 Album* l;
                   s32  k;
                   s32  res;
    constans AgendaRes* r;
             character  pagina[XVI];
             character  id[XVI];

    l = ordines_indicis(m, p);
    si (!l)
    {
        redde VERUM;
    }
    k = pagina_currens(m, l) + gradus;
    si (k < ZEPHYRUM || k >= album_paginae(l))
    {
        redde VERUM;
    }
    sprintf(pagina, "%d", (integer)k);
    res = album_res_prima(l, k);
    /* K3: pagina a pensa incipiens: pensum electum */
    si (res < ZEPHYRUM)
    {
        sprintf(id, "k%d", (integer)(-res - I));
        redde campos_duos_scribere(m, "pagina", pagina, "res_electa",
            id);
    }
    r = res_ordinis(m, res);
    si (r)
    {
        redde campos_duos_scribere(m, "pagina", pagina, "res_electa",
            chorda_ut_cstr(r->id, p));
    }
    redde campum_scribere(m, "pagina", pagina);
}


/* ==================================================
 * Tabula mandatorum (claves; postea mus et index mandatorum)
 * ================================================== */

/* visus in quibus mandatum valet (larva) */
#define VISUS_MENSIS   I
#define VISUS_DIEI     II
#define VISUS_AGENDAE  IV
#define VISUS_HEBDOMADIS  VIII
#define VISUS_MONITORUM   XVI    /* K4: Reminders */
#define VISUS_INDICIS  (VISUS_DIEI | VISUS_AGENDAE)   /* ordines */

/* requisita: quod mandatum praesto facit (data, non functio) */
#define REQUIRIT_REM      I    /* res electa */
#define REQUIRIT_FILTRUM  II   /* filtrum positum */
#define REQUIRIT_SIGNANDUM  IV   /* res electa, aut pensum hodie aut
                                  * ante (K3) */

/* contextus: semel per eventum computatus */
nomen structura {
    KalendariumMontatio* m;
                Piscina* p;
                   Dies  dies;       /* dies electa */
                    Xar* ordines;    /* ordines currentes */
                 chorda  id;         /* res electa, vacua = nulla */
                    s32  index;      /* -1 = nulla */
     constans AgendaRes* r;
                    s32  pensum;      /* K3: index pensi, -1 = nullum */
                 chorda  res_pensi;   /* textus eius */
                    b32  signandum;   /* dies hodie aut ante */
} ContextusMandati;

interior b32
fac_diem_priorem (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde diem_scribere(cm->m, fasti_addere_dies(cm->dies, -I));
}

interior b32
fac_diem_proximum (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde diem_scribere(cm->m, fasti_addere_dies(cm->dies, I));
}

interior b32
fac_hebdomadem_priorem (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde diem_scribere(cm->m, fasti_addere_dies(cm->dies, -VII));
}

interior b32
fac_hebdomadem_proximam (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde diem_scribere(cm->m, fasti_addere_dies(cm->dies, VII));
}

/* dies ad finem mensis praecisa (fasti_addere_menses) */
interior b32
fac_mensem_priorem (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde diem_scribere(cm->m, fasti_addere_menses(cm->dies, -I));
}

interior b32
fac_mensem_proximum (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde diem_scribere(cm->m, fasti_addere_menses(cm->dies, I));
}

interior b32
fac_hodie (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde diem_scribere(cm->m, hodie(cm->m));
}

interior b32
fac_diem_aperire (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visum_ponere(cm->m, "dies");
}

/* res proxima/prior: res in gregibus pluribus iterata praetereunt */
interior b32
rem_gradi (
    ContextusMandati* cm,
                 s32  gradus)
{
    constans AgendaRes* proxima;
                   s32  k;

    si (cm->index < ZEPHYRUM)
    {
        redde VERUM;
    }
    k = cm->index;
    dum (   k + gradus >= ZEPHYRUM && k + gradus < (s32)xar_numerus(
        cm->ordines))
    {
        k        += gradus;
        proxima  = *(constans AgendaRes**)xar_obtinere(cm->ordines,
            (i32)k);
        si (!chorda_aequalis(proxima->id, cm->id))
        {
            redde electionem_scribere(cm->m, proxima->id);
        }
    }
    redde VERUM;
}

/* K3: visus diei - electio proxima/prior in electionibus diei (res et
 * pensa) */
interior b32
electionem_gradi (
    ContextusMandati* cm,
                 s32  gradus)
{
    Xar* e;
    s32  k;
    i32  i;

    e = electiones_diei(cm->m, cm->p);
    k = -I;
    per (i = ZEPHYRUM; e && i < xar_numerus(e); i++)
    {
        si (chorda_aequalis(*(chorda*)xar_obtinere(e, i), cm->id))
        {
            k = (s32)i;
            frange;
        }
    }
    si (   k < ZEPHYRUM || k + gradus < ZEPHYRUM
        || k + gradus >= (s32)xar_numerus(e))
    {
        redde VERUM;
    }
    redde electionem_scribere(cm->m, *(chorda*)xar_obtinere(e,
        (i32)(k + gradus)));
}

interior b32
fac_rem_proximam (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visus_diei(cm->m) ? electionem_gradi(cm, I) : rem_gradi(cm,
        I);
}

interior b32
fac_rem_priorem (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visus_diei(cm->m) ? electionem_gradi(cm, -I)
                            : rem_gradi(cm, -I);
}

/* dies perfectionis = hodie ex porta; agenda: res perfecta abit -
 * electio ad ordinem proximum. K3: pensum signum ponit aut tollit (die
 * electo; clavis consumitur utcumque) */
interior b32
fac_perficere (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;
     PensaDocumentum* doc;

    si (cm->pensum >= ZEPHYRUM)
    {
        doc = ((KalendariumFigurae*)cm->m->figurae_ctx)->pensa;
        si (doc)
        {
            (vacuum)pensa_ponere(doc, cm->dies, cm->res_pensi,
                !pensa_factum(doc, cm->dies, cm->res_pensi));
        }
        redde VERUM;
    }
    (vacuum)(cm->r->perfecta
        ? agenda_perfectionem_tollere(cm->m->documentum, cm->id)
        : agenda_perficere(cm->m->documentum, cm->id, hodie(cm->m)));
    si (visus_agendae(cm->m))
    {
        electionem_reficere(cm->m, cm->index, cm->p);
    }
    redde VERUM;
}

interior b32
fac_delere (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    (vacuum)agenda_rem_delere(cm->m->documentum, cm->id);
    electionem_reficere(cm->m, cm->index, cm->p);
    redde VERUM;
}

interior b32
fac_revocare (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    (vacuum)agenda_revocare(cm->m->documentum);
    redde VERUM;
}

interior b32
fac_reficere (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    (vacuum)agenda_reficere(cm->m->documentum);
    redde VERUM;
}

/* res ad diem priorem/proximum (visus manet) */
interior b32
rem_movere (
    ContextusMandati* cm,
                 s32  gradus)
{
    Dies novus;

    novus = fasti_addere_dies(cm->r->dies_posita ? cm->r->dies
                                                 : cm->dies, gradus);
    (vacuum)agenda_diem_ponere(cm->m->documentum, cm->id, &novus);
    electionem_reficere(cm->m, cm->index, cm->p);
    redde VERUM;
}

interior b32
fac_rem_ante (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde rem_movere(cm, -I);
}

interior b32
fac_rem_post (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde rem_movere(cm, I);
}

/* promptae (A3b): textus initialis, cursor in fine */
interior b32
promptam_aperire (
      ContextusMandati* cm,
    constans character* genus,
                chorda  textus)
{
    redde prompta_aperire(&cm->m->ramus, actio_calendarii, genus,
        textus,
        cm->p);
}

interior b32
fac_novam (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde prompta_aperire(&cm->m->ramus, actio_calendarii, "nova",
        chorda_ex_literis("", cm->p), cm->p);
}

interior b32
fac_notam (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde prompta_aperire(&cm->m->ramus, actio_calendarii, "nota",
        chorda_ex_literis("", cm->p), cm->p);
}

interior b32
fac_titulum (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde promptam_aperire(cm, "titulus", cm->r->titulus);
}

/* dies scripta (vacua = sine die) */
interior b32
fac_diem_rei (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

              chorda iso;

    iso.datum    = NIHIL;
    iso.mensura  = ZEPHYRUM;
    si (cm->r->dies_posita)
    {
        iso = fasti_formare_diem(cm->r->dies, FASTI_FORMA_ISO, cm->p);
    }
    redde promptam_aperire(cm, "dies", iso);
}

interior b32
fac_rubricas (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde promptam_aperire(cm, "rubricae",
        rubricas_iungere(cm->r->rubricae,
        cm->p));
}

/* filtrum (A4b): vacuum tollit, rubrica persistens */
interior b32
fac_filtrum (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

              chorda* filtrum;
              chorda  textus;

    filtrum         = insula_ramus_attributum(&cm->m->ramus,
        "rubrica_filtrum");
    textus.datum    = NIHIL;
    textus.mensura  = ZEPHYRUM;
    si (filtrum)
    {
        textus = *filtrum;
    }
    redde promptam_aperire(cm, "filtrum", textus);
}

interior b32
fac_filtrum_tollere (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde campos_duos_scribere(cm->m, "rubrica_filtrum", "", "pagina",
        "");
}

/* A6b: pagina prior / proxima (res prima paginae electa) */
interior b32
fac_paginam_priorem (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde paginam_vertere(cm->m, cm->p, -I);
}

interior b32
fac_paginam_proximam (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde paginam_vertere(cm->m, cm->p, I);
}

interior b32
fac_mensem (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visum_ponere(cm->m, "mensis");
}

interior b32
fac_visum_mensis (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visum_ponere(cm->m, "mensis");
}

interior b32
fac_visum_hebdomadis (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visum_ponere(cm->m, "hebdomas");
}

interior b32
fac_visum_diei (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visum_ponere(cm->m, "dies");
}

interior b32
fac_visum_agendae (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde visum_ponere(cm->m, "agenda");
}

/* K5: visus monitorum semper in lectione incipit (scriptura una) */
interior b32
fac_visum_monitorum (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;
            ParCampi  pares[III];
        GrexCamporum  grex;
              chorda  prior;
                 b32  ok;

    pares[ZEPHYRUM].titulus  = "visus";
    pares[ZEPHYRUM].valor    = "monita";
    pares[I].titulus         = "pagina";
    pares[I].valor           = "";
    pares[II].titulus        = "monita_modus";
    pares[II].valor          = "";
    grex.pares               = pares;
    grex.numerus             = III;
    prior                    = cm->m->ramus.repo->scriptor;
    insula_scriptorem_ponere(cm->m->ramus.repo, chorda_ex_literis(
        actio_calendarii, cm->m->piscina));
    ok = mutare_ramum(&cm->m->ramus, campos_ponere, &grex);
    insula_scriptorem_ponere(cm->m->ramus.repo, prior);
    redde ok;
}

/* K5: e - editio formae (scriba infra; ictu aut Tab in eam) */
interior b32
fac_monita_edere (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    redde campum_scribere(cm->m, "monita_modus", "editio");
}

/* K5: Esc in indice monitorum: editio -> lectio, lectio -> mensis */
interior b32
fac_monita_effugere (
    vacuum* ctx)
{
    ContextusMandati* cm = (ContextusMandati*)ctx;

    si (editio_monitorum(cm->m))
    {
        redde campum_scribere(cm->m, "monita_modus", "");
    }
    redde visum_ponere(cm->m, "mensis");
}

/* tabula: clavis in visu UNO mandatum unum (praecepta_verificare);
 * descriptio Anglice (lingua interfaciei, ut horologium vici) */
hic_manens constans Praeceptum TABULA_MANDATORUM[] = {
    { "calendarium.dies_prior", "Previous day", "h", VISUS_MENSIS
        | VISUS_DIEI, ZEPHYRUM, fac_diem_priorem },
    { "calendarium.dies_proximus", "Next day", "l", VISUS_MENSIS
        | VISUS_DIEI, ZEPHYRUM, fac_diem_proximum },
    { "calendarium.hebdomas_prior", "Previous week", "k", VISUS_MENSIS,
        ZEPHYRUM, fac_hebdomadem_priorem },
    { "calendarium.hebdomas_proxima", "Next week", "j", VISUS_MENSIS,
        ZEPHYRUM, fac_hebdomadem_proximam },
    { "calendarium.mensis_prior", "Previous month", "H", VISUS_MENSIS,
        ZEPHYRUM, fac_mensem_priorem },
    { "calendarium.mensis_proximus", "Next month", "L", VISUS_MENSIS,
        ZEPHYRUM, fac_mensem_proximum },
    { "calendarium.hodie", "Go to today", "t", VISUS_MENSIS
        | VISUS_DIEI | VISUS_HEBDOMADIS, ZEPHYRUM, fac_hodie },
    { "calendarium.diem_aperire", "Open day", "Enter", VISUS_MENSIS
        | VISUS_HEBDOMADIS, ZEPHYRUM, fac_diem_aperire },
    /* visus hebdomadis: dies in lineis (j k), hebdomas (J K) */
    { "calendarium.dies_sequens", "Next day", "j", VISUS_HEBDOMADIS,
        ZEPHYRUM, fac_diem_proximum },
    { "calendarium.dies_praecedens", "Previous day", "k",
        VISUS_HEBDOMADIS, ZEPHYRUM, fac_diem_priorem },
    { "calendarium.hebdomas_sequens", "Next week", "J",
        VISUS_HEBDOMADIS, ZEPHYRUM, fac_hebdomadem_proximam },
    { "calendarium.hebdomas_praecedens", "Previous week", "K",
        VISUS_HEBDOMADIS, ZEPHYRUM, fac_hebdomadem_priorem },
    { "calendarium.res_proxima", "Next item", "j", VISUS_INDICIS,
        ZEPHYRUM, fac_rem_proximam },
    { "calendarium.res_prior", "Previous item", "k", VISUS_INDICIS,
        ZEPHYRUM, fac_rem_priorem },
    { "calendarium.perficere", "Complete / reopen item", "x",
        VISUS_INDICIS, REQUIRIT_SIGNANDUM, fac_perficere },
    { "calendarium.delere", "Delete item", "X", VISUS_INDICIS,
        REQUIRIT_REM, fac_delere },
    { "calendarium.revocare", "Undo", "u", VISUS_INDICIS, ZEPHYRUM,
        fac_revocare },
    { "calendarium.reficere", "Redo", "C-r", VISUS_INDICIS, ZEPHYRUM,
        fac_reficere },
    { "calendarium.nova", "New item", "n", VISUS_INDICIS, ZEPHYRUM,
        fac_novam },
    { "calendarium.nota", "Add note", "a", VISUS_INDICIS, REQUIRIT_REM,
        fac_notam },
    { "calendarium.titulus", "Edit title", "c", VISUS_INDICIS,
        REQUIRIT_REM, fac_titulum },
    { "calendarium.dies_rei", "Set date", "D", VISUS_INDICIS,
        REQUIRIT_REM, fac_diem_rei },
    { "calendarium.rubricae", "Edit rubrics", "r", VISUS_INDICIS,
        REQUIRIT_REM, fac_rubricas },
    { "calendarium.res_ante", "Move item to previous day", "<",
        VISUS_DIEI, REQUIRIT_REM, fac_rem_ante },
    { "calendarium.res_post", "Move item to next day", ">", VISUS_DIEI,
        REQUIRIT_REM, fac_rem_post },
    { "calendarium.ad_mensem", "Back to month", "Esc", VISUS_DIEI
        | VISUS_HEBDOMADIS, ZEPHYRUM, fac_mensem },
    { "calendarium.monita_edere", "Edit checklist", "e",
        VISUS_MONITORUM, ZEPHYRUM, fac_monita_edere },
    { "calendarium.monita_effugere", "Back", "Esc", VISUS_MONITORUM,
        ZEPHYRUM, fac_monita_effugere },
    { "calendarium.filtrum", "Filter by rubric", "f", VISUS_AGENDAE,
        ZEPHYRUM, fac_filtrum },
    { "calendarium.filtrum_tollere", "Clear filter", "Esc",
        VISUS_AGENDAE, REQUIRIT_FILTRUM, fac_filtrum_tollere },
    { "calendarium.pagina_prior", "Previous page", "[", VISUS_INDICIS
        | VISUS_MONITORUM, ZEPHYRUM, fac_paginam_priorem },
    { "calendarium.pagina_proxima", "Next page", "]", VISUS_INDICIS
        | VISUS_MONITORUM, ZEPHYRUM, fac_paginam_proximam },
    { "calendarium.visus_mensis", "Month view", NIHIL, VISUS_MENSIS
        | VISUS_INDICIS | VISUS_HEBDOMADIS | VISUS_MONITORUM, ZEPHYRUM,
            fac_visum_mensis },
    { "calendarium.visus_hebdomadis", "Week view", NIHIL, VISUS_MENSIS
        | VISUS_INDICIS | VISUS_HEBDOMADIS | VISUS_MONITORUM, ZEPHYRUM,
        fac_visum_hebdomadis },
    { "calendarium.visus_diei", "Day view", NIHIL, VISUS_MENSIS
        | VISUS_INDICIS | VISUS_HEBDOMADIS | VISUS_MONITORUM, ZEPHYRUM,
        fac_visum_diei },
    { "calendarium.visus_agendae", "Agenda", NIHIL, VISUS_MENSIS
        | VISUS_INDICIS | VISUS_HEBDOMADIS | VISUS_MONITORUM, ZEPHYRUM,
        fac_visum_agendae },
    { "calendarium.visus_monitorum", "Reminders", NIHIL, VISUS_MENSIS
        | VISUS_INDICIS | VISUS_HEBDOMADIS | VISUS_MONITORUM, ZEPHYRUM,
        fac_visum_monitorum },
    { NIHIL, NIHIL, NIHIL, ZEPHYRUM, ZEPHYRUM, NIHIL }
};

interior i32
visus_currens (
    constans KalendariumMontatio* m)
{
    redde visus_monitorum(m)   ? VISUS_MONITORUM
         : visus_agendae(m)     ? VISUS_AGENDAE
         : visus_diei(m)       ? VISUS_DIEI
         : visus_hebdomadis(m) ? VISUS_HEBDOMADIS
         :                       VISUS_MENSIS;
}

/* contextus mandati: dies, ordines currentes, res electa */
interior vacuum
contextum_parare (
     KalendariumMontatio* m,
                Piscina* p,
       ContextusMandati* cm)
{
    Xar* pensa;
    s32  n;

    memset(cm, ZEPHYRUM, magnitudo(*cm));
    cm->m       = m;
    cm->p       = p;
    cm->dies    = kalendarium_dies_electus(m);
    cm->index   = -I;
    cm->pensum  = -I;
    si (visus_currens(m) & VISUS_INDICIS)
    {
        cm->ordines  = ordines_currentes(m, p);
        cm->id       = res_electa(m, cm->ordines, p);
        cm->index    = index_rei(cm->ordines, cm->id);
        cm->r        = (m->documentum && cm->id.mensura > ZEPHYRUM)
                     ? agenda_res(m->documentum, cm->id) : NIHIL;
        /* K3: pensum electum - signandum die hodierno aut praeterito */
        si (   visus_diei(m) && numerus_identitatis(cm->id, 'k', &n)
            && n >= ZEPHYRUM)
        {
            pensa = pensa_diei(m, cm->dies, p);
            si (pensa && (i32)n < xar_numerus(pensa))
            {
                cm->pensum     = n;
                cm->res_pensi  = *(chorda*)xar_obtinere(pensa, (i32)n);
                cm->signandum  = fasti_comparare(cm->dies, hodie(m))
                               <= ZEPHYRUM;
            }
        }
    }
}

/* requisita mandati impleta? (PraeceptaRequisita; ctx =
 * ContextusMandati paratus) */
interior b32
requisita_kalendarii (
       i32  requisita,
    vacuum* ctx)
{
    ContextusMandati* cm;

    cm = (ContextusMandati*)ctx;
    redde (!(requisita & REQUIRIT_REM) || cm->r)
        && (   !(requisita & REQUIRIT_SIGNANDUM) || cm->r
            || (cm->pensum >= ZEPHYRUM && cm->signandum))
        && (   !(requisita & REQUIRIT_FILTRUM)
            || insula_ramus_attributum(&cm->m->ramus,
            "rubrica_filtrum"));
}

/* mandatum per titulum (mus, menus): FALSUM si ignotum aut in visu
 * currenti non praesto */
interior b32
mandatum_invocare (
    KalendariumMontatio* m,
     constans character* titulus,
                Piscina* p)
{
    ContextusMandati cm;

    contextum_parare(m, p, &cm);
    redde praecepta_invocare(TABULA_MANDATORUM, titulus,
        visus_currens(m),
        requisita_kalendarii, &cm);
}

/* clavis -> mandatum visus currentis. Clavis visus sed mandatum non
 * praesto: consumpta (nihil fit), nisi Esc - Esc hospiti transit
 * (gradus sursum) */
interior b32
clavem_agere (
    KalendariumMontatio* m,
       constans Eventus* ev,
                Piscina* p)
{
    constans Praeceptum* t;
       ContextusMandati  cm;
                    i32  visus;

    visus  = visus_currens(m);
    t      = praecepta_ad_clavem(TABULA_MANDATORUM, visus, ev);
    si (!t)
    {
        redde FALSUM;
    }
    contextum_parare(m, p, &cm);
    si (praecepta_status(t, visus, requisita_kalendarii, &cm)
        != PRAECEPTUM_PRAESTO)
    {
        redde strcmp(t->clavis, "Esc") != ZEPHYRUM;
    }
    redde t->fn(&cm);
}


/* ==================================================
 * Bottones tituli (M1b)
 * ================================================== */

/* globuli in barra supra titulum: < > Today ad sinistrum, Month Week
 * Day Agenda ad dextrum. Mandatum per visum: in mense mandatum_mensis,
 * in hebdomade mandatum_hebdomadis, aliter mandatum_ceteris.
 * visus_proprius: globulus visus (activus si currens) */
nomen structura {
     constans character* id;
     constans character* textus;
                    i32  visus;            /* larva: ubi adest */
                    i32  visus_proprius;   /* 0 = non globulus visus */
                    b32  dexter;           /* grex dexter */
     constans character* mandatum_mensis;
     constans character* mandatum_ceteris;
     constans character* mandatum_hebdomadis;
                    b32  in_capite;        /* A6b: caput indicis */
} GlobulusTituli;

#define VISUS_BARRA (VISUS_MENSIS | VISUS_INDICIS | VISUS_HEBDOMADIS \
    | VISUS_MONITORUM)
#define VISUS_SAGITTARUM (VISUS_MENSIS | VISUS_DIEI | VISUS_HEBDOMADIS)

hic_manens constans GlobulusTituli GLOBULI[] = {
    { "praecedens", "<", VISUS_SAGITTARUM, ZEPHYRUM, FALSUM,
        "calendarium.mensis_prior", "calendarium.dies_prior",
        "calendarium.hebdomas_praecedens", FALSUM },
    { "sequens", ">", VISUS_SAGITTARUM, ZEPHYRUM, FALSUM,
        "calendarium.mensis_proximus", "calendarium.dies_proximus",
        "calendarium.hebdomas_sequens", FALSUM },
    { "hodie", "Today", VISUS_SAGITTARUM, ZEPHYRUM, FALSUM,
        "calendarium.hodie", "calendarium.hodie", "calendarium.hodie",
        FALSUM },
    { "visus-mensis", "Month", VISUS_BARRA, VISUS_MENSIS, VERUM,
        "calendarium.visus_mensis", "calendarium.visus_mensis",
        "calendarium.visus_mensis", FALSUM },
    { "visus-hebdomas", "Week", VISUS_BARRA, VISUS_HEBDOMADIS, VERUM,
        "calendarium.visus_hebdomadis", "calendarium.visus_hebdomadis",
        "calendarium.visus_hebdomadis", FALSUM },
    { "visus-dies", "Day", VISUS_BARRA, VISUS_DIEI, VERUM,
        "calendarium.visus_diei", "calendarium.visus_diei",
        "calendarium.visus_diei", FALSUM },
    { "visus-agenda", "Agenda", VISUS_BARRA, VISUS_AGENDAE, VERUM,
        "calendarium.visus_agendae", "calendarium.visus_agendae",
        "calendarium.visus_agendae", FALSUM },
    /* K4: Reminders (campana si barra verbum non capit, Task 4) */
    { "visus-monita", "Reminders", VISUS_BARRA, VISUS_MONITORUM, VERUM,
        "calendarium.visus_monitorum", "calendarium.visus_monitorum",
        "calendarium.visus_monitorum", FALSUM },
    /* A6b: caput indicis (dies, agenda) */
    { "nova", "+ New", VISUS_INDICIS, ZEPHYRUM, FALSUM,
        "calendarium.nova", "calendarium.nova", "calendarium.nova",
        VERUM },
    /* K5: caput monitorum (solum in lectione, indicem_disponere) */
    { "edere", "Edit", VISUS_MONITORUM, ZEPHYRUM, FALSUM,
        "calendarium.monita_edere", "calendarium.monita_edere",
        "calendarium.monita_edere", VERUM },
    { "pagina-prior", "<", VISUS_INDICIS | VISUS_MONITORUM, ZEPHYRUM,
        FALSUM,
        "calendarium.pagina_prior", "calendarium.pagina_prior",
        "calendarium.pagina_prior", VERUM },
    { "pagina-proxima", ">", VISUS_INDICIS | VISUS_MONITORUM, ZEPHYRUM,
        FALSUM,
        "calendarium.pagina_proxima", "calendarium.pagina_proxima",
        "calendarium.pagina_proxima", VERUM },
    { NIHIL, NIHIL, ZEPHYRUM, ZEPHYRUM, FALSUM, NIHIL, NIHIL, NIHIL,
        FALSUM }
};


/* ==================================================
 * Menu contextuale (M2c): ictus dexter eligit et menu aperit; res ex
 * TABULA_ELENCHORUM (textus et claves ex tabula mandatorum). Campus
 * "elenchus" = "<contextus> <x> <y>" (popover: dimissio claudit),
 * "elenchus_electa" = res illuminata.
 * ================================================== */

/* contextus menu */
#define ELENCHUS_REI    I    /* ordo (res) in die aut agenda */
#define ELENCHUS_DIEI   II   /* cellula visus mensis */
#define ELENCHUS_VACUI  IV   /* index extra ordines (titulus, vacuum) */

/* ordo menu; res extra visum currentem omittuntur (divisor earum ad
 * proximam transit), requisita non impleta obscurae */
hic_manens constans ElenchiIntroitus TABULA_ELENCHORUM[] = {
    { ELENCHUS_REI,   "calendarium.perficere",       FALSUM },
    { ELENCHUS_REI,   "calendarium.titulus",         FALSUM },
    { ELENCHUS_REI,   "calendarium.rubricae",        FALSUM },
    { ELENCHUS_REI,   "calendarium.dies_rei",        FALSUM },
    { ELENCHUS_REI,   "calendarium.nota",            FALSUM },
    { ELENCHUS_REI,   "calendarium.res_ante",        VERUM },
    { ELENCHUS_REI,   "calendarium.res_post",        FALSUM },
    { ELENCHUS_REI,   "calendarium.delere",          VERUM },
    { ELENCHUS_DIEI,  "calendarium.diem_aperire",    FALSUM },
    { ELENCHUS_DIEI,  "calendarium.hodie",           FALSUM },
    { ELENCHUS_DIEI,  "calendarium.visus_agendae",   VERUM },
    { ELENCHUS_VACUI, "calendarium.nova",            FALSUM },
    { ELENCHUS_VACUI, "calendarium.filtrum",         VERUM },
    { ELENCHUS_VACUI, "calendarium.filtrum_tollere", FALSUM },
    { ELENCHUS_VACUI, "calendarium.pagina_prior",    VERUM },
    { ELENCHUS_VACUI, "calendarium.pagina_proxima",  FALSUM },
    { ELENCHUS_VACUI, "calendarium.revocare",        VERUM },
    { ELENCHUS_VACUI, "calendarium.reficere",        FALSUM },
    { ZEPHYRUM, NIHIL, FALSUM }
};


/* U4: hospes menu (tabulae, visus, requisita, contextus paratus) */
interior vacuum
hospitem_parare (
    KalendariumMontatio* m,
                Piscina* p,
       ContextusMandati* cm,
          ElenchiHospes* h)
{
    contextum_parare(m, p, cm);
    h->introitus  = TABULA_ELENCHORUM;
    h->praecepta  = TABULA_MANDATORUM;
    h->visus      = visus_currens(m);
    h->requisita  = requisita_kalendarii;
    h->ctx        = cm;
}

/* menu apertum? res, electa, ancora (membrum__elenchi) */
interior b32
elenchum_legere (
    KalendariumMontatio* m,
                Piscina* p,
               Elenchus* e,
                Punctum* ancora)
{
    ContextusMandati cm;
       ElenchiHospes h;

    hospitem_parare(m, p, &cm, &h);
    redde elenchi_legere(&m->ramus, &h, p, e, ancora);
}

/* ictus dexter: id sub puncto eligit (cellula, ordo), menu ad punctum
 * (spatium radicis calendarii) aperit. Barra, titulus: nihil. */
interior b32
elenchum_aperire (
    KalendariumMontatio* m,
              Componens* nodus,
       constans Eventus* ev,
                Piscina* p)
{
    Componens* radix;
      Punctum  ancora;
          i32  contextus;
         Dies  d;

    contextus = ZEPHYRUM;
    si (!nodus || nodus->partes == PARTES_BOTTONE)
    {
        redde FALSUM;
    }
    si (!(visus_diei(m) || visus_agendae(m)))
    {
        si (fasti_parsare_iso(nodus->id, &d) && fasti_dies_valida(d))
        {
            (vacuum)ictus_mensis(m, nodus);
            contextus = ELENCHUS_DIEI;
        }
    }
    alioquin si (ictus_ordinis(m, nodus))
    {
        contextus = ELENCHUS_REI;
    }
    alioquin si (!chorda_aequalis_literis(nodus->id, "kalendarium"))
    {
        contextus = ELENCHUS_VACUI;
    }
    si (!contextus)
    {
        redde FALSUM;
    }
    radix = nodus;
    dum (   radix->parens && !chorda_aequalis_literis(radix->id,
            "kalendarium"))
    {
        radix = radix->parens;
    }
    ancora.x  = ev->datum.mus.x;
    ancora.y  = ev->datum.mus.y;
    ancora    = destinatio_ad_locale(radix, ancora);
    redde elenchi_aperire(&m->ramus, actio_calendarii, contextus,
        ancora,
        p);
}

/* ictus in bottone: mandatum eius in visu currenti */
interior b32
globulum_premere (
    KalendariumMontatio* m,
                 chorda  id,
                Piscina* p)
{
    constans GlobulusTituli* b;

    per (b = GLOBULI; b->id; b++)
    {
        si (chorda_aequalis_literis(id, b->id))
        {
            redde mandatum_invocare(m, visus_currens(m) == VISUS_MENSIS
                ? b->mandatum_mensis : visus_currens(m)
                    == VISUS_HEBDOMADIS
                ? b->mandatum_hebdomadis : b->mandatum_ceteris, p);
        }
    }
    redde FALSUM;
}

/* M2a: ictus in titulo gregis "g<k>" (agenda) rubricam eius filtrat; in
 * titulo filtri iam positi filtrum tollit. "(none)" nihil agit. */
interior b32
gregem_premere (
    KalendariumMontatio* m,
              Componens* nodus,
                Piscina* p)
{
             Xar* greges;
     GrexAgendae* g;
          chorda* filtrum;
             s32  k;

    si (   !visus_agendae(m) || !nodus || nodus->partes != PARTES_INDEX
        || !numerus_identitatis(nodus->id, 'g', &k) || k < ZEPHYRUM)
    {
        redde FALSUM;
    }
    greges = greges_agendae(m, p);
    si (!greges || (i32)k >= xar_numerus(greges))
    {
        redde FALSUM;
    }
    g = (GrexAgendae*)xar_obtinere(greges, (i32)k);
    si (g->rubrica.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    filtrum = insula_ramus_attributum(&m->ramus, "rubrica_filtrum");
    si (filtrum && chorda_aequalis(*filtrum, g->rubrica))
    {
        redde mandatum_invocare(m, "calendarium.filtrum_tollere", p);
    }
    redde campos_duos_scribere(m, "rubrica_filtrum", chorda_ut_cstr(
        g->rubrica, p), "pagina", "");
}

/* <actio/> calendarium.agere: visus mensis aut diei */
interior b32
agere_intus (
     InsulaRepositorium* repo,
                  Motus* motus,
    constans Destinatio* des,
              Componens* nodus,
       constans Eventus* ev,
                 vacuum* ctx)
{
    KalendariumMontatio* m;
     KalendariumFigurae* privatum;

    (vacuum)repo;
    (vacuum)motus;
    m         = (KalendariumMontatio*)ctx;
    privatum  = (KalendariumFigurae*)m->figurae_ctx;
    si (!privatum || !privatum->scheda)
    {
        redde FALSUM;
    }
    piscina_vacare(privatum->scheda);
    /* M2c: menu apertum ante omnia; ictus dexter aperit */
    {
        Elenchus e;
         Punctum ancora;

        ContextusMandati cm;
           ElenchiHospes h;

        hospitem_parare(m, privatum->scheda, &cm, &h);
        si (elenchi_legere(&m->ramus, &h, privatum->scheda, &e,
            &ancora))
        {
            redde elenchi_agere(&m->ramus, actio_calendarii, &h, &e,
                nodus, ev, privatum->scheda);
        }
    }
    si (   ev->genus            == EVENTUS_MUS_DEPRESSUS
        && ev->datum.mus.botton == MUS_DEXTER)
    {
        redde elenchum_aperire(m, nodus, ev, privatum->scheda);
    }
    /* M2a: solum botton sinister (dexter: menu contextuale) */
    si (   (   ev->genus == EVENTUS_MUS_DEPRESSUS
            || ev->genus == EVENTUS_MUS_DUPLEX)
        && ev->datum.mus.botton != MUS_SINISTER)
    {
        redde FALSUM;
    }
    si (visus_diei(m) || visus_agendae(m))
    {
        chorda genus;

        si (prompta_aperta(&m->ramus, &genus))
        {
            redde agere_promptam(m, ev, genus, privatum->scheda);
        }
    }
    si (   ev->genus     == EVENTUS_MUS_DEPRESSUS && nodus
        && nodus->partes == PARTES_BOTTONE)
    {
        redde globulum_premere(m, nodus->id, privatum->scheda);
    }
    si (ev->genus == EVENTUS_MUS_DEPRESSUS)
    {
        si (!(visus_diei(m) || visus_agendae(m)))
        {
            redde ictus_mensis(m, nodus);
        }
        si (gregem_premere(m, nodus, privatum->scheda))
        {
            redde VERUM;
        }
        si (!ictus_ordinis(m, nodus))
        {
            redde FALSUM;
        }
        /* capsa "[ ]" (M1a): linea prima, ante titulum */
        si (   des && des->punctum_locale.x < KALENDARIUM_CAPSA
            && des->punctum_locale.y < II * KALENDARIUM_LINEA)
        {
            (vacuum)mandatum_invocare(m, "calendarium.perficere",
                privatum->scheda);
        }
        redde VERUM;
    }
    /* duplex (M1a): in cellula mensis diem aperit (ictus primus iam
     * elegit) */
    si (ev->genus == EVENTUS_MUS_DUPLEX)
    {
        Dies d;

        si (visus_diei(m) || visus_agendae(m))
        {
            /* P6b: duplex in ordine signato fonti suo redditur (etiam
             * in placenta, loco capsae) */
            si (signatum_aperire(m, nodus, privatum->scheda))
            {
                redde VERUM;
            }
            /* A7: duplex in ordine (non in capsa - ibi bis perficit)
             * titulum edit */
            si (   des && des->punctum_locale.x < KALENDARIUM_CAPSA
                && des->punctum_locale.y < II * KALENDARIUM_LINEA)
            {
                redde FALSUM;
            }
            redde ictus_ordinis(m, nodus) && mandatum_invocare(m,
                "calendarium.titulus", privatum->scheda);
        }
        redde nodus && fasti_parsare_iso(nodus->id, &d)
            && mandatum_invocare(m, "calendarium.diem_aperire",
            privatum->scheda);
    }
    si (ev->genus != EVENTUS_CLAVIS_DEPRESSUS)
    {
        redde FALSUM;
    }
    redde clavem_agere(m, ev, privatum->scheda);
}

/* A6d: liber notarum diem electum sequitur (post actum quemque) */
interior vacuum
librum_aptare (
    KalendariumMontatio* m,
                  Motus* motus);

/* K5: gestus editori visibili - infra definita */
interior vacuum
gestum_aptare (
    KalendariumMontatio* m,
                  Motus* motus);

/* P6d: placenta natalis sub mure (visus mensis, menu clausum) ->
 * campus natalis_super "YYYY-MM-DD x y" (punctum muris in spatio
 * calendarii); motus alibi, ictus, clavis, rotula, exitus delent.
 * Scribitur solum si mutatur (motus vulgaris statum non tangit).
 * VERUM: motus in cellula mensis consumptus - aliter dispensator eum
 * ad radicem effundit, quae (non cellula) campum statim deleret.
 * Exitus cellulae (dispensator eum POST motum in cellulam novam
 * mittit) delet solum si campus eius diei est; et consumitur. */
interior b32
natalem_super_aptare (
     KalendariumMontatio* m,
     constans Destinatio* des,
               Componens* nodus,
        constans Eventus* ev)
{
                  character  valor[XLVIII];
                       Dies  d;
                    Punctum  q;
                  Componens* radix;
                     chorda* a;
                        Xar* signa;
         KalendariumFigurae* privatum;
    constans FastiIntroitus* t;
                        i32  i;
                        b32  cellula;

    si (   ev->genus != EVENTUS_MUS_MOTUS
        && ev->genus != EVENTUS_MUS_DEPRESSUS
        && ev->genus != EVENTUS_MUS_DUPLEX
        && ev->genus != EVENTUS_MUS_ROTULA
        && ev->genus != EVENTUS_MUS_EXIIT
        && ev->genus != EVENTUS_CLAVIS_DEPRESSUS)
    {
        redde FALSUM;
    }
    cellula          = FALSUM;
    valor[ZEPHYRUM]  = '\0';
    si (   ev->genus == EVENTUS_MUS_EXIIT && nodus
        && fasti_parsare_iso(nodus->id, &d))
    {
        a = insula_ramus_attributum(&m->ramus, "natalis_super");
        si (a && chorda_incipit(*a, nodus->id))
        {
            (vacuum)campum_scribere(m, "natalis_super", "");
        }
        redde VERUM;
    }
    privatum  = (KalendariumFigurae*)m->figurae_ctx;
    a         = insula_ramus_attributum(&m->ramus, "elenchus");
    si (   ev->genus == EVENTUS_MUS_MOTUS && des && nodus && privatum
        && privatum->scheda && visus_currens(m) == VISUS_MENSIS
        && !(a && a->mensura > ZEPHYRUM)
        && (cellula = fasti_parsare_iso(nodus->id, &d))
        && des->punctum_locale.x >= nodus->fines.latitudo
            - KALENDARIUM_PLACENTA_LATITUDO - IV
        && des->punctum_locale.y < KALENDARIUM_PLACENTA_ALTITUDO + IV)
    {
        signa = signati(m, d, d, privatum->scheda);
        per (i = ZEPHYRUM; signa && i < xar_numerus(signa); i++)
        {
            t = (constans FastiIntroitus*)xar_obtinere(signa, i);
            si (chorda_aequalis_literis(t->genus, FASTI_GENUS_NATALIS))
            {
                radix = nodus;
                dum (   radix->parens
                     && !chorda_aequalis_literis(radix->id,
                         "kalendarium"))
                {
                    radix = radix->parens;
                }
                q.x  = ev->datum.mus.x;
                q.y  = ev->datum.mus.y;
                q    = destinatio_ad_locale(radix, q);
                sprintf(valor, "%04d-%02d-%02d %d %d", (integer)d.annus,
                    (integer)d.mensis, (integer)d.dies, (integer)q.x,
                    (integer)q.y);
                frange;
            }
        }
    }
    a = insula_ramus_attributum(&m->ramus, "natalis_super");
    si (   (a && chorda_aequalis_literis(*a, valor))
        || (!a && valor[ZEPHYRUM] == '\0'))
    {
        redde cellula;
    }
    (vacuum)campum_scribere(m, "natalis_super", valor);
    redde cellula;
}

interior b32
agere (
     InsulaRepositorium* repo,
                  Motus* motus,
    constans Destinatio* des,
              Componens* nodus,
       constans Eventus* ev,
                 vacuum* ctx)
{
    KalendariumMontatio* m;
                    b32  r;
                    b32  cellula_mota;

    m = (KalendariumMontatio*)ctx;
    /* A6d-2: focus in notis: claves notis et dispensatori (Tab, Esc
     * gradus) relinquuntur - indicis mandata non currunt */
    /* K5: idem in editore formae (scriba libri "pensa") */
    si (   ev->genus == EVENTUS_CLAVIS_DEPRESSUS && m->figurae_ctx
        && (   charta_focata(&((KalendariumFigurae*)m->figurae_ctx)
                   ->notae, motus)
            || charta_focata(&((KalendariumFigurae*)m->figurae_ctx)
                   ->pensorum, motus)))
    {
        redde FALSUM;
    }
    cellula_mota = natalem_super_aptare(m, des, nodus, ev);
    r = agere_intus(repo, motus, des, nodus, ev, ctx) || cellula_mota;
    librum_aptare(m, motus);
    gestum_aptare(m, motus);
    redde r;
}


/* ==================================================
 * Figurae (A2b)
 * ================================================== */

hic_manens constans character* constans menses_anglice[XII] = {
    "January", "February", "March", "April", "May", "June", "July",
    "August", "September", "October", "November", "December"
};

/* colores liturgici RGB, ordine ColorLiturgicus (albus aureus: in fundo
 * clarissimo videtur) */
hic_manens constans i32 colores_liturgici[VI][III] = {
    { CCXXX, CCV, CXX },     /* albus */
    { CXC, XL, XL },         /* ruber */
    { LX, CXL, LXX },        /* viridis */
    { CXX, LX, CL },         /* violaceus */
    { CCXXX, CXL, CLXX },    /* rosaceus */
    { XXX, XXX, XXX }        /* niger */
};

interior ColorMandati
color_liturgicus (
    ColorLiturgicus color)
{
    ColorMandati c;
             i32 k;

    k        = ((i32)color < VI) ? (i32)color : ZEPHYRUM;
    c.genus  = COLOR_MANDATI_RGBA;
    c.valor  = color_ad_pixelum(color_ex_rgba(
        (i8)colores_liturgici[k][ZEPHYRUM], (i8)colores_liturgici[k][I],
        (i8)colores_liturgici[k][II], (i8)CCLV));
    redde c;
}

/* textus ad latitudinem (pixela) praecisus */
interior chorda
praecidere (
    chorda textus,
       s32 latitudo)
{
    s32 n;

    n = latitudo / KALENDARIUM_LITTERA;
    si (n < ZEPHYRUM)
    {
        n = ZEPHYRUM;
    }
    si (textus.mensura > (i32)n)
    {
        textus.mensura = (i32)n;
    }
    redde textus;
}

/* textus ad latitudinem praecisus, fonte dato (V3c) */
interior chorda
praecidere_fonte (
    chorda textus,
       s32 latitudo,
       i32 fons)
{
    s32 n;

    n = latitudo / fons_latitudo(fons);
    si (n < ZEPHYRUM)
    {
        n = ZEPHYRUM;
    }
    si (textus.mensura > (i32)n)
    {
        textus.mensura = (i32)n;
    }
    redde textus;
}

interior vacuum
rectangulum (
         Mandata* md,
             s32  x,
             s32  y,
             s32  latitudo,
             s32  altitudo,
    ColorMandati  color,
             b32  impletum)
{
    Fines f;

    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo;
    f.altitudo  = altitudo;
    mandata_rectangulum(md, f, color, impletum);
}

/* P6: placenta natalis - pictogramma XIII x XII unius coloris ('#' =
 * punctum; series in lineis = rectangula I alta); magnitudo supra
 * (P6d: titulus volans eam in agere probat) */

hic_manens constans character* constans placenta[
    KALENDARIUM_PLACENTA_ALTITUDO] = {
    "...#..#..#...",
    ".............",
    "...#..#..#...",
    "...#..#..#...",
    ".###########.",
    "#############",
    "#.#.##.##.#.#",
    "#...........#",
    "#...........#",
    "#############",
    "#...........#",
    "#############"
};

interior vacuum
placentam_pingere (
         Mandata* md,
             s32  x,
             s32  y,
    ColorMandati  color)
{
    s32 linea;
    s32 a;
    s32 b;

    per (linea = ZEPHYRUM; linea < KALENDARIUM_PLACENTA_ALTITUDO;
        linea++)
    {
        a = ZEPHYRUM;
        dum (a < KALENDARIUM_PLACENTA_LATITUDO)
        {
            si (placenta[linea][a] != '#')
            {
                a++;
                perge;
            }
            b = a;
            dum (   b < KALENDARIUM_PLACENTA_LATITUDO
                 && placenta[linea][b] == '#')
            {
                b++;
            }
            rectangulum(md, x + a, y + linea, b - a, I, color, VERUM);
            a = b;
        }
    }
}

/* K4: campana (globulus Reminders angustus): IX x IX, ut placenta
 * per cursus pleni lineae */
#define KALENDARIUM_CAMPANA  IX

hic_manens constans character* constans campana[KALENDARIUM_CAMPANA] = {
    "....#....",
    "...###...",
    "..#####..",
    "..#####..",
    "..#####..",
    ".#######.",
    "#########",
    ".........",
    "....#...."
};

interior vacuum
campanam_pingere (
         Mandata* md,
             s32  x,
             s32  y,
    ColorMandati  color)
{
    s32 linea;
    s32 a;
    s32 b;

    per (linea = ZEPHYRUM; linea < KALENDARIUM_CAMPANA; linea++)
    {
        a = ZEPHYRUM;
        dum (a < KALENDARIUM_CAMPANA)
        {
            si (campana[linea][a] != '#')
            {
                a++;
                perge;
            }
            b = a;
            dum (b < KALENDARIUM_CAMPANA && campana[linea][b] == '#')
            {
                b++;
            }
            rectangulum(md, x + a, y + linea, b - a, I, color, VERUM);
            a = b;
        }
    }
}

/* D4b: conspectus diei - ex registro (cache) si est, aliter functio
 * pura ipsa (montatio sine volumine aut agenda) */
interior constans DiesConspectus*
conspectum_diei (
    KalendariumFigurae* contextus,
                  Dies  dies,
               Piscina* piscina)
{
    si (contextus->conspectus)
    {
        character clavis[XVI];

        sprintf(clavis, "%04d-%02d-%02d", (integer)dies.annus,
            (integer)dies.mensis, (integer)dies.dies);
        redde (constans DiesConspectus*)conspectus_legere(
            contextus->conspectus, "dies", chorda_ex_literis(clavis,
            piscina));
    }
    redde conspectus_dies_computare(&contextus->diei, dies, piscina);
}

/* D4b: fontes diei (via directa sine registro); D4c: registrum
 * ipsum ab hospite datur (kalendarium_conspectum_ponere) */
interior vacuum
conspectum_parare (
      KalendariumFigurae* contextus,
        AgendaDocumentum* documentum,
    constans FastiFontes* fontes,
                 Volumen* volumen,
     InternamentumChorda* intern)
{
    contextus->diei.agenda    = documentum;
    contextus->diei.fontes    = fontes;
    contextus->diei.liturgia  = contextus->liturgia;
    contextus->diei.volumen   = volumen;
    contextus->diei.intern    = intern;
    contextus->conspectus     = NIHIL;
}

/* cellula una (in spatio tabulae; cellulae liberi tabulae in 0,0) */
interior vacuum
cellulam_pingere (
         KalendariumFigurae* contextus,
                    Mandata* md,
                      Fines  f,
                       Dies  dies,
                       Dies  electa,
                       Dies  hodierna,
    constans DiesConspectus* v)
{
          character numerus[IV];
             chorda textus;
                b32 alienus;
                s32 x;
                i32 k;
                i32 apertae;
                i32 perfectae;
                b32 natalis;

    natalis = v && xar_numerus(v->natales) > ZEPHYRUM;
    alienus = dies.mensis != electa.mensis
        || dies.annus != electa.annus;
    /* V2c: dies alieni punctati; craticula = margo I px ultra (linea
     * communis cum vicina) */
    si (alienus)
    {
        mandata_rectangulum_exemplar(md, f, figura_color_thematis(
            COLOR_SUPERFICIES), EXEMPLAR_PUNCTA_DISPERSA);
    }
    /* hodie: fundus plenus levis (Franus 10-19, variatio C ex IV
     * pictis - margo electae et punctatio alienorum intacti) */
    si (dies_aequales(dies, hodierna))
    {
        rectangulum(md, f.x + I, f.y + I, f.latitudo - I, f.altitudo
            - I,
            figura_color_thematis(COLOR_SUPERFICIES), VERUM);
    }
    rectangulum(md, f.x, f.y, f.latitudo + I, f.altitudo + I,
        figura_color_thematis(COLOR_TEXT_DIM), FALSUM);
    (vacuum)contextus;
    /* numerus diei: hodie inversus, alieni obscuri */
    numerus[ZEPHYRUM]  = (character)('0' + dies.dies / X);
    numerus[I]         = (character)('0' + dies.dies % X);
    numerus[II]        = '\0';
    textus = chorda_ex_literis(dies.dies >= X ? numerus : numerus + I,
        md->piscina);
    si (dies_aequales(dies, hodierna))
    {
        rectangulum(md, f.x + III, f.y + I, (s32)textus.mensura
            * KALENDARIUM_LITTERA + II, KALENDARIUM_LINEA + I,
            figura_color_thematis(COLOR_TEXT), VERUM);
        mandata_textus(md, f.x + IV, f.y + I, textus, ZEPHYRUM,
            figura_color_thematis(COLOR_BACKGROUND));
    }
    alioquin
    {
        mandata_textus(md, f.x + IV, f.y + I, textus, ZEPHYRUM,
            figura_color_thematis(alienus ? COLOR_TEXT_DIM
                                          : COLOR_TEXT));
    }
    /* color liturgicus: quadratum iuxta numerum (Franus: linea ad
     * marginem ut divisor legebatur) */
    si (v && v->liturgia)
    {
        rectangulum(md, f.x + V + (s32)textus.mensura
            * KALENDARIUM_LITTERA + II, f.y + II, V, V,
            color_liturgicus(v->color), VERUM);
    }
    /* festum: memoria aut maius; dominica nuda nihil (Franus: color et
     * columna dicunt - titulus praecisus "Dominica X" fallebat). Textus
     * conspectus in piscinam mandatorum transcribitur (A2b): introitus
     * registri ante rasterizationem eici potest */
    si (v && v->festum.mensura > ZEPHYRUM)
    {
        mandata_textus(md, f.x + IV, f.y + KALENDARIUM_LINEA + III,
            praecidere(chorda_transcribere(v->festum, md->piscina),
            f.latitudo - VI - (natalis ? KALENDARIUM_PLACENTA_LATITUDO
            + II : ZEPHYRUM)), ZEPHYRUM, figura_color_thematis(alienus
            ? COLOR_TEXT_DIM : COLOR_TEXT));
    }
    /* P6: natalis - placenta in angulo dextro supero (numerus et
     * color liturgicus sinistrorsum; titulus festi ante eam
     * praecisus) */
    si (natalis)
    {
        placentam_pingere(md, f.x + f.latitudo
            - KALENDARIUM_PLACENTA_LATITUDO
            - II, f.y + II,
            figura_color_thematis(alienus ? COLOR_TEXT_DIM
            : COLOR_TEXT));
    }
    /* signa: plena = apertae, vacua = perfectae; IV summum, '+' */
    apertae    = v ? v->signum.apertae : ZEPHYRUM;
    perfectae  = v ? v->signum.perfectae : ZEPHYRUM;
    x          = f.x + IV;
    per (k = ZEPHYRUM; k < apertae + perfectae; k++)
    {
        si (k == KALENDARIUM_SIGNA_MAXIMA)
        {
            mandata_textus(md, x, f.y + f.altitudo - KALENDARIUM_LINEA
                - I, chorda_ex_literis("+", md->piscina), ZEPHYRUM,
                figura_color_thematis(COLOR_TEXT_DIM));
            frange;
        }
        rectangulum(md, x, f.y + f.altitudo - V, III, III,
            figura_color_thematis(k < apertae ? COLOR_ACCENT_PRIMARY
                                       : COLOR_SUCCESS), k < apertae);
        x += V;
    }
    /* electa: margo duplex obscurus (COLOR_SELECTION = color
     * craticulae in themate: crassitudo sola distingueret) */
    si (dies_aequales(dies, electa))
    {
        rectangulum(md, f.x, f.y, f.latitudo + I, f.altitudo + I,
            figura_color_thematis(COLOR_TEXT), FALSUM);
        rectangulum(md, f.x + I, f.y + I, f.latitudo - I, f.altitudo
            - I, figura_color_thematis(COLOR_TEXT), FALSUM);
    }
}

hic_manens constans character* constans dies_anglice[VII] = {
    "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday",
    "Saturday"
};

/* "Oct 13" in piscina */
interior chorda
dies_brevis (
        Dies  dies,
     Piscina* piscina)
{
    character textus[XVI];

    sprintf(textus, "%.3s %d", menses_anglice[dies.mensis - I],
        (integer)dies.dies);
    redde chorda_ex_literis(textus, piscina);
}

/* frustum post praefixum unius litterae, usque ad '-' ("r5-0" -> "5",
 * "q01JC9X" -> "01JC9X"); FALSUM si id alterius praefixi aut vacuum.
 * Frustum in id ipso (non copia). */
interior b32
frustum_identitatis (
         chorda  id,
      character  praefixum,
         chorda* frustum)
{
    si (id.mensura < II || id.datum[ZEPHYRUM] != (i8)praefixum)
    {
        redde FALSUM;
    }
    frustum->datum    = id.datum + I;
    frustum->mensura  = ZEPHYRUM;
    dum (   frustum->mensura < id.mensura - I
         && frustum->datum[frustum->mensura] != '-')
    {
        frustum->mensura++;
    }
    redde frustum->mensura > ZEPHYRUM;
}

/* numerus post praefixum ("g2" -> 2); FALSUM si id alterius praefixi */
interior b32
numerus_identitatis (
         chorda  id,
      character  praefixum,
            s32* numerus)
{
    chorda n;

    redde frustum_identitatis(id, praefixum, &n) && chorda_ut_s32(n,
        numerus);
}

/* A6a: dies perfectionis gregis k (dies distincti ordine historiae) */
interior b32
diem_perfectionis_k (
      Xar* perfectae,
      s32  k,
     Dies* dies)
{
    constans AgendaRes* r;
                   s32  n;
                   i32  i;

    n = -I;
    per (i = ZEPHYRUM; i < xar_numerus(perfectae); i++)
    {
        r = *(constans AgendaRes**)xar_obtinere(perfectae, i);
        si (   i == ZEPHYRUM || !dies_aequales(r->dies_perfectionis,
                (*(constans AgendaRes**)xar_obtinere(perfectae, i - I))
                ->dies_perfectionis))
        {
            n++;
        }
        si (n == k)
        {
            *dies = r->dies_perfectionis;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* visus agendae: tituli gregum (liberi "g<k>" PARTES_INDEX) -
 * "#rubrica" aut "(none)" */
interior vacuum
greges_pingere (
    KalendariumFigurae* contextus,
               Mandata* md,
    constans Componens* c)
{
             Xar* greges;
             Xar* perfectae;
     GrexAgendae* g;
       Componens* l;
          chorda  titulus;
             s32  k;
             i32  i;

    greges     = greges_agendae(contextus->m, md->piscina);
    perfectae  = perfectae_agendae(contextus->m, md->piscina);
    per (i = ZEPHYRUM; greges
        && i < componens_numerus_liberorum(c); i++)
    {
        l = componens_liberum(c, i);
        /* A6b: "c" Completed (dies; "c-c" iteratus), "caput" ("To do"
         * in die), "index_paginae" ("k/n" si plures) */
        si (   l->partes == PARTES_INDEX
            && (   chorda_aequalis_literis(l->id, "c")
                || chorda_aequalis_literis(l->id, "c-c")))
        {
            figura_fasciam_pingere(md, l->fines);
            figura_textum_audacem(md, l->fines.x + VI, l->fines.y + IV,
                chorda_ex_literis("Completed", md->piscina),
                figura_color_thematis(COLOR_TEXT));
            perge;
        }
        /* K3: "k" Checklist (dies; "k-c" iteratus) */
        si (   l->partes == PARTES_INDEX
            && (   chorda_aequalis_literis(l->id, "k")
                || chorda_aequalis_literis(l->id, "k-c")))
        {
            figura_fasciam_pingere(md, l->fines);
            figura_textum_audacem(md, l->fines.x + VI, l->fines.y + IV,
                chorda_ex_literis("Checklist", md->piscina),
                figura_color_thematis(COLOR_TEXT));
            perge;
        }
        si (   l->partes == PARTES_INDEX
            && chorda_aequalis_literis(l->id, "caput"))
        {
            si (visus_diei(contextus->m))
            {
                figura_textum_audacem(md, l->fines.x + IV, l->fines.y
                    + IV, chorda_ex_literis("To do", md->piscina),
                    figura_color_thematis(COLOR_TEXT));
            }
            perge;
        }
        si (   l->partes == PARTES_INDEX
            && chorda_aequalis_literis(l->id, "index_paginae"))
        {
                  s32 pagina;
                  s32 paginae;
            character numerus[XXXII];

            paginae_status(contextus->m, md->piscina, &pagina,
                &paginae);
            si (paginae > I)
            {
                sprintf(numerus, "%d/%d", (integer)(pagina + I),
                    (integer)paginae);
                mandata_textus(md, l->fines.x + (l->fines.latitudo
                    - (s32)strlen(numerus) * KALENDARIUM_LITTERA) / II,
                    l->fines.y + IV, chorda_transcribere(
                    chorda_ex_literis(numerus, md->piscina),
                    md->piscina),
                    ZEPHYRUM, figura_color_thematis(
                    COLOR_TEXT_DIM));
            }
            perge;
        }
        /* A6a: "p" Completed (fascia), "p<k>" dies perfectionis k */
        si (   l->partes == PARTES_INDEX && l->id.mensura == I
            && l->id.datum[ZEPHYRUM] == 'p')
        {
            figura_fasciam_pingere(md, l->fines);
            figura_textum_audacem(md, l->fines.x + VI, l->fines.y + IV,
                chorda_ex_literis("Completed", md->piscina),
                figura_color_thematis(COLOR_TEXT));
            perge;
        }
        si (   l->partes == PARTES_INDEX
            && numerus_identitatis(l->id, 'p', &k) && perfectae)
        {
            Dies dies;

            si (diem_perfectionis_k(perfectae, k, &dies))
            {
                mandata_textus(md, l->fines.x + VI, l->fines.y + IV,
                    chorda_concatenare(chorda_ex_literis(dies_anglice[
                    fasti_dies_hebdomadis(dies)], md->piscina),
                    chorda_concatenare(chorda_ex_literis(", ",
                    md->piscina), dies_brevis(dies, md->piscina),
                    md->piscina), md->piscina), ZEPHYRUM,
                    figura_color_thematis(COLOR_TEXT_DIM));
            }
            perge;
        }
        si (   l->partes != PARTES_INDEX
            || !numerus_identitatis(l->id, 'g', &k) || k < ZEPHYRUM
            || (i32)k    >= xar_numerus(greges))
        {
            perge;
        }
        g = (GrexAgendae*)xar_obtinere(greges, (i32)k);
        titulus = g->rubrica.mensura > ZEPHYRUM
            ? chorda_concatenare(chorda_ex_literis("#", md->piscina),
            g->rubrica, md->piscina)
            : chorda_ex_literis("(none)", md->piscina);
        /* V2b: fascia (exemplar leve) et textus audax */
        figura_fasciam_pingere(md, l->fines);
        figura_textum_audacem(md, l->fines.x + VI, l->fines.y + IV,
            praecidere(titulus, l->fines.latitudo - XII),
            figura_color_thematis(COLOR_TEXT));
    }
}

/* P6: ordo signatus "n<k>": linea separationis, natalis quadratum
 * accentus secundi loco capsae, textus */
interior vacuum
signatum_pingere (
                Mandata* md,
     constans Componens* l,
                    Xar* signa,
                    s32  k)
{
    constans FastiIntroitus* t;
                    Punctum  a;
                    Punctum  b;

    si (!signa || k < ZEPHYRUM || k >= (s32)xar_numerus(signa))
    {
        redde;
    }
    t    = (constans FastiIntroitus*)xar_obtinere(signa, (i32)k);
    a.x  = l->fines.x;
    a.y  = l->fines.y + l->fines.altitudo - I;
    b.x  = l->fines.x + l->fines.latitudo - I;
    b.y  = a.y;
    mandata_linea(md, a, b, I,
        figura_color_thematis(COLOR_SUPERFICIES));
    si (chorda_aequalis_literis(t->genus, FASTI_GENUS_NATALIS))
    {
        placentam_pingere(md, l->fines.x + VI, l->fines.y + II,
            figura_color_thematis(COLOR_TEXT));
    }
    mandata_textus(md, l->fines.x + XXII, l->fines.y + IV, praecidere(
        fasti_introitum_textus(t, md->piscina), l->fines.latitudo
            - XXVI),
        ZEPHYRUM, figura_color_thematis(COLOR_TEXT));
}

/* K3: ordo pensi: electus fundo, ceteri linea infra; capsa (signum si
 * factum); titulus obscurus si factum aut dies futurus (nisi electus);
 * factum linea per titulum */
interior vacuum
pensum_pingere (
                Mandata* md,
     constans Componens* l,
                 chorda  textus,
                    b32  factum,
                    b32  electus,
                    b32  signandum)
{
         Punctum a;
         Punctum b;
    ColorMandati color;
             s32 spatium;
             s32 n;

    si (electus)
    {
        figura_ordinem_electum_pingere(md, l->fines);
    }
    alioquin
    {
        a.x = l->fines.x;
        a.y = l->fines.y + l->fines.altitudo - I;
        b.x = l->fines.x + l->fines.latitudo - I;
        b.y = a.y;
        mandata_linea(md, a, b, I, figura_color_thematis(
            COLOR_SUPERFICIES));
    }
    figura_capsam_pingere(md, l->fines.x + VIII, l->fines.y + III,
        factum);
    color    = figura_color_thematis((!electus
        && (factum || !signandum))
             ? COLOR_TEXT_DIM : COLOR_TEXT);
    spatium  = l->fines.latitudo - XXVI;
    mandata_textus(md, l->fines.x + XXII, l->fines.y + IV, praecidere(
        chorda_transcribere(textus, md->piscina), spatium), ZEPHYRUM,
        color);
    si (factum)
    {
        n = (s32)textus.mensura;
        si (n * KALENDARIUM_LITTERA > spatium)
        {
            n = spatium / KALENDARIUM_LITTERA;
        }
        a.x = l->fines.x + XXII;
        a.y = l->fines.y + IV + KALENDARIUM_LINEA / II;
        b.x = a.x + n * KALENDARIUM_LITTERA - I;
        b.y = a.y;
        mandata_linea(md, a, b, I, color);
    }
}

/* ordines (liberi "r<id>", in agenda "r<id>-<k>") - electio, capsa et
 * titulus, notae infra. Visus diei: res alibi assignata obscura cum
 * die sua, notae omnium. Agenda: dies ad dextrum ("-" sine die), notae
 * solius electae. */
interior vacuum
ordines_pingere (
    KalendariumFigurae* contextus,
               Mandata* md,
    constans Componens* c)
{
      KalendariumMontatio* m;
       constans AgendaRes* r;
      constans AgendaNota* nota;
                      Xar* signa;
                      Xar* pensa;
          PensaDocumentum* doc;
                Componens* l;
                   chorda  linea;
                   chorda  dextrum;
                     Dies  dies;
                      s32  id;
                   chorda  textus_id;
                   chorda  electa;
                      s32  spatium;
                      b32  alibi;
                      b32  agenda;
                      b32  signandum;
             ColorMandati  color_notae;
             ColorMandati  color_tituli;
                      i32  i;
                      i32  k;

    m       = contextus->m;
    agenda  = visus_agendae(m);
    dies    = kalendarium_dies_electus(m);
    electa  = res_electa(m, ordines_currentes(m, md->piscina),
        md->piscina);
    /* tituli (gregum, perfectarum, capitis indicis, paginae) */
    greges_pingere(contextus, md, c);
    signa = agenda ? NIHIL : signati(m, dies, dies, md->piscina);
    /* K3: pensa diei, signa, dies signandus (hodie aut ante) */
    pensa      = agenda ? NIHIL : pensa_diei(m, dies, md->piscina);
    doc        = contextus->pensa;
    signandum  = fasti_comparare(dies, hodie(m)) <= ZEPHYRUM;
    per (i = ZEPHYRUM; i < componens_numerus_liberorum(c); i++)
    {
        l = componens_liberum(c, i);
        si (l->partes == PARTES_ITEM && numerus_identitatis(l->id, 'n',
            &id))
        {
            signatum_pingere(md, l, signa, id);
            perge;
        }
        si (   l->partes == PARTES_ITEM && pensa
            && numerus_identitatis(l->id, 'k', &id) && id >= ZEPHYRUM
            && (i32)id < xar_numerus(pensa))
        {
            linea = *(chorda*)xar_obtinere(pensa, (i32)id);
            pensum_pingere(md, l, linea, doc && pensa_factum(doc, dies,
                linea), chorda_aequalis(l->id, electa), signandum);
            perge;
        }
        r = (   m->documentum && l->partes == PARTES_ITEM
             && (   frustum_identitatis(l->id, 'r', &textus_id)
                 || frustum_identitatis(l->id, 'q', &textus_id)))
            ? agenda_res(m->documentum, textus_id) : NIHIL;
        si (!r)
        {
            perge;
        }
        /* V2b: electus = fundus et fascia accentus; ceteri linea
         * separationis infra */
        si (chorda_aequalis(r->id, electa))
        {
            figura_ordinem_electum_pingere(md, l->fines);
        }
        alioquin
        {
            Punctum a;
            Punctum b;

            a.x = l->fines.x;
            a.y = l->fines.y + l->fines.altitudo - I;
            b.x = l->fines.x + l->fines.latitudo - I;
            b.y = a.y;
            mandata_linea(md, a, b, I, figura_color_thematis(
                COLOR_SUPERFICIES));
        }
        figura_capsam_pingere(md, l->fines.x + VIII, l->fines.y + III,
            r->perfecta);
        alibi  = !agenda && (!r->dies_posita || !dies_aequales(r->dies,
            dies));
        /* ordo electus: notae colore pleno (obscurae in fundo
         * selectionis non leguntur) */
        color_notae = figura_color_thematis(chorda_aequalis(r->id,
            electa) ? COLOR_TEXT
                                                  : COLOR_TEXT_DIM);
        linea  = r->titulus;
        si (alibi)
        {
            linea = chorda_concatenare(linea, chorda_ex_literis("  (",
                md->piscina), md->piscina);
            linea = chorda_concatenare(linea, r->dies_posita
                ? dies_brevis(r->dies, md->piscina)
                : chorda_ex_literis("unscheduled", md->piscina),
                md->piscina);
            linea = chorda_concatenare(linea, chorda_ex_literis(")",
                md->piscina), md->piscina);
        }
        spatium          = l->fines.latitudo - XXVI;
        dextrum.mensura  = ZEPHYRUM;
        si (agenda)
        {
            dextrum  = r->dies_posita ? dies_brevis(r->dies,
                md->piscina)
                                      : chorda_ex_literis("-",
                                      md->piscina);
        }
        /* A6b: dies - assignata hic, alio die perfecta */
        alioquin si (   r->perfecta && r->dies_posita
                     && dies_aequales(r->dies, dies)
                     && !dies_aequales(r->dies_perfectionis, dies))
        {
            dextrum = chorda_concatenare(chorda_ex_literis("done ",
                md->piscina), dies_brevis(r->dies_perfectionis,
                md->piscina), md->piscina);
        }
        si (dextrum.mensura > ZEPHYRUM)
        {
            spatium -= (s32)(dextrum.mensura
                + II) * KALENDARIUM_LITTERA;
            mandata_textus(md, l->fines.x + l->fines.latitudo - VIII
                - (s32)dextrum.mensura * KALENDARIUM_LITTERA, l->fines.y
                + IV, dextrum, ZEPHYRUM, figura_color_thematis(
                chorda_aequalis(r->id, electa) ? COLOR_TEXT
                : COLOR_TEXT_DIM));
        }
        /* titulus post capsam; perfecta et alibi obscura (nisi electa),
         * perfecta linea per titulum */
        color_tituli = figura_color_thematis(((alibi || r->perfecta)
            && !chorda_aequalis(r->id, electa)) ? COLOR_TEXT_DIM
            : COLOR_TEXT);
        mandata_textus(md, l->fines.x + XXII, l->fines.y + IV,
            praecidere(chorda_transcribere(linea, md->piscina),
            spatium),
            ZEPHYRUM, color_tituli);
        si (r->perfecta)
        {
            Punctum a;
            Punctum b;
                s32 n;

            n    = (s32)r->titulus.mensura;
            si (n * KALENDARIUM_LITTERA > spatium)
            {
                n = spatium / KALENDARIUM_LITTERA;
            }
            a.x = l->fines.x + XXII;
            a.y = l->fines.y + IV + KALENDARIUM_LINEA / II;
            b.x = a.x + n * KALENDARIUM_LITTERA - I;
            b.y = a.y;
            mandata_linea(md, a, b, I, color_tituli);
        }
        per (k = ZEPHYRUM; (!agenda || chorda_aequalis(r->id, electa))
            && k < xar_numerus(r->notae); k++)
        {
            nota   = (constans AgendaNota*)xar_obtinere(r->notae, k);
            linea  = chorda_concatenare(dies_brevis(nota->dies,
                md->piscina), chorda_ex_literis("  ", md->piscina),
                md->piscina);
            linea  = chorda_concatenare(linea, nota->textus,
                md->piscina);
            mandata_textus(md, l->fines.x + XXII, l->fines.y + IV
                + (s32)(k + I) * KALENDARIUM_LINEA, praecidere(linea,
                l->fines.latitudo - XXVI), ZEPHYRUM, color_notae);
        }
    }
}

/* K4: nota tituli gregis: "today" si hodie continet, "next: Sat 17
 * Oct" (proximus post hodie), "no more dates"; vacua si schedula non
 * legitur */
interior chorda
notam_gregis (
    constans PensaGrex* g,
                  Dies  hodierna,
               Piscina* p)
{
         Dies d;
       chorda dies;
       chorda mensis;
    character b[XXXII];

    si (!g->recursus)
    {
        redde chorda_ex_literis("", p);
    }
    si (recursus_continet(g->recursus, hodierna))
    {
        redde chorda_ex_literis("today", p);
    }
    si (!recursus_proximus(g->recursus, fasti_addere_dies(hodierna, I),
            &d))
    {
        redde chorda_ex_literis("no more dates", p);
    }
    dies    = fasti_nomen_diei_hebdomadis(fasti_dies_hebdomadis(d),
        VERUM,
        FASTI_LINGUA_ANGLICA, p);
    mensis  = fasti_nomen_mensis(d.mensis, VERUM, FASTI_LINGUA_ANGLICA,
        p);
    sprintf(b, "next: %.*s %d %.*s", (integer)dies.mensura,
        (constans character*)dies.datum, (integer)d.dies,
        (integer)mensis.mensura, (constans character*)mensis.datum);
    redde chorda_transcribere(chorda_ex_literis(b, p), p);
}

/* K4: visus monitorum - fascia "m", tituli "h<k>" (et "h<k>-c"),
 * vitia "v<k>" involuta, res "u<k>-<j>", "nullum" */
interior vacuum
monita_pingere (
    KalendariumFigurae* contextus,
               Mandata* md,
    constans Componens* c)
{
    constans KalendariumMontatio* m;
                      PensaForma* forma;
              constans PensaGrex* g;
                       Componens* l;
                             Xar* lineae;
                          chorda  textus;
                          chorda  nota;
                          chorda  frustum;
                            Dies  hodierna;
                    ColorMandati  color;
                             s32  k;
                             s32  j;
                             s32  spatium;
                         Punctum  a;
                         Punctum  b;
                             i32  i;
                             i32  n;

    m         = contextus->m;
    forma     = forma_monitorum(m, md->piscina);
    hodierna  = hodie(m);
    per (i = ZEPHYRUM; i < componens_numerus_liberorum(c); i++)
    {
        l = componens_liberum(c, i);
        si (chorda_aequalis_literis(l->id, "m"))
        {
            figura_fasciam_pingere(md, l->fines);
            figura_textum_audacem(md, l->fines.x + VI, l->fines.y + IV,
                chorda_ex_literis("Daily checklist", md->piscina),
                figura_color_thematis(COLOR_TEXT));
            perge;
        }
        si (chorda_aequalis_literis(l->id, "nullum"))
        {
            mandata_textus(md, l->fines.x + VI, l->fines.y + IV,
                chorda_ex_literis("No checklist yet. Press e to write "
                "one.", md->piscina), ZEPHYRUM, figura_color_thematis(
                COLOR_TEXT_DIM));
            perge;
        }
        si (   !forma || l->id.mensura < II
            || (   l->id.datum[ZEPHYRUM] != 'h'
                && l->id.datum[ZEPHYRUM] != 'v'
                && l->id.datum[ZEPHYRUM] != 'u')
            || !numerus_identitatis(l->id, (character)l->id.datum[
                ZEPHYRUM], &k)
            || k < ZEPHYRUM || (i32)k >= xar_numerus(forma->greges))
        {
            perge;
        }
        g = (constans PensaGrex*)xar_obtinere(forma->greges, (i32)k);
        /* titulus (etiam "h<k>-c" iteratus): schedula ut scripta, aut
         * "Every day" obscurum; nota obscura ad dextrum */
        si (l->id.datum[ZEPHYRUM] == 'h')
        {
            nota     = notam_gregis(g, hodierna, md->piscina);
            spatium  = l->fines.latitudo - XII;
            si (nota.mensura > ZEPHYRUM)
            {
                mandata_textus(md, l->fines.x + l->fines.latitudo - VI
                    - (s32)nota.mensura * KALENDARIUM_LITTERA,
                    l->fines.y
                    + IV, nota, ZEPHYRUM, figura_color_thematis(
                    COLOR_TEXT_DIM));
                spatium -= (s32)(nota.mensura
                    + II) * KALENDARIUM_LITTERA;
            }
            textus  = g->schedula.mensura > ZEPHYRUM ? g->schedula
                    : chorda_ex_literis("Every day", md->piscina);
            color   = figura_color_thematis(g->schedula.mensura
                    > ZEPHYRUM ? COLOR_TEXT : COLOR_TEXT_DIM);
            figura_textum_audacem(md, l->fines.x + VI, l->fines.y + IV,
                praecidere(chorda_transcribere(textus, md->piscina),
                spatium), color);
            perge;
        }
        /* vitium: lineae involutae (eadem columnae ac album) */
        si (l->id.datum[ZEPHYRUM] == 'v')
        {
            lineae = lineas_involvere(g->vitium, columnae_textus(m),
                md->piscina);
            per (n = ZEPHYRUM; lineae && n < xar_numerus(lineae); n++)
            {
                mandata_textus(md, l->fines.x + XXII, l->fines.y + IV
                    + (s32)n * KALENDARIUM_LINEA,
                    *(chorda*)xar_obtinere(
                    lineae, n), ZEPHYRUM, figura_color_thematis(
                    COLOR_ERROR));
            }
            perge;
        }
        /* res "u<k>-<j>": linea separationis infra, punctum, textus */
        j              = -I;
        frustum.datum  = NIHIL;
        per (n = I; n < l->id.mensura; n++)
        {
            si (l->id.datum[n] == '-')
            {
                frustum.datum    = l->id.datum + n + I;
                frustum.mensura  = l->id.mensura - n - I;
                frange;
            }
        }
        si (   !frustum.datum || !chorda_ut_s32(frustum, &j)
            || j < ZEPHYRUM || (i32)j >= xar_numerus(g->res))
        {
            perge;
        }
        a.x = l->fines.x;
        a.y = l->fines.y + l->fines.altitudo - I;
        b.x = l->fines.x + l->fines.latitudo - I;
        b.y = a.y;
        mandata_linea(md, a, b, I, figura_color_thematis(
            COLOR_SUPERFICIES));
        rectangulum(md, l->fines.x + XII, l->fines.y + VII, II, II,
            figura_color_thematis(COLOR_TEXT_DIM), VERUM);
        mandata_textus(md, l->fines.x + XXII, l->fines.y + IV,
            praecidere(
            chorda_transcribere(*(chorda*)xar_obtinere(g->res, (i32)j),
            md->piscina), l->fines.latitudo - XXVI), ZEPHYRUM,
            figura_color_thematis(COLOR_TEXT));
    }
}

/* P6d: titulus volans natalium (campus natalis_super): nomina diei in
 * capsa ad dextram infra cursorem (umbra, superficies, margo); ad
 * marginem calendarii sinistrorsum aut sursum vertitur */
interior vacuum
natalium_titulum_pingere (
    KalendariumFigurae* contextus,
               Mandata* md,
    constans Componens* c,
                   Xar* signa)
{
                     chorda* a;
      chorda_fissio_fructus  partes;
                     chorda  lineae[VIII];
                       Dies  d;
                        s32  px;
                        s32  py;
                        s32  latitudo;
                        s32  altitudo;
                      Fines  capsa;
                        i32  n;
                        i32  i;
    constans FastiIntroitus* t;

    a = insula_ramus_attributum(&contextus->m->ramus, "natalis_super");
    si (!a || a->mensura == ZEPHYRUM || !signa)
    {
        redde;
    }
    partes = chorda_fissio(*a, ' ', md->piscina);
    si (   partes.numerus != III
        || !fasti_parsare_iso(partes.elementa[ZEPHYRUM], &d)
        || !chorda_ut_s32(partes.elementa[I], &px)
        || !chorda_ut_s32(partes.elementa[II], &py))
    {
        redde;
    }
    n         = ZEPHYRUM;
    latitudo  = ZEPHYRUM;
    per (i = ZEPHYRUM; i < xar_numerus(signa) && n < VIII; i++)
    {
        t = (constans FastiIntroitus*)xar_obtinere(signa, i);
        si (   !dies_aequales(t->dies, d)
            || !chorda_aequalis_literis(t->genus, FASTI_GENUS_NATALIS))
        {
            perge;
        }
        lineae[n] = fasti_introitum_textus(t, md->piscina);
        si ((s32)lineae[n].mensura * KALENDARIUM_LITTERA > latitudo)
        {
            latitudo = (s32)lineae[n].mensura * KALENDARIUM_LITTERA;
        }
        n++;
    }
    si (n == ZEPHYRUM)
    {
        redde;
    }
    latitudo        += VIII;
    altitudo        = (s32)n * (KALENDARIUM_LINEA + II) + IV;
    capsa.x         = px + VIII;
    capsa.y         = py + XII;
    capsa.latitudo  = latitudo;
    capsa.altitudo  = altitudo;
    si (capsa.x + latitudo > c->fines.latitudo - II)
    {
        capsa.x = px - IV - latitudo;
    }
    si (capsa.y + altitudo > c->fines.altitudo - II)
    {
        capsa.y = py - IV - altitudo;
    }
    capsa.x = capsa.x < II ? II : capsa.x;
    capsa.y = capsa.y < II ? II : capsa.y;
    figura_umbram_pingere(md, capsa);
    rectangulum(md, capsa.x, capsa.y, latitudo, altitudo,
        figura_color_thematis(COLOR_SUPERFICIES), VERUM);
    rectangulum(md, capsa.x, capsa.y, latitudo, altitudo,
        figura_color_thematis(COLOR_TEXT_DIM), FALSUM);
    per (i = ZEPHYRUM; i < n; i++)
    {
        mandata_textus(md, capsa.x + IV, capsa.y + III + (s32)i
            * (KALENDARIUM_LINEA + II), lineae[i], ZEPHYRUM,
            figura_color_thematis(COLOR_TEXT));
    }
}

/* visus hebdomadis: dies unus (liberi PARTES_ITEM, id ISO) - linea
 * prima: "Wed 14" (hodie inversus), quadratum coloris, celebratio
 * principalis (memoria ad libitum aut maior; dominicae quoque);
 * deinde natales, res apertae "[ ] titulus", lineae libri diei (vacuae
 * omissae); plures quam capiuntur: ultima linea "+n" ad dextrum.
 * Electa fundo selectionis, ceterae linea infra. */
#define KALENDARIUM_LINEA_HEBDOMADIS  X     /* pixela per lineam */
#define KALENDARIUM_LABELLUM          VIII  /* cellulae: "Wed 14  " */

interior vacuum
diem_hebdomadis_pingere (
          KalendariumFigurae* contextus,
                     Mandata* md,
                       Fines  f,
                        Dies  dies,
                        Dies  electa,
                        Dies  hodierna)
{
    constans DiesConspectus* v;
                        Xar* lineae;
                     chorda  labellum;
                     chorda  linea;
                  character  textus[XXXII];
                        s32  x;
                        s32  latitudo;
                        s32  capacitas;
                        s32  ostensae;
                        i32  i;
                    Punctum  a;
                    Punctum  b;

    si (dies_aequales(dies, electa))
    {
        figura_ordinem_electum_pingere(md, f);
    }
    alioquin
    {
        a.x = f.x;
        a.y = f.y + f.altitudo - I;
        b.x = f.x + f.latitudo - I;
        b.y = a.y;
        mandata_linea(md, a, b, I, figura_color_thematis(
            COLOR_SUPERFICIES));
    }
    /* linea prima: dies, color, celebratio */
    sprintf(textus, "%.3s %d",
        dies_anglice[fasti_dies_hebdomadis(dies)],
        (integer)dies.dies);
    labellum = chorda_ex_literis(textus, md->piscina);
    si (dies_aequales(dies, hodierna))
    {
        rectangulum(md, f.x + III, f.y + I, (s32)labellum.mensura
            * KALENDARIUM_LITTERA + II, KALENDARIUM_LINEA + I,
            figura_color_thematis(COLOR_TEXT), VERUM);
        mandata_textus(md, f.x + IV, f.y + I, labellum, ZEPHYRUM,
            figura_color_thematis(COLOR_BACKGROUND));
    }
    alioquin
    {
        mandata_textus(md, f.x + IV, f.y + I, labellum, ZEPHYRUM,
            figura_color_thematis(COLOR_TEXT));
    }
    x         = f.x + IV + KALENDARIUM_LABELLUM * KALENDARIUM_LITTERA;
    latitudo  = f.latitudo - (x - f.x) - IV;
    v         = conspectum_diei(contextus, dies, md->piscina);
    si (v && v->liturgia)
    {
        rectangulum(md, x - X, f.y + II, V, V, color_liturgicus(
            v->color), VERUM);
        si (v->celebratio.mensura > ZEPHYRUM)
        {
            mandata_textus(md, x, f.y + I, praecidere(
                chorda_transcribere(v->celebratio, md->piscina),
                latitudo), ZEPHYRUM, figura_color_thematis(COLOR_TEXT));
        }
    }
    /* lineae: natales, res apertae, notae diei (conspectus 'dies');
     * in piscinam mandatorum transcriptae (A2b: introitus eici
     * potest) */
    lineae = xar_creare(md->piscina, (i32)magnitudo(chorda));
    si (!lineae)
    {
        redde;
    }
    per (i = ZEPHYRUM; v && i < xar_numerus(v->natales); i++)
    {
        *(chorda*)xar_addere(lineae) = chorda_transcribere(
            *(chorda*)xar_obtinere(v->natales, i), md->piscina);
    }
    per (i = ZEPHYRUM; v && i < xar_numerus(v->apertae); i++)
    {
        *(chorda*)xar_addere(lineae) = chorda_concatenare(
            chorda_ex_literis("[ ] ", md->piscina), *(chorda*)
            xar_obtinere(v->apertae, i), md->piscina);
    }
    per (i = ZEPHYRUM; v && i < xar_numerus(v->lineae_libri); i++)
    {
        *(chorda*)xar_addere(lineae) = chorda_transcribere(
            *(chorda*)xar_obtinere(v->lineae_libri, i), md->piscina);
    }
    capacitas = (f.altitudo - II - KALENDARIUM_LINEA)
        / KALENDARIUM_LINEA_HEBDOMADIS;
    ostensae  = (s32)xar_numerus(lineae) < capacitas
              ? (s32)xar_numerus(lineae) : capacitas;
    per (i = ZEPHYRUM; (s32)i < ostensae; i++)
    {
        s32 y;
        s32 spatium;

        y = f.y + I + (s32)(i
            + I) * KALENDARIUM_LINEA_HEBDOMADIS;
        linea    = *(chorda*)xar_obtinere(lineae, i);
        spatium  = latitudo;
        /* linea ultima ostensa: "+n" (n = lineae non ostensae, haec
         * inclusa - ultima ipsa praeciditur) */
        si (   (s32)i == ostensae - I
            && (s32)xar_numerus(lineae) > ostensae)
        {
            chorda plus;

            sprintf(textus, "+%d", (integer)((s32)xar_numerus(lineae)
                - ostensae));
            plus = chorda_ex_literis(textus, md->piscina);
            mandata_textus(md, f.x + f.latitudo - IV - (s32)plus.mensura
                * KALENDARIUM_LITTERA, y, plus, ZEPHYRUM,
                figura_color_thematis(COLOR_TEXT));
            spatium = latitudo - (s32)(plus.mensura + I)
                * KALENDARIUM_LITTERA;
        }
        mandata_textus(md, x, y, praecidere(linea, spatium), ZEPHYRUM,
            figura_color_thematis(COLOR_TEXT));
    }
}

/* visus hebdomadis: dies VII (signa semel per hebdomadem) */
interior vacuum
hebdomadem_pingere (
    KalendariumFigurae* contextus,
               Mandata* md,
    constans Componens* c)
{
          Dies  electa;
          Dies  hodierna;
          Dies  dies;
     Componens* l;
           i32  i;

    electa    = kalendarium_dies_electus(contextus->m);
    hodierna  = hodie(contextus->m);
    per (i = ZEPHYRUM; i < componens_numerus_liberorum(c); i++)
    {
        l = componens_liberum(c, i);
        si (l->partes == PARTES_ITEM && fasti_parsare_iso(l->id, &dies))
        {
            diem_hebdomadis_pingere(contextus, md, l->fines, dies,
                electa, hodierna);
        }
    }
}

/* <figura/> <purus/> tabula: fundus et cellulae omnes (liberi
 * PARTES_ITEM quorum id = dies ISO); dies liturgici et signa semel per
 * quadrum */
interior vacuum
figura_tabulae (
    constans Componens* c,
               Mandata* md,
                   i32  thema,
                vacuum* ctx)
{
    KalendariumFigurae* contextus;
                 Fines  mensa;
                 Fines  prima[VII];
                   i32  columnae;
                   Xar* signa;
                  Dies  infima;
                  Dies  suprema;
                   b32  ulla;
                   i32  i;
                  Dies  electa;
                  Dies  hodierna;
                  Dies  dies;
             Componens* l;

    (vacuum)thema;
    contextus = (KalendariumFigurae*)ctx;
    /* mensa (superficies, exemplar foci), fundus intra marginem */
    mensa.x         = ZEPHYRUM;
    mensa.y         = ZEPHYRUM;
    mensa.latitudo  = c->fines.latitudo;
    mensa.altitudo  = c->fines.altitudo;
    figura_mensam_pingere(md, mensa, chorda_aequalis_literis(c->titulus,
        "focatum"));
    rectangulum(md, KALENDARIUM_MARGO_X, KALENDARIUM_MARGO_Y,
        c->fines.latitudo - II * KALENDARIUM_MARGO_X, c->fines.altitudo
        - II * KALENDARIUM_MARGO_Y,
        figura_color_thematis(COLOR_BACKGROUND),
        VERUM);
    si (!contextus || !contextus->m)
    {
        redde;
    }
    si (visus_monitorum(contextus->m))
    {
        /* K5: umbra plana editoris (scriba supra pingitur) */
        per (i = ZEPHYRUM; contextus->pensorum.montata
            && i < componens_numerus_liberorum(c); i++)
        {
            l = componens_liberum(c, i);
            si (chorda_aequalis_literis(l->id, "forma"))
            {
                charta_umbram_pingere(&contextus->pensorum, md,
                    l->fines);
            }
        }
        monita_pingere(contextus, md, c);
        redde;
    }
    si (visus_diei(contextus->m) || visus_agendae(contextus->m))
    {
        /* A6d: umbra plana chartae notarum (scriba supra pingitur) */
        per (i = ZEPHYRUM; contextus->notae.montata
            && i < componens_numerus_liberorum(c); i++)
        {
            l = componens_liberum(c, i);
            si (chorda_aequalis_literis(l->id, "notae"))
            {
                charta_umbram_pingere(&contextus->notae, md, l->fines);
            }
        }
        ordines_pingere(contextus, md, c);
        redde;
    }
    si (visus_hebdomadis(contextus->m))
    {
        hebdomadem_pingere(contextus, md, c);
        redde;
    }
    electa    = kalendarium_dies_electus(contextus->m);
    hodierna  = hodie(contextus->m);
    columnae  = ZEPHYRUM;
    /* P6: dies signati cellularum - semel per quadrum, intervallum
     * cellulae primae ad ultimam */
    ulla     = FALSUM;
    infima   = hodierna;
    suprema  = hodierna;
    per (i = ZEPHYRUM; i < componens_numerus_liberorum(c); i++)
    {
        l = componens_liberum(c, i);
        si (l->partes == PARTES_ITEM && fasti_parsare_iso(l->id, &dies))
        {
            si (!ulla || fasti_ante(dies, infima))
            {
                infima = dies;
            }
            si (!ulla || fasti_post(dies, suprema))
            {
                suprema = dies;
            }
            ulla = VERUM;
        }
    }
    signa = ulla ? signati(contextus->m, infima, suprema, md->piscina)
                 : NIHIL;
    per (i = ZEPHYRUM; i < componens_numerus_liberorum(c); i++)
    {
        l = componens_liberum(c, i);
        si (l->partes == PARTES_ITEM && fasti_parsare_iso(l->id, &dies))
        {
            cellulam_pingere(contextus, md, l->fines, dies, electa,
                hodierna, conspectum_diei(contextus, dies,
                md->piscina));
            si (columnae < VII)
            {
                prima[columnae++] = l->fines;
            }
        }
    }
    /* V2c: fascia dierum hebdomadis supra hebdomadem primam, litterae
     * super columnas veras (cellulae crescentes, non latitudo / VII) */
    si (columnae == VII)
    {
            Fines fascia;
           chorda littera;
        character litterae[VIII];

        fascia.x = prima[ZEPHYRUM].x;
        fascia.y = prima[ZEPHYRUM].y - II * KALENDARIUM_LINEA;
        fascia.latitudo  = prima[VI].x + prima[VI].latitudo + I
                         - prima[ZEPHYRUM].x;
        fascia.altitudo  = II * KALENDARIUM_LINEA;
        figura_fasciam_pingere(md, fascia);
        strcpy(litterae, "SMTWTFS");
        per (i = ZEPHYRUM; i < VII; i++)
        {
            littera.datum    = (i8*)(litterae + i);
            littera.mensura  = I;
            mandata_textus(md, prima[i].x + (prima[i].latitudo
                - KALENDARIUM_LITTERA) / II, fascia.y + IV,
                chorda_transcribere(littera, md->piscina), ZEPHYRUM,
                figura_color_thematis(COLOR_TEXT_DIM));
        }
    }
    /* P6d: titulus volans natalium super omnia */
    natalium_titulum_pingere(contextus, md, c, signa);
}

/* titulus visus diei: dies plena; quadratum coloris et celebratio;
 * tempus liturgicum */
interior vacuum
titulum_diei_pingere (
     KalendariumFigurae* contextus,
                Mandata* md,
     constans Componens* c,
                   Dies  dies)
{
    InformatioDiei* info;
         character  titulus[LXIV];

    sprintf(titulus, "%s, %s %d, %d",
        dies_anglice[fasti_dies_hebdomadis(
        dies)], menses_anglice[dies.mensis - I], (integer)dies.dies,
        (integer)dies.annus);
    /* V3c: dies plena fonte titulorum (8x16); celebratio et tempus
     * parvo infra */
    mandata_textus(md, IV, ZEPHYRUM, praecidere_fonte(chorda_ex_literis(
        titulus, md->piscina), c->fines.latitudo - VIII, FONS_TITULI),
        FONS_TITULI, figura_color_thematis(COLOR_TEXT));
    info = NIHIL;
    si (contextus->liturgia)
    {
        info = calendarium_obtinere_diem(contextus->liturgia, dies,
            md->piscina);
    }
    si (!info)
    {
        redde;
    }
    rectangulum(md, IV, XVIII + II, V, V, color_liturgicus(
        info->color_diei), VERUM);
    si (info->celebratio_principalis)
    {
        mandata_textus(md, XII, XVIII, praecidere(
            info->celebratio_principalis->titulus, c->fines.latitudo
            - XVI), ZEPHYRUM, figura_color_thematis(COLOR_TEXT));
    }
    mandata_textus(md, IV, XVIII + KALENDARIUM_LINEA + II, praecidere(
        calendarium_nomen_temporis(info->tempus_info.tempus, FALSUM,
        md->piscina), c->fines.latitudo - VIII), ZEPHYRUM,
        figura_color_thematis(COLOR_TEXT_DIM));
}

/* <figura/> <purus/> prompta: genus, textus (solutus, in piscinam
 * mandatorum transcriptus), cursor */
interior vacuum
figura_promptae (
    constans Componens* c,
               Mandata* md,
                   i32  thema,
                vacuum* ctx)
{
     KalendariumFigurae* contextus;
                 chorda  genus;
                  Fines  f;
     constans character* titulus_generis;

    (vacuum)thema;
    contextus = (KalendariumFigurae*)ctx;
    si (   !contextus || !contextus->m
        || !prompta_aperta(&contextus->m->ramus, &genus))
    {
        redde;
    }
    titulus_generis = chorda_aequalis_literis(genus, "nova") ? "new:"
                    : chorda_aequalis_literis(genus, "nota") ? "note:"
                    : chorda_aequalis_literis(genus, "titulus")
                    ? "title:"
                    : chorda_aequalis_literis(genus, "rubricae")
                    ? "rubrics:"
                    : chorda_aequalis_literis(genus, "filtrum")
                    ? "filter:" : "date:";
    /* U3: membrum__prompta in spatio componentis */
    f.x         = ZEPHYRUM;
    f.y         = ZEPHYRUM;
    f.latitudo  = c->fines.latitudo;
    f.altitudo  = c->fines.altitudo;
    prompta_pingere(md, f, titulus_generis, &contextus->m->ramus);
}

/* titulus visus agendae: "Agenda: <n> open" (res distinctae in
 * gregibus), "  #rubrica" sub filtro */
interior vacuum
titulum_agendae_pingere (
    KalendariumFigurae* contextus,
               Mandata* md,
    constans Componens* c)
{
                    Xar* ordines;
                 chorda* filtrum;
                 chorda  textus;
              character  numerus[XXXII];
                    i32  distinctae;
                    i32  i;
                    i32  j;

    ordines     = apertae_agendae(contextus->m, md->piscina);
    distinctae  = ZEPHYRUM;
    per (i = ZEPHYRUM; ordines && i < xar_numerus(ordines); i++)
    {
        per (j = ZEPHYRUM; j < i; j++)
        {
            si (   *(constans AgendaRes**)xar_obtinere(ordines, j)
                == *(constans AgendaRes**)xar_obtinere(ordines, i))
            {
                frange;
            }
        }
        si (j == i)
        {
            distinctae++;
        }
    }
    sprintf(numerus, "Agenda: %u open", (insignatus integer)distinctae);
    textus   = chorda_ex_literis(numerus, md->piscina);
    filtrum  = insula_ramus_attributum(&contextus->m->ramus,
        "rubrica_filtrum");
    si (filtrum)
    {
        textus = chorda_concatenare(textus, chorda_ex_literis("  #",
            md->piscina), md->piscina);
        textus = chorda_concatenare(textus, *filtrum, md->piscina);
    }
    mandata_textus(md, IV, II, praecidere_fonte(textus,
        c->fines.latitudo - VIII, FONS_TITULI), FONS_TITULI,
        figura_color_thematis(COLOR_TEXT));
}

/* <figura/> <purus/> titulus: "October 2026 - tempus" (litterae
 * dierum in fascia figurae tabulae, V2c) */
interior vacuum
figura_tituli (
    constans Componens* c,
               Mandata* md,
                   i32  thema,
                vacuum* ctx)
{
    KalendariumFigurae* contextus;
        InformatioDiei* info;
                  Dies  electa;
             character  titulus[LXIV];
                chorda  textus;

    (vacuum)thema;
    contextus = (KalendariumFigurae*)ctx;
    si (!contextus || !contextus->m)
    {
        redde;
    }
    electa = kalendarium_dies_electus(contextus->m);
    si (visus_diei(contextus->m))
    {
        titulum_diei_pingere(contextus, md, c, electa);
        redde;
    }
    si (visus_agendae(contextus->m))
    {
        titulum_agendae_pingere(contextus, md, c);
        redde;
    }
    si (visus_monitorum(contextus->m))
    {
        mandata_textus(md, IV, II, praecidere_fonte(chorda_ex_literis(
            "Reminders", md->piscina), c->fines.latitudo - VIII,
            FONS_TITULI), FONS_TITULI,
            figura_color_thematis(COLOR_TEXT));
        redde;
    }
    /* hebdomas: "Week of October 18, 2026" (dominica) */
    si (visus_hebdomadis(contextus->m))
    {
        Dies prima;

        prima = fasti_addere_dies(electa,
            -fasti_dies_hebdomadis(electa));
        sprintf(titulus, "Week of %s %d, %d",
            menses_anglice[prima.mensis
            - I], (integer)prima.dies, (integer)prima.annus);
        mandata_textus(md, IV, II, praecidere_fonte(chorda_ex_literis(
            titulus, md->piscina), c->fines.latitudo - VIII,
            FONS_TITULI),
            FONS_TITULI, figura_color_thematis(COLOR_TEXT));
        redde;
    }
    /* V3c: mensis et annus fonte titulorum (8x16); tempus liturgicum
     * parvum et obscurum iuxta, ad dimidium inferum */
    sprintf(titulus, "%s %d", menses_anglice[electa.mensis - I],
        (integer)electa.annus);
    textus  = praecidere_fonte(chorda_ex_literis(titulus, md->piscina),
        c->fines.latitudo - VIII, FONS_TITULI);
    mandata_textus(md, IV, II, textus, FONS_TITULI,
        figura_color_thematis(COLOR_TEXT));
    info    = NIHIL;
    si (contextus->liturgia)
    {
        info = calendarium_obtinere_diem(contextus->liturgia, electa,
            md->piscina);
    }
    si (info)
    {
        s32 x;

        x = IV + (s32)(textus.mensura + I) * fons_latitudo(FONS_TITULI);
        mandata_textus(md, x, II + KALENDARIUM_LINEA - I, praecidere(
            calendarium_nomen_temporis(info->tempus_info.tempus, FALSUM,
            md->piscina), c->fines.latitudo - x - IV), ZEPHYRUM,
            figura_color_thematis(COLOR_TEXT_DIM));
    }
}

/* <figura/> <purus/> globulus barrae (V2a, instrumenta figura.h):
 * sagittae, Today, segmenta visus (visus currens electum) */
interior vacuum
figura_globuli (
    constans Componens* c,
               Mandata* md,
                   i32  thema,
                vacuum* ctx)
{
         KalendariumFigurae* contextus;
    constans GlobulusTituli* b;
                      Fines  f;
                        i32  status;

    (vacuum)thema;
    contextus = (KalendariumFigurae*)ctx;
    si (!contextus || !contextus->m)
    {
        redde;
    }
    /* V2a: sagittae, Today globulus, visus segmenta (PRIMUM / MEDIUM
     * / ULTIMUM ordine GLOBULI); omnia cum umbra plana */
    per (b = GLOBULI; b->id; b++)
    {
        si (!chorda_aequalis_literis(c->id, b->id))
        {
            perge;
        }
        status = FIGURA_UMBRA;
        si (b->visus_proprius & visus_currens(contextus->m))
        {
            status |= FIGURA_ELECTUM;
        }
        f.x         = ZEPHYRUM;
        f.y         = ZEPHYRUM;
        f.latitudo  = c->fines.latitudo;
        f.altitudo  = c->fines.altitudo;
        /* A6b: sagittae paginae obscurae si nulla pagina eo versu */
        si (   strcmp(b->id, "pagina-prior")   == ZEPHYRUM
            || strcmp(b->id, "pagina-proxima") == ZEPHYRUM)
        {
            s32 k;
            s32 n;
            b32 prior;

            prior = strcmp(b->id, "pagina-prior") == ZEPHYRUM;
            paginae_status(contextus->m, md->piscina, &k, &n);
            si (prior ? k <= ZEPHYRUM : k >= n - I)
            {
                status |= FIGURA_OBSCURUM;
            }
            figura_sagittam_pingere(md, f, prior ? -I : I, status);
        }
        alioquin si (strcmp(b->id, "praecedens") == ZEPHYRUM)
        {
            figura_sagittam_pingere(md, f, -I, status);
        }
        alioquin si (strcmp(b->id, "sequens") == ZEPHYRUM)
        {
            figura_sagittam_pingere(md, f, I, status);
        }
        alioquin si (!b->visus_proprius)
        {
            figura_globulum_pingere(md, f, c->titulus, status);
        }
        alioquin
        {
            figura_segmentum_pingere(md, f, c->titulus,
                b->visus_proprius == VISUS_MENSIS
                ? FIGURA_SEGMENTUM_PRIMUM
                : b->visus_proprius == VISUS_MONITORUM
                ? FIGURA_SEGMENTUM_ULTIMUM : FIGURA_SEGMENTUM_MEDIUM,
                status);
            /* K4: Reminders angustus (titulus vacuus) - campana */
            si (   b->visus_proprius  == VISUS_MONITORUM
                && c->titulus.mensura == ZEPHYRUM)
            {
                campanam_pingere(md, (f.latitudo - KALENDARIUM_CAMPANA)
                    / II, (f.altitudo - KALENDARIUM_CAMPANA) / II,
                    figura_color_thematis(COLOR_TEXT));
            }
        }
    }
}

/* M2c: menu contextuale - res ex statu (ut greges_pingere), figura
 * elenchi */
interior vacuum
figura_elenchi (
    constans Componens* c,
               Mandata* md,
                   i32  thema,
                vacuum* ctx)
{
    KalendariumFigurae* contextus;
              Elenchus  e;
               Punctum  ancora;

    contextus = (KalendariumFigurae*)ctx;
    si (elenchum_legere(contextus->m, md->piscina, &e, &ancora))
    {
        elenchus_figura(c, md, thema, &e);
    }
}

interior b32
figuras_registrare (
    KalendariumMontatio* m)
{
    KalendariumFigurae* contextus;

    contextus = (KalendariumFigurae*)piscina_allocare(m->piscina,
        magnitudo(KalendariumFigurae));
    si (!contextus)
    {
        redde FALSUM;
    }
    /* semitae R4: zephyrum - notae.montata (librum_aptare) valida
     * etiam ante notas_montare (piscina non purgat) */
    memset(contextus, ZEPHYRUM, magnitudo(KalendariumFigurae));
    contextus->m         = m;
    contextus->liturgia  = calendarium_creare(m->piscina);
    contextus->scheda    = piscina_generare_dynamicum(
        "kalendarium_scheda", XVI * M);
    m->figurae_ctx       = contextus;
    redde figura_registrare(m->figurae, PARTES_TABULA, ZEPHYRUM,
               figura_tabulae, contextus)
        && figura_registrare(m->figurae, PARTES_TITULUS, ZEPHYRUM,
               figura_tituli, contextus)
        && figura_registrare(m->figurae, PARTES_CAMPUS, ZEPHYRUM,
               figura_promptae, contextus)
        && figura_registrare(m->figurae, PARTES_BOTTONE, ZEPHYRUM,
               figura_globuli, contextus)
        && figura_registrare(m->figurae, PARTES_DIALOGUS, ZEPHYRUM,
               figura_elenchi, contextus);
}


/* ==================================================
 * Montatio
 * ================================================== */

/* A6e: locus notarum ex superficie lateris (superficies_* rami,
 * aliter superficies montationis, aliter ordinaria): dimidium inferum
 * corporis visus diei (cellulae ut dispositio) - charta paginas novas
 * eius magnitudine facit (sine volutione) */
interior vacuum
notarum_locus (
    KalendariumMontatio* m,
                    s32* latitudo,
                    s32* altitudo)
{
    s32 lat;
    s32 alt;
    s32 corpus;

    lat = attributum_s32(&m->ramus, "superficies_latitudo",
        superficies_ordinaria(m, VERUM));
    alt = attributum_s32(&m->ramus, "superficies_altitudo",
        superficies_ordinaria(m, FALSUM));
    corpus     = alt / KALENDARIUM_LINEA - II - KALENDARIUM_BARRA_LINEAE
               - KALENDARIUM_TITULI_DIEI;
    *latitudo = (lat / KALENDARIUM_LITTERA - II) * KALENDARIUM_LITTERA;
    *altitudo = (corpus - corpus * L / C) * KALENDARIUM_LINEA;
}

/* ISO diei electi in buffer (XVI) */
interior vacuum
iso_diei_electi (
    KalendariumMontatio* m,
              character* iso)
{
    chorda textus;

    textus = fasti_formare_diem(kalendarium_dies_electus(m),
        FASTI_FORMA_ISO, m->piscina);
    iso[ZEPHYRUM] = '\0';
    si (textus.mensura > ZEPHYRUM && textus.mensura < XVI)
    {
        memcpy(iso, textus.datum, (size_t)textus.mensura);
        iso[textus.mensura] = '\0';
    }
}

/* clavis libri diei electi: "dies/<ISO>" (buffer XXXII) */
interior vacuum
clavis_libri (
    KalendariumMontatio* m,
              character* clavis)
{
    character iso[XVI];

    iso_diei_electi(m, iso);
    sprintf(clavis, "dies/%s", iso);
}

/* notas montare: charta "<id>_notae" sub ramo calendarii, liber diei
 * electi; registra eius in nostra (spatio suo) */
interior b32
notas_montare (
    KalendariumMontatio* m,
                Volumen* volumen,
     constans character* id,
        StatusSystemata* systemata)
{
    KalendariumFigurae* ctx;
             character  titulus[LXIV];
             character  clavis[XXXII];
                   s32  lat;
                   s32  alt;

    ctx = (KalendariumFigurae*)m->figurae_ctx;
    si (!ctx)
    {
        redde VERUM;
    }
    sprintf(titulus, "%s_notae", id ? id : "calendarium");
    clavis_libri(m, clavis);
    notarum_locus(m, &lat, &alt);
    redde charta_montare(&ctx->notae, m->piscina, m->intern, volumen,
        &m->ramus, m->actiones, m->figurae, titulus, clavis, lat, alt,
        systemata);
}

/* K5: editor libri "pensa" (scriba nidificata "<id>_pensa"), loci
 * mensura ut notae (dimidium inferum) */
interior b32
pensorum_montare (
    KalendariumMontatio* m,
                Volumen* volumen,
     constans character* id,
        StatusSystemata* systemata)
{
    KalendariumFigurae* ctx;
             character  titulus[LXIV];
                   s32  lat;
                   s32  alt;

    ctx = (KalendariumFigurae*)m->figurae_ctx;
    si (!ctx)
    {
        redde VERUM;
    }
    sprintf(titulus, "%s_pensa", id ? id : "calendarium");
    notarum_locus(m, &lat, &alt);
    redde charta_montare(&ctx->pensorum, m->piscina, m->intern, volumen,
        &m->ramus, m->actiones, m->figurae, titulus, "pensa", lat, alt,
        systemata);
}

/* K5: editor visibilis - forma in editione monitorum, aliter notae
 * (NIHIL si non montatus) */
interior Charta*
charta_visibilis (
    KalendariumMontatio* m)
{
    KalendariumFigurae* ctx;

    ctx = m ? (KalendariumFigurae*)m->figurae_ctx : NIHIL;
    si (!ctx)
    {
        redde NIHIL;
    }
    si (editio_monitorum(m) && ctx->pensorum.montata)
    {
        redde &ctx->pensorum;
    }
    redde ctx->notae.montata ? &ctx->notae : NIHIL;
}

/* K5: Motus gestum UNUM tenet (effusor + status scribae): editori
 * visibili addicitur. Dominus mutatus: pendentia prioris prius
 * effunduntur (aliter scripta editoris prioris perirent). Post omnem
 * actum calendarii (e, Edit, Esc, visus mutati) */
interior vacuum
gestum_aptare (
    KalendariumMontatio* m,
                  Motus* motus)
{
    Charta* c;

    c = charta_visibilis(m);
    si (   !c || !motus || !motus->gestus.status
        || motus->gestus.status == (vacuum*)&c->scriba.actiones_ctx)
    {
        redde;
    }
    (vacuum)motus_gestum_effundere(motus, m->ramus.repo);
    charta_gestum_ponere(c, motus);
}

/* liber diem electum sequitur: gestus pendens prius effunditur */
interior vacuum
librum_aptare (
    KalendariumMontatio* m,
                  Motus* motus)
{
    KalendariumFigurae* ctx;
             character  clavis[XXXII];
                   s32  lat;
                   s32  alt;

    ctx = m ? (KalendariumFigurae*)m->figurae_ctx : NIHIL;
    si (!ctx || !ctx->notae.montata)
    {
        redde;
    }
    clavis_libri(m, clavis);
    notarum_locus(m, &lat, &alt);
    (vacuum)charta_clavem_ponere(&ctx->notae, motus, clavis, lat, alt);
}

vacuum
kalendarium_conspectum_ponere (
     KalendariumMontatio* m,
     ConspectusRegistrum* repertorium)
{
    si (m && m->figurae_ctx)
    {
        ((KalendariumFigurae*)m->figurae_ctx)->conspectus = repertorium;
    }
}

b32
kalendarium_reficere (
    KalendariumMontatio* m)
{
    KalendariumFigurae* ctx;

    ctx = m ? (KalendariumFigurae*)m->figurae_ctx : NIHIL;
    /* K5: ambo editores (forma tantum si montata) */
    redde ctx && (   charta_reficere(&ctx->notae)
                  | charta_reficere(&ctx->pensorum));
}

b32
kalendarium_occupatum (
    constans KalendariumMontatio* m)
{
    constans KalendariumFigurae* ctx;

    ctx = m ? (constans KalendariumFigurae*)m->figurae_ctx : NIHIL;
    redde ctx && (   charta_occupata(&ctx->notae)
                  || charta_occupata(&ctx->pensorum));
}

vacuum
kalendarium_gestum_ponere (
     Motus* motus,
    vacuum* ctx)
{
    KalendariumMontatio* m;

    m = (KalendariumMontatio*)ctx;
    /* K5: editori visibili (forma in editione monitorum) */
    si (charta_visibilis(m))
    {
        charta_gestum_ponere(charta_visibilis(m), motus);
    }
}

/* semitae R4: SemitaOrganum lateris - manifestum suum (liberi
 * nulli); ctx = KalendariumMontatio* */
interior constans Organum*
organa_calendarii (
     vacuum* ctx,
     chorda  genus)
{
    KalendariumMontatio* m = (KalendariumMontatio*)ctx;

    si (!m || !m->figurae_ctx)
    {
        redde NIHIL;
    }
    /* D5 S3c: montatio 'notae' (genus scriba) */
    si (chorda_aequalis_literis(genus, "scriba"))
    {
        redde ((KalendariumFigurae*)m->figurae_ctx)->organum_scribae;
    }
    redde chorda_aequalis_literis(genus, "calendarium")
        ? ((KalendariumFigurae*)m->figurae_ctx)->organum : NIHIL;
}

/* semitae R4e: resolutor valorum symbolicorum (dies: hodie, heri,
 * cras) ex porta horologii; ctx = KalendariumMontatio* */
interior b32
diem_symbolicum_resolvere (
                    vacuum* ctx,
    constans OrganumCampus* campus,
                    chorda  valor,
                   Piscina* piscina,
                    chorda* concretus)
{
    KalendariumMontatio* m = (KalendariumMontatio*)ctx;
                    s32  gradus;

    (vacuum)campus;
    si (chorda_aequalis_literis(valor, "hodie"))
    {
        gradus = ZEPHYRUM;
    }
    alioquin si (chorda_aequalis_literis(valor, "heri"))
    {
        gradus = -I;
    }
    alioquin si (chorda_aequalis_literis(valor, "cras"))
    {
        gradus = I;
    }
    alioquin
    {
        redde FALSUM;
    }
    *concretus = fasti_formare_diem(fasti_addere_dies(hodie(m), gradus),
        FASTI_FORMA_ISO, piscina);
    redde concretus->mensura > ZEPHYRUM;
}

/* D5 S3c: pagina notarum semitae (campus 'pagina' scribae
 * nidificatae) ante librum aptatum legitur, post eum ostenditur -
 * praevalet paginae visae ultimae */
interior vacuum
librum_aptare_cum_pagina (
    KalendariumMontatio* m)
{
    KalendariumFigurae* ctx;
                chorda* a;
                chorda  petita;

    ctx             = m ? (KalendariumFigurae*)m->figurae_ctx : NIHIL;
    petita.datum    = NIHIL;
    petita.mensura  = ZEPHYRUM;
    si (ctx && ctx->notae.montata)
    {
        a = insula_ramus_attributum(&ctx->notae.scriba.ramus, "pagina");
        si (a && a->mensura > ZEPHYRUM)
        {
            petita = chorda_transcribere(*a, m->piscina);
        }
    }
    librum_aptare(m, NIHIL);
    si (ctx && ctx->notae.montata && petita.mensura > ZEPHYRUM)
    {
        (vacuum)scriba_paginam_ostendere(&ctx->notae.scriba, petita);
    }
}

/* argumentum ut semita: cognomen computatum "YYYY-MM" (visus mensis;
 * dies: hodie si in mense, aliter prima) ANTE cognomina manifesti
 * (typus dies formam "YYYY-MM" quoque accipit), deinde URI aut
 * cognomen (semita_ex_argumento); valores symbolici ad limen
 * resolvuntur. NIHIL si malum. */
interior StmlNodus*
semita_argumenti (
    KalendariumMontatio* m,
     constans character* argumentum,
                 chorda* vitium)
{
     StmlNodus* n;
           s32  annus;
           s32  mensis;

    si (mensem_legere(argumentum, &annus, &mensis))
    {
        n = stml_elementum_creare(m->piscina, m->intern, "calendarium");
        si (   !n
            || !stml_attributum_addere(n, m->piscina, m->intern,
            "visus",
                   "mensis")
            || !stml_attributum_addere(n, m->piscina, m->intern,
                   "dies_electus", chorda_ut_cstr(fasti_formare_diem(
                   dies_argumenti(m, annus, mensis), FASTI_FORMA_ISO,
                   m->piscina), m->piscina)))
        {
            redde NIHIL;
        }
        redde n;
    }
    n = semita_ex_argumento(organa_calendarii, m, "calendarium",
        argumentum, m->piscina, m->intern, vitium);
    si (   n
        && !semita_resolvere(organa_calendarii, m, n,
               diem_symbolicum_resolvere, m, m->piscina, vitium))
    {
        redde NIHIL;
    }
    redde n;
}

/* argumentum ut semita applicare; sine_liberis (montatio: charta
 * notarum nondum montata, liber diem argumenti sequitur): montationes
 * (notae) omittuntur - post notas montatas semita tota iterum */
interior b32
argumentum_applicare (
    KalendariumMontatio* m,
     constans character* argumentum,
                    b32  sine_liberis)
{
     StmlNodus* semita;
        chorda* dies;
        chorda  vitium;
          Dies  d;

    si (!m || !argumentum)
    {
        redde FALSUM;
    }
    semita = semita_argumenti(m, argumentum, &vitium);
    si (!semita)
    {
        redde FALSUM;
    }
    /* typus 'dies' formam solam iudicat: dies vera postulatur */
    dies = stml_attributum_capere(semita, "dies_electus");
    si (   dies && dies->mensura > ZEPHYRUM
        && !diem_legere(chorda_ut_cstr(*dies, m->piscina), &d))
    {
        redde FALSUM;
    }
    si (sine_liberis && semita->liberi)
    {
        xar_vacare(semita->liberi);
    }
    redde semita_applicare(organa_calendarii, m, &m->ramus, semita,
        m->piscina, &vitium);
}

b32
kalendarium_montare (
     KalendariumMontatio* m,
                 Piscina* piscina,
     InternamentumChorda* intern,
      InsulaRepositorium* repo,
      constans character* id,
      constans character* argumentum,
        AgendaDocumentum* documentum,
    constans FastiFontes* fontes,
                 Volumen* volumen,
                     i32  latitudo,
                     i32  altitudo,
        KalendariumHodie  hodie_porta,
                  vacuum* hodie_ctx,
         StatusSystemata* systemata)
{
    Organum* organum;

    si (!m || !piscina || !intern || !repo)
    {
        redde FALSUM;
    }
    memset(m, ZEPHYRUM, magnitudo(KalendariumMontatio));
    m->piscina     = piscina;
    m->intern      = intern;
    m->documentum  = documentum;
    m->hodie       = hodie_porta;
    m->hodie_ctx   = hodie_ctx;
    m->ramus       = id ? insula_ramus(repo, "calendarium", id)
                        : insula_ramus_radix(repo);
    organum = organum_legere_genus(piscina, intern, "calendarium",
        "kalendarium");
    si (   !organum
        || !organum_ramum_parare(organum, &m->ramus, systemata,
               " focus=\"kalendarium\"", id ? id : "calendarium",
               piscina, intern))
    {
        redde FALSUM;
    }
    m->actiones  = actio_registrum_creare(piscina, intern);
    m->figurae   = figura_registrum_creare(piscina);
    si (   !m->actiones || !m->figurae
        || !praecepta_verificare(TABULA_MANDATORUM)
        || !elenchi_verificare(TABULA_ELENCHORUM, TABULA_MANDATORUM)
        || !actio_registrare(m->actiones, actio_calendarii, agere, m)
        || !figuras_registrare(m))
    {
        redde FALSUM;
    }
    /* A6e: superficies montationis (vicus superficies_* postea
     * scribit); semitae R4: organum ante argumentum (semita) */
    si (m->figurae_ctx)
    {
        ((KalendariumFigurae*)m->figurae_ctx)->latitudo_montationis =
            (s32)latitudo;
        ((KalendariumFigurae*)m->figurae_ctx)->altitudo_montationis =
            (s32)altitudo;
        ((KalendariumFigurae*)m->figurae_ctx)->fontes   = fontes;
        ((KalendariumFigurae*)m->figurae_ctx)->volumen  = volumen;
        ((KalendariumFigurae*)m->figurae_ctx)->pensa = volumen
            ? pensa_aperire(piscina, intern, volumen) : NIHIL;
        ((KalendariumFigurae*)m->figurae_ctx)->organum  = organum;
        ((KalendariumFigurae*)m->figurae_ctx)->organum_scribae =
            organum_legere_genus(piscina, intern, "scriba",
            "kalendarium");
        conspectum_parare((KalendariumFigurae*)m->figurae_ctx,
            documentum, fontes, volumen, intern);
    }
    si (argumentum && !argumentum_applicare(m, argumentum, VERUM))
    {
        redde FALSUM;
    }
    /* A6d: notae diei post diem argumenti; D5 S3c: deinde semita tota
     * (notae.pagina) */
    si (   !notas_montare(m, volumen, id, systemata)
        || !pensorum_montare(m, volumen, id, systemata))
    {
        redde FALSUM;
    }
    si (argumentum && argumentum_applicare(m, argumentum, FALSUM))
    {
        librum_aptare_cum_pagina(m);
    }
    redde VERUM;
}

b32
kalendarium_argumentum_ponere (
    KalendariumMontatio* m,
     constans character* argumentum)
{
    si (!argumentum_applicare(m, argumentum, FALSUM))
    {
        redde FALSUM;
    }
    librum_aptare_cum_pagina(m);
    redde VERUM;
}

/* comites P1: visus currens (absens mensis) */
interior constans character*
visus_loci (
    constans KalendariumMontatio* m)
{
    hic_manens constans character* constans visus[] = {
        "dies", "hebdomas", "annus", "agenda", "monita" };
    chorda* a;
       i32  i;

    a = insula_ramus_attributum(&m->ramus, "visus");
    per (i = ZEPHYRUM; a && i < V; i++)
    {
        si (chorda_aequalis_literis(*a, visus[i]))
        {
            redde visus[i];
        }
    }
    redde "mensis";
}

chorda
kalendarium_locus (
     vacuum* ctx,
    Piscina* piscina)
{
       KalendariumMontatio* m;
        constans character* visus;
                      Dies  d;
                 character  b[LXIV];

    m = (KalendariumMontatio*)ctx;
    si (!m)
    {
        redde chorda_ex_literis("", piscina);
    }
    visus  = visus_loci(m);
    d      = kalendarium_dies_electus(m);
    si (strcmp(visus, "hebdomas") == ZEPHYRUM)
    {
        d = fasti_addere_dies(d, -fasti_dies_hebdomadis(d));
    }
    si (strcmp(visus, "agenda") == ZEPHYRUM)
    {
        sprintf(b, "calendarium/agenda");
    }
    alioquin si (strcmp(visus, "monita") == ZEPHYRUM)
    {
        sprintf(b, "calendarium/monita");
    }
    alioquin si (strcmp(visus, "annus") == ZEPHYRUM)
    {
        sprintf(b, "calendarium/annus/%04d", (integer)d.annus);
    }
    alioquin si (strcmp(visus, "mensis") == ZEPHYRUM)
    {
        sprintf(b, "calendarium/mensis/%04d-%02d", (integer)d.annus,
            (integer)d.mensis);
    }
    alioquin
    {
        sprintf(b, "calendarium/%s/%04d-%02d-%02d", visus,
            (integer)d.annus, (integer)d.mensis, (integer)d.dies);
    }
    redde chorda_transcribere(chorda_ex_literis(b, piscina), piscina);
}

chorda
kalendarium_locus_titulus (
     vacuum* ctx,
    Piscina* piscina)
{
       KalendariumMontatio* m;
        constans character* visus;
                      Dies  d;
                 character  b[LXIV];
                    chorda  mensis;

    m = (KalendariumMontatio*)ctx;
    si (!m)
    {
        redde chorda_ex_literis("", piscina);
    }
    visus  = visus_loci(m);
    d      = kalendarium_dies_electus(m);
    si (strcmp(visus, "agenda") == ZEPHYRUM)
    {
        redde chorda_ex_literis("Agenda", piscina);
    }
    si (strcmp(visus, "monita") == ZEPHYRUM)
    {
        redde chorda_ex_literis("Reminders", piscina);
    }
    si (strcmp(visus, "annus") == ZEPHYRUM)
    {
        sprintf(b, "%d", (integer)d.annus);
        redde chorda_transcribere(chorda_ex_literis(b, piscina),
            piscina);
    }
    si (strcmp(visus, "mensis") == ZEPHYRUM)
    {
        mensis = fasti_nomen_mensis(d.mensis, FALSUM,
            FASTI_LINGUA_ANGLICA,
            piscina);
        sprintf(b, " %d", (integer)d.annus);
        redde chorda_concatenare(mensis, chorda_ex_literis(b, piscina),
            piscina);
    }
    si (strcmp(visus, "hebdomas") == ZEPHYRUM)
    {
        d = fasti_addere_dies(d, -fasti_dies_hebdomadis(d));
        mensis = fasti_nomen_mensis(d.mensis, VERUM,
            FASTI_LINGUA_ANGLICA,
            piscina);
        sprintf(b, "Week of %d %.*s %d", (integer)d.dies,
            (int)mensis.mensura, (constans character*)mensis.datum,
            (integer)d.annus);
        redde chorda_transcribere(chorda_ex_literis(b, piscina),
            piscina);
    }
    mensis = fasti_nomen_mensis(d.mensis, VERUM, FASTI_LINGUA_ANGLICA,
        piscina);
    sprintf(b, "%.*s %d %.*s %d", (int)fasti_nomen_diei_hebdomadis(
        fasti_dies_hebdomadis(d), VERUM, FASTI_LINGUA_ANGLICA,
        piscina).mensura,
        (constans character*)fasti_nomen_diei_hebdomadis(
        fasti_dies_hebdomadis(d), VERUM, FASTI_LINGUA_ANGLICA,
        piscina).datum, (integer)d.dies, (int)mensis.mensura,
        (constans character*)mensis.datum, (integer)d.annus);
    redde chorda_transcribere(chorda_ex_literis(b, piscina), piscina);
}

b32
kalendarium_semitam_secuta (
    vacuum* ctx)
{
    KalendariumMontatio* m = (KalendariumMontatio*)ctx;

    si (!m)
    {
        redde FALSUM;
    }
    librum_aptare_cum_pagina(m);
    redde VERUM;
}

Dies
kalendarium_dies_electus (
    constans KalendariumMontatio* m)
{
     chorda* a;
       Dies  d;

    a = insula_ramus_attributum(&m->ramus, "dies_electus");
    si (a && fasti_parsare_iso(*a, &d) && fasti_dies_valida(d))
    {
        redde d;
    }
    redde hodie(m);
}


/* ==================================================
 * Componere
 * ================================================== */

interior Componens*
nodus (
                Piscina* p,
    InternamentumChorda* in,
     constans character* id,
                 Partes  partes,
                    s32  x,
                    s32  y,
                    s32  latitudo,
                    s32  altitudo)
{
    Componens* c;
        Fines  f;

    c = componens_creare(p, in, id, partes);
    si (!c)
    {
        redde NIHIL;
    }
    f.x         = x;
    f.y         = y;
    f.latitudo  = latitudo;
    f.altitudo  = altitudo;
    componens_ponere_fines(c, f);
    redde c;
}


/* ==================================================
 * Dispositio (V0b): arbor in cellulis (LITTERA x LINEA), deinde pixela
 * per dispositio_ad_pixela
 * ================================================== */

/* componens in nodo dispositionis; fines post computationem */
nomen structura {
           s32  index;
     Componens* c;
           b32  barra;   /* post ceteros additur (ordo liberorum) */
} LocusComponentis;

nomen structura {
             Dispositio* d;
                    Xar* loci;   /* LocusComponentis */
                Piscina* piscina;
    InternamentumChorda* intern;
} Disponens;

/* nodus dispositionis sine componente (grex, spatium) */
interior s32
locum_addere (
              Disponens* dp,
                    s32  parens,
     DispositioDirectio  directio,
        DispositioGenus  genus_x,
                    s32  valor_x,
        DispositioGenus  genus_y,
                    s32  valor_y)
{
    DispositioForma forma;

    dispositio_formam_initiare(&forma);
    forma.directio        = directio;
    forma.latitudo.genus  = genus_x;
    forma.latitudo.valor  = valor_x;
    forma.altitudo.genus  = genus_y;
    forma.altitudo.valor  = valor_y;
    redde dispositio_addere(dp->d, parens, &forma);
}

/* nodus cum componente (folium): actio calendarii si actio */
interior Componens*
componentem_locare (
              Disponens* dp,
                    s32  parens,
     constans character* id,
                 Partes  partes,
        DispositioGenus  genus_x,
                    s32  valor_x,
        DispositioGenus  genus_y,
                    s32  valor_y,
                    b32  actio,
                    b32  barra)
{
            Componens* c;
     LocusComponentis* l;
                  s32  index;

    index = locum_addere(dp, parens, DISPOSITIO_LINEA, genus_x, valor_x,
        genus_y, valor_y);
    c     = nodus(dp->piscina, dp->intern, id, partes, ZEPHYRUM,
        ZEPHYRUM, ZEPHYRUM, ZEPHYRUM);
    si (!c || index < ZEPHYRUM)
    {
        redde NIHIL;
    }
    si (actio)
    {
        componens_ponere_actio(c, actio_calendarii);
    }
    l = (LocusComponentis*)xar_addere(dp->loci);
    si (l)
    {
        l->index  = index;
        l->c      = c;
        l->barra  = barra;
    }
    redde c;
}

/* visus mensis: VI hebdomades (lineae crescentes) x VII dies
 * (crescentes) - residuum aequaliter sparsum; dominica prima ante aut
 * in die I */
interior vacuum
mensem_disponere (
    KalendariumMontatio* m,
              Disponens* dp,
                    s32  corpus)
{
    Dies initium;
    Dies electus;
    Dies dies;
     s32 hebdomas;
     i32 h;
     i32 j;

    electus = kalendarium_dies_electus(m);
    initium = fasti_dies(electus.annus, electus.mensis, I);
    initium  = fasti_addere_dies(initium, -fasti_dies_hebdomadis(
        initium));
    /* fascia dierum hebdomadis (V2c, figura tabulae pingit) */
    (vacuum)locum_addere(dp, corpus, DISPOSITIO_LINEA,
        DISPOSITIO_CRESCENS,
        ZEPHYRUM, DISPOSITIO_FIXA, II);
    per (h = ZEPHYRUM; h < VI; h++)
    {
        hebdomas = locum_addere(dp, corpus, DISPOSITIO_LINEA,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_CRESCENS,
            ZEPHYRUM);
        per (j = ZEPHYRUM; j < VII; j++)
        {
            dies = fasti_addere_dies(initium, (s32)(h * VII + j));
            (vacuum)componentem_locare(dp, hebdomas, chorda_ut_cstr(
                fasti_formare_diem(dies, FASTI_FORMA_ISO, dp->piscina),
                dp->piscina), PARTES_ITEM, DISPOSITIO_CRESCENS,
                ZEPHYRUM,
                DISPOSITIO_CRESCENS, ZEPHYRUM, VERUM, FALSUM);
        }
    }
}

/* visus hebdomadis: dies VII hebdomadis diei electi (dominica prima),
 * linea quisque (altitudo crescens aequa), id = dies ISO (ictus
 * eligit, duplex aperit - ut cellulae mensis) */
interior vacuum
hebdomadem_disponere (
    KalendariumMontatio* m,
              Disponens* dp,
                    s32  corpus)
{
    Dies prima;
    Dies electus;
     i32 j;

    electus  = kalendarium_dies_electus(m);
    prima    = fasti_addere_dies(electus, -fasti_dies_hebdomadis(
        electus));
    per (j = ZEPHYRUM; j < VII; j++)
    {
        (vacuum)componentem_locare(dp, corpus, chorda_ut_cstr(
            fasti_formare_diem(fasti_addere_dies(prima, (s32)j),
            FASTI_FORMA_ISO, dp->piscina), dp->piscina), PARTES_ITEM,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_CRESCENS,
            ZEPHYRUM,
            VERUM, FALSUM);
    }
}

/* globulus capitis indicis (A6b): folium cum titulo globuli */
interior vacuum
globulum_capitis_locare (
              Disponens* dp,
                    s32  caput,
     constans character* id)
{
    constans GlobulusTituli* b;
                  Componens* c;

    per (b = GLOBULI; b->id; b++)
    {
        si (strcmp(b->id, id) == ZEPHYRUM)
        {
            c = componentem_locare(dp, caput, id, PARTES_BOTTONE,
                DISPOSITIO_FIXA, (s32)strlen(b->textus) + II,
                DISPOSITIO_FIXA, KALENDARIUM_CAPUT_LINEAE, VERUM,
                FALSUM);
            si (c)
            {
                componens_ponere_titulum(c, b->textus);
            }
            redde;
        }
    }
}

/* index (visus diei et agendae, A6b): regio = dies: dimidium superum
 * corporis (PARS L; inferum notis A6d), agenda: corpus totum; caput
 * "caput" + nova + < "index_paginae" >; deinde ordines paginae
 * currentis */
interior vacuum
indicem_disponere (
    KalendariumMontatio* m,
              Disponens* dp,
                    s32  corpus)
{
                 Album* l;
    constans AlbumOrdo* o;
                   s32  regio;
                   s32  caput;
                   s32  a;
                   s32  b;
                   s32  t;
                   s32  i;

    regio = corpus;
    /* K5: editio monitorum ut dies: dimidium inferum = forma (scriba
     * libri "pensa") */
    si (editio_monitorum(m))
    {
        regio = locum_addere(dp, corpus, DISPOSITIO_COLUMNA,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_PARS, L);
        (vacuum)componentem_locare(dp, corpus, "forma", PARTES_NULLUM,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_CRESCENS,
            ZEPHYRUM,
            FALSUM, FALSUM);
    }
    si (visus_diei(m))
    {
        regio = locum_addere(dp, corpus, DISPOSITIO_COLUMNA,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_PARS, L);
        /* A6d: dimidium inferum = notae (scriba post computationem) */
        (vacuum)componentem_locare(dp, corpus, "notae", PARTES_NULLUM,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_CRESCENS,
            ZEPHYRUM,
            FALSUM, FALSUM);
    }
    caput = locum_addere(dp, regio, DISPOSITIO_LINEA,
        DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_FIXA,
        KALENDARIUM_CAPUT_LINEAE);
    (vacuum)componentem_locare(dp, caput, "caput", PARTES_INDEX,
        DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_FIXA,
        KALENDARIUM_CAPUT_LINEAE, VERUM, FALSUM);
    /* K4: Reminders - nihil novum (editio in K5) */
    si (visus_currens(m) & VISUS_INDICIS)
    {
        globulum_capitis_locare(dp, caput, "nova");
    }
    /* K5: Edit in lectione monitorum */
    si (visus_monitorum(m) && !editio_monitorum(m))
    {
        globulum_capitis_locare(dp, caput, "edere");
    }
    (vacuum)locum_addere(dp, caput, DISPOSITIO_LINEA, DISPOSITIO_FIXA,
        I, DISPOSITIO_FIXA, KALENDARIUM_CAPUT_LINEAE);
    globulum_capitis_locare(dp, caput, "pagina-prior");
    (vacuum)componentem_locare(dp, caput, "index_paginae", PARTES_INDEX,
        DISPOSITIO_FIXA, VII, DISPOSITIO_FIXA, KALENDARIUM_CAPUT_LINEAE,
        VERUM, FALSUM);
    globulum_capitis_locare(dp, caput, "pagina-proxima");
    l = ordines_indicis(m, dp->piscina);
    si (!l)
    {
        redde;
    }
    album_pagina(l, pagina_currens(m, l), &a, &b, &t);
    /* pagina in medio gregis: titulus eius iteratus ("<id>-c") */
    si (t >= ZEPHYRUM)
    {
        o = album_ordo(l, (i32)t);
        (vacuum)componentem_locare(dp, regio, chorda_ut_cstr(
            chorda_concatenare(o->id, chorda_ex_literis("-c",
            dp->piscina), dp->piscina), dp->piscina), PARTES_INDEX,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_FIXA, o->altitudo,
            VERUM, FALSUM);
    }
    /* res et tituli omnes actionem habent: "g<k>" ictu filtrat (M2a),
     * omnes ictu dextro menu aperiunt (M2c) */
    per (i = a; i < b; i++)
    {
        o = album_ordo(l, (i32)i);
        (vacuum)componentem_locare(dp, regio, chorda_ut_cstr(o->id,
            dp->piscina), o->genus == ALBUM_RES ? PARTES_ITEM
            : PARTES_INDEX, DISPOSITIO_CRESCENS, ZEPHYRUM,
            DISPOSITIO_FIXA, o->altitudo, VERUM, FALSUM);
    }
    /* M2c: spatium reliquum = "index_vacuum" (ictus dexter: menu
     * vacuum); prompta (A3b; A6e: in regione indicis, linea ultima -
     * notae non contrahuntur) */
    (vacuum)componentem_locare(dp, regio, "index_vacuum", PARTES_NULLUM,
        DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_CRESCENS, ZEPHYRUM,
        VERUM, FALSUM);
    si (prompta_aperta(&m->ramus, NIHIL))
    {
        (vacuum)componentem_locare(dp, regio, "prompta", PARTES_CAMPUS,
            DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_FIXA, II, FALSUM,
            FALSUM);
    }
}

/* K4: verbum globuli capit? Columnae globulorum barrae visibilium
 * (verbo, + intervalla gregis sinistri) contra columnas barrae
 * (superficies / littera - margines II). Aliter "visus-monita" III
 * cellulae sine textu (campana, figura_globuli) */
interior b32
barra_verbum_capit (
    constans KalendariumMontatio* m)
{
    constans GlobulusTituli* b;
                        s32  necessariae;
                        s32  sinistri;

    necessariae  = ZEPHYRUM;
    sinistri     = ZEPHYRUM;
    per (b = GLOBULI; b->id; b++)
    {
        si (b->in_capite || !(b->visus & visus_currens(m)))
        {
            perge;
        }
        necessariae += (s32)strlen(b->textus) + II;
        si (!b->dexter)
        {
            sinistri++;
        }
    }
    si (sinistri > I)
    {
        necessariae += sinistri - I;
    }
    redde necessariae <= attributum_s32(&m->ramus,
        "superficies_latitudo",
        superficies_ordinaria(m, VERUM)) / KALENDARIUM_LITTERA - II;
}

/* barra: grex sinister (< > Today), spatium crescens, grex dexter
 * (Month Day Agenda); globulus = textus + cellula utrimque, II alta */
interior vacuum
globulos_disponere (
    KalendariumMontatio* m,
              Disponens* dp,
                    s32  barra)
{
    constans GlobulusTituli* b;
                  Componens* c;
            DispositioForma  forma;
                        s32  sinister;
                        s32  dexter;
                        s32  latitudo;
                        b32  capit;

    /* grex sinister: intervallum cellulae unius inter globulos */
    dispositio_formam_initiare(&forma);
    forma.intervallum  = I;
    sinister           = dispositio_addere(dp->d, barra, &forma);
    (vacuum)locum_addere(dp, barra, DISPOSITIO_LINEA,
        DISPOSITIO_CRESCENS,
        ZEPHYRUM, DISPOSITIO_APTA, ZEPHYRUM);
    dexter    = locum_addere(dp, barra, DISPOSITIO_LINEA,
        DISPOSITIO_APTA,
        ZEPHYRUM, DISPOSITIO_APTA, ZEPHYRUM);
    capit = barra_verbum_capit(m);
    per (b = GLOBULI; b->id; b++)
    {
        si (b->in_capite || !(b->visus & visus_currens(m)))
        {
            perge;
        }
        /* K4: Reminders - campana (III) si verbum non capit */
        latitudo = (!capit && b->visus_proprius == VISUS_MONITORUM)
                 ? III : (s32)strlen(b->textus) + II;
        c = componentem_locare(dp, b->dexter ? dexter : sinister, b->id,
            PARTES_BOTTONE, DISPOSITIO_FIXA, latitudo,
            DISPOSITIO_FIXA, II, VERUM, VERUM);
        si (c)
        {
            componens_ponere_titulum(c, latitudo == III
                && b->visus_proprius
                == VISUS_MONITORUM ? "" : b->textus);
        }
    }
}

/* charta notarum composita in loco "notae" (spatio radicis) */
interior vacuum
notas_componere (
     KalendariumMontatio* m,
      InsulaRepositorium* repo,
          constans Motus* motus,
                 Piscina* piscina,
     InternamentumChorda* intern,
               Componens* radix)
{
    KalendariumFigurae* ctx;
             Componens* locus;

    ctx = (KalendariumFigurae*)m->figurae_ctx;
    si (!ctx || !ctx->notae.montata)
    {
        redde;
    }
    locus = componens_invenire_per_id(radix, chorda_ex_literis("notae",
        piscina));
    si (locus)
    {
        charta_componere(&ctx->notae, repo, motus, piscina, intern,
            radix, locus->fines);
    }
}

/* K5: editor libri "pensa" compositus in loco "forma" */
interior vacuum
pensorum_componere (
     KalendariumMontatio* m,
      InsulaRepositorium* repo,
          constans Motus* motus,
                 Piscina* piscina,
     InternamentumChorda* intern,
               Componens* radix)
{
    KalendariumFigurae* ctx;
             Componens* locus;

    ctx = (KalendariumFigurae*)m->figurae_ctx;
    si (!ctx || !ctx->pensorum.montata)
    {
        redde;
    }
    locus = componens_invenire_per_id(radix, chorda_ex_literis("forma",
        piscina));
    si (locus)
    {
        charta_componere(&ctx->pensorum, repo, motus, piscina, intern,
            radix, locus->fines);
    }
}

/* <componens/> <purus/> */
Componens*
kalendarium_componere (
     InsulaRepositorium* repo,
         constans Motus* motus,
                Piscina* piscina,
    InternamentumChorda* intern,
                 vacuum* ctx)
{
    KalendariumMontatio* m;
              Componens* radix;
              Disponens  dp;
        DispositioForma  forma;
                    s32  latitudo;
                    s32  altitudo;
                    s32  columnae;
                    s32  lineae;
                    s32  radix_d;
                    s32  barra;
                    s32  corpus;
                    i32  i;
                    i32  k;

    m = (KalendariumMontatio*)ctx;
    si (!m)
    {
        redde NIHIL;
    }
    /* A6e: superficies rami, aliter montationis, aliter ordinaria */
    latitudo  = attributum_s32(&m->ramus, "superficies_latitudo",
        superficies_ordinaria(m, VERUM));
    altitudo  = attributum_s32(&m->ramus, "superficies_altitudo",
        superficies_ordinaria(m, FALSUM));
    radix = nodus(piscina, intern, "kalendarium", PARTES_TABULA,
        ZEPHYRUM, ZEPHYRUM, latitudo, altitudo);
    si (!radix)
    {
        redde NIHIL;
    }
    componens_ponere_focusabilis(radix, VERUM);
    componens_ponere_actio(radix, actio_calendarii);
    si (motus_ramus_focatus(motus, m->ramus))
    {
        componens_ponere_titulum(radix, "focatum");
    }
    /* arbor dispositionis (V0b): radix columna cum margine cellulae
     * unius (mensa) > barra, titulus, corpus (crescens), prompta */
    columnae    = latitudo / KALENDARIUM_LITTERA;
    lineae      = altitudo / KALENDARIUM_LINEA;
    dp.d        = dispositio_creare(piscina);
    dp.loci     = xar_creare(piscina, (i32)magnitudo(LocusComponentis));
    dp.piscina  = piscina;
    dp.intern   = intern;
    si (!dp.d || !dp.loci)
    {
        redde radix;
    }
    dispositio_formam_initiare(&forma);
    forma.directio           = DISPOSITIO_COLUMNA;
    forma.latitudo.genus     = DISPOSITIO_CRESCENS;
    forma.altitudo.genus     = DISPOSITIO_CRESCENS;
    forma.spatium_sinistrum  = I;
    forma.spatium_dextrum    = I;
    forma.spatium_superum    = I;
    forma.spatium_inferum    = I;
    radix_d                  = dispositio_addere(dp.d, -I, &forma);
    barra   = locum_addere(&dp, radix_d, DISPOSITIO_LINEA,
        DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_FIXA,
        KALENDARIUM_BARRA_LINEAE);
    globulos_disponere(m, &dp, barra);
    (vacuum)componentem_locare(&dp, radix_d, "titulus", PARTES_TITULUS,
        DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_FIXA, visus_diei(m)
        ? KALENDARIUM_TITULI_DIEI : KALENDARIUM_TITULI_LINEAE, FALSUM,
        FALSUM);
    corpus = locum_addere(&dp, radix_d, DISPOSITIO_COLUMNA,
        DISPOSITIO_CRESCENS, ZEPHYRUM, DISPOSITIO_CRESCENS, ZEPHYRUM);
    si (visus_agendae(m) || visus_diei(m) || visus_monitorum(m))
    {
        indicem_disponere(m, &dp, corpus);
    }
    alioquin si (visus_hebdomadis(m))
    {
        hebdomadem_disponere(m, &dp, corpus);
    }
    alioquin
    {
        mensem_disponere(m, &dp, corpus);
    }
    dispositio_computare(dp.d, columnae, lineae, NIHIL, NIHIL);
    /* fines in pixela; liberi ordine priore: ceteri, deinde barra */
    per (k = ZEPHYRUM; k < II; k++)
    {
        per (i = ZEPHYRUM; i < xar_numerus(dp.loci); i++)
        {
            LocusComponentis* l;

            l = (LocusComponentis*)xar_obtinere(dp.loci, i);
            si (k == ZEPHYRUM ? !l->barra : l->barra)
            {
                componens_ponere_fines(l->c, dispositio_ad_pixela(
                    dispositio_fines(dp.d, l->index), columnae, lineae,
                    latitudo, altitudo, KALENDARIUM_LITTERA,
                    KALENDARIUM_LINEA));
                componens_addere_liberum(radix, l->c);
            }
        }
    }
    /* A6d: notae diei in charta dimidii inferi */
    /* K5: editor formae in loco "forma" */
    si (editio_monitorum(m))
    {
        pensorum_componere(m, repo, motus, piscina, intern, radix);
    }
    si (visus_diei(m))
    {
        notas_componere(m, repo, motus, piscina, intern, radix);
    }
    /* M2c: menu contextuale filius ULTIMUS (super omnia, destinatio
     * primum) */
    {
        Elenchus  e;
         Punctum  ancora;
           Fines  area;
       Componens* menu;

        si (elenchum_legere(m, piscina, &e, &ancora))
        {
            area.x         = ZEPHYRUM;
            area.y         = ZEPHYRUM;
            area.latitudo  = latitudo;
            area.altitudo  = altitudo;
            menu = elenchus_componere(&e, elenchus_fines(&e, ancora,
                area), actio_calendarii, piscina, intern);
            si (menu)
            {
                componens_addere_liberum(radix, menu);
            }
        }
    }
    redde radix;
}
