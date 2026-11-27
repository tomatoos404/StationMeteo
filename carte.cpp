#include "carte.h"

// Identifiants USB de la K8055
const unsigned short VENDEUR_VELLEMAN = 0x10CF;
const unsigned short PRODUIT_K8055 = 0x5500;

Carte::Carte()
{
    appareil = NULL;
}

Carte::~Carte()
{
    fermer();
}

// Cherche la carte sur adresses 0-3
int Carte::ouvrir()
{
    fermer();
    hid_init();

    for (int adresse = 0; adresse < 4; adresse++)
    {
        appareil = hid_open(VENDEUR_VELLEMAN, PRODUIT_K8055 + adresse, NULL);
        if (appareil != NULL)
        {
            return adresse;
        }
    }
    return -1;
}

// Lit l'entrée analogique 1 ou 2
int Carte::lireAnalogique(int canal)
{
    if (appareil == NULL)
    {
        return -1;
    }

    unsigned char donnees[8];

    if (hid_read_timeout(appareil, donnees, 8, 1000) < 8)
    {
        return -1;
    }

    // Vide le tampon, garde le dernier
    while (hid_read_timeout(appareil, donnees, 8, 0) == 8)
    {
    }

    if (canal == 1)
    {
        return donnees[2];
    }
    else
    {
        return donnees[3];
    }
}

void Carte::fermer()
{
    if (appareil != NULL)
    {
        hid_close(appareil);
        appareil = NULL;
    }
    hid_exit();
}

// Liste les cartes Velleman (diagnostic)
QString Carte::listerCartesVelleman()
{
    hid_init();
    QString texte = "";
    hid_device_info *liste = hid_enumerate(VENDEUR_VELLEMAN, 0);
    hid_device_info *carteTrouvee = liste;

    while (carteTrouvee != NULL)
    {
        texte = texte + " PID=" + QString::number(carteTrouvee->product_id, 16);
        carteTrouvee = carteTrouvee->next;
    }
    hid_free_enumeration(liste);

    if (texte == "")
    {
        texte = " aucune carte Velleman vue par Windows";
    }
    return texte;
}
