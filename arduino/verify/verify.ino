#include <WiFi.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <LiquidCrystal_PCF8574.h>
#include <Adafruit_Fingerprint.h>

// ---- CONFIGURAR ----
const char* WIFI_SSID = "";
const char* WIFI_PASS = "";
const String SERVER   = "http://ipv4/asistencia/";
const String API_KEY  = "epet34_clave";
const int DISPOSITIVO_ID = 1;   // id en la tabla dispositivos
// --------------------

#define FP_RX 16
#define FP_TX 17
#define I2C_SDA 21
#define I2C_SCL 22
const int pinBuzzer = 25;

LiquidCrystal_PCF8574 lcd(0x27);   // si no anda, proba 0x3F
HardwareSerial mySerial(2);
Adafruit_Fingerprint finger = Adafruit_Fingerprint(&mySerial);

void beep(int ms) {
  digitalWrite(pinBuzzer, HIGH);
  delay(ms);
  digitalWrite(pinBuzzer, LOW);
}

void mostrar(const String& l1, const String& l2) {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(l1.substring(0, 16));
  lcd.setCursor(0, 1); lcd.print(l2.substring(0, 16));
}

String enviarPost(const String& archivo, const String& datos) {
  if (WiFi.status() != WL_CONNECTED) return "ERR;Sin WiFi";
  HTTPClient http;
  http.begin(SERVER + archivo);
  http.setTimeout(5000);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  int code = http.POST(datos);
  String resp = (code == 200) ? http.getString() : "ERR;Sin servidor";
  http.end();
  resp.trim();
  return resp;
}

void setup() {
  Serial.begin(115200);
  pinMode(pinBuzzer, OUTPUT);
  digitalWrite(pinBuzzer, LOW);

  Wire.begin(I2C_SDA, I2C_SCL);
  lcd.begin(16, 2);
  lcd.setBacklight(255);
  mostrar("Iniciando...", "");

  mySerial.begin(57600, SERIAL_8N1, FP_RX, FP_TX);
  finger.begin(57600);
  if (!finger.verifyPassword()) {
    Serial.println("Sensor no encontrado");
    mostrar("Sensor no", "encontrado");
    while (1) delay(1);
  }

  mostrar("Conectando WiFi", "");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(500);
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  mostrar("Sistema listo", WiFi.localIP().toString());
  delay(2000);
  lcd.clear();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    mostrar("Sin WiFi", "Reconectando...");
    WiFi.reconnect();
    delay(3000);
    return;
  }
  checkFingerprint();
}

void checkFingerprint() {
  uint8_t p = finger.getImage();

  if (p == FINGERPRINT_NOFINGER) {
    lcd.setCursor(0, 0); lcd.print("Pone el dedo    ");
    lcd.setCursor(0, 1); lcd.print("                ");
    delay(300);
    return;
  }

  if (p != FINGERPRINT_OK) {
    mostrar("Error de escaneo", "");
    delay(1000);
    return;
  }

  if (finger.image2Tz() != FINGERPRINT_OK) {
    mostrar("Intenta otra vez", "");
    delay(1000);
    return;
  }

  p = finger.fingerFastSearch();

  if (p == FINGERPRINT_OK) {
    mostrar("Registrando...", "");

    String resp = enviarPost("asistencia.php",
      "key=" + API_KEY +
      "&huella_id=" + String(finger.fingerID) +
      "&dispositivo_id=" + String(DISPOSITIVO_ID));

    Serial.println("Servidor: " + resp);

    int sep = resp.indexOf(';');
    String estado = sep > 0 ? resp.substring(0, sep) : "ERR";
    String msg    = sep > 0 ? resp.substring(sep + 1) : "Resp invalida";

    if (estado == "OK") {
      mostrar("Presente!", msg);
      beep(100); delay(100); beep(100);
    } else if (estado == "DUP") {
      mostrar("Ya registrado", msg);
      beep(300);
    } else {
      mostrar("Error", msg);
      beep(1000);
    }
    delay(2500);
    lcd.clear();
  }
  else if (p == FINGERPRINT_NOTFOUND) {
    mostrar("Acceso denegado", "Intenta otra vez");
    beep(1000);
    delay(1000);
    lcd.clear();
  }
  else {
    mostrar("Error busqueda", "");
    delay(1000);
    lcd.clear();
  }
}
