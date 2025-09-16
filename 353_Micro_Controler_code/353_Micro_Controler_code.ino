#include <WiFi.h>
#include <WiFiClient.h>
#include <WiFiAP.h>
#include <Arduino.h>

const char* SSID = "LBFRD Medic 354";
const char* PASSWORD = "StudcomOps1";

#define RED1 23
#define BLUE1 22
#define RED2 32
#define BLUE2 13
#define FLOODFRONT 1

#define LEFT_REG1 3
#define LEFT_REG2 18
#define LEFT_FLOOD1 21
#define LEFT_FLOOD2 19

#define RIGHT_REG1 33
#define RIGHT_REG2 27
#define RIGHTFLOOD 25

#define REAR_REG1 5
#define REAR_REG2 17
#define REAR_REG3 16
#define REAR_REG4 35
#define REAR_REG5 14
#define REAR_REG6 12
#define FLOOD_REAR 4

WiFiServer server(80);
String header;

bool leftFloodOn = false;
bool rightFloodOn = false;
bool rearFloodOn = false;
bool frontFloodOn = false;
bool position1On = false;
bool position2On = false;
bool position3On = false;

unsigned long lastPatternUpdate = 0;
int patternState = 0;

void setup() {
  Serial.begin(115200);
  WiFi.softAP(SSID, PASSWORD);
  Serial.print("AP IP address: ");
  Serial.println(WiFi.softAPIP());

  server.begin();
  initPins();
  testLights();
}

