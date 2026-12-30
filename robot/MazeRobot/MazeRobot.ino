#include <WiFi.h>
#include <WebServer.h>

// =====================================================
// WiFi Settings
// =====================================================
const char* ssid = "MazeRobot_ESP32";
const char* password = "password123";
WebServer server(80);

// =====================================================
// MOTOR PINS - L298N
// =====================================================
const int in1 = 26;
const int in2 = 27;
const int in3 = 14;
const int in4 = 12;

// =====================================================
// ULTRASONIC SENSOR PINS
// =====================================================
// Left Sensor
const int trigLeft = 5;
const int echoLeft = 18;
// Front Sensor
const int trigFront = 19;
const int echoFront = 21;
// Right Sensor
const int trigRight = 22;
const int echoRight = 23;

// =====================================================
// LED PINS
// =====================================================
const int redLedPin = 16;
const int greenLedPin = 17;

// =====================================================
// ROBOT VARIABLES
// =====================================================
String robotStatus = "Stopped";
String lightStatus = "<span style='color:red; font-weight:bold;'>RED - STOPPED</span>";
float currentDistance = 0.0;
float maxDistance = 0.0;
float minDistance = 0.0;
int completedRuns = 0;

// =====================================================
// TIME & SPEED CALIBRATION
// =====================================================
unsigned long runStartTime = 0;
unsigned long runTime = 0;
unsigned long lastDistanceUpdate = 0;
float MOTOR_SPEED_CM_PER_SEC = 12.0; // আপনার রোবটের গতির উপর ভিত্তি করে সামঞ্জস্য করুন
const int wallThreshold = 18;

// =====================================================
// HTML DASHBOARD
// =====================================================

