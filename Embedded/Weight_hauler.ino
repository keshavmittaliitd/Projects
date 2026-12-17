// // // // // // #include <WiFi.h>
// // // // // // #include <WebServer.h>

// // // // // // // --- Wi-Fi Credentials ---
// // // // // // const char* ssid = "Galaxy A14 5G 016E";
// // // // // // const char* password = "Pass123#";

// // // // // // // --- Pin Definitions ---
// // // // // // // Motor Control (Cytron MD10C)
// // // // // // const int pinPWM = 32; // Controls Speed
// // // // // // const int pinDIR = 33; // Controls Forward/Reverse Direction

// // // // // // // Ultrasonic Sensor (HC-SR04)
// // // // // // const int pinTrig = 4;
// // // // // // const int pinEcho = 25; // Connected via your 1k/2k twisted voltage divider

// // // // // // // --- Project Variables ---
// // // // // // const int stopDistanceCM = 3; // EMERGENCY STOP THRESHOLD: 3 cm
// // // // // // bool isRunning = false;
// // // // // // int currentSpeed = 0; // 0 to 255

// // // // // // // --- PWM Settings (ESP32 Core 3.0+ Syntax) ---
// // // // // // const int pwmFreq = 5000;
// // // // // // const int pwmResolution = 8; 

// // // // // // WebServer server(80);

// // // // // // // --- HTML/CSS/JS for the Phone UI ---
// // // // // // const char index_html[] PROGMEM = R"rawliteral(
// // // // // // <!DOCTYPE html>
// // // // // // <html>
// // // // // // <head>
// // // // // //   <meta name="viewport" content="width=device-width, initial-scale=1">
// // // // // //   <title>Weight Hauler Control</title>
// // // // // //   <style>
// // // // // //     body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: white;}
// // // // // //     .slider { width: 80%; margin: 20px 0; }
// // // // // //     .btn { background-color: #4CAF50; color: white; padding: 15px 30px; font-size: 20px; border: none; border-radius: 5px; margin: 10px; cursor: pointer; }
// // // // // //     .btn-stop { background-color: #f44336; }
// // // // // //     h1 { color: #00bcd4; }
// // // // // //   </style>
// // // // // // </head>
// // // // // // <body>
// // // // // //   <h1>Hauler Control</h1>
// // // // // //   <p>Status: <span id="status" style="font-weight: bold; color: #ffeb3b;">Stopped</span></p>
// // // // // //   <p>Distance to Target: <span id="dist" style="font-size: 24px; font-weight: bold;">--</span> cm</p>
  
// // // // // //   <h3>Motor Speed: <span id="speedVal">0</span></h3>
// // // // // //   <input type="range" min="0" max="255" value="0" class="slider" id="speedSlider" onchange="updateSpeed(this.value)" oninput="document.getElementById('speedVal').innerText = this.value">
  
// // // // // //   <br><br>
// // // // // //   <button class="btn" onclick="sendCommand('start')">START HAULING</button>
// // // // // //   <button class="btn btn-stop" onclick="sendCommand('stop')">EMERGENCY STOP</button>

// // // // // //   <script>
// // // // // //     function updateSpeed(val) {
// // // // // //       fetch(`/speed?val=${val}`);
// // // // // //     }
// // // // // //     function sendCommand(cmd) {
// // // // // //       fetch(`/action?cmd=${cmd}`);
// // // // // //       document.getElementById("status").innerText = cmd === 'start' ? 'Running' : 'Stopped';
// // // // // //       document.getElementById("status").style.color = cmd === 'start' ? '#4CAF50' : '#ffeb3b';
// // // // // //     }
// // // // // //     // Auto-refresh distance every 500ms for faster UI feedback
// // // // // //     setInterval(() => {
// // // // // //       fetch('/distance').then(r => r.text()).then(t => document.getElementById("dist").innerText = t);
// // // // // //     }, 500);
// // // // // //   </script>
// // // // // // </body>
// // // // // // </html>
// // // // // // )rawliteral";

// // // // // // void setup() {
// // // // // //   Serial.begin(115200);

// // // // // //   // Setup MD10C Pins
// // // // // //   pinMode(pinDIR, OUTPUT);
  
// // // // // //   // Setup ESP32 Core 3.0+ Hardware Timer for PWM
// // // // // //   ledcAttach(pinPWM, pwmFreq, pwmResolution);
// // // // // //   ledcWrite(pinPWM, 0); // Ensure motor starts safely at 0

// // // // // //   // Setup Ultrasonic Sensor Pins
// // // // // //   pinMode(pinTrig, OUTPUT);
// // // // // //   pinMode(pinEcho, INPUT);

// // // // // //   // Connect to Wi-Fi
// // // // // //   WiFi.begin(ssid, password);
// // // // // //   Serial.print("Connecting to WiFi...");
// // // // // //   while (WiFi.status() != WL_CONNECTED) {
// // // // // //     delay(500);
// // // // // //     Serial.print(".");
// // // // // //   }
// // // // // //   Serial.println("\n--- WiFi Connected! ---");
// // // // // //   Serial.print("Type this IP Address into your phone's browser: ");
// // // // // //   Serial.println(WiFi.localIP());

// // // // // //   // Setup Web Server Routes
// // // // // //   server.on("/", []() {
// // // // // //     server.send(200, "text/html", index_html);
// // // // // //   });

// // // // // //   server.on("/speed", []() {
// // // // // //     if (server.hasArg("val")) {
// // // // // //       currentSpeed = server.arg("val").toInt();
// // // // // //       if (isRunning) {
// // // // // //         ledcWrite(pinPWM, currentSpeed); // Update live speed if moving
// // // // // //       }
// // // // // //       server.send(200, "text/plain", "Speed updated");
// // // // // //     }
// // // // // //   });

// // // // // //   server.on("/action", []() {
// // // // // //     if (server.hasArg("cmd")) {
// // // // // //       String cmd = server.arg("cmd");
// // // // // //       if (cmd == "start") {
// // // // // //         isRunning = true;
// // // // // //         digitalWrite(pinDIR, HIGH); // Set forward direction
// // // // // //         ledcWrite(pinPWM, currentSpeed); // Apply slider speed
// // // // // //       } else if (cmd == "stop") {
// // // // // //         stopMotor();
// // // // // //       }
// // // // // //       server.send(200, "text/plain", "Action executed");
// // // // // //     }
// // // // // //   });

