# SAE-401

Ce GitHub a pour but de vous présenter notre projet universitaire dans lequel nous avons été amenés à sécuriser un data-center à l'aide de différents capteurs et services.

Nos objectifs au cours de ce projet, ont été de mettre en place un système permettant de collecter et stocker des données mais aussi d'assurer la sécurité du datacenter. à l'aide de capteurs, nous avons eu la posibilité de mesurer des données comme la températuer et l'humidité dans les différentes partie de l'entreprise (zones tertiaire, d'hébergement et technique) à l'aide d'un micro-contrôleur. Pour faciliter la visualisation des données, nous avons également fait en sorte d'afficher les données récoltés.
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


Pour ce projet de groupe, nous avons suivi l'organisation de base du réseau qui nous a été fournis en début de projet et que vous pourrez retrouver ci-dessous. Il faut savoir que les raspberry nous ont permit de mettre en place des Docker pour nos services mais aussi pour faire nos test.  


<img width="890" height="648" alt="organisation-réseau" src="https://github.com/user-attachments/assets/ab1f2235-1fa8-45d1-8c37-7e22c2071c6a" />


Autour des besoins de l'entreprise, nous avons du organiser la topologie de notre broker MQTT. Cette organisation nous a donc ammener implémenter un certain nombre de capteur et de créer les topics adéquat selon les zones. 


<img width="928" height="433" alt="arborescence-MQTT" src="https://github.com/user-attachments/assets/1ec770be-fc55-4e44-aaa2-d3fc49ad88b9" />


Concernant la partie ESP32/ESP8266, leurs capteurs et leurs branchements, nous avons décider de faire un seul modèle que nous avons modifié selon les besoins des zones. Ci-dessous, vous pourrez voir notre modèle


<img width="760" height="557" alt="branchement-capteurs" src="https://github.com/user-attachments/assets/9b8d1697-e2b9-40a5-a037-f61b517c7498" />

