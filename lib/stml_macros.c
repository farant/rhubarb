/* stml_macros.c - Expansio fragmentorum parametrizatorum (v1)
 *
 * Ambulatio una sinistra-dextra super documentum: definitiones
 * (<#id>) colliguntur ordine documenti et ex emissione DEMITTUNTUR
 * (arbor expansa = visio CONTENTI); vocationes (<<#id args>>)
 * corporibus clonatis impletisque substituuntur; cetera verbatim
 * clonantur. Clonatio: nodi recentes in piscina vocantis
 * (originalis immutabilis - lectio simulationis mutationum I);
 * chordae internatae per punctatorem communicantur (immutabiles).
 *
 * Spec: project-specs/stml-macros-spec.md. Planum:
 * stml-macros-plan.md (T2: sceletum - documentum sine macris
 * clonatur, tabula vacua).
 */

#include "stml_macros.h"
#include "chorda_aedificator.h"
#include "tabula_dispersa.h"

/* Loculus declaratus: titulus (sine '?') + optionalis ('p="@p?"',
 * par. 6.2). Optionalis absens licite manet: NON_IMPLETUS eum
 * praeterit, bracchia nihil COMMUTATIONIS eum vident; referentia
 * extra bracchium praesentiam statuens = LOCULUS_NON_ANGUSTATUS
 * (angustatio fluxus, collectione iudicata). */
nomen structura {
    chorda* titulus;     /* internatum */
       b32  optionalis;
} StmlMacroLoculus;

/* Definitio collecta: id internatum -> nodus definitionis.
 * 'praeterita' = ambulatio expansionis eam iam demisit - vocationes
 * eam vident (strata ordine documenti: vocatio ante definitionem =
 * FRAGMENTUM_POSTERIUS, non IGNOTUM). Xar cum scansione lineari -
 * definitiones per documentum paucae. 'loculi' = nomina declarata
 * in tago aperienti (attr valor '@nomen'; '@.' recusatum - formae
 * sparsae reservatae). */
nomen structura {
        chorda* id;          /* internatum */
     StmlNodus* definitio;
           Xar* loculi;      /* StmlMacroLoculus */
           i32  ordo;        /* index collectionis = ordo documenti */
           b32  praeterita;
} StmlMacroDefinitio;

/* Argumentum vocationis - UNA tabula ambabus formis (par. 6.1:
 * aequivalentia in tabula machinae vivit, corpus formam numquam
 * discernit): inscripta ('p="123"' ex interiore transclusionis)
 * et bloci ('<@p=>...</>' elementa statim sequentia). Scalaris:
 * valor non-NIHIL, arbores NIHIL. Subarboreus: valor NIHIL,
 * arbores = silva EXPANSA (contextu vocantis; splices clonant -
 * fons immutabilis manet, instantiatio quaque sede). */
nomen structura {
    chorda* titulus;  /* internatum */
    chorda* valor;    /* internatum; NIHIL si subarboreus */
       Xar* arbores;  /* StmlNodus* expansi; NIHIL si scalaris */
} StmlMacroArgumentum;

nomen structura {
                 Piscina* piscina;
     InternamentumChorda* intern;
                     Xar* definitiones;  /* StmlMacroDefinitio */
    StmlExpansioResultus* resultus;      /* campi vitii hic ponuntur */

    /* EXEMPLARIA (gradus II) - omnia pigre creata: documentum sine
     * exemplaribus nihil solvit */
                     Xar* relationes;     /* StmlExemplarRelatio */
                     Xar* transparentia;  /* chorda* (tagi internati) */
    /* copia parva contigua (budget B1 B6): _est_perspicuum per
     * omnem nodum bis vocatur - punctatores sine xar_obtinere
     * conferuntur; numerus > XVI -> transparentia (xar) ipsa */
                   chorda* transparentia_vector[XVI];
                      i32  transparentia_numerus;
    /* Caecitas attributorum (TRANSPARENTIA attributa= - decretum
     * 2026-08-31): attributa formae his titulis constricta non
     * sunt. Necessarium ponti SINE: nodi capti provenientiam
     * ferunt (b/linea/columna/f) quae littera congruentiae fieret
     * - 'identificator AD byte suum' quem usus numquam satisfacit. */
                     Xar* transparentia_attributa;  /* chorda* */
    /* Aliasa contenti '<#id>' (pigre ex radice expansa lecta):
     * congruentia per repraesentationem videt - communicatio
     * lexematum (bracchia ambigua, strata) contentum non mutat. */
          TabulaDispersa* aliasa;
                     b32  aliasa_constructa;
    /* Vestigatio INDAGO (decretum 2026-08-31): documento
     * '<INDAGO/>' ferente mandatum consumptum quodque commentum
     * fabulae in sede sua relinquit. scriptor = mandati summi
     * currentis (NIHIL extra); interiora in eundem appendunt. */
                     b32  indago;
       ChordaAedificator* indago_scriptor;
    /* Radix arboris expansae SUB CONSTRUCTIONE - nodus primus
     * creatus. Ambulatio ordine documenti aedificat, ergo arbor
     * partialis == 'contentum SUPRA' exacte: scopus exemplaris
     * defaltus, lex stratorum gratis (spec par. 2.1/par. 3). */
              StmlNodus* radix_expansa;
    /* Altitudo PORTATIONIS (>0 = intra instantiationem nexus
     * catenae): exemplaria INERTA dum portantur - EXEMPLAR/PER/
     * TRANSPARENTIA/CATENA producta ut datum emittuntur, numquam
     * consumpta nec vitium XIII (refinamentum portationis-contra-
     * applicationem, ratificatio 2026-08-31). */
                                        i32 applicatio;
    /* quaesitio OMNES (incrementum XXI b, 2026-09-08): lavacrum
     * ordinum radicis quaesitionis currentis - completio quaeque
     * ordo suus, quaesitio pergit; NIHIL extra quaesitionem */
                    Xar* omnes_congruentiae;
              StmlNodus* omnes_radix;
                    b32  omnes_defectus;
} StmlMacroContextus;

/* Ligamen unum congruentiae laxae: gradus I (nodus) aut II (valor).
 * (Gradus III - silva - capturis quantificatis reservatus.) */
nomen structura {
        chorda* titulus;  /* sine '$', internatum */
     StmlNodus* nodus;    /* NIHIL si valor */
        chorda* valor;    /* NIHIL si nodus */
} StmlExemplarLigamen;

/* Congruentia una: radix + ligamina eius (spec par. 1.2) */
nomen structura {
     StmlNodus* radix;
           Xar* ligamina;  /* StmlExemplarLigamen */
} StmlExemplarCongruentia;

/* Relatio nominata: quod output= ligat, quod de=/congruentia=
 * consumit. Adsignatio unica ordine documenti (strata). */
nomen structura {
        chorda* titulus;       /* '$nomen' internatum, sigillo */
           Xar* congruentiae;  /* StmlExemplarCongruentia */
     StmlNodus* origo;         /* EXEMPLAR originalis (linea vitii) */
           b32  consumpta;
} StmlExemplarRelatio;

interior vacuum
_vitium_ponere (
    StmlMacroContextus* ctx,
    StmlExpansioVitium  vitium,
             StmlNodus* nodus,
                chorda* fragmentum,
                chorda* loculus)
{
    /* primum vincit */
    si (ctx->resultus->vitium != STML_EXPANSIO_BENE)
    {
        redde;
    }
    ctx->resultus->vitium  = vitium;
    ctx->resultus->linea   = nodus != NIHIL ? nodus->linea : ZEPHYRUM;
    si (fragmentum != NIHIL)
    {
        ctx->resultus->fragmentum = *fragmentum;
    }
    si (loculus != NIHIL)
    {
        ctx->resultus->loculus = *loculus;
    }
}

/* Estne nodus definitio TEMPLI? Spatium templi sigillo '@' ducenti
 * signatur ('<#@f>'); fragmenta sine '@' (anonyma aut nominata,
 * e.g. '<#lex1>' arboris) fragmenta CONTENTI sunt - transclusio
 * eorum ALIAS est (identitas rei consumentis), non instantiatio,
 * ergo machina ea numquam tangit. Decretum 2026-08-26:
 * transclusio = alias, templum = instantiatio. */
interior b32
_est_definitio (
    constans StmlNodus* nodus)
{
    redde    nodus->genus == STML_NODUS_ELEMENTUM
          && nodus->fragmentum
          && nodus->fragmentum_id != NIHIL
          && nodus->fragmentum_id->mensura > I
          && nodus->fragmentum_id->datum[ZEPHYRUM] == (i8)'@';
}

interior StmlMacroDefinitio*
_definitionem_invenire (
    StmlMacroContextus* ctx,
                chorda* id)
{
    i32 i;
    i32 num;

    num = xar_numerus(ctx->definitiones);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlMacroDefinitio* def;

        def = (StmlMacroDefinitio*)xar_obtinere(ctx->definitiones, i);
        /* punctatores internati: aequalitas contenti = aequalitas
         * punctatoris */
        si (def != NIHIL && def->id == id)
        {
            redde def;
        }
    }
    redde NIHIL;
}

/* Nomen loculi: [A-Za-z0-9_.-]+. '.' INCLUSUM consulto: formae
 * sparsae reservatae ('&@...liberi;') ut nomina ordinaria
 * scanduntur, numquam declarari possunt ('@.' recusatum infra),
 * ergo LOCULUS_IGNOTUS clamant - reservatio clara, non tacita. */
interior b32
_character_nominis (
    i8 c)
{
    redde    (c >= (i8)'a' && c <= (i8)'z')
          || (c >= (i8)'A' && c <= (i8)'Z')
          || (c >= (i8)'0' && c <= (i8)'9')
          || c == (i8)'_'
          || c == (i8)'-'
          || c == (i8)'.';
}

/* Extensionem '&@nomen;' proximam invenire. Formae imperfectae
 * (sine ';', nomen vacuum) litterae manent - regula entis ignoti.
 * GRAMMATICA UNA collectionis et impletionis: quod collectio
 * iudicat, impletio substituit - numquam divergant. */
interior b32
_loculum_invenire (
    constans chorda* textus,
                i32  ab,
                i32* initium,
                i32* post,
             chorda* titulus)
{
    i32 i;

    i = ab;
    dum (i + II < textus->mensura)
    {
        si (   textus->datum[i]     == (i8)'&'
            && textus->datum[i + I] == (i8)'@')
        {
            i32 n;

            n = i + II;
            dum (   n < textus->mensura
                 && _character_nominis(textus->datum[n]))
            {
                n++;
            }
            /* suffixum crudum '!' (proiectio octetorum, md-arbor-
             * spec par. 6.1): pars tituli, ultimum ante ';' solum -
             * '&@n!x;' littera manet (forma imperfecta) */
            si (   n > i + II
                && n < textus->mensura
                && textus->datum[n] == (i8)'!')
            {
                n++;
            }
            si (   n > i + II
                && n < textus->mensura
                && textus->datum[n] == (i8)';')
            {
                *initium          = i;
                *post             = n + I;
                titulus->datum    = textus->datum + i + II;
                titulus->mensura  = n - (i + II);
                redde VERUM;
            }
        }
        i++;
    }
    redde FALSUM;
}

/* Proiectionem legere: titulus '&@radix.segmentum.segmentum!;'
 * (interior inter '&@' et ';', ut _loculum_invenire reddit) in
 * radicem (nomen loculi declarati), viam (segmenta post radicem,
 * vacua = referentia simplex) et signum crudum ('!' caudale)
 * scindere. Forma mala = FALSUM: segmentum vacuum ('a..b', '.b',
 * 'a.') - formae sparsae '&@...x;' hic cadunt et mortuae manent,
 * clare (collectio PROIECTIO_MALFORMATA clamat). Grammatica UNA
 * collectionis et impletionis. */
interior b32
_proiectionem_legere (
    constans chorda* titulus,
             chorda* radix,
             chorda* via,
                b32* crudum)
{
    i32 mensura;
    i32 i;
    i32 punctum;
    b32 punctum_inventum;

    mensura = titulus->mensura;
    *crudum = FALSUM;
    si (   mensura > ZEPHYRUM
        && titulus->datum[mensura - I] == (i8)'!')
    {
        *crudum = VERUM;
        mensura--;
    }
    si (mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    punctum           = ZEPHYRUM;
    punctum_inventum  = FALSUM;
    per (i = ZEPHYRUM; i < mensura; i++)
    {
        si (titulus->datum[i] == (i8)'.')
        {
            si (   i                     == ZEPHYRUM
                || i                     == mensura - I
                || titulus->datum[i - I] == (i8)'.')
            {
                redde FALSUM;
            }
            si (!punctum_inventum)
            {
                punctum           = i;
                punctum_inventum  = VERUM;
            }
        }
    }
    radix->datum = titulus->datum;
    si (!punctum_inventum)
    {
        radix->mensura  = mensura;
        via->datum      = titulus->datum + mensura;
        via->mensura    = ZEPHYRUM;
    }
    alioquin
    {
        radix->mensura  = punctum;
        via->datum      = titulus->datum + punctum + I;
        via->mensura    = mensura - punctum - I;
    }
    redde VERUM;
}

interior StmlMacroLoculus*
_loculus_declaratus (
    StmlMacroDefinitio* def,
                chorda* titulus)  /* internatum */
{
    i32 i;
    i32 num;

    num = xar_numerus(def->loculi);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlMacroLoculus* loc;

        loc = (StmlMacroLoculus*)xar_obtinere(def->loculi, i);
        si (loc != NIHIL && loc->titulus == titulus)
        {
            redde loc;
        }
    }
    redde NIHIL;
}

/* Estne loculus in acervo angustationum? (bracchia est/non-nihil
 * COMMUTATIONIS praesentiam statuentia eum inseruerunt) */
interior b32
_in_angustatis (
       Xar* angustati,
    chorda* titulus)  /* internatum */
{
    i32 i;
    i32 num;

    num = xar_numerus(angustati);
    per (i = ZEPHYRUM; i < num; i++)
    {
        chorda** cella;

        cella = (chorda**)xar_obtinere(angustati, i);
        si (cella != NIHIL && *cella == titulus)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Declarationes loculorum ex tago aperienti definitionis: attributa
 * quorum valor '@nomen' est ('@' solum aut '@.' = attributum
 * ordinarium, non declaratio). */
interior b32
_loculos_declaratos_legere (
             StmlNodus* nodus,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx)
{
    i32 i;
    i32 num;

    si (nodus->attributa == NIHIL)
    {
        redde VERUM;
    }
    num = xar_numerus(nodus->attributa);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlAttributum* attr;

        attr = (StmlAttributum*)xar_obtinere(nodus->attributa, i);
        si (   attr                         != NIHIL
            && attr->valor                  != NIHIL
            && attr->valor->mensura > I
            && attr->valor->datum[ZEPHYRUM] == (i8)'@'
            && attr->valor->datum[I]        != (i8)'.')
        {
                      chorda  titulus;
            StmlMacroLoculus* loc;
                         b32  optionalis;
                         i32  j;

            titulus.datum    = attr->valor->datum + I;
            titulus.mensura  = attr->valor->mensura - I;
            optionalis       = FALSUM;
            /* declaratio optionalis 'p="@p?"' (par. 6.2): '?'
             * caudalis pars declarationis est, non nominis */
            si (   titulus.mensura > I
                && titulus.datum[titulus.mensura - I] == (i8)'?')
            {
                optionalis       = VERUM;
                titulus.mensura  -= I;
            }
            /* nomen loculi sine '.' et '!' (proiectiones, par. 6.1
             * md): declaratio 'p="@a.b"' loculum 'a.b' olim tacite
             * faciebat - nunc clare recusata */
            per (j = ZEPHYRUM; j < titulus.mensura; j++)
            {
                si (   titulus.datum[j] == (i8)'.'
                    || titulus.datum[j] == (i8)'!')
                {
                    _vitium_ponere(ctx,
                                   STML_EXPANSIO_PROIECTIO_MALFORMATA,
                                   nodus, def->id,
                                   chorda_internare(ctx->intern,
                                                    titulus));
                    redde FALSUM;
                }
            }
            loc = (StmlMacroLoculus*)xar_addere(def->loculi);
            si (loc != NIHIL)
            {
                loc->titulus     = chorda_internare(ctx->intern,
                                                    titulus);
                loc->optionalis  = optionalis;
            }
        }
    }
    redde VERUM;
}

/* Referentiam UNAM (titulus inter '&@' et ';', proiectio licita)
 * contra loculos declaratos iudicare: forma (XXVI), radix declarata
 * (LOCULUS_IGNOTUS radicem nominat), angustatio optionalis
 * (NON_ANGUSTATUS). Communis textui, attributis, et 'de="@…"' PER
 * super silvam (par. 6.3 md). */
interior b32
_referentiam_perscrutari (
       constans chorda* titulus,
             StmlNodus* nodus,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati)
{
              chorda  radix;
              chorda  via;
                 b32  crudum;
              chorda* radix_internata;
    StmlMacroLoculus* loc;

    si (!_proiectionem_legere(titulus, &radix, &via, &crudum))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_PROIECTIO_MALFORMATA,
                       nodus, def->id,
                       chorda_internare(ctx->intern, *titulus));
        redde FALSUM;
    }
    radix_internata  = chorda_internare(ctx->intern, radix);
    loc              = _loculus_declaratus(def, radix_internata);
    si (loc == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_LOCULUS_IGNOTUS,
                       nodus, def->id, radix_internata);
        redde FALSUM;
    }
    si (   loc->optionalis
        && !_in_angustatis(angustati, loc->titulus))
    {
        _vitium_ponere(ctx,
                       STML_EXPANSIO_LOCULUS_NON_ANGUSTATUS,
                       nodus, def->id, radix_internata);
        redde FALSUM;
    }
    redde VERUM;
}

/* Chordam contra loculos declaratos perscrutari (collectione:
 * referentia non declarata = LOCULUS_IGNOTUS in loco definitionis,
 * ante vocationem ullam; referentia loculi OPTIONALIS extra
 * bracchium praesentiam statuens = LOCULUS_NON_ANGUSTATUS -
 * angustatio fluxus, par. 6.2). */
interior b32
_chordam_perscrutari (
       constans chorda* textus,
             StmlNodus* nodus,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati)
{
    chorda titulus;
       i32 ab;
       i32 initium;
       i32 post;

    ab = ZEPHYRUM;
    dum (_loculum_invenire(textus, ab, &initium, &post, &titulus))
    {
        si (!_referentiam_perscrutari(&titulus, nodus, def, ctx,
                                      angustati))
        {
            redde FALSUM;
        }
        ab = post;
    }
    redde VERUM;
}

interior b32
_est_titulo (
    constans StmlNodus* nodus,
    constans character* titulus)
{
    redde    nodus->genus == STML_NODUS_ELEMENTUM
          && nodus->titulus != NIHIL
          && chorda_aequalis_literis(*nodus->titulus, titulus);
}

/* Estne '&@x;' TOTUS textus? (referentia una, ab initio ad finem)
 * Titulus internatus redditur; NIHIL si non totus-ref. */
interior chorda*
_referentia_tota (
    StmlMacroContextus* ctx,
       constans chorda* textus)
{
    chorda titulus;
       i32 initium;
       i32 post;

    si (   _loculum_invenire(textus, ZEPHYRUM, &initium, &post,
                             &titulus)
        && initium == ZEPHYRUM
        && post    == textus->mensura)
    {
        redde chorda_internare(ctx->intern, titulus);
    }
    redde NIHIL;
}

interior b32
_corpus_perscrutari (
             StmlNodus* nodus,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati);

interior b32
_liberum_perscrutari (
             StmlNodus* liberum,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati);

/* Bracchium exemplare COMMUTATIONIS (par. 6.4 md): '<CASUS><EST>
 * <EXEMPLAR>forma</EXEMPLAR></EST>bracchium</CASUS>'. Reddit
 * ZEPHYRUM = sine EST; I = bene formatum (est_exitus, forma_exitus
 * impleti); II = malformatum (EST plures, EST non EXEMPLAR unum,
 * EXEMPLAR cum attributis - relationes in plano impletionis nullae -
 * aut corpus non elementum unum). */
interior i32
_bracchii_est_forma (
     StmlNodus*  bracchium,
     StmlNodus** est_exitus,
     StmlNodus** forma_exitus)
{
    StmlNodus* est;
    StmlNodus* exemplar;
    StmlNodus* forma;
          i32  i;
          i32  num;

    *est_exitus    = NIHIL;
    *forma_exitus  = NIHIL;
    est            = NIHIL;
    num = bracchium->liberi != NIHIL
        ? xar_numerus(bracchium->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(bracchium->liberi, i);

        si (l != NIHIL && _est_titulo(l, "EST"))
        {
            si (est != NIHIL)
            {
                redde II;
            }
            est = l;
        }
    }
    si (est == NIHIL)
    {
        redde ZEPHYRUM;
    }
    exemplar = NIHIL;
    num = est->liberi != NIHIL ? xar_numerus(est->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(est->liberi, i);

        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (exemplar != NIHIL || !_est_titulo(l, "EXEMPLAR"))
        {
            redde II;
        }
        exemplar = l;
    }
    si (   exemplar == NIHIL
        || (   exemplar->attributa != NIHIL
            && xar_numerus(exemplar->attributa) > ZEPHYRUM))
    {
        redde II;
    }
    forma = NIHIL;
    num = exemplar->liberi != NIHIL
        ? xar_numerus(exemplar->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(exemplar->liberi, i);

        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (forma != NIHIL || l->genus != STML_NODUS_ELEMENTUM)
        {
            redde II;
        }
        forma = l;
    }
    si (forma == NIHIL)
    {
        redde II;
    }
    *est_exitus    = est;
    *forma_exitus  = forma;
    redde I;
}

/* Nomina capturarum formae statice colligere ('$x' attributum nudum =
 * captura nodi, valor '$x' = valoris, textus '$x' = textus - formae
 * eaedem quas _laxa_congruere ligat): bracchium eas ut loculos
 * temporarios videt. Iteratio nominis (regula V) bis appenditur -
 * innoxium. */
interior b32
_capturas_formae_colligere (
    StmlMacroContextus* ctx,
             StmlNodus* forma,
                   Xar* nomina)  /* chorda* */
{
    i32 i;
    i32 num;

    si (forma->genus == STML_NODUS_TEXTUS)
    {
        si (   forma->valor                  != NIHIL
            && forma->valor->mensura > I
            && forma->valor->datum[ZEPHYRUM] == (i8)'$')
        {
            chorda   pars;
            chorda** cella;

            pars.datum    = forma->valor->datum + I;
            pars.mensura  = forma->valor->mensura - I;
            cella         = (chorda**)xar_addere(nomina);
            si (cella == NIHIL)
            {
                redde FALSUM;
            }
            *cella = chorda_internare(ctx->intern, pars);
        }
        redde VERUM;
    }
    si (forma->genus != STML_NODUS_ELEMENTUM)
    {
        redde VERUM;
    }
    num = forma->attributa
        != NIHIL ? xar_numerus(forma->attributa) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlAttributum* fa =
            (StmlAttributum*)xar_obtinere(forma->attributa, i);
        chorda   pars;
        chorda** cella;

        si (fa == NIHIL || fa->titulus == NIHIL)
        {
            perge;
        }
        si (   fa->titulus->mensura > I
            && fa->titulus->datum[ZEPHYRUM] == (i8)'$')
        {
            pars.datum    = fa->titulus->datum + I;
            pars.mensura  = fa->titulus->mensura - I;
        }
        alioquin si (   fa->valor                  != NIHIL
                     && fa->valor->mensura > I
                     && fa->valor->datum[ZEPHYRUM] == (i8)'$')
        {
            pars.datum    = fa->valor->datum + I;
            pars.mensura  = fa->valor->mensura - I;
        }
        alioquin
        {
            perge;
        }
        cella = (chorda**)xar_addere(nomina);
        si (cella == NIHIL)
        {
            redde FALSUM;
        }
        *cella = chorda_internare(ctx->intern, pars);
    }
    num = forma->liberi
        != NIHIL ? xar_numerus(forma->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(forma->liberi, i);

        si (l != NIHIL && !_capturas_formae_colligere(ctx, l, nomina))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* Estne PER super silvam argumenti? ('de="@n.via"' - '@' ducens;
 * 'de="$rel"' relatio documenti manet). de_exitus = titulus post '@'
 * (forma referentiae sine '&@'/';'). */
interior b32
_per_silvae_est (
    StmlNodus* nodus,
       chorda* de_exitus)
{
    chorda* de;

    de = stml_attributum_capere(nodus, "de");
    si (   de                  == NIHIL
        || de->mensura < II
        || de->datum[ZEPHYRUM] != (i8)'@')
    {
        redde FALSUM;
    }
    de_exitus->datum    = de->datum + I;
    de_exitus->mensura  = de->mensura - I;
    redde VERUM;
}

/* Liberi non-commenta numerare (corpus PER praesens?) */
interior i32
_liberi_contenti_numerus (
    constans StmlNodus* nodus)
{
    i32 i;
    i32 num;
    i32 numerus;

    numerus = ZEPHYRUM;
    num = nodus->liberi
        != NIHIL ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(nodus->liberi, i);

        si (l != NIHIL && l->genus != STML_NODUS_COMMENTUM)
        {
            numerus++;
        }
    }
    redde numerus;
}

/* PER super silvam perscrutari (collectione, par. 6.3 md): de = referentia
 * proiectionis (radix declarata, angustatio, forma; '!' vetitum - fons
 * silva est, non octeti); forma UNA ex duabus: voca="#@f" sine corpore,
 * aut ut="e" cum corpore; ut nomen NOVUM (loculum declaratum obumbrans =
 * XIII); corpus cum loculo ordinis 'e' temporario declarato scanditur
 * (referentia extra corpus = LOCULUS_IGNOTUS: ordo localis est). */
interior b32
_per_silvae_perscrutari (
             StmlNodus* nodus,
                chorda  de_titulus,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati)
{
    chorda* voca;
    chorda* ut;
       i32  contenti;

    si (   de_titulus.mensura > ZEPHYRUM
        && de_titulus.datum[de_titulus.mensura - I] == (i8)'!')
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM, nodus,
                       def->id, chorda_internare(ctx->intern,
                       de_titulus));
        redde FALSUM;
    }
    si (!_referentiam_perscrutari(&de_titulus, nodus, def, ctx,
                                  angustati))
    {
        redde FALSUM;
    }
    voca      = stml_attributum_capere(nodus, "voca");
    ut        = stml_attributum_capere(nodus, "ut");
    contenti  = _liberi_contenti_numerus(nodus);
    si (   (voca != NIHIL)                              == (ut != NIHIL)
        || (voca != NIHIL && contenti > ZEPHYRUM)
        || (ut != NIHIL && contenti == ZEPHYRUM)
        || stml_attributum_capere(nodus, "congruentia") != NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM, nodus,
                       def->id, NIHIL);
        redde FALSUM;
    }
    si (voca != NIHIL)
    {
        redde VERUM;  /* templum impletione resolvitur (tectum) */
    }
    {
        StmlMacroLoculus* loc;
                  chorda* ut_internatum;
                     b32  bene;

        ut_internatum = chorda_internare(ctx->intern, *ut);
        si (   ut_internatum                           == NIHIL
            || _loculus_declaratus(def, ut_internatum) != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                           nodus, def->id, ut_internatum);
            redde FALSUM;
        }
        loc = (StmlMacroLoculus*)xar_addere(def->loculi);
        si (loc == NIHIL)
        {
            redde FALSUM;
        }
        loc->titulus = ut_internatum;
        loc->optionalis = FALSUM;
        bene = _corpus_perscrutari(nodus, def, ctx, angustati);
        xar_removere_ultimum(def->loculi);
        redde bene;
    }
}

/* COMMUTATIONEM perscrutari (par. 6.2, collectione - planum
 * statice iudicabile): de totus-ref '&@x;' declaratus (referentia
 * SCRUTANS - ab angustatione exempta, praesente et absente
 * legalis); liberi CASUS + ORDINARIUS ultimus ad summum unus;
 * casus attributum unum ex est/nihil/non-nihil, cetera ignota =
 * malformatio; est sine referentiis (LINEA: litterae, numquam
 * praedicata computata). Bracchia est/non-nihil praesentiam
 * STATUUNT - loculus de in acervum angustationum intra ea;
 * nihil et ORDINARIUS non (ORDINARIUS et praesente et absente
 * exsequitur). */
