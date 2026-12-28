/*
 * Loco-CAN
 * @author: Thomas H Winkler
 * @copyright: 2018-2025
 */

#include <Arduino.h>
#include "config.h"
#include "LocoCANcore.h"

LocoCANcore core;

void setup() {

	Serial.begin(115200);

	#ifdef DEBUG

		Serial.println("***********************");
		Serial.println("* Welcome to Loco-Can *");
		Serial.println("* The Bus  for Trains *");
		Serial.println("***********************");
		Serial.println();
		Serial.print("MODULE: ");
		Serial.print(MODULE);
		Serial.println();
	#endif

	core.identify();
	core.begin();
}

void loop() {
	core.update();
}
