#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// WiFi Access Point Einstellungen
const char* ssid = "RepairCafe-Wi";
const char* password = "12345678";

// Webserver auf Port 80
ESP8266WebServer server(80);

// Integer Wert (1-99)
int currentValue = 1;

// HTML-Seite
const char htmlPage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>RepairCafe-Wi Display</title>
  <style>
    body {
      font-family: Arial, sans-serif;
      max-width: 600px;
      margin: 50px auto;
      padding: 20px;
      background-color: #f0f0f0;
    }
    .container {
      background-color: white;
      padding: 30px;
      border-radius: 10px;
      box-shadow: 0 2px 10px rgba(0,0,0,0.1);
    }
    h1 {
      color: #333;
      text-align: center;
    }
    .value-display {
      font-size: 48px;
      font-weight: bold;
      text-align: center;
      margin: 20px 0;
      padding: 20px;
      background-color: #e8f4f8;
      border-radius: 8px;
      color: #2196F3;
    }
    .button-group {
      display: flex;
      justify-content: center;
      gap: 20px;
      margin: 20px 0;
    }
    button {
      font-size: 24px;
      padding: 15px 30px;
      border: none;
      border-radius: 5px;
      cursor: pointer;
      transition: all 0.3s;
    }
    .btn-minus {
      background-color: #f44336;
      color: white;
    }
    .btn-minus:hover {
      background-color: #da190b;
    }
    .btn-plus {
      background-color: #4CAF50;
      color: white;
    }
    .btn-plus:hover {
      background-color: #45a049;
    }
    .input-group {
      margin: 30px 0;
      text-align: center;
    }
    .input-group label {
      display: block;
      margin-bottom: 10px;
      font-size: 18px;
      color: #555;
    }
    .input-group input {
      font-size: 20px;
      padding: 10px;
      width: 150px;
      text-align: center;
      border: 2px solid #ddd;
      border-radius: 5px;
    }
    .btn-set {
      background-color: #2196F3;
      color: white;
      font-size: 18px;
      padding: 10px 30px;
      margin-left: 10px;
    }
    .btn-set:hover {
      background-color: #0b7dda;
    }
  </style>
</head>
<body>
  <div class="container">
    <h1>RepairCafe-Wi Display</h1>
    
    <div class="value-display" id="valueDisplay">
      %VALUE%
    </div>
    
    <div class="button-group">
      <button class="btn-minus" onclick="changeValue(-1)">−</button>
      <button class="btn-plus" onclick="changeValue(1)">+</button>
    </div>
    
    <div class="input-group">
      <label for="inputValue">Wert eingeben (0-99):</label>
      <input type="number" id="inputValue" min="0" max="99" value="%VALUE%">
      <button class="btn-set" onclick="setValue()">Setzen</button>
    </div>
  </div>

  <script>
    let isEditingInput = false;

    const inputElement = document.getElementById('inputValue');
    inputElement.addEventListener('focus', () => {
      isEditingInput = true;
    });

    inputElement.addEventListener('blur', () => {
      isEditingInput = false;
    });

    function updateDisplay(value) {
      document.getElementById('valueDisplay').textContent = value;
      if (!isEditingInput) {
        document.getElementById('inputValue').value = value;
      }
    }

    function changeValue(delta) {
      fetch('/change?delta=' + delta)
        .then(response => response.json())
        .then(data => {
          updateDisplay(data.value);
        })
        .catch(error => console.error('Error:', error));
    }

    function setValue() {
      const input = document.getElementById('inputValue');
      let value = parseInt(input.value);
      
      if (isNaN(value)) value = 1;
      if (value < 1 || value > 99) value = 1;
      
      fetch('/set?value=' + value)
        .then(response => response.json())
        .then(data => {
          isEditingInput = false;
          updateDisplay(data.value);
        })
        .catch(error => console.error('Error:', error));
    }

    // Aktualisiere Wert alle 2 Sekunden
    setInterval(() => {
      fetch('/getValue')
        .then(response => response.json())
        .then(data => {
          updateDisplay(data.value);
        })
        .catch(error => console.error('Error:', error));
    }, 2000);
  </script>
</body>
</html>
)rawliteral";

// Handler für Root-Seite
void handleRoot() {
  String html = String(htmlPage);
  html.replace("%VALUE%", String(currentValue));
  server.send(200, "text/html", html);
}

// Handler für Wert-Änderung (Plus/Minus)
void handleChange() {
  if (server.hasArg("delta")) {
    int delta = server.arg("delta").toInt();
    currentValue += delta;
    
    // Begrenzung auf 1-99
    if (currentValue < 1 || currentValue > 99) currentValue = 1;
  }
  
  String json = "{\"value\":" + String(currentValue) + "}";
  server.send(200, "application/json", json);
}

// Handler für direktes Setzen des Werts
void handleSet() {
  if (server.hasArg("value")) {
    int newValue = server.arg("value").toInt();
    
    // Begrenzung auf 0-99
    if (newValue < 0) newValue = 0;
    if (newValue > 99) newValue = 99;
    
    currentValue = newValue;
  }
  
  String json = "{\"value\":" + String(currentValue) + "}";
  server.send(200, "application/json", json);
}

// Handler zum Abrufen des aktuellen Werts
void handleGetValue() {
  String json = "{\"value\":" + String(currentValue) + "}";
  server.send(200, "application/json", json);
}

void setup() {
  // Serielle Kommunikation initialisieren
  Serial.begin(115200);
  delay(500);  // Warten bis Serial bereit ist
  
  // Bootloader-Output überspringen
  Serial.println("\n\n\n");
  Serial.println("=====================================");
  Serial.println("   ESP8266 Web Server gestartet");
  Serial.println("=====================================\n");
  
  // WiFi Access Point starten
  Serial.print("Initialisiere WiFi Access Point...");
  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  Serial.println(" OK");
  
  // IP-Adresse anzeigen
  IPAddress IP = WiFi.softAPIP();
  Serial.println("\n--- WiFi Konfiguration ---");
  Serial.print("SSID:       ");
  Serial.println(ssid);
  Serial.print("Passwort:   ");
  Serial.println(password);
  Serial.print("IP-Adresse: ");
  Serial.println(IP);
  Serial.println("--------------------------\n");
  
  // Route-Handler registrieren
  Serial.println("Registriere API-Endpunkte:");
  server.on("/", handleRoot);
  Serial.println("  GET /");
  server.on("/change", handleChange);
  Serial.println("  GET /change?delta=X");
  server.on("/set", handleSet);
  Serial.println("  GET /set?value=X");
  server.on("/getValue", handleGetValue);
  Serial.println("  GET /getValue");
  
  // Webserver starten
  server.begin();
  Serial.println("\n✓ Webserver läuft auf Port 80");
  Serial.println("✓ Bereit für Verbindungen");
  Serial.println("\nÖffne im Browser: http://" + IP.toString());
  Serial.println("=====================================\n");
}

void loop() {
  server.handleClient();
}