// // // // // //   server.on("/distance", []() {
// // // // // //     server.send(200, "text/plain", String(getDistance()));
// // // // // //   });

// // // // // //   // Start the web server
// // // // // //   server.begin();
// // // // // // }

// // // // // // void loop() {
// // // // // //   server.handleClient(); // Listen for phone commands

// // // // // //   if (isRunning) {
// // // // // //     float dist = getDistance();
    
// // // // // //     // Safety check: Stop if object is 3cm or closer
// // // // // //     if (dist > 0 && dist <= stopDistanceCM) {
// // // // // //       Serial.println("Target reached! 3cm threshold triggered. Stopping motor.");
// // // // // //       stopMotor();
// // // // // //     }
// // // // // //     delay(50); // Small delay to stabilize sensor readings
// // // // // //   }
// // // // // // }

// // // // // // // --- Helper Functions ---

// // // // // // void stopMotor() {
// // // // // //   isRunning = false;
// // // // // //   digitalWrite(pinDIR, LOW);
// // // // // //   ledcWrite(pinPWM, 0); // Drop PWM to 0 immediately
// // // // // // }

// // // // // // float getDistance() {
// // // // // //   // Fire a 10-microsecond pulse to trigger the sensor
// // // // // //   digitalWrite(pinTrig, LOW);
// // // // // //   delayMicroseconds(2);
// // // // // //   digitalWrite(pinTrig, HIGH);
// // // // // //   delayMicroseconds(10);
// // // // // //   digitalWrite(pinTrig, LOW);

// // // // // //   // Measure the Echo duration
// // // // // //   long duration = pulseIn(pinEcho, HIGH, 30000); // 30ms timeout 
// // // // // //   if (duration == 0) return -1; // Return -1 if out of range
  
// // // // // //   // Convert microseconds to centimeters
// // // // // //   return (duration * 0.0343) / 2;
// // // // // // }
// // // // // #include <WiFi.h>
// // // // // #include <WebServer.h>

// // // // // // --- Wi-Fi Credentials ---
// // // // // const char* ssid = "Galaxy A14 5G 016E";
// // // // // const char* password = "Pass123#";

// // // // // // --- Pin Definitions ---
// // // // // // Motor Control (Cytron MD10C)
// // // // // const int pinPWM = 32; // Controls Speed
// // // // // const int pinDIR = 14; // Controls Forward/Reverse Direction

// // // // // // Ultrasonic Sensor (HC-SR04)
// // // // // const int pinTrig = 4;
// // // // // const int pinEcho = 25; // Connected via your 1k/2k twisted voltage divider

// // // // // // --- Project Variables ---
// // // // // const int stopDistanceCM = 3; // EMERGENCY STOP THRESHOLD: 3 cm
// // // // // bool isRunning = false;
// // // // // int currentSpeed = 0; // 0 to 255

// // // // // // --- PWM Settings (ESP32 Core 3.0+ Syntax) ---
// // // // // const int pwmFreq = 5000;
// // // // // const int pwmResolution = 8; 

// // // // // WebServer server(80);

// // // // // // --- HTML/CSS/JS for the Phone UI ---
// // // // // const char index_html[] PROGMEM = R"rawliteral(
// // // // // <!DOCTYPE html>
// // // // // <html>
// // // // // <head>
// // // // //   <meta name="viewport" content="width=device-width, initial-scale=1">
// // // // //   <title>Weight Hauler Control</title>
// // // // //   <style>
// // // // //     body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: white;}
// // // // //     .slider { width: 80%; margin: 20px 0; }
// // // // //     .btn { background-color: #4CAF50; color: white; padding: 15px 30px; font-size: 20px; border: none; border-radius: 5px; margin: 10px; cursor: pointer; }
// // // // //     .btn-reverse { background-color: #2196F3; } /* Blue for Reverse */
// // // // //     .btn-stop { background-color: #f44336; }
// // // // //     h1 { color: #00bcd4; }
// // // // //   </style>
// // // // // </head>
// // // // // <body>
// // // // //   <h1>Hauler Control</h1>
// // // // //   <p>Status: <span id="status" style="font-weight: bold; color: #ffeb3b;">Stopped</span></p>
// // // // //   <p>Distance to Target: <span id="dist" style="font-size: 24px; font-weight: bold;">--</span> cm</p>
  
// // // // //   <h3>Motor Speed: <span id="speedVal">0</span></h3>
// // // // //   <input type="range" min="0" max="255" value="0" class="slider" id="speedSlider" onchange="updateSpeed(this.value)" oninput="document.getElementById('speedVal').innerText = this.value">
  
// // // // //   <br><br>
// // // // //   <button class="btn" onclick="sendCommand('start')">FORWARD</button>
// // // // //   <button class="btn btn-reverse" onclick="sendCommand('reverse')">REVERSE</button>
// // // // //   <button class="btn btn-stop" onclick="sendCommand('stop')">EMERGENCY STOP</button>

// // // // //   <script>
// // // // //     function updateSpeed(val) {
// // // // //       fetch(`/speed?val=${val}`);
// // // // //     }
    
// // // // //     function sendCommand(cmd) {
// // // // //       fetch(`/action?cmd=${cmd}`);
      
// // // // //       // Update UI Status dynamically based on command
// // // // //       let statusSpan = document.getElementById("status");
// // // // //       if (cmd === 'start') {
// // // // //         statusSpan.innerText = 'Running Forward';
// // // // //         statusSpan.style.color = '#4CAF50'; // Green
// // // // //       } else if (cmd === 'reverse') {
// // // // //         statusSpan.innerText = 'Running Reverse';
// // // // //         statusSpan.style.color = '#2196F3'; // Blue
// // // // //       } else {
// // // // //         statusSpan.innerText = 'Stopped';
// // // // //         statusSpan.style.color = '#ffeb3b'; // Yellow
// // // // //       }
// // // // //     }
    
// // // // //     // Auto-refresh distance every 500ms
// // // // //     setInterval(() => {
// // // // //       fetch('/distance').then(r => r.text()).then(t => document.getElementById("dist").innerText = t);
// // // // //     }, 500);
// // // // //   </script>
// // // // // </body>
// // // // // </html>
// // // // // )rawliteral";

// // // // // void setup() {
// // // // //   Serial.begin(115200);

// // // // //   // Setup MD10C Pins
// // // // //   pinMode(pinDIR, OUTPUT);
  
