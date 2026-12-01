
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "ESP32-WALKIE";
const char* password = "walkie123";

WebServer server(80);

bool pttPressed = false;

void handleRoot() {
  String page = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 Walkie Talkie</title>
<style>
body {
  background: #202020;
  color: white;
  font-family: Arial;
  text-align: center;
  padding-top: 40px;
}
button {
  width: 220px;
  height: 220px;
  border-radius: 50%;
  border: none;
  background: #1685e8;
  color: white;
  font-size: 28px;
  font-weight: bold;
}
button:active {
  background: #e53935;
}
</style>
</head>
<body>
<h2>ESP32 INTERNET WALKIE TALKIE</h2>
<p id="status">READY</p>
<button id="ptt">PUSH TO TALK</button>

<script>
const b = document.getElementById('ptt');
const s = document.getElementById('status');

async function sendPTT(state) {
  try {
    await fetch('/ptt?state=' + state);
    s.textContent = state ? 'PTT PRESSED' : 'READY';
  } catch(e) {
    s.textContent = 'CONNECTION ERROR';
  }
}

b.addEventListener('pointerdown', e => {
  e.preventDefault();
  sendPTT(1);
});

b.addEventListener('pointerup', () => sendPTT(0));
b.addEventListener('pointerleave', () => sendPTT(0));
b.addEventListener('pointercancel', () => sendPTT(0));
</script>
</body>
</html>
)rawliteral";

  server.send(200, "text/html", page);
}

void handlePTT() {
  pttPressed = server.arg("state") == "1";

  Serial.println(pttPressed ? "PTT ON" : "PTT OFF");

  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(115200);

  WiFi.softAP(ssid, password);

  Serial.println("ESP32 WALKIE TALKIE");
  Serial.print("IP ADDRESS: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", handleRoot);
  server.on("/ptt", handlePTT);

  server.begin();

  Serial.println("SERVER STARTED");
}

void loop() {
  server.handleClient();
}
