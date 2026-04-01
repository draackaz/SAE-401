# SAE-401

Ce GitHub a pour but de vous présenter notre projet universitaire dans lequel nous avons été amenés à sécuriser un data-center à l'aide de différents capteurs et services.

Nos objectifs au cours de ce projet ont été de mettre en place un système permettant de collecter, transmettre et stocker des données tout en assurant la sécurité du datacenter.
A l'aide de capteurs, nous avons eu la possibilité de mesurer des données comme la température et l'humidité dans les différentes parties de l'entreprise (zones tertiaire, d'hébergement et technique) et de transmettre ces informations grâce à un micro-contrôleur. Pour faciliter la visualisation des données, nous avons également fait en sorte d'afficher les données récoltées.
Ci-dessous, vous pourrez trouver le plan du datacenter

<img width="1111" height="648" alt="plan-datacenter" src="https://github.com/user-attachments/assets/825e8b98-7cb4-4d96-b4b7-e68643e71325" />

Pour réaliser ce réseau, nous avons eu besoin d'utiliser le matériel suivant :
- Borne Linksys
- Câbles réseaux
- 3 ESP8266
- 2 raspberryPi 4
- Câbles Dupont male-male
- Câbles Dupont male-femelle
- 3 capteurs de fumée MQ135
- 3 capteurs de température et d'humidité DHT22
- 2 capteurs de présence HC-SR501
- 2 capteur RFID PN532
- Un capteur de vibration "tilt" HW-483
- 3 breadboard

Pour ce projet de groupe, nous avons suivi l'organisation de base du réseau qui nous a été fournie en début de projet et que vous pourrez retrouver ci-dessous. Il faut savoir que les Raspberry nous ont permis de mettre en place des Docker pour nos services mais aussi pour faire nos tests. Pour notre installation, nous avons mis de côté InfluxDB au profit de MariaDB et avons utilisé Grafana pour notre dashboard.

<img width="890" height="648" alt="organisation-réseau" src="https://github.com/user-attachments/assets/ab1f2235-1fa8-45d1-8c37-7e22c2071c6a" />

Autour des besoins de l'entreprise, nous avons dû organiser la topologie de notre broker MQTT. Cette organisation nous a donc amené à implémenter un certain nombre de capteurs et à créer les topics adéquats selon les zones.

<img width="871" height="462" alt="arborescence-MQTT" src="https://github.com/user-attachments/assets/f954f22a-786b-4b16-be56-546893db7abd" />

Concernant la partie ESP32/ESP8266 avec leurs capteurs et leurs branchements ; nous avons décidé de faire un seul modèle avec tous les composants que nous avons modifiés selon les besoins des zones. Ci-dessous, vous pourrez voir notre modèle.

<img width="760" height="557" alt="branchement-capteurs" src="https://github.com/user-attachments/assets/9b8d1697-e2b9-40a5-a037-f61b517c7498" />
