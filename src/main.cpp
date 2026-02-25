/*
 Controlling a servo position using a potentiometer (variable resistor)
 by Michal Rinott <http://people.interaction-ivrea.it/m.rinott>

 modified on 8 Nov 2013
 by Scott Fitzgerald
 http://www.arduino.cc/en/Tutorial/Knob
*/

#include <Arduino.h>
#include <Servo.h>
#include <ArduinoOTA.h>
#include <WiFi.h>
#include <WebServer.h>

# define SERVO_PIN 19
# define SERVER_PORT 80
const char *ssid = "Bbox-3768C5F5";
const char *password = "me13EKyv=XVv*t6a";
int status = WL_IDLE_STATUS;

const char* htmlPage = R"rawliteral(
<!DOCTYPE html>
<html>
<body>
  <h1>Controle Servo</h1>
  <script>
    document.addEventListener('keydown', (e) => {
      if (e.key === 'ArrowLeft')  fetch('/left');
      if (e.key === 'ArrowRight') fetch('/right');
    });
    
    document.addEventListener('keyup', (e) => {
      if (e.key === 'ArrowLeft' || e.key === 'ArrowRight') {
        fetch('/stop');
      }
    });
  </script>
</body>
</html>
)rawliteral";

Servo servo;  // create Servo object to control a servo

WebServer server(SERVER_PORT);


void handleRoot()
{
	server.send(200, "text/html", htmlPage);
}
void handleLeft()
{
	server.send(200, "text/plain", "ok");
	servo.write(120);
}
void handleRight()
{
	server.send(200, "text/plain", "ok");
	servo.write(0);
}
void handleStop()
{
	server.send(200, "text/plain", "ok");
	servo.write(90);
}

void setup()
{
	Serial.begin(9600);
	while(!Serial)
		;

	Serial.println("");
	Serial.println("   _________ __________ _________  _______  _________ __________           ");
	Serial.println("   |     o   )   /_____//   \\ /   \\/   O   \\|    _o___)   /_____/          ");
	Serial.println("   |_____O___)___\\%%%%%'\\____|____/___/%\\___\\___|\\____\\___\\%%%%%'          ");
	Serial.println("    `BBBBBBB' `BBBBBBBB' `BBBBBBB'`BB'   `BB'`BB' `BBB'`BBBBBBBB'          ");
	Serial.println("						The Strip		");
	Serial.println("");
	
	Serial.println("Attenmpting to connect to Wifi");
	WiFi.begin(ssid, password);
	while (WiFi.status() != WL_CONNECTED)
	{
		Serial.println("Atempting...");
		delay(5000);
	}
	Serial.println("Wifi connected");
	Serial.println(WiFi.localIP());
	
	Serial.println("Creating the server routes");
	server.on("/", handleRoot);
	server.on("/left", handleLeft);
	server.on("/right", handleRight);
	server.on("/stop", handleStop);

	Serial.println("Starting the server");
	server.begin();

	servo.attach(SERVO_PIN);
	ArduinoOTA.begin();
}

void loop()
{	
	ArduinoOTA.handle();
	server.handleClient();
}