// // // // //   // Setup ESP32 Core 3.0+ Hardware Timer for PWM
// // // // //   ledcAttach(pinPWM, pwmFreq, pwmResolution);
// // // // //   ledcWrite(pinPWM, 0); // Ensure motor starts safely at 0

// // // // //   // Setup Ultrasonic Sensor Pins
// // // // //   pinMode(pinTrig, OUTPUT);
// // // // //   pinMode(pinEcho, INPUT);

// // // // //   // Connect to Wi-Fi
// // // // //   WiFi.begin(ssid, password);
// // // // //   Serial.print("Connecting to WiFi...");
// // // // //   while (WiFi.status() != WL_CONNECTED) {
// // // // //     delay(500);
// // // // //     Serial.print(".");
// // // // //   }
// // // // //   Serial.println("\n--- WiFi Connected! ---");
// // // // //   Serial.print("Type this IP Address into your phone's browser: ");
// // // // //   Serial.println(WiFi.localIP());

// // // // //   // Setup Web Server Routes
// // // // //   server.on("/", []() {
// // // // //     server.send(200, "text/html", index_html);
// // // // //   });

// // // // //   server.on("/speed", []() {
// // // // //     if (server.hasArg("val")) {
// // // // //       currentSpeed = server.arg("val").toInt();
// // // // //       if (isRunning) {
// // // // //         ledcWrite(pinPWM, currentSpeed); // Update live speed if moving
// // // // //       }
// // // // //       server.send(200, "text/plain", "Speed updated");
// // // // //     }
// // // // //   });

// // // // //   server.on("/action", []() {
// // // // //     if (server.hasArg("cmd")) {
// // // // //       String cmd = server.arg("cmd");
      
// // // // //       if (cmd == "start") {
// // // // //         isRunning = true;
// // // // //         digitalWrite(pinDIR, HIGH); // Set forward direction
// // // // //         ledcWrite(pinPWM, currentSpeed); // Apply slider speed
        
// // // // //       } else if (cmd == "reverse") {
// // // // //         isRunning = true;
// // // // //         digitalWrite(pinDIR, LOW); // Set reverse direction
// // // // //         ledcWrite(pinPWM, currentSpeed); // Apply slider speed
        
// // // // //       } else if (cmd == "stop") {
// // // // //         stopMotor();
// // // // //       }
      
// // // // //       server.send(200, "text/plain", "Action executed");
// // // // //     }
// // // // //   });

// // // // //   server.on("/distance", []() {
// // // // //     server.send(200, "text/plain", String(getDistance()));
// // // // //   });

// // // // //   // Start the web server
// // // // //   server.begin();
// // // // // }

// // // // // void loop() {
// // // // //   server.handleClient(); // Listen for phone commands

// // // // //   if (isRunning) {
// // // // //     float dist = getDistance();
    
// // // // //     // Safety check: Stop if object is 3cm or closer
// // // // //     if (dist > 0 && dist <= stopDistanceCM) {
// // // // //       Serial.println("Target reached! 3cm threshold triggered. Stopping motor.");
// // // // //       stopMotor();
// // // // //     }
// // // // //     delay(50); // Small delay to stabilize sensor readings
// // // // //   }
// // // // // }

// // // // // // --- Helper Functions ---

// // // // // void stopMotor() {
// // // // //   isRunning = false;
// // // // //   digitalWrite(pinDIR, LOW);
// // // // //   ledcWrite(pinPWM, 0); // Drop PWM to 0 immediately
// // // // // }

// // // // // float getDistance() {
// // // // //   // Fire a 10-microsecond pulse to trigger the sensor
// // // // //   digitalWrite(pinTrig, LOW);
// // // // //   delayMicroseconds(2);
// // // // //   digitalWrite(pinTrig, HIGH);
// // // // //   delayMicroseconds(10);
// // // // //   digitalWrite(pinTrig, LOW);

// // // // //   // Measure the Echo duration
// // // // //   long duration = pulseIn(pinEcho, HIGH, 30000); // 30ms timeout 
// // // // //   if (duration == 0) return -1; // Return -1 if out of range
  
// // // // //   // Convert microseconds to centimeters
// // // // //   return (duration * 0.0343) / 2;
// // // // // }
// // // // #include <WiFi.h>
// // // // #include <WebServer.h>

// // // // // --- Wi-Fi Credentials ---
// // // // const char* ssid = "Galaxy A14 5G 016E";
// // // // const char* password = "Pass123#";

// // // // // --- Pin Definitions ---
// // // // // Motor Control (Cytron MD10C)
// // // // const int pinPWM = 32; // Controls Speed
// // // // const int pinDIR = 14; // Controls Forward/Reverse Direction (UPDATED to Pin 14)

// // // // // Ultrasonic Sensor (HC-SR04)
// // // // const int pinTrig = 4;
// // // // const int pinEcho = 25; // Connected via your 1k/2k twisted voltage divider

// // // // // --- Project Variables ---
// // // // const int stopDistanceCM = 3; // EMERGENCY STOP THRESHOLD: 3 cm
// // // // bool isRunning = false;
// // // // int currentSpeed = 0; // 0 to 255

// // // // // --- PWM Settings (ESP32 Core 3.0+ Syntax) ---
// // // // const int pwmFreq = 5000;
// // // // const int pwmResolution = 8; 

// // // // WebServer server(80);

// // // // // --- HTML/CSS/JS for the Phone UI ---
// // // // const char index_html[] PROGMEM = R"rawliteral(
// // // // <!DOCTYPE html>
// // // // <html>
// // // // <head>
// // // //   <meta name="viewport" content="width=device-width, initial-scale=1">
// // // //   <title>Weight Hauler Control</title>
// // // //   <style>
// // // //     body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: white;}
// // // //     .slider { width: 80%; margin: 20px 0; }
// // // //     .btn { background-color: #4CAF50; color: white; padding: 15px 30px; font-size: 20px; border: none; border-radius: 5px; margin: 10px; cursor: pointer; }
// // // //     .btn-reverse { background-color: #2196F3; } /* Blue for Reverse */
// // // //     .btn-stop { background-color: #f44336; }
// // // //     h1 { color: #00bcd4; }
// // // //   </style>
// // // // </head>
// // // // <body>
// // // //   <h1>Hauler Control</h1>
// // // //   <p>Status: <span id="status" style="font-weight: bold; color: #ffeb3b;">Stopped</span></p>
// // // //   <p>Distance to Target: <span id="dist" style="font-size: 24px; font-weight: bold;">--</span> cm</p>
  
