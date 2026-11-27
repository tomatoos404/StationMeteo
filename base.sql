-- Base de la station météo
CREATE DATABASE IF NOT EXISTS station_meteo;
USE station_meteo;

-- Une ligne par mesure
CREATE TABLE IF NOT EXISTS mesures (
    id           INT AUTO_INCREMENT PRIMARY KEY,
    horodatage   DATETIME NOT NULL,   -- date et heure
    valeur_brute INT      NOT NULL,   -- valeur carte (0-255)
    tension      FLOAT    NOT NULL,   -- tension en V
    temperature  FLOAT    NOT NULL    -- température en °C
);