const char HTML_CONTENT[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>Maze Solver Robot</title>
<style>
body { font-family: Arial, sans-serif; background: #f2f4f7; text-align: center; margin: 0; padding: 25px; }
.card { max-width: 500px; margin: auto; background: white; padding: 25px; border-radius: 15px; box-shadow: 0 5px 20px rgba(0,0,0,0.12); }
h1 { color: #1a73e8; margin-bottom: 25px; }
.box { background: #f5f7fa; margin: 12px 0; padding: 15px; border-radius: 10px; text-align: left; }
.title { font-weight: bold; color: #555; }
.value { font-size: 20px; font-weight: bold; margin-top: 5px; }
.current { color: #1a73e8; }
.max { color: #008000; }
.min { color: #d35400; }
.footer { margin-top: 20px; color: #777; font-size: 13px; }
</style>
</head>
<body>
<div class="card">
<h1> Maze Solver Robot</h1>
<div class="box"><div class="title">Robot Status</div><div class="value" id="robotStatus">Loading...</div></div>
<div class="box"><div class="title">LED Status</div><div class="value" id="lightStatus">Loading...</div></div>
<div class="box"><div class="title">Current Run Distance</div><div class="value current"><span id="currentDistance">0.0</span> cm</div></div>
<div class="box"><div class="title">Maximum Distance</div><div class="value max"><span id="maxDistance">0.0</span> cm</div></div>
<div class="box"><div class="title">Minimum Distance</div><div class="value min"><span id="minDistance">0.0</span> cm</div></div>
<div class="box"><div class="title">Running Time</div><div class="value"><span id="runTime">0</span> seconds</div></div>
<div class="box"><div class="title">Completed Runs</div><div class="value"><span id="completedRuns">0</span></div></div>
<div class="footer">ESP32 Maze Solver Robot Dashboard</div>
</div>
<script>
function updateData() {
fetch('/data')
.then(response => response.json())
.then(data => {
document.getElementById("robotStatus").innerHTML = data.status;
document.getElementById("lightStatus").innerHTML = data.light;
document.getElementById("currentDistance").innerText = data.currentDistance.toFixed(1);
document.getElementById("maxDistance").innerText = data.maxDistance.toFixed(1);
document.getElementById("minDistance").innerText = data.minDistance.toFixed(1);
document.getElementById("runTime").innerText = data.time;
document.getElementById("completedRuns").innerText = data.completedRuns;
})
.catch(error => console.log("Dashboard error:", error));
}
setInterval(updateData, 500);
updateData();
</script>
</body>
</html>
)rawliteral";

// =====================================================
// WEB SERVER HANDLERS
// =====================================================
void handleRoot() {
  server.send(200, "text/html", HTML_CONTENT);
}
void handleData() {
  String json = "{";
  json += "\"status\":\"" + robotStatus + "\",";
  json += "\"light\":\"" + lightStatus + "\",";
  json += "\"currentDistance\":" + String(currentDistance, 1) + ",";
  json += "\"maxDistance\":" + String(maxDistance, 1) + ",";
  json += "\"minDistance\":" + String(minDistance, 1) + ",";
  json += "\"time\":" + String(runTime) + ",";
  json += "\"completedRuns\":" + String(completedRuns);
  json += "}";
  server.send(200, "application/json", json);
}

// =====================================================
// SENSOR & LED FUNCTIONS
// =====================================================
long readDistance(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  long duration = pulseIn(echoPin, HIGH, 25000);
  if (duration == 0) return 100;
  long distance = duration * 0.0343 / 2;
  if (distance < 2) distance = 2;
  if (distance > 100) distance = 100;
  return distance;
}
void greenLight() {
  digitalWrite(greenLedPin, HIGH);
  digitalWrite(redLedPin, LOW);
}
void redLight() {
  digitalWrite(greenLedPin, LOW);
  digitalWrite(redLedPin, HIGH);
}

// =====================================================
// MOTOR CONTROL
// =====================================================
void moveForward() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  greenLight();
}
void stopRobot() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, LOW);
  redLight();
}
void turnLeft() {
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, LOW);
  greenLight();
}
void turnRight() {
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  digitalWrite(in3, LOW);
  digitalWrite(in4, HIGH);
  greenLight();
}

// =====================================================
// DISTANCE TRACKING
// =====================================================
void updateDistance() {
  unsigned long now = millis();
  if (lastDistanceUpdate == 0) {
    lastDistanceUpdate = now;
    return;
  }
  unsigned long elapsed = now - lastDistanceUpdate;
  float seconds = elapsed / 1000.0;
  currentDistance += MOTOR_SPEED_CM_PER_SEC * seconds;
  lastDistanceUpdate = now;
}

// =====================================================
// SETUP
// =====================================================
void setup() {
  Serial.begin(115200);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
  pinMode(trigLeft, OUTPUT);
  pinMode(echoLeft, INPUT);
  pinMode(trigFront, OUTPUT);
  pinMode(echoFront, INPUT);
  pinMode(trigRight, OUTPUT);
  pinMode(echoRight, INPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(greenLedPin, OUTPUT);
  stopRobot();
  WiFi.softAP(ssid, password);
  Serial.println("\n============================");
  Serial.print("WiFi Name: "); Serial.println(ssid);
  Serial.print("IP Address: "); Serial.println(WiFi.softAPIP());
  Serial.println("============================");
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  runStartTime = millis();
  lastDistanceUpdate = millis();
}

// =====================================================
// MAIN LOOP
// =====================================================
void loop() {
  server.handleClient();
  runTime = (millis() - runStartTime) / 1000;
  static unsigned long lastCheck = 0;
  if (millis() - lastCheck >= 150) {
    lastCheck = millis();
    long frontDist = readDistance(trigFront, echoFront);
    delay(5);
    long leftDist = readDistance(trigLeft, echoLeft);
    delay(5);
    long rightDist = readDistance(trigRight, echoRight);
    Serial.print("L: "); Serial.print(leftDist);
    Serial.print(" cm | F: "); Serial.print(frontDist);
    Serial.print(" cm | R: "); Serial.print(rightDist); Serial.println(" cm");
    if (leftDist > wallThreshold) {
      robotStatus = "Turning Left";
      lightStatus = "<span style='color:green;'>GREEN - TURNING</span>";
      turnLeft();
      updateDistance();
      delay(300);
      moveForward();
      updateDistance();
      delay(200);
    }
    else if (frontDist > wallThreshold) {
      robotStatus = "Moving Forward";
      lightStatus = "<span style='color:green;'>GREEN - MOVING</span>";
      moveForward();
      updateDistance();
    }
    else if (rightDist > wallThreshold) {
      robotStatus = "Turning Right";
      lightStatus = "<span style='color:green;'>GREEN - TURNING</span>";
      turnRight();
      updateDistance();
      delay(300);
      moveForward();
      updateDistance();
      delay(150);
    }
    else {
      robotStatus = "DEAD END - U TURN";
      lightStatus = "<span style='color:red; font-weight:bold;'>RED - STUCK</span>";
      stopRobot();
      delay(100);
      turnRight();
      delay(650);
      moveForward();
      robotStatus = "Moving After U-Turn";
      lightStatus = "<span style='color:green;'>GREEN - MOVING</span>";
    }
  }
  if (robotStatus.indexOf("Moving") >= 0) {
    updateDistance();
  }
}