// // // //   <h3>Motor Speed: <span id="speedVal">0</span></h3>
// // // //   <input type="range" min="0" max="255" value="0" class="slider" id="speedSlider" onchange="updateSpeed(this.value)" oninput="document.getElementById('speedVal').innerText = this.value">
  
// // // //   <br><br>
// // // //   <button class="btn" onclick="sendCommand('start')">FORWARD</button>
// // // //   <button class="btn btn-reverse" onclick="sendCommand('reverse')">REVERSE</button>
// // // //   <button class="btn btn-stop" onclick="sendCommand('stop')">EMERGENCY STOP</button>

// // // //   <script>
// // // //     function updateSpeed(val) {
// // // //       // Added nocache to prevent mobile browsers from ignoring the request
// // // //       fetch(`/speed?val=${val}&nocache=${Date.now()}`);
// // // //     }
    
// // // //     function sendCommand(cmd) {
// // // //       // Added nocache to force a fresh signal every time a button is pressed
// // // //       fetch(`/action?cmd=${cmd}&nocache=${Date.now()}`);
      
// // // //       // Update UI Status dynamically based on command
// // // //       let statusSpan = document.getElementById("status");
// // // //       if (cmd === 'start') {
// // // //         statusSpan.innerText = 'Running Forward';
// // // //         statusSpan.style.color = '#4CAF50'; // Green
// // // //       } else if (cmd === 'reverse') {
// // // //         statusSpan.innerText = 'Running Reverse';
// // // //         statusSpan.style.color = '#2196F3'; // Blue
// // // //       } else {
// // // //         statusSpan.innerText = 'Stopped';
// // // //         statusSpan.style.color = '#ff
// // // #include <WiFi.h>
// // // #include <WebServer.h>

// // // // --- Wi-Fi Credentials ---
// // // const char* ssid = "Galaxy A14 5G 016E";
// // // const char* password = "Pass123#";

// // // // --- Pin Definitions ---
// // // // Motor Control (Cytron MD10C)
// // // const int pinPWM = 32; // Controls Speed
// // // const int pinDIR = 14; // Controls Forward/Reverse Direction (Using safe Pin 14)

// // // // Ultrasonic Sensor (HC-SR04)
// // // const int pinTrig = 4;
// // // const int pinEcho = 25; // Connected via your 1k/2k twisted voltage divider

// // // // --- Project Variables ---
// // // const int stopDistanceCM = 3; // EMERGENCY STOP THRESHOLD: 3 cm
// // // bool isRunning = false;
// // // int currentSpeed = 0; // 0 to 255

// // // // --- PWM Settings (ESP32 Core 3.0+ Syntax) ---
// // // const int pwmFreq = 5000;
// // // const int pwmResolution = 8; 

// // // WebServer server(80);

// // // // --- HTML/CSS/JS for the Phone UI ---
// // // const char index_html[] PROGMEM = R"rawliteral(
// // // <!DOCTYPE html>
// // // <html>
// // // <head>
// // //   <meta name="viewport" content="width=device-width, initial-scale=1">
// // //   <title>Weight Hauler Control</title>
// // //   <style>
// // //     body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: white;}
// // //     .slider { width: 80%; margin: 20px 0; }
// // //     .btn { background-color: #4CAF50; color: white; padding: 15px 30px; font-size: 20px; border: none; border-radius: 5px; margin: 10px; cursor: pointer; }
// // //     .btn-reverse { background-color: #2196F3; } /* Blue for Reverse */
// // //     .btn-stop { background-color: #f44336; }
// // //     h1 { color: #00bcd4; }
// // //   </style>
// // // </head>
// // // <body>
// // //   <h1>Hauler Control</h1>
// // //   <p>Status: <span id="status" style="font-weight: bold; color: #ffeb3b;">Stopped</span></p>
// // //   <p>Distance to Target: <span id="dist" style="font-size: 24px; font-weight: bold;">--</span> cm</p>
  
// // //   <h3>Motor Speed: <span id="speedVal">0</span></h3>
// // //   <input type="range" min="0" max="255" value="0" class="slider" id="speedSlider" onchange="updateSpeed(this.value)" oninput="document.getElementById('speedVal').innerText = this.value">
  
// // //   <br><br>
// // //   <button class="btn" onclick="sendCommand('start')">FORWARD</button>
// // //   <button class="btn btn-reverse" onclick="sendCommand('reverse')">REVERSE</button>
// // //   <button class="btn btn-stop" onclick="sendCommand('stop')">EMERGENCY STOP</button>

// // //   <script>
// // //     function updateSpeed(val) {
// // //       // Added nocache to prevent mobile browsers from ignoring the request
// // //       fetch(`/speed?val=${val}&nocache=${Date.now()}`);
// // //     }
    
// // //     function sendCommand(cmd) {
// // //       // Added nocache to force a fresh signal every time a button is pressed
// // //       fetch(`/action?cmd=${cmd}&nocache=${Date.now()}`);
      
// // //       // Update UI Status dynamically based on command
// // //       let statusSpan = document.getElementById("status");
// // //       if (cmd === 'start') {
// // //         statusSpan.innerText = 'Running Forward';
// // //         statusSpan.style.color = '#4CAF50'; // Green
// // //       } else if (cmd === 'reverse') {
// // //         statusSpan.innerText = 'Running Reverse';
// // //         statusSpan.style.color = '#2196F3'; // Blue
// // //       } else {
// // //         statusSpan.innerText = 'Stopped';
// // //         statusSpan.style.color = '#ffeb3b'; // Yellow
// // //       }
// // //     }
    
// // //     // Auto-refresh distance every 500ms
// // //     setInterval(() => {
// // //       fetch(`/distance?nocache=${Date.now()}`).then(r => r.text()).then(t => document.getElementById("dist").innerText = t);
// // //     }, 500);
// // //   </script>
// // // </body>
// // // </html>
// // // )rawliteral";

// // // void setup() {
// // //   Serial.begin(115200);

// // //   // Setup MD10C Pins
// // //   pinMode(pinDIR, OUTPUT);
  
// // //   // Setup ESP32 Core 3.0+ Hardware Timer for PWM
// // //   ledcAttach(pinPWM, pwmFreq, pwmResolution);
// // //   ledcWrite(pinPWM, 0); // Ensure motor starts safely at 0

