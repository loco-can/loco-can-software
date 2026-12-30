/*
 * Loco-CAN
 * 
 * @author: Thomas H Winkler
 * @copyright: 2018-2025
 * @lizence: GG0
 *
 * Version 3.x
 *
 */


#include "config.h"

#include "can_protocol.h"
#include "core/setup/setup_mode.h"
#include "LocoCANcore.h"

LOCO_SETUP_SESSION loco_setup;


CAN_COM can;
CAN_MESSAGE can_message;


void LocoCANcore::begin(void) {

	#ifdef DEBUG
		Serial.println("*******************");
		Serial.println("* starting core");
	#endif

	/*
	 * AVR: CAN_SS (MCP2515 chip select) and optional CAN_INT.
	 * ESP32: CAN_RX / CAN_TX are the TWAI data pins.
	 * CAN_BUS_SPEED is set in can_protocol.h.
	 */
	#ifdef MODULE_ARCH_ESP32
		#if defined(CONFIG_IDF_TARGET_ESP32)
			#if (CAN_RX >= 6 && CAN_RX <= 11) || (CAN_TX >= 6 && CAN_TX <= 11)
				#error "ESP32-WROOM GPIO 6-11 are wired to flash; TWAI on those pins resets the chip"
			#endif
			#if defined(CAN_TX) && (CAN_TX) >= 0 && (CAN_TX) <= 39 && (CAN_TX) >= 34
				#error "ESP32 GPIO 34-39 are input-only; CAN_TX needs an output pin (RX on 34-39 is fine)"
			#endif
		#endif
		can.setPorts(CAN_RX, CAN_TX);
	#else
		#ifndef CAN_SS
			#error "CAN_SS must be defined in the module config (MCP2515 chip select)"
		#endif
		#ifdef CAN_INT
			can.setPorts(CAN_SS, CAN_INT);
		#else
			can.setPorts(CAN_SS);
		#endif
	#endif
	can.set_alive(CAN_ALIVE_TIMEOUT);
	can.begin(CAN_BUS_SPEED, CAN_STATUS_LED); // start with one CAN LED


	/* ********************************************************
	 * start module
	 ******************************************************* */
	#ifdef DEBUG
		Serial.println("*******************");
		Serial.println("starting functions");
	#endif

	// =========================
	// start module
	_module.begin();

	loco_setup_clear(loco_setup);
	_module_heartbeat.begin(MODULE_HEARTBEAT_TIMEOUT);
	#ifndef PROGRAMMER_HARDWARE_VERSION
		_send_module_heartbeat();
	#endif

	#ifdef DEBUG
		Serial.println();
		Serial.println("*****************************");
		Serial.println("Loco-CAN started successfully");
		Serial.println("*****************************");
	#endif

	identify();
	/* ***************************************************** */
}


static void loco_setup_dispatch(CAN_MESSAGE &message) {

	const uint32_t now = millis();
	const uint8_t first = message.size > 0 ? message.data[0] : 0;
	const uint8_t ev = loco_setup_on_frame(
		loco_setup,
		message.id,
		message.size,
		first,
		now
	);

#ifndef PROGRAMMER_HARDWARE_VERSION
	if (ev == LOCO_SETUP_EV_ENTER || ev == LOCO_SETUP_EV_REFUSE || ev == LOCO_SETUP_EV_LEAVE) {
		CAN_MESSAGE ack;
		const uint8_t op = (ev == LOCO_SETUP_EV_LEAVE)
			? CAN_SETUP_MODE_LEAVE
			: CAN_SETUP_MODE_ENTER;
		const uint8_t status = (ev == LOCO_SETUP_EV_REFUSE)
			? CAN_SETUP_MODE_BUSY
			: CAN_SETUP_MODE_OK;
		loco_setup_make_ack(
			ack,
			(uint16_t)can.uuid(),
			op,
			(uint8_t)LOCO_MODULE_TYPE,
			LOCO_SOFTWARE_VERSION,
			LOCO_HARDWARE_VERSION,
			status
		);
		can.send(ack);
	}

	if (loco_setup_expired(loco_setup, now)) {
		loco_setup.active = false;
	}
#else
	(void)ev;
#endif
}


