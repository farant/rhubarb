/* probatio_fiducia_catena.c - pars portabilis fiduciae
 * (fiducia_catena.h) SINE processibus et sine rete, ut in systemate
 * quoque currat (Windows: processus_exsequi nondum est, ergo
 * probatio_fiducia ibi non aedificatur): copia ancorarum (DER malum,
 * textus PEM sine certificatis), iudicium argumentorum et catenae non
 * DER, fons ancorarum deficiens, et ANCORAE SYSTEMATIS (fasciculus
 * distributionis; repositorium Windows) numeratae. Catenae verae in
 * probatio_fiducia sunt. */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "credo.h"
#include "fiducia.h"
#include "fiducia_catena.h"
#include <stdio.h>
#include <string.h>

interior b32
_continet (
                 chorda  c,
     constans character* fragmentum)
{
    i32 k = (i32)strlen(fragmentum);
    i32 i;

    per (i = ZEPHYRUM; i + k <= c.mensura; i++)
    {
        si (memcmp(c.datum + i, fragmentum, k) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* fons qui ancoras non habet et causam SUAM nominat: causa eius in
 * exitu monstrat fontem vocatum esse */
interior constans FiduciaAncorae*
_fons_deficiens (
     chorda* causa,
    Piscina* piscina)
{
    *causa =
        chorda_ex_literis("certificatum reiectum: fons probationis",
        piscina);
    redde NIHIL;
}

interior vacuum
_sectio_ancorae (
    CredoContextus* c)
{
     FiduciaAncorae* a = fiducia_ancorae_creare();
     FiduciaAncorae* t;
        constans i8  malum[IV] = { 'n', 'o', 'n', '!' };

    CREDO_NECESSE_NON_NIHIL(a);
    CREDO_AEQUALIS_I32(fiducia_ancorae_numerus(a), ZEPHYRUM);
    CREDO_AEQUALIS_I32(fiducia_ancorae_omissae(a), ZEPHYRUM);
    /* non DER: recusatur et numeratur */
    CREDO_FALSUM(fiducia_ancorae_addere(a, malum, IV));
    CREDO_AEQUALIS_I32(fiducia_ancorae_numerus(a), ZEPHYRUM);
    CREDO_AEQUALIS_I32(fiducia_ancorae_omissae(a), I);
    /* argumenta vacua: recusantur, non numerantur */
    CREDO_FALSUM(fiducia_ancorae_addere(a, NIHIL, IV));
    CREDO_FALSUM(fiducia_ancorae_addere(a, malum, ZEPHYRUM));
    CREDO_AEQUALIS_I32(fiducia_ancorae_omissae(a), I);
    fiducia_ancorae_destruere(a);
    fiducia_ancorae_destruere(NIHIL);

    /* textus sine obiectis PEM: nulla ancora, nulla omissa */
    t = fiducia_ancorae_ex_textu(chorda_ex_literis("nihil hic\n",
        c->piscina));
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_I32(fiducia_ancorae_numerus(t), ZEPHYRUM);
    CREDO_AEQUALIS_I32(fiducia_ancorae_omissae(t), ZEPHYRUM);
    fiducia_ancorae_destruere(t);

    /* obiectum alius nominis et certificatum malum: ambo omissa */
    t = fiducia_ancorae_ex_textu(chorda_ex_literis(
        "-----BEGIN ALIUD-----\nAAAA\n-----END ALIUD-----\n"
        "-----BEGIN CERTIFICATE-----\nAAAA\n"
        "-----END CERTIFICATE-----\n", c->piscina));
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_I32(fiducia_ancorae_numerus(t), ZEPHYRUM);
    CREDO_AEQUALIS_I32(fiducia_ancorae_omissae(t), II);
    fiducia_ancorae_destruere(t);
    CREDO_AEQUALIS_I32(fiducia_ancorae_numerus(NIHIL), ZEPHYRUM);
}

interior vacuum
_sectio_iudicium (
    CredoContextus* c)
{
    FiduciaCertificatum catena[I];
            constans i8 malum[IV] = { 'n', 'o', 'n', '!' };
          FiduciaFolium folium;
                 chorda causa;

    catena[ZEPHYRUM].octeti   = malum;
    catena[ZEPHYRUM].mensura  = IV;
    causa.datum               = NIHIL;
    causa.mensura             = ZEPHYRUM;

    /* argumenta */
    CREDO_FALSUM(fiducia_catena_iudicare(NIHIL, ZEPHYRUM, "hospes",
        NIHIL, ZEPHYRUM, NIHIL, _fons_deficiens, &causa, c->piscina));
    CREDO_VERUM(_continet(causa, "argumenta invalida"));
    CREDO_FALSUM(fiducia_catena_iudicare(catena, I, "hospes", NIHIL,
        ZEPHYRUM, NIHIL, _fons_deficiens, NIHIL, c->piscina));

    /* catena non DER: nominata, ANTE fontem */
    CREDO_FALSUM(fiducia_catena_iudicare(catena, I, "hospes", NIHIL,
        ZEPHYRUM, NIHIL, _fons_deficiens, &causa, c->piscina));
    CREDO_VERUM(_continet(causa, "non est DER"));
    CREDO_FALSUM(_continet(causa, "fons probationis"));

    /* folium non DER */
    CREDO_FALSUM(fiducia_catena_folium_describere(&catena[ZEPHYRUM],
        &folium, c->piscina));
    CREDO_FALSUM(folium.valida);

    /* fasciculus: via absens */
    CREDO_FALSUM(fiducia_catena_fasciculum_describere(NIHIL, NIHIL,
        NIHIL, NIHIL, &causa, c->piscina));
    CREDO_VERUM(_continet(causa, "non inventus"));
    CREDO_FALSUM(fiducia_catena_fasciculum_describere(
        "/via/quae/non/exstat.pem", NIHIL, NIHIL, NIHIL, &causa,
        c->piscina));
    CREDO_VERUM(_continet(causa, "legi non potest"));
}

/* ancorae systematis: inventae et multae (fasciculus distributionis;
 * repositorium Windows ROOT). macOS SecTrust adhibet: ibi nihil */
interior vacuum
_sectio_systema (
    CredoContextus* c)
{
    #ifndef __APPLE__
       i32 ancorae = ZEPHYRUM;
       i32 omissae = ZEPHYRUM;
    chorda via;
    chorda causa;

    causa.datum    = NIHIL;
    causa.mensura  = ZEPHYRUM;
    CREDO_NECESSE(fiducia_fasciculum_describere(NIHIL, &ancorae,
        &omissae, &via, &causa, c->piscina));
    CREDO_VERUM(ancorae > XX);
    CREDO_VERUM(via.mensura > ZEPHYRUM);
    imprimere("  %.*s: ancorae %u, omissae %u\n",
        (integer)via.mensura, (constans character*)via.datum,
        (insignatus integer)ancorae, (insignatus integer)omissae);
    #else
    chorda causa;

    causa.datum    = NIHIL;
    causa.mensura  = ZEPHYRUM;
    CREDO_FALSUM(fiducia_fasciculum_describere(NIHIL, NIHIL, NIHIL,
        NIHIL, &causa, c->piscina));
    #endif
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ancorae", _sectio_ancorae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iudicium", _sectio_iudicium, NIHIL, NIHIL, NIHIL, NIHIL },
    { "systema", _sectio_systema, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fiducia_catena", SECTIONES);
}