interior b32
_commutationem_perscrutari (
             StmlNodus* com,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati)
{
              chorda* de;
              chorda* referentia;
              chorda  radix;
              chorda  via;
                 b32  crudum;
    StmlMacroLoculus* loc;
                 i32  i;
                 i32  num;
                 b32  post_ordinarium;

    de = stml_attributum_capere(com, "de");
    si (de == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                       com, def->id, NIHIL);
        redde FALSUM;
    }
    referentia = _referentia_tota(ctx, de);
    si (referentia == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                       com, def->id, NIHIL);
        redde FALSUM;
    }
    /* scrutans = proiectio licita ('de="&@n.gradus;"', par. 6.1
     * md): radix declarata, via impletione */
    si (!_proiectionem_legere(referentia, &radix, &via, &crudum))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_PROIECTIO_MALFORMATA, com,
                       def->id, referentia);
        redde FALSUM;
    }
    loc = _loculus_declaratus(def,
                              chorda_internare(ctx->intern, radix));
    si (loc == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_LOCULUS_IGNOTUS, com,
                       def->id,
                       chorda_internare(ctx->intern, radix));
        redde FALSUM;
    }

    num             = com->liberi != NIHIL
        ? xar_numerus(com->liberi) : ZEPHYRUM;
    post_ordinarium = FALSUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* bracchium;

        bracchium = *(StmlNodus**)xar_obtinere(com->liberi, i);
        si (   bracchium        == NIHIL
            || bracchium->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (post_ordinarium)
        {
            /* ORDINARIUS ultimus (decretum) */
            _vitium_ponere(ctx,
                           STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                           bracchium, def->id, NIHIL);
            redde FALSUM;
        }
        si (_est_titulo(bracchium, "ORDINARIUS"))
        {
            post_ordinarium = VERUM;
            si (!_corpus_perscrutari(bracchium, def, ctx,
                                     angustati))
            {
                redde FALSUM;
            }
            perge;
        }
        si (_est_titulo(bracchium, "CASUS"))
        {
            chorda* est;
            chorda* tag;
               b32  habet_nihil;
               b32  habet_non_nihil;
               i32  formae;
               i32  est_forma;
         StmlNodus* est_nodus;
         StmlNodus* forma;

            est              = stml_attributum_capere(bracchium,
                                                      "est");
            tag              = stml_attributum_capere(bracchium,
                                                      "tag");
            habet_nihil      = stml_attributum_capere(bracchium,
                                   "nihil") != NIHIL;
            habet_non_nihil  = stml_attributum_capere(bracchium,
                                   "non-nihil") != NIHIL;
            est_forma        = _bracchii_est_forma(bracchium,
                                                   &est_nodus, &forma);
            formae = (i32)(  (est != NIHIL ? I : ZEPHYRUM)
                   + (tag != NIHIL ? I : ZEPHYRUM)
                   + (habet_nihil ? I : ZEPHYRUM)
                   + (habet_non_nihil ? I : ZEPHYRUM)
                   + (est_forma != ZEPHYRUM ? I : ZEPHYRUM));
            si (formae != I || est_forma == II)
            {
                _vitium_ponere(ctx,
                               STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                               bracchium, def->id, NIHIL);
                redde FALSUM;
            }
            si (est != NIHIL || tag != NIHIL)
            {
                chorda titulus_ref;
                   i32 initium;
                   i32 post;

                /* LINEA: est/tag litterae sunt - referentia intra
                 * eas praedicatum computatum esset */
                si (_loculum_invenire(est != NIHIL ? est : tag,
                                      ZEPHYRUM, &initium, &post,
                                      &titulus_ref))
                {
                    _vitium_ponere(ctx,
                        STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                        bracchium, def->id, NIHIL);
                    redde FALSUM;
                }
            }
            si (est_forma == I)
            {
                /* bracchium exemplare (par. 6.4 md): forma contra
                 * loculos declaratos SINE capturis (exemplar
                 * parametrizatum '&@k;' licitum), deinde capturae
                 * ut loculi temporarii (declaratum iterans =
                 * malformatum), praesentia statuta, bracchium
                 * (liberi praeter EST) scanditur */
                   Xar*  nomina;
                   i32   j;
                   i32   num_nominum;
                   i32   num_lib;
                   b32   bene;
                chorda** cella;

                si (!_liberum_perscrutari(est_nodus, def, ctx,
                                          angustati))
                {
                    redde FALSUM;
                }
                nomina = xar_creare(ctx->piscina, magnitudo(chorda*));
                si (   nomina == NIHIL
                    || !_capturas_formae_colligere(ctx, forma, nomina))
                {
                    redde FALSUM;
                }
                num_nominum = xar_numerus(nomina);
                per (j = ZEPHYRUM; j < num_nominum; j++)
                {
                    chorda* nomen_capturae =
                        *(chorda**)xar_obtinere(nomina, j);
                    StmlMacroLoculus* temp;

                    si (   nomen_capturae == NIHIL
                        || _loculus_declaratus(def, nomen_capturae)
                               != NIHIL)
                    {
                        _vitium_ponere(ctx,
                            STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                            bracchium, def->id, nomen_capturae);
                        redde FALSUM;
                    }
                    temp = (StmlMacroLoculus*)xar_addere(def->loculi);
                    si (temp == NIHIL)
                    {
                        redde FALSUM;
                    }
                    temp->titulus     = nomen_capturae;
                    temp->optionalis  = FALSUM;
                }
                cella = (chorda**)xar_addere(angustati);
                si (cella == NIHIL)
                {
                    redde FALSUM;
                }
                *cella  = loc->titulus;
                bene    = VERUM;
                num_lib = bracchium->liberi != NIHIL
                    ? xar_numerus(bracchium->liberi) : ZEPHYRUM;
                per (j = ZEPHYRUM; bene && j < num_lib; j++)
                {
                    StmlNodus* l =
                        *(StmlNodus**)xar_obtinere(bracchium->liberi,
                        j);

                    si (l != NIHIL && l != est_nodus)
                    {
                        bene = _liberum_perscrutari(l, def, ctx,
                                                    angustati);
                    }
                }
                xar_removere_ultimum(angustati);
                per (j = ZEPHYRUM; j < num_nominum; j++)
                {
                    xar_removere_ultimum(def->loculi);
                }
                si (!bene)
                {
                    redde FALSUM;
                }
                perge;
            }
            si (est != NIHIL || tag != NIHIL || habet_non_nihil)
            {
                 chorda** cella;
                    b32   bene;

                cella = (chorda**)xar_addere(angustati);
                si (cella == NIHIL)
                {
                    redde FALSUM;
                }
                *cella = loc->titulus;
                bene   = _corpus_perscrutari(bracchium, def, ctx,
                                             angustati);
                xar_removere_ultimum(angustati);
                si (!bene)
                {
                    redde FALSUM;
                }
            }
            alioquin
            {
                si (!_corpus_perscrutari(bracchium, def, ctx,
                                         angustati))
                {
                    redde FALSUM;
                }
            }
            perge;
        }
        _vitium_ponere(ctx, STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                       bracchium, def->id, NIHIL);
        redde FALSUM;
    }
    redde VERUM;
}

/* Corpus definitionis perscrutari: valores textus et attributorum
 * recursive (attributa tagi definitionis IPSIUS non - ea
 * declarationes sunt). 'angustati' = acervus loculorum quorum
 * praesentia in loco currenti statuta est (par. 6.2). */
interior b32
_corpus_perscrutari (
             StmlNodus* nodus,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati)
{
    i32 i;
    i32 num;

    si (nodus->liberi == NIHIL)
    {
        redde VERUM;
    }
    num = xar_numerus(nodus->liberi);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* liberum;

        liberum = *(StmlNodus**)xar_obtinere(nodus->liberi, i);
        si (   liberum != NIHIL
            && !_liberum_perscrutari(liberum, def, ctx, angustati))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* Liberum UNUM corporis perscrutari (nodus ipse + subarbor eius):
 * definitio nidificata opaca; COMMUTATIO et PER super silvam per
 * iudices suos; textus/transclusio/attributa contra loculos; deinde
 * liberi. Ansa _corpus_perscrutari et bracchia exemplaria (liberi
 * praeter EST) hoc vocant. */
interior b32
_liberum_perscrutari (
             StmlNodus* liberum,
    StmlMacroDefinitio* def,
    StmlMacroContextus* ctx,
                   Xar* angustati)
{
    chorda de_titulus;
       i32 j;
       i32 num_attr;

    si (_est_definitio(liberum))
    {
        /* fragmentum nidificatum = materia definitionis citata,
         * OPACA: eius '&@' ad loculos SUOS futuros refert, non ad
         * nostros - nec scanditur nec substituitur (regula una
         * utrimque) */
        redde VERUM;
    }
    si (_est_titulo(liberum, "COMMUTATIO"))
    {
        /* attributa (de) et bracchia SEORSUM iudicata - de
         * referentia scrutans est, ab angustatione exempta */
        redde _commutationem_perscrutari(liberum, def, ctx,
                                         angustati);
    }
    si (   _est_titulo(liberum, "PER")
        && _per_silvae_est(liberum, &de_titulus))
    {
        /* PER super silvam argumenti (par. 6.3 md): de + forma +
         * corpus cum loculo ordinis temporario */
        redde _per_silvae_perscrutari(liberum, de_titulus, def, ctx,
                                      angustati);
    }
    si (   (   liberum->genus == STML_NODUS_TEXTUS
            || liberum->genus == STML_NODUS_TRANSCLUSIO)
        && liberum->valor != NIHIL
        && !_chordam_perscrutari(liberum->valor, liberum, def, ctx,
                                 angustati))
    {
        redde FALSUM;
    }
    si (liberum->attributa != NIHIL)
    {
        num_attr = xar_numerus(liberum->attributa);
        per (j = ZEPHYRUM; j < num_attr; j++)
        {
            StmlAttributum* attr;

            attr = (StmlAttributum*)xar_obtinere(liberum->attributa,
                                                 j);
            si (   attr        != NIHIL
                && attr->valor != NIHIL
                && !_chordam_perscrutari(attr->valor, liberum, def,
                                         ctx, angustati))
            {
                redde FALSUM;
            }
        }
    }
    redde _corpus_perscrutari(liberum, def, ctx, angustati);
}

/* Praetransitus: definitiones colligere ordine documenti (in
 * corpora definitionum NON descendit - fragmentum intra corpus
 * contentum est, non definitio). GEMINUM hic capitur (linea =
 * definitionis secundae). */
interior b32
_definitiones_colligere (
             StmlNodus* nodus,
    StmlMacroContextus* ctx)
{
    i32 i;
    i32 num;

    si (nodus == NIHIL)
    {
        redde VERUM;
    }
    si (_est_definitio(nodus))
    {
        StmlMacroDefinitio* prior;
        StmlMacroDefinitio* nova;

        prior = _definitionem_invenire(ctx, nodus->fragmentum_id);
        si (prior != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_FRAGMENTUM_GEMINUM,
                           nodus, nodus->fragmentum_id, NIHIL);
            redde FALSUM;
        }
        nova = (StmlMacroDefinitio*)xar_addere(ctx->definitiones);
        si (nova == NIHIL)
        {
            redde FALSUM;
        }
        nova->id          = nodus->fragmentum_id;
        nova->definitio   = nodus;
        nova->ordo        = xar_numerus(ctx->definitiones) - I;
        nova->praeterita  = FALSUM;
        nova->loculi      = xar_creare(ctx->piscina,
                                       magnitudo(StmlMacroLoculus));
        si (nova->loculi == NIHIL)
        {
            redde FALSUM;
        }
        si (!_loculos_declaratos_legere(nodus, nova, ctx))
        {
            redde FALSUM;
        }
        {
            Xar* angustati;

            angustati = xar_creare(ctx->piscina,
                                   magnitudo(chorda*));
            si (angustati == NIHIL)
            {
                redde FALSUM;
            }
            si (!_corpus_perscrutari(nodus, nova, ctx, angustati))
            {
                redde FALSUM;
            }
        }
        redde VERUM;  /* in corpus non descendere */
    }
    si (nodus->liberi != NIHIL)
    {
        num = xar_numerus(nodus->liberi);
        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlNodus* liberum;

            liberum = *(StmlNodus**)xar_obtinere(nodus->liberi, i);
            si (   liberum != NIHIL
                && !_definitiones_colligere(liberum, ctx))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* Estne transclusio vocatio templi? (valor incipit '#@' - spatium
 * templi solum; '<<#lex1>>' transclusio contenti manet, quam
 * consumens resolvit) */
interior b32
_est_vocatio (
    constans StmlNodus* nodus)
{
    redde    nodus->genus == STML_NODUS_TRANSCLUSIO
          && nodus->valor != NIHIL
          && nodus->valor->mensura > II
          && nodus->valor->datum[ZEPHYRUM] == (i8)'#'
          && nodus->valor->datum[I] == (i8)'@';
}

interior b32
_est_spatium_interius (
    i8 c)
{
    redde c == (i8)' ' || c == (i8)'\t' || c == (i8)'\n';
}

/* Estne nodus elementum argumenti? ('<@titulus=>' - par. 6.3;
 * statim post vocationem = argumentum VOCATIONIS, par. 6.1) */
interior b32
_est_argumentum_elementi (
    constans StmlNodus* nodus)
{
    redde    nodus->genus == STML_NODUS_ELEMENTUM
          && nodus->attributum_titulus != NIHIL;
}

/* Id vocationis ex interiore transclusionis: post '#' usque ad
 * spatium primum aut finem ('#f p="123"' -> 'f'). 'post' = index
 * in valore ubi argumenta incipiunt. 'valor' = interior EFFECTIVUS
 * (in impletionibus iam substitutus - transitio argumentorum). */
interior chorda*
_vocationis_id (
    StmlMacroContextus* ctx,
                chorda* valor,
                   i32* post)
{
    chorda id;
       i32 finis;

    id.datum    = valor->datum + I;
    id.mensura  = valor->mensura - I;
    finis       = ZEPHYRUM;
    dum (   finis < id.mensura
         && !_est_spatium_interius(id.datum[finis]))
    {
        finis++;
    }
    id.mensura  = finis;
    *post       = I + finis;
    redde chorda_internare(ctx->intern, id);
}

interior StmlMacroArgumentum*
_argumentum_invenire (
        Xar* argumenta,
     chorda* titulus);

/* Argumenta vocationis parsare: paria 'nomen="valor"' post id
 * (citationes ambae; valor sine citationibus usque ad spatium -
 * lenitas attributorum). Verbum nudum sine '=' = argumentum quod
 * loculum nullum nominat -> ARGUMENTUM_SUPERFLUUM (clarum, non
 * tacite praeteritum). */
interior b32
_argumenta_parsare (
    StmlMacroContextus* ctx,
             StmlNodus* vocatio,   /* pro linea vitii solum */
                chorda* valor,     /* interior effectivus */
                   i32  ab,
                   Xar* argumenta)
{
    constans chorda* textus;
                i32  i;

    textus  = valor;
    i       = ab;
    dum (VERUM)
    {
        chorda titulus;
        chorda valor;
           i32 initium;

        dum (   i < textus->mensura
             && _est_spatium_interius(textus->datum[i]))
        {
            i++;
        }
        si (i >= textus->mensura)
        {
            frange;
        }
        initium = i;
        dum (   i < textus->mensura
             && textus->datum[i] != (i8)'='
             && !_est_spatium_interius(textus->datum[i]))
        {
            i++;
        }
        titulus.datum    = textus->datum + initium;
        titulus.mensura  = i - initium;
        si (i >= textus->mensura || textus->datum[i] != (i8)'=')
        {
            _vitium_ponere(ctx,
                           STML_EXPANSIO_ARGUMENTUM_SUPERFLUUM,
                           vocatio, NIHIL,
                           chorda_internare(ctx->intern, titulus));
            redde FALSUM;
        }
        i++;  /* '=' */
        si (   i < textus->mensura
            && (   textus->datum[i] == (i8)'"'
                || textus->datum[i] == (i8)'\''))
        {
            i8 citatio;

            citatio  = textus->datum[i];
            i++;
            initium  = i;
            dum (i < textus->mensura && textus->datum[i] != citatio)
            {
                i++;
            }
            valor.datum    = textus->datum + initium;
            valor.mensura  = i - initium;
            si (i < textus->mensura)
            {
                i++;  /* citatio claudens */
            }
        }
        alioquin
        {
            initium = i;
            dum (   i < textus->mensura
                 && !_est_spatium_interius(textus->datum[i]))
            {
                i++;
            }
            valor.datum    = textus->datum + initium;
            valor.mensura  = i - initium;
        }
        {
            StmlMacroArgumentum* arg;
                         chorda* titulus_internatus;

            titulus_internatus = chorda_internare(ctx->intern,
                                                  titulus);
            si (_argumentum_invenire(argumenta, titulus_internatus)
                    != NIHIL)
            {
                _vitium_ponere(ctx,
                               STML_EXPANSIO_ARGUMENTUM_GEMINUM,
                               vocatio, NIHIL, titulus_internatus);
                redde FALSUM;
            }
            arg = (StmlMacroArgumentum*)xar_addere(argumenta);
            si (arg == NIHIL)
            {
                redde FALSUM;
            }
            arg->titulus  = titulus_internatus;
            arg->valor    = chorda_internare(ctx->intern, valor);
            arg->arbores  = NIHIL;
        }
    }
    redde VERUM;
}

interior StmlMacroArgumentum*
_argumentum_invenire (
        Xar* argumenta,
     chorda* titulus)  /* internatum */
{
    i32 i;
    i32 num;

    num = xar_numerus(argumenta);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlMacroArgumentum* arg;

        arg = (StmlMacroArgumentum*)xar_obtinere(argumenta, i);
        si (arg != NIHIL && arg->titulus == titulus)
        {
            redde arg;
        }
    }
    redde NIHIL;
}

/* Octeti silvae: textus (et, cum 'cruda_admissa', folia CRUDA
 * '<t!>…</t>' - contentum eorum textus est) concatenati ordine;
 * commenta invisibilia. Nodus alius = STRUCTURA: *arborea VERUM,
 * exitus NIHIL (vocans iudicat: silva aut vitium VII). Silva NIHIL
 * aut vacua = chorda vacua. FALSUM = memoria sola. */
interior b32
_silvam_ad_octetos (
    StmlMacroContextus*  ctx,
                   Xar*  silva,
                   b32   cruda_admissa,
                chorda** exitus,
                   b32*  arborea)
{
    ChordaAedificator* aed;
               chorda  octeti;
                  i32  i;
                  i32  num;

    *exitus   = NIHIL;
    *arborea  = FALSUM;
    aed       = chorda_aedificator_creare(ctx->piscina, LXIV);
    si (aed == NIHIL)
    {
        redde FALSUM;
    }
    num = silva != NIHIL ? xar_numerus(silva) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* n = *(StmlNodus**)xar_obtinere(silva, i);

        si (n == NIHIL || n->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (n->genus == STML_NODUS_TEXTUS)
        {
            si (n->valor != NIHIL)
            {
                chorda_aedificator_appendere_chorda(aed, *n->valor);
            }
            perge;
        }
                si (   cruda_admissa
                    && n->genus == STML_NODUS_ELEMENTUM
                    && !n->crudus
                    && (n->liberi == NIHIL
                    || xar_numerus(n->liberi) == ZEPHYRUM))
                {
            /* folium VACUUM (terminator materiae '<md-linea/>' intra
             * lexemata cruda, B3.1): octetos nullos fert - structura
             * non est. Octeti eius species implicat, non proiectio:
             * lacuna nominata (md html inlineum lineas duas tenens). */
            perge;
                }
        si (   cruda_admissa
            && n->genus == STML_NODUS_ELEMENTUM
            && n->crudus)
        {
            i32 j;
            i32 num_liberorum;

            num_liberorum = n->liberi != NIHIL
                ? xar_numerus(n->liberi) : ZEPHYRUM;
            per (j = ZEPHYRUM; j < num_liberorum; j++)
            {
                StmlNodus* t = *(StmlNodus**)xar_obtinere(n->liberi,
                                                          j);

                si (   t        != NIHIL
                    && t->genus == STML_NODUS_TEXTUS
                    && t->valor != NIHIL)
                {
                    chorda_aedificator_appendere_chorda(aed,
                                                        *t->valor);
                }
            }
            perge;
        }
        *arborea = VERUM;
        redde VERUM;
    }
    octeti = chorda_aedificator_finire(aed);
    si (octeti.mensura == ZEPHYRUM)
    {
        /* scalaris VACUUS (involucrum vacuum, par. 6.1 md): tabula
         * internamenti clavem vacuam non fert - chorda propria in
         * piscina, datum = buffer aedificatoris (non NIHIL) */
        chorda* vacua;

        vacua = (chorda*)piscina_allocare(ctx->piscina,
                                          magnitudo(chorda));
        si (vacua == NIHIL)
        {
            redde FALSUM;
        }
        *vacua   = octeti;
        *exitus  = vacua;
        redde VERUM;
    }
    *exitus = chorda_internare(ctx->intern, octeti);
    redde *exitus != NIHIL;
}

/* Elementum UNICUM silvae (titulus NIHIL = elementum quodvis; aliter
 * liberi eo titulo): I -> *exitus; ZEPHYRUM -> PROIECTIO_ABSENS;
 * plures -> PROIECTIO_AMBIGUA - loculus vitii = segmentum. */
interior b32
_elementum_unicum (
    StmlMacroContextus*  ctx,
                   Xar*  silva,
       constans chorda*  titulus,
                chorda   segmentum,
             StmlNodus*  nodus,
             StmlNodus** exitus)
{
    i32 i;
    i32 num;
    i32 numerus;

    *exitus  = NIHIL;
    numerus  = ZEPHYRUM;
    num      = silva != NIHIL ? xar_numerus(silva) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* n = *(StmlNodus**)xar_obtinere(silva, i);

        si (   n        != NIHIL
            && n->genus == STML_NODUS_ELEMENTUM
            && (   titulus == NIHIL
                || (   n->titulus != NIHIL
                    && chorda_aequalis(*n->titulus, *titulus))))
        {
            numerus++;
            *exitus = n;
        }
    }
    si (numerus == I)
    {
        redde VERUM;
    }
    _vitium_ponere(ctx,
                   numerus == ZEPHYRUM
                       ? STML_EXPANSIO_PROIECTIO_ABSENS
                       : STML_EXPANSIO_PROIECTIO_AMBIGUA,
                   nodus, NIHIL, chorda_internare(ctx->intern,
                   segmentum));
    redde FALSUM;
}

/* Proiectionem resolvere (md-arbor-spec par. 6.1, ratificatio
 * 2026-09-03): referentia '&@radix.via!;' contra tabulam
 * argumentorum. *praesens FALSUM = radix in tabula absens (loculus
 * optionalis non impletus - vocans ut olim agit). Aliter exitus
 * impletur: titulus = radix internata; valor (scalaris) AUT arbores
 * (silva, Xar COMMUNIS - splices clonant, fons immutabilis).
 * Referentia simplex sine '!' = argumentum ipsum. Via: quodque
 * segmentum involucrum LIBERUM radicis elementaris UNICAE silvae
 * currentis nominat; exitus = CONTENTUM involucri ultimi, numquam
 * involucrum ipsum (electio inter fratres eiusdem tituli exemplaris
 * est - de="@n" - numquam viae). Contentum: textus solus, vacuus
 * inclusus = scalaris; aliter silva. '!' = octeti textus et
 * foliorum crudorum; arborea sub eo = vitium VII (chordificatio
 * tacita numquam). Vitia: radix elementaris nulla (scalaris, silva
 * vacua) aut segmentum sine libero = PROIECTIO_ABSENS (loculus =
 * segmentum); radices aut liberi plures = PROIECTIO_AMBIGUA.
 * FALSUM = vitium positum aut memoria. */
interior b32
_proiectionem_resolvere (
      StmlMacroContextus* ctx,
                     Xar* argumenta,
         constans chorda* titulus,
               StmlNodus* nodus,  /* pro linea vitii */
     StmlMacroArgumentum* exitus,
                     b32* praesens)
{
                 chorda  radix;
                 chorda  via;
                    b32  crudum;
                 chorda* radix_internata;
    StmlMacroArgumentum* arg;
                    Xar* silva;
                 chorda* octeti;
                    b32  arborea;

    *praesens = FALSUM;
    si (!_proiectionem_legere(titulus, &radix, &via, &crudum))
    {
        /* defensivum: collectio formam iam iudicavit */
        _vitium_ponere(ctx, STML_EXPANSIO_PROIECTIO_MALFORMATA,
                       nodus, NIHIL,
                       chorda_internare(ctx->intern, *titulus));
        redde FALSUM;
    }
    radix_internata  = chorda_internare(ctx->intern, radix);
    arg              = _argumentum_invenire(argumenta, radix_internata);
    si (arg == NIHIL)
    {
        redde VERUM;
    }
    *praesens        = VERUM;
    exitus->titulus  = radix_internata;
    exitus->valor    = arg->valor;
    exitus->arbores  = arg->arbores;
    si (via.mensura == ZEPHYRUM && !crudum)
    {
        redde VERUM;  /* referentia simplex - ut olim */
    }
    si (via.mensura == ZEPHYRUM && arg->valor != NIHIL)
    {
        redde VERUM;  /* '&@n!;' scalaris: octeti iam */
    }
    silva = arg->arbores;
    si (via.mensura > ZEPHYRUM)
    {
        /* gradus LITTERALES: segmentum quodque liberum elementare
         * currentis nominat - saltus implicitus NULLUS (involucrum
         * NODI materiae elementum generis continet: '&@n.inlinea.
         * inlinea.liberi;' arborem ut est legit). Primum: radix
         * elementaris unica argumenti. */
        StmlNodus* currens;
              i32  ab;

        currens  = NIHIL;
        ab       = ZEPHYRUM;
        dum (ab < via.mensura)
        {
            chorda segmentum;
               i32 finis;

            finis = ab;
            dum (finis < via.mensura && via.datum[finis] != (i8)'.')
            {
                finis++;
            }
            segmentum.datum    = via.datum + ab;
            segmentum.mensura  = finis - ab;
            si (   currens == NIHIL
                && !_elementum_unicum(ctx, silva, NIHIL, segmentum,
                                      nodus, &currens))
            {
                redde FALSUM;
            }
            si (!_elementum_unicum(ctx, currens->liberi, &segmentum,
                                   segmentum, nodus, &currens))
            {
                redde FALSUM;
            }
            ab = finis + I;
        }
        silva = currens->liberi;  /* contentum (NIHIL = vacuum) */
    }

    /* contentum -> scalaris aut silva */
    si (!_silvam_ad_octetos(ctx, silva, crudum, &octeti, &arborea))
    {
        redde FALSUM;
    }
    si (arborea)
    {
        si (crudum)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_ARGUMENTUM_ARBOREUM,
                           nodus, NIHIL,
                           chorda_internare(ctx->intern, *titulus));
            redde FALSUM;
        }
        exitus->valor    = NIHIL;
        exitus->arbores  = silva;
        redde VERUM;
    }
    exitus->valor    = octeti;
    exitus->arbores  = NIHIL;
    redde VERUM;
}

/* Chordam substituere: extensiones '&@nomen;' valoribus
 * argumentorum substitutae (grammatica eadem ac collectio -
 * nomina iam iudicata declarata et impleta). Sine extensione:
 * chorda originalis immutata redditur. 'nodus' pro linea vitii:
 * argumentum SUBARBOREUM in positione chordae = vitium septimum
 * (par. 6.1) - numquam chordificatio tacita; littera manet et
 * custos successus in fine expansionis cadere facit. */
interior chorda*
_chordam_substituere (
    StmlMacroContextus* ctx,
                chorda* textus,
                   Xar* argumenta,
             StmlNodus* nodus)
{
    ChordaAedificator* aed;
               chorda  titulus;
               chorda  fetta;
                  i32  ab;
                  i32  initium;
                  i32  post;

    ab = ZEPHYRUM;
    si (!_loculum_invenire(textus, ab, &initium, &post, &titulus))
    {
        redde textus;
    }
    aed = chorda_aedificator_creare(ctx->piscina,
                                    textus->mensura + XXXII);
    si (aed == NIHIL)
    {
        redde textus;
    }
    dum (_loculum_invenire(textus, ab, &initium, &post, &titulus))
    {
        StmlMacroArgumentum proiectio;
                        b32 praesens;
                        b32 littera;

        fetta.datum    = textus->datum + ab;
        fetta.mensura  = initium - ab;
        chorda_aedificator_appendere_chorda(aed, fetta);
        littera = VERUM;
        si (!_proiectionem_resolvere(ctx, argumenta, &titulus, nodus,
                                     &proiectio, &praesens))
        {
            /* vitium positum: littera manet, custos finis cadit */
        }
        alioquin si (praesens && proiectio.arbores != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_ARGUMENTUM_ARBOREUM,
                           nodus, NIHIL, proiectio.titulus);
        }
        alioquin si (praesens)
        {
            chorda_aedificator_appendere_chorda(aed, *proiectio.valor);
            littera = FALSUM;
        }
        /* absens: defensivum - numquam per constructionem (collectio
         * iudicavit) - extensio litteralis manet */
        si (littera)
        {
            fetta.datum    = textus->datum + initium;
            fetta.mensura  = post - initium;
            chorda_aedificator_appendere_chorda(aed, fetta);
        }
        ab = post;
    }
    fetta.datum    = textus->datum + ab;
    fetta.mensura  = textus->mensura - ab;
    chorda_aedificator_appendere_chorda(aed, fetta);
    redde chorda_internare(ctx->intern,
                           chorda_aedificator_finire(aed));
}


interior StmlNodus*
_expandere_nodum (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta,
             StmlNodus* parens_novus);

interior b32
_liberos_expandere (
             StmlNodus* parens_novus,
                   Xar* fratres,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta);

/* EXEMPLARIA (gradus II) - impletiones post _liberos_expandere */
interior b32
_transparentiam_legere (
    StmlMacroContextus* ctx,
             StmlNodus* nodus);

interior b32
_exemplar_implere (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum);

interior b32
_per_implere (
             StmlNodus* parens_novus,
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum);

/* Bracchia exemplaria COMMUTATIONIS (par. 6.4 md) machinam
 * exemplarium (infra definitam) vocant */
interior b32
_descensus_probare (
    StmlMacroContextus* ctx,
             StmlNodus* forma,
                chorda* titulus);

interior b32
_exemplar_petere (
                       StmlMacroContextus* ctx,
                                StmlNodus* forma,
                                StmlNodus* nodus,
                                      b32  ancorata,
                                      Xar* congruentiae,
                                      Xar* opus_ligamina,
                                      b32  cursus_fratrum,
                                                         b32  cursus_strictus,
                   i32  quaesitio);


interior Xar*
_ligamina_ad_argumenta (
    StmlMacroContextus* ctx,
                   Xar* ligamina);

interior b32
_per_silvae_implere (
             StmlNodus* parens_novus,
             StmlNodus* nodus,
                chorda  de_titulus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta);

interior b32
_catena_implere (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum);

