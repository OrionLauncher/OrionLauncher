import sys
from PyQt5.QtCore import pyqtSignal, QObject

class Controller(QObject):
    signal_example = pyqtSignal(str)

    def __init__(self):
        super().__init__()

    def trigger_signal(self, message):
        self.signal_example.emit(message)

class Frontend(QObject):
    def __init__(self, controller):
        super().__init__()
        controller.signal_example.connect(self.handle_signal)

    def handle_signal(self, message):
        print(f"Signal received with message: {message}")


if __name__ == '__main__':
    controller = Controller()
    frontend = Frontend(controller)
    controller.trigger_signal('Hello from Controller!')