// // //   // Setup Ultrasonic Sensor Pins
// // //   pinMode(pinTrig, OUTPUT);
// // //   pinMode(pinEcho, INPUT);

// // //   // Connect to Wi-Fi
// // //   WiFi.begin(ssid, password);
// // //   Serial.print("Connecting to WiFi...");
// // //   while (WiFi.status() != WL_CONNECTED) {
// // //     delay(500);
// // //     Serial.print(".");
// // //   }
// // //   Serial.println("\n--- WiFi Connected! ---");
// // //   Serial.print("Type this IP Address into your phone's browser: ");
// // //   Serial.println(WiFi.localIP());

// // //   // Setup Web Server Routes
// // //   server.on("/", []() {
// // //     server.send(200, "text/html", index_html);
// // //   });

// // //   server.on("/speed", []() {
// // //     if (server.hasArg("val")) {
// // //       currentSpeed = server.arg("val").toInt();
// // //       if (isRunning) {
// // //         ledcWrite(pinPWM, currentSpeed); // Update live speed if moving
// // //       }
// // //       server.send(200, "text/plain", "Speed updated");
// // //     }
// // //   });

// // //   server.on("/action", []() {
// // //     if (server.hasArg("cmd")) {
// // //       String cmd = server.arg("cmd");
      
// // //       if (cmd == "start") {
// // //         Serial.println("COMMAND RECEIVED: FORWARD (DIR = HIGH)");
// // //         isRunning = true;
// // //         digitalWrite(pinDIR, HIGH); // Set forward direction
// // //         ledcWrite(pinPWM, currentSpeed); // Apply slider speed
        
// // //       } else if (cmd == "reverse") {
// // //         Serial.println("COMMAND RECEIVED: REVERSE (DIR = LOW)");
// // //         isRunning = true;
// // //         digitalWrite(pinDIR, LOW); // Set reverse direction
// // //         ledcWrite(pinPWM, currentSpeed); // Apply slider speed
        
// // //       } else if (cmd == "stop") {
// // //         Serial.println("COMMAND RECEIVED: STOP");
// // //         stopMotor();
// // //       }
      
// // //       server.send(200, "text/plain", "Action executed");
// // //     }
// // //   });

// // //   server.on("/distance", []() {
// // //     server.send(200, "text/plain", String(getDistance()));
// // //   });

// // //   // Start the web server
// // //   server.begin();
// // // }

// // // void loop() {
// // //   server.handleClient(); // Listen for phone commands

// // //   if (isRunning) {
// // //     float dist = getDistance();
    
// // //     // Safety check: Stop if object is 3cm or closer
// // //     if (dist > 0 && dist <= stopDistanceCM) {
// // //       Serial.println("Target reached! 3cm threshold triggered. Stopping motor.");
// // //       stopMotor();
// // //     }
// // //     delay(50); // Small delay to stabilize sensor readings
// // //   }
// // // }

// // // // --- Helper Functions ---

// // // void stopMotor() {
// // //   isRunning = false;
// // //   digitalWrite(pinDIR, LOW);
// // //   ledcWrite(pinPWM, 0); // Drop PWM to 0 immediately
// // // }

// // // float getDistance() {
// // //   // Fire a 10-microsecond pulse to trigger the sensor
// // //   digitalWrite(pinTrig, LOW);
// // //   delayMicroseconds(2);
// // //   digitalWrite(pinTrig, HIGH);
// // //   delayMicroseconds(10);
// // //   digitalWrite(pinTrig, LOW);

// // //   // Measure the Echo duration
// // //   long duration = pulseIn(pinEcho, HIGH, 30000); // 30ms timeout 
// // //   if (duration == 0) return -1; // Return -1 if out of range
  
// // //   // Convert microseconds to centimeters
// // //   return (duration * 0.0343) / 2;
// // // }
// // #include <WiFi.h>
// // #include <WebServer.h>

// // // --- Wi-Fi Credentials ---
// // const char* ssid = "Galaxy A14 5G 016E";
// // const char* password = "Pass123#";

// // // --- Pin Definitions ---
// // // Motor Control (Cytron MD10C)
// // const int pinPWM = 32; // Controls Speed
// // const int pinDIR = 18; // Controls Forward/Reverse Direction (Safe Pin 18)

// // // Ultrasonic Sensor (HC-SR04)
// // const int pinTrig = 4;
// // const int pinEcho = 25; // Connected via your 1k/2k twisted voltage divider

// // // --- Project Variables ---
// // const int stopDistanceCM = 3; // EMERGENCY STOP THRESHOLD: 3 cm
// // bool isRunning = false;
// // bool isReversing = false; // Tracks if we are moving backward to disable sensor stop
// // int currentSpeed = 0; // 0 to 255

// // // --- PWM Settings (ESP32 Core 3.0+ Syntax) ---
// // const int pwmFreq = 5000;
// // const int pwmResolution = 8; 

// // WebServer server(80);

// // // --- HTML/CSS/JS for the Phone UI ---
// // const char index_html[] PROGMEM = R"rawliteral(
// // <!DOCTYPE html>
// // <html>
// // <head>
// //   <meta name="viewport" content="width=device-width, initial-scale=1">
// //   <title>Weight Hauler Control</title>
// //   <style>
// //     body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: white;}
// //     .slider { width: 80%; margin: 20px 0; }
// //     .btn { background-color: #4CAF50; color: white; padding: 15px 30px; font-size: 20px; border: none; border-radius: 5px; margin: 10px; cursor: pointer; }
// //     .btn-reverse { background-color: #2196F3; } /* Blue for Reverse */
// //     .btn-stop { background-color: #f44336; }
// //     h1 { color: #00bcd4; }
// //   </style>
// // </head>
// // <body>
// //   <h1>Hauler Control</h1>
// //   <p>Status: <span id="status" style="font-weight: bold; color: #ffeb3b;">Stopped</span></p>
// //   <p>Distance to Target: <span id="dist" style="font-size: 24px; font-weight: bold;">--</span> cm</p>
  
// //   <h3>Motor Speed: <span id="speedVal">0</span></h3>
// //   <input type="range" min="0" max="255" value="0" class="slider" id="speedSlider" onchange="updateSpeed(this.value)" oninput="document.getElementById('speedVal').innerText = this.value">
  