interior b32
_diribitio_processare (
    StmlMacroContextus*  ctx,
             StmlNodus*  nodus,
                   i32   stratum,
                   i32   tectum,
                chorda*  titulus,
                   Xar*  fons,
                   Xar** exitus);

interior b32
_diribitio_implere (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum);

interior b32
_sine_processare (
    StmlMacroContextus*  ctx,
             StmlNodus*  nodus,
                   i32   stratum,
                   i32   tectum,
                chorda*  titulus,
                   Xar*  fons,
                   Xar** exitus);

interior b32
_formam_pontem_habere (
    constans StmlNodus* nodus);

interior StmlNodus*
_corpus_ordini_implere (
          StmlMacroContextus* ctx,
                   StmlNodus* nodus,
     StmlExemplarCongruentia* ordo,
                         i32  stratum,
                         i32  tectum,
                      chorda* titulus,
          StmlExpansioVitium  vitium);

interior b32
_liberum_expandere (
             StmlNodus* parens_novus,
                   Xar* fratres,
                   i32  index,
                   i32* saltus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta);

/* Argumenta BLOCI colligere (par. 6.1): cursus maximalis
 * elementorum argumentorum statim post vocationem sequentium pars
 * VOCATIONIS est - hic in tabulam colligitur, in arbore expansa
 * numquam apparet (vocans 'saltus' fratres consumptos praeterit).
 * Classificatio:
 *   liberi nulli (sepulcrum '<@p=/>') -> absentia explicita:
 *     tabulae NON additur, NON_IMPLETUS postea clamat si loculus
 *     declaratus (verbum delendi, decretum par. 6.3);
 *   liberum unum TEXTUS -> scalaris (aequivalentia cum forma
 *     inscripta) - NISI textus TOTUS '&@x;' ad subarborem
 *     vocantis refert: tunc silva TRANSIT (transitio trans
 *     strata; classificatio post considerationem referentiae);
 *   ceteri -> subarboreus: liberi contextu VOCANTIS expansi
 *     (involucrum effimerum liberos colligit), silva in tabula.
 * Nomen bis datum (inscriptum + blocum aut bloca bina) =
 * ARGUMENTUM_GEMINUM - 'ultimus vincit' numquam fit. */
interior b32
_argumenta_bloci_colligere (
    StmlMacroContextus* ctx,
    StmlMacroDefinitio* def,
                   Xar* fratres,
                   i32  index,
                   i32* saltus,
                   Xar* argumenta,
                   Xar* argumenta_vocantis,
                   i32  stratum,
                   i32  tectum)
{
    i32 j;
    i32 num;

    si (fratres == NIHIL)
    {
        redde VERUM;
    }
    num  = xar_numerus(fratres);
    j    = index + I;
    dum (j < num)
    {
        StmlNodus* frater;
           chorda* titulus;
              i32  n_liberorum;

        frater = *(StmlNodus**)xar_obtinere(fratres, j);
        si (frater == NIHIL || !_est_argumentum_elementi(frater))
        {
            frange;
        }
        (*saltus)++;
        titulus = frater->attributum_titulus;
        si (_argumentum_invenire(argumenta, titulus) != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_ARGUMENTUM_GEMINUM,
                           frater, def->id, titulus);
            redde FALSUM;
        }
        n_liberorum = frater->liberi != NIHIL
            ? xar_numerus(frater->liberi) : ZEPHYRUM;
        si (n_liberorum == ZEPHYRUM)
        {
            j++;
            perge;  /* sepulcrum: absentia explicita */
        }
        {
            StmlNodus* primum;

            primum = *(StmlNodus**)xar_obtinere(frater->liberi,
                                                ZEPHYRUM);
            si (   n_liberorum   == I
                && primum        != NIHIL
                && primum->genus == STML_NODUS_TEXTUS
                && primum->valor != NIHIL)
            {
                chorda referentia;
                   i32 initium;
                   i32 post;

                si (   argumenta_vocantis != NIHIL
                    && _loculum_invenire(primum->valor, ZEPHYRUM,
                                         &initium, &post,
                                         &referentia)
                    && initium            == ZEPHYRUM
                    && post               == primum->valor->mensura)
                {
                    StmlMacroArgumentum proiectio;
                                    b32 praesens;

                    /* proiectio quoque transit ('<@m=>&@n.inlinea;
                     * </>' silvam involucri fert, par. 6.1 md) */
                    si (!_proiectionem_resolvere(ctx,
                            argumenta_vocantis, &referentia, primum,
                            &proiectio, &praesens))
                    {
                        redde FALSUM;
                    }
                    si (praesens && proiectio.arbores != NIHIL)
                    {
                        StmlMacroArgumentum* arg;

                        arg = (StmlMacroArgumentum*)xar_addere(
                            argumenta);
                        si (arg == NIHIL)
                        {
                            redde FALSUM;
                        }
                        arg->titulus  = titulus;
                        arg->valor    = NIHIL;
                        /* fons immutabilis - splices clonant */
                        arg->arbores  = proiectio.arbores;
                        j++;
                        perge;
                    }
                }
                {
                    StmlMacroArgumentum* arg;
                                 chorda* valor;

                    valor = (   argumenta_vocantis != NIHIL
                             && xar_numerus(argumenta_vocantis)
                                    > ZEPHYRUM)
                        ? _chordam_substituere(ctx, primum->valor,
                                               argumenta_vocantis,
                                               primum)
                        : primum->valor;
                    arg = (StmlMacroArgumentum*)xar_addere(
                        argumenta);
                    si (arg == NIHIL)
                    {
                        redde FALSUM;
                    }
                    arg->titulus  = titulus;
                    arg->valor    = valor;
                    arg->arbores  = NIHIL;
                    j++;
                    perge;
                }
            }
        }
        {
                      StmlNodus* involucrum;
            StmlMacroArgumentum* arg;

            involucrum = stml_elementum_creare(ctx->piscina,
                                               ctx->intern, "arg");
            si (involucrum == NIHIL)
            {
                redde FALSUM;
            }
            si (!_liberos_expandere(involucrum, frater->liberi,
                                    ctx, stratum, tectum,
                                    argumenta_vocantis))
            {
                redde FALSUM;
            }
            arg = (StmlMacroArgumentum*)xar_addere(argumenta);
            si (arg == NIHIL)
            {
                redde FALSUM;
            }
            arg->titulus  = titulus;
            arg->valor    = NIHIL;
            arg->arbores  = involucrum->liberi;
            j++;
        }
    }
    redde VERUM;
}

/* Estne nodus descendens STRICTUS radicis alicuius argumenti
 * subarborei tabulae? (catena parentum contra punctatores radicum;
 * nodus ipse non descendens sui) */
interior b32
_descendit_stricte (
          Xar* argumenta,
    StmlNodus* nodus)
{
    StmlNodus* p;

    si (argumenta == NIHIL || nodus == NIHIL)
    {
        redde FALSUM;
    }
    per (p = nodus->parens; p != NIHIL; p = p->parens)
    {
        i32 i;
        i32 num = xar_numerus(argumenta);

        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlMacroArgumentum* arg =
                (StmlMacroArgumentum*)xar_obtinere(argumenta, i);
            i32 k;
            i32 num_arborum;

            si (arg == NIHIL || arg->arbores == NIHIL)
            {
                perge;
            }
            num_arborum = xar_numerus(arg->arbores);
            per (k = ZEPHYRUM; k < num_arborum; k++)
            {
                si (*(StmlNodus**)xar_obtinere(arg->arbores, k) == p)
                {
                    redde VERUM;
                }
            }
        }
    }
    redde FALSUM;
}

/* Vocationem SUI probare (par. 6.5 md): argumenta vocationis contra
 * argumenta instantiationis currentis - argumentum subarboreum
 * quodque radicibus descendentibus strictis, saltem unum. Aliter
 * XXXI RECURSIO_NON_DESCENDENS (templum, loculus peccans). */
interior b32
_recursionem_probare (
    StmlMacroContextus* ctx,
             StmlNodus* vocatio,
    StmlMacroDefinitio* def,
                   Xar* argumenta,
                   Xar* argumenta_vocantis)
{
    i32 i;
    i32 num;
    i32 subarborea;

    subarborea  = ZEPHYRUM;
    num         = xar_numerus(argumenta);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlMacroArgumentum* arg =
            (StmlMacroArgumentum*)xar_obtinere(argumenta, i);
        i32 k;
        i32 num_arborum;

        si (arg == NIHIL || arg->arbores == NIHIL)
        {
            perge;
        }
        subarborea++;
        num_arborum = xar_numerus(arg->arbores);
        per (k = ZEPHYRUM; k < num_arborum; k++)
        {
            StmlNodus* radix = *(StmlNodus**)xar_obtinere(arg->arbores,
                k);

            si (!_descendit_stricte(argumenta_vocantis, radix))
            {
                _vitium_ponere(ctx,
                               STML_EXPANSIO_RECURSIO_NON_DESCENDENS,
                               vocatio, def->id, arg->titulus);
                redde FALSUM;
            }
        }
    }
    si (subarborea == ZEPHYRUM)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_RECURSIO_NON_DESCENDENS,
                       vocatio, def->id, NIHIL);
        redde FALSUM;
    }
    redde VERUM;
}

/* Vocationem implere: corpus definitionis per AMBULATIONEM in
 * parentem splicare (copia caeca vocationes interiores verbatim
 * ferret - ambulatio eas expandit), notam registrare.
 * 'valor_effectivus' = interior iam substitutus (transitio
 * argumentorum trans strata - grammatica una, quod collectio
 * iudicat impletio substituit); 'tectum' = resolutio solum ad
 * definitiones ordine < tectum (documenti: numerus totus,
 * praeterita discernit; interiores: ordo definitionis continentis
 * - tectum stricte decrescens, terminatio per constructionem).
 * Nota.nodus = clonis primus splicis, per indicem parentis captus
 * (vocatio interior liberos plures DIRECTE addit). */
interior b32
_vocationem_implere (
             StmlNodus* parens_novus,
             StmlNodus* vocatio,
                chorda* valor_effectivus,
                   Xar* fratres,
                   i32  index,
                   i32* saltus,
                   i32  stratum,
                   i32  tectum,
    StmlMacroContextus* ctx,
                   Xar* argumenta_vocantis)
{
                chorda* id;
    StmlMacroDefinitio* def;
      StmlExpansioNota* nota;
                   Xar* argumenta;
                   i32  post_id;
                   i32  ante_numerus;
                   i32  i;
                   i32  num;
                   b32  vocatio_sui;

    id   = _vocationis_id(ctx, valor_effectivus, &post_id);
    def  = _definitionem_invenire(ctx, id);
    si (def == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_FRAGMENTUM_IGNOTUM,
                       vocatio, id, NIHIL);
        redde FALSUM;
    }
    /* vocatio SUI (par. 6.5 md): definitio quae impletur (ordo ==
     * tectum, iam praeterita, intra impletionem) sub PROBATIONE
     * DESCENSUS infra admittitur; cetera ordinis >= tectum =
     * POSTERIUS (lex stratorum; recursio mutua illegalis manet) */
    vocatio_sui =    argumenta_vocantis != NIHIL
                  && def->praeterita
                  && def->ordo == tectum;
    si (!vocatio_sui && (def->ordo >= tectum || !def->praeterita))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_FRAGMENTUM_POSTERIUS,
                       vocatio, id, NIHIL);
        redde FALSUM;
    }

    /* argumenta parsare et utroque modo iudicare: quisque
     * argumentum loculum declaratum nominat (SUPERFLUUM), quisque
     * loculus declaratus impletur (NON_IMPLETUS) */
    argumenta = xar_creare(ctx->piscina,
                           magnitudo(StmlMacroArgumentum));
    si (argumenta == NIHIL)
    {
        redde FALSUM;
    }
    si (!_argumenta_parsare(ctx, vocatio, valor_effectivus, post_id,
                            argumenta))
    {
        si (ctx->resultus->vitium != STML_EXPANSIO_BENE)
        {
            ctx->resultus->fragmentum = *def->id;
        }
        redde FALSUM;
    }
    /* argumenta bloci ANTE iudicia colliguntur (tabula completa
     * iudicatur: superfluum + non-impletus formas ambas vident) */
    si (!_argumenta_bloci_colligere(ctx, def, fratres, index,
                                    saltus, argumenta,
                                    argumenta_vocantis, stratum,
                                    tectum))
    {
        redde FALSUM;
    }
    si (   vocatio_sui
        && !_recursionem_probare(ctx, vocatio, def, argumenta,
                                 argumenta_vocantis))
    {
        redde FALSUM;
    }
    num = xar_numerus(argumenta);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlMacroArgumentum* arg;

        arg = (StmlMacroArgumentum*)xar_obtinere(argumenta, i);
        si (   arg                                    != NIHIL
            && _loculus_declaratus(def, arg->titulus) == NIHIL)
        {
            _vitium_ponere(ctx,
                           STML_EXPANSIO_ARGUMENTUM_SUPERFLUUM,
                           vocatio, def->id, arg->titulus);
            redde FALSUM;
        }
    }
    num = xar_numerus(def->loculi);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlMacroLoculus* loc;

        loc = (StmlMacroLoculus*)xar_obtinere(def->loculi, i);
        si (   loc != NIHIL
            && !loc->optionalis
            && _argumentum_invenire(argumenta, loc->titulus)
                   == NIHIL)
        {
            _vitium_ponere(ctx,
                           STML_EXPANSIO_LOCULUS_NON_IMPLETUS,
                           vocatio, def->id, loc->titulus);
            redde FALSUM;
        }
    }

    /* nota ANTE impletionem appensa (spec: tabula ordine splicis -
     * ordo vocationum, non perfectionis); punctatores cellularum
     * Xar stabiles trans appensiones, ergo nota trans impletionem
     * tenetur et nodus post impletur */
    nota = (StmlExpansioNota*)xar_addere(
        ctx->resultus->tabula_expansionum);
    si (nota == NIHIL)
    {
        redde FALSUM;
    }
    nota->nodus          = NIHIL;
    nota->fragmentum_id  = def->id;
    nota->vocatio        = vocatio;
    nota->stratum        = stratum + I;

    ante_numerus = parens_novus->liberi != NIHIL
        ? xar_numerus(parens_novus->liberi) : ZEPHYRUM;
    si (!_liberos_expandere(parens_novus, def->definitio->liberi,
                            ctx, stratum + I, def->ordo,
                            argumenta))
    {
        redde FALSUM;
    }
    si (   parens_novus->liberi != NIHIL
        && xar_numerus(parens_novus->liberi) > ante_numerus)
    {
        nota->nodus = stml_liberum_ad_indicem(parens_novus,
                                              ante_numerus);
    }
    redde VERUM;
}

/* Ambulatio expansionis: superficialiter duplicare, substitutio
 * inline (in impletionibus: valores textus/transclusionis/
 * attributorum), liberos per _liberum_expandere. 'argumenta' NIHIL
 * = ambulatio documenti; non-NIHIL (etiam vacua) = intra
 * impletionem. Cave: stml_duplicare_superficialiter liberos NIHIL
 * relinquit - Xar liberorum hic creatur. */
interior StmlNodus*
_expandere_nodum (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta,
             StmlNodus* parens_novus)
{
    StmlNodus* novum;
          i32  i;
          i32  num;

    novum = stml_duplicare_superficialiter(nodus, ctx->piscina,
                                           ctx->intern);
    si (novum == NIHIL)
    {
        redde NIHIL;
    }
    /* nodus primus creatus = radix arboris expansae - scopus
     * exemplarium defaltus (arbor partialis = contentum supra) */
    si (ctx->radix_expansa == NIHIL)
    {
        ctx->radix_expansa = novum;
    }
    /* ADNEXIO PRAECOX: nodus VACUUS parenti statim adnectitur,
     * liberi postea implentur - spina supra punctum currens
     * semper COMPLETA est, ergo arbor partialis vere est
     * 'contentum supra' (scopus exemplarium). Arbor finalis
     * eadem; visibilitas media sola mutatur. */
    si (parens_novus != NIHIL)
    {
        (vacuum)stml_liberum_addere(parens_novus, novum);
    }
    si (argumenta != NIHIL && xar_numerus(argumenta) > ZEPHYRUM)
    {
        si (   (   novum->genus == STML_NODUS_TEXTUS
                || novum->genus == STML_NODUS_TRANSCLUSIO)
            && novum->valor != NIHIL)
        {
            novum->valor = _chordam_substituere(ctx, novum->valor,
                                                argumenta, novum);
        }
        si (novum->attributa != NIHIL)
        {
            num = xar_numerus(novum->attributa);
            per (i = ZEPHYRUM; i < num; i++)
            {
                StmlAttributum* attr;

                attr = (StmlAttributum*)xar_obtinere(
                    novum->attributa, i);
                si (attr != NIHIL && attr->valor != NIHIL)
                {
                    attr->valor = _chordam_substituere(
                        ctx, attr->valor, argumenta, novum);
                }
            }
        }
    }
    si (nodus->liberi != NIHIL)
    {
        novum->liberi = xar_creare(ctx->piscina,
                                   magnitudo(StmlNodus*));
        si (novum->liberi == NIHIL)
        {
            redde NIHIL;
        }
        si (!_liberos_expandere(novum, nodus->liberi, ctx, stratum,
                                tectum, argumenta))
        {
            redde NIHIL;
        }
    }
    redde novum;
}

/* COMMUTATIONEM implere (par. 6.2): bracchium primum congruens
 * eligere, liberos eius in parentem splicare - nodi COMMUTATIO et
 * CASUS ipsi numquam in arborem expansam veniunt (sicut elementa
 * argumentorum: machina structurae, non contentum). Congruentia:
 * loculus de absens -> nihil; praesens scalaris -> est (aequalitas
 * octetim), deinde non-nihil; praesens SUBARBOREUS -> bracchium
 * est attingi non potest (comparatio silvae cum littera = vitium
 * septimum), non-nihil congruit. ORDINARIUS semper congruit
 * (collectio ultimum probavit). Nullum congruens = CASUS_NULLUS -
 * numquam vacuum tacitum. Forma iam collectione probata -
 * defensiva hic repetita ne arbor manu structa tacite transiret. */
interior b32
_commutationem_implere (
             StmlNodus* parens_novus,
             StmlNodus* com,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta)
{
                 chorda* de;
                 chorda* referentia;
    StmlMacroArgumentum  proiectio;
                    b32  praesens;
                    b32  scalaris;
                    i32  i;
                    i32  num;

    de          = stml_attributum_capere(com, "de");
    referentia  = de != NIHIL ? _referentia_tota(ctx, de) : NIHIL;
    si (referentia == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_COMMUTATIO_MALFORMATA,
                       com, NIHIL, NIHIL);
        redde FALSUM;
    }
    /* scrutans = argumentum aut proiectio eius (par. 6.1 md) */
    si (!_proiectionem_resolvere(ctx, argumenta, referentia, com,
                                 &proiectio, &praesens))
    {
        redde FALSUM;
    }
    scalaris = praesens && proiectio.valor != NIHIL;

    num = com->liberi != NIHIL
        ? xar_numerus(com->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* bracchium;
              b32  congruit;
              Xar* tabula;
              Xar* liberi_bracchii;

        bracchium = *(StmlNodus**)xar_obtinere(com->liberi, i);
        si (   bracchium        == NIHIL
            || bracchium->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        congruit         = FALSUM;
        tabula           = argumenta;
        liberi_bracchii  = bracchium->liberi;
        si (_est_titulo(bracchium, "ORDINARIUS"))
        {
            congruit = VERUM;
        }
        alioquin si (_est_titulo(bracchium, "CASUS"))
        {
            chorda* est;
            chorda* tag;
         StmlNodus* est_nodus;
         StmlNodus* forma;

            est = stml_attributum_capere(bracchium, "est");
            tag = stml_attributum_capere(bracchium, "tag");
            si (est != NIHIL)
            {
                si (praesens && !scalaris)
                {
                    _vitium_ponere(ctx,
                        STML_EXPANSIO_ARGUMENTUM_ARBOREUM,
                        bracchium, NIHIL, referentia);
                    redde FALSUM;
                }
                congruit = scalaris
                    && chorda_aequalis(*proiectio.valor, *est);
            }
            alioquin si (   tag != NIHIL
                         || _bracchii_est_forma(bracchium, &est_nodus,
                                                &forma) == I)
            {
                /* bracchia exemplaria (par. 6.4 md): scrutans silva
                 * radice elementari unica; scalaris cum textu in
                 * positione arboris = XXX; absens = non congruit */
                StmlNodus* radix;

                si (praesens && scalaris)
                {
                    si (proiectio.valor->mensura > ZEPHYRUM)
                    {
                        _vitium_ponere(ctx,
                            STML_EXPANSIO_ARGUMENTUM_SCALARE,
                            bracchium, NIHIL, referentia);
                        redde FALSUM;
                    }
                    congruit = FALSUM;  /* silva vacua: radix nulla */
                }
                alioquin si (praesens)
                {
                    si (!_elementum_unicum(ctx, proiectio.arbores,
                        NIHIL,
                                           *referentia, com, &radix))
                    {
                        redde FALSUM;
                    }
                    si (tag != NIHIL)
                    {
                        congruit = radix->titulus != NIHIL
                            && chorda_aequalis(*radix->titulus, *tag);
                    }
                    alioquin
                    {
                        /* forma argumentis impleta (exemplar
                         * parametrizatum), ancorata ad radicem
                         * petita; capturae -> tabula bracchii
                         * (argumenta currentia + capturae; nomen
                         * iteratum = XXII) */
                        StmlNodus* forma_impleta;
                              Xar* congruentiae;
                              Xar* opus;

                        forma_impleta = _expandere_nodum(forma, ctx,
                            stratum, tectum, argumenta, NIHIL);
                        si (forma_impleta == NIHIL)
                        {
                            redde FALSUM;
                        }
                        si (!_descensus_probare(ctx, forma_impleta,
                                                referentia))
                        {
                            redde FALSUM;
                        }
                        congruentiae = xar_creare(ctx->piscina,
                            magnitudo(StmlExemplarCongruentia));
                        opus = xar_creare(ctx->piscina,
                            magnitudo(StmlExemplarLigamen));
                        si (congruentiae == NIHIL || opus == NIHIL)
                        {
                            redde FALSUM;
                        }
                                                si (!_exemplar_petere(ctx,
                                                    forma_impleta,
                                                    radix,
                                                    VERUM, congruentiae,
                                                    opus, FALSUM,
                                                    FALSUM,
                                                    FALSUM))

                                                {
                            redde FALSUM;
                                                }
                        congruit = xar_numerus(congruentiae) > ZEPHYRUM;
                        si (congruit)
                        {
                            StmlExemplarCongruentia* con =
                                (StmlExemplarCongruentia*)xar_obtinere(
                                    congruentiae, ZEPHYRUM);
                            Xar* capturae;
                            i32  j;
                            i32  num_cap;
                            i32  num_arg;

                            capturae = _ligamina_ad_argumenta(ctx,
                                                              con->ligamina);
                            tabula = xar_creare(ctx->piscina,
                                magnitudo(StmlMacroArgumentum));
                            si (capturae == NIHIL || tabula == NIHIL)
                            {
                                redde FALSUM;
                            }
                            num_arg = xar_numerus(argumenta);
                            per (j = ZEPHYRUM; j < num_arg; j++)
                            {
                                StmlMacroArgumentum* fons =
                                    (StmlMacroArgumentum*)xar_obtinere(
                                        argumenta, j);
                                StmlMacroArgumentum* copia;

                                si (fons == NIHIL)
                                {
                                    perge;
                                }
                                copia =
                                    (StmlMacroArgumentum*)xar_addere(
                                    tabula);
                                si (copia == NIHIL)
                                {
                                    redde FALSUM;
                                }
                                *copia = *fons;
                            }
                            num_cap = xar_numerus(capturae);
                            per (j = ZEPHYRUM; j < num_cap; j++)
                            {
                                StmlMacroArgumentum* cap =
                                    (StmlMacroArgumentum*)xar_obtinere(
                                        capturae, j);
                                StmlMacroArgumentum* copia;

                                si (cap == NIHIL)
                                {
                                    perge;
                                }
                                si (_argumentum_invenire(tabula,
                                        cap->titulus) != NIHIL)
                                {
                                    _vitium_ponere(ctx,
                                        STML_EXPANSIO_CAPTURA_COLLISA,
                                        bracchium, NIHIL, cap->titulus);
                                    redde FALSUM;
                                }
                                copia =
                                    (StmlMacroArgumentum*)xar_addere(
                                    tabula);
                                si (copia == NIHIL)
                                {
                                    redde FALSUM;
                                }
                                *copia = *cap;
                            }
                        }
                    }
                }
                si (congruit && est_nodus != NIHIL)
                {
                    /* EST consumptum: liberi praeter eum */
                    i32 j;
                    i32 num_lib;

                    liberi_bracchii = xar_creare(ctx->piscina,
                                                 magnitudo(StmlNodus*));
                    si (liberi_bracchii == NIHIL)
                    {
                        redde FALSUM;
                    }
                    num_lib = bracchium->liberi != NIHIL
                        ? xar_numerus(bracchium->liberi) : ZEPHYRUM;
                    per (j = ZEPHYRUM; j < num_lib; j++)
                    {
                        StmlNodus* l = *(StmlNodus**)xar_obtinere(
                            bracchium->liberi, j);
                        StmlNodus** cella;

                        si (l == NIHIL || l == est_nodus)
                        {
                            perge;
                        }
                        cella =
                            (StmlNodus**)xar_addere(liberi_bracchii);
                        si (cella == NIHIL)
                        {
                            redde FALSUM;
                        }
                        *cella = l;
                    }
                }
            }
            alioquin si (stml_attributum_capere(bracchium,
                             "non-nihil") != NIHIL)
            {
                congruit = praesens;
            }
            alioquin si (stml_attributum_capere(bracchium,
                             "nihil") != NIHIL)
            {
                congruit = (b32)!praesens;
            }
        }
        si (congruit)
        {
            redde _liberos_expandere(parens_novus, liberi_bracchii,
                                     ctx, stratum, tectum, tabula);
        }
    }
    _vitium_ponere(ctx, STML_EXPANSIO_CASUS_NULLUS, com, NIHIL,
                   referentia);
    redde FALSUM;
}


/* ==================================================
 * INDAGO - vestigatio resolutionis (decretum 2026-08-31): documento
 * '<INDAGO/>' ferente, mandatum consumptum quodque commentum
 * fabulae suae in sede sua relinquit (lapis sepulcralis: gradus,
 * ordines intrantes->exeuntes, capturae, necati, bracchia).
 * Commentum = gradus INVISIBILIS NATURA (congruentia, canon,
 * collectiones omnia praetereunt) - vestigium semanticam quam
 * describit numquam mutare potest. Scriptor unus per mandatum
 * summum; adiutores extra mandatum nihil agunt (scriptor NIHIL).
 * ================================================== */

interior vacuum
_indago_literis (
    StmlMacroContextus* ctx,
    constans character* textus)
{
    si (ctx->indago_scriptor != NIHIL)
    {
        (vacuum)chorda_aedificator_appendere_literis(
            ctx->indago_scriptor, textus);
    }
}

interior vacuum
_indago_chordam (
    StmlMacroContextus* ctx,
       constans chorda* textus)
{
    si (ctx->indago_scriptor != NIHIL && textus != NIHIL)
    {
        (vacuum)chorda_aedificator_appendere_chorda(
            ctx->indago_scriptor, *textus);
    }
}

interior vacuum
_indago_numerum (
    StmlMacroContextus* ctx,
                   i32  n)
{
    si (ctx->indago_scriptor != NIHIL)
    {
        (vacuum)chorda_aedificator_appendere_i32(
            ctx->indago_scriptor, n);
    }
}

/* Capturae ordinis primi (nomina exemplari communia) */
interior vacuum
_indago_capturas (
    StmlMacroContextus* ctx,
                   Xar* congruentiae)
{
    StmlExemplarCongruentia* con;
                        i32  i;

    si (   ctx->indago_scriptor      == NIHIL
        || congruentiae              == NIHIL
        || xar_numerus(congruentiae) == ZEPHYRUM)
    {
        redde;
    }
    con = (StmlExemplarCongruentia*)xar_obtinere(congruentiae,
                                                 ZEPHYRUM);
    si (   con                        == NIHIL
        || con->ligamina              == NIHIL
        || xar_numerus(con->ligamina) == ZEPHYRUM)
    {
        redde;
    }
    _indago_literis(ctx, " (capturae:");
    per (i = ZEPHYRUM; i < xar_numerus(con->ligamina); i++)
    {
        StmlExemplarLigamen* lig =
            (StmlExemplarLigamen*)xar_obtinere(con->ligamina, i);

        si (lig != NIHIL)
        {
            _indago_literis(ctx, " ");
            _indago_chordam(ctx, lig->titulus);
        }
    }
    _indago_literis(ctx, ")");
}

/* Titulus formae nexus (elementum primum non-commentum) */
interior chorda*
_forma_titulus (
    constans StmlNodus* nexus)
{
    i32 i;
    i32 num;

    num = nexus->liberi != NIHIL
        ? xar_numerus(nexus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* f = *(StmlNodus**)xar_obtinere(nexus->liberi, i);

        si (   f          != NIHIL
            && f->genus   == STML_NODUS_ELEMENTUM
            && f->titulus != NIHIL)
        {
            redde f->titulus;
        }
    }
    redde NIHIL;
}

