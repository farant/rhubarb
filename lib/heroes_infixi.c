/* GENERATUM a tools/heroes_infigere.sh ex heroes/*.stml - noli manu mutare */
#include "heroes_infixi.h"

hic_manens constans character* constans _arctic_fox[] = {
    "<figura titulus=\"arctic_fox\">\n",
    "  <corpus caput=\"1.1\"/>\n",
    "  <pars genus=\"alopex.caput\"/>\n",
    "  <pars genus=\"alopex.perspicilla\"/>\n",
    "  <pars genus=\"alopex.truncus\"/>\n",
    "  <pars genus=\"alopex.vestis\"/>\n",
    "  <pars genus=\"alopex.collare\"/>\n",
    "  <pars genus=\"alopex.pilleus\"/>\n",
    "  <pars genus=\"alopex.focale\"/>\n",
    "  <pars genus=\"alopex.pera\"/>\n",
    "  <pars genus=\"alopex.bracchia\"/>\n",
    "  <pars genus=\"alopex.crura\"/>\n",
    "  <pars genus=\"alopex.cauda\"/>\n",
    "  <otium titulus=\"nivem_excutit\" duratio=\"3.2\">\n",
    "    <nota tempus=\"0.5\" pars=\"truncus\" v=\"5 8 1 0\"/>\n",
    "    <nota tempus=\"1.9\" pars=\"truncus\" v=\"7 10 1 0\"/>\n",
    "    <nota tempus=\"0.5\" pars=\"caput\" v=\"14 -16 -3 0\"/>\n",
    "    <nota tempus=\"1.9\" pars=\"caput\" v=\"16 -14 -2 0\"/>\n",
    "    <nota tempus=\"2.3\" pars=\"caput\" v=\"-4 6 4 0\"/>\n",
    "    <nota tempus=\"0.25\" pars=\"manus_sin\" v=\"0.34 2.02 0.60 0\"/>\n",
    "    <nota tempus=\"0.5\" pars=\"manus_sin\" v=\"-0.14 2.24 0.56 10\"/>\n",
    "    <nota tempus=\"0.75\" pars=\"manus_sin\" v=\"0.00 2.04 0.80 10\"/>\n",
    "    <nota tempus=\"1.0\" pars=\"manus_sin\" v=\"-0.14 2.24 0.56 10\"/>\n",
    "    <nota tempus=\"1.25\" pars=\"manus_sin\" v=\"0.00 2.04 0.80 10\"/>\n",
    "    <nota tempus=\"1.5\" pars=\"manus_sin\" v=\"-0.14 2.24 0.56 10\"/>\n",
    "    <nota tempus=\"1.75\" pars=\"manus_sin\" v=\"0.12 1.98 0.82 10\"/>\n",
    "    <nota tempus=\"0.45\" pars=\"manus_dex\" v=\"-0.24 1.84 0.58 0\"/>\n",
    "    <nota tempus=\"1.9\" pars=\"manus_dex\" v=\"-0.24 1.84 0.58 0\"/>\n",
    "    <nota tempus=\"2.1\" pars=\"manus_dex\" v=\"-0.50 1.66 0.50 20\"/>\n",
    "  </otium>\n",
    "  <otium titulus=\"focale_stringit\" duratio=\"3.2\">\n",
    "    <nota tempus=\"0.6\" pars=\"truncus\" v=\"4 0 0 0\"/>\n",
    "    <nota tempus=\"1.0\" pars=\"truncus\" v=\"9 0 0 0\"/>\n",
    "    <nota tempus=\"2.2\" pars=\"truncus\" v=\"8 0 0 0\"/>\n",
    "    <nota tempus=\"0.5\" pars=\"caput\" v=\"-8 0 0 0\"/>\n",
    "    <nota tempus=\"1.0\" pars=\"caput\" v=\"12 0 0 0\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"caput\" v=\"12 5 0 0\"/>\n",
    "    <nota tempus=\"1.45\" pars=\"caput\" v=\"12 -5 0 0\"/>\n",
    "    <nota tempus=\"1.6\" pars=\"caput\" v=\"12 5 0 0\"/>\n",
    "    <nota tempus=\"1.75\" pars=\"caput\" v=\"12 -5 0 0\"/>\n",
    "    <nota tempus=\"1.9\" pars=\"caput\" v=\"12 0 0 0\"/>\n",
    "    <nota tempus=\"0.5\" pars=\"manus_sin\" v=\"0.16 2.42 0.62 0\"/>\n",
    "    <nota tempus=\"1.0\" pars=\"manus_sin\" v=\"0.34 2.34 0.62 0\"/>\n",
    "    <nota tempus=\"2.1\" pars=\"manus_sin\" v=\"0.32 2.34 0.62 0\"/>\n",
    "    <nota tempus=\"0.5\" pars=\"manus_dex\" v=\"-0.16 2.42 0.62 0\"/>\n",
    "    <nota tempus=\"1.0\" pars=\"manus_dex\" v=\"-0.34 2.34 0.62 0\"/>\n",
    "    <nota tempus=\"2.1\" pars=\"manus_dex\" v=\"-0.32 2.34 0.62 0\"/>\n",
    "  </otium>\n",
    "  <otium titulus=\"iussu_cucullum_tollit\" duratio=\"1.5\">\n",
    "    <nota tempus=\"0.58\" pars=\"truncus\" v=\"-3 0 0 0\"/>\n",
    "    <nota tempus=\"0.83\" pars=\"truncus\" v=\"8 0 0 0\"/>\n",
    "    <nota tempus=\"0.58\" pars=\"manus_sin\" v=\"0.74 2.92 -0.12 0\"/>\n",
    "    <nota tempus=\"0.78\" pars=\"manus_sin\" v=\"0.68 3.06 0.22 0\"/>\n",
    "    <nota tempus=\"0.93\" pars=\"manus_sin\" v=\"0.60 2.84 0.48 0\"/>\n",
    "    <nota tempus=\"1.13\" pars=\"manus_sin\" v=\"0.58 2.70 0.50 0\"/>\n",
    "    <nota tempus=\"0.58\" pars=\"manus_dex\" v=\"-0.74 2.92 -0.12 0\"/>\n",
    "    <nota tempus=\"0.78\" pars=\"manus_dex\" v=\"-0.68 3.06 0.22 0\"/>\n",
    "    <nota tempus=\"0.93\" pars=\"manus_dex\" v=\"-0.60 2.84 0.48 0\"/>\n",
    "    <nota tempus=\"1.13\" pars=\"manus_dex\" v=\"-0.58 2.70 0.50 0\"/>\n",
    "    <nota tempus=\"0.58\" pars=\"caput\" v=\"4 0 0 0\"/>\n",
    "    <nota tempus=\"0.78\" pars=\"caput\" v=\"18 0 0 0\"/>\n",
    "    <nota tempus=\"1.08\" pars=\"caput\" v=\"10 0 0 0\"/>\n",
    "  </otium>\n",
    "  <otium titulus=\"iussu_cucullum_deicit\" duratio=\"1.5\">\n",
    "    <nota tempus=\"0.67\" pars=\"truncus\" v=\"8 0 0 0\"/>\n",
    "    <nota tempus=\"0.92\" pars=\"truncus\" v=\"-3 0 0 0\"/>\n",
    "    <nota tempus=\"0.37\" pars=\"manus_sin\" v=\"0.58 2.70 0.50 0\"/>\n",
    "    <nota tempus=\"0.57\" pars=\"manus_sin\" v=\"0.60 2.84 0.48 0\"/>\n",
    "    <nota tempus=\"0.72\" pars=\"manus_sin\" v=\"0.68 3.06 0.22 0\"/>\n",
    "    <nota tempus=\"0.92\" pars=\"manus_sin\" v=\"0.74 2.92 -0.12 0\"/>\n",
    "    <nota tempus=\"0.37\" pars=\"manus_dex\" v=\"-0.58 2.70 0.50 0\"/>\n",
    "    <nota tempus=\"0.57\" pars=\"manus_dex\" v=\"-0.60 2.84 0.48 0\"/>\n",
    "    <nota tempus=\"0.72\" pars=\"manus_dex\" v=\"-0.68 3.06 0.22 0\"/>\n",
    "    <nota tempus=\"0.92\" pars=\"manus_dex\" v=\"-0.74 2.92 -0.12 0\"/>\n",
    "    <nota tempus=\"0.42\" pars=\"caput\" v=\"10 0 0 0\"/>\n",
    "    <nota tempus=\"0.72\" pars=\"caput\" v=\"18 0 0 0\"/>\n",
    "    <nota tempus=\"0.92\" pars=\"caput\" v=\"4 0 0 0\"/>\n",
    "  </otium>\n",
    "</figura>\n",
    "\n",
    NIHIL
};