// //   <br><br>
// //   <button class="btn" onclick="sendCommand('start')">FORWARD</button>
// //   <button class="btn btn-reverse" onclick="sendCommand('reverse')">REVERSE</button>
// //   <button class="btn btn-stop" onclick="sendCommand('stop')">EMERGENCY STOP</button>

// //   <script>
// //     function updateSpeed(val) {
// //       fetch(`/speed?val=${val}&nocache=${Date.now()}`);
// //     }
    
// //     function sendCommand(cmd) {
// //       fetch(`/action?cmd=${cmd}&nocache=${Date.now()}`);
      
// //       let statusSpan = document.getElementById("status");
// //       if (cmd === 'start') {
// //         statusSpan.innerText = 'Running Forward';
// //         statusSpan.style.color = '#4CAF50';
// //       } else if (cmd === 'reverse') {
// //         statusSpan.innerText = 'Running Reverse (Sensor Disabled)';
// //         statusSpan.style.color = '#2196F3';
// //       } else {
// //         statusSpan.innerText = 'Stopped';
// //         statusSpan.style.color = '#ffeb3b';
// //       }
// //     }
    
// //     setInterval(() => {
// //       fetch(`/distance?nocache=${Date.now()}`).then(r => r.text()).then(t => document.getElementById("dist").innerText = t);
// //     }, 500);
// //   </script>
// // </body>
// // </html>
// // )rawliteral";

// // void setup() {
// //   Serial.begin(115200);

// //   // Setup MD10C Pins
// //   pinMode(pinDIR, OUTPUT);
  
// //   // Setup ESP32 Core 3.0+ Hardware Timer for PWM
// //   ledcAttach(pinPWM, pwmFreq, pwmResolution);
// //   ledcWrite(pinPWM, 0); // Ensure motor starts safely at 0

// //   // Setup Ultrasonic Sensor Pins
// //   pinMode(pinTrig, OUTPUT);
// //   pinMode(pinEcho, INPUT);

// //   // Connect to Wi-Fi
// //   WiFi.begin(ssid, password);
// //   Serial.print("Connecting to WiFi...");
// //   while (WiFi.status() != WL_CONNECTED) {
// //     delay(500);
// //     Serial.print(".");
// //   }
// //   Serial.println("\n--- WiFi Connected! ---");
// //   Serial.print("Type this IP Address into your phone's browser: ");
// //   Serial.println(WiFi.localIP());

// //   // Setup Web Server Routes
// //   server.on("/", []() {
// //     server.send(200, "text/html", index_html);
// //   });

// //   server.on("/speed", []() {
// //     if (server.hasArg("val")) {
// //       currentSpeed = server.arg("val").toInt();
// //       if (isRunning) {
// //         ledcWrite(pinPWM, currentSpeed); // Update live speed if moving
// //       }
// //       server.send(200, "text/plain", "Speed updated");
// //     }
// //   });

// //   server.on("/action", []() {
// //     if (server.hasArg("cmd")) {
// //       String cmd = server.arg("cmd");
      
// //       if (cmd == "start") {
// //         Serial.println("COMMAND RECEIVED: FORWARD");
// //         isRunning = true;
// //         isReversing = false; // Tell logic we are moving forward
// //         digitalWrite(pinDIR, HIGH); 
// //         ledcWrite(pinPWM, currentSpeed); 
        
// //       } else if (cmd == "reverse") {
// //         Serial.println("COMMAND RECEIVED: REVERSE");
// //         isRunning = true;
// //         isReversing = true; // Tell logic we are moving backward
// //         digitalWrite(pinDIR, LOW); 
// //         ledcWrite(pinPWM, currentSpeed); 
        
// //       } else if (cmd == "stop") {
// //         Serial.println("COMMAND RECEIVED: STOP");
// //         stopMotor();
// //       }
      
// //       server.send(200, "text/plain", "Action executed");
// //     }
// //   });

// //   server.on("/distance", []() {
// //     server.send(200, "text/plain", String(getDistance()));
// //   });

// //   server.begin();
// // }

// // void loop() {
// //   server.handleClient(); // Listen for phone commands

// //   // ONLY check the safety stop if the hauler is running AND moving forward
// //   if (isRunning && !isReversing) {
// //     float dist = getDistance();
    
// //     // Safety check: Stop if object is 3cm or closer
// //     if (dist > 0 && dist <= stopDistanceCM) {
// //       Serial.println("Target reached! 3cm threshold triggered. Stopping motor.");
// //       stopMotor();
// //     }
// //     delay(50); // Small delay to stabilize sensor readings
// //   }
// // }

// // // --- Helper Functions ---

// // void stopMotor() {
// //   isRunning = false;
// //   isReversing = false; // Reset the reverse state
// //   digitalWrite(pinDIR, LOW);
// //   ledcWrite(pinPWM, 0); // Drop PWM to 0 immediately
// // }

// // float getDistance() {
// //   digitalWrite(pinTrig, LOW);
// //   delayMicroseconds(2);
// //   digitalWrite(pinTrig, HIGH);
// //   delayMicroseconds(10);
// //   digitalWrite(pinTrig, LOW);

// //   long duration = pulseIn(pinEcho, HIGH, 30000); // 30ms timeout 
// //   if (duration == 0) return -1; // Return -1 if out of range
  
// //   return (duration * 0.0343) / 2;
// // }
// #include <WiFi.h>
// #include <WebServer.h>

// // --- Wi-Fi Credentials ---
// const char* ssid = "Galaxy A14 5G 016E";
// const char* password = "Pass123#";

// // --- Pin Definitions ---
// // Motor Control (Cytron MD10C)
// const int pinPWM = 32; // Controls Speed
// const int pinDIR = 18; // Controls Forward/Reverse Direction (Safe Pin 18)

// // Ultrasonic Sensor (HC-SR04)
// const int pinTrig = 4;
// const int pinEcho = 25; // Connected via your 1k/2k twisted voltage divider

// // --- Project Variables ---
// const int stopDistanceCM = 3; // EMERGENCY STOP THRESHOLD: 3 cm
// bool isRunning = false;
// bool isReversing = false; // Tracks if we are moving backward to disable sensor stop
// int currentSpeed = 0; // 0 to 255

// // --- PWM Settings (ESP32 Core 3.0+ Syntax) ---
// const int pwmFreq = 5000;
// const int pwmResolution = 8; 

// WebServer server(80);

