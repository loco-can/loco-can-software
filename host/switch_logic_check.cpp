/*
 * Host checks for switch output functions and CAN settings.
 */

#include "can_protocol.h"
#include "module/switch/current.h"
#include "module/switch/function.h"
#include "module/switch/params.h"

#include <stdio.h>
#include <string.h>

static int g_fails = 0;

static void expect_u8(const char *name, uint8_t got, uint8_t want) {
	if (got != want) {
		fprintf(stderr, "FAIL %s: %u, want %u\n", name, got, want);
		g_fails++;
	}
}

static void expect_u16(const char *name, uint16_t got, uint16_t want) {
	if (got != want) {
		fprintf(stderr, "FAIL %s: %u, want %u\n", name, got, want);
		g_fails++;
	}
}

static void expect_true(const char *name, bool got) {
	if (!got) {
		fprintf(stderr, "FAIL %s\n", name);
		g_fails++;
	}
}

static CAN_MESSAGE frame(uint32_t id, uint8_t data0) {
	CAN_MESSAGE message;
	memset(&message, 0, sizeof(message));
	message.id = id;
	message.uuid = 0x99;
	message.size = 1;
	message.data[0] = data0;
	return message;
}

static uint8_t light_bits(void) {
	return (uint8_t)((1 << LIGHT_LOW) | (1 << LIGHT_BACK));
}

