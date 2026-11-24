# PlatformIO monitor filter reset_on_open: changes state, resets the chip once as the monitor opens, so the whole boot shows.
import time

from platformio.device.monitor.filters.base import DeviceMonitorFilterBase


class ResetOnOpen(DeviceMonitorFilterBase):
    NAME = "reset_on_open"

    # how long RTS holds the chip in reset, as in esptool's reset of a chip on its own USB Serial/JTAG
    HOLD_S = 0.2

    def __init__(self, *args, **kwargs):
        super().__init__(*args, **kwargs)
        self.done = False

    def set_running_terminal(self, terminal):
        super().set_running_terminal(terminal)

        # once a session: a reconnect after the port dropped out does not reset again
        if self.done:
            return

        self.done = True
        port = terminal.serial

        # RTS is the chip's reset; DTR stays low, so the chip starts the firmware and not the ROM's download mode
        port.dtr = False
        port.rts = True
        # usbser.sys on Windows sends the lines to the device only with a DTR change, so DTR is set again after every RTS change
        port.dtr = False
        time.sleep(self.HOLD_S)
        port.rts = False
        port.dtr = False