hic_manens constans character* constans _fox[] = {
    "<figura titulus=\"fox\">\n",
    "  <pars genus=\"vulpes.caput\"/>\n",
    "  <pars genus=\"vulpes.pilleus\"/>\n",
    "  <pars genus=\"vulpes.truncus\"/>\n",
    "  <pars genus=\"vulpes.vestis\"/>\n",
    "  <pars genus=\"vulpes.focale\"/>\n",
    "  <pars genus=\"vulpes.bracchia\"/>\n",
    "  <pars genus=\"vulpes.crura\"/>\n",
    "  <pars genus=\"vulpes.cauda\"/>\n",
    "  <pars genus=\"vulpes.sarcina\"/>\n",
    "  <pars genus=\"vulpes.baculum\"/>\n",
    "  <otium genus=\"vulpes.prospicit\"/>\n",
    "  <otium genus=\"vulpes.extendit\"/>\n",
    "</figura>\n",
    NIHIL
};

hic_manens constans character* constans _meerkat[] = {
    "<figura titulus=\"meerkat\">\n",
    "  <corpus caput=\"0.9\"/>\n",
    "  <pars genus=\"suricata.caput\"/>\n",
    "  <pars genus=\"suricata.truncus\"/>\n",
    "  <pars genus=\"suricata.collare\"/>\n",
    "  <pars genus=\"suricata.sibilus\"/>\n",
    "  <pars genus=\"suricata.bracchia\"/>\n",
    "  <pars genus=\"suricata.bracae\"/>\n",
    "  <pars genus=\"suricata.crura\"/>\n",
    "  <pars genus=\"suricata.cauda\"/>\n",
    "  <pars genus=\"suricata.telescopium\"/>\n",
    "</figura>\n",
    NIHIL
};