int switch_logic_check(void) {

	expect_u8("default count", SWITCH_OUTPUT_COUNT, 6);
	expect_u8("low front message", switch_map_message(SWITCH_FUNC_LIGHT_LOW_FRONT), SWITCH_MSG_LIGHT);
	expect_u8("low front bit", switch_map_bit(SWITCH_FUNC_LIGHT_LOW_FRONT), LIGHT_LOW);
	expect_u8("low front dir", switch_map_dir(SWITCH_FUNC_LIGHT_LOW_FRONT), SWITCH_DIR_FORWARD);
	expect_u8("low back dir", switch_map_dir(SWITCH_FUNC_LIGHT_LOW_BACK), SWITCH_DIR_REVERSE);
	expect_u8("tail front bit", switch_map_bit(SWITCH_FUNC_LIGHT_BACK_FRONT), LIGHT_BACK);
	expect_u8("tail front dir", switch_map_dir(SWITCH_FUNC_LIGHT_BACK_FRONT), SWITCH_DIR_REVERSE);
	expect_u8("tail back dir", switch_map_dir(SWITCH_FUNC_LIGHT_BACK_BACK), SWITCH_DIR_FORWARD);
	expect_u8("horn low message", switch_map_message(SWITCH_FUNC_HORN_LOW), SWITCH_MSG_SIGNAL);
	expect_u8("horn low bit", switch_map_bit(SWITCH_FUNC_HORN_LOW), SIGNAL_LOW);
	expect_u8("horn low dir", switch_map_dir(SWITCH_FUNC_HORN_LOW), SWITCH_DIR_ANY);
	expect_u8("horn high bit", switch_map_bit(SWITCH_FUNC_HORN_HIGH), SIGNAL_HIGH);
	expect_true("default maps valid", switch_map_valid(SWITCH_FUNC_LIGHT_LOW_FRONT) && switch_map_valid(SWITCH_FUNC_HORN_HIGH));
	expect_true("dir 3 is rejected", !switch_map_valid((uint8_t)(3 << SWITCH_MAP_DIR_SHIFT)));

	SWITCH_PARAMS params;
	switch_params_defaults(params, LOCO_VERSION(2, 1, 0));
	expect_u8("version", params.bytes[SWITCH_PARAM_VERSION], 21);
	expect_u8("out1", switch_params_map(params, 0), SWITCH_FUNC_LIGHT_LOW_FRONT);
	expect_u8("out2", switch_params_map(params, 1), SWITCH_FUNC_LIGHT_LOW_BACK);
	expect_u8("out3", switch_params_map(params, 2), SWITCH_FUNC_LIGHT_BACK_FRONT);
	expect_u8("out4", switch_params_map(params, 3), SWITCH_FUNC_LIGHT_BACK_BACK);
	expect_u8("out5", switch_params_map(params, 4), SWITCH_FUNC_HORN_LOW);
	expect_u8("out6", switch_params_map(params, 5), SWITCH_FUNC_HORN_HIGH);
	expect_u16("default max current", switch_params_max_current(params), SWITCH_CURRENT_MAX_DEFAULT_MA);
	expect_true("default name", params.name[0] == 'S' && params.name[5] == 'H' && params.name[6] == 0);

	expect_u16("adc zero", switch_current_from_adc(0, 1024, 30000), 0);
	expect_u16("adc full", switch_current_from_adc(1023, 1024, 30000), 30000);
	expect_true("at limit stays on", !switch_current_over(20000, 20000));
	expect_true("above limit trips", switch_current_over(20001, 20000));

	uint8_t packed[SWITCH_CURRENT_FRAME];
	switch_current_pack(10000, 30000, packed);
	expect_u8("current low", packed[0], 0x10);
	expect_u8("current high", packed[1], 0x27);
	expect_u8("scale low", packed[2], 0x30);
	expect_u8("scale high", packed[3], 0x75);
	expect_u16("unpack current", switch_current_unpack(packed), 10000);
	expect_u16("current id", (uint16_t)SWITCH_CURRENT_ID, (uint16_t)CAN_ID_MODULE_CURRENT);

	SWITCH_BUS bus;
	switch_bus_clear(bus);
	expect_u8("idle outputs", switch_output_mask(&params.bytes[SWITCH_PARAM_MAP], SWITCH_OUTPUT_COUNT, bus), 0);

	switch_bus_apply(bus, frame(CAN_ID_LIGHT, light_bits()));
	expect_u8("forward lamps", switch_output_mask(&params.bytes[SWITCH_PARAM_MAP], SWITCH_OUTPUT_COUNT, bus), 0x09);

	switch_bus_apply(bus, frame(CAN_ID_DRIVE, (uint8_t)(1 << CONTROL_DIR_FLAG)));
	expect_u8("reverse lamps", switch_output_mask(&params.bytes[SWITCH_PARAM_MAP], SWITCH_OUTPUT_COUNT, bus), 0x06);
	expect_true("reverse flag", !bus.forward);

	switch_bus_apply(bus, frame(CAN_ID_DRIVE, (uint8_t)(1 << CONTROL_MAINS_FLAG)));
	expect_true("forward again", bus.forward);
	expect_u8("forward after drive", switch_output_mask(&params.bytes[SWITCH_PARAM_MAP], SWITCH_OUTPUT_COUNT, bus), 0x09);

	switch_bus_apply(bus, frame(CAN_ID_SIGNAL, (uint8_t)((1 << SIGNAL_LOW) | (1 << SIGNAL_HIGH))));
	expect_u8("lamps and horns", switch_output_mask(&params.bytes[SWITCH_PARAM_MAP], SWITCH_OUTPUT_COUNT, bus), 0x39);

	switch_bus_apply(bus, frame(CAN_ID_EMERGENCY, 0));
	expect_u8("emergency off", switch_output_mask(&params.bytes[SWITCH_PARAM_MAP], SWITCH_OUTPUT_COUNT, bus), 0);

	uint8_t mains = switch_map_make(SWITCH_MSG_DRIVE, CONTROL_MAINS_FLAG, SWITCH_DIR_ANY);
	params.bytes[SWITCH_PARAM_MAP] = mains;
	switch_bus_apply(bus, frame(CAN_ID_DRIVE, (uint8_t)(1 << CONTROL_MAINS_FLAG)));
	expect_true("mains bit", switch_output_level(mains, bus));
	expect_true("output 0 follows mains", (switch_output_mask(&params.bytes[SWITCH_PARAM_MAP], SWITCH_OUTPUT_COUNT, bus) & 0x01) != 0);

	CAN_MESSAGE request;
	memset(&request, 0, sizeof(request));
	request.id = CAN_ID_REQUEST;
	request.uuid = 1;
	request.size = 1;
	request.data[0] = 0xFF;
	SWITCH_PARAM_RESULT info = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_u8("info packets", info.reply_count, 2);
	expect_u8("info max", info.reply[0].data[0], (uint8_t)(SWITCH_PARAM_BYTES - 1));
	expect_u8("info hardware", info.reply[0].data[7], 21);
	expect_u8("info major", info.reply[0].data[3], 3);
	expect_u8("info minor", info.reply[0].data[4], 4);
	expect_u8("info patch", info.reply[0].data[5], 2);
	expect_u8("info type", info.reply[0].data[6], SWITCH_TYPE_ID);
	expect_u8("info name 0", info.reply[1].data[1], 'S');

	request.size = 4;
	request.data[0] = 0x12;
	request.data[1] = 0x34;
	request.data[2] = SWITCH_PARAM_MAP;
	request.data[3] = SWITCH_OUTPUT_COUNT;
	SWITCH_PARAM_RESULT value = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_u8("value size", value.reply[0].size, SWITCH_OUTPUT_COUNT);
	expect_u8("value id", (uint8_t)(value.reply[0].id & 0x7F), SWITCH_PARAM_MAP);
	expect_u8("stored mains still there", value.reply[0].data[0], mains);

	request.id = (uint32_t)(CAN_ID_SETUP | SWITCH_PARAM_MAP);
	request.size = 3;
	request.data[0] = 0x00;
	request.data[1] = 0x01;
	request.data[2] = SWITCH_FUNC_HORN_HIGH;
	SWITCH_PARAM_RESULT rejected = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_true("foreign uuid ignored", !rejected.changed);
	expect_u8("map unchanged", switch_params_map(params, 0), mains);

	request.data[0] = 0x12;
	request.data[1] = 0x34;
	request.data[2] = (uint8_t)(7 << SWITCH_MAP_DIR_SHIFT);
	SWITCH_PARAM_RESULT invalid = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_true("invalid map ignored", !invalid.changed);
	expect_u8("invalid did not store", switch_params_map(params, 0), mains);

	request.data[2] = SWITCH_FUNC_HORN_HIGH;
	SWITCH_PARAM_RESULT written = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_true("own uuid stored", written.changed);
	expect_u8("output 0 is horn high", switch_params_map(params, 0), SWITCH_FUNC_HORN_HIGH);
	expect_u8("version stays", params.bytes[SWITCH_PARAM_VERSION], 21);

	switch_bus_clear(bus);
	switch_bus_apply(bus, frame(CAN_ID_SIGNAL, (uint8_t)(1 << SIGNAL_HIGH)));
	expect_true("remapped horn", switch_output_level(switch_params_map(params, 0), bus));
	expect_true("low horn still separate", !switch_output_level(switch_params_map(params, 4), bus));

	request.id = CAN_ID_SETUP;
	request.size = 8;
	request.data[2] = 0;
	request.data[3] = 'L';
	request.data[4] = 'A';
	request.data[5] = 'M';
	request.data[6] = 'P';
	request.data[7] = 0;
	SWITCH_PARAM_RESULT named = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_true("name stored", named.changed && params.name[0] == 'L' && params.name[3] == 'P' && params.name[4] == 0);

	request.size = 8;
	request.data[2] = 0;
	request.data[3] = 'A';
	request.data[4] = 'B';
	request.data[5] = 'C';
	request.data[6] = 'D';
	request.data[7] = 'E';
	switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	request.data[2] = 1;
	request.data[3] = 'F';
	request.data[4] = 'G';
	request.data[5] = 'H';
	request.data[6] = 'I';
	request.data[7] = 'J';
	SWITCH_PARAM_RESULT named2 = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_true(
		"name chunk 2 stored",
		named2.changed && params.name[0] == 'A' && params.name[5] == 'F' && params.name[9] == 'J' && params.name[10] == 0
	);

	request.id = CAN_ID_REQUEST;
	request.size = 2;
	request.data[0] = 0x12;
	request.data[1] = 0x34;
	SWITCH_PARAM_RESULT long_name = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_u8("long name packets", long_name.reply_count, 3);
	expect_u8("long name pack0", long_name.reply[1].data[0], 0x31);
	expect_u8("long name char0", long_name.reply[1].data[1], 'A');
	expect_u8("long name char6", long_name.reply[1].data[7], 'G');
	expect_u8("long name pack1", long_name.reply[2].data[0], 0x32);
	expect_u8("long name char7", long_name.reply[2].data[1], 'H');

	request.id = (uint32_t)(CAN_ID_SETUP | SWITCH_PARAM_MAX_CURRENT);
	request.size = 4;
	request.data[0] = 0x12;
	request.data[1] = 0x34;
	request.data[2] = 0x88;
	request.data[3] = 0x13;
	SWITCH_PARAM_RESULT limit = switch_params_on_can(params, request, 0x1234, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_true("max current stored", limit.changed);
	expect_u16("max current value", switch_params_max_current(params), 5000);
	expect_u8("map survives limit write", switch_params_map(params, 0), SWITCH_FUNC_HORN_HIGH);

	expect_u8("ui low beam fwd", SWITCH_FUNC_LIGHT_LOW_FRONT, 41);
	expect_u8("ui low beam rev", SWITCH_FUNC_LIGHT_LOW_BACK, 73);
	expect_u8("ui high beam fwd", SWITCH_FUNC_LIGHT_HIGH_FRONT, 42);
	expect_u8("ui horn low", SWITCH_FUNC_HORN_LOW, 17);

	switch_params_defaults(params, LOCO_VERSION(2, 1, 0));
	CAN_MESSAGE set;
	memset(&set, 0, sizeof(set));
	set.id = (uint32_t)(CAN_ID_SETUP + 1);
	set.uuid = 0xf001;
	set.size = 3;
	set.data[0] = 0x11;
	set.data[1] = 0xe8;
	set.data[2] = 41;
	SWITCH_PARAM_RESULT ui_miss = switch_params_on_can(
		params,
		set,
		0x4b02,
		LOCO_VERSION(2, 1, 0),
		LOCO_VERSION(3, 4, 2),
		SWITCH_TYPE_ID
	);
	expect_true("programmer uuid miss ignored", !ui_miss.changed);
	expect_u8("default out1 kept", switch_params_map(params, 0), SWITCH_FUNC_LIGHT_LOW_FRONT);

	SWITCH_PARAM_RESULT ui_hit = switch_params_on_can(
		params,
		set,
		0x11e8,
		LOCO_VERSION(2, 1, 0),
		LOCO_VERSION(3, 4, 2),
		SWITCH_TYPE_ID
	);
	expect_true("programmer set stored", ui_hit.changed);
	expect_u8("out1 from ui", switch_params_map(params, 0), 41);

	set.data[2] = 73;
	(void)switch_params_on_can(params, set, 0x11e8, LOCO_VERSION(2, 1, 0), LOCO_VERSION(3, 4, 2), SWITCH_TYPE_ID);
	expect_u8("out1 ui reverse", switch_params_map(params, 0), 73);

	CAN_MESSAGE get;
	memset(&get, 0, sizeof(get));
	get.id = CAN_ID_REQUEST;
	get.uuid = 0xf001;
	get.size = 4;
	get.data[0] = 0x11;
	get.data[1] = 0xe8;
	get.data[2] = 1;
	get.data[3] = 1;
	SWITCH_PARAM_RESULT got = switch_params_on_can(
		params,
		get,
		0x11e8,
		LOCO_VERSION(2, 1, 0),
		LOCO_VERSION(3, 4, 2),
		SWITCH_TYPE_ID
	);
	expect_u8("get reply id", (uint8_t)(got.reply[0].id & 0x7F), 1);
	expect_u8("get reply size", got.reply[0].size, 1);
	expect_u8("get reply value", got.reply[0].data[0], 73);

	if (g_fails == 0) {
		printf("switch function and settings check ok\n");
	}
	return g_fails ? 1 : 0;
}