/* Linea gradus catenae: '; N GENUS forma in->out' */
interior vacuum
_indago_gradum (
    StmlMacroContextus* ctx,
                   i32  gradus,
    constans character* genus_nexus,
       constans chorda* forma,
                   Xar* ante,
                   Xar* post)
{
    si (ctx->indago_scriptor == NIHIL)
    {
        redde;
    }
    _indago_literis(ctx, "; ");
    _indago_numerum(ctx, gradus);
    _indago_literis(ctx, " ");
    _indago_literis(ctx, genus_nexus);
    si (forma != NIHIL)
    {
        _indago_literis(ctx, " ");
        _indago_chordam(ctx, forma);
    }
    _indago_literis(ctx, " ");
    si (ante == NIHIL)
    {
        _indago_literis(ctx, "radix");
    }
    alioquin
    {
        _indago_numerum(ctx, xar_numerus(ante));
    }
    _indago_literis(ctx, "->");
    _indago_numerum(ctx, post != NIHIL ? xar_numerus(post)
                                       : ZEPHYRUM);
}

/* INDAGO legere: elementum NUDUM vestigium accendit. Attributum
 * quodvis aut liber non-commentum = XXIV (clare, non tacite). */
interior b32
_indago_legere (
    StmlMacroContextus* ctx,
             StmlNodus* nodus)
{
    i32 i;
    i32 num;

    si (   nodus->attributa != NIHIL
        && xar_numerus(nodus->attributa) > ZEPHYRUM)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_INDAGO_MALFORMATUM,
                       nodus, NIHIL, NIHIL);
        redde FALSUM;
    }
    num = nodus->liberi != NIHIL
        ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(nodus->liberi, i);

        si (l != NIHIL && l->genus != STML_NODUS_COMMENTUM)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_INDAGO_MALFORMATUM,
                           nodus, NIHIL, NIHIL);
            redde FALSUM;
        }
    }
    ctx->indago = VERUM;
    redde VERUM;
}

/* Mandatum sub vestigatione exsequi: scriptor creatur, impletio
 * delegatur (mandata interiora - nexus, bracchia - lineas in
 * eundem appendunt), commentum fabulae in sede mandati appenditur.
 * PER intra relatum quoque vestigatur (lex uniformis - bytes
 * consulto differunt cum documentum optat). */
interior b32
_mandatum_vestigatum (
             StmlNodus* parens_novus,
             StmlNodus* liberum,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum)
{
    b32 bene;

    ctx->indago_scriptor = chorda_aedificator_creare(ctx->piscina,
                                                     CCLVI);
    si (ctx->indago_scriptor == NIHIL)
    {
        redde FALSUM;
    }
    _indago_literis(ctx, "indago ");
    si (_est_titulo(liberum, "EXEMPLAR"))
    {
        bene = _exemplar_implere(liberum, ctx, stratum, tectum);
    }
    alioquin si (_est_titulo(liberum, "PER"))
    {
        bene = _per_implere(parens_novus, liberum, ctx, stratum,
                            tectum);
    }
    alioquin si (_est_titulo(liberum, "CATENA"))
    {
        bene = _catena_implere(liberum, ctx, stratum, tectum);
    }
    alioquin
    {
        bene = _diribitio_implere(liberum, ctx, stratum, tectum);
    }
    si (bene)
    {
             chorda  textus;
          character* literis;
          StmlNodus* commentum;
                i32  i;

        textus = chorda_aedificator_finire(ctx->indago_scriptor);
        ctx->indago_scriptor = NIHIL;
        literis = (character*)piscina_allocare(ctx->piscina,
            (memoriae_index)(textus.mensura + I));
        si (literis == NIHIL)
        {
            redde FALSUM;
        }
        per (i = ZEPHYRUM; i < textus.mensura; i++)
        {
            literis[i] = (character)textus.datum[i];
        }
        literis[textus.mensura] = '\0';
        commentum = stml_commentum_creare(ctx->piscina, ctx->intern,
                                          literis);
        si (   commentum == NIHIL
            || !stml_liberum_addere(parens_novus, commentum))
        {
            redde FALSUM;
        }
        redde VERUM;
    }
    ctx->indago_scriptor = NIHIL;
    redde FALSUM;
}

/* Liberum unum expandere - interceptio COMMUNIS ambulationis
 * documenti et impletionis corporum (vocatio liberos plures parit
 * et fratres sequentes CONSUMIT, ergo in ansa liberorum vivit,
 * non in casu nodi; 'saltus' = fratres consumpti quos vocans
 * praeterit):
 * - definitio: ambulatione documenti demissa + praeterita notata;
 *   in impletione materia citata OPACA, verbatim clonata;
 * - vocatio: interior effectivus (substitutus in impletione -
 *   transitio argumentorum), deinde impleta cum argumentis bloci
 *   ex fratribus;
 * - textus TOTUS '&@x;' ad subarborem (in impletione): SPLEX
 *   SILVAE - clones recentes quaque sede (instantiatio);
 * - cetera: recursio ambulationis. */
interior b32
_liberum_expandere (
             StmlNodus* parens_novus,
                   Xar* fratres,
                   i32  index,
                   i32* saltus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta)
{
    StmlNodus* liberum;
    StmlNodus* liberum_novum;

    *saltus = ZEPHYRUM;
    liberum = *(StmlNodus**)xar_obtinere(fratres, index);
    si (liberum == NIHIL)
    {
        redde VERUM;
    }
    si (_est_definitio(liberum))
    {
        si (argumenta == NIHIL)
        {
            StmlMacroDefinitio* def;

            def = _definitionem_invenire(ctx,
                                         liberum->fragmentum_id);
            si (def != NIHIL)
            {
                def->praeterita = VERUM;
            }
            redde VERUM;  /* demissa - visio contenti */
        }
        liberum_novum = stml_duplicare(liberum, ctx->piscina,
                                       ctx->intern);
        si (liberum_novum == NIHIL)
        {
            redde FALSUM;
        }
        (vacuum)stml_liberum_addere(parens_novus, liberum_novum);
        redde VERUM;
    }
    si (_est_vocatio(liberum))
    {
        chorda* valor_effectivus;

        valor_effectivus =
            (argumenta != NIHIL && xar_numerus(argumenta) > ZEPHYRUM)
                ? _chordam_substituere(ctx, liberum->valor,
                                       argumenta, liberum)
                : liberum->valor;
        redde _vocationem_implere(parens_novus, liberum,
                                  valor_effectivus, fratres, index,
                                  saltus, stratum, tectum, ctx,
                                  argumenta);
    }
    si (argumenta != NIHIL && _est_titulo(liberum, "COMMUTATIO"))
    {
        /* in impletione sola interpretata - gradu documenti
         * intacta transit (regula eadem ac '&@x;' littera extra
         * corpora manens) */
        redde _commutationem_implere(parens_novus, liberum, ctx,
                                     stratum, tectum, argumenta);
    }
    /* EXEMPLARIA (gradus II): gradu DOCUMENTI interpretata -
     * consumpta, numquam emissa (invariatum spec par. 0). Intra
     * corpora templorum = porta 'de=@arg' nondum aedificata -
     * CLARE, non tacite (spec par. 8.5). Sub PORTATIONE
     * (applicatio > 0, instantiatio nexus catenae) INERTA: cadunt
     * ad expansionem planam infra - ut datum emittuntur, semantica
     * instantiationis in corporibus (refinamentum vitii XIII). */
    si (   _est_titulo(liberum, "EXEMPLAR")
        || _est_titulo(liberum, "PER")
        || _est_titulo(liberum, "TRANSPARENTIA")
        || _est_titulo(liberum, "CATENA")
        || _est_titulo(liberum, "DIRIBITIO")
        || _est_titulo(liberum, "INDAGO"))
    {
        si (ctx->applicatio == ZEPHYRUM)
        {
            si (argumenta != NIHIL)
            {
                chorda de_titulus;

                /* PER super silvam argumenti (par. 6.3 md - ianua V
                 * pro PER aperta); ceterae formae intra corpora XIII
                 * manent donec B1.2 'de=@n' EXEMPLARI aperiat */
                si (   _est_titulo(liberum, "PER")
                    && _per_silvae_est(liberum, &de_titulus))
                {
                    redde _per_silvae_implere(parens_novus, liberum,
                                              de_titulus, ctx,
                                              stratum, tectum,
                                              argumenta);
                }
                _vitium_ponere(ctx,
                               STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                               liberum, NIHIL, NIHIL);
                redde FALSUM;
            }
            si (_est_titulo(liberum, "INDAGO"))
            {
                redde _indago_legere(ctx, liberum);
            }
            si (_est_titulo(liberum, "TRANSPARENTIA"))
            {
                redde _transparentiam_legere(ctx, liberum);
            }
            si (ctx->indago)
            {
                /* vestigatio: lapis sepulcralis in sede mandati */
                redde _mandatum_vestigatum(parens_novus, liberum,
                                           ctx, stratum, tectum);
            }
            si (_est_titulo(liberum, "EXEMPLAR"))
            {
                redde _exemplar_implere(liberum, ctx, stratum,
                                        tectum);
            }
            si (_est_titulo(liberum, "PER"))
            {
                redde _per_implere(parens_novus, liberum, ctx,
                                   stratum, tectum);
            }
            si (_est_titulo(liberum, "CATENA"))
            {
                redde _catena_implere(liberum, ctx, stratum,
                                      tectum);
            }
            redde _diribitio_implere(liberum, ctx, stratum,
                                     tectum);
        }
    }
    si (   argumenta      != NIHIL
        && liberum->genus == STML_NODUS_TEXTUS
        && liberum->valor != NIHIL)
    {
        chorda referentia;
           i32 initium;
           i32 post;

        si (   _loculum_invenire(liberum->valor, ZEPHYRUM,
                                 &initium, &post, &referentia)
            && initium == ZEPHYRUM
            && post    == liberum->valor->mensura)
        {
            StmlMacroArgumentum proiectio;
                            b32 praesens;

            /* proiectio (par. 6.1 md): silva = splex clonans;
             * scalaris infra per _expandere_nodum substituitur */
            si (!_proiectionem_resolvere(ctx, argumenta, &referentia,
                                         liberum, &proiectio,
                                         &praesens))
            {
                redde FALSUM;  /* vitium positum */
            }
            si (praesens && proiectio.arbores != NIHIL)
            {
                i32 k;
                i32 num_arborum;

                /* custos: parens elementum attributi liberos
                 * TEXTUS solos fert (par. 6.3) - silva ibi vitium
                 * septimum est, non splex */
                si (parens_novus->attributum_titulus != NIHIL)
                {
                    _vitium_ponere(
                        ctx, STML_EXPANSIO_ARGUMENTUM_ARBOREUM,
                        liberum, NIHIL, proiectio.titulus);
                    redde FALSUM;
                }
                num_arborum = xar_numerus(proiectio.arbores);
                per (k = ZEPHYRUM; k < num_arborum; k++)
                {
                    StmlNodus* fons_arboris;
                    StmlNodus* clon;

                    fons_arboris = *(StmlNodus**)xar_obtinere(
                        proiectio.arbores, k);
                    si (fons_arboris == NIHIL)
                    {
                        perge;
                    }
                    clon = stml_duplicare(fons_arboris,
                                          ctx->piscina,
                                          ctx->intern);
                    si (clon == NIHIL)
                    {
                        redde FALSUM;
                    }
                    (vacuum)stml_liberum_addere(parens_novus,
                                                clon);
                }
                redde VERUM;
            }
        }
    }
    liberum_novum = _expandere_nodum(liberum, ctx, stratum, tectum,
                                     argumenta, parens_novus);
    si (liberum_novum == NIHIL)
    {
        redde FALSUM;
    }
    redde VERUM;  /* iam adnexum (adnexio praecox) */
}

/* Ansa liberorum communis: quisque liberum per _liberum_expandere,
 * fratres consumptos (argumenta bloci vocationum) praeteriens. */
interior b32
_liberos_expandere (
             StmlNodus* parens_novus,
                   Xar* fratres,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta)
{
    i32 i;
    i32 num;
    i32 saltus;

    si (fratres == NIHIL)
    {
        redde VERUM;
    }
    num = xar_numerus(fratres);
    per (i = ZEPHYRUM; i < num; i++)
    {
        saltus = ZEPHYRUM;
        si (!_liberum_expandere(parens_novus, fratres, i, &saltus,
                                ctx, stratum, tectum, argumenta))
        {
            redde FALSUM;
        }
        i += saltus;
    }
    redde VERUM;
}


/* ==================================================
 * EXEMPLARIA (spec stml-exemplaria-spec.md par. 2-4, gradus II)
 *
 * Congruentia LAXA: scriptum = requisitum, omissum = liberum;
 * liberi = subsequentia ordinata (avara, cum saltibus); '$x'
 * attributum booleanum = captura nodi, valor '$x' = captura
 * valoris, textus totus '$x' = captura textus; '<*>' elementum
 * quodlibet; nomen iteratum = aequalitas (regula V). Applicatio
 * FLUITANS defalta (temptatio ad omnem radicem subarboris),
 * 'ancorata' = radix scopi sola. PONS = scopus: capturae ut
 * tabula argumentorum adveniunt - PER easdem machinas impletionis
 * adhibet quas vocatio.
 *
 * VISIO CONTENTI in candidatis: fragmenta contenti DISSOLVUNTUR
 * (liberi eorum in sede), transclusiones PRAETERITAE (identitas
 * semel numerata - definitio numerat), elementa attributorum
 * praeterita, tagi perspicui (TRANSPARENTIA) invisibiles, spatium
 * templi '@' opacum. Regulae probatione Q3 probatae (233/233).
 * ================================================== */

interior b32
_titulus_in_copia (
                Xar* copia,
    constans chorda* titulus)
{
    i32 i;

    si (copia == NIHIL || titulus == NIHIL)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(copia); i++)
    {
        /* internati: aequalitas punctatoris */
        si (*(chorda**)xar_obtinere(copia, i) == titulus)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_est_perspicuum (
    StmlMacroContextus* ctx,
       constans chorda* titulus)
{
    i32 i;

    si (ctx->transparentia_numerus > XVI)
    {
        redde _titulus_in_copia(ctx->transparentia, titulus);
    }
    per (i = ZEPHYRUM; i < ctx->transparentia_numerus; i++)
    {
        si (ctx->transparentia_vector[i] == titulus)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_est_perspicuum_attributum (
    StmlMacroContextus* ctx,
       constans chorda* titulus)
{
    redde _titulus_in_copia(ctx->transparentia_attributa, titulus);
}

interior b32
_titulos_internare (
    StmlMacroContextus*  ctx,
       constans chorda*  valor,
                   Xar** copia,
                   i32*  additi)
{
    i32 i;

    si (*copia == NIHIL)
    {
        *copia = xar_creare(ctx->piscina, magnitudo(chorda*));
        si (*copia == NIHIL)
        {
            redde FALSUM;
        }
    }
    *additi  = ZEPHYRUM;
    i        = ZEPHYRUM;
    dum (i < valor->mensura)
    {
        i32 initium;

        dum (   i < valor->mensura
             && (   valor->datum[i] == (i8)' '
                 || valor->datum[i] == (i8)'\t'
                 || valor->datum[i] == (i8)'\n'
                 || valor->datum[i] == (i8)'\r'))
        {
            i++;
        }
        initium = i;
        dum (   i < valor->mensura
             && valor->datum[i] != (i8)' '
             && valor->datum[i] != (i8)'\t'
             && valor->datum[i] != (i8)'\n'
             && valor->datum[i] != (i8)'\r')
        {
            i++;
        }
        si (i > initium)
        {
            chorda   pars;
            chorda*  internatum;
            chorda** cella;

            pars.datum    = valor->datum + initium;
            pars.mensura  = i - initium;
            internatum    = chorda_internare(ctx->intern, pars);
            cella         = (chorda**)xar_addere(*copia);
            si (internatum == NIHIL || cella == NIHIL)
            {
                redde FALSUM;
            }
            *cella = internatum;
            (*additi)++;
        }
    }
    redde VERUM;
}

interior b32
_transparentiam_legere (
    StmlMacroContextus* ctx,
             StmlNodus* nodus)
{
    chorda* tags;
    chorda* attributa;
       i32  additi;

    tags = stml_attributum_capere(nodus, "tags");
    si (tags == NIHIL || tags->mensura == ZEPHYRUM)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_TRANSPARENTIA_MALFORMATA,
                       nodus, NIHIL, NIHIL);
        redde FALSUM;
    }
    si (!_titulos_internare(ctx, tags, &ctx->transparentia,
                            &additi))
    {
        redde FALSUM;
    }
    si (additi == ZEPHYRUM)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_TRANSPARENTIA_MALFORMATA,
                       nodus, NIHIL, NIHIL);
        redde FALSUM;
    }
    /* copia parva contigua renovata (budget B1 B6) */
    ctx->transparentia_numerus = xar_numerus(ctx->transparentia);
    si (ctx->transparentia_numerus <= XVI)
    {
        i32 i;

        per (i = ZEPHYRUM; i < ctx->transparentia_numerus; i++)
        {
            ctx->transparentia_vector[i] =
                *(chorda**)xar_obtinere(ctx->transparentia, i);
        }
    }
    /* attributa= (optionale): caecitas attributorum - tituli hic
     * scripti in formis littera congruentiae non fiunt (pons SINE
     * nodos captos cum provenientia splicat) */
    attributa = stml_attributum_capere(nodus, "attributa");
    si (attributa != NIHIL)
    {
        si (!_titulos_internare(ctx, attributa,
                &ctx->transparentia_attributa, &additi))
        {
            redde FALSUM;
        }
        si (additi == ZEPHYRUM)
        {
            _vitium_ponere(ctx,
                           STML_EXPANSIO_TRANSPARENTIA_MALFORMATA,
                           nodus, NIHIL, NIHIL);
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* Aliasa contenti colligere (pigre, semel per expansionem):
 * fragmenta '<#id>' (sine '@' - spatium contenti) per arborem
 * expansam, id -> nodus. Radix partialis sufficit: definitio
 * SUPRA usum stat (lex stratorum eadem ac scopus exemplaris). */
interior vacuum
_aliasa_colligere (
    StmlMacroContextus* ctx,
             StmlNodus* nodus)
{
    i32 i;
    i32 num;

    si (nodus == NIHIL)
    {
        redde;
    }
    si (   nodus->genus                          == STML_NODUS_ELEMENTUM
        && nodus->fragmentum
        && nodus->fragmentum_id                  != NIHIL
        && nodus->fragmentum_id->mensura > ZEPHYRUM
        && nodus->fragmentum_id->datum[ZEPHYRUM] != (i8)'@')
    {
        (vacuum)tabula_dispersa_inserere(ctx->aliasa,
            *nodus->fragmentum_id, nodus);
    }
    si (nodus->liberi == NIHIL)
    {
        redde;
    }
    num = xar_numerus(nodus->liberi);
    per (i = ZEPHYRUM; i < num; i++)
    {
        _aliasa_colligere(ctx,
            *(StmlNodus**)xar_obtinere(nodus->liberi, i));
    }
}

interior StmlNodus*
_alias_resolvere (
    StmlMacroContextus* ctx,
    constans StmlNodus* transclusio)
{
    chorda  id;
    vacuum* valor;

    si (   transclusio->valor                  == NIHIL
        || transclusio->valor->mensura         <= I
        || transclusio->valor->datum[ZEPHYRUM] != (i8)'#'
        || transclusio->valor->datum[I]        == (i8)'@')
    {
        redde NIHIL;  /* vocatio templi aut malformata - opaca */
    }
    si (!ctx->aliasa_constructa)
    {
        ctx->aliasa_constructa = VERUM;
        ctx->aliasa = tabula_dispersa_creare_chorda(ctx->piscina,
                                                    DXII);
        si (ctx->aliasa != NIHIL)
        {
            _aliasa_colligere(ctx, ctx->radix_expansa);
        }
    }
    si (ctx->aliasa == NIHIL)
    {
        redde NIHIL;
    }
    id.datum    = transclusio->valor->datum + I;
    id.mensura  = transclusio->valor->mensura - I;
    valor       = NIHIL;
    si (!tabula_dispersa_invenire(ctx->aliasa, id, &valor))
    {
        redde NIHIL;
    }
    redde (StmlNodus*)valor;
}

/* Liberi EFFECTIVI candidati (visio contenti - vide caput
 * sectionis). Fragmenta contenti recursione dissolvuntur; aliasa
 * contenti '<<#id>>' RESOLVUNTUR (communicatio lexematum =
 * repraesentatio, non contentum - decretum 2026-08-31; cap
 * profunditatis contra circulos, superatio = opaca tacite). */
interior b32
_liberi_effectivi (
    StmlMacroContextus* ctx,
    constans StmlNodus* nodus,
                   Xar* exitus,
                   i32  profunditas)
{
    i32 i;
    i32 num;

    si (nodus->liberi == NIHIL)
    {
        redde VERUM;
    }
    num = xar_numerus(nodus->liberi);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l =
            *(StmlNodus**)xar_obtinere(nodus->liberi, i);
        StmlNodus** cella;

        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (l->genus == STML_NODUS_TRANSCLUSIO)
        {
            StmlNodus* contentum;

            contentum = profunditas < XVI
                      ? _alias_resolvere(ctx, l) : NIHIL;
            si (   contentum != NIHIL
                && !_liberi_effectivi(ctx, contentum, exitus,
                                      profunditas + I))
            {
                redde FALSUM;
            }
            perge;
        }
        si (l->genus == STML_NODUS_ELEMENTUM)
        {
            si (l->attributum_titulus != NIHIL)
            {
                perge;
            }
            si (l->fragmentum)
            {
                si (   l->fragmentum_id                  != NIHIL
                    && l->fragmentum_id->mensura > ZEPHYRUM
                    && l->fragmentum_id->datum[ZEPHYRUM] == (i8)'@')
                {
                    perge;  /* spatium templi opacum */
                }
                si (!_liberi_effectivi(ctx, l, exitus,
                                       profunditas))
                {
                    redde FALSUM;
                }
                perge;  /* dissolutum - liberi eius iam additi */
            }
            si (_est_perspicuum(ctx, l->titulus))
            {
                perge;
            }
        }
        cella = (StmlNodus**)xar_addere(exitus);
        si (cella == NIHIL)
        {
            redde FALSUM;
        }
        *cella = l;
    }
    redde VERUM;
}

/* Attributum inscriptum per titulum (internati - punctator) */
interior StmlAttributum*
_exemplar_attributum (
    constans StmlNodus* nodus,
    constans    chorda* titulus)
{
    i32 i;
    i32 num;

    si (nodus->attributa == NIHIL)
    {
        redde NIHIL;
    }
    num = xar_numerus(nodus->attributa);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlAttributum* attr =
            (StmlAttributum*)xar_obtinere(nodus->attributa, i);

        si (attr != NIHIL && attr->titulus == titulus)
        {
            redde attr;
        }
    }
    redde NIHIL;
}

/* Copia nodi COMPARANDA (regula V, spec materia-sedes par. IV;
 * quaestio 01M2Q2BDH4). Aequalitas capturae iteratae CONTENTUM
 * confert, non formam auctoris: omissa sunt quae lector solum ad
 * octetos auctoris reddendos servat - spatia quattuor nodi et
 * spatia ante attributum (dispositio, quam congruentia numquam
 * legit), clausura anonyma '</>', forma capturae '(>' (liberi iam
 * in 'liberi'), indentatio multilineae. Sub TRANSPARENTIA etiam
 * attributa perspicua et liberi elementa tagi perspicui cum
 * subarbore tota (reference par. 19.4 'on both sides'). Manent:
 * tituli, valores, textus (spatia intra crudum incl.), crudus,
 * multilinea, fragmenta, commenta. Scriptura copiae non-pulchra
 * octetim confertur. */
interior StmlNodus*
_nodum_comparandum (
    StmlMacroContextus* ctx,
             StmlNodus* nodus)
{
    StmlNodus* copia;
          i32  i;

    copia = (StmlNodus*)piscina_allocare(ctx->piscina,
        magnitudo(StmlNodus));
    si (copia == NIHIL)
    {
        redde NIHIL;
    }
    *copia                     = *nodus;
    copia->spatia_ante         = NIHIL;
    copia->spatia_post         = NIHIL;
    copia->spatia_clausurae    = NIHIL;
    copia->spatia_intra_tagum  = NIHIL;
    copia->clausura_anonyma    = FALSUM;
    copia->captio_directio     = STML_CAPTIO_NIHIL;
    copia->captio_numerus      = ZEPHYRUM;
    copia->indentatio          = NIHIL;
    si (nodus->attributa != NIHIL)
    {
        copia->attributa = xar_creare(ctx->piscina,
            (i32)magnitudo(StmlAttributum));
        si (copia->attributa == NIHIL)
        {
            redde NIHIL;
        }
        per (i = ZEPHYRUM; i < xar_numerus(nodus->attributa); i++)
        {
            StmlAttributum* attributum = (StmlAttributum*)xar_obtinere(
                nodus->attributa, i);
            StmlAttributum* cella;

            si (   attributum == NIHIL
                || _est_perspicuum_attributum(ctx, attributum->titulus))
            {
                perge;
            }
            cella = (StmlAttributum*)xar_addere(copia->attributa);
            si (cella == NIHIL)
            {
                redde NIHIL;
            }
            *cella              = *attributum;
            cella->spatia_ante  = NIHIL;
        }
    }
    si (nodus->liberi != NIHIL)
    {
        copia->liberi = xar_creare(ctx->piscina,
            (i32)magnitudo(StmlNodus*));
        si (copia->liberi == NIHIL)
        {
            redde NIHIL;
        }
        per (i = ZEPHYRUM; i < xar_numerus(nodus->liberi); i++)
        {
            StmlNodus* liberum = *(StmlNodus**)xar_obtinere(
                nodus->liberi, i);
            StmlNodus*  exutum;
            StmlNodus** cella;

            si (   liberum          != NIHIL
                && liberum->genus   == STML_NODUS_ELEMENTUM
                && liberum->titulus != NIHIL
                && _est_perspicuum(ctx, liberum->titulus))
            {
                perge;
            }
            exutum = liberum != NIHIL ? _nodum_comparandum(ctx, liberum)
                                      : NIHIL;
            si (liberum != NIHIL && exutum == NIHIL)
            {
                redde NIHIL;
            }
            /* parens copiae: scriptor textus indentationem
             * multilineae ex parente legit (stml.c) */
            si (exutum != NIHIL)
            {
                exutum->parens = copia;
            }
            cella = (StmlNodus**)xar_addere(copia->liberi);
            si (cella == NIHIL)
            {
                redde NIHIL;
            }
            *cella = exutum;
        }
    }
    redde copia;
}

/* Ligamen ponere; nomen ITERATUM = aequalitas (regula V), numquam
 * re-ligatio. Gradus mixti (nodus contra valorem) = discrepantia.
 * Nodi per copias comparandas conferuntur (_nodum_comparandum). */
interior b32
_ligamen_ponere (
    StmlMacroContextus* ctx,
                   Xar* ligamina,
                chorda* titulus,
             StmlNodus* nodus,
                chorda* valor)
{
    StmlExemplarLigamen* lig;
                    i32  i;

    per (i = ZEPHYRUM; i < xar_numerus(ligamina); i++)
    {
        lig = (StmlExemplarLigamen*)xar_obtinere(ligamina, i);
        si (lig == NIHIL || lig->titulus != titulus)
        {
            perge;
        }
        si (nodus != NIHIL && lig->nodus != NIHIL)
        {
            StmlNodus* prior;
            StmlNodus* posterior;
               chorda  scriptura_prior;
               chorda  scriptura_posterior;

            prior      = _nodum_comparandum(ctx, lig->nodus);
            posterior  = _nodum_comparandum(ctx, nodus);
            si (prior == NIHIL || posterior == NIHIL)
            {
                redde FALSUM;
            }
            scriptura_prior = stml_scribere(prior, ctx->piscina,
                                            FALSUM);
            scriptura_posterior = stml_scribere(posterior,
                                                ctx->piscina, FALSUM);
            redde chorda_aequalis(scriptura_prior,
                                  scriptura_posterior);
        }
        si (valor != NIHIL && lig->valor != NIHIL)
        {
            redde valor == lig->valor;  /* internati */
        }
        redde FALSUM;  /* gradus mixti */
    }
    lig = (StmlExemplarLigamen*)xar_addere(ligamina);
    si (lig == NIHIL)
    {
        redde FALSUM;
    }
    lig->titulus  = titulus;
    lig->nodus    = nodus;
    lig->valor    = valor;
    redde VERUM;
}

/* Continuatio quaesitionis (retentatio, incrementum XXI,
 * 2026-09-08): status fratrum residuorum gradus cuiusque - liberis
 * formae gradus interioris omnibus congruentibus quaesitio in
 * fratribus gradus superioris pergit; superior NIHIL = congruentia
 * completa. Sine indice functionis: modus pergendi unus
 * (_fratres_congruere), ergo status solus copiatur. */
nomen structura LaxaContinuatio LaxaContinuatio;
structura LaxaContinuatio {
                Xar* effectivi_formae;  /* liberi formae */
                Xar* effectivi;         /* liberi candidati */
                i32  pi;                /* liberum formae proximum */
                i32  ci;                /* cursor candidati */
                b32  primum;            /* candidatus unus temptandus */
                                b32  strictus;          /* nullus saltus posthac */
                                i32  quaesitio;         /* 0 avida, I completa, II omnes */
    LaxaContinuatio* superior;          /* fratres gradus superioris */
};

interior b32
_laxa_congruere (
    StmlMacroContextus* ctx,
             StmlNodus* forma,
             StmlNodus* candidatus,
                   Xar* ligamina);

interior b32
_laxa_congruere_cont (
                       StmlMacroContextus* ctx,
                                StmlNodus* forma,
                                StmlNodus* candidatus,
                                      Xar* ligamina,
                                      i32  quaesitio,
                          LaxaContinuatio* continuatio);


interior b32
_fratres_congruere (
    StmlMacroContextus* ctx,
       LaxaContinuatio* status,
                   Xar* ligamina);

