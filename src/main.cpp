#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <ArduinoJson.h>

// Configurações de rede
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// Configurações dos pinos
#define DHT_PIN 4
#define DHT_TYPE DHT22
#define LED_GREEN 2
#define LED_YELLOW 5
#define LED_RED 18
#define RELAY_PIN 19

// Objetos
DHT dht(DHT_PIN, DHT_TYPE);
WebServer server(80);

// Variáveis globais
float temperature = 0.0;
float humidity = 0.0;
bool autoMode = true;
bool fanStatus = false;
float tempThreshold = 25.0;

// HTML da interface web
const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Monitor IoT</title>
    <style>
        body { font-family: Arial; margin: 20px; background: #f0f2f5; }
        .container { max-width: 600px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; }
        .sensor-card { background: #f8f9fa; padding: 15px; margin: 10px 0; border-radius: 8px; text-align: center; }
        .sensor-value { font-size: 2em; font-weight: bold; color: #007bff; }
        button { padding: 10px 15px; margin: 5px; background: #007bff; color: white; border: none; border-radius: 4px; cursor: pointer; }
        input { padding: 8px; margin: 5px; border: 1px solid #ddd; border-radius: 4px; }
        .status { padding: 10px; margin: 10px 0; text-align: center; font-weight: bold; border-radius: 4px; }
        .status.on { background: #d4edda; color: #155724; }
        .status.off { background: #f8d7da; color: #721c24; }
    </style>
</head>
<body>
    <div class="container">
        <h1>Monitor IoT</h1>
        
        <div class="sensor-card">
            <h3>Temperatura</h3>
            <div class="sensor-value" id="temperature">--°C</div>
        </div>
        
        <div class="sensor-card">
            <h3>Umidade</h3>
            <div class="sensor-value" id="humidity">--%</div>
        </div>

        <div>
            <button onclick="toggleAutoMode()" id="autoBtn">Modo: Auto</button>
            <button onclick="toggleFan()" id="fanBtn" style="display:none">Ventilador</button>
            <br>
            <label>Limite: </label>
            <input type="number" id="tempThreshold" value="25" step="0.5" min="15" max="40">
            <button onclick="updateThreshold()">OK</button>
            <div class="status" id="fanStatus">Ventilador: OFF</div>
        </div>
    </div>

    <script>
        function updateData() {
            fetch('/data')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('temperature').textContent = data.temperature.toFixed(1) + '°C';
                    document.getElementById('humidity').textContent = data.humidity.toFixed(1) + '%';
                    
                    const fanStatus = document.getElementById('fanStatus');
                    fanStatus.textContent = 'Ventilador: ' + (data.fanStatus ? 'ON' : 'OFF');
                    fanStatus.className = 'status ' + (data.fanStatus ? 'on' : 'off');
                    
                    document.getElementById('autoBtn').textContent = 'Modo: ' + (data.autoMode ? 'Auto' : 'Manual');
                    document.getElementById('fanBtn').style.display = data.autoMode ? 'none' : 'inline-block';
                });
        }
        
        function toggleAutoMode() {
            fetch('/toggle-auto', {method: 'POST'}).then(() => updateData());
        }
        
        function toggleFan() {
            fetch('/toggle-fan', {method: 'POST'}).then(() => updateData());
        }
        
        function updateThreshold() {
            const threshold = document.getElementById('tempThreshold').value;
            fetch('/set-threshold', {
                method: 'POST',
                headers: {'Content-Type': 'application/json'},
                body: JSON.stringify({threshold: parseFloat(threshold)})
            });
        }
        
        setInterval(updateData, 2000);
        updateData();
    </script>
</body>
</html>
)rawliteral";

void setup() {
    Serial.begin(115200);
    
    // Configurar pinos
    pinMode(LED_GREEN, OUTPUT);
    pinMode(LED_YELLOW, OUTPUT);
    pinMode(LED_RED, OUTPUT);
    pinMode(RELAY_PIN, OUTPUT);
    
    // Inicializar sensor
    dht.begin();
    
    // Conectar WiFi
    WiFi.begin(ssid, password);
    Serial.print("Conectando ao WiFi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.print("Conectado! IP: ");
    Serial.println(WiFi.localIP());
    
    // Configurar rotas do servidor web
    server.on("/", HTTP_GET, []() {
        server.send(200, "text/html", htmlPage);
    });
    
    server.on("/data", HTTP_GET, []() {
        StaticJsonDocument<200> doc;
        doc["temperature"] = temperature;
        doc["humidity"] = humidity;
        doc["fanStatus"] = fanStatus;
        doc["autoMode"] = autoMode;
        doc["threshold"] = tempThreshold;
        
        String response;
        serializeJson(doc, response);
        server.send(200, "application/json", response);
    });
    
    server.on("/toggle-auto", HTTP_POST, []() {
        autoMode = !autoMode;
        server.send(200, "text/plain", "OK");
    });
    
    server.on("/toggle-fan", HTTP_POST, []() {
        if (!autoMode) {
            fanStatus = !fanStatus;
            digitalWrite(RELAY_PIN, fanStatus);
        }
        server.send(200, "text/plain", "OK");
    });
    
    server.on("/set-threshold", HTTP_POST, []() {
        if (server.hasArg("plain")) {
            StaticJsonDocument<100> doc;
            deserializeJson(doc, server.arg("plain"));
            tempThreshold = doc["threshold"];
        }
        server.send(200, "text/plain", "OK");
    });
    
    server.begin();
    Serial.println("Servidor web iniciado!");
}

void loop() {
    server.handleClient();
    
    // Ler sensores
    float newTemp = dht.readTemperature();
    float newHum = dht.readHumidity();
    
    if (!isnan(newTemp) && !isnan(newHum)) {
        temperature = newTemp;
        humidity = newHum;
    }
    
    // Controle automático
    if (autoMode) {
        if (temperature > tempThreshold && !fanStatus) {
            fanStatus = true;
            digitalWrite(RELAY_PIN, HIGH);
        } else if (temperature <= (tempThreshold - 2.0) && fanStatus) {
            fanStatus = false;
            digitalWrite(RELAY_PIN, LOW);
        }
    }
    
    // Controle dos LEDs indicadores
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(LED_YELLOW, LOW);
    digitalWrite(LED_RED, LOW);
    
    if (temperature < 20) {
        digitalWrite(LED_GREEN, HIGH);  // Temperatura baixa
    } else if (temperature < 25) {
        digitalWrite(LED_YELLOW, HIGH); // Temperatura normal
    } else {
        digitalWrite(LED_RED, HIGH);    // Temperatura alta
    }
    
    delay(1000);
}