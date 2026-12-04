/*
  TechCurious - Smart Room Temperature & Humidity Monitor
  Board: ESP32 DevKit V1
  Sensor: DHT11 or DHT22
  Display: I2C SSD1306 OLED 128x64 (0.96" / 1.3")

  Arduino IDE libraries to install:
    1. Adafruit GFX Library
    2. Adafruit SSD1306
    3. DHT sensor library by Adafruit
    4. Adafruit Unified Sensor

  IMPORTANT:
  - Set WIFI_SSID and WIFI_PASSWORD below.
  - If you have DHT11, keep DHTTYPE DHT11. For DHT22, change it to DHT22.
  - OLED address is usually 0x3C.
*/

#include <WiFi.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// -------- Wi-Fi details: edit these two lines --------
const char* WIFI_SSID = "";
const char* WIFI_PASSWORD = "";

// -------- Pin configuration --------
#define DHT_PIN 4
#define DHTTYPE DHT11       // Change to DHT22 if using a DHT22 sensor
#define OLED_SDA 21
#define OLED_SCL 22

// -------- OLED configuration --------
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

DHT dht(DHT_PIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
WebServer server(80);

float temperatureC = NAN;
float humidity = NAN;
float minTemp = 999.0;
float maxTemp = -999.0;
float averageTemp = 0.0;
unsigned long readingsCount = 0;
unsigned long lastSensorRead = 0;
const unsigned long SENSOR_INTERVAL = 2000;

const char webpage[] PROGMEM = R"HTML(
<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta name="theme-color" content="#080d16">
<title>TechCurious | Room Monitor</title>
<style>
:root{color-scheme:dark;--bg:#080d16;--card:#101824;--line:#263447;--text:#f1f6ff;--muted:#8391a6;--cyan:#51e3ff;--blue:#6994ff;--orange:#ffbd69}
*{box-sizing:border-box}
body{margin:0;background:radial-gradient(circle at 50% -10%,#18283d 0,#080d16 48%);font-family:Arial,Helvetica,sans-serif;color:var(--text);padding:22px 14px 32px}
.wrap{max-width:760px;margin:auto}
header{display:flex;align-items:center;justify-content:space-between;gap:12px;margin-bottom:20px}
.brand{display:flex;align-items:center;gap:11px}
.logo{height:42px;width:42px;border:1px solid #38516b;border-radius:13px;display:grid;place-items:center;color:var(--cyan);font-weight:900;letter-spacing:-1px;background:#101d2b;box-shadow:0 0 25px #51e3ff14}
h1{font-size:18px;margin:0 0 4px;letter-spacing:.4px}
.sub{font-size:11px;color:var(--muted);letter-spacing:1.5px;text-transform:uppercase}
.live{font-size:11px;color:#8ef2b4;border:1px solid #28543f;border-radius:20px;padding:7px 10px;white-space:nowrap}
.dot{display:inline-block;width:6px;height:6px;border-radius:50%;background:#68eea1;margin-right:5px}
.card{background:linear-gradient(145deg,#111a27,#0d131e);border:1px solid #202c3b;border-radius:20px;padding:19px;margin-bottom:14px;box-shadow:0 12px 35px #0002}
.metric-head{display:flex;align-items:center;justify-content:space-between;color:var(--muted);font-size:11px;letter-spacing:2px;text-transform:uppercase}
.unit{background:#1b2635;border-radius:8px;padding:6px 8px;color:#c4d1e2;font-size:12px;letter-spacing:0}
.big{font-size:43px;font-weight:700;letter-spacing:-1.5px;margin:12px 0 2px}
.big small{font-size:17px;color:#a7b5c8;font-weight:500;letter-spacing:0}
.status{font-size:12px;color:var(--muted);margin:0 0 10px}
canvas{width:100%;height:72px;display:block}
.hum .big{color:var(--cyan)}
.temp .big{color:#f5f7fb}
.grid{display:grid;grid-template-columns:repeat(2,minmax(0,1fr));gap:12px}
.stat{background:#0b111a;border:1px solid #202a38;border-radius:15px;padding:15px}
.stat span{display:block;font-size:10px;color:var(--muted);letter-spacing:1.3px;text-transform:uppercase;margin-bottom:9px}
.stat strong{font-size:20px}
.footer{text-align:center;color:#637287;font-size:11px;letter-spacing:1px;margin-top:22px}
.footer b{color:#a9b9cc}
@media(min-width:600px){body{padding-top:35px}.big{font-size:49px}.card{padding:23px}}
</style>
</head>
<body><main class="wrap">
<header>
 <div class="brand"><div class="logo">TC</div><div><h1>TechCurious</h1><div class="sub">Smart Room Monitor</div></div></div>
 <div class="live"><span class="dot"></span>LIVE DATA</div>
</header>
<section class="card temp">
 <div class="metric-head"><span>Temperature</span><span class="unit">°C</span></div>
 <div class="big"><span id="temp">--.-</span><small> °C</small></div>
 <p class="status" id="tempStatus">Waiting for sensor…</p>
 <canvas id="tempChart" width="700" height="150"></canvas>
</section>
<section class="card hum">
 <div class="metric-head"><span>Humidity</span><span class="unit">%</span></div>
 <div class="big"><span id="hum">--</span><small> %</small></div>
 <p class="status" id="humStatus">Waiting for sensor…</p>
 <canvas id="humChart" width="700" height="150"></canvas>
</section>
<div class="grid">
 <div class="stat"><span>Minimum Temp</span><strong id="min">--.- °C</strong></div>
 <div class="stat"><span>Maximum Temp</span><strong id="max">--.- °C</strong></div>
 <div class="stat"><span>Average Temp</span><strong id="avg">--.- °C</strong></div>
 <div class="stat"><span>Total Readings</span><strong id="count">0</strong></div>
</div>
<div class="footer">BUILT WITH ESP32 · <b>TECHCURIOUS</b></div>
</main>
<script>
const histories={temp:[],hum:[]};
function draw(id,data,stroke){
 const c=document.getElementById(id),ctx=c.getContext('2d'),w=c.width,h=c.height;
 ctx.clearRect(0,0,w,h);ctx.strokeStyle='#253142';ctx.lineWidth=1;
 for(let y=30;y<h;y+=45){ctx.beginPath();ctx.moveTo(0,y);ctx.lineTo(w,y);ctx.stroke();}
 if(data.length<2)return;
 let lo=Math.min(...data),hi=Math.max(...data);if(hi-lo<0.5){hi+=0.5;lo-=0.5;}
 ctx.beginPath();data.forEach((v,i)=>{const x=i*w/(data.length-1),y=h-12-((v-lo)/(hi-lo))*(h-24);i?ctx.lineTo(x,y):ctx.moveTo(x,y);});
 ctx.strokeStyle=stroke;ctx.lineWidth=3;ctx.lineJoin='round';ctx.lineCap='round';ctx.stroke();
}
async function update(){
 try{
  const r=await fetch('/data',{cache:'no-store'});if(!r.ok)throw Error('Sensor not ready');
  const d=await r.json();
  document.getElementById('temp').textContent=Number(d.temp).toFixed(1);
  document.getElementById('hum').textContent=Math.round(d.hum);
  document.getElementById('min').textContent=Number(d.min).toFixed(1)+' °C';
  document.getElementById('max').textContent=Number(d.max).toFixed(1)+' °C';
  document.getElementById('avg').textContent=Number(d.avg).toFixed(1)+' °C';
  document.getElementById('count').textContent=d.count;
  document.getElementById('tempStatus').textContent=d.temp<18?'Cool':d.temp>30?'Warm':'Stable';
  document.getElementById('humStatus').textContent=d.hum<30?'Low humidity':d.hum>60?'High humidity':'Comfortable range';
  histories.temp.push(Number(d.temp));histories.hum.push(Number(d.hum));
  if(histories.temp.length>40)histories.temp.shift();if(histories.hum.length>40)histories.hum.shift();
  draw('tempChart',histories.temp,'#e9f4ff');draw('humChart',histories.hum,'#51e3ff');
 }catch(e){document.getElementById('tempStatus').textContent='Reconnecting to ESP32…';}
}
update();setInterval(update,2000);
</script>
</body></html>
)HTML";

void updateSensor() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  if (isnan(t) || isnan(h)) {
    Serial.println("DHT read failed. Check wiring and sensor type.");
    return;
  }

  temperatureC = t;
  humidity = h;
  if (t < minTemp) minTemp = t;
  if (t > maxTemp) maxTemp = t;
  readingsCount++;
  averageTemp += (t - averageTemp) / readingsCount;

  Serial.printf("Temperature: %.1f C | Humidity: %.1f %%\n", temperatureC, humidity);
}

void updateOLED() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("TECHCURIOUS");
  display.setCursor(86, 0);
  display.print("LIVE");
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 17);
  display.print("TEMP");

  display.setTextSize(2);
  display.setCursor(0, 28);
  if (isnan(temperatureC)) {
    display.print("--.- C");
  } else {
    display.print(temperatureC, 1);
    display.print(" C");
  }

  display.setTextSize(1);
  display.setCursor(0, 49);
  display.print("HUMIDITY ");
  if (isnan(humidity)) display.print("--");
  else display.print(humidity, 0);
  display.print("%");

  display.display();
}

void handleRoot() {
  server.send_P(200, "text/html", webpage);
}

void handleData() {
  if (isnan(temperatureC) || isnan(humidity)) {
    server.send(503, "application/json", "{\"error\":\"DHT sensor reading unavailable\"}");
    return;
  }

  String json = "{";
  json += "\"temp\":" + String(temperatureC, 1) + ",";
  json += "\"hum\":" + String(humidity, 1) + ",";
  json += "\"min\":" + String(minTemp, 1) + ",";
  json += "\"max\":" + String(maxTemp, 1) + ",";
  json += "\"avg\":" + String(averageTemp, 1) + ",";
  json += "\"count\":" + String(readingsCount);
  json += "}";
  server.send(200, "application/json", json);
}

void handleNotFound() {
  server.send(404, "text/plain", "Not found. Open the ESP32 IP address in your browser.");
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
    Serial.println("OLED not detected. Check SDA/SCL and address 0x3C.");
  } else {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(0, 20);
    display.println("TechCurious");
    display.println("Starting monitor...");
    display.display();
  }

  dht.begin();
  delay(1500);
  updateSensor();
  updateOLED();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");

  unsigned long startAttempt = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startAttempt < 20000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Wi-Fi connected.");
    Serial.print("Open this address on a phone connected to the SAME Wi-Fi: http://");
    Serial.println(WiFi.localIP());
  } else {
    // Fallback access point if the router credentials are incorrect/unavailable.
    WiFi.mode(WIFI_AP);
    WiFi.softAP("TechCurious-Monitor", "TCmonitor123");
    Serial.println("Wi-Fi router not found. ESP32 created its own Wi-Fi.");
    Serial.println("Connect to Wi-Fi: TechCurious-Monitor");
    Serial.println("Password: TCmonitor123");
    Serial.println("Then open: http://192.168.4.1");
  }

  server.on("/", HTTP_GET, handleRoot);
  server.on("/data", HTTP_GET, handleData);
  server.onNotFound(handleNotFound);
  server.begin();
  Serial.println("Web server started.");
}

void loop() {
  server.handleClient();

  if (millis() - lastSensorRead >= SENSOR_INTERVAL) {
    lastSensorRead = millis();
    updateSensor();
    updateOLED();
  }
}
