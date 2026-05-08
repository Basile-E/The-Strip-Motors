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

#include <Adafruit_NeoPixel.h>
#include <Arduino.h>
#include <ArduinoOTA.h>
#include <PubSubClient.h>
#include <Servo.h>
#include <WebServer.h>
#include <WiFi.h>

#define SERVO1_PIN 17
#define SERVO2_PIN 18
#define SERVO3_PIN 19
#define SERVER_PORT 80
#define LED_PIN 16
#define PIX_NUM 238

const char			*ssid = "Bbox-3768C5F5";
const char			*password = "me13EKyv=XVv*t6a";
int					redVal = 0;
int					greenVal = 0;
int					blueVal = 0;
int					brightness = 128;
int					powerState = 1;

const char			*htmlPage = R"rawliteral(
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

  <h2>Tesing zone</h2>

  	<button type="button" id="topAnim">top Anim button</button>
	<button type="button" id="botAnim">bot Anim button</button>
	<button type="button" id="turnOn">Turn On</button>
	<button type="button" id="turnOff">Turn Off</button>
	<button type="button" id="halfBright">Halft Bright</button>


  <script>
		const topAnim = document.getElementById("topAnim");
		const botAnim = document.getElementById("botAnim");
		const turnOn = document.getElementById("turnOn");
		const turnOff = document.getElementById("turnOff");
		const halfBright = document.getElementById("halfBright");

		topAnim.addEventListener('click', () => {
			fetch('/topAnim');
		});
		botAnim.addEventListener('click', () => {
			fetch('/botAnim');
		});
		turnOn.addEventListener('click', () => {
			fetch('/turnOn');
		});
		turnOff.addEventListener('click', () => {
			fetch('/turnOff');
		});
		halfBright.addEventListener('click', () => {
			fetch('/halfBright');
		});

  </script>

</body>
</html>
)rawliteral";

/* Objets */

Servo				servo3;
Servo				servo2;
Servo				servo1;

WebServer			server(SERVER_PORT);

Adafruit_NeoPixel	strip = Adafruit_NeoPixel(PIX_NUM, LED_PIN, NEO_RGB);

/* Annimations */


/* Actual fucking code */

void	handleRoot(void)
{
	server.send(200, "text/html", htmlPage);
}
void	handleLeft(void)
{
	server.send(200, "text/plain", "ok");
	servo3.write(120);
}
void	handleRight(void)
{
	server.send(200, "text/plain", "ok");
	servo3.write(0);
}
void	handleStop(void)
{
	server.send(200, "text/plain", "ok");
	servo3.write(90);
}

void	handleOtherStop(void)
{
	server.send(200, "text/plain", "OK");
	servo3.write(94);
	servo2.write(94);
	servo1.write(94);
}

void	Servo3handleDown(void)
{
	server.send(200, "text/plain", "OK");
	servo3.write(45);
}
void	Servo3handleUp(void)
{
	server.send(200, "text/plain", "OK");
	servo3.write(130);
}

void	Servo2handleDown(void)
{
	server.send(200, "text/plain", "OK");
	servo2.write(45);
}
void	Servo2handleUp(void)
{
	server.send(200, "text/plain", "OK");
	servo2.write(130);
}

void	Servo1handleDown(void)
{
	server.send(200, "text/plain", "OK");
	servo1.write(45);
}
void	Servo1handleUp(void)
{
	server.send(200, "text/plain", "OK");
	servo1.write(130);
}

void	setColor(void)
{
	redVal = 255;
	greenVal = 80;
	blueVal = 0;
}

void	setColRed(void)
{
	redVal = 255;
	greenVal = 0;
	blueVal = 0;
}

void	setBrightness(void)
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

void	handlePower(void)
{
	if (!powerState)
	{
		//brightness = 128;
		powerState = 1;
	}
	else
	{
		brightness = 0;
		powerState = 0;
	}
	strip.setBrightness(brightness);
	strip.show();
}

void	handleReset(void)
{
	ESP.restart();
}

