SISTEMA DE ASISTENCIA CON HUELLA - ESP32 + PHP + MySQL
=======================================================

CONTENIDO
---------
base_de_datos/asistencia.sql      -> Ejecutar en phpMyAdmin (pestaña SQL)
servidor_xampp/asistencia/        -> Copiar la carpeta "asistencia" a C:\xampp\htdocs\
arduino/enroll/enroll.ino         -> Registrar huellas (ID + DNI)
arduino/verify/verify.ino         -> Tomar asistencia (con LCD y buzzer)

LIBRERIAS ARDUINO (Herramientas -> Administrar bibliotecas)
-----------------------------------------------------------
- Adafruit Fingerprint Sensor Library (Adafruit)
- LiquidCrystal_PCF8574 (Matthias Hertel)
Placa: ESP32 Dev Module (paquete "esp32 by Espressif")

CONEXIONES
----------
Sensor de huella:  VCC->3.3V  GND->GND  TX->GPIO16  RX->GPIO17
LCD I2C:           VCC->VIN   GND->GND  SDA->GPIO21 SCL->GPIO22
Buzzer:            + ->GPIO25  - ->GND

PUESTA EN MARCHA
----------------
1. XAMPP: prender Apache y MySQL.
2. Ejecutar asistencia.sql en phpMyAdmin.
3. Copiar servidor_xampp/asistencia a C:\xampp\htdocs\asistencia
4. Ver la IP de la PC con "ipconfig" (Direccion IPv4) y ponerla en SERVER
   en los dos .ino. Revisar tambien WIFI_SSID y WIFI_PASS (red de 2.4 GHz).
5. Subir enroll.ino, monitor serie a 115200 con "Nueva linea",
   registrar ID y DNI de cada persona.
6. Completar nombre, apellido y curso en phpMyAdmin (tabla personas).
7. Subir verify.ino.
8. Ver asistencias en http://localhost/asistencia/ver_asistencias.php

La API_KEY ("epet34_clave") tiene que ser igual en config.php y en los dos .ino.
