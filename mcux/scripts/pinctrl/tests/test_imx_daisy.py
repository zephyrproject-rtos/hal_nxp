# SPDX-FileCopyrightText: Copyright 2026 NXP
# SPDX-License-Identifier: Apache-2.0

"""Test select-input candidates across IOMUXC instances."""

import sys
import tempfile
import unittest
import xml.etree.ElementTree as ET
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from imx.imx_cfg_utils import NXPSdkUtil, Peripheral


class DaisyMapTest(unittest.TestCase):
    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory()
        self.addCleanup(self.temporary.cleanup)
        self.util = NXPSdkUtil.__new__(NXPSdkUtil)
        self.util._peripheral_map = {}

    def add_peripheral(self, name, base, pad, candidate, alt):
        registers = Path(self.temporary.name) / f"{name}.xml"
        registers.write_text(
            '<peripheral>'
            f'<register name="SW_MUX_CTL_PAD_{pad}" offset="0" width="32"/>'
            '<register name="SELECT_INPUT" offset="256" width="32">'
            '<bit_field name="DAISY" offset="0" width="1">'
            '<bit_field_value name="PAD" value="0b1" '
            f'description="Selecting Pad: {candidate} for Mode: ALT{alt}"/>'
            '</bit_field></register></peripheral>'
        )
        peripheral = ET.fromstring(
            f'<peripheral name="{name}" full_name="{name}" size="512">'
            f'<base_address addr="{base}"/></peripheral>'
        )
        self.util._peripheral_map[name] = Peripheral(peripheral, registers)

    def test_aon_and_main_cross_instance_candidates(self):
        self.add_peripheral("IOMUXC", 0x42A10000, "GPIO_AD_00", "GPIO_AON_00", 3)
        self.add_peripheral("IOMUXC_AON", 0x443C0000, "GPIO_AON_00", "GPIO_AD_00", 2)

        maps = self.util.build_daisy_maps()

        self.assertEqual(maps["unparsed"], [])
        self.assertEqual(maps["forward"][(0x443C0000, 3)].reg, 0x42A10100)
        self.assertEqual(maps["reverse"][(0x42A10100, 1)].mux_reg, 0x443C0000)
        self.assertEqual(maps["forward"][(0x42A10000, 2)].reg, 0x443C0100)
        self.assertEqual(maps["reverse"][(0x443C0100, 1)].mux_reg, 0x42A10000)

    def test_existing_single_and_domain_instances(self):
        for name in ["IOMUXC", "MAIN__IOMUXC", "WAKE__IOMUXC"]:
            with self.subTest(instance=name):
                self.util._peripheral_map = {}
                self.add_peripheral(name, 0x40000000, "GPIO_AD_00", "GPIO_AD_00", 2)
                maps = self.util.build_daisy_maps()
                self.assertEqual(maps["unparsed"], [])
                self.assertEqual(maps["forward"][(0x40000000, 2)].reg, 0x40000100)
                self.assertEqual(maps["reverse"][(0x40000100, 1)].mux_mode, 2)

    def test_domain_pad_names_do_not_collide(self):
        self.add_peripheral("MAIN__IOMUXC", 0x40000000, "PIO0_0", "PIO0_0", 2)
        self.add_peripheral("WAKE__IOMUXC", 0x50000000, "PIO0_0", "PIO0_0", 2)

        maps = self.util.build_daisy_maps()

        self.assertEqual(maps["unparsed"], [])
        self.assertEqual(maps["forward"][(0x40000000, 2)].reg, 0x40000100)
        self.assertEqual(maps["forward"][(0x50000000, 2)].reg, 0x50000100)
        self.assertEqual(maps["reverse"][(0x40000100, 1)].mux_reg, 0x40000000)
        self.assertEqual(maps["reverse"][(0x50000100, 1)].mux_reg, 0x50000000)


if __name__ == "__main__":
    unittest.main()