hic_manens constans character* constans _mushroom[] = {
    "<figura titulus=\"mushroom\">\n",
    "  <pars genus=\"fungus.caput\"/>\n",
    "  <pars genus=\"fungus.pilleus\"/>\n",
    "  <pars genus=\"fungus.truncus\"/>\n",
    "  <pars genus=\"fungus.vestis\"/>\n",
    "  <pars genus=\"fungus.pera\"/>\n",
    "  <pars genus=\"fungus.bracchia\"/>\n",
    "  <pars genus=\"fungus.crura\"/>\n",
    "  <otium genus=\"fungus.dormitat\"/>\n",
    "  <otium genus=\"fungus.librat\"/>\n",
    "</figura>\n",
    NIHIL
};

hic_manens constans character* constans _rabbit[] = {
    "<figura titulus=\"rabbit\">\n",
    "  <pars genus=\"cunicula.caput\"/>\n",
    "  <pars genus=\"cunicula.pilleus\"/>\n",
    "  <pars genus=\"cunicula.truncus\"/>\n",
    "  <pars genus=\"cunicula.cauda\"/>\n",
    "  <pars genus=\"cunicula.vestis\"/>\n",
    "  <pars genus=\"cunicula.focale\"/>\n",
    "  <pars genus=\"cunicula.instrumenta\"/>\n",
    "  <pars genus=\"cunicula.bracchia\"/>\n",
    "  <pars genus=\"cunicula.crura\"/>\n",
    "  <pars genus=\"cunicula.pulvinus\"/>\n",
    "  <otium genus=\"cunicula.auscultat\"/>\n",
    "  <otium genus=\"cunicula.stolam_agitat\"/>\n",
    "</figura>\n",
    NIHIL
};

hic_manens constans character* constans _raccoon[] = {
    "<figura titulus=\"raccoon\">\n",
    "  <pars genus=\"procyon.caput\"/>\n",
    "  <pars genus=\"procyon.perspicilla\"/>\n",
    "  <pars genus=\"procyon.pilleus\"/>\n",
    "  <pars genus=\"procyon.truncus\"/>\n",
    "  <pars genus=\"procyon.vestis\"/>\n",
    "  <pars genus=\"procyon.bracchia\"/>\n",
    "  <pars genus=\"procyon.crura\"/>\n",
    "  <pars genus=\"procyon.cauda\"/>\n",
    "  <pars genus=\"procyon.baculum\"/>\n",
    "  <otium genus=\"procyon.vitra_aptat\"/>\n",
    "  <otium genus=\"procyon.pede_pulsat\"/>\n",
    "</figura>\n",
    NIHIL
};

hic_manens constans character* constans _salamander[] = {
    "<figura titulus=\"salamander\">\n",
    "  <pars genus=\"salamandra.caput\"/>\n",
    "  <pars genus=\"salamandra.perspicilla\"/>\n",
    "  <pars genus=\"salamandra.truncus\"/>\n",
    "  <pars genus=\"salamandra.vestis\"/>\n",
    "  <pars genus=\"salamandra.bracchia\"/>\n",
    "  <pars genus=\"salamandra.crura\"/>\n",
    "  <pars genus=\"salamandra.cauda\"/>\n",
    "  <pars genus=\"salamandra.favilla\"/>\n",
    "  <pars genus=\"salamandra.pala\"/>\n",
    "  <pars genus=\"salamandra.rutabulum\"/>\n",
    "</figura>\n",
    NIHIL
};

hic_manens constans HerosInfixus HEROES[] = {
    { "arctic_fox", _arctic_fox },
    { "fox", _fox },
    { "meerkat", _meerkat },
    { "mushroom", _mushroom },
    { "rabbit", _rabbit },
    { "raccoon", _raccoon },
    { "salamander", _salamander },
    { NIHIL, NIHIL }
};

constans HerosInfixus*
heroes_infixi (vacuum)
{
    redde HEROES;
}
