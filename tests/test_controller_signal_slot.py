import unittest
from PyQt5.QtCore import pyqtSignal, QObject
from src.features.controller_signal_slot_interface import Controller, Frontend

class TestSignalSlot(unittest.TestCase):
    def test_signal_trigger(self):
        controller = Controller()
        frontend = Frontend(controller)

        # Capture the output
        with self.assertLogs() as log:
            controller.trigger_signal('Test message')
            self.assertIn('Signal received with message: Test message', log.output[0])

if __name__ == '__main__':
    unittest.main()