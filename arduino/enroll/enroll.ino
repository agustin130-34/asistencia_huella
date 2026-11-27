#include <WiFi.h>
#include <HTTPClient.h>
#include <Adafruit_Fingerprint.h>

// ---- CONFIGURAR ----
const char* WIFI_SSID = "";
const char* WIFI_PASS = "";
const String SERVER   = "http://ipv4/asistencia/";
const String API_KEY  = "epet34_clave";
// --------------------

#define FP_RX 16   // Sensor TX -> GPIO16
#define FP_TX 17   // Sensor RX -> GPIO17

HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

uint8_t id;

String leerLinea() {
  while (Serial.available()) Serial.read();
  while (!Serial.available()) delay(10);
  String s = Serial.readStringUntil('\n');
  s.trim();
  return s;
}

// Codifica texto para mandarlo por POST (espacios, tildes, ñ, etc.)
String urlEncode(const String& s) {
  String out;
  const char* hex = "0123456789ABCDEF";
  for (unsigned int i = 0; i < s.length(); i++) {
    uint8_t c = s[i];
    if (isalnum(c) || c == '-' || c == '_' || c == '.') {
      out += (char)c;
    } else {
      out += '%';
      out += hex[c >> 4];
      out += hex[c & 0x0F];
    }
  }
  return out;
}

String enviarPost(const String& archivo, const String& datos) {
  if (WiFi.status() != WL_CONNECTED) return "ERR;Sin WiFi";
  Serial.println("Enviando a: " + SERVER + archivo);
  HTTPClient http;
  http.begin(SERVER + archivo);
  http.setTimeout(5000);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  int code = http.POST(datos);
  String resp = (code == 200) ? http.getString() : "ERR;HTTP " + String(code);
  http.end();
  resp.trim();
  return resp;
}

void setup() {
  Serial.begin(115200);
  delay(100);

  mySerial.begin(57600, SERIAL_8N1, FP_RX, FP_TX);
  finger.begin(57600);

  if (!finger.verifyPassword()) {
    Serial.println("Sensor no encontrado");
    while (1) delay(1);
  }
  Serial.println("Sensor encontrado");

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Conectando WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.print("\nConectado. IP: ");
  Serial.println(WiFi.localIP());
}

void loop() {
  Serial.println("\nIngresa ID de huella (1-127):");
  int input = leerLinea().toInt();
  if (input < 1 || input > 127) {
    Serial.println("ID invalido");
    return;
  }
  id = input;

  Serial.println("Ingresa DNI (sin puntos):");
  String dni = leerLinea();
  if (dni.length() < 7 || dni.length() > 9) {
    Serial.println("DNI invalido");
    return;
  }

  Serial.println("Ingresa NOMBRE:");
  String nombre = leerLinea();
  if (nombre.length() == 0) {
    Serial.println("Nombre invalido");
    return;
  }

  Serial.println("Ingresa APELLIDO:");
  String apellido = leerLinea();
  if (apellido.length() == 0) {
    Serial.println("Apellido invalido");
    return;
  }

  Serial.print("Registrando ID #"); Serial.print(id);
  Serial.print(" -> "); Serial.print(apellido); Serial.print(", "); Serial.print(nombre);
  Serial.print(" (DNI "); Serial.print(dni); Serial.println(")");

  if (getFingerprintEnroll() != FINGERPRINT_OK) {
    Serial.println("Fallo el registro, proba de nuevo");
    return;
  }

  String resp = enviarPost("registrar_huella.php",
                           "key=" + API_KEY +
                           "&huella_id=" + String(id) +
                           "&dni=" + dni +
                           "&nombre=" + urlEncode(nombre) +
                           "&apellido=" + urlEncode(apellido));
  Serial.println("Servidor: " + resp);
}

uint8_t waitForImage(const char* msg) {
  int p = -1;
  while (p != FINGERPRINT_OK) {
    p = finger.getImage();
    switch (p) {
      case FINGERPRINT_OK:               Serial.println("Imagen tomada"); break;
      case FINGERPRINT_NOFINGER:         Serial.println(msg); delay(500); break;
      case FINGERPRINT_PACKETRECIEVEERR: Serial.println("Error de comunicacion"); return p;
      case FINGERPRINT_IMAGEFAIL:        Serial.println("Error de imagen"); return p;
      default:                           Serial.println("Error desconocido"); return p;
    }
  }
  return FINGERPRINT_OK;
}

uint8_t getFingerprintEnroll() {
  uint8_t p;

  p = waitForImage("Apoya el dedo...");
  if (p != FINGERPRINT_OK) return p;
  p = finger.image2Tz(1);
  if (p != FINGERPRINT_OK) { Serial.println("Error al convertir"); return p; }

  Serial.println("Saca el dedo");
  delay(2000);
  while (finger.getImage() != FINGERPRINT_NOFINGER) delay(50);

  p = waitForImage("Apoya el mismo dedo otra vez...");
  if (p != FINGERPRINT_OK) return p;
  p = finger.image2Tz(2);
  if (p != FINGERPRINT_OK) { Serial.println("Error al convertir"); return p; }

  p = finger.createModel();
  if (p == FINGERPRINT_ENROLLMISMATCH) { Serial.println("Las huellas no coinciden"); return p; }
  if (p != FINGERPRINT_OK) { Serial.println("Error al crear modelo"); return p; }

  p = finger.storeModel(id);
  if (p != FINGERPRINT_OK) { Serial.println("Error al guardar"); return p; }

  Serial.println("Huella guardada en el sensor");
  return FINGERPRINT_OK;
}
