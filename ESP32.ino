
#include <WiFi.h>
#include <WebServer.h>

const char* ssid = "AIMLA";
const char* password = "12345678";

WebServer server(80);

const int ledPin = 2;
bool ledState = false;

const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<title>AIMLA | IoT Control</title>

<style>
* {
  margin: 0;
  padding: 0;
  box-sizing: border-box;
}

body {
  background: #080c18;
  color: white;
  font-family: Arial, sans-serif;
  min-height: 100vh;
  padding: 25px;
}

body:before {
  content: "";
  position: fixed;
  width: 450px;
  height: 450px;
  background: #1749b8;
  filter: blur(180px);
  opacity: .22;
  top: -180px;
  left: -100px;
  z-index: -1;
}

.dashboard {
  max-width: 1050px;
  margin: auto;
}

/* HEADER */

header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 35px;
}

.brand {
  font-size: 30px;
  font-weight: 900;
  letter-spacing: 6px;
  color: #47dfff;
}

.brand span {
  color: white;
}

.tagline {
  color: #74849f;
  font-size: 11px;
  letter-spacing: 3px;
  margin-top: 5px;
}

.connection {
  border: 1px solid #244b48;
  background: #102a2b;
  color: #45e7b0;
  padding: 10px 17px;
  border-radius: 30px;
  font-size: 12px;
}

/* WELCOME */

.welcome {
  margin-bottom: 25px;
}

.welcome h1 {
  font-size: clamp(25px, 4vw, 36px);
  margin-bottom: 10px;
}

.welcome p {
  color: #8493ac;
  font-size: 14px;
}

/* MAIN GRID */

.main-grid {
  display: grid;
  grid-template-columns: 1.5fr 1fr;
  gap: 20px;
}

.card {
  background: linear-gradient(145deg,
    rgba(24,37,65,.95),
    rgba(13,21,39,.96));
  border: 1px solid #263958;
  border-radius: 23px;
  padding: 25px;
  box-shadow: 0 15px 40px #0003;
}

.card-title {
  font-size: 13px;
  letter-spacing: 2px;
  color: #91a3c1;
}

/* LED GRAPHIC */

.led-card {
  text-align: center;
  position: relative;
  overflow: hidden;
}

.led-card:after {
  content: "";
  position: absolute;
  width: 220px;
  height: 220px;
  border-radius: 50%;
  background: #1b75e8;
  filter: blur(100px);
  opacity: .12;
  top: 80px;
  left: 50%;
  transform: translateX(-50%);
}