void	startAnimation(void)
{
	int	i;

	i = 0;
	strip.show();
	setColor();
	while (i <= PIX_NUM)
	{
		strip.setPixelColor(i, strip.Color(greenVal, redVal, blueVal));
		delay(10);
		strip.show();
		i++;
	}
}

WiFiClient			espClient;
PubSubClient		client(espClient);

void	mqttSendString(const char *topic, const String &value)
{
	client.publish(topic, value.c_str());
}

void	mqttDiscovery(const char *unique_id, const char *name,
		const char *state_topic)
{
	String	topic;
	String	payload;

	topic = "homeassistant/sensor/";
	topic += unique_id;
	topic += "/config";
	payload = "{";
	payload += "\"name\":\"" + String(name) + "\",";
	payload += "\"state_topic\":\"" + String(state_topic) + "\",";
	payload += "\"unique_id\":\"" + String(unique_id) + "\",";
	payload += "\"device\":{";
	payload += "\"identifiers\":[\"the_strip_device\"],";
	payload += "\"name\":\"The Strip\",";
	payload += "\"model\":\"Strip Mk1\",";
	payload += "\"manufacturer\":\"BeWare\"";
	payload += "}}";
	client.publish(topic.c_str(), payload.c_str(), true); // retain = true
}

void	topLedAnnimation()
{
	int i = 0;

	setColor();
	strip.clear();
	strip.show();
	delay(1000);
	while (i < (PIX_NUM / 2))
	{
		strip.setPixelColor(i, greenVal, redVal, blueVal);
		i++;
	}
	strip.show();
}

void botAnim()
{
	strip.clear();
	strip.show();
	delay(1000);
	strip.fill(strip.Color(greenVal, redVal, blueVal), PIX_NUM/2, PIX_NUM);
	strip.show();
}

void turnOn()
{
	strip.clear();
	strip.show();
	delay(1000);
	strip.fill(strip.Color(greenVal, redVal, blueVal), 0, PIX_NUM);
	strip.show();
}

void turnOff()
{
	strip.clear();
	strip.show();
}

float ind = 0.1;

void setHalfBright()
{
	strip.clear();
	strip.show();
	delay(1000);
	strip.fill(strip.Color(greenVal * ind, redVal * ind, blueVal * ind), 0, PIX_NUM);
	strip.show();
}

void	setup(void)
{
	int	i;

	Serial.begin(9600);
	while (!Serial)
		;
	strip.begin();
	startAnimation();
	Serial.println("");
	Serial.println("   _________ __________ _________  _______  _________ __________           ");
	Serial.println("   |     o   )   /_____//   \\ /   \\/   O   \\|    _o___) /_____/          ");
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
	server.on("/topAnim", topLedAnnimation);
	server.on("/botAnim", botAnim);
	server.on("/turnOn", turnOn);
	server.on("/turnOff", turnOff);
	server.on("/halfBright", setHalfBright);
	Serial.println("Starting the server");
	server.begin();
	servo3.attach(SERVO3_PIN);
	ArduinoOTA.begin();
	Serial.println("System Operational");
	client.setServer("192.168.1.111", 1885);
	i = 0;
	while (!client.connected())
	{
		Serial.print("MQTT state: ");
		if (client.connect("theStrip"))
			Serial.println("OK");
		else
		{
			Serial.print("FAILED, state=");
			Serial.println(client.state());
			delay(1000);
		}
	}
	mqttDiscovery("test_strip", "Strip", "maison/test");
	// strip.setBrightness(32);
	// strip.show();
	// delay(3000);

	// strip.setBrightness(64);
	// strip.show();
	// delay(3000);

	// strip.setBrightness(128);
	// strip.show();
	// delay(3000);

	// strip.setBrightness(255);
	// strip.show();
	// delay(3000);
}

void	loop(void)
{
	int	i;

	mqttSendString("maison/test", "icule42");
	client.loop();
	ArduinoOTA.handle();   // attend des maj OTA
	server.handleClient(); //attend des signaux du server (control servo)
	setColor();
	i = 0;
	//strip.fill(strip.Color(greenVal, redVal, blueVal), 0, PIX_NUM);
	//strip.show();
	delay(10);
}
