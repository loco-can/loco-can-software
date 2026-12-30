import unittest

from scripts.pio_firmware_name import firmware_config


class FirmwareNameTest(unittest.TestCase):
    def test_independent_versions(self):
        for board, code in [("2.1", 0x020100), ("2.2", 0x020200)]:
            name, defines = firmware_config("-D MODULE=VEHICLE_MODULE", board, "3.4.2")
            self.assertEqual(name, "vehicle_hw" + board.replace(".", "_") + "_v3_4_2")
            self.assertEqual(dict(defines), {
                "VEHICLE_HARDWARE_VERSION": code,
                "VEHICLE_SOFTWARE_VERSION": 0x030402,
            })

    def test_reject_invalid_components(self):
        for board, software in [("2.10", "1.0.0"), ("25.6", "1.0.0"),
                                ("2.1", "3.4"), ("2.1", "3.4.256")]:
            with self.assertRaises(ValueError):
                firmware_config("-D MODULE=SWITCH_MODULE", board, software)
