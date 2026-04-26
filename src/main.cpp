/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: basile <basile@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/04 07:18:49 by Basile            #+#    #+#             */
/*   Updated: 2026/03/04 23:06:29 by basile           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <Arduino.h>
#include <Servo.h>
#include <ArduinoOTA.h>
#include <WiFi.h>
#include <WebServer.h>
#include <Adafruit_NeoPixel.h>

# define SERVO1_PIN 17
# define SERVO2_PIN 18
# define SERVO3_PIN 19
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
  <h2> Brightness</h2>
  <div class="slidecontainer">
    <input type="range" min="1" max="255" value="128" class="slider" id="myRange">
    <p>Valeur: <span id="sliderValue">128</span></p>
  </div>
  <h2> Power</h2>
  <button type="button" id="powerButton">Power</button>
  <button type="button" id="resetButton"> Reset</button>
  <script>
    const slider = document.getElementById('myRange');
    const sliderValue = document.getElementById('sliderValue');
    
    slider.addEventListener('input', (e) => {
      const value = e.target.value;
      sliderValue.textContent = value;
      fetch('/slider?value=' + value);
    });

    const powerBut = document.getElementById('powerButton')
    powerBut.addEventListener('click', () => {
      fetch('/button');
    });

	  const resetBut = document.getElementById('resetButton');
	  resetBut.addEventListener('click', () => {
		  fetch('/resetButton');    
	});
  </script>
  <h2>Servo</h2>
  <button type="button" id="otherStop">Other Stop (94)</button>
  <button type="button" id="ser3down">Servo3 down dir</button>
  <button type="button" id="ser3up">Servo3 up dir</button>

  <button type="button" id="ser2down">Servo2 down dir</button>
  <button type="button" id="ser2up">Servo2 up dir</button>

  <button type="button" id="ser1down">Servo1 down dir</button>
  <button type="button" id="ser1up">Servo1 up dir</button>

  <script>
    const otherStop = document.getElementById('otherStop');

	const ser3down  = document.getElementById('ser3down');
	const ser3up    = document.getElementById('ser3up');
	
    const ser2down  = document.getElementById('ser3down');
    const ser2up    = document.getElementById('ser3up');

    const ser1down  = document.getElementById('ser3down');
    const ser1up    = document.getElementById('ser3up');

    otherStop.addEventListener('click', () => {
      fetch('/otherStop');
    });
    ser3down.addEventListener('click', () => {
      fetch('/ser3down');
    });
    ser3up.addEventListener('click', () => {
      fetch('/ser3up');
	});
    ser3down.addEventListener('click', () => {
      fetch('/ser2down');
    });
    ser3up.addEventListener('click', () => {
      fetch('/ser2up');
	});
    ser3down.addEventListener('click', () => {
      fetch('/ser1down');
    });
    ser3up.addEventListener('click', () => {
      fetch('/ser1up');
    });
  </script>

</body>
</html>
)rawliteral";


/* Objets */

Servo servo3;
Servo servo2;
Servo servo1;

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
	servo3.write(120);
}
void handleRight()
{
	server.send(200, "text/plain", "ok");
	servo3.write(0);
}
void handleStop()
{
	server.send(200, "text/plain", "ok");
	servo3.write(90);
}

void handleOtherStop()
{
	server.send(200, "text/plain", "OK");
	servo3.write(94);
	servo2.write(94);
	servo1.write(94);
}

void Servo3handleDown()
{
	server.send(200, "text/plain", "OK");
	servo3.write(45);
}
void Servo3handleUp()
{
	server.send(200, "text/plain", "OK");
	servo3.write(130);
}

void Servo2handleDown()
{
	server.send(200, "text/plain", "OK");
	servo2.write(45);
}
void Servo2handleUp()
{
	server.send(200, "text/plain", "OK");
	servo2.write(130);
}

void Servo1handleDown()
{
	server.send(200, "text/plain", "OK");
	servo1.write(45);
}
void Servo1handleUp()
{
	server.send(200, "text/plain", "OK");
	servo1.write(130);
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

void handleReset()
{
	ESP.restart();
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
	server.on("/ser3down", Servo3handleDown);
	server.on("/ser3up", Servo3handleUp);
	server.on("/ser2down", Servo2handleDown);
	server.on("/ser2up", Servo2handleUp);
	server.on("/ser1down", Servo1handleDown);
	server.on("/ser1up", Servo1handleUp);
	server.on("/otherStop", handleOtherStop);

	Serial.println("Starting the server");
	server.begin();

	servo3.attach(SERVO3_PIN);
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
