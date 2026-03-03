# The Strip Makefile

build:
	platformio run -e esp32dev

push:
	platformio run -e esp32dev --target upload

ota:
	@echo "Uploading via OTA to ESP32-Clock.local..."
	platformio run -e esp32dev_ota --target upload

help:
	@echo "Makefile of The Strip"
	@echo ""
	@echo "Availlable commands :"
	@echo "build : Build the current code into it's binary"
	@echo "push  : Push the binary to the MCU using the serial"
	@echo "ota   : Push the binary to the MCU using OTA"
	@echo ""
	@echo "The Strip v1		---		BeWare"
	@echo "Project made by Basile Ecolivet"