# SAE-401

Projet universitaire dans lequel nous allons être amenés à sécuriser un data-center à l'aide de différents capteurs et services

<img width="1111" height="648" alt="plan-datacenter" src="https://github.com/user-attachments/assets/825e8b98-7cb4-4d96-b4b7-e68643e71325" />

Nos objectifs au cours de ce projet, ont été de mettre en place un système permettant de collecter et stocker des données mais aussi d'assurer la sécurité du datacenter. à l'aide de capteurs, nous avons eu la posibilité de mesurer des données comme la températuer et l'humidité dans les différentes partie de l'entreprise (zones tertiaire, d'hébergement et technique) à l'aide d'un micro-contrôleur. Pour faciliter la visualisation des données, nous avons également fait en sorte d'afficher les données récoltés.
Ci-dessous, vous pourrez trouver le plan du datacenter

<img width="890" height="648" alt="organisation-réseau" src="https://github.com/user-attachments/assets/96cb632c-20f1-4b0f-b7b1-c248f4c90fca" />

Pour ce projet de groupe, nous avons suivi l'organisation du réseau suivante:

<img width="890" height="648" alt="organisation-réseau" src="https://github.com/user-attachments/assets/ab1f2235-1fa8-45d1-8c37-7e22c2071c6a" />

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

Autour des besoins de l'entreprise, nous avons du organiser la topologie de notre projet. Cette organisation nous a donc ammener implémenter un certain nombre de capteur selon les zones 

Concernant la partie ESP32/ESP8266, leurs capteurs et leurs branchements, nous avons décider de faire un seul modèle que nous avons modifié selon les besoins des zones. Ci-dessous, vous pourrez voir notre modèle
<img width="981" height="658" alt="branchement-capteurs" src="https://github.com/user-attachments/assets/94f86788-fa0e-4f87-b0a1-97d72f55cfae" />