interior b32
_congruentiam_addere (
    StmlMacroContextus* ctx,
                   Xar* congruentiae,
             StmlNodus* nodus,
                   Xar* opus_ligamina);


/* ==================================================
 * Descensus '<**>' (axis descendens - decretum 2026-08-31):
 * involucrum existentiale plani exemplarium. Liberi formae '<**>'
 * e subsequentia fratrum SUBLATI - quisque = 'P alicubi infra me',
 * cursor immotus (lex corporis SINE signo verso: '<**>' = EXSTAT
 * infra, SINE = NON EXSTAT infra). Descensus positionalis =
 * compositio ('<**>' intra '<*>' in sede cursoris), numquam
 * primitivum.
 * ================================================== */

interior b32
_est_descensus (
    constans StmlNodus* nodus)
{
    redde    nodus->genus == STML_NODUS_ELEMENTUM
          && nodus->titulus != NIHIL
          && chorda_aequalis_literis(*nodus->titulus, "**");
}

/* Forma descensus: elementum UNUM nudum (NIHIL = malformatus -
 * probatio praeparationis XXV clamat, congruentia numquam tacet) */
interior StmlNodus*
_descensus_forma (
    constans StmlNodus* descensus)
{
      StmlNodus* forma;
            i32  i;
            i32  num;

    si (   descensus->attributa != NIHIL
        && xar_numerus(descensus->attributa) > ZEPHYRUM)
    {
        redde NIHIL;
    }
    forma = NIHIL;
    num   = descensus->liberi != NIHIL
          ? xar_numerus(descensus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(
            descensus->liberi, i);

        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (forma != NIHIL)
        {
            redde NIHIL;
        }
        forma = l;
    }
    si (forma == NIHIL || forma->genus != STML_NODUS_ELEMENTUM)
    {
        redde NIHIL;
    }
    redde forma;
}

/* Probatio praeparationis: descensus omnes formae validi (vitium
 * XXV CLARUM ante congruentiam ullam - numquam non-congruentia
 * tacita ex forma mala) */
interior b32
_descensus_probare (
    StmlMacroContextus* ctx,
             StmlNodus* forma,
                chorda* titulus)
{
    i32 i;
    i32 num;

    si (forma == NIHIL)
    {
        redde VERUM;
    }
    si (_est_descensus(forma) && _descensus_forma(forma) == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_DESCENSUS_MALFORMATUS,
                       forma, NIHIL, titulus);
        redde FALSUM;
    }
    num = forma->liberi != NIHIL
        ? xar_numerus(forma->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        si (!_descensus_probare(ctx,
                *(StmlNodus**)xar_obtinere(forma->liberi, i),
                titulus))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* Quaesitio existentialis: forma alicubi in nodo aut subarbore
 * eius? VISIO EADEM AC PETERE (lex una ambulatorum, ratificatio
 * 2026-08-31): commenta/transclusiones praeterita (aliasa non
 * descensa - ianua petere-per-alias ambobus simul), attributa-
 * elementa et spatium templi opaca, fragmenta contenti descensa,
 * perspicua NUMQUAM intrata. Exitus = descendens primus
 * COMPATIBILIS ordine documenti: temptatio cadens (etiam per
 * conflictum regulae V) ligamina truncat et pergit - iunctiones
 * sui profundae gratis. Exitus maturus (primo successu). */
interior b32
_alicubi_congruere (
    StmlMacroContextus* ctx,
             StmlNodus* forma,
             StmlNodus* nodus,
                   Xar* ligamina)
{
    i32 i;
    i32 num;

    si (nodus == NIHIL)
    {
        redde FALSUM;
    }
    si (   nodus->genus              == STML_NODUS_ELEMENTUM
        && !nodus->fragmentum
        && nodus->attributum_titulus == NIHIL
        && !_est_perspicuum(ctx, nodus->titulus))
    {
        i32 ante = xar_numerus(ligamina);

        si (_laxa_congruere(ctx, forma, nodus, ligamina))
        {
            redde VERUM;
        }
        xar_truncare(ligamina, ante);
    }
    si (nodus->liberi == NIHIL)
    {
        redde FALSUM;
    }
    num = xar_numerus(nodus->liberi);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l =
            *(StmlNodus**)xar_obtinere(nodus->liberi, i);

        si (   l        == NIHIL
            || l->genus == STML_NODUS_COMMENTUM
            || l->genus == STML_NODUS_TRANSCLUSIO)
        {
            perge;
        }
        si (l->genus == STML_NODUS_ELEMENTUM)
        {
            si (l->attributum_titulus != NIHIL)
            {
                perge;
            }
            si (   l->fragmentum
                && l->fragmentum_id                  != NIHIL
                && l->fragmentum_id->mensura > ZEPHYRUM
                && l->fragmentum_id->datum[ZEPHYRUM] == (i8)'@')
            {
                perge;  /* spatium templi opacum */
            }
            si (_est_perspicuum(ctx, l->titulus))
            {
                perge;
            }
        }
        si (_alicubi_congruere(ctx, forma, l, ligamina))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Liberi formae contra liberos effectivos candidati: subsequentia
 * ordinata, quaesitio COMPLETA primum a sinistra (retentatio,
 * incrementum XXI, 2026-09-08): liberum formae quodque candidatum
 * congruentem primum sumit, at libero posteriore cadente electio
 * prior retro tentatur - lectio proxima INTRA candidatum electum
 * (continuatio: liberi candidati electi contra liberos formae,
 * deinde fratres residui gradus cuiusque superioris; defectu
 * illorum electio interior proxima), deinde candidatus proximus.
 * Ubi cursus avidus succedebat semita eadem prima invenitur -
 * exitus idem; congruentiae novae solum ubi avidus cadebat.
 * Electio prior MANET dum impletio ulla exstat (primum a
 * sinistra, non proximum: proximitas = cursus strictus). Regula V
 * per retentationem servata: temptatio cadens ligamina sua
 * truncat, captura nominis iterati in lectione retentata denuo
 * ligatur. Saltus liberi. Liberi '<**>' e subsequentia SUBLATI
 * (existentiales, primus compatibilis, NON retentati - vide caput
 * descensus supra). Matcher numquam retro tollit - vocans truncat.
 * CURSUS FRATRUM (2026-09-07, incrementum XX): initium = index
 * liberi candidati unde cursor incipit; primum_fixum = liberum
 * formae ordinarium PRIMUM candidatum 'initium' ipsum congruere
 * debet (nullus saltus ante initium) - cetera saltibus ut semper.
 * Vocans (_exemplar_petere sub cursus="fratrum") initium quodque
 * temptat: congruentia una per initium. continuatio = fratres
 * residui gradus superioris (NIHIL in radice: congruentia
 * completa). */
interior b32
_laxa_liberos_congruere_ab (
                       StmlMacroContextus* ctx,
                                StmlNodus* forma,
                                StmlNodus* candidatus,
                                      Xar* ligamina,
                                      i32  initium,
                                      b32  primum_fixum,
                                                         b32  strictus,
                   i32  quaesitio,
       LaxaContinuatio* continuatio)
{
    LaxaContinuatio status;


    si (   forma->liberi              == NIHIL
        || xar_numerus(forma->liberi) == ZEPHYRUM)
    {
        /* nihil scriptum = nihil requisitum: fratres superiores */
        si (continuatio == NIHIL)
        {
            redde VERUM;
        }
        redde _fratres_congruere(ctx, continuatio, ligamina);
    }
    status.effectivi        = xar_creare(ctx->piscina,
                                         magnitudo(StmlNodus*));
    status.effectivi_formae = xar_creare(ctx->piscina,
                                         magnitudo(StmlNodus*));
    si (   status.effectivi        == NIHIL
        || status.effectivi_formae == NIHIL
        || !_liberi_effectivi(ctx, candidatus, status.effectivi,
                              ZEPHYRUM)
        || !_liberi_effectivi(ctx, forma, status.effectivi_formae,
                              ZEPHYRUM))
    {
        redde FALSUM;
    }
    /* caecitas SYMMETRICA: perspicua/trivia in FORMA quoque
     * cadunt - forma ex captura splicata (pons SINE) trivia fert
     * quae candidatus effectivus numquam praebet; asymmetria =
     * congruentia numquam possibilis, silentio */
    status.pi            = ZEPHYRUM;
    status.ci            = initium;
    status.primum        = primum_fixum;
        status.strictus  = strictus;
    status.quaesitio     = quaesitio;
    status.superior      = continuatio;

    redde _fratres_congruere(ctx, &status, ligamina);
}

/* Gradus quaesitionis unus: liberum formae status->pi contra
 * candidatos a status->ci (candidatus unus si status->primum);
 * congruente libero quaesitio per continuationem pergit (liberi
 * eius, deinde fratres residui - status proximus per valorem, ergo
 * status vocantis retentationi intactus); gradu completo fratres
 * gradus superioris aut, superiore nullo, congruentia tota. */
interior b32
_fratres_congruere (
    StmlMacroContextus* ctx,
       LaxaContinuatio* status,
                   Xar* ligamina)
{
    LaxaContinuatio  proximus;
          StmlNodus* pf;
                i32  pnum;
                i32  cnum;
                i32  pi;
                i32  ci;

    pnum  = xar_numerus(status->effectivi_formae);
    cnum  = xar_numerus(status->effectivi);
    pi    = status->pi;
    pf    = NIHIL;
    dum (pi < pnum)
    {
        pf = *(StmlNodus**)xar_obtinere(status->effectivi_formae, pi);
        si (pf != NIHIL && pf->genus != STML_NODUS_COMMENTUM)
        {
            frange;
        }
        pf = NIHIL;
        pi++;
    }
        si (pf == NIHIL)
        {
        /* gradus completus: fratres superiores aut congruentia tota */
        si (status->superior == NIHIL)
        {
            /* quaesitio OMNES (radix sola: gradus interiores I
             * ferunt): completio haec ordo suus, quaesitio pergit -
             * FALSUM electiones priores retro tentat */
            si (   status->quaesitio       == (i32)II
                && ctx->omnes_congruentiae != NIHIL)
            {
                si (!_congruentiam_addere(ctx, ctx->omnes_congruentiae,
                                          ctx->omnes_radix, ligamina))
                {
                    ctx->omnes_defectus = VERUM;
                }
                redde FALSUM;
            }
            redde VERUM;
        }
        redde _fratres_congruere(ctx, status->superior, ligamina);
        }

    proximus     = *status;
    proximus.pi  = pi + I;
    si (_est_descensus(pf))
    {
        /* existentiale SUBLATUM e subsequentia: P alicubi infra
         * candidatum, cursor immotus (ordo inter ordinarios
         * intactus), primus compatibilis, non retentatus */
        StmlNodus* forma_d = _descensus_forma(pf);
              b32  inventum;
              i32  di;

        si (forma_d == NIHIL)
        {
            redde FALSUM;  /* XXV praeparatione iam positum */
        }
        inventum = FALSUM;
        per (di = ZEPHYRUM; di < cnum; di++)
        {
            StmlNodus* cd =
                *(StmlNodus**)xar_obtinere(status->effectivi, di);

            si (   cd != NIHIL
                && _alicubi_congruere(ctx, forma_d, cd, ligamina))
            {
                inventum = VERUM;
                frange;
            }
        }
        si (!inventum)
        {
            redde FALSUM;
        }
        /* cursor immotus, lex candidati unius immota */
        redde _fratres_congruere(ctx, &proximus, ligamina);
    }
    /* strictus (cursus="strictus", 2026-09-07): liberi sequentes
     * quoque candidatum PROXIMUM solum temptant - nullus saltus
     * (vicinitas: 'to' + verbum, determinans + substantivum) */
        proximus.primum  = status->strictus;
    ci                   = status->ci;
    si (!status->quaesitio)
    {
        /* LEX AVIDA (defalta, mensurata 2026-09-08): candidatus
         * congruens PRIMUS consumitur - lectio prima intra eum -
         * numquam retro; libero posteriore cadente gradus totus
         * cadit. Oratio: quaesitio completa sub regulis casus
         * litteralibus casum Senecae/chartarum -4/-3/-2 et
         * ligationem chartarum -5/-3 deprimebat - lectio PRIMA per
         * casum prior informans est (regula casus sequentis ante
         * lectionem rariorem casus prioris). Retentatio =
         * quaesitio="completa" per EXEMPLAR. */
        dum (ci < cnum)
        {
            StmlNodus* cc =
                *(StmlNodus**)xar_obtinere(status->effectivi, ci);
                  i32 ante = xar_numerus(ligamina);

            ci++;
            proximus.ci = ci;
            si (_laxa_congruere(ctx, pf, cc, ligamina))
            {
                redde _fratres_congruere(ctx, &proximus, ligamina);
            }
            xar_truncare(ligamina, ante);
            si (status->primum)
            {
                frange;  /* initium fixum: candidatus unus temptatur */
            }
        }
        redde FALSUM;
    }
    /* quaesitio COMPLETA (retentatio) */
    dum (ci < cnum)
    {
        StmlNodus* cc =
            *(StmlNodus**)xar_obtinere(status->effectivi, ci);
              i32 ante = xar_numerus(ligamina);

        ci++;
        proximus.ci = ci;
        si (_laxa_congruere_cont(ctx, pf, cc, ligamina, VERUM,
                                 &proximus))
        {
            redde VERUM;
        }
        xar_truncare(ligamina, ante);
        si (status->primum)
        {
            frange;  /* initium fixum: candidatus unus temptatur */
        }
    }
    redde FALSUM;
}

/* Congruentia laxa CAPITIS nodi unius (vide caput sectionis):
 * textus/transclusio tota (folia), elementum = tag + attributa cum
 * capturis, liberi NON tanguntur (cursus fratrum liberos per initium
 * temptat - _exemplar_petere) */
interior b32
_laxa_caput_congruere (
    StmlMacroContextus* ctx,
             StmlNodus* forma,
             StmlNodus* candidatus,
                   Xar* ligamina)
{
    si (forma->genus == STML_NODUS_TEXTUS)
    {
        si (   candidatus->genus != STML_NODUS_TEXTUS
            || forma->valor      == NIHIL
            || candidatus->valor == NIHIL)
        {
            redde FALSUM;
        }
        /* '$x' totus = captura textus (scalaris) */
        si (   forma->valor->mensura > I
            && forma->valor->datum[ZEPHYRUM] == (i8)'$')
        {
            chorda  pars;
            chorda* titulus_capturae;

            pars.datum        = forma->valor->datum + I;
            pars.mensura      = forma->valor->mensura - I;
            titulus_capturae  = chorda_internare(ctx->intern, pars);
            si (titulus_capturae == NIHIL)
            {
                redde FALSUM;
            }
            redde _ligamen_ponere(ctx, ligamina, titulus_capturae,
                                  NIHIL, candidatus->valor);
        }
        redde chorda_aequalis(*forma->valor, *candidatus->valor);
    }
    si (forma->genus == STML_NODUS_TRANSCLUSIO)
    {
        redde candidatus->genus == STML_NODUS_TRANSCLUSIO
            && forma->valor != NIHIL
            && candidatus->valor != NIHIL
            && chorda_aequalis(*forma->valor, *candidatus->valor);
    }
    si (   forma->genus      != STML_NODUS_ELEMENTUM
        || candidatus->genus != STML_NODUS_ELEMENTUM)
    {
        redde FALSUM;
    }
    si (   candidatus->fragmentum
        || candidatus->attributum_titulus != NIHIL
        || forma->titulus                 == NIHIL
        || candidatus->titulus            == NIHIL)
    {
        redde FALSUM;
    }
    /* tag: '<*>' = elementum quodlibet; alioquin punctator (internum
     * unum per catenam - arbor formae et candidati idem internum) */
    si (   !chorda_aequalis_literis(*forma->titulus, "*")
        && forma->titulus != candidatus->titulus)
    {
        redde FALSUM;
    }
    /* attributa formae: scripta = requisita, omissa = libera */
    si (forma->attributa != NIHIL)
    {
        i32 i;
        i32 num = xar_numerus(forma->attributa);

        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlAttributum* fa =
                (StmlAttributum*)xar_obtinere(forma->attributa, i);
            StmlAttributum* ca;

            si (fa == NIHIL || fa->titulus == NIHIL)
            {
                perge;
            }
            /* caecitas attributorum (TRANSPARENTIA attributa=):
             * provenientia in formis splicatis littera non fit */
            si (_est_perspicuum_attributum(ctx, fa->titulus))
            {
                perge;
            }
            /* '$x' booleanum = captura NODI */
            si (   fa->titulus->mensura > I
                && fa->titulus->datum[ZEPHYRUM] == (i8)'$')
            {
                chorda  pars;
                chorda* titulus_capturae;

                pars.datum    = fa->titulus->datum + I;
                pars.mensura  = fa->titulus->mensura - I;
                titulus_capturae = chorda_internare(ctx->intern,
                                                    pars);
                si (   titulus_capturae == NIHIL
                    || !_ligamen_ponere(ctx, ligamina,
                            titulus_capturae, candidatus, NIHIL))
                {
                    redde FALSUM;
                }
                perge;
            }
            /* valor '$x' = captura VALORIS attributi */
            si (   fa->valor                  != NIHIL
                && fa->valor->mensura > I
                && fa->valor->datum[ZEPHYRUM] == (i8)'$')
            {
                chorda  pars;
                chorda* titulus_capturae;

                ca = _exemplar_attributum(candidatus, fa->titulus);
                si (ca == NIHIL || ca->valor == NIHIL)
                {
                    redde FALSUM;  /* scriptum = requisitum */
                }
                pars.datum    = fa->valor->datum + I;
                pars.mensura  = fa->valor->mensura - I;
                titulus_capturae = chorda_internare(ctx->intern,
                                                    pars);
                si (   titulus_capturae == NIHIL
                    || !_ligamen_ponere(ctx, ligamina,
                            titulus_capturae, NIHIL, ca->valor))
                {
                    redde FALSUM;
                }
                perge;
            }
            /* littera: adsit et aequet */
            ca = _exemplar_attributum(candidatus, fa->titulus);
            si (ca == NIHIL)
            {
                redde FALSUM;
            }
            si ((fa->valor != NIHIL) != (ca->valor != NIHIL))
            {
                redde FALSUM;
            }
            si (   fa->valor != NIHIL
                && !chorda_aequalis(*fa->valor, *ca->valor))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* Congruentia laxa nodi unius: caput, deinde liberi (subsequentia
 * ordinata a liberis primis) cum continuatione - liberis omnibus
 * congruentibus quaesitio in fratribus gradus superioris pergit */
interior b32
_laxa_congruere_cont (
                       StmlMacroContextus* ctx,
                                StmlNodus* forma,
                                StmlNodus* candidatus,
                                      Xar* ligamina,
                                      i32  quaesitio,
                          LaxaContinuatio* continuatio)
{
    redde _laxa_caput_congruere(ctx, forma, candidatus, ligamina)
        && _laxa_liberos_congruere_ab(ctx, forma, candidatus, ligamina,
                                      ZEPHYRUM, FALSUM, FALSUM,
                                      quaesitio, continuatio);
}

/* forma classica: sine continuatione (existentiale '<**>', nodus
 * sine cursu in _exemplar_petere, congruentia tota in radice) */
interior b32
_laxa_congruere (
    StmlMacroContextus* ctx,
             StmlNodus* forma,
             StmlNodus* candidatus,
                   Xar* ligamina)
{
        redde _laxa_congruere_cont(ctx, forma, candidatus, ligamina,
                               FALSUM, NIHIL);
}

/* congruentiam registrare: ligamina laboris in copiam novam, radix =
 * nodus. FALSUM = memoria. */
interior b32
_congruentiam_addere (
    StmlMacroContextus* ctx,
                   Xar* congruentiae,
             StmlNodus* nodus,
                   Xar* opus_ligamina)
{
     StmlExemplarCongruentia* con;
                         Xar* ligamina;
                         i32  i;
                         i32  num;

    ligamina = xar_creare(ctx->piscina,
                          magnitudo(StmlExemplarLigamen));
    si (ligamina == NIHIL)
    {
        redde FALSUM;
    }
    num = xar_numerus(opus_ligamina);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlExemplarLigamen* cella =
            (StmlExemplarLigamen*)xar_addere(ligamina);

        si (cella == NIHIL)
        {
            redde FALSUM;
        }
        *cella = *(StmlExemplarLigamen*)xar_obtinere(opus_ligamina, i);
    }
    con = (StmlExemplarCongruentia*)xar_addere(congruentiae);
    si (con == NIHIL)
    {
        redde FALSUM;
    }
    con->radix     = nodus;
    con->ligamina  = ligamina;
    redde VERUM;
}

/* liberum ordinarium formae: non commentum, non '<**>' (cursus
 * fratrum sine eo nihil percurrit - vitium clarum) */
interior b32
_liberum_ordinarium_habere (
    constans StmlNodus* forma)
{
    i32 i;
    i32 num = forma->liberi != NIHIL ? xar_numerus(forma->liberi)
        : ZEPHYRUM;

    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(forma->liberi, i);

        si (   l != NIHIL && l->genus != STML_NODUS_COMMENTUM
            && !_est_descensus(l))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Applicatio: temptatio ad hunc nodum, deinde (fluitans) descensus
 * in subarbores contenti. opus_ligamina = Xar laboris (truncatur
 * ante quamque temptationem); successu ligamina in copiam NOVAM
 * copiantur. cursus_fratrum (incrementum XX, 2026-09-07): capite
 * congruente liberi formae ab INITIO QUOQUE liberorum candidati
 * temptantur (primus fixus, ceteri saltibus) - congruentia UNA PER
 * INITIUM, radix communis (nodus), capturae capitis servatae. Sine
 * eo: congruentia una avida per nodum (par unum per parentem -
 * inventum orationis T17). FALSUM = defectus memoriae solum. */
interior b32
_exemplar_petere (
                       StmlMacroContextus* ctx,
                                StmlNodus* forma,
                                StmlNodus* nodus,
                                      b32  ancorata,
                                      Xar* congruentiae,
                                      Xar* opus_ligamina,
                                      b32  cursus_fratrum,
                                                         b32  cursus_strictus,
                   i32  quaesitio)
{
    i32 i;
    i32 num;


    si (nodus == NIHIL)
    {
        redde VERUM;
    }

    si (   nodus->genus              == STML_NODUS_ELEMENTUM
        && !nodus->fragmentum
        && nodus->attributum_titulus == NIHIL
        && !_est_perspicuum(ctx, nodus->titulus))
    {
                xar_truncare(opus_ligamina, ZEPHYRUM);
        si (quaesitio == (i32)II)
        {
            /* omnes: ordines intra quaesitionem adduntur (radix) */
            ctx->omnes_congruentiae  = congruentiae;
            ctx->omnes_radix         = nodus;
            ctx->omnes_defectus      = FALSUM;
        }
        si (cursus_fratrum)
        {
            si (_laxa_caput_congruere(ctx, forma, nodus, opus_ligamina))
            {
                Xar* effectivi = xar_creare(ctx->piscina,
                                            magnitudo(StmlNodus*));
                i32 ante       = xar_numerus(opus_ligamina);
                i32 cnum;
                i32 initium;

                si (   effectivi == NIHIL
                    || !_liberi_effectivi(ctx, nodus, effectivi,
                                          ZEPHYRUM))
                {
                    redde FALSUM;
                }
                cnum = xar_numerus(effectivi);
                per (initium = ZEPHYRUM; initium < cnum; initium++)
                {
                    xar_truncare(opus_ligamina, ante);
                                        si (   _laxa_liberos_congruere_ab(ctx,
                                            forma, nodus,
                                                                           opus_ligamina,
                                                                           initium,
                                                                           VERUM,
                                            cursus_strictus, quaesitio,
                                            NIHIL)


                                            && !_congruentiam_addere(ctx,
                                            congruentiae,
                                            nodus, opus_ligamina))
                                        {
                        redde FALSUM;
                                        }
                }
            }
        }
                        alioquin si (   _laxa_congruere_cont(ctx, forma,
                                     nodus,
                                             opus_ligamina, quaesitio,
                                             NIHIL)
                                     && !_congruentiam_addere(ctx,
                                     congruentiae, nodus,
                                              opus_ligamina))
        {
            redde FALSUM;
        }
        si (quaesitio == (i32)II)
        {
            ctx->omnes_congruentiae  = NIHIL;
            ctx->omnes_radix         = NIHIL;
            si (ctx->omnes_defectus)
            {
                redde FALSUM;
            }
        }
    }

    /* ancorata: radix scopi sola - descensus solum dum nodus
     * elementum nondum est (involucrum documenti) */
    si (ancorata && nodus->genus == STML_NODUS_ELEMENTUM)
    {
        redde VERUM;
    }
    si (nodus->liberi == NIHIL)
    {
        redde VERUM;
    }
    num = xar_numerus(nodus->liberi);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l =
            *(StmlNodus**)xar_obtinere(nodus->liberi, i);

        si (   l        == NIHIL
            || l->genus == STML_NODUS_COMMENTUM
            || l->genus == STML_NODUS_TRANSCLUSIO)
        {
            perge;
        }
        si (l->genus == STML_NODUS_ELEMENTUM)
        {
            si (l->attributum_titulus != NIHIL)
            {
                perge;
            }
            si (   l->fragmentum
                && l->fragmentum_id                  != NIHIL
                && l->fragmentum_id->mensura > ZEPHYRUM
                && l->fragmentum_id->datum[ZEPHYRUM] == (i8)'@')
            {
                perge;  /* spatium templi opacum */
            }
            si (_est_perspicuum(ctx, l->titulus))
            {
                perge;
            }
        }
                si (!_exemplar_petere(ctx, forma, l, ancorata,
                    congruentiae,
                              opus_ligamina, cursus_fratrum,
                              cursus_strictus, quaesitio))

                {
            redde FALSUM;
                }
    }
    redde VERUM;
}

interior StmlExemplarRelatio*
_relationem_invenire (
    StmlMacroContextus* ctx,
                chorda* titulus)
{
    i32 i;

    si (ctx->relationes == NIHIL)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < xar_numerus(ctx->relationes); i++)
    {
        StmlExemplarRelatio* rel =
            (StmlExemplarRelatio*)xar_obtinere(ctx->relationes, i);

        si (rel != NIHIL && rel->titulus == titulus)
        {
            redde rel;
        }
    }
    redde NIHIL;
}

/* Lex extensionis (decretum 2026-08-31): ordines TABULATA sunt -
 * ordo novus capturas ordinis fontis HEREDITAT (hereditatae
 * primae, propriae post), ergo capturae per catenam accumulantur
 * et tabula PER omnia accumulata fert. Titulus proprius qui
 * hereditatum iterat = COLLISIO CLARA (XXII) - correlatio ponti
 * '&@n;' pertinet, numquam iterationi fortuitae. Propria inter
 * se non iudicantur (regula V intra formam unam iam regit). */
interior b32
_ligamina_hereditare (
         StmlMacroContextus* ctx,
                  StmlNodus* origo,
                        Xar* hereditanda,
    StmlExemplarCongruentia* ordo_novus)
{
    Xar* mixta;
    i32  num_hereditatae;
    i32  i;

    mixta = xar_creare(ctx->piscina,
                       magnitudo(StmlExemplarLigamen));
    si (mixta == NIHIL)
    {
        redde FALSUM;
    }
    num_hereditatae = xar_numerus(hereditanda);
    per (i = ZEPHYRUM; i < num_hereditatae; i++)
    {
        StmlExemplarLigamen* vetus =
            (StmlExemplarLigamen*)xar_obtinere(hereditanda, i);
        StmlExemplarLigamen* cella;

        si (vetus == NIHIL)
        {
            perge;
        }
        cella = (StmlExemplarLigamen*)xar_addere(mixta);
        si (cella == NIHIL)
        {
            redde FALSUM;
        }
        *cella = *vetus;
    }
    num_hereditatae = xar_numerus(mixta);
    si (ordo_novus->ligamina != NIHIL)
    {
        i32 num_propria = xar_numerus(ordo_novus->ligamina);
        i32 j;

        per (i = ZEPHYRUM; i < num_propria; i++)
        {
            StmlExemplarLigamen* proprium =
                (StmlExemplarLigamen*)xar_obtinere(
                    ordo_novus->ligamina, i);
            StmlExemplarLigamen* cella;

            si (proprium == NIHIL)
            {
                perge;
            }
            per (j = ZEPHYRUM; j < num_hereditatae; j++)
            {
                StmlExemplarLigamen* h =
                    (StmlExemplarLigamen*)xar_obtinere(mixta, j);

                si (h != NIHIL && h->titulus == proprium->titulus)
                {
                    _vitium_ponere(ctx,
                                   STML_EXPANSIO_CAPTURA_COLLISA,
                                   origo, NIHIL,
                                   proprium->titulus);
                    redde FALSUM;
                }
            }
            cella = (StmlExemplarLigamen*)xar_addere(mixta);
            si (cella == NIHIL)
            {
                redde FALSUM;
            }
            *cella = *proprium;
        }
    }
    ordo_novus->ligamina = mixta;
    redde VERUM;
}

/* Nucleus gradus exemplaris: modus/ancorata/forma legere,
 * congruentias super fontem colligere, modum applicare. Communis
 * inter EXEMPLAR nominatum (fons = de= resolutum aut NIHIL = radix
 * expansa) et gradus CATENAE (fons = relatio gradus prioris
 * filata). 'titulus' nuntiis vitiorum solis servit. */
interior b32
_exemplar_nucleus (
    StmlMacroContextus*  ctx,
             StmlNodus*  nodus,
                   Xar*  fons,
                   i32   stratum,
                   i32   tectum,
                chorda*  titulus,
                   Xar** exitus)
{
                                        chorda* modus;
                                        chorda* radix_regula;
                                     StmlNodus* forma;
                                           Xar* congruentiae;
                                           Xar* opus;
                                           b32  ancorata;
                                           b32  retinens;
                                           b32  pons;
                                        chorda* cursus_regula;
                                           b32  cursus_fratrum;
                                           b32  cursus_strictus;
                                                            chorda* quaesitio_regula;
                       i32  quaesitio;
                                           i32  i;
                                           i32  num;


    *exitus  = NIHIL;
    modus    = stml_attributum_capere(nodus, "modus");
    si (   modus != NIHIL
        && !chorda_aequalis_literis(*modus, "omnia")
        && !chorda_aequalis_literis(*modus, "unum")
        && !chorda_aequalis_literis(*modus, "primum")
        && !chorda_aequalis_literis(*modus, "optional"))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, modus);
        redde FALSUM;
    }
    /* retentio radicis (decretum 2026-08-31): 'radix="fontis"' =
     * ordines exeuntes radicem ordinis INTRANTIS servant (radix
     * congruentiae ipsius solum per capturam claram superstes -
     * lex decreti speculata). Pluralitas in scopo uno: ordines
     * radicem communicare possunt. Sine ordine intrante (scopus
     * documenti) retinendum nihil est - vitium clarum. */
    radix_regula = stml_attributum_capere(nodus, "radix");
    si (   radix_regula != NIHIL
        && !chorda_aequalis_literis(*radix_regula, "fontis"))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, radix_regula);
        redde FALSUM;
    }
    retinens = radix_regula != NIHIL;
    si (retinens && fons == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, radix_regula);
        redde FALSUM;
    }
    ancorata = stml_attributum_capere(nodus, "ancorata") != NIHIL;
    /* cursus fratrum (incrementum XX, 2026-09-07): 'fratrum' solum -
     * liberi formae ab initio quoque liberorum candidati, congruentia
     * una per initium (par quodque per parentem, non unum avidum);
     * 'strictus' (sine saltibus) RESERVATUS - valor alius vitium
     * clarum */
    cursus_regula = stml_attributum_capere(nodus, "cursus");
    si (   cursus_regula != NIHIL
        && !chorda_aequalis_literis(*cursus_regula, "fratrum")
        && !chorda_aequalis_literis(*cursus_regula, "strictus"))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, cursus_regula);
        redde FALSUM;
    }
        cursus_fratrum  = cursus_regula != NIHIL;
    cursus_strictus = cursus_regula != NIHIL
        && chorda_aequalis_literis(*cursus_regula, "strictus");
    /* quaesitio completa (retentatio, incrementum XXI, 2026-09-08):
     * 'completa' solum - liberum formae posterius cadens electionem
     * prioris retro tentat (lectio proxima intra candidatum, deinde
     * candidatus proximus); sine eo lex avida (defalta mensurata).
     * Valor alius vitium clarum. */
        quaesitio_regula = stml_attributum_capere(nodus, "quaesitio");
    si (   quaesitio_regula != NIHIL
        && !chorda_aequalis_literis(*quaesitio_regula, "completa")
        && !chorda_aequalis_literis(*quaesitio_regula, "omnes"))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, quaesitio_regula);
        redde FALSUM;
    }
    /* 'omnes' (incrementum XXI b): completio QUAEQUE per initium ordo
     * suus (lectio quaeque cum socio quoque) - electio inter eos
     * consumentis (oratio: politica parium, proximus primus) */
    quaesitio = quaesitio_regula == NIHIL ? ZEPHYRUM
        : chorda_aequalis_literis(*quaesitio_regula, "omnes") ? (i32)II
        : (i32)I;


    /* corpus: elementum UNUM (spec par. 2.4 - corpus silvestre sub
     * applicatione fluitanti clarum, alternativis nominatis) */
    forma = NIHIL;
    num   = nodus->liberi != NIHIL
          ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(nodus->liberi, i);

        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (forma != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_CORPUS_SILVESTRE,
                           nodus, NIHIL, NIHIL);
            redde FALSUM;
        }
        forma = l;
    }
    si (forma == NIHIL || forma->genus != STML_NODUS_ELEMENTUM)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_CORPUS_SILVESTRE, nodus,
                       NIHIL, NIHIL);
        redde FALSUM;
    }
    si (!_descensus_probare(ctx, forma, titulus))
    {
        redde FALSUM;
    }
    /* uniformitas pontis: referentia in forma = impletio per
     * ordinem (gradus positivus correlatus); sine ordinibus
     * implendum nihil est - vitium clarum */
    /* cursus sine liberis ordinariis: nihil percurrendum - clarum */
    si (cursus_fratrum && !_liberum_ordinarium_habere(forma))
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, cursus_regula);
        redde FALSUM;
    }
    pons = _formam_pontem_habere(forma);
    si (pons && fons == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, titulus);
        redde FALSUM;
    }

    congruentiae = xar_creare(ctx->piscina,
                              magnitudo(StmlExemplarCongruentia));
    opus = xar_creare(ctx->piscina,
                      magnitudo(StmlExemplarLigamen));
    si (congruentiae == NIHIL || opus == NIHIL)
    {
        redde FALSUM;
    }

    si (fons != NIHIL)
    {
        num = xar_numerus(fons);
        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlExemplarCongruentia* ordo =
                (StmlExemplarCongruentia*)xar_obtinere(fons, i);
            i32 ante;
            i32 j;

            si (ordo == NIHIL)
            {
                perge;
            }
            ante = xar_numerus(congruentiae);
            {
                StmlNodus* forma_ordinis = forma;

                si (pons)
                {
                    forma_ordinis = _corpus_ordini_implere(ctx,
                        nodus, ordo, stratum, tectum, titulus,
                        STML_EXPANSIO_EXEMPLAR_MALFORMATUM);
                    si (forma_ordinis == NIHIL)
                    {
                        redde FALSUM;
                    }
                }
                                si (!_exemplar_petere(ctx,
                                    forma_ordinis,
                                    ordo->radix, ancorata, congruentiae,
                                    opus,
                                    cursus_fratrum, cursus_strictus,
                                    quaesitio))

                                {
                    redde FALSUM;
                                }
            }
            /* lex extensionis: ordines novi capturas fontis
             * hereditant (vide _ligamina_hereditare); sub
             * retentione radix fontis quoque servatur */
            si (   !retinens
                && (   ordo->ligamina == NIHIL
                    || xar_numerus(ordo->ligamina) == ZEPHYRUM))
            {
                perge;
            }
            per (j = ante; j < xar_numerus(congruentiae); j++)
            {
                StmlExemplarCongruentia* novus =
                    (StmlExemplarCongruentia*)xar_obtinere(
                        congruentiae, j);

                si (novus == NIHIL)
                {
                    perge;
                }
                si (retinens)
                {
                    novus->radix = ordo->radix;
                }
                si (   ordo->ligamina != NIHIL
                    && xar_numerus(ordo->ligamina) > ZEPHYRUM
                    && !_ligamina_hereditare(ctx, nodus,
                           ordo->ligamina, novus))
                {
                    redde FALSUM;
                }
            }
        }
    }
    alioquin si (ctx->radix_expansa != NIHIL)
    {
        /* scopus defaltus: arbor expansa PARTIALIS = contentum
         * supra (lex stratorum per constructionem) */
                si (!_exemplar_petere(ctx, forma, ctx->radix_expansa,
                              ancorata, congruentiae, opus,
                              cursus_fratrum, cursus_strictus,
                              quaesitio))

                {
            redde FALSUM;
                }
    }

    /* modus (spec par. 2.3): defaltus omnia; unum/optional CLARE */
    num = xar_numerus(congruentiae);
    si (   modus != NIHIL && chorda_aequalis_literis(*modus, "unum")
        && num   != I)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_UNUM_VIOLATUM, nodus,
                       NIHIL, titulus);
        redde FALSUM;
    }
    si (   modus != NIHIL
        && chorda_aequalis_literis(*modus, "optional")
        && num > I)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_OPTIONAL_MULTIPLEX,
                       nodus, NIHIL, titulus);
        redde FALSUM;
    }
    si (   modus != NIHIL
        && chorda_aequalis_literis(*modus, "primum")
        && num > I)
    {
        xar_truncare(congruentiae, I);
    }
    *exitus = congruentiae;
    redde VERUM;
}