void loop() {
  WiFiClient client = server.available();
  if (client) {
    String currentLine = "";
    unsigned long prevTime = millis();
    const long timeout = 2000;

    while (client.connected() && (millis() - prevTime <= timeout)) {
      if (client.available()) {
        char c = client.read();
        header += c;

        if (c == '\n') {
          if (currentLine.length() == 0) {
            if(header.indexOf("GET /leftFlood") >= 0) {
              leftFloodOn = !leftFloodOn;
              applyLeftFloodPattern();
            }
            if(header.indexOf("GET /rightFlood") >= 0) {
              rightFloodOn = !rightFloodOn;
              applyRightFloodPattern();
            }
            if(header.indexOf("GET /rearFlood") >= 0) {
              rearFloodOn = !rearFloodOn;
              applyRearFloodPattern();
            }
            if(header.indexOf("GET /frontFlood") >= 0) {
              frontFloodOn = !frontFloodOn;
              applyFrontFloodPattern();
            }
            if(header.indexOf("GET /1") >= 0) {
              resetAllLights();
              position1On = true; position2On = false; position3On = false;
            }
            if(header.indexOf("GET /2") >= 0) {
              resetAllLights();
              position1On = false; position2On = true; position3On = false;
            }
            if(header.indexOf("GET /3") >= 0) {
              resetAllLights();
              position1On = false; position2On = false; position3On = true;
            }
            if(header.indexOf("GET /0") >= 0) {
              resetAllLights();
              position1On = false; position2On = false; position3On = false;
            }
            if(header.indexOf("GET /park") >= 0) {
              applyPosition1Pattern();
            }

            client.println("HTTP/1.1 200 OK");
            client.println("Content-type: text/html\nConnection: close\n");

            client.println("<!DOCTYPE html><html lang='en'>");
            client.println("<head><meta charset='UTF-8'><title>Federal Signal ELS control</title>");
            client.println("<style>");
            client.println("body {background: #111;color: #fff;font-family: Arial, sans-serif;display: flex;justify-content: center;padding: 50px;}");
            client.println(".panel {background: #222;padding: 20px;border-radius: 10px;width: 600px;display: flex;flex-direction: column;align-items: center;gap: 20px;}");
            client.println(".row {display: flex;flex-wrap: wrap;justify-content: center;gap: 10px;}");
            client.println(".button {background: #333;color: #ccc;border: none;padding: 10px 20px;border-radius: 5px;font-size: 14px;cursor: pointer;transition: background 0.3s, color 0.3s, box-shadow 0.3s;box-shadow: 0 0 5px #000;}");
            client.println(".button.active {background: #ff0000;color: #000;box-shadow: 0 0 10px #ff0000, 0 0 20px #ff0000, 0 0 30px #ff0000;}");
            client.println(".rotary-knob {width: 80px;height: 80px;background: #333;border: 4px solid #555;border-radius: 50%;position: relative;cursor: pointer;user-select: none;transform: rotate(-135deg);transition: transform 0.2s;}");
            client.println(".rotary-knob::after {content: '';position: absolute;top: 10px;left: 50%;width: 4px;height: 20px;background: #0f0;transform: translateX(-50%);border-radius: 2px;}");
            client.println(".value-display {margin-top: 5px;font-size: 14px;color: #0f0;text-align: center;}label {margin-bottom: 5px;font-size: 16px;color: #ccc;}");
            client.println("</style></head><body><div class='panel'><div class='row'>");
            client.println("<button class=\"button\" id='parkButton' onclick=\"location.href='/park'\">PARK</button>");
            client.println("<button class=\"button\" id='frontFloodButton' onclick=\"location.href='/frontFlood'\">FRONT FLOOD</button>");
            client.println("<button class='button' id='leftFloodButton' onclick=\"location.href='/leftFlood'\">LEFT FLOOD</button>");
            client.println("<button class='button' id='rightFloodButton' onclick=\"location.href='/rightFlood'\">RIGHT FLOOD</button>");
            client.println("<button class='button' id='rearFloodButton' onclick=\"location.href='/rearFlood'\">REAR FLOOD</button>");
            client.println("</div><div class='row' style='margin-top:20px; flex-direction: column; align-items: center;'><label>Volume</label><div class='rotary-knob' id='volumeKnob'></div><div class='value-display' id='volumeValue'>50</div></div><div class='row' style='margin-top:20px; flex-direction: column; align-items: center;'><label>Siren</label><div class='row' id='sirenGroup'>");
            client.println("<button class='button active' onclick=\"selectExclusive(this, 'sirenGroup')\">OFF</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'sirenGroup')\">WAIL</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'sirenGroup')\">YELP</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'sirenGroup')\">PRIORITY</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'sirenGroup')\">MANUAL</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'sirenGroup')\">Q2B</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'sirenGroup')\">POWER CALL</button>");
            client.println("</div></div><div class='row' style='margin-top:20px;'><div class='row' id='switchGroup'>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'switchGroup');location.href='/0'\">0</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'switchGroup');location.href='/1'\">1</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'switchGroup');location.href='/2'\">2</button>");
            client.println("<button class='button' onclick=\"selectExclusive(this, 'switchGroup');location.href='/3'\">3</button>");
            client.println("</div></div></div>");
            client.println("<script>");
            client.println("function selectExclusive(button, groupId) { const group = document.getElementById(groupId).querySelectorAll('.button'); group.forEach(btn => btn.classList.remove('active')); button.classList.add('active'); }");
            client.println("document.querySelectorAll('.button').forEach(button => { button.addEventListener('click', () => { const groupId = button.parentElement.id; if (groupId) localStorage.setItem(groupId + '_selected', button.textContent.trim()); }); });");
            client.println("window.addEventListener('load', () => { ['switchGroup', 'sirenGroup'].forEach(groupId => { const saved = localStorage.getItem(groupId + '_selected'); if (saved) { const buttons = document.getElementById(groupId).querySelectorAll('.button'); buttons.forEach(btn => { if (btn.textContent.trim() === saved) btn.classList.add('active'); else btn.classList.remove('active'); }); } }); });");
            client.println("</script></body></html>");
            break;
          } else currentLine = "";
        } else if (c != '\r') currentLine += c;
      }
    }
    header = "";
    client.stop();
  }

  if (millis() - lastPatternUpdate > 300) {
    lastPatternUpdate = millis();
    patternState = (patternState + 1) % 2;
    if (position1On) applyPosition1Pattern();
    else if (position2On) applyPosition2Pattern();
    else if (position3On) applyPosition3Pattern();
  }
}

void initPins() {
  int pins[] = {RED1, RED2, BLUE1, BLUE2, FLOODFRONT,
                LEFT_REG1, LEFT_REG2, LEFT_FLOOD1, LEFT_FLOOD2,
                RIGHT_REG1, RIGHT_REG2, RIGHTFLOOD,
                REAR_REG1, REAR_REG2, REAR_REG3, REAR_REG4, REAR_REG5, REAR_REG6,
                FLOOD_REAR};
  for (int i = 0; i < sizeof(pins) / sizeof(int); i++) {
    pinMode(pins[i], OUTPUT);
    digitalWrite(pins[i], LOW);
  }
}

