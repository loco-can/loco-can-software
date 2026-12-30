/*
 * Loco-CAN programmer function
 *
 * @author: Thomas H Winkler
 * @copyright: 2018-2026
 * @lizence: GG0
 *
 * FUNCTIONALITY
 *   Analyse the CAN bus: fold frames with the same ID and UUID, translate
 *   the group identifier to a plain-text name and show payload fields as
 *   integers or boolean switches.
 *
 *   Setup: enter bus setup mode (blocked while a controller drive
 *   heartbeat is present), collect module ACKs, then read and write
 *   EEPROM parameters with 0x7nn frames.
 *
 *   Local UI is a colour OLED plus rotary encoder. The same functions are
 *   exposed by the ESP32 WiFi access point webservice.
 */

#pragma once

#ifndef MODULE_PROGRAMMER_H
#define MODULE_PROGRAMMER_H

#include "../../config.h"
#include "../../core/can/can_com.h"
#include "../../can_protocol.h"
#include "../../core/button/intelliButton.h"
#include "../../core/timeout/intellitimeout.h"

#ifdef MODULE_ARCH_ESP32
	#include <WiFi.h>
	#include <WebServer.h>
	#include <DNSServer.h>
	#include <LittleFS.h>
	class ProgrammerCatchAll;
#endif

#if defined(PROGRAMMER_HARDWARE_VERSION)
	#define LOCO_MODULE_TYPE MODULE_TYPE
	#define LOCO_HARDWARE_VERSION PROGRAMMER_HARDWARE_VERSION
	#define LOCO_SOFTWARE_VERSION PROGRAMMER_SOFTWARE_VERSION
	#define LOCO_MODULE_NAME "programmer"
#endif

extern CAN_COM can;

#define PROGRAMMER_MODE_ANALYSE 0
#define PROGRAMMER_MODE_SETUP 1
#define PROGRAMMER_WEB_FRAMES 128

struct PROGRAMMER_GROUP {
	uint16_t id;
	uint16_t uuid;
	uint16_t count;
	uint32_t last_ms;
	CAN_MESSAGE last;
	bool used;
};

#include "versions.h"

struct PROGRAMMER_NODE {
	uint16_t uuid;
	ModuleVersions versions;
	char name[16];
	uint8_t max_settings;
	bool used;
};

struct PROGRAMMER_WEB_FRAME {
	uint32_t seq;
	uint32_t t;
	uint32_t id;
	uint16_t uuid;
	uint8_t size;
	uint8_t tx;
	uint8_t data[8];
};

class MODULE_PROGRAMMER {

	public:
		void begin(void);
		void update(CAN_MESSAGE message);

	private:
		uint8_t _mode;
		int16_t _cursor;
		PROGRAMMER_GROUP _groups[PROGRAMMER_GROUP_MAX];
		PROGRAMMER_NODE _nodes[16];
		INTELLIBUTTON _encoder_btn;
		INTELLITIMEOUT _oled_time;
		INTELLITIMEOUT _ping_time;
		INTELLITIMEOUT _setup_keep;
		bool _setup_bus;

#ifdef MODULE_ARCH_ESP32
		friend class ProgrammerCatchAll;
		WebServer _http{PROGRAMMER_HTTP_PORT};
		DNSServer _dns;
		bool _fs_ok;
		bool _fs_ui;
		uint32_t _web_seq;
		uint8_t _web_head;
		uint8_t _web_count;
		PROGRAMMER_WEB_FRAME _web_log[PROGRAMMER_WEB_FRAMES];
#endif

		void _ingest(CAN_MESSAGE message);
		void _poll_encoder(void);
		void _draw_oled(void);
		void _start_ap(void);
		void _ping(void);
		bool _controller_present(void);
		bool _enter_bus_setup(void);
		void _leave_bus_setup(void);
		uint16_t _own_uuid(void);
		int8_t _find_group(uint16_t id, uint16_t uuid);

#ifdef MODULE_ARCH_ESP32
		void _web_poll(void);
		void _web_push(const CAN_MESSAGE &message, bool tx);
		void _http_status(void);
		void _http_frames(void);
		void _http_tx(void);
		void _http_static(void);
		bool _http_send_file(const String &uri);
#endif
};

#endif
