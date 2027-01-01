/* GENERATUM a tools/heroes_infigere.sh ex heroes/*.stml - noli manu mutare */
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