.bulb-wrap {
  position: relative;
  z-index: 1;
  margin: 35px auto 20px;
  width: 215px;
  height: 215px;
  border-radius: 50%;
  background: radial-gradient(circle,
    #1c3558, #101b32 70%);
  border: 1px solid #344d70;
  display: flex;
  justify-content: center;
  align-items: center;
  transition: .4s;
}

.bulb-wrap.on {
  background: radial-gradient(circle,
    #165a7c, #12213b 72%);
  border-color: #41dfff;
  box-shadow: 0 0 35px #27cfff55,
              inset 0 0 30px #27cfff22;
}

.bulb {
  width: 105px;
  height: 125px;
  fill: none;
  stroke: #839bb9;
  stroke-width: 3;
  stroke-linecap: round;
  stroke-linejoin: round;
  transition: .4s;
}

.bulb-wrap.on .bulb {
  stroke: #58eaff;
  filter: drop-shadow(0 0 12px #42ddff);
}

.state {
  position: relative;
  z-index: 2;
  display: inline-block;
  padding: 11px 25px;
  background: #25334c;
  border-radius: 30px;
  font-size: 12px;
  letter-spacing: 2px;
  color: #b3c1d7;
}

.state.on {
  background: #104052;
  color: #52e7ff;
}

.controls {
  display: flex;
  gap: 12px;
  margin-top: 28px;
  position: relative;
  z-index: 2;
}

button {
  flex: 1;
  padding: 17px 10px;
  border-radius: 12px;
  border: none;
  font-size: 13px;
  font-weight: bold;
  cursor: pointer;
  transition: .25s;
}

button:hover {
  transform: translateY(-3px);
  filter: brightness(1.2);
}

button:active {
  transform: scale(.97);
}

.on-btn {
  color: #061321;
  background: linear-gradient(110deg,
    #42e4ef, #3989ff);
}

.off-btn {
  color: white;
  background: #253651;
  border: 1px solid #405575;
}

/* RIGHT PANEL */

.info-card {
  display: flex;
  flex-direction: column;
  gap: 18px;
}

.info-box {
  background: #101d34;
  border: 1px solid #263a59;
  padding: 19px;
  border-radius: 15px;
}

.info-label {
  color: #8596b2;
  font-size: 12px;
  margin-bottom: 12px;
}

.info-value {
  font-size: 25px;
  font-weight: bold;
  color: #54dfff;
}

.info-small {
  color: #6f83a2;
  font-size: 11px;
  margin-top: 7px;
}

.progress {
  height: 6px;
  background: #293955;
  border-radius: 10px;
  margin-top: 14px;
  overflow: hidden;
}

.progress-fill {
  width: 0%;
  height: 100%;
  background: linear-gradient(90deg,
    #36e8eb, #477bff);
  transition: .4s;
}

/* FOOTER */

.footer {
  text-align: center;
  margin-top: 25px;
  color: #637591;
  font-size: 11px;
  letter-spacing: 2px;
}

@media(max-width:700px) {
  body { padding: 15px; }

  header { margin-bottom: 28px; }

  .main-grid {
    grid-template-columns: 1fr;
  }

  .brand { font-size: 25px; }

  .bulb-wrap {
    width: 185px;
    height: 185px;
  }

  .connection {
    font-size: 10px;
    padding: 8px 10px;
  }
}
</style>
</head>

<body>

<div class="dashboard">

<header>
  <div>
    <div class="brand">AIMLA<span>.</span></div>
    <div class="tagline">SMART IOT SYSTEM</div>
  </div>

  <div class="connection">
    ● SYSTEM ONLINE
  </div>
</header>

<div class="welcome">
  <h1>Device Overview</h1>
  <p>Welcome to your intelligent LED control interface.</p>
</div>

<div class="main-grid">

  <!-- LED CONTROL -->

  <div class="card led-card">

    <div class="card-title">MAIN DEVICE CONTROL</div>

    <div class="bulb-wrap" id="bulbWrap">

      <svg class="bulb" viewBox="0 0 100 120">
        <path d="M50 8 C26 8 12 27 15 49
        C17 64 29 70 33 84
        L67 84 C71 70 83 64 85 49
        C88 27 74 8 50 8 Z"/>

        <path d="M36 91 H64"/>
        <path d="M38 99 H62"/>
        <path d="M43 107 H57"/>
        <path d="M50 20 V30"/>
        <path d="M34 31 L40 39"/>
        <path d="M66 31 L60 39"/>
      </svg>

    </div>

    <div class="state" id="status">
      LED POWER OFF
    </div>

    <div class="controls">
      <button class="on-btn" onclick="controlLED('on')">
        POWER ON
      </button>

      <button class="off-btn" onclick="controlLED('off')">
        POWER OFF
      </button>
    </div>

  </div>

  <!-- SYSTEM INFORMATION -->

  <div class="card info-card">

    <div class="card-title">SYSTEM INFORMATION</div>

    <div class="info-box">
      <div class="info-label">DEVICE STATUS</div>
      <div class="info-value" id="deviceStatus">
        STANDBY
      </div>
      <div class="info-small">
        ESP32 GPIO 2
      </div>
    </div>

    <div class="info-box">
      <div class="info-label">LED POWER LEVEL</div>
      <div class="info-value" id="power">
        0%
      </div>
      <div class="progress">
        <div class="progress-fill" id="bar"></div>
      </div>
    </div>

    <div class="info-box">
      <div class="info-label">NETWORK</div>
      <div class="info-value" style="font-size:22px">
        AIMLA
      </div>
      <div class="info-small">
        ESP32 Wireless Access Point
      </div>
    </div>

    <div class="info-box">
      <div class="info-label">CONTROL MODE</div>
      <div class="info-value" style="font-size:20px">
        MANUAL
      </div>
      <div class="info-small">
        Web-based device control
      </div>
    </div>

  </div>

</div>

<div class="footer">
  AIMLA • SMART TECHNOLOGY • POWERED BY ESP32
</div>

</div>

<script>

function updateUI(isOn) {

  document.getElementById("status").innerText =
    isOn ? "LED POWER ON" : "LED POWER OFF";

  document.getElementById("status").className =
    isOn ? "state on" : "state";

  document.getElementById("bulbWrap").className =
    isOn ? "bulb-wrap on" : "bulb-wrap";

  document.getElementById("deviceStatus").innerText =
    isOn ? "ACTIVE" : "STANDBY";

  document.getElementById("power").innerText =
    isOn ? "100%" : "0%";

  document.getElementById("bar").style.width =
    isOn ? "100%" : "0%";
}

function controlLED(action) {

  fetch("/" + action)
  .then(response => response.text())
  .then(data => {
    updateUI(data === "ON");
  })
  .catch(() => {
    alert("Unable to connect to ESP32");
  });

}

function getStatus() {

  fetch("/status")
  .then(response => response.text())
  .then(data => {
    updateUI(data === "ON");
  })
  .catch(() => {});

}

getStatus();

setInterval(getStatus, 3000);

</script>

</body>
</html>
)rawliteral";

void setup() {

  Serial.begin(115200);

  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.softAP(ssid, password);

  Serial.println("AIMLA WiFi Started");
  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send_P(200, "text/html; charset=utf-8", webpage);
  });

  server.on("/on", []() {
    ledState = true;
    digitalWrite(ledPin, HIGH);
    server.send(200, "text/plain", "ON");
  });

  server.on("/off", []() {
    ledState = false;
    digitalWrite(ledPin, LOW);
    server.send(200, "text/plain", "OFF");
  });

  server.on("/status", []() {
    server.send(200, "text/plain",
      ledState ? "ON" : "OFF");
  });

  server.begin();

  Serial.println("AIMLA Dashboard Ready");
}

void loop() {
  server.handleClient();
}
