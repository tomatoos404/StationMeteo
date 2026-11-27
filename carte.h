#ifndef CARTE_H
#define CARTE_H

#include <QString>
#include "hidapi.h"

// Pilote de la carte Velleman K8055
class Carte
{
private:
    hid_device *appareil;

public:
    Carte();
    ~Carte();
    int ouvrir();
    int lireAnalogique(int canal);
    void fermer();
    QString listerCartesVelleman();
};

#endif