void resetAllLights() {
  int pins[] = {
    RED1, RED2, BLUE1, BLUE2, LEFT_REG1, LEFT_REG2,
    RIGHT_REG1, RIGHT_REG2, LEFT_FLOOD1, LEFT_FLOOD2,
    RIGHTFLOOD, FLOODFRONT, FLOOD_REAR,
    REAR_REG1, REAR_REG2, REAR_REG3, REAR_REG4, REAR_REG5, REAR_REG6
  };
  for (int pin : pins) {
    digitalWrite(pin, LOW);
  }
  leftFloodOn = rightFloodOn = rearFloodOn = frontFloodOn = false;
}

void testLights() {
  for (int pin : {RED1, RED2, BLUE1, BLUE2, FLOODFRONT,
                  LEFT_REG1, LEFT_REG2, LEFT_FLOOD1, LEFT_FLOOD2,
                  RIGHT_REG1, RIGHT_REG2, RIGHTFLOOD,
                  REAR_REG1, REAR_REG2, REAR_REG3, REAR_REG4, REAR_REG5, REAR_REG6,
                  FLOOD_REAR}) {
    digitalWrite(pin, HIGH);
  }
  delay(1000);
  resetAllLights();
}

void applyLeftFloodPattern() 
{
  digitalWrite(LEFT_FLOOD1, leftFloodOn);
  digitalWrite(LEFT_FLOOD2, leftFloodOn);
}

void applyRightFloodPattern() 
{
  digitalWrite(RIGHTFLOOD, rightFloodOn);
}

void applyRearFloodPattern()
{
  digitalWrite(FLOOD_REAR, rearFloodOn);
}

void applyFrontFloodPattern() 
{
  digitalWrite(FLOODFRONT, frontFloodOn);
}

void applyPosition1Pattern() 
{
  digitalWrite(RED1, HIGH);
  digitalWrite(RED2, HIGH);
  digitalWrite(LEFT_REG1, HIGH);
  digitalWrite(LEFT_REG2, HIGH);
  digitalWrite(RIGHT_REG1, HIGH);
  digitalWrite(RIGHT_REG2, HIGH);
  digitalWrite(REAR_REG1, HIGH);
  digitalWrite(REAR_REG2, HIGH);
  digitalWrite(REAR_REG4, HIGH);
  digitalWrite(REAR_REG5, HIGH);
  delay(10000);
  digitalWrite(RED1, LOW);
  digitalWrite(RED2, LOW);
  digitalWrite(LEFT_REG1, LOW);
  digitalWrite(LEFT_REG2, LOW);
  digitalWrite(RIGHT_REG1, LOW);
  digitalWrite(RIGHT_REG2, LOW);
  digitalWrite(REAR_REG1, LOW);
  digitalWrite(REAR_REG2, LOW);
  digitalWrite(REAR_REG4, LOW);
  digitalWrite(REAR_REG5, LOW);
  delay(250);
  digitalWrite(RED1, HIGH);
  digitalWrite(RED2, HIGH);
  digitalWrite(LEFT_REG1, HIGH);
  digitalWrite(LEFT_REG2, HIGH);
  digitalWrite(RIGHT_REG1, HIGH);
  digitalWrite(RIGHT_REG2, HIGH);
  digitalWrite(REAR_REG1, HIGH);
  digitalWrite(REAR_REG2, HIGH);
  digitalWrite(REAR_REG4, HIGH);
  digitalWrite(REAR_REG5, HIGH);
  delay(250);
  digitalWrite(RED1, LOW);
  digitalWrite(RED2, LOW);
  digitalWrite(LEFT_REG1, LOW);
  digitalWrite(LEFT_REG2, LOW);
  digitalWrite(RIGHT_REG1, LOW);
  digitalWrite(RIGHT_REG2, LOW);
  digitalWrite(REAR_REG1, LOW);
  digitalWrite(REAR_REG2, LOW);
  digitalWrite(REAR_REG4, LOW);
  digitalWrite(REAR_REG5, LOW);
  delay(250);
  digitalWrite(RED1, HIGH);
  digitalWrite(RED2, HIGH);
  digitalWrite(LEFT_REG1, HIGH);
  digitalWrite(LEFT_REG2, HIGH);
  digitalWrite(RIGHT_REG1, HIGH);
  digitalWrite(RIGHT_REG2, HIGH);
  digitalWrite(REAR_REG1, HIGH);
  digitalWrite(REAR_REG2, HIGH);
  digitalWrite(REAR_REG4, HIGH);
  digitalWrite(REAR_REG5, HIGH);
  delay(250);
  digitalWrite(RED1, LOW);
  digitalWrite(RED2, LOW);
  digitalWrite(LEFT_REG1, LOW);
  digitalWrite(LEFT_REG2, LOW);
  digitalWrite(RIGHT_REG1, LOW);
  digitalWrite(RIGHT_REG2, LOW);
  digitalWrite(REAR_REG1, LOW);
  digitalWrite(REAR_REG2, LOW);
  digitalWrite(REAR_REG4, LOW);
  digitalWrite(REAR_REG5, LOW);
}

