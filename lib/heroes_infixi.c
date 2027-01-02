/* GENERATUM a tools/heroes_infigere.sh ex heroes/NAME.stml - noli manu mutare */
#include "heroes_infixi.h"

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
    "  <!-- in digitos surgens telescopio prospicit, a dextra ad sinistram -->\n",
    "  <otium titulus=\"speculatur\" duratio=\"7\">\n",
    "    <nota tempus=\"1.5\" pars=\"pelvis\" v=\"0 0.02 0.01 0\"/>\n",
    "    <nota tempus=\"2.1\" pars=\"pelvis\" v=\"0 0.14 0.03 0\"/>\n",
    "    <nota tempus=\"5.0\" pars=\"pelvis\" v=\"0 0.14 0.03 0\"/>\n",
    "    <nota tempus=\"5.5\" pars=\"pelvis\" v=\"0 -0.01 0 0\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"volutio\" v=\"0 0 0 0\"/>\n",
    "    <nota tempus=\"5.3\" pars=\"volutio\" v=\"0 0 0 0\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"truncus\" v=\"0 -12 0 0\"/>\n",
    "    <nota tempus=\"2.2\" pars=\"truncus\" v=\"0 -12 0 0\"/>\n",
    "    <nota tempus=\"4.0\" pars=\"truncus\" v=\"-3 14 0 0\"/>\n",
    "    <nota tempus=\"5.0\" pars=\"truncus\" v=\"-3 14 0 0\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"caput\" v=\"0 0 0 0\"/>\n",
    "    <nota tempus=\"5.1\" pars=\"caput\" v=\"0 0 0 0\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"manus_dex\" v=\"-0.22 2.95 0.55 -60\"/>\n",
    "    <nota tempus=\"5.1\" pars=\"manus_dex\" v=\"-0.22 2.95 0.55 -60\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"manus_sin\" v=\"0.60 1.74 0.10 0\"/>\n",
    "    <nota tempus=\"5.1\" pars=\"manus_sin\" v=\"0.60 1.74 0.10 0\"/>\n",
    "    <nota tempus=\"1.5\" pars=\"pes_sin\" v=\"0.25 0.21 0 6\"/>\n",
    "    <nota tempus=\"2.1\" pars=\"pes_sin\" v=\"0.25 0.34 0 32\"/>\n",
    "    <nota tempus=\"5.0\" pars=\"pes_sin\" v=\"0.25 0.34 0 32\"/>\n",
    "    <nota tempus=\"5.5\" pars=\"pes_sin\" v=\"0.25 0.18 0 0\"/>\n",
    "    <nota tempus=\"1.5\" pars=\"pes_dex\" v=\"-0.25 0.21 0 6\"/>\n",
    "    <nota tempus=\"2.1\" pars=\"pes_dex\" v=\"-0.25 0.34 0 32\"/>\n",
    "    <nota tempus=\"5.0\" pars=\"pes_dex\" v=\"-0.25 0.34 0 32\"/>\n",
    "    <nota tempus=\"5.5\" pars=\"pes_dex\" v=\"-0.25 0.18 0 0\"/>\n",
    "    <nota tempus=\"0\" pars=\"baculum\" v=\"-0.05 -0.99 0.09 1\"/>\n",
    "    <nota tempus=\"0.3\" pars=\"baculum\" v=\"-0.05 -0.95 0.25 1\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"baculum\" v=\"-0.21 0.03 0.98 1\"/>\n",
    "    <nota tempus=\"2.2\" pars=\"baculum\" v=\"-0.21 0.03 0.98 1\"/>\n",
    "    <nota tempus=\"4.0\" pars=\"baculum\" v=\"0.24 0.08 0.97 1\"/>\n",
    "    <nota tempus=\"5.1\" pars=\"baculum\" v=\"0.24 0.08 0.97 1\"/>\n",
    "    <nota tempus=\"6.3\" pars=\"baculum\" v=\"-0.05 -0.95 0.20 1\"/>\n",
    "    <nota tempus=\"7\" pars=\"baculum\" v=\"-0.05 -0.99 0.09 1\"/>\n",
    "  </otium>\n",
    "  <!-- sibilum ad os tollit, inspirat, bis breviter et semel diu flat -->\n",
    "  <otium titulus=\"sibilat\" duratio=\"5\">\n",
    "    <nota tempus=\"1.3\" pars=\"truncus\" v=\"-7 0 0 0\"/>\n",
    "    <nota tempus=\"1.6\" pars=\"truncus\" v=\"6 0 0 0\"/>\n",
    "    <nota tempus=\"1.85\" pars=\"truncus\" v=\"0 0 0 0\"/>\n",
    "    <nota tempus=\"2.05\" pars=\"truncus\" v=\"6 0 0 0\"/>\n",
    "    <nota tempus=\"2.4\" pars=\"truncus\" v=\"-5 0 0 0\"/>\n",
    "    <nota tempus=\"2.7\" pars=\"truncus\" v=\"10 0 0 0\"/>\n",
    "    <nota tempus=\"3.7\" pars=\"truncus\" v=\"10 0 0 0\"/>\n",
    "    <nota tempus=\"0.9\" pars=\"caput\" v=\"0 0 0 0\"/>\n",
    "    <nota tempus=\"1.3\" pars=\"caput\" v=\"-10 0 0 0\"/>\n",
    "    <nota tempus=\"1.6\" pars=\"caput\" v=\"3 0 0 0\"/>\n",
    "    <nota tempus=\"2.4\" pars=\"caput\" v=\"-8 0 0 0\"/>\n",
    "    <nota tempus=\"2.7\" pars=\"caput\" v=\"2 -12 0 0\"/>\n",
    "    <nota tempus=\"3.7\" pars=\"caput\" v=\"2 14 0 0\"/>\n",
    "    <nota tempus=\"0.45\" pars=\"manus_sin\" v=\"0.12 2.10 0.50 -40\"/>\n",
    "    <nota tempus=\"0.95\" pars=\"manus_sin\" v=\"0.12 2.72 0.74 -50\"/>\n",
    "    <nota tempus=\"3.8\" pars=\"manus_sin\" v=\"0.12 2.72 0.74 -50\"/>\n",
    "    <nota tempus=\"4.3\" pars=\"manus_sin\" v=\"0.14 2.10 0.50 -40\"/>\n",
    "    <nota tempus=\"0.45\" pars=\"focale\" v=\"0 0.13 0.99 0\"/>\n",
    "    <nota tempus=\"0.95\" pars=\"focale\" v=\"0 0.13 0.99 1\"/>\n",
    "    <nota tempus=\"3.8\" pars=\"focale\" v=\"0 0.13 0.99 1\"/>\n",
    "    <nota tempus=\"4.3\" pars=\"focale\" v=\"0 0.13 0.99 0\"/>\n",
    "  </otium>\n",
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