/* EXEMPLAR implere (gradu documenti): congruentias colligere,
 * modum applicare, relationem registrare. Nodus CONSUMITUR -
 * numquam emissus (invariatum spec par. 0). */
interior b32
_exemplar_implere (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum)
{
                    chorda* output;
                    chorda* de;
                    chorda* output_internatum;
                       Xar* fons;
                       Xar* congruentiae;
       StmlExemplarRelatio* rel;

    output = stml_attributum_capere(nodus, "output");
    si (   output                  == NIHIL || output->mensura < II
        || output->datum[ZEPHYRUM] != (i8)'$')
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_SINE_EXITU,
                       nodus, NIHIL, output);
        redde FALSUM;
    }
    output_internatum = chorda_internare(ctx->intern, *output);
    si (output_internatum == NIHIL)
    {
        redde FALSUM;
    }
    si (_relationem_invenire(ctx, output_internatum) != NIHIL)
    {
        /* adsignatio unica (strata) - nomen bis ligatum */
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, output_internatum);
        redde FALSUM;
    }

    fons  = NIHIL;
    de    = stml_attributum_capere(nodus, "de");
    si (de != NIHIL)
    {
        chorda* de_internatum;

        si (de->mensura < II || de->datum[ZEPHYRUM] != (i8)'$')
        {
            _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                           nodus, NIHIL, de);
            redde FALSUM;
        }
        de_internatum = chorda_internare(ctx->intern, *de);
        rel = de_internatum != NIHIL
            ? _relationem_invenire(ctx, de_internatum) : NIHIL;
        si (rel == NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_SCOPUS_IGNOTUS,
                           nodus, NIHIL, de);
            redde FALSUM;
        }
        rel->consumpta  = VERUM;
        fons            = rel->congruentiae;
    }

    si (!_exemplar_nucleus(ctx, nodus, fons, stratum, tectum,
                           output_internatum, &congruentiae))
    {
        redde FALSUM;
    }
    _indago_literis(ctx, "EXEMPLAR ");
    _indago_chordam(ctx, output_internatum);
    si (de != NIHIL)
    {
        _indago_literis(ctx, " (de ");
        _indago_chordam(ctx, de);
        _indago_literis(ctx, " ");
        _indago_numerum(ctx, fons != NIHIL
                             ? xar_numerus(fons) : ZEPHYRUM);
        _indago_literis(ctx, ")");
    }
    alioquin
    {
        _indago_literis(ctx, " (radix)");
    }
    _indago_literis(ctx, ": ordines ");
    _indago_numerum(ctx, xar_numerus(congruentiae));
    _indago_capturas(ctx, congruentiae);

    si (ctx->relationes == NIHIL)
    {
        ctx->relationes = xar_creare(
            ctx->piscina, magnitudo(StmlExemplarRelatio));
        si (ctx->relationes == NIHIL)
        {
            redde FALSUM;
        }
    }
    rel = (StmlExemplarRelatio*)xar_addere(ctx->relationes);
    si (rel == NIHIL)
    {
        redde FALSUM;
    }
    rel->titulus       = output_internatum;
    rel->congruentiae  = congruentiae;
    rel->origo         = nodus;
    rel->consumpta     = FALSUM;
    redde VERUM;
}

/* Corpus catenae processare: liberos ambulare, nexus ordine
 * filare. Fragmenta DISSOLVUNTUR (saccharum '<(>' = ornamentum,
 * numquam onus - ratificatio V), commenta et definitiones
 * praetermissa (praetransitus definitiones iam collegit),
 * vocationes sub PORTATIONE instantiatae (exemplaria producta
 * inerta emittuntur, deinde ut nexus leguntur - genus intrans =
 * genus exiens), CATENA nidificata PLANATUR (lex DISTRIBUTIO,
 * tertia apparitio: caput interius relationem influentem accipit,
 * cauda interior nexui exteriori proximo alimentum dat). Filum
 * per 'fons' geritur: nexus quisque relationem gradus prioris
 * legit, novam gignit - nomina intermedia numquam exsistunt
 * ('consumpta per constructionem'). */
interior b32
_catena_corpus_processare (
    StmlMacroContextus*  ctx,
                   Xar*  fratres,
                   i32   stratum,
                   i32   tectum,
                chorda*  titulus,
                   Xar** fons,
                   i32*  numerus)
{
    i32 i;
    i32 num;

    si (fratres == NIHIL)
    {
        redde VERUM;
    }
    num = xar_numerus(fratres);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l;

        l = *(StmlNodus**)xar_obtinere(fratres, i);
        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (_est_definitio(l))
        {
            perge;
        }
        si (l->genus == STML_NODUS_ELEMENTUM && l->fragmentum)
        {
            si (!_catena_corpus_processare(ctx, l->liberi, stratum,
                                           tectum, titulus, fons,
                                           numerus))
            {
                redde FALSUM;
            }
            perge;
        }
        si (_est_vocatio(l))
        {
            StmlNodus* involucrum;
                  i32  saltus;
                  b32  bene;

            involucrum = stml_elementum_creare(ctx->piscina,
                                               ctx->intern,
                                               "catena-nexus");
            si (involucrum == NIHIL)
            {
                redde FALSUM;
            }
            ctx->applicatio++;
            bene = _liberum_expandere(involucrum, fratres, i,
                                      &saltus, ctx, stratum,
                                      tectum, NIHIL);
            ctx->applicatio--;
            si (!bene)
            {
                redde FALSUM;
            }
            i += saltus;
            si (!_catena_corpus_processare(ctx, involucrum->liberi,
                                           stratum, tectum,
                                           titulus,
                                           fons, numerus))
            {
                redde FALSUM;
            }
            perge;
        }
        si (_est_titulo(l, "EXEMPLAR"))
        {
            Xar* exitus;
            Xar* ante = *fons;

            /* nexus utrimque apertus: de=/output= vetita in nexu
             * (output in nexu = uncus RESERVATUS - ratificationes
             * III/IV); modus= gradui licet */
            si (   stml_attributum_capere(l, "de")     != NIHIL
                || stml_attributum_capere(l, "output") != NIHIL)
            {
                _vitium_ponere(ctx,
                               STML_EXPANSIO_CATENA_MALFORMATA,
                               l, NIHIL, titulus);
                redde FALSUM;
            }
            si (!_exemplar_nucleus(ctx, l, *fons, stratum,
                                   tectum, titulus, &exitus))
            {
                redde FALSUM;
            }
            *fons = exitus;
            (*numerus)++;
            _indago_gradum(ctx, *numerus, "EXEMPLAR",
                           _forma_titulus(l), ante, exitus);
            _indago_capturas(ctx, exitus);
            perge;
        }
        si (_est_titulo(l, "CATENA"))
        {
            /* nexus catenatus NUDUS solum: attributa sedi usus
             * pertinent, non fragmento condito (utrimque apertus) */
            si (   stml_attributum_capere(l, "de")       != NIHIL
                || stml_attributum_capere(l, "output")   != NIHIL
                || stml_attributum_capere(l, "modus")    != NIHIL
                || stml_attributum_capere(l, "ancorata") != NIHIL)
            {
                _vitium_ponere(ctx,
                               STML_EXPANSIO_CATENA_MALFORMATA,
                               l, NIHIL, titulus);
                redde FALSUM;
            }
            si (!_catena_corpus_processare(ctx, l->liberi, stratum,
                                           tectum, titulus, fons,
                                           numerus))
            {
                redde FALSUM;
            }
            perge;
        }
        si (_est_titulo(l, "DIRIBITIO"))
        {
            Xar* exitus;
            Xar* ante = *fons;

            /* nexus dispensans NUDUS solum (lex eadem) */
            si (   stml_attributum_capere(l, "de")       != NIHIL
                || stml_attributum_capere(l, "output")   != NIHIL
                || stml_attributum_capere(l, "modus")    != NIHIL
                || stml_attributum_capere(l, "ancorata") != NIHIL)
            {
                _vitium_ponere(ctx,
                               STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                               l, NIHIL, titulus);
                redde FALSUM;
            }
            _indago_literis(ctx, "; ");
            _indago_numerum(ctx, *numerus + I);
            _indago_literis(ctx, " DIRIBITIO [");
            si (!_diribitio_processare(ctx, l, stratum, tectum,
                                       titulus, *fons, &exitus))
            {
                redde FALSUM;
            }
            _indago_literis(ctx, "] ");
            si (ctx->indago_scriptor != NIHIL)
            {
                si (ante == NIHIL)
                {
                    _indago_literis(ctx, "radix");
                }
                alioquin
                {
                    _indago_numerum(ctx, xar_numerus(ante));
                }
                _indago_literis(ctx, "->");
                _indago_numerum(ctx, exitus != NIHIL
                                     ? xar_numerus(exitus)
                                     : ZEPHYRUM);
            }
            *fons = exitus;
            (*numerus)++;
            perge;
        }
        si (_est_titulo(l, "SINE"))
        {
            Xar* exitus;
            Xar* ante = *fons;

            /* nexus filtrans NUDUS (attributa intus iudicantur -
             * vitium proprium XXIII) */
            si (!_sine_processare(ctx, l, stratum, tectum,
                                  titulus, *fons, &exitus))
            {
                redde FALSUM;
            }
            *fons = exitus;
            (*numerus)++;
            _indago_gradum(ctx, *numerus, "SINE",
                           _forma_titulus(l), ante, exitus);
            si (ctx->indago_scriptor != NIHIL && ante != NIHIL)
            {
                _indago_literis(ctx, " (necati ");
                _indago_numerum(ctx, xar_numerus(ante)
                                     - xar_numerus(exitus));
                _indago_literis(ctx, ")");
            }
            perge;
        }
        /* liber alienus (textus, elementum non-nexus, transclusio
         * contenti) - CLARE, non tacite */
        _vitium_ponere(ctx, STML_EXPANSIO_CATENA_MALFORMATA, l,
                       NIHIL, titulus);
        redde FALSUM;
    }
    redde VERUM;
}

/* CATENA implere (gradu documenti): involucrum quod nexus ordine
 * filat - exitus gradus N = fons gradus N+1. Saccharum super
 * catenationem nominatam (inventum Rotae I: fistulatio =
 * nominatio); punctator relationis directe filatur, relatio
 * caudae sola sub output= registratur, ergo custos XVIII in cauda
 * concentratur. Involucrum ipsum output= fert (fragmenta condita
 * utrimque aperta - ratificatio I) et de= sub lege eadem ac
 * EXEMPLAR (defaltus radix). Spec par. 8 ianua XII. */
interior b32
_catena_implere (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum)
{
                    chorda* output;
                    chorda* de;
                    chorda* output_internatum;
                       Xar* fons;
                       i32  numerus;
       StmlExemplarRelatio* rel;

    output = stml_attributum_capere(nodus, "output");
    si (   output                  == NIHIL || output->mensura < II
        || output->datum[ZEPHYRUM] != (i8)'$')
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_SINE_EXITU,
                       nodus, NIHIL, output);
        redde FALSUM;
    }
    output_internatum = chorda_internare(ctx->intern, *output);
    si (output_internatum == NIHIL)
    {
        redde FALSUM;
    }
    si (_relationem_invenire(ctx, output_internatum) != NIHIL)
    {
        /* adsignatio unica (strata) - nomen bis ligatum */
        _vitium_ponere(ctx, STML_EXPANSIO_CATENA_MALFORMATA, nodus,
                       NIHIL, output_internatum);
        redde FALSUM;
    }
    si (   stml_attributum_capere(nodus, "modus")    != NIHIL
        || stml_attributum_capere(nodus, "ancorata") != NIHIL)
    {
        /* modus/ancorata GRADIBUS pertinent, non involucro */
        _vitium_ponere(ctx, STML_EXPANSIO_CATENA_MALFORMATA, nodus,
                       NIHIL, output_internatum);
        redde FALSUM;
    }

    fons  = NIHIL;
    de    = stml_attributum_capere(nodus, "de");
    si (de != NIHIL)
    {
        chorda* de_internatum;

        si (de->mensura < II || de->datum[ZEPHYRUM] != (i8)'$')
        {
            _vitium_ponere(ctx, STML_EXPANSIO_CATENA_MALFORMATA,
                           nodus, NIHIL, de);
            redde FALSUM;
        }
        de_internatum = chorda_internare(ctx->intern, *de);
        rel = de_internatum != NIHIL
            ? _relationem_invenire(ctx, de_internatum) : NIHIL;
        si (rel == NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_SCOPUS_IGNOTUS,
                           nodus, NIHIL, de);
            redde FALSUM;
        }
        rel->consumpta  = VERUM;
        fons            = rel->congruentiae;
    }
    _indago_literis(ctx, "CATENA ");
    _indago_chordam(ctx, output_internatum);
    si (de != NIHIL)
    {
        _indago_literis(ctx, " (de ");
        _indago_chordam(ctx, de);
        _indago_literis(ctx, " ");
        _indago_numerum(ctx, fons != NIHIL
                             ? xar_numerus(fons) : ZEPHYRUM);
        _indago_literis(ctx, ")");
    }
    alioquin
    {
        _indago_literis(ctx, " (radix)");
    }

    numerus = ZEPHYRUM;
    si (!_catena_corpus_processare(ctx, nodus->liberi, stratum,
                                   tectum, output_internatum,
                                   &fons, &numerus))
    {
        redde FALSUM;
    }
    si (numerus == ZEPHYRUM)
    {
        /* catena vacua: nihil output ligaret (interior vacua sub
         * planatione = identitas licita; totalis vacua = vitium) */
        _vitium_ponere(ctx, STML_EXPANSIO_CATENA_MALFORMATA, nodus,
                       NIHIL, output_internatum);
        redde FALSUM;
    }
    _indago_literis(ctx, "; exitus ");
    _indago_numerum(ctx, fons != NIHIL ? xar_numerus(fons)
                                       : ZEPHYRUM);

    si (ctx->relationes == NIHIL)
    {
        ctx->relationes = xar_creare(
            ctx->piscina, magnitudo(StmlExemplarRelatio));
        si (ctx->relationes == NIHIL)
        {
            redde FALSUM;
        }
    }
    rel = (StmlExemplarRelatio*)xar_addere(ctx->relationes);
    si (rel == NIHIL)
    {
        redde FALSUM;
    }
    rel->titulus       = output_internatum;
    rel->congruentiae  = fons;
    rel->origo         = nodus;
    rel->consumpta     = FALSUM;
    redde VERUM;
}

/* Mandata pura ex liberis colligere: fragmenta dissolvuntur,
 * commenta et definitiones praetermissa, vocationes sub PORTATIONE
 * instantiatae (composabilitas sedium est - templum ad mandatum
 * expandens litterali indiscernibile), elementa appensa; textus
 * et transclusio contenti CLARE recusata. */
interior b32
_mandata_colligere (
    StmlMacroContextus* ctx,
                   Xar* fratres,
                   i32  stratum,
                   i32  tectum,
                chorda* titulus,
                   Xar* exitus)
{
    i32 i;
    i32 num;

    si (fratres == NIHIL)
    {
        redde VERUM;
    }
    num = xar_numerus(fratres);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l;

        l = *(StmlNodus**)xar_obtinere(fratres, i);
        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (_est_definitio(l))
        {
            perge;
        }
        si (l->genus == STML_NODUS_ELEMENTUM && l->fragmentum)
        {
            si (!_mandata_colligere(ctx, l->liberi, stratum,
                                    tectum, titulus, exitus))
            {
                redde FALSUM;
            }
            perge;
        }
        si (_est_vocatio(l))
        {
            StmlNodus* involucrum;
                  i32  saltus;
                  b32  bene;

            involucrum = stml_elementum_creare(ctx->piscina,
                                               ctx->intern,
                                               "mandatum-conditum");
            si (involucrum == NIHIL)
            {
                redde FALSUM;
            }
            ctx->applicatio++;
            bene = _liberum_expandere(involucrum, fratres, i,
                                      &saltus, ctx, stratum,
                                      tectum, NIHIL);
            ctx->applicatio--;
            si (!bene)
            {
                redde FALSUM;
            }
            i += saltus;
            si (!_mandata_colligere(ctx, involucrum->liberi,
                                    stratum, tectum, titulus,
                                    exitus))
            {
                redde FALSUM;
            }
            perge;
        }
        si (l->genus == STML_NODUS_ELEMENTUM)
        {
            StmlNodus** cella = (StmlNodus**)xar_addere(exitus);

            si (cella == NIHIL)
            {
                redde FALSUM;
            }
            *cella = l;
            perge;
        }
        _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA, l,
                       NIHIL, titulus);
        redde FALSUM;
    }
    redde VERUM;
}

/* Mandatum purum UNUM contra relationem exsequi (EXEMPLAR =
 * nucleus, CATENA = corpus filatum, DIRIBITIO = recursio).
 * Radix mandati output=/de= numquam fert (utrimque aperta);
 * conditio (est_conditio) etiam modus= vetat - probatio boolea
 * nuda, dum bracchium modus= ut nexus catenae licet. 'ancorata'
 * in EXEMPLARE semper licet (semantica exemplaris, non plumbum
 * relationum). */
interior b32
_mandatum_exsequi (
    StmlMacroContextus*  ctx,
             StmlNodus*  mandatum,
                   i32   stratum,
                   i32   tectum,
                chorda*  titulus,
                   b32   est_conditio,
                   Xar*  fons,
                   Xar** exitus)
{
    *exitus = NIHIL;
    si (   stml_attributum_capere(mandatum, "output") != NIHIL
        || stml_attributum_capere(mandatum, "de")     != NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                       mandatum, NIHIL, titulus);
        redde FALSUM;
    }
    si (_est_titulo(mandatum, "EXEMPLAR"))
    {
        b32 bene;

        si (   est_conditio
            && stml_attributum_capere(mandatum, "modus") != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                           mandatum, NIHIL, titulus);
            redde FALSUM;
        }
        bene = _exemplar_nucleus(ctx, mandatum, fons, stratum,
                                 tectum, titulus, exitus);
        si (bene && ctx->indago_scriptor != NIHIL)
        {
            _indago_literis(ctx, "; EXEMPLAR ");
            _indago_chordam(ctx, _forma_titulus(mandatum));
            _indago_literis(ctx, " ");
            si (fons == NIHIL)
            {
                _indago_literis(ctx, "radix");
            }
            alioquin
            {
                _indago_numerum(ctx, xar_numerus(fons));
            }
            _indago_literis(ctx, "->");
            _indago_numerum(ctx, *exitus != NIHIL
                                 ? xar_numerus(*exitus)
                                 : ZEPHYRUM);
        }
        redde bene;
    }
    si (   _est_titulo(mandatum, "CATENA")
        || _est_titulo(mandatum, "DIRIBITIO"))
    {
        si (   stml_attributum_capere(mandatum, "modus")    != NIHIL
            || stml_attributum_capere(mandatum, "ancorata") != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                           mandatum, NIHIL, titulus);
            redde FALSUM;
        }
        si (_est_titulo(mandatum, "DIRIBITIO"))
        {
            redde _diribitio_processare(ctx, mandatum, stratum,
                                        tectum, titulus, fons,
                                        exitus);
        }
        {
            Xar* filum    = fons;
            i32  numerus  = ZEPHYRUM;

            si (!_catena_corpus_processare(ctx, mandatum->liberi,
                                           stratum, tectum,
                                           titulus, &filum,
                                           &numerus))
            {
                redde FALSUM;
            }
            si (numerus == ZEPHYRUM)
            {
                /* catena vacua ut mandatum: nihil ageret */
                _vitium_ponere(ctx,
                               STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                               mandatum, NIHIL, titulus);
                redde FALSUM;
            }
            *exitus = filum;
            redde VERUM;
        }
    }
    _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                   mandatum, NIHIL, titulus);
    redde FALSUM;
}

/* DIRIBITIO processare (decretum 2026-08-31): dispensatio
 * GRADUS COPIAE (bracchium unum toti relationi vincit), custodita
 * (conditio seiuncta; bracchium relationem ORIGINALEM accipit,
 * numquam congruentias conditionis), primum-congruens-vincit
 * ordine documenti; ORDINARIUS = bracchium-semper, ULTIMUM
 * (posteriora obumbraret - codex mortuus, clare); nullum sumptum
 * = relatio VACUA effluens (algebra vacuitatis catenae). Formae
 * bracchiorum omnium iudicantur etiam post sumptionem;
 * aestimatio sola cessat. */
