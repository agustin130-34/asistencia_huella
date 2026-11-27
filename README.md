# Sistema de asistencia con huella

**ESP32 + PHP + MySQL.** Cada persona apoya el dedo en el sensor, el ESP32 la identifica y registra la asistencia en una base de datos de XAMPP.

## Contenido

| Archivo | Qué hace |
|---|---|
| `base_de_datos/asistencia.sql` | Crea la base de datos. Se ejecuta en phpMyAdmin (pestaña SQL) |
| `servidor_xampp/asistencia/` | Servidor PHP. Se copia la carpeta `asistencia` a `C:\xampp\htdocs\` |
| `arduino/enroll/enroll.ino` | Registra huellas (ID + DNI) |
| `arduino/verify/verify.ino` | Toma asistencia (con LCD y buzzer) |

## Librerías de Arduino

Se instalan desde *Herramientas → Administrar bibliotecas*:

- **Adafruit Fingerprint Sensor Library** (Adafruit)
- **LiquidCrystal_PCF8574** (Matthias Hertel)

Placa: **ESP32 Dev Module** (paquete "esp32 by Espressif").

## Conexiones

| Componente | Conexión |
|---|---|
| Sensor de huella | VCC → 3.3V · GND → GND · TX → GPIO16 · RX → GPIO17 |
| LCD I2C | VCC → VIN · GND → GND · SDA → GPIO21 · SCL → GPIO22 |
| Buzzer | + → GPIO25 · − → GND |

## Puesta en marcha

1. En XAMPP, prender **Apache** y **MySQL**.
2. Ejecutar `asistencia.sql` en phpMyAdmin.
   > ⚠️ La primera línea del script borra la base si ya existe. Si ya tenés datos cargados, sacala antes de ejecutar.
3. Copiar `servidor_xampp/asistencia` a `C:\xampp\htdocs\asistencia`.
4. Ver la IP de la PC con `ipconfig` (Dirección IPv4) y ponerla en `SERVER` en los dos `.ino`. Revisar también `WIFI_SSID` y `WIFI_PASS` (red de 2.4 GHz).
5. Subir `enroll.ino`, abrir el monitor serie a **115200** con "Nueva línea" y registrar el ID y el DNI de cada persona.
6. Completar nombre, apellido y curso en phpMyAdmin (tabla `personas`).
7. Subir `verify.ino`.
8. Ver las asistencias en <http://localhost/asistencia/ver_asistencias.php>.

## Clave de la API

La `API_KEY` (`"epet34_clave"`) tiene que ser igual en `config.php` y en los dos `.ino`. Si el sistema se usa fuera de la red local, conviene cambiarla.