// // --- HTML/CSS/JS for the Phone UI ---
// const char index_html[] PROGMEM = R"rawliteral(
// <!DOCTYPE html>
// <html>
// <head>
//   <meta name="viewport" content="width=device-width, initial-scale=1">
//   <title>Weight Hauler Control</title>
//   <style>
//     body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: white;}
//     .slider { width: 80%; margin: 20px 0; }
//     .btn { background-color: #4CAF50; color: white; padding: 15px 30px; font-size: 20px; border: none; border-radius: 5px; margin: 10px; cursor: pointer; }
//     .btn-reverse { background-color: #2196F3; } /* Blue for Reverse */
//     .btn-stop { background-color: #f44336; }
//     h1 { color: #00bcd4; }
//   </style>
// </head>
// <body>
//   <h1>Hauler Control</h1>
//   <p>Status: <span id="status" style="font-weight: bold; color: #ffeb3b;">Stopped</span></p>
//   <p>Distance to Target: <span id="dist" style="font-size: 24px; font-weight: bold;">--</span> cm</p>
  
//   <h3>Motor Speed: <span id="speedVal">0</span></h3>
//   <input type="range" min="0" max="255" value="0" class="slider" id="speedSlider" onchange="updateSpeed(this.value)" oninput="document.getElementById('speedVal').innerText = this.value">
  
//   <br><br>
//   <button class="btn" onclick="sendCommand('start')">FORWARD</button>
//   <button class="btn btn-reverse" onclick="sendCommand('reverse')">REVERSE</button>
//   <button class="btn btn-stop" onclick="sendCommand('stop')">EMERGENCY STOP</button>

//   <script>
//     function updateSpeed(val) {
//       fetch(`/speed?val=${val}&nocache=${Date.now()}`);
//     }
    
//     function sendCommand(cmd) {
//       fetch(`/action?cmd=${cmd}&nocache=${Date.now()}`);
      
//       let statusSpan = document.getElementById("status");
//       if (cmd === 'start') {
//         statusSpan.innerText = 'Running Forward';
//         statusSpan.style.color = '#4CAF50';
//       } else if (cmd === 'reverse') {
//         statusSpan.innerText = 'Running Reverse (Sensor Disabled)';
//         statusSpan.style.color = '#2196F3';
//       } else {
//         statusSpan.innerText = 'Stopped';
//         statusSpan.style.color = '#ffeb3b';
//       }
//     }
    
//     setInterval(() => {
//       fetch(`/distance?nocache=${Date.now()}`).then(r => r.text()).then(t => document.getElementById("dist").innerText = t);
//     }, 500);
//   </script>
// </body>
// </html>
// )rawliteral";

// void setup() {
//   Serial.begin(115200);

//   // Setup MD10C Pins
//   pinMode(pinDIR, OUTPUT);
  
//   // Setup ESP32 Core 3.0+ Hardware Timer for PWM
//   ledcAttach(pinPWM, pwmFreq, pwmResolution);
//   ledcWrite(pinPWM, 0); // Ensure motor starts safely at 0

//   // Setup Ultrasonic Sensor Pins
//   pinMode(pinTrig, OUTPUT);
//   pinMode(pinEcho, INPUT);

//   // Connect to Wi-Fi
//   WiFi.begin(ssid, password);
//   Serial.print("Connecting to WiFi...");
//   while (WiFi.status() != WL_CONNECTED) {
//     delay(500);
//     Serial.print(".");
//   }
//   Serial.println("\n--- WiFi Connected! ---");
//   Serial.print("Type this IP Address into your phone's browser: ");
//   Serial.println(WiFi.localIP());

//   // Setup Web Server Routes
//   server.on("/", []() {
//     server.send(200, "text/html", index_html);
//   });

//   server.on("/speed", []() {
//     if (server.hasArg("val")) {
//       currentSpeed = server.arg("val").toInt();
//       if (isRunning) {
//         ledcWrite(pinPWM, currentSpeed); // Update live speed if moving
//       }
//       server.send(200, "text/plain", "Speed updated");
//     }
//   });

//   server.on("/action", []() {
//     if (server.hasArg("cmd")) {
//       String cmd = server.arg("cmd");
      
//       if (cmd == "start") {
//         Serial.println("COMMAND RECEIVED: FORWARD");
//         isRunning = true;
//         isReversing = false; // Tell logic we are moving forward
//         digitalWrite(pinDIR, HIGH); 
//         ledcWrite(pinPWM, currentSpeed); 
        
//       } else if (cmd == "reverse") {
//         Serial.println("COMMAND RECEIVED: REVERSE");
//         isRunning = true;
//         isReversing = true; // Tell logic we are moving backward
//         digitalWrite(pinDIR, LOW); 
//         ledcWrite(pinPWM, currentSpeed); 
        
//       } else if (cmd == "stop") {
//         Serial.println("COMMAND RECEIVED: STOP");
//         stopMotor();
//       }
      
//       server.send(200, "text/plain", "Action executed");
//     }
//   });

//   server.on("/distance", []() {
//     server.send(200, "text/plain", String(getDistance()));
//   });

//   server.begin();
// }

// void loop() {
//   server.handleClient(); // Listen for phone commands

//   // ONLY check the safety stop if the hauler is running AND moving forward
//   if (isRunning && !isReversing) {
//     float dist = getDistance();
    
//     // Safety check: Stop if object is 3cm or closer
//     if (dist > 0 && dist <= stopDistanceCM) {
//       Serial.println("Target reached! 3cm threshold triggered. Stopping motor.");
//       stopMotor();
//     }
//     delay(50); // Small delay to stabilize sensor readings
//   }
// }

// // --- Helper Functions ---

// void stopMotor() {
//   isRunning = false;
//   isReversing = false; // Reset the reverse state
//   digitalWrite(pinDIR, LOW);
//   ledcWrite(pinPWM, 0); // Drop PWM to 0 immediately
// }

// float getDistance() {
//   digitalWrite(pinTrig, LOW);
//   delayMicroseconds(2);
//   digitalWrite(pinTrig, HIGH);
//   delayMicroseconds(10);
//   digitalWrite(pinTrig, LOW);

//   long duration = pulseIn(pinEcho, HIGH, 30000); // 30ms timeout 
//   if (duration == 0) return -1; // Return -1 if out of range
  
//   return (duration * 0.0343) / 2;
// }
#include <WiFi.h>
#include <WebServer.h>

// --- Wi-Fi Credentials ---
const char* ssid = ;
const char* password =  ;