void applyPosition2Pattern() 
{
  digitalWrite(RED1, LOW);
  digitalWrite(RED2, HIGH);
  digitalWrite(BLUE1, HIGH);
  digitalWrite(BLUE2, LOW);
  digitalWrite(LEFT_REG1, HIGH);
  digitalWrite(LEFT_REG2, LOW);
  digitalWrite(RIGHT_REG1, LOW);
  digitalWrite(RIGHT_REG2, HIGH);
  digitalWrite(REAR_REG1, LOW);
  digitalWrite(REAR_REG2, HIGH);
  digitalWrite(REAR_REG3, LOW);
  digitalWrite(REAR_REG4, HIGH);
  digitalWrite(REAR_REG5, LOW);
  digitalWrite(REAR_REG6, HIGH);
  delay(150);
  digitalWrite(RED1, HIGH);
  digitalWrite(RED2, LOW);
  digitalWrite(BLUE1, LOW);
  digitalWrite(BLUE2, HIGH);
  digitalWrite(LEFT_REG1, LOW);
  digitalWrite(LEFT_REG2, HIGH);
  digitalWrite(RIGHT_REG1, HIGH);
  digitalWrite(RIGHT_REG2, LOW);
  digitalWrite(REAR_REG1, HIGH);
  digitalWrite(REAR_REG2, LOW);
  digitalWrite(REAR_REG3, HIGH);
  digitalWrite(REAR_REG4, LOW);
  digitalWrite(REAR_REG5, HIGH);
  digitalWrite(REAR_REG6, LOW);
  delay(150);
}

void applyPosition3Pattern() 
{
  digitalWrite(RED1, HIGH);
  digitalWrite(BLUE1, HIGH);
  digitalWrite(LEFT_REG1, HIGH);
  digitalWrite(LEFT_REG2, HIGH);
  digitalWrite(REAR_REG1, HIGH);
  digitalWrite(REAR_REG2, HIGH);
  digitalWrite(REAR_REG3, HIGH);
  digitalWrite(RED2, LOW);
  digitalWrite(BLUE2, LOW);
  digitalWrite(RIGHT_REG1, LOW);
  digitalWrite(RIGHT_REG2, LOW);
  digitalWrite(REAR_REG4, LOW);
  digitalWrite(REAR_REG5, LOW);
  digitalWrite(REAR_REG6, LOW);
  delay(100);
  digitalWrite(RED1, LOW);
  digitalWrite(BLUE1, LOW);
  digitalWrite(LEFT_REG1, LOW);
  digitalWrite(LEFT_REG2, LOW);
  digitalWrite(REAR_REG1, LOW);
  digitalWrite(REAR_REG2, LOW);
  digitalWrite(REAR_REG3, LOW);
  digitalWrite(RED2, HIGH);
  digitalWrite(BLUE2, HIGH);
  digitalWrite(RIGHT_REG1, HIGH);
  digitalWrite(RIGHT_REG2, HIGH);
  digitalWrite(REAR_REG4, HIGH);
  digitalWrite(REAR_REG5, HIGH);
  digitalWrite(REAR_REG6, HIGH);
  delay(100);
}
