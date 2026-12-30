#pragma once

#include "../../can_protocol.h"
#include "../../core/can/can_message.h"

struct ModuleVersions {
	uint8_t type;
	uint8_t hardware_major;
	uint8_t hardware_minor;
	uint8_t software_major;
	uint8_t software_minor;
	uint8_t software_patch;
};

// Legacy modules used the first two firmware components as board revision.
inline bool decode_module_versions(const CAN_MESSAGE &frame, ModuleVersions &out) {
	const uint8_t *d = frame.data;
	uint8_t offset;
	if (frame.id == CAN_ID_MODULE_HEARTBEAT && (frame.size == 4 || frame.size == 6)) {
		out.type = d[0];
		offset = 1;
	} else if (frame.id == CAN_ID_SETUP_MODE && (frame.size == 6 || frame.size == 8)) {
		out.type = d[1];
		offset = 3;
	} else if (frame.id == CAN_ID_REPLY && (frame.size == 7 || frame.size == 8)
			&& d[1] >= 0x20 && (d[1] & 0x0F) == 0 && d[2] == 0) {
		out.type = d[6];
		offset = 3;
	} else {
		return false;
	}
	out.software_major = d[offset];
	out.software_minor = d[offset + 1];
	out.software_patch = d[offset + 2];
	if (frame.id == CAN_ID_REPLY && frame.size == 8) {
		out.hardware_major = d[7] / 10;
		out.hardware_minor = d[7] % 10;
	} else if (frame.id != CAN_ID_REPLY && frame.size == offset + 5) {
		out.hardware_major = d[offset + 3];
		out.hardware_minor = d[offset + 4];
	} else {
		out.hardware_major = out.software_major;
		out.hardware_minor = out.software_minor;
	}
	return true;
}
