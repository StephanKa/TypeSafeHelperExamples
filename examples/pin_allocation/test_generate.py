import unittest
import xml.etree.ElementTree as ET

from generate import generate


def device_xml() -> ET.Element:
    return ET.fromstring(
        """<modm><device><valid-device>stm32f205vgt6</valid-device>
        <driver name="gpio">
          <gpio port="a" pin="9"><signal driver="usart" instance="1" name="tx" af="7"/></gpio>
          <gpio port="b" pin="6"><signal driver="i2c" instance="1" name="scl" af="4"/>
            <signal driver="usart" instance="1" name="tx" af="7"/></gpio>
          <gpio port="b" pin="8"><signal driver="i2c" instance="1" name="scl" af="4"/></gpio>
        </driver></device></modm>"""
    )


class GenerateTests(unittest.TestCase):
    def test_extracts_all_relevant_pin_functions(self):
        output = generate(device_xml())
        self.assertIn("PinFunction{ { 'A', 9 }, Signal::Usart1Tx, 7 }", output)
        self.assertIn("PinFunction{ { 'B', 6 }, Signal::I2c1Scl, 4 }", output)
        self.assertIn("PinFunction{ { 'B', 6 }, Signal::Usart1Tx, 7 }", output)
        self.assertIn("PinFunction{ { 'B', 8 }, Signal::I2c1Scl, 4 }", output)
        self.assertEqual(output.count("    PinFunction{"), 4)

    def test_rejects_different_device(self):
        root = device_xml()
        root.find("device/valid-device").text = "stm32f205rgt6"
        with self.assertRaisesRegex(ValueError, "does not describe"):
            generate(root)

    def test_rejects_selectors_that_need_review(self):
        root = device_xml()
        root.find("device/driver/gpio/signal").set("device-name", "07")
        with self.assertRaisesRegex(ValueError, "selectors"):
            generate(root)

    def test_rejects_missing_signal(self):
        root = device_xml()
        driver = root.find("device/driver")
        for gpio in driver.findall("gpio"):
            for signal in gpio.findall("signal[@driver='i2c']"):
                gpio.remove(signal)
        with self.assertRaisesRegex(ValueError, "missing a required signal"):
            generate(root)


if __name__ == "__main__":
    unittest.main()