void LocoCANcore::update(void) {

	_serial_poll();

	if (loco_setup_expired(loco_setup, millis())) {
		loco_setup.active = false;
	}

	#ifndef PROGRAMMER_HARDWARE_VERSION
		if (!loco_setup.active && _module_heartbeat.update()) {
			_send_module_heartbeat();
		}
	#endif

	uint8_t n = 0;

	/*
	 * Drain a bounded number of frames so a busy bus cannot starve the
	 * module heartbeat. fetch() keeps DLC-0 heartbeats, which read()
	 * would filter. With a quiet bus the module still runs once.
	 */
	while (n < 24 && can.fetch(can_message)) {
		n++;
		loco_setup_dispatch(can_message);
#ifndef PROGRAMMER_HARDWARE_VERSION
		if (loco_setup.active) {
			const bool empty = can_message.id == 0 && can_message.uuid == 0 && can_message.size == 0;
			if (!empty && !loco_setup_is_range(can_message.id)) {
				continue;
			}
		}
#endif
		_module.update(can_message);
	}

	/*
	 * Always tick once without a frame so HTTP/OLED keep running
	 * even when the CAN mailbox stayed busy.
	 */
	can_message.id = 0;
	can_message.uuid = 0;
	can_message.size = 0;
	_module.update(can_message);

}


void LocoCANcore::_send_module_heartbeat(void) {

	#ifndef LOCO_MODULE_TYPE
		#error "LOCO_MODULE_TYPE must be defined by the selected module"
	#endif

	CAN_MESSAGE heartbeat;
	heartbeat.id = CAN_ID_MODULE_HEARTBEAT;
	heartbeat.uuid = 0;
	heartbeat.size = 6;
	heartbeat.data[4] = LOCO_VERSION_MAJOR(LOCO_HARDWARE_VERSION);
	heartbeat.data[5] = LOCO_VERSION_MINOR(LOCO_HARDWARE_VERSION);
	heartbeat.data[0] = (uint8_t)LOCO_MODULE_TYPE;
	heartbeat.data[1] = (uint8_t)LOCO_VERSION_MAJOR(LOCO_SOFTWARE_VERSION);
	heartbeat.data[2] = (uint8_t)LOCO_VERSION_MINOR(LOCO_SOFTWARE_VERSION);
	heartbeat.data[3] = (uint8_t)LOCO_VERSION_PATCH(LOCO_SOFTWARE_VERSION);

	/* #ifdef DEBUG
		Serial.print("> module heartbeat type 0x");
		Serial.print((uint8_t)LOCO_MODULE_TYPE, HEX);
		Serial.print(" ver ");
		Serial.print((uint8_t)LOCO_VERSION_MAJOR(LOCO_SOFTWARE_VERSION));
		Serial.print(".");
		Serial.print((uint8_t)LOCO_VERSION_MINOR(LOCO_SOFTWARE_VERSION));
		Serial.print(".");
		Serial.print((uint8_t)LOCO_VERSION_PATCH(LOCO_SOFTWARE_VERSION));
		Serial.println(can.send(heartbeat) ? " ok" : " fail");
	#else */
		can.send(heartbeat);
	/* #endif */
}


void LocoCANcore::_serial_poll(void) {

	while (Serial.available() > 0) {
		const int c = Serial.read();
		if (c == '?' || c == 'I' || c == 'i') {
			identify();
		}
	}
}


void LocoCANcore::identify(void) {

	#ifndef LOCO_MODULE_TYPE
		#error "LOCO_MODULE_TYPE must be defined by the selected module"
	#endif
	#ifndef LOCO_MODULE_NAME
		#error "LOCO_MODULE_NAME must be defined by the selected module"
	#endif
	#ifndef LOCO_SOFTWARE_VERSION
		#error "LOCO_SOFTWARE_VERSION must be defined by the selected module"
	#endif

	Serial.print(F("LOCO type="));
	Serial.print(LOCO_MODULE_NAME);
	Serial.print(F(" ver="));
	Serial.print((unsigned)LOCO_VERSION_MAJOR(LOCO_SOFTWARE_VERSION));
	Serial.print('.');
	Serial.print((unsigned)LOCO_VERSION_MINOR(LOCO_SOFTWARE_VERSION));
	Serial.print('.');
	Serial.print((unsigned)LOCO_VERSION_PATCH(LOCO_SOFTWARE_VERSION));
	Serial.print(F(" id=0x"));
	if ((uint8_t)LOCO_MODULE_TYPE < 0x10) {
		Serial.print('0');
	}
	Serial.print((uint8_t)LOCO_MODULE_TYPE, HEX);
	Serial.print(F(" can="));
	Serial.print(can.alive() ? '1' : '0');
	Serial.print(F(" hw="));
	Serial.print((unsigned)LOCO_VERSION_MAJOR(LOCO_HARDWARE_VERSION));
	Serial.print('.');
	Serial.println((unsigned)LOCO_VERSION_MINOR(LOCO_HARDWARE_VERSION));
	Serial.flush();
}