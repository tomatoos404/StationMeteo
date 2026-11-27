#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QCoreApplication>
#include <QSettings>
#include <QSqlQuery>
#include <QSqlError>
#include <QDateTime>

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Une mesure à chaque tick
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(faireMesure()));

    bdd = QSqlDatabase::addDatabase("QMYSQL");

    nbMesures = 0;
    ui->boutonArreter->setEnabled(false);
}

MainWindow::~MainWindow()
{
    timer->stop();
    carte.fermer();
    bdd.close();
    delete ui;
}

// Ouvre la carte, lance les mesures
void MainWindow::on_boutonDemarrer_clicked()
{
    int adresse = carte.ouvrir();
    if (adresse == -1)
    {
        ui->labelEtat->setText("Carte K8055 introuvable :" + carte.listerCartesVelleman());
        return;
    }
    ui->labelEtat->setText("Carte ouverte à l'adresse " + QString::number(adresse));

    if (connecterBDD() == true)
    {
        ui->labelBDD->setText("Base de données : connectée");
    }
    else
    {
        ui->labelBDD->setText("Base de données : erreur de connexion");
    }

    nbMesures = 0;
    timer->start(PERIODE);
    ui->boutonDemarrer->setEnabled(false);
    ui->boutonArreter->setEnabled(true);
    faireMesure();
}

// Stoppe tout et libère la carte
void MainWindow::on_boutonArreter_clicked()
{
    timer->stop();
    carte.fermer();
    bdd.close();
    ui->labelEtat->setText("Mesures arrêtées");
    ui->labelBDD->setText("Base de données : déconnectée");
    ui->boutonDemarrer->setEnabled(true);
    ui->boutonArreter->setEnabled(false);
}

// Lit, convertit, affiche puis enregistre
void MainWindow::faireMesure()
{
    if (nbMesures >= NB_MESURES_MAX)
    {
        on_boutonArreter_clicked();
        ui->labelEtat->setText("Fin des 5 minutes de mesure");
        return;
    }

    int valeur = carte.lireAnalogique(CANAL_SONDE);

    if (valeur < 0 || valeur > 255)
    {
        ui->labelEtat->setText("Erreur de lecture de la carte");
        return;
    }

    // Conversion 0-255 vers 0-5 V
    double tension = valeur * 5.0 / 255.0;

    double temperature = A * valeur + B;

    nbMesures = nbMesures + 1;
    ui->labelTension->setText("Tension : " + QString::number(tension, 'f', 2) + " V  (valeur lue : " + QString::number(valeur) + ")");
    ui->labelTemperature->setText(QString::number(temperature, 'f', 1) + " °C");
    ui->labelMesure->setText("Mesure n° " + QString::number(nbMesures) + " sur " + QString::number(NB_MESURES_MAX));

    if (bdd.isOpen() == true)
    {
        enregistrerMesure(valeur, tension, temperature);
    }
}

// Connexion MySQL via config.ini
bool MainWindow::connecterBDD()
{
    QString chemin = QCoreApplication::applicationDirPath() + "/config.ini";
    QSettings config(chemin, QSettings::IniFormat);

    bdd.setHostName(config.value("mysql/hote").toString());
    bdd.setPort(config.value("mysql/port").toInt());
    bdd.setDatabaseName(config.value("mysql/base").toString());
    bdd.setUserName(config.value("mysql/utilisateur").toString());
    bdd.setPassword(config.value("mysql/motdepasse").toString());

    return bdd.open();
}

// Insère une mesure dans la table
void MainWindow::enregistrerMesure(int valeur, double tension, double temperature)
{
    QSqlQuery requete;
    requete.prepare("INSERT INTO mesures (horodatage, valeur_brute, tension, temperature) "
                    "VALUES (:horodatage, :valeur, :tension, :temperature)");
    requete.bindValue(":horodatage", QDateTime::currentDateTime());
    requete.bindValue(":valeur", valeur);
    requete.bindValue(":tension", tension);
    requete.bindValue(":temperature", temperature);

    if (requete.exec() == false)
    {
        ui->labelBDD->setText("Erreur d'enregistrement : " + requete.lastError().text());
    }
}
