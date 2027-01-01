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
    "\n",
    "  <otium titulus=\"pala_nititur\" duratio=\"7\">\n",
    "    <nota pars=\"pelvis\" tempus=\"1.3\" v=\"-0.13 -0.06 0 0\"/>\n",
    "    <nota pars=\"pelvis\" tempus=\"3.4\" v=\"-0.14 -0.08 0 0\"/>\n",
    "    <nota pars=\"pelvis\" tempus=\"5.7\" v=\"-0.13 -0.06 0 0\"/>\n",
    "    <nota pars=\"volutio\" tempus=\"1.3\" v=\"0 8 4 0\"/>\n",
    "    <nota pars=\"volutio\" tempus=\"5.7\" v=\"0 8 4 0\"/>\n",
    "    <nota pars=\"truncus\" tempus=\"1.3\" v=\"2 2 5 0\"/>\n",
    "    <nota pars=\"truncus\" tempus=\"3.4\" v=\"5 2 6 0\"/>\n",
    "    <nota pars=\"truncus\" tempus=\"5.7\" v=\"2 2 5 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"1.3\" v=\"-4 8 -12 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"2.3\" v=\"-8 30 -12 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"3.6\" v=\"-8 30 -12 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"4.4\" v=\"4 -4 -10 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"5.7\" v=\"4 -2 -10 0\"/>\n",
    "    <nota pars=\"manus_sin\" tempus=\"1.3\" v=\"0.64 1.56 0.04 -20\"/>\n",
    "    <nota pars=\"manus_sin\" tempus=\"5.7\" v=\"0.64 1.56 0.04 -20\"/>\n",
    "    <nota pars=\"manus_dex\" tempus=\"1.3\" v=\"-0.94 1.84 0.20 20\"/>\n",
    "    <nota pars=\"manus_dex\" tempus=\"5.7\" v=\"-0.94 1.84 0.20 20\"/>\n",
    "    <nota pars=\"baculum\" tempus=\"1.3\" v=\"-1.38 0 0.26 2\"/>\n",
    "    <nota pars=\"baculum\" tempus=\"5.7\" v=\"-1.38 0 0.26 2\"/>\n",
    "    <nota pars=\"pes_sin\" tempus=\"0.7\" v=\"0.24 0.18 -0.03 0\"/>\n",
    "    <nota pars=\"pes_sin\" tempus=\"1.05\" v=\"0.14 0.36 0.20 10\"/>\n",
    "    <nota pars=\"pes_sin\" tempus=\"1.4\" v=\"-0.02 0.285 0.36 34\"/>\n",
    "    <nota pars=\"pes_sin\" tempus=\"5.5\" v=\"-0.02 0.285 0.36 34\"/>\n",
    "    <nota pars=\"pes_sin\" tempus=\"5.9\" v=\"0.14 0.36 0.18 10\"/>\n",
    "    <nota pars=\"pes_sin\" tempus=\"6.3\" v=\"0.27 0.18 -0.03 0\"/>\n",
    "  </otium>\n",
    "  <otium titulus=\"vitra_terget\" duratio=\"6.5\">\n",
    "    <nota pars=\"manus_sin\" tempus=\"0.9\" v=\"0.14 2.87 0.76 -50\"/>\n",
    "    <nota pars=\"manus_sin\" tempus=\"1.3\" v=\"0.40 2.97 0.70 -50\"/>\n",
    "    <nota pars=\"manus_sin\" tempus=\"1.7\" v=\"0.14 2.87 0.76 -50\"/>\n",
    "    <nota pars=\"manus_sin\" tempus=\"2.1\" v=\"0.40 2.97 0.70 -50\"/>\n",
    "    <nota pars=\"manus_sin\" tempus=\"2.6\" v=\"0.14 2.87 0.76 -50\"/>\n",
    "    <nota pars=\"manus_sin\" tempus=\"3.4\" v=\"0.56 1.75 0.28 -15\"/>\n",
    "    <nota pars=\"truncus\" tempus=\"0.9\" v=\"6 3 0 0\"/>\n",
    "    <nota pars=\"truncus\" tempus=\"2.6\" v=\"6 3 0 0\"/>\n",
    "    <nota pars=\"truncus\" tempus=\"3.4\" v=\"-3 0 0 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"0.9\" v=\"10 6 4 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"1.3\" v=\"7 6 7 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"1.7\" v=\"11 6 3 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"2.1\" v=\"7 6 7 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"2.6\" v=\"10 6 4 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"3.3\" v=\"-6 18 -4 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"4.1\" v=\"2 34 10 0\"/>\n",
    "    <nota pars=\"caput\" tempus=\"5.3\" v=\"2 34 10 0\"/>\n",
    "    <nota pars=\"flamma\" tempus=\"2.8\" v=\"0 0 0 0\"/>\n",
    "    <nota pars=\"flamma\" tempus=\"3.5\" v=\"0.9 0 0 0\"/>\n",
    "    <nota pars=\"flamma\" tempus=\"4.2\" v=\"0.5 0 0 0\"/>\n",
    "    <nota pars=\"flamma\" tempus=\"4.7\" v=\"0.8 0 0 0\"/>\n",
    "    <nota pars=\"flamma\" tempus=\"5.6\" v=\"0 0 0 0\"/>\n",
    "  </otium>\n",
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
