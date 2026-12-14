/* fiducia_catena.h - iudicium catenae certificatorum per BearSSL, pars
 * PORTABILIS fiduciae (vide fiducia.h, fiducia-linux-spec II.2-II.3).
 *
 * Variantes systematis quae BearSSL iudicant (fiducia_posix.c,
 * fiducia_windows.c) hanc vocant: ipsae ANCORAS SYSTEMATIS solas
 * praebent (fasciculus distributionis; repositorium Windows) et IP
 * hospitis legunt. Regulae, indicium diffisarum et verba causarum hic
 * sunt, ubique eadem. macOS hanc non adhibet (SecTrust). */
#ifndef FIDUCIA_CATENA_H
#define FIDUCIA_CATENA_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "fiducia.h"

/* copia ancorarum fide dignarum (piscina propria) */
nomen structura FiduciaAncorae FiduciaAncorae;

/* vacua; NIHIL si memoria deest */
FiduciaAncorae*
fiducia_ancorae_creare (vacuum);

/* ex textu PEM: obiecta CERTIFICATE -> ancorae, cetera (alia nomina,
 * mala, diffisa) omissa et numerata */
FiduciaAncorae*
fiducia_ancorae_ex_textu (
    chorda textus);

vacuum
fiducia_ancorae_destruere (
    FiduciaAncorae* ancorae);

/* certificatum DER unum. FALSUM (et omissa numeratur) si non
 * certificatum, clavis ignota, aut diffisum */
b32
fiducia_ancorae_addere (
    FiduciaAncorae* ancorae,
       constans i8* der,
               i32  mensura);

i32
fiducia_ancorae_numerus (
    constans FiduciaAncorae* ancorae);

i32
fiducia_ancorae_omissae (
    constans FiduciaAncorae* ancorae);

/* ancorae systematis, a variante datae. NIHIL: *causa NOMINATA esse
 * debet ('certificatum reiectum: ...') */
nomen constans FiduciaAncorae* (*FiduciaAncoraeFons)(
     chorda* causa,
    Piscina* piscina);

/* corpus fiducia_iudicare. ip + ip_mensura (IV aut XVI): hospes IP
 * litteralis est, a variante lectus; ip NIHIL = nomen DNS. ancora_via
 * NIHIL = fons vocatur. */
b32
fiducia_catena_iudicare (
     constans FiduciaCertificatum* catena,
                              i32  numerus,
               constans character* hospes,
                      constans i8* ip,
                              i32  ip_mensura,
               constans character* ancora_via,
               FiduciaAncoraeFons  fons,
                           chorda* causa,
                          Piscina* piscina);

/* corpus fiducia_folium_describere */
b32
fiducia_catena_folium_describere (
    constans FiduciaCertificatum* folium,
                   FiduciaFolium* exitus,
                         Piscina* piscina);

/* corpus fiducia_fasciculum_describere pro via DATA (fasciculus PEM);
 * via NIHIL: FALSUM 'non inventus' */
b32
fiducia_catena_fasciculum_describere (
    constans character* via,
                   i32* ancorae,
                   i32* omissae,
                chorda* via_usa,
                chorda* causa,
               Piscina* piscina);

#endif /* FIDUCIA_CATENA_H */