// --- Pin Definitions ---
// Motor Control (Cytron MD10C)
const int pinPWM = 32; // Controls Speed
const int pinDIR = 18; // Controls Forward/Reverse Direction (Safe Pin 18)

// Ultrasonic Sensor (HC-SR04)
const int pinTrig = 4;
const int pinEcho = 25; // Connected via your 1k/2k twisted voltage divider

// --- Project Variables ---
const int stopDistanceCM = 3; // EMERGENCY STOP THRESHOLD: 3 cm
bool isRunning = false;
bool isReversing = false; // Tracks if we are moving backward to disable sensor stop
int currentSpeed = 0; // 0 to 255

// --- PWM Settings (ESP32 Core 3.0+ Syntax) ---
const int pwmFreq = 5000;
const int pwmResolution = 8; 

WebServer server(80);

// --- HTML/CSS/JS for the Phone UI ---
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <title>Weight Hauler Control</title>
  <style>
    body { font-family: Arial, sans-serif; text-align: center; margin-top: 50px; background-color: #222; color: white;}
    .slider { width: 80%; margin: 20px 0; }
    .btn { background-color: #4CAF50; color: white; padding: 15px 30px; font-size: 20px; border: none; border-radius: 5px; margin: 10px; cursor: pointer; }
    .btn-reverse { background-color: #2196F3; } /* Blue for Reverse */
    .btn-stop { background-color: #f44336; }
    h1 { color: #00bcd4; }
  </style>
</head>
<body>
  <h1>Hauler Control</h1>
  <p>Status: <span id="status" style="font-weight: bold; color: #ffeb3b;">Stopped</span></p>
  <p>Distance to Target: <span id="dist" style="font-size: 24px; font-weight: bold;">--</span> cm</p>
  
  <h3>Motor Speed: <span id="speedVal">0</span></h3>
  <input type="range" min="0" max="255" value="0" class="slider" id="speedSlider" onchange="updateSpeed(this.value)" oninput="document.getElementById('speedVal').innerText = this.value">
  
  <br><br>
  <button class="btn" onclick="sendCommand('start')">FORWARD</button>
  <button class="btn btn-reverse" onclick="sendCommand('reverse')">REVERSE</button>
  <button class="btn btn-stop" onclick="sendCommand('stop')">EMERGENCY STOP</button>

  <script>
    function updateSpeed(val) {
      fetch(`/speed?val=${val}&nocache=${Date.now()}`);
    }
    
    function sendCommand(cmd) {
      fetch(`/action?cmd=${cmd}&nocache=${Date.now()}`);
      
      let statusSpan = document.getElementById("status");
      if (cmd === 'start') {
        statusSpan.innerText = 'Running Forward';
        statusSpan.style.color = '#4CAF50';
      } else if (cmd === 'reverse') {
        statusSpan.innerText = 'Running Reverse (Sensor Disabled)';
        statusSpan.style.color = '#2196F3';
      } else {
        statusSpan.innerText = 'Stopped';
        statusSpan.style.color = '#ffeb3b';
      }
    }
    
    setInterval(() => {
      fetch(`/distance?nocache=${Date.now()}`).then(r => r.text()).then(t => document.getElementById("dist").innerText = t);
    }, 500);
  </script>
</body>
</html>
)rawliteral";

void setup() {
  Serial.begin(115200);

  // Setup MD10C Pins
  pinMode(pinDIR, OUTPUT);
  
  // Setup ESP32 Core 3.0+ Hardware Timer for PWM
  ledcAttach(pinPWM, pwmFreq, pwmResolution);
  ledcWrite(pinPWM, 0); // Ensure motor starts safely at 0

  // Setup Ultrasonic Sensor Pins
  pinMode(pinTrig, OUTPUT);
  pinMode(pinEcho, INPUT);

  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi...");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n--- WiFi Connected! ---");
  Serial.print("Type this IP Address into your phone's browser: ");
  Serial.println(WiFi.localIP());

  // Setup Web Server Routes
  server.on("/", []() {
    server.send(200, "text/html", index_html);
  });

  server.on("/speed", []() {
    if (server.hasArg("val")) {
      currentSpeed = server.arg("val").toInt();
      if (isRunning) {
        ledcWrite(pinPWM, currentSpeed); // Update live speed if moving
      }
      server.send(200, "text/plain", "Speed updated");
    }
  });

  server.on("/action", []() {
    if (server.hasArg("cmd")) {
      String cmd = server.arg("cmd");
      
      if (cmd == "start") {
        Serial.println("COMMAND RECEIVED: FORWARD (DIR = LOW)");
        isRunning = true;
        isReversing = false; 
        digitalWrite(pinDIR, LOW); // SWAPPED TO LOW FOR FORWARD
        ledcWrite(pinPWM, currentSpeed); 
        
      } else if (cmd == "reverse") {
        Serial.println("COMMAND RECEIVED: REVERSE (DIR = HIGH)");
        isRunning = true;
        isReversing = true; 
        digitalWrite(pinDIR, HIGH); // SWAPPED TO HIGH FOR REVERSE
        ledcWrite(pinPWM, currentSpeed); 
        
      } else if (cmd == "stop") {
        Serial.println("COMMAND RECEIVED: STOP");
        stopMotor();
      }
      
      server.send(200, "text/plain", "Action executed");
    }
  });

  server.on("/distance", []() {
    server.send(200, "text/plain", String(getDistance()));
  });

  server.begin();
}

void loop() {
  server.handleClient(); // Listen for phone commands

  // ONLY check the safety stop if the hauler is running AND moving forward
  if (isRunning && !isReversing) {
    float dist = getDistance();
    
    // Safety check: Stop if object is 3cm or closer
    if (dist > 0 && dist <= stopDistanceCM) {
      Serial.println("Target reached! 3cm threshold triggered. Stopping motor.");
      stopMotor();
    }
    delay(50); // Small delay to stabilize sensor readings
  }
}

// --- Helper Functions ---

void stopMotor() {
  isRunning = false;
  isReversing = false; 
  digitalWrite(pinDIR, LOW); // Direction doesn't matter here because PWM is 0
  ledcWrite(pinPWM, 0); // Drop PWM to 0 immediately
}

float getDistance() {
  digitalWrite(pinTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(pinTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinTrig, LOW);

  long duration = pulseIn(pinEcho, HIGH, 30000); // 30ms timeout 
  if (duration == 0) return -1; // Return -1 if out of range
  
  return (duration * 0.0343) / 2;
}