interior b32
_diribitio_processare (
    StmlMacroContextus*  ctx,
             StmlNodus*  nodus,
                   i32   stratum,
                   i32   tectum,
                chorda*  titulus,
                   Xar*  fons,
                   Xar** exitus)
{
    i32  i;
    i32  num;
    b32  post_ordinarium;
    b32  bracchia_visa;
    b32  sumptum;
    i32  numerus_casus;
    b32  vestigium_primum;
    b32  angustans;
    Xar* fons_bracchii;

    *exitus           = NIHIL;
    post_ordinarium   = FALSUM;
    bracchia_visa     = FALSUM;
    sumptum           = FALSUM;
    numerus_casus     = ZEPHYRUM;
    vestigium_primum  = VERUM;
    num = nodus->liberi != NIHIL
        ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* bracchium;
        StmlNodus* est_sedes;
        StmlNodus* mandatum;
              Xar* candidati;
              i32  j;
              i32  m;

        bracchium = *(StmlNodus**)xar_obtinere(nodus->liberi, i);
        si (   bracchium        == NIHIL
            || bracchium->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (post_ordinarium)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                           bracchium, NIHIL, titulus);
            redde FALSUM;
        }
        si (   !_est_titulo(bracchium, "CASUS")
            && !_est_titulo(bracchium, "ORDINARIUS"))
        {
            _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                           bracchium, NIHIL, titulus);
            redde FALSUM;
        }
        bracchia_visa = VERUM;
        si (_est_titulo(bracchium, "CASUS"))
        {
            numerus_casus++;
        }
        /* angustans (decretum 2026-09-01): bracchium sumptum
         * relationem CONDITIONIS accipit, non originalem (custos
         * fit angustator electione clara); ORDINARIO sine
         * conditione nihil angustandum est */
        angustans = stml_attributum_capere(bracchium, "angustans")
                        != NIHIL;
        fons_bracchii = fons;

        /* liberos bracchii partiri: sedes <EST> + mandatum unum.
         * Sedes elementum CAPS, NON '<@est=>': attributa-elementa
         * subarbores extra positionem vocationis non ferunt (lex
         * par. 6.3 tempore parsurae) - decretum revisum, Fran
         * 2026-08-31, retroportandum etiam ad CASUS plani impleti. */
        est_sedes  = NIHIL;
        candidati  = xar_creare(ctx->piscina,
                                magnitudo(StmlNodus*));
        si (candidati == NIHIL)
        {
            redde FALSUM;
        }
        m = bracchium->liberi != NIHIL
            ? xar_numerus(bracchium->liberi) : ZEPHYRUM;
        per (j = ZEPHYRUM; j < m; j++)
        {
            StmlNodus* lb = *(StmlNodus**)xar_obtinere(
                bracchium->liberi, j);

            si (lb == NIHIL || lb->genus == STML_NODUS_COMMENTUM)
            {
                perge;
            }
            si (_est_titulo(lb, "EST"))
            {
                si (est_sedes != NIHIL)
                {
                    _vitium_ponere(ctx,
                        STML_EXPANSIO_DIRIBITIO_MALFORMATA, lb,
                        NIHIL, titulus);
                    redde FALSUM;
                }
                est_sedes = lb;
                perge;
            }
            /* mandata per collectorem (fragmenta/vocationes) -
             * fratres singuli hic dati ne saltus vocationis
             * bracchium totum consumat */
            {
                Xar* unicus = xar_creare(ctx->piscina,
                                         magnitudo(StmlNodus*));
                StmlNodus** cella;

                si (unicus == NIHIL)
                {
                    redde FALSUM;
                }
                cella = (StmlNodus**)xar_addere(unicus);
                si (cella == NIHIL)
                {
                    redde FALSUM;
                }
                *cella = lb;
                si (!_mandata_colligere(ctx, unicus, stratum,
                                        tectum, titulus,
                                        candidati))
                {
                    redde FALSUM;
                }
            }
        }
        si (_est_titulo(bracchium, "ORDINARIUS"))
        {
            si (angustans)
            {
                _vitium_ponere(ctx,
                    STML_EXPANSIO_DIRIBITIO_MALFORMATA, bracchium,
                    NIHIL, titulus);
                redde FALSUM;
            }
            si (est_sedes != NIHIL)
            {
                /* ORDINARIUS sine conditione (semper) */
                _vitium_ponere(ctx,
                    STML_EXPANSIO_DIRIBITIO_MALFORMATA, bracchium,
                    NIHIL, titulus);
                redde FALSUM;
            }
            post_ordinarium = VERUM;
        }
        alioquin si (est_sedes == NIHIL)
        {
            /* CASUS sine <@est=> */
            _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                           bracchium, NIHIL, titulus);
            redde FALSUM;
        }
        si (xar_numerus(candidati) != I)
        {
            /* corpus bracchii = mandatum UNUM (silvae in CATENAM
             * involvantur - lex unius elementi iterum) */
            _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                           bracchium, NIHIL, titulus);
            redde FALSUM;
        }
        mandatum = *(StmlNodus**)xar_obtinere(candidati, ZEPHYRUM);

        /* conditio aestimatur solum si nondum sumptum */
        si (!sumptum && est_sedes != NIHIL)
        {
                  Xar* conditiones;
                  Xar* congruentiae_conditionis;
            StmlNodus* conditio_mandatum;

            conditiones = xar_creare(ctx->piscina,
                                     magnitudo(StmlNodus*));
            si (conditiones == NIHIL)
            {
                redde FALSUM;
            }
            si (!_mandata_colligere(ctx, est_sedes->liberi,
                                    stratum, tectum, titulus,
                                    conditiones))
            {
                redde FALSUM;
            }
            si (xar_numerus(conditiones) != I)
            {
                _vitium_ponere(ctx,
                    STML_EXPANSIO_DIRIBITIO_MALFORMATA, est_sedes,
                    NIHIL, titulus);
                redde FALSUM;
            }
            conditio_mandatum = *(StmlNodus**)xar_obtinere(
                conditiones, ZEPHYRUM);
            /* vestigatio suspensa: conditio verdictum solum fert
             * (probatio boolea - gradus interiores tacent) */
            {
                ChordaAedificator* suspensus = ctx->indago_scriptor;
                              b32  bene;

                ctx->indago_scriptor = NIHIL;
                bene = _mandatum_exsequi(ctx, conditio_mandatum,
                                         stratum, tectum, titulus,
                                         VERUM, fons,
                                         &congruentiae_conditionis);
                ctx->indago_scriptor = suspensus;
                si (!bene)
                {
                    redde FALSUM;
                }
            }
            si (ctx->indago_scriptor != NIHIL)
            {
                si (!vestigium_primum)
                {
                    _indago_literis(ctx, "; ");
                }
                vestigium_primum = FALSUM;
                _indago_literis(ctx, "CASUS ");
                _indago_numerum(ctx, numerus_casus);
                _indago_literis(ctx, " conditio ");
                _indago_numerum(ctx,
                    xar_numerus(congruentiae_conditionis));
            }
            si (xar_numerus(congruentiae_conditionis) == ZEPHYRUM)
            {
                _indago_literis(ctx, " praeteritum");
                perge;  /* conditio falsa - bracchium proximum */
            }
            si (angustans)
            {
                fons_bracchii = congruentiae_conditionis;
            }
        }
        si (!sumptum)
        {
            si (ctx->indago_scriptor != NIHIL)
            {
                si (est_sedes == NIHIL)
                {
                    si (!vestigium_primum)
                    {
                        _indago_literis(ctx, "; ");
                    }
                    vestigium_primum = FALSUM;
                    _indago_literis(ctx, "ORDINARIUS");
                }
                _indago_literis(ctx, angustans
                    ? " SUMPTUM; bracchium angustatum"
                    : " SUMPTUM; bracchium");
            }
            /* bracchium sumptum: relatio ORIGINALIS (custos) aut
             * conditionis (angustans - electio clara) */
            si (!_mandatum_exsequi(ctx, mandatum, stratum, tectum,
                                   titulus, FALSUM, fons_bracchii,
                                   exitus))
            {
                redde FALSUM;
            }
            sumptum = VERUM;
        }
    }
    si (!bracchia_visa)
    {
        /* diribitio sine bracchiis */
        _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                       nodus, NIHIL, titulus);
        redde FALSUM;
    }
    si (*exitus == NIHIL)
    {
        /* nullum bracchium sumptum: relatio VACUA effluens */
        *exitus = xar_creare(ctx->piscina,
                             magnitudo(StmlExemplarCongruentia));
        si (*exitus == NIHIL)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* DIRIBITIO implere (gradu documenti): lex involucri eadem ac
 * CATENA - output= necessarium, de= optionale (defaltus radix),
 * modus=/ancorata= vetita (bracchiis pertinent). */
interior b32
_diribitio_implere (
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum)
{
                    chorda* output;
                    chorda* de;
                    chorda* output_internatum;
                       Xar* fons;
                       Xar* congruentiae;
       StmlExemplarRelatio* rel;

    output = stml_attributum_capere(nodus, "output");
    si (   output                  == NIHIL || output->mensura < II
        || output->datum[ZEPHYRUM] != (i8)'$')
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_SINE_EXITU,
                       nodus, NIHIL, output);
        redde FALSUM;
    }
    output_internatum = chorda_internare(ctx->intern, *output);
    si (output_internatum == NIHIL)
    {
        redde FALSUM;
    }
    si (_relationem_invenire(ctx, output_internatum) != NIHIL)
    {
        /* adsignatio unica (strata) - nomen bis ligatum */
        _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                       nodus, NIHIL, output_internatum);
        redde FALSUM;
    }
    si (   stml_attributum_capere(nodus, "modus")    != NIHIL
        || stml_attributum_capere(nodus, "ancorata") != NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                       nodus, NIHIL, output_internatum);
        redde FALSUM;
    }

    fons  = NIHIL;
    de    = stml_attributum_capere(nodus, "de");
    si (de != NIHIL)
    {
        chorda* de_internatum;

        si (de->mensura < II || de->datum[ZEPHYRUM] != (i8)'$')
        {
            _vitium_ponere(ctx,
                           STML_EXPANSIO_DIRIBITIO_MALFORMATA,
                           nodus, NIHIL, de);
            redde FALSUM;
        }
        de_internatum = chorda_internare(ctx->intern, *de);
        rel = de_internatum != NIHIL
            ? _relationem_invenire(ctx, de_internatum) : NIHIL;
        si (rel == NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_SCOPUS_IGNOTUS,
                           nodus, NIHIL, de);
            redde FALSUM;
        }
        rel->consumpta  = VERUM;
        fons            = rel->congruentiae;
    }

    _indago_literis(ctx, "DIRIBITIO ");
    _indago_chordam(ctx, output_internatum);
    si (de != NIHIL)
    {
        _indago_literis(ctx, " (de ");
        _indago_chordam(ctx, de);
        _indago_literis(ctx, " ");
        _indago_numerum(ctx, fons != NIHIL
                             ? xar_numerus(fons) : ZEPHYRUM);
        _indago_literis(ctx, ")");
    }
    alioquin
    {
        _indago_literis(ctx, " (radix)");
    }
    _indago_literis(ctx, ": ");
    si (!_diribitio_processare(ctx, nodus, stratum, tectum,
                               output_internatum, fons,
                               &congruentiae))
    {
        redde FALSUM;
    }
    _indago_literis(ctx, "; exitus ");
    _indago_numerum(ctx, xar_numerus(congruentiae));

    si (ctx->relationes == NIHIL)
    {
        ctx->relationes = xar_creare(
            ctx->piscina, magnitudo(StmlExemplarRelatio));
        si (ctx->relationes == NIHIL)
        {
            redde FALSUM;
        }
    }
    rel = (StmlExemplarRelatio*)xar_addere(ctx->relationes);
    si (rel == NIHIL)
    {
        redde FALSUM;
    }
    rel->titulus       = output_internatum;
    rel->congruentiae  = congruentiae;
    rel->origo         = nodus;
    rel->consumpta     = FALSUM;
    redde VERUM;
}

/* Ligamina -> tabula argumentorum: PONS ipse (spec par. 3).
 * Nodus = argumentum subarboreum (splex clonat - PER consumens
 * copiae est); valor = scalaris. */
interior Xar*
_ligamina_ad_argumenta (
    StmlMacroContextus* ctx,
                   Xar* ligamina)
{
    Xar* argumenta;
    i32  i;

    argumenta = xar_creare(ctx->piscina,
                           magnitudo(StmlMacroArgumentum));
    si (argumenta == NIHIL)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < xar_numerus(ligamina); i++)
    {
        StmlExemplarLigamen* lig =
            (StmlExemplarLigamen*)xar_obtinere(ligamina, i);
        StmlMacroArgumentum* arg;

        si (lig == NIHIL)
        {
            perge;
        }
        arg = (StmlMacroArgumentum*)xar_addere(argumenta);
        si (arg == NIHIL)
        {
            redde NIHIL;
        }
        arg->titulus  = lig->titulus;
        arg->valor    = lig->valor;
        arg->arbores  = NIHIL;
        si (lig->nodus != NIHIL)
        {
            StmlNodus** cella;

            arg->arbores = xar_creare(ctx->piscina,
                                      magnitudo(StmlNodus*));
            cella = arg->arbores != NIHIL
                  ? (StmlNodus**)xar_addere(arg->arbores) : NIHIL;
            si (cella == NIHIL)
            {
                redde NIHIL;
            }
            *cella = lig->nodus;
        }
    }
    redde argumenta;
}

/* Pons in forma? Referentia '&@x;' quaevis in valoribus textus
 * aut attributorum (lex uniformitatis pontis, decretum 2026-09-01:
 * REFERENTIA IPSA est electio - gradus eam ferens impletionem per
 * ordinem accipit; caerimonia nulla). */
interior b32
_formam_pontem_habere (
    constans StmlNodus* nodus)
{
       i32 initium;
       i32 post;
       i32 i;
       i32 num;
    chorda referentia;

    si (nodus == NIHIL)
    {
        redde FALSUM;
    }
    si (   nodus->genus == STML_NODUS_TEXTUS
        && nodus->valor != NIHIL
        && _loculum_invenire(nodus->valor, ZEPHYRUM, &initium,
                             &post, &referentia))
    {
        redde VERUM;
    }
    si (   nodus->genus     == STML_NODUS_ELEMENTUM
        && nodus->attributa != NIHIL)
    {
        num = xar_numerus(nodus->attributa);
        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlAttributum* attr =
                (StmlAttributum*)xar_obtinere(nodus->attributa, i);

            si (   attr        != NIHIL
                && attr->valor != NIHIL
                && _loculum_invenire(attr->valor, ZEPHYRUM,
                       &initium, &post, &referentia))
            {
                redde VERUM;
            }
        }
    }
    num = nodus->liberi != NIHIL
        ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        si (_formam_pontem_habere(
                *(StmlNodus**)xar_obtinere(nodus->liberi, i)))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Corpus mandati ordini UNI implere: capturae ordinis ut argumenta
 * (pons = _ligamina_ad_argumenta), liberi mandati sub PORTATIONE
 * instantiati, elementum unum recollectum (defensivum contra
 * impletionem numerum mutantem = vitium datum). NIHIL = fractura.
 * Communis SINE (semper impletur) et gradibus positivis pontem
 * ferentibus (uniformitas pontis: NON-EXSTAT et EXSTAT eadem
 * machina correlationis). */
interior StmlNodus*
_corpus_ordini_implere (
          StmlMacroContextus* ctx,
                   StmlNodus* nodus,
     StmlExemplarCongruentia* ordo,
                         i32  stratum,
                         i32  tectum,
                      chorda* titulus,
          StmlExpansioVitium  vitium)
{
           Xar* argumenta;
     StmlNodus* involucrum;
     StmlNodus* impleta;
           b32  bene;
           i32  j;
           i32  num;

    argumenta = _ligamina_ad_argumenta(ctx, ordo->ligamina);
    si (argumenta == NIHIL)
    {
        redde NIHIL;
    }
    involucrum = stml_elementum_creare(ctx->piscina, ctx->intern,
                                       "ordo-corpus");
    si (involucrum == NIHIL)
    {
        redde NIHIL;
    }
    ctx->applicatio++;
    bene = _liberos_expandere(involucrum, nodus->liberi, ctx,
                              stratum + I, tectum, argumenta);
    ctx->applicatio--;
    si (!bene)
    {
        redde NIHIL;
    }
    impleta = NIHIL;
    num     = involucrum->liberi != NIHIL
            ? xar_numerus(involucrum->liberi) : ZEPHYRUM;
    per (j = ZEPHYRUM; j < num; j++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(
            involucrum->liberi, j);

        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (impleta != NIHIL)
        {
            _vitium_ponere(ctx, vitium, nodus, NIHIL, titulus);
            redde NIHIL;
        }
        impleta = l;
    }
    si (impleta == NIHIL || impleta->genus != STML_NODUS_ELEMENTUM)
    {
        _vitium_ponere(ctx, vitium, nodus, NIHIL, titulus);
        redde NIHIL;
    }
    redde impleta;
}

/* SINE filare (antiiunctio - decretum 2026-08-31): filtrum purum
 * relationis, gradus catenae signo versus. Gradus ordinarius
 * ordines congruentiis interioribus multiplicat; SINE ordinem
 * servat si congruentiae interiores ZEPHYRUM sunt (NOT-EXISTS
 * plene correlatum). Corpus = exemplar NUDUM unum; pons '&@n;'
 * capturas ordinis cuiusque in formam implet (PONS IPSE IUNCTIO
 * EST - correlatio in forma scripta, sine machina clavium), forma
 * impleta intra subarborem RADICIS ordinis petita (fluitans;
 * ancorata = ianua nominata - attributa formae litterae
 * congruentiae sunt, vexillum machinae ferre nequeunt).
 * Superstites INTACTI transeunt (radix eadem, capturae eaedem -
 * ligamina corporis in ordinibus servatis per definitionem numquam
 * ligantur, ergo capturae in forma = pandiculae licitae). Fons
 * NIHIL (nexus primus catenae documenti sine de=) = absentia lata
 * documenti = ianua posterior nominata, CLARE recusata. */
interior b32
_sine_processare (
    StmlMacroContextus*  ctx,
             StmlNodus*  nodus,
                   i32   stratum,
                   i32   tectum,
                chorda*  titulus,
                   Xar*  fons,
                   Xar** exitus)
{
    StmlNodus* forma;
          Xar* superstites;
          Xar* opus;
          i32  i;
          i32  num;

    *exitus = NIHIL;
    si (   stml_attributum_capere(nodus, "de")       != NIHIL
        || stml_attributum_capere(nodus, "output")   != NIHIL
        || stml_attributum_capere(nodus, "modus")    != NIHIL
        || stml_attributum_capere(nodus, "ancorata") != NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_SINE_MALFORMATUM, nodus,
                       NIHIL, titulus);
        redde FALSUM;
    }
    si (fons == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_SINE_MALFORMATUM, nodus,
                       NIHIL, titulus);
        redde FALSUM;
    }
    /* corpus: elementum UNUM (lex nuclei eadem) */
    forma = NIHIL;
    num   = nodus->liberi != NIHIL
          ? xar_numerus(nodus->liberi) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* l = *(StmlNodus**)xar_obtinere(nodus->liberi, i);

        si (l == NIHIL || l->genus == STML_NODUS_COMMENTUM)
        {
            perge;
        }
        si (forma != NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_SINE_MALFORMATUM,
                           nodus, NIHIL, titulus);
            redde FALSUM;
        }
        forma = l;
    }
    si (forma == NIHIL || forma->genus != STML_NODUS_ELEMENTUM)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_SINE_MALFORMATUM, nodus,
                       NIHIL, titulus);
        redde FALSUM;
    }
    si (!_descensus_probare(ctx, forma, titulus))
    {
        redde FALSUM;
    }

    superstites = xar_creare(ctx->piscina,
                             magnitudo(StmlExemplarCongruentia));
    opus        = xar_creare(ctx->piscina,
                             magnitudo(StmlExemplarLigamen));
    si (superstites == NIHIL || opus == NIHIL)
    {
        redde FALSUM;
    }
    num = xar_numerus(fons);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlExemplarCongruentia* ordo =
            (StmlExemplarCongruentia*)xar_obtinere(fons, i);
                      StmlNodus* impleta;

        si (ordo == NIHIL)
        {
            perge;
        }
        /* pontem implere (machina communis - vide
         * _corpus_ordini_implere) */
        impleta = _corpus_ordini_implere(
            ctx, nodus, ordo, stratum, tectum, titulus,
            STML_EXPANSIO_SINE_MALFORMATUM);
        si (impleta == NIHIL)
        {
            redde FALSUM;
        }
        /* NON-EXSTAT per quaesitionem EXSTAT: _alicubi_congruere
         * (visio EADEM ac petere per ratificationem, exitus
         * maturus primo successu) - SINE existentiam solam rogat,
         * numquam copiam congruentiarum; ligamina reiecta */
        xar_truncare(opus, ZEPHYRUM);
        si (!_alicubi_congruere(ctx, impleta, ordo->radix, opus))
        {
            StmlExemplarCongruentia* cella =
                (StmlExemplarCongruentia*)xar_addere(superstites);

            si (cella == NIHIL)
            {
                redde FALSUM;
            }
            *cella = *ordo;
        }
    }
    *exitus = superstites;
    redde VERUM;
}

/* PER implere: instantiatio per congruentiam - corpus inscriptum
 * aut delegatio 'voca="#@f"'. Capturae ut argumenta adveniunt
 * (pons = scopus); machinae impletionis EAEDEM ac vocationis. */
interior b32
_per_implere (
             StmlNodus* parens_novus,
             StmlNodus* nodus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum)
{
                 chorda* congruentia;
                 chorda* voca;
                 chorda* congruentia_internata;
    StmlExemplarRelatio* rel;
     StmlMacroDefinitio* def;
                    i32  i;
                    i32  num;

    congruentia = stml_attributum_capere(nodus, "congruentia");
    si (   congruentia                  == NIHIL
        || congruentia->mensura < II
        || congruentia->datum[ZEPHYRUM] != (i8)'$')
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL, congruentia);
        redde FALSUM;
    }
    congruentia_internata = chorda_internare(ctx->intern,
                                             *congruentia);
    rel = congruentia_internata != NIHIL
        ? _relationem_invenire(ctx, congruentia_internata) : NIHIL;
    si (rel == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_SCOPUS_IGNOTUS, nodus,
                       NIHIL, congruentia);
        redde FALSUM;
    }
    rel->consumpta = VERUM;

    def   = NIHIL;
    voca  = stml_attributum_capere(nodus, "voca");
    si (voca != NIHIL)
    {
        chorda  id_pars;
        chorda* id;

        si (   voca->mensura < III
            || voca->datum[ZEPHYRUM] != (i8)'#'
            || voca->datum[I]        != (i8)'@')
        {
            _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                           nodus, NIHIL, voca);
            redde FALSUM;
        }
        id_pars.datum = voca->datum + I;
        id_pars.mensura = voca->mensura - I;
        id = chorda_internare(ctx->intern, id_pars);
        def = id != NIHIL ? _definitionem_invenire(ctx, id) : NIHIL;
        si (def == NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_FRAGMENTUM_IGNOTUM,
                           nodus, id, NIHIL);
            redde FALSUM;
        }
        si (def->ordo >= tectum || !def->praeterita)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_FRAGMENTUM_POSTERIUS,
                           nodus, id, NIHIL);
            redde FALSUM;
        }
    }

    num = xar_numerus(rel->congruentiae);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlExemplarCongruentia* con =
            (StmlExemplarCongruentia*)xar_obtinere(
                rel->congruentiae, i);
        Xar* argumenta;

        si (con == NIHIL)
        {
            perge;
        }
        argumenta = _ligamina_ad_argumenta(ctx, con->ligamina);
        si (argumenta == NIHIL)
        {
            redde FALSUM;
        }
        si (def != NIHIL)
        {
            /* delegatio: loculi iudicantur ut vocatio */
            StmlExpansioNota* nota;
                         i32  j;
                         i32  ante_numerus;

            per (j = ZEPHYRUM; j < xar_numerus(argumenta); j++)
            {
                StmlMacroArgumentum* arg =
                    (StmlMacroArgumentum*)xar_obtinere(argumenta,
                                                       j);

                si (   arg != NIHIL
                    && _loculus_declaratus(def, arg->titulus)
                           == NIHIL)
                {
                    _vitium_ponere(ctx,
                        STML_EXPANSIO_ARGUMENTUM_SUPERFLUUM,
                        nodus, def->id, arg->titulus);
                    redde FALSUM;
                }
            }
            per (j = ZEPHYRUM; j < xar_numerus(def->loculi); j++)
            {
                StmlMacroLoculus* loc =
                    (StmlMacroLoculus*)xar_obtinere(def->loculi,
                                                    j);

                si (   loc != NIHIL
                    && !loc->optionalis
                    && _argumentum_invenire(argumenta,
                           loc->titulus) == NIHIL)
                {
                    _vitium_ponere(ctx,
                        STML_EXPANSIO_LOCULUS_NON_IMPLETUS,
                        nodus, def->id, loc->titulus);
                    redde FALSUM;
                }
            }
            nota = (StmlExpansioNota*)xar_addere(
                ctx->resultus->tabula_expansionum);
            si (nota == NIHIL)
            {
                redde FALSUM;
            }
            nota->nodus          = NIHIL;
            nota->fragmentum_id  = def->id;
            nota->vocatio        = nodus;
            nota->stratum        = stratum + I;
            ante_numerus = parens_novus->liberi != NIHIL
                ? xar_numerus(parens_novus->liberi) : ZEPHYRUM;
            si (!_liberos_expandere(parens_novus,
                    def->definitio->liberi, ctx, stratum + I,
                    def->ordo, argumenta))
            {
                redde FALSUM;
            }
            si (   parens_novus->liberi != NIHIL
                && xar_numerus(parens_novus->liberi)
                       > ante_numerus)
            {
                nota->nodus = stml_liberum_ad_indicem(
                    parens_novus, ante_numerus);
            }
        }
        alioquin si (!_liberos_expandere(parens_novus,
                         nodus->liberi, ctx, stratum + I, tectum,
                         argumenta))
        {
            redde FALSUM;
        }
    }
    _indago_literis(ctx, "PER ");
    _indago_chordam(ctx, congruentia);
    si (def != NIHIL)
    {
        _indago_literis(ctx, " (voca ");
        _indago_chordam(ctx, def->id);
        _indago_literis(ctx, ")");
    }
    _indago_literis(ctx, ": ordines ");
    _indago_numerum(ctx, num);
    redde VERUM;
}

/* PER super silvam argumenti implere (par. 6.3 md, ratificatio
 * 2026-09-03): fons = proiectio 'de="@n.via"' (silva; scalaris =
 * XIII), ordo quisque = ELEMENTUM silvae (textus, commenta non
 * ordines). Delegatio 'voca="#@f"': templum resolvitur ut vocatio
 * (IGNOTUM/POSTERIUS per tectum - vocatio sui B1.5), loculus
 * requisitus UNICUS eius elementum accipit (aliter XXIX), tabula
 * argumentorum NOVA (vocatio vera - scopus vocantis non transit),
 * nota per ordinem, corpus definitionis sub tecto def->ordo.
 * Forma corporis 'ut="e"': tabula = argumenta currentia + 'e'
 * (scopus exterior visibilis), corpus PER in parentem splicatur
 * sub tecto eodem (impletio eadem, non nova). Ansa liberorum in
 * una linea - recursio structuralis programmatis md. */
