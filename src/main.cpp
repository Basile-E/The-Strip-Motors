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
#include <Adafruit_NeoPixel.h>


# define SERVO_PIN 17
# define SERVER_PORT 80
# define LED_PIN 16
# define PIX_NUM 238


const char *ssid = "Bbox-3768C5F5";
const char *password = "me13EKyv=XVv*t6a";
int redVal = 0;
int greenVal = 0;
int blueVal = 0;
int brightness = 128;
int powerState = 1;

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
  <h2> Test Slider</h2>
  <div class="slidecontainer">
    <input type="range" min="1" max="255" value="128" class="slider" id="myRange">
    <p>Valeur: <span id="sliderValue">128</span></p>
  </div>
  <h2> Test button</h2>
  <button type="button" id="myButton">Click me !</button>
  <button type="button" id="resetButton"> Reset</button>
  <script>
    // Événement pour le slider
    const slider = document.getElementById('myRange');
    const sliderValue = document.getElementById('sliderValue');
    
    slider.addEventListener('input', (e) => {
      const value = e.target.value;
      sliderValue.textContent = value;
      fetch('/slider?value=' + value);
    });

    // Événement pour le bouton
    const button = document.getElementById('myButton');
    
    button.addEventListener('click', () => {
      fetch('/button');
    });

	const resetBut = document.getElementById('resetButton');

	resetBut.addEventListener('click', () => {
		fetch('/resetButton');
	});
	
  </script>

</body>
</html>
)rawliteral";


/* Objets */

Servo servo;

WebServer server(SERVER_PORT);

Adafruit_NeoPixel strip = Adafruit_NeoPixel(PIX_NUM, LED_PIN, NEO_RGB);

/* Actual fucking code */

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

void setColor()
{
	redVal		= 255;
	greenVal	= 80;
	blueVal		= 0;
}

void setColRed()
{
	redVal = 255;
	greenVal = 0;
	blueVal = 0;
}

void setBrightness()
{
	if (server.hasArg("value"))
	{
		brightness = server.arg("value").toInt();
		if (brightness == 0)
			powerState = 0;
		Serial.printf("Slider Value : %i\n", brightness);
		strip.setBrightness(brightness);
	}
	server.send(200, "text/plain", "OK");
}

void handlePower()
{
	if (!powerState)
	{
		brightness = 128;
		powerState = 1;
	}
	else
	{
		brightness = 0;
		powerState = 0;
	}
	strip.setBrightness(brightness);
}

void startAnimation()
{
	int i = 0;
	strip.show();
	setColor();
	while(i <= PIX_NUM)
	{
		strip.setPixelColor(i, strip.Color(greenVal, redVal, blueVal));
		delay(10);
		strip.show();
		i++;
	}
}
void handleReset()
{
	ESP.restart();
}

void setup()
{
	Serial.begin(9600);
	while(!Serial)
 		;

	strip.begin();
	startAnimation();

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
	server.on("/slider", setBrightness);
	server.on("/button", handlePower);
	server.on("/resetButton", handleReset);

	Serial.println("Starting the server");
	server.begin();

	servo.attach(SERVO_PIN);
	ArduinoOTA.begin();

	Serial.println("System Operational");
}

void loop()
{	
	int i;

	ArduinoOTA.handle(); // attend des maj OTA
	server.handleClient(); //attend des signaux du server (control servo)
	
	setColor();
	i = 0;
	strip.fill(strip.Color(greenVal, redVal, blueVal), 0, PIX_NUM);
	strip.show();
	delay(10);
}