interior b32
_per_silvae_implere (
             StmlNodus* parens_novus,
             StmlNodus* nodus,
                chorda  de_titulus,
    StmlMacroContextus* ctx,
                   i32  stratum,
                   i32  tectum,
                   Xar* argumenta)
{
        StmlMacroArgumentum  proiectio;
                        b32  praesens;
                     chorda* voca;
                     chorda* ut;
         StmlMacroDefinitio* def;
                     chorda* loculus_ordinis;
                        i32  i;
                        i32  num;
                        i32  ordines;
                        b32  vocatio_sui;

    vocatio_sui = FALSUM;
    si (!_proiectionem_resolvere(ctx, argumenta, &de_titulus, nodus,
                                 &proiectio, &praesens))
    {
        redde FALSUM;
    }
        si (   !praesens
            || (   proiectio.arbores == NIHIL
            && (   proiectio.valor == NIHIL
                || proiectio.valor->mensura > ZEPHYRUM)))
        {
                /* absens (defensivum - angustatio collectione) aut scalaris
         * cum textu in positione arboris (XXX, speculum VII): fons
         * silva esse debet. Scalaris VACUUS = involucrum vacuum (par.
         * 6.1: textus solus, vacuus inclusus) = silva sine ordinibus -
         * '<elementa/>' ordines nullos parit, clare */
        _vitium_ponere(ctx,
                       praesens ? STML_EXPANSIO_ARGUMENTUM_SCALARE
                                : STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                       nodus, NIHIL,
                       chorda_internare(ctx->intern, de_titulus));
        redde FALSUM;
        }
    voca             = stml_attributum_capere(nodus, "voca");
    ut               = stml_attributum_capere(nodus, "ut");
    def              = NIHIL;
    loculus_ordinis  = NIHIL;
    si (voca != NIHIL)
    {
        chorda  id_pars;
        chorda* id;
           i32  requisiti;

        si (   voca->mensura < III
            || voca->datum[ZEPHYRUM] != (i8)'#'
            || voca->datum[I]        != (i8)'@')
        {
            _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM,
                           nodus, NIHIL, voca);
            redde FALSUM;
        }
        id_pars.datum = voca->datum + I;
        id_pars.mensura = voca->mensura - I;
        id = chorda_internare(ctx->intern, id_pars);
        def = id != NIHIL ? _definitionem_invenire(ctx, id) : NIHIL;
        si (def == NIHIL)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_FRAGMENTUM_IGNOTUM,
                           nodus, id, NIHIL);
            redde FALSUM;
        }
                /* delegatio SUI (par. 6.5 md): templum quod impletur (ordo ==
         * tectum) admissum - ordo quisque infra descendens strictus
         * probatur; cetera ordinis >= tectum = POSTERIUS */
        vocatio_sui = def->praeterita && def->ordo == tectum;
        si (!vocatio_sui && (def->ordo >= tectum || !def->praeterita))
        {
            _vitium_ponere(ctx, STML_EXPANSIO_FRAGMENTUM_POSTERIUS,
                           nodus, id, NIHIL);
            redde FALSUM;
        }
        requisiti  = ZEPHYRUM;
        num        = xar_numerus(def->loculi);
        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlMacroLoculus* loc =
                (StmlMacroLoculus*)xar_obtinere(def->loculi, i);

            si (loc != NIHIL && !loc->optionalis)
            {
                requisiti++;
                loculus_ordinis = loc->titulus;
            }
        }
        si (requisiti != I)
        {
            _vitium_ponere(ctx, STML_EXPANSIO_PER_DELEGATIO_AMBIGUA,
                           nodus, def->id, NIHIL);
            redde FALSUM;
        }
    }
    alioquin si (ut != NIHIL)
    {
        loculus_ordinis = chorda_internare(ctx->intern, *ut);
    }
    si (loculus_ordinis == NIHIL)
    {
        _vitium_ponere(ctx, STML_EXPANSIO_EXEMPLAR_MALFORMATUM, nodus,
                       NIHIL, NIHIL);
        redde FALSUM;
    }

        ordines = ZEPHYRUM;
    num = proiectio.arbores != NIHIL
        ? xar_numerus(proiectio.arbores) : ZEPHYRUM;
    per (i = ZEPHYRUM; i < num; i++)
    {
                   StmlNodus*  elementum;
                         Xar*  tabula;
         StmlMacroArgumentum*  arg;
                   StmlNodus** cella;

        elementum = *(StmlNodus**)xar_obtinere(proiectio.arbores, i);
        si (   elementum        == NIHIL
            || elementum->genus != STML_NODUS_ELEMENTUM)
        {
            perge;
        }
                si (   vocatio_sui
                    && !_descendit_stricte(argumenta, elementum))
                {
            _vitium_ponere(ctx, STML_EXPANSIO_RECURSIO_NON_DESCENDENS,
                           nodus, def->id,
                           chorda_internare(ctx->intern, de_titulus));
            redde FALSUM;
                }
        ordines++;
        tabula = xar_creare(ctx->piscina,
            magnitudo(StmlMacroArgumentum));
        si (tabula == NIHIL)
        {
            redde FALSUM;
        }
        si (def == NIHIL)
        {
            /* forma corporis: scopus exterior transit */
            i32 j;
            i32 num_arg = xar_numerus(argumenta);

            per (j = ZEPHYRUM; j < num_arg; j++)
            {
                StmlMacroArgumentum* fons =
                    (StmlMacroArgumentum*)xar_obtinere(argumenta, j);
                StmlMacroArgumentum* copia;

                si (fons == NIHIL)
                {
                    perge;
                }
                copia = (StmlMacroArgumentum*)xar_addere(tabula);
                si (copia == NIHIL)
                {
                    redde FALSUM;
                }
                *copia = *fons;
            }
        }
        arg = (StmlMacroArgumentum*)xar_addere(tabula);
        si (arg == NIHIL)
        {
            redde FALSUM;
        }
        arg->titulus  = loculus_ordinis;
        arg->valor    = NIHIL;
        arg->arbores  = xar_creare(ctx->piscina, magnitudo(StmlNodus*));
        cella = arg->arbores != NIHIL
              ? (StmlNodus**)xar_addere(arg->arbores) : NIHIL;
        si (cella == NIHIL)
        {
            redde FALSUM;
        }
        *cella = elementum;

        si (def != NIHIL)
        {
            StmlExpansioNota* nota;
                         i32  ante_numerus;

            nota = (StmlExpansioNota*)xar_addere(
                ctx->resultus->tabula_expansionum);
            si (nota == NIHIL)
            {
                redde FALSUM;
            }
            nota->nodus          = NIHIL;
            nota->fragmentum_id  = def->id;
            nota->vocatio        = nodus;
            nota->stratum        = stratum + I;
            ante_numerus = parens_novus->liberi != NIHIL
                ? xar_numerus(parens_novus->liberi) : ZEPHYRUM;
            si (!_liberos_expandere(parens_novus,
                    def->definitio->liberi, ctx, stratum + I,
                    def->ordo, tabula))
            {
                redde FALSUM;
            }
            si (   parens_novus->liberi != NIHIL
                && xar_numerus(parens_novus->liberi) > ante_numerus)
            {
                nota->nodus = stml_liberum_ad_indicem(parens_novus,
                                                      ante_numerus);
            }
        }
        alioquin si (!_liberos_expandere(parens_novus, nodus->liberi,
                                         ctx, stratum, tectum, tabula))
        {
            redde FALSUM;
        }
    }
    _indago_literis(ctx, "PER @");
    _indago_chordam(ctx, &de_titulus);
    si (def != NIHIL)
    {
        _indago_literis(ctx, " (voca ");
        _indago_chordam(ctx, def->id);
        _indago_literis(ctx, ")");
    }
    _indago_literis(ctx, ": ordines ");
    _indago_numerum(ctx, ordines);
    redde VERUM;
}

StmlExpansioResultus
stml_expandere (
              StmlNodus* radix,
                Piscina* piscina,
    InternamentumChorda* intern)
{
    StmlExpansioResultus resultus;
      StmlMacroContextus ctx;

    resultus.successus           = FALSUM;
    resultus.radix_expansa       = NIHIL;
    resultus.tabula_expansionum  = NIHIL;
    resultus.vitium              = STML_EXPANSIO_BENE;
    resultus.linea               = ZEPHYRUM;
    resultus.fragmentum.datum    = NIHIL;
    resultus.fragmentum.mensura  = ZEPHYRUM;
    resultus.loculus.datum       = NIHIL;
    resultus.loculus.mensura     = ZEPHYRUM;

    si (radix == NIHIL || piscina == NIHIL || intern == NIHIL)
    {
        redde resultus;
    }
    resultus.tabula_expansionum =
        xar_creare(piscina, magnitudo(StmlExpansioNota));
    si (resultus.tabula_expansionum == NIHIL)
    {
        redde resultus;
    }

    ctx.piscina  = piscina;
    ctx.intern   = intern;
    ctx.definitiones  = xar_creare(piscina,
                                   magnitudo(StmlMacroDefinitio));
    ctx.resultus    = &resultus;
    ctx.relationes  = NIHIL;   /* pigre - documentum sine
                                   * exemplaribus nihil solvit */
    ctx.transparentia            = NIHIL;
    ctx.transparentia_numerus    = ZEPHYRUM;
    ctx.transparentia_attributa  = NIHIL;
    ctx.aliasa                   = NIHIL;
    ctx.aliasa_constructa        = FALSUM;
    ctx.indago                   = FALSUM;
    ctx.indago_scriptor          = NIHIL;
    ctx.radix_expansa            = NIHIL;
        ctx.applicatio           = ZEPHYRUM;
    ctx.omnes_congruentiae       = NIHIL;
    ctx.omnes_radix              = NIHIL;
    ctx.omnes_defectus           = FALSUM;
    si (ctx.definitiones == NIHIL)
    {
        redde resultus;
    }

    /* praetransitus: definitiones + GEMINUM */
    si (!_definitiones_colligere(radix, &ctx))
    {
        redde resultus;
    }

    resultus.radix_expansa = _expandere_nodum(
        radix, &ctx, ZEPHYRUM, xar_numerus(ctx.definitiones),
        NIHIL, NIHIL);
    si (resultus.radix_expansa == NIHIL)
    {
        redde resultus;
    }
    /* custos finis exemplarium: relatio quam nihil consumpsit =
     * codex mortuus (spec par. 2.2). MOLLIS - ambulatio perfecta
     * est, successus cadit per custodem vitii infra. */
    si (ctx.relationes != NIHIL)
    {
        i32 r;

        per (r = ZEPHYRUM; r < xar_numerus(ctx.relationes); r++)
        {
            StmlExemplarRelatio* rel;

            rel = (StmlExemplarRelatio*)xar_obtinere(
                ctx.relationes, r);
            si (rel != NIHIL && !rel->consumpta)
            {
                _vitium_ponere(&ctx,
                    STML_EXPANSIO_EXITUS_NON_CONSUMPTUS,
                    rel->origo, NIHIL, rel->titulus);
            }
        }
    }
    /* custos vitii mollis: _chordam_substituere vitium ponit sed
     * ambulationem non frangit (littera manet) - successus hic
     * cadit, non tacite transit */
    resultus.successus = (resultus.vitium == STML_EXPANSIO_BENE);
    redde resultus;
}


/* ==================================================
 * DISTRIBUTIO (contractus et leges in stml_macros.h)
 *
 * Ambulatio secunda, a machina expansionis SEIUNCTA: involucra
 * (elementa nominata quorum liberi item fragmenta anonyma sunt)
 * in fratres typo involucri dissolvuntur. Clonatio ubique - arbor
 * originalis intacta (contractus duarum arborum). Liberi item in
 * elementa constructa MOVENTUR (clones proiectionis sunt, numquam
 * nodi originales).
 * ================================================== */

nomen structura {
                    Piscina* piscina;
        InternamentumChorda* intern;
    StmlDistributioResultus* resultus;
} StmlDistContextus;

/* item = fragmentum anonymum */
interior b32
_dist_est_item (
    StmlNodus* nodus)
{
    redde nodus != NIHIL
        && nodus->genus == STML_NODUS_ELEMENTUM
        && nodus->fragmentum
        && nodus->fragmentum_id == NIHIL;
}

/* involucrabile = elementum contenti NOMINATUM (non fragmentum,
 * non elementum attributi '@', non augmentatio '%') */
interior b32
_dist_est_nominatum (
    StmlNodus* nodus)
{
    redde nodus != NIHIL
        && nodus->genus == STML_NODUS_ELEMENTUM
        && !nodus->fragmentum
        && nodus->attributum_titulus == NIHIL
        && nodus->augmentum_clavis == NIHIL
        && nodus->titulus != NIHIL
        && nodus->titulus->mensura > ZEPHYRUM;
}

/* Nominatne item attributum? Inscriptum AUT elementum praefixi
 * (sepulcra inclusa) - collisio ITEM-VINCIT per suppressionem
 * attributi involucri eiusdem nominis. */
interior b32
_dist_item_nominat (
    StmlNodus* item,
       chorda* titulus)
{
    i32 i;
    i32 num;

    si (item == NIHIL || titulus == NIHIL)
    {
        redde FALSUM;
    }
    si (item->attributa != NIHIL)
    {
        num = xar_numerus(item->attributa);
        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlAttributum* a;

            a = (StmlAttributum*)xar_obtinere(item->attributa, i);
            si (   a->titulus != NIHIL
                && chorda_aequalis(*a->titulus, *titulus))
            {
                redde VERUM;
            }
        }
    }
    si (item->liberi != NIHIL)
    {
        num = xar_numerus(item->liberi);
        per (i = ZEPHYRUM; i < num; i++)
        {
            StmlNodus* l;

            l = *(StmlNodus**)xar_obtinere(item->liberi, i);
            si (   l->genus              != STML_NODUS_ELEMENTUM
                || l->attributum_titulus == NIHIL)
            {
                frange;  /* praefixum finitur */
            }
            si (chorda_aequalis(*l->attributum_titulus, *titulus))
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_dist_vitium (
        StmlDistContextus* ctx,
    StmlDistributioVitium  vitium,
                      i32  linea,
                   chorda* titulus)
{
    si (ctx->resultus->vitium != STML_DISTRIBUTIO_BENE)
    {
        redde;  /* primum vincit */
    }
    ctx->resultus->vitium  = vitium;
    ctx->resultus->linea   = linea;
    si (titulus != NIHIL)
    {
        ctx->resultus->titulus = *titulus;
    }
}

interior b32
_dist_appendere (
    StmlDistContextus* ctx,
            StmlNodus* parens,
            StmlNodus* nodus)
{
    StmlNodus** cella;

    si (parens->liberi == NIHIL)
    {
        parens->liberi = xar_creare(ctx->piscina,
                                    magnitudo(StmlNodus*));
        si (parens->liberi == NIHIL)
        {
            _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA, ZEPHYRUM,
                         NIHIL);
            redde FALSUM;
        }
    }
    cella = (StmlNodus**)xar_addere(parens->liberi);
    si (cella == NIHIL)
    {
        _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA, ZEPHYRUM,
                     NIHIL);
        redde FALSUM;
    }
    *cella         = nodus;
    nodus->parens  = parens;
    redde VERUM;
}

interior b32
_dist_nodum (
    StmlDistContextus* ctx,
            StmlNodus* parens,
            StmlNodus* nodus);

/* Dissolutio: novum (liberi iam distributi) aut appenditur
 * intactum (nulla item) aut in fratres typo involucri
 * dissolvitur. Auto-recursiva: elementum constructum ipsum
 * involucrum esse potest (listae anonymae nidificatae typo eodem
 * PLANANTUR). */
interior b32
_dist_dissolvere (
    StmlDistContextus* ctx,
            StmlNodus* parens,
            StmlNodus* novum)
{
    i32 i;
    i32 num;
    i32 praefixum;
    i32 numerus_item;
    b32 mixtum;
    i32 linea_mixti;

    num = (novum->liberi != NIHIL) ? xar_numerus(novum->liberi)
                                   : ZEPHYRUM;

    /* praefixum elementorum attributi = attributa involucri ipsius */
    praefixum = ZEPHYRUM;
    dum (praefixum < num)
    {
        StmlNodus* l;

        l = *(StmlNodus**)xar_obtinere(novum->liberi, praefixum);
        si (   l->genus              != STML_NODUS_ELEMENTUM
            || l->attributum_titulus == NIHIL)
        {
            frange;
        }
        praefixum++;
    }

    /* census: item omnia aut nulla (commenta transeunt) */
    numerus_item  = ZEPHYRUM;
    mixtum        = FALSUM;
    linea_mixti   = ZEPHYRUM;
    per (i = praefixum; i < num; i++)
    {
        StmlNodus* l;

        l = *(StmlNodus**)xar_obtinere(novum->liberi, i);
        si (_dist_est_item(l))
        {
            numerus_item++;
        }
        alioquin si (l->genus != STML_NODUS_COMMENTUM && !mixtum)
        {
            mixtum       = VERUM;
            linea_mixti  = l->linea;
        }
    }

    si (numerus_item == ZEPHYRUM)
    {
        redde _dist_appendere(ctx, parens, novum);
    }
    si (mixtum)
    {
        _dist_vitium(ctx, STML_DISTRIBUTIO_MIXTA, linea_mixti,
                     novum->titulus);
        redde FALSUM;
    }

    per (i = praefixum; i < num; i++)
    {
        StmlNodus* l;

        l = *(StmlNodus**)xar_obtinere(novum->liberi, i);
        si (l->genus == STML_NODUS_COMMENTUM)
        {
            si (!_dist_appendere(ctx, parens, l))
            {
                redde FALSUM;
            }
            perge;
        }

        /* elementum novum: typus et attributa involucri, corpus
         * et dispositio item */
        {
            StmlNodus* e;
                  i32  j;
                  i32  num_j;

            e = stml_duplicare_superficialiter(novum, ctx->piscina,
                                               ctx->intern);
            si (e == NIHIL)
            {
                _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA,
                             ZEPHYRUM, NIHIL);
                redde FALSUM;
            }
            e->spatia_ante       = l->spatia_ante;
            e->spatia_post       = l->spatia_post;
            e->spatia_clausurae  = l->spatia_clausurae;
            e->clausura_anonyma  = l->clausura_anonyma;
            e->linea             = l->linea;

            /* attributa inscripta: involucrum (item-vincit
             * filtratum) deinde item */
            e->attributa = NIHIL;
            si (   (   novum->attributa != NIHIL
                    && xar_numerus(novum->attributa) > ZEPHYRUM)
                || (   l->attributa != NIHIL
                    && xar_numerus(l->attributa) > ZEPHYRUM))
            {
                e->attributa = xar_creare(ctx->piscina,
                                          magnitudo(StmlAttributum));
                si (e->attributa == NIHIL)
                {
                    _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA,
                                 ZEPHYRUM, NIHIL);
                    redde FALSUM;
                }
                num_j = (novum->attributa != NIHIL)
                            ? xar_numerus(novum->attributa)
                            : ZEPHYRUM;
                per (j = ZEPHYRUM; j < num_j; j++)
                {
                    StmlAttributum* a;
                    StmlAttributum* cella;

                    a = (StmlAttributum*)xar_obtinere(
                        novum->attributa, j);
                    si (_dist_item_nominat(l, a->titulus))
                    {
                        perge;
                    }
                    cella = (StmlAttributum*)xar_addere(
                        e->attributa);
                    si (cella == NIHIL)
                    {
                        _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA,
                                     ZEPHYRUM, NIHIL);
                        redde FALSUM;
                    }
                    *cella = *a;
                }
                num_j = (l->attributa != NIHIL)
                            ? xar_numerus(l->attributa)
                            : ZEPHYRUM;
                per (j = ZEPHYRUM; j < num_j; j++)
                {
                    StmlAttributum* a;
                    StmlAttributum* cella;

                    a = (StmlAttributum*)xar_obtinere(l->attributa,
                                                      j);
                    cella = (StmlAttributum*)xar_addere(
                        e->attributa);
                    si (cella == NIHIL)
                    {
                        _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA,
                                     ZEPHYRUM, NIHIL);
                        redde FALSUM;
                    }
                    *cella = *a;
                }
            }

            /* liberi: praefixum involucri (filtratum, clonatum per
             * item - nodus communis parentes plures habere nequit)
             * deinde liberi item MOTI */
            e->liberi = NIHIL;
            per (j = ZEPHYRUM; j < praefixum; j++)
            {
                StmlNodus* ae;
                StmlNodus* clon;

                ae = *(StmlNodus**)xar_obtinere(novum->liberi, j);
                si (_dist_item_nominat(l, ae->attributum_titulus))
                {
                    perge;
                }
                clon = stml_duplicare(ae, ctx->piscina, ctx->intern);
                si (clon == NIHIL)
                {
                    _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA,
                                 ZEPHYRUM, NIHIL);
                    redde FALSUM;
                }
                si (!_dist_appendere(ctx, e, clon))
                {
                    redde FALSUM;
                }
            }
            num_j = (l->liberi != NIHIL) ? xar_numerus(l->liberi)
                                         : ZEPHYRUM;
            per (j = ZEPHYRUM; j < num_j; j++)
            {
                StmlNodus* liberum;

                liberum = *(StmlNodus**)xar_obtinere(l->liberi, j);
                si (!_dist_appendere(ctx, e, liberum))
                {
                    redde FALSUM;
                }
            }

            /* recursio planationis */
            si (!_dist_dissolvere(ctx, parens, e))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

interior b32
_dist_liberos (
    StmlDistContextus* ctx,
            StmlNodus* parens_novus,
                  Xar* fratres)
{
    i32 i;
    i32 num;

    num = xar_numerus(fratres);
    per (i = ZEPHYRUM; i < num; i++)
    {
        StmlNodus* liberum;

        liberum = *(StmlNodus**)xar_obtinere(fratres, i);
        si (!_dist_nodum(ctx, parens_novus, liberum))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_dist_nodum (
    StmlDistContextus* ctx,
            StmlNodus* parens,
            StmlNodus* nodus)
{
    StmlNodus* novum;

    si (nodus == NIHIL)
    {
        redde VERUM;
    }
    si (nodus->genus != STML_NODUS_ELEMENTUM)
    {
        novum = stml_duplicare(nodus, ctx->piscina, ctx->intern);
        si (novum == NIHIL)
        {
            _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA, ZEPHYRUM,
                         NIHIL);
            redde FALSUM;
        }
        redde _dist_appendere(ctx, parens, novum);
    }

    novum = stml_duplicare_superficialiter(nodus, ctx->piscina,
                                           ctx->intern);
    si (novum == NIHIL)
    {
        _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA, ZEPHYRUM,
                     NIHIL);
        redde FALSUM;
    }
    si (nodus->liberi != NIHIL)
    {
        novum->liberi = xar_creare(ctx->piscina,
                                   magnitudo(StmlNodus*));
        si (novum->liberi == NIHIL)
        {
            _dist_vitium(ctx, STML_DISTRIBUTIO_MEMORIA, ZEPHYRUM,
                         NIHIL);
            redde FALSUM;
        }
        si (!_dist_liberos(ctx, novum, nodus->liberi))
        {
            redde FALSUM;
        }
    }
    si (_dist_est_nominatum(novum))
    {
        redde _dist_dissolvere(ctx, parens, novum);
    }
    redde _dist_appendere(ctx, parens, novum);
}

StmlDistributioResultus
stml_distribuere (
              StmlNodus* radix,
                Piscina* piscina,
    InternamentumChorda* intern)
{
    StmlDistributioResultus  resultus;
          StmlDistContextus  ctx;
                  StmlNodus* radix_nova;

    resultus.successus         = FALSUM;
    resultus.radix_distributa  = NIHIL;
    resultus.vitium            = STML_DISTRIBUTIO_BENE;
    resultus.linea             = ZEPHYRUM;
    resultus.titulus.datum     = NIHIL;
    resultus.titulus.mensura   = ZEPHYRUM;

    si (radix == NIHIL || piscina == NIHIL || intern == NIHIL)
    {
        redde resultus;
    }

    ctx.piscina   = piscina;
    ctx.intern    = intern;
    ctx.resultus  = &resultus;

    radix_nova = stml_duplicare_superficialiter(radix, piscina,
                                                intern);
    si (radix_nova == NIHIL)
    {
        resultus.vitium = STML_DISTRIBUTIO_MEMORIA;
        redde resultus;
    }
    si (radix->liberi != NIHIL)
    {
        radix_nova->liberi = xar_creare(piscina,
                                        magnitudo(StmlNodus*));
        si (radix_nova->liberi == NIHIL)
        {
            resultus.vitium = STML_DISTRIBUTIO_MEMORIA;
            redde resultus;
        }
        si (!_dist_liberos(&ctx, radix_nova, radix->liberi))
        {
            redde resultus;  /* vitium iam positum */
        }
    }
    resultus.successus = (resultus.vitium == STML_DISTRIBUTIO_BENE);
    si (resultus.successus)
    {
        resultus.radix_distributa = radix_nova;
    }
    redde resultus;
}


/* ==================================================
 * CONGRUENTIA STRICTA (spec exemplarium par. 4, gradus I)
 *
 * Ex silva_arbor.c promota (recognitio parametrorum, 2026-08-26)
 * - extractio MOVET, non emendat: logica verbatim, possessio
 * sola mutata (scriptor -> piscina + intern explicita).
 *
 * NOTA UNIFICATIONIS: grammatica referentiae totius
 * (_congruentia_referentia_tota) eadem est ac _loculum_invenire
 * supra - lex una, sedes DUAE adhuc in plagula una. Unificatio
 * suo tempore, cum modus laxus aedificetur, non hic.
 * ================================================== */

/* Estne valor textus TOTUS extensio '&@x;'? Nomen (sine
 * sigillis) redditur. */
interior b32
_congruentia_referentia_tota (
    constans chorda* valor,
             chorda* titulus_exitus)
{
    i32 i;

    si (   valor                            == NIHIL
        || valor->mensura < IV
        || valor->datum[ZEPHYRUM]           != (i8)'&'
        || valor->datum[I]                  != (i8)'@'
        || valor->datum[valor->mensura - I] != (i8)';')
    {
        redde FALSUM;
    }
    per (i = II; i < valor->mensura - I; i++)
    {
        i8 c = valor->datum[i];

        si (!(   (c >= (i8)'a' && c <= (i8)'z')
              || (c >= (i8)'A' && c <= (i8)'Z')
              || (c >= (i8)'0' && c <= (i8)'9')
              || c == (i8)'_'
              || c == (i8)'-'
              || c == (i8)'.'))
        {
            redde FALSUM;
        }
    }
    titulus_exitus->datum    = valor->datum + II;
    titulus_exitus->mensura  = valor->mensura - III;
    redde VERUM;
}

interior b32
_congruentia_attributa_aequalia (
    constans StmlNodus* a,
    constans StmlNodus* b)
{
    i32 na;
    i32 nb;
    i32 i;

    na = a->attributa != NIHIL ? xar_numerus(a->attributa)
                               : ZEPHYRUM;
    nb = b->attributa != NIHIL ? xar_numerus(b->attributa)
                               : ZEPHYRUM;
    si (na != nb)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < na; i++)
    {
        StmlAttributum* aa;
        StmlAttributum* ab;

        aa = (StmlAttributum*)xar_obtinere(a->attributa, i);
        ab = (StmlAttributum*)xar_obtinere(b->attributa, i);
        si (   aa          == NIHIL || ab == NIHIL
            || aa->titulus == NIHIL || ab->titulus == NIHIL
            || !chorda_aequalis(*aa->titulus, *ab->titulus))
        {
            redde FALSUM;
        }
        si ((aa->valor != NIHIL) != (ab->valor != NIHIL))
        {
            redde FALSUM;
        }
        si (   aa->valor != NIHIL
            && !chorda_aequalis(*aa->valor, *ab->valor))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* Silvae binae octetim aequales? (loculus iteratus - regula V:
 * capturae non-lineares aequalitas sunt, ne tacite divergant) */
interior b32
_congruentia_silvae_aequales (
    Piscina* piscina,
        Xar* a,
        Xar* b)
{
    i32 i;

    si (xar_numerus(a) != xar_numerus(b))
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < xar_numerus(a); i++)
    {
        StmlNodus* na = *(StmlNodus**)xar_obtinere(a, i);
        StmlNodus* nb = *(StmlNodus**)xar_obtinere(b, i);
           chorda  sa;
           chorda  sb;

        si (na == NIHIL || nb == NIHIL)
        {
            redde FALSUM;
        }
        sa = stml_scribere(na, piscina, FALSUM);
        sb = stml_scribere(nb, piscina, FALSUM);
        si (!chorda_aequalis(sa, sb))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
stml_congruere_strictum (
                Piscina* piscina,
    InternamentumChorda* intern,
              StmlNodus* templum,
              StmlNodus* candidatus,
                    Xar* capturae,
                    Xar* paria)
{
    i32 nd;
    i32 nc;
    i32 i;

    si (   piscina  == NIHIL || intern == NIHIL
        || templum  == NIHIL || candidatus == NIHIL
        || capturae == NIHIL)
    {
        redde FALSUM;
    }
    /* '<**>' modo laxo pertinet: templa descensum non habent -
     * numquam congruit hic (recusatio; in machina probatio
     * praeparationis XXV clamat) */
    si (_est_descensus(templum))
    {
        redde FALSUM;
    }
    si (templum->genus != candidatus->genus)
    {
        redde FALSUM;
    }
    si (   templum->genus == STML_NODUS_TEXTUS
        || templum->genus == STML_NODUS_TRANSCLUSIO)
    {
        redde templum->valor != NIHIL && candidatus->valor != NIHIL
            && chorda_aequalis(*templum->valor, *candidatus->valor);
    }
    si (templum->genus != STML_NODUS_ELEMENTUM)
    {
        redde FALSUM;
    }
    si (   templum->titulus    == NIHIL
        || candidatus->titulus == NIHIL
        || !chorda_aequalis(*templum->titulus, *candidatus->titulus)
        || templum->fragmentum != candidatus->fragmentum
        || templum->crudus     != candidatus->crudus
        || (templum->attributum_titulus != NIHIL)
               != (candidatus->attributum_titulus != NIHIL)
        || !_congruentia_attributa_aequalia(templum, candidatus))
    {
        redde FALSUM;
    }

    /* captura silvae: liberum templi UNICUM textus totus '&@x;' -
     * liberi candidati OMNES capti (saltem unus, ne argumentum
     * vacuum sepulcrum fieret) */
    nd = stml_numerus_liberorum(templum);
    nc = stml_numerus_liberorum(candidatus);
    si (nd == I)
    {
        StmlNodus* ld = stml_liberum_ad_indicem(templum, ZEPHYRUM);
           chorda  titulus_capturae;

        si (   ld        != NIHIL
            && ld->genus == STML_NODUS_TEXTUS
            && ld->valor != NIHIL
            && _congruentia_referentia_tota(ld->valor,
                   &titulus_capturae))
        {
            StmlCaptura* captura;
                 chorda* titulus_internatus;
                    Xar* nodi;
                    i32  j;

            si (nc < I)
            {
                redde FALSUM;
            }
            titulus_internatus = chorda_internare(intern,
                titulus_capturae);
            nodi = xar_creare(piscina, magnitudo(StmlNodus*));
            si (titulus_internatus == NIHIL || nodi == NIHIL)
            {
                redde FALSUM;
            }
            per (j = ZEPHYRUM; j < nc; j++)
            {
                StmlNodus** cella =
                    (StmlNodus**)xar_addere(nodi);

                si (cella == NIHIL)
                {
                    redde FALSUM;
                }
                *cella = stml_liberum_ad_indicem(candidatus, j);
            }
            /* loculus iteratus: silvae aequales (regula V) */
            per (j = ZEPHYRUM; j < xar_numerus(capturae); j++)
            {
                StmlCaptura* prior =
                    (StmlCaptura*)xar_obtinere(capturae, j);

                si (   prior          != NIHIL
                    && prior->titulus == titulus_internatus)
                {
                    redde _congruentia_silvae_aequales(piscina,
                        prior->nodi, nodi);
                }
            }
            captura = (StmlCaptura*)xar_addere(capturae);
            si (captura == NIHIL)
            {
                redde FALSUM;
            }
            captura->titulus  = titulus_internatus;
            captura->nodi     = nodi;
            /* par pro involucro capturante (elementum candidati ad
             * elementum templi) */
            si (paria != NIHIL)
            {
                StmlCongruentiaPar* par =
                    (StmlCongruentiaPar*)xar_addere(paria);

                si (par == NIHIL)
                {
                    redde FALSUM;
                }
                par->vetus = candidatus;
                par->novus = templum;
            }
            redde VERUM;
        }
    }
    si (nd != nc)
    {
        redde FALSUM;
    }
    si (paria != NIHIL)
    {
        StmlCongruentiaPar* par =
            (StmlCongruentiaPar*)xar_addere(paria);

        si (par == NIHIL)
        {
            redde FALSUM;
        }
        par->vetus = candidatus;
        par->novus = templum;
    }
    per (i = ZEPHYRUM; i < nd; i++)
    {
        StmlNodus* ld = stml_liberum_ad_indicem(templum, i);
        StmlNodus* lc = stml_liberum_ad_indicem(candidatus, i);

        si (   ld == NIHIL || lc == NIHIL
            || !stml_congruere_strictum(piscina, intern, ld, lc,
                   capturae, paria))